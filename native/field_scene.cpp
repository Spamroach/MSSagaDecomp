#include "field_scene.h"
#include <algorithm>
#include <DirectXMath.h>
#include <cmath>
#include <cstring>
#include <map>
#include <span>
#include <source_location>
#include <stdexcept>
#include <string>

namespace field {
namespace {
using View = std::span<const uint8_t>;
void valid(bool ok, std::source_location source = std::source_location::current()) {
    if (!ok)
        throw std::runtime_error("Invalid G System 01 room data in " + std::string(source.function_name()) +
                                 " at line " + std::to_string(source.line()));
}
View slice(View v, size_t p, size_t n) {
    valid(p <= v.size() && n <= v.size() - p);
    return v.subspan(p, n);
}
template <class T> T get(View v, size_t p) {
    T value;
    std::memcpy(&value, slice(v, p, sizeof(T)).data(), sizeof(T));
    return value;
}
unsigned word(View v, size_t p) { return get<uint32_t>(v, p); }
float real(View v, size_t p) {
    float f = get<float>(v, p);
    valid(std::isfinite(f) && std::abs(f) < 1e7f);
    return f;
}
std::vector<View> chunks(View v, unsigned type) {
    std::vector<View> result;
    for (size_t p = 0; p < v.size();) {
        size_t n = word(v, p + 4);
        auto data = slice(v, p + 12, n);
        if (word(v, p) == type)
            result.push_back(data);
        p += 12 + n;
    }
    return result;
}
View child(View v, unsigned type) {
    auto list = chunks(v, type);
    valid(list.size() == 1);
    return list.front();
}
std::string name(View v) { return {v.begin(), std::find(v.begin(), v.end(), 0)}; }

// Same indexed GIF transfer layout used by tools/suit_renderware.py.
Atlas raster(View native) {
    auto structs = chunks(native, 1);
    valid(structs.size() == 2);
    auto parts = chunks(structs[1], 1);
    valid(parts.size() == 2);
    auto h = parts[0], data = parts[1];
    unsigned w = word(h, 0), height = word(h, 4), depth = word(h, 8);
    valid(w && height && w <= 1024 && height <= 1024 && (depth == 4 || depth == 8));
    size_t pal = word(h, 48), pitch = 2ull * word(data, 32);
    auto indices = slice(data, 80, pal >= 80 ? pal - 80 : 0);
    auto palette = slice(data, pal + 80, 4u << depth);
    Atlas image{w, height, Bytes(4ull * w * height)};
    for (unsigned y = 0; y < height; ++y)
        for (unsigned x = 0; x < w; ++x) {
            unsigned sx = x ^ ((((y >> 1) ^ (y >> 2)) & 1) << 2);
            size_t address = (y & ~3u) * pitch + (y & 1) * 2 * pitch + ((sx & 7) | ((sx >> 1) & ~7u)) * 4 +
                             ((sx >> 3) & 1) * 2 + ((y >> 1) & 1);
            unsigned index;
            if (depth == 4)
                index = (get<uint8_t>(indices, address / 2) >> ((address & 1) * 4)) & 15;
            else {
                index = get<uint8_t>(indices, address);
                index = (index & 0xe7) | ((index & 8) << 1) | ((index & 16) >> 1);
            }
            auto* dst = image.rgba.data() + 4 * (size_t(y) * w + x);
            std::memcpy(dst, palette.data() + index * 4, 4);
            dst[3] = static_cast<uint8_t>(std::min(255, int(dst[3]) * 2));
        }
    return image;
}

void strips(std::vector<Triangle>& triangles, View block, unsigned material) {
    valid((word(block, 0) >> 28) == 6);
    block = slice(block, 0, 16 + (word(block, 0) & 65535) * 16);
    std::array<View, 4> attrs{};
    for (size_t at = 8; at < block.size();) {
        unsigned op = get<uint8_t>(block, at + 3), count = get<uint8_t>(block, at + 2);
        if (!count)
            count = 256;
        at += 4;
        int slot = -1;
        if (op == 0x68)
            slot = 0;
        if (op == 0x64)
            slot = 1;
        if (op == 0x6e)
            slot = 2;
        if (op == 0x6a)
            slot = 3;
        if (slot >= 0) {
            constexpr unsigned stride[]{12, 8, 4, 3};
            size_t bytes = count * stride[slot];
            attrs[slot] = slice(block, at, bytes);
            at += (bytes + 3) & ~size_t(3);
        } else if (op == 0x14 || op == 0x15 || op == 0x17) {
            size_t vertices = attrs[0].size() / 12;
            valid(vertices >= 3 && attrs[1].size() == 8 * vertices && attrs[2].size() == 4 * vertices);
            Vertex prev{}, last{};
            for (size_t i = 0; i < vertices; ++i) {
                auto p = i * 12;
                auto color = attrs[2].subspan(4 * i, 4);
                Vertex next{{real(attrs[0], p), real(attrs[0], p + 4), real(attrs[0], p + 8)},
                            real(attrs[1], 8 * i),
                            real(attrs[1], 8 * i + 4),
                            color[0],
                            color[1],
                            color[2]};
                if (i >= 2)
                    triangles.push_back({prev, last, next, material});
                prev = last;
                last = next;
            }
            attrs = {};
        } else
            valid(op == 0 || op == 1 || op == 4 || op == 5 || op == 0x11);
    }
}

void sectors(Room& room, View tree, const std::vector<unsigned>& materials, int depth) {
    valid(depth < 64);
    for (auto branch : chunks(tree, 10))
        sectors(room, branch, materials, depth + 1);
    for (auto sector : chunks(tree, 9)) {
        auto ext = child(sector, 3), mesh = child(ext, 0x50e), native = child(ext, 0x510);
        if (word(mesh, 4) == 0)
            continue;
        valid(word(mesh, 0) == 1 && word(native, 12) == 4);
        size_t offset = 16;
        for (unsigned i = 0; i < word(mesh, 4); ++i) {
            unsigned id = word(mesh, 16 + 8ull * i), length = word(native, offset);
            valid(id < materials.size() && word(native, offset + 4) == 1);
            strips(room.triangles, slice(native, offset + 8, length), materials[id]);
            offset += 8ull + length;
        }
    }
}

std::map<std::string, unsigned> load_textures(Room& room, View dictionary) {
    std::map<std::string, unsigned> ids;
    for (auto tex : chunks(dictionary, 21)) {
        ids[name(chunks(tex, 2).at(0))] = static_cast<unsigned>(room.textures.size());
        room.textures.push_back(raster(tex));
    }
    return ids;
}
std::vector<unsigned> material_list(View world, const std::map<std::string, unsigned>& ids) {
    std::vector<unsigned> materials;
    for (auto mat : chunks(child(world, 8), 7)) {
        materials.push_back(ids.at(name(chunks(child(mat, 6), 2).at(0))));
    }
    return materials;
}
Clip animation(View mdl) {
    auto data = child(slice(mdl, 132, word(mdl, 120)), 27);
    unsigned count = word(data, 8);
    valid(word(data, 0) == 256 && word(data, 4) == 1 && data.size() == 20ull + 36ull * count);
    Clip clip{real(data, 16), {}};
    valid(clip.duration > 0);
    std::vector<size_t> owners;
    for (size_t i = 0; i < count; ++i) {
        size_t p = 20 + i * 36;
        Key key{real(data, p),
                {real(data, p + 4), real(data, p + 8), real(data, p + 12), real(data, p + 16)},
                {real(data, p + 20), real(data, p + 24), real(data, p + 28)}};
        size_t track;
        if (key.time == 0) {
            track = clip.tracks.size();
            clip.tracks.emplace_back();
        } else {
            unsigned previous = word(data, p + 32);
            valid(previous % 36 == 0 && previous / 36 < i);
            track = owners[previous / 36];
        }
        clip.tracks[track].push_back(key);
        owners.push_back(track);
    }
    valid(clip.tracks.size() == 43);
    return clip;
}

void load_suit(Room& room, const std::filesystem::path& archive, const std::filesystem::path& mods) {
    // glbdata starting unit zero: GM body, legs, arms and shoulder armor.
    auto skeleton = load_asset(archive, mods, 983);
    auto frames = child(child(skeleton.bytes, 16), 14);
    auto records = child(frames, 1);
    auto extensions = chunks(frames, 3);
    std::map<unsigned, int> tag_bones, tag_tracks;
    for (size_t i = 0; i < extensions.size(); ++i) {
        int parent = get<int32_t>(records, 4 + 56 * i + 48);
        valid(parent >= -1 && parent < int(i));
        auto animation_data = chunks(extensions[i], 0x11e);
        int track = -1;
        if (!animation_data.empty()) {
            auto h = animation_data.front();
            unsigned tag = word(h, 4);
            for (unsigned j = 0; j < word(h, 8); ++j)
                tag_tracks[word(h, 20 + 12 * j)] = int(word(h, 24 + 12 * j));
            tag_bones[tag] = int(i);
            track = tag_tracks.at(tag);
            valid(track >= 0 && track < 43);
        }
        room.rig.push_back({parent, track});
    }
    for (unsigned index : {984u, 1023u, 1101u, 1062u, 1179u, 1140u}) {
        auto raw = load_asset(archive, mods, index), txd = load_asset(archive, mods, index + 1);
        View model = raw.bytes;
        if (word(model, 0) == 0x47524d) {
            unsigned first = word(model, 12);
            model = slice(model, first, word(model, first - 4));
        }
        auto ids = load_textures(room, child(txd.bytes, 22));
        auto clump = child(model, 16);
        auto tags = chunks(child(clump, 14), 3), geometries = chunks(child(clump, 26), 15);
        for (auto atomic : chunks(clump, 20)) {
            auto item = child(atomic, 1), geom = geometries.at(word(item, 4));
            unsigned tag = word(child(tags.at(word(item, 0)), 0x11e), 4);
            auto& part = room.suit.emplace_back(Part{tag_bones.at(tag), {}});
            auto materials = material_list(geom, ids);
            auto ext = child(geom, 3), mesh = child(ext, 0x50e), nat = child(ext, 0x510);
            size_t offset = 16;
            for (unsigned i = 0; i < word(mesh, 4); ++i) {
                unsigned n = word(nat, offset);
                strips(part.triangles, slice(nat, offset + 8, n), materials.at(word(mesh, 16 + 8ull * i)));
                offset += 8ull + n;
            }
        }
    }
}

// Static pose of the exit door. Unlike the baked world sectors, this clump
// stores ordinary indexed triangles and local-to-parent frame matrices.
void add_door(Room& room, View mdl) {
    using namespace DirectX;
    size_t tex_start = 132ull + word(mdl, 120), tex_size = word(mdl, 124);
    auto ids = load_textures(room, child(slice(mdl, tex_start, tex_size), 22));
    auto clump = child(slice(mdl, tex_start + tex_size, word(mdl, 128)), 16);
    auto frames = child(child(clump, 14), 1);
    std::vector<XMMATRIX> matrices;
    auto anchor = XMMatrixRotationRollPitchYaw(real(mdl, 60), real(mdl, 64), real(mdl, 68)) *
                  XMMatrixTranslation(real(mdl, 48), real(mdl, 52), real(mdl, 56));
    for (unsigned i = 0; i < word(frames, 0); ++i) {
        size_t p = 4 + i * 56ull;
        auto row = [&](int k, float w) {
            size_t a = p + k * 12;
            return XMVectorSet(real(frames, a), real(frames, a + 4), real(frames, a + 8), w);
        };
        XMMATRIX local(row(0, 0), row(1, 0), row(2, 0), row(3, 1));
        int parent = get<int32_t>(frames, p + 48);
        valid(parent >= -1 && parent < int(i));
        matrices.push_back(local * (parent < 0 ? anchor : matrices[parent]));
    }
    auto geometries = chunks(child(clump, 26), 15);
    for (auto atomic : chunks(clump, 20)) {
        auto item = child(atomic, 1), geom = geometries.at(word(item, 4)), data = child(geom, 1);
        auto transform = matrices.at(word(item, 0));
        auto materials = material_list(geom, ids);
        unsigned count = word(data, 8), tri_count = word(data, 4);
        valid(word(data, 0) == 0x1000f && word(data, 12) == 1);
        size_t uv = 16 + 4ull * count, faces = uv + 8ull * count, positions = faces + 8ull * tri_count + 24;
        std::vector<Vertex> vertices;
        for (unsigned i = 0; i < count; ++i) {
            size_t p = positions + i * 12;
            auto xyz = XMVector3TransformCoord(
                XMVectorSet(real(data, p), real(data, p + 4), real(data, p + 8), 1), transform);
            auto col = slice(data, 16 + i * 4, 4);
            vertices.push_back({{XMVectorGetX(xyz), XMVectorGetY(xyz), XMVectorGetZ(xyz)},
                                real(data, uv + i * 8),
                                real(data, uv + i * 8 + 4),
                                col[0],
                                col[1],
                                col[2]});
        }
        for (unsigned i = 0; i < tri_count; ++i) {
            size_t p = faces + i * 8;
            room.triangles.push_back(
                {vertices.at(get<uint16_t>(data, p + 2)), vertices.at(get<uint16_t>(data, p)),
                 vertices.at(get<uint16_t>(data, p + 6)), materials.at(get<uint16_t>(data, p + 4))});
        }
    }
}

void world(Room& room, View mdl) {
    unsigned txd_size = word(mdl, 124);
    auto ids = load_textures(room, child(slice(mdl, 132, txd_size), 22));
    auto world = child(slice(mdl, 132ull + txd_size, word(mdl, 128)), 11);
    sectors(room, world, material_list(world, ids), 0);
}
} // namespace

Room load_room(const std::filesystem::path& archive, const std::filesystem::path& mods) {
    // e000101scr ends with map change 0x1d1, start object 0x1292.
    // FMAP_getMapAreaNo maps 0x1d1 to dungeon 18, area 3 (dn18a03a).
    auto pack = load_asset(archive, mods, 18412);
    View data = pack.bytes;
    valid(word(data, 0) == 0x47524d && word(data, 4) == data.size() && word(data, 8) == 21);
    auto member = [&](unsigned i) {
        size_t a = word(data, 12 + i * 4), b = word(data, 16 + i * 4);
        valid(a <= b);
        return slice(data, a, b - a);
    };
    Room room;
    load_suit(room, archive, mods);
    for (int i = 0; i < 3; ++i)
        room.clips[i] = animation(member(2 + i));
    auto mdl = member(10);
    valid(word(mdl, 0) == 0x4c444d);
    world(room, mdl);
    add_door(room, member(11));
    auto hit = member(15);
    valid(word(hit, 0) == 0x544948);
    for (unsigned i = 0; i < get<uint16_t>(hit, 60); ++i) {
        auto record = slice(hit, 64 + 56ull * i, 56);
        if (record[0] != 1)
            continue;
        Face face{};
        for (int j = 0; j < 3; ++j)
            face.vertices[j] = {real(record, 12 + 8 * j), real(record, 16 + 8 * j)};
        for (int j = 0; j < 4; ++j)
            face.plane[j] = real(record, 40 + 4 * j);
        if (std::abs(face.plane[1]) > 1e-7f)
            room.floor.push_back(face);
    }
    auto npc = member(19);
    valid(word(npc, 0) == 0x43504e && !room.floor.empty() && !room.triangles.empty());
    size_t markers = 52 + 172ull * get<uint16_t>(npc, 48);
    for (unsigned i = 0; i < get<uint16_t>(npc, 50); ++i) {
        auto rec = slice(npc, markers + i * 28, 28);
        if (get<uint16_t>(rec, 0) == 0x1292) {
            room.start = {real(rec, 4), real(rec, 8), real(rec, 12)};
            room.yaw = real(rec, 20);
            return room;
        }
    }
    throw std::runtime_error("G System 01 spawn marker 0x1292 is missing");
}
} // namespace field
