#include "field.h"
#include "field_scene.h"
#include "name_entry.h"
#include <SDL3/SDL.h>
#include <DirectXMath.h>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
#include <memory>
#include <stdexcept>

namespace field {
namespace {
using f32 = float;
using s32 = int;
using s16 = int16_t;
using u16 = uint16_t;
// The recovered hit routines share this prefix. Supply native copies, without
// aliasing the unaligned disc records or retaining any guest addresses.
struct FmapHitFace {
    struct {
        float x, z;
    } vtx[3];
    float plane[4];
};
using FmapHitTri = FmapHitFace;
struct Controls {
    s16 D_003C9890 = 0, D_003C9898 = 0;
    u16 D_003C98A8 = 0;
    void sceVu0Normalize(float* dst, float* src) {
        float length = std::hypot(src[0], src[2]);
        if (length > 0) {
            dst[0] = src[0] / length;
            dst[2] = src[2] / length;
        }
    }
    void sceVu0CopyVector(float* dst, float* src) { std::copy_n(src, 4, dst); }
#include "field_recovered.inl"
};
void check(bool ok) {
    if (!ok)
        throw std::runtime_error(SDL_GetError());
}

struct Player {
    Controls controls;
    Point pos;
    float yaw, facing = 3.14159265f, animation_time = 0;
    int motion = 0;
    std::vector<FmapHitFace> faces;
    explicit Player(const Room& room) : pos(room.start), yaw(room.yaw) {
        for (const auto& face : room.floor) {
            FmapHitFace copy{};
            for (int i = 0; i < 3; ++i)
                copy.vtx[i] = {face.vertices[i][0], face.vertices[i][1]};
            std::copy(face.plane.begin(), face.plane.end(), copy.plane);
            faces.push_back(copy);
        }
        if (!step(0, 0))
            throw std::runtime_error("Starting marker is outside the room floor");
    }
    bool step(float dx, float dz) {
        float point[]{pos.x + dx, pos.y, pos.z + dz};
        float best = -1e6f;
        for (auto& face : faces) {
            if (!controls.func_00521B88(point, &face))
                continue;
            float y = controls.func_00521B50(point, &face);
            if (std::abs(y - pos.y) <= 2.f)
                best = std::max(best, y);
        }
        if (best == -1e6f)
            return false;
        pos = {point[0], best, point[2]};
        return true;
    }
    void move(uint16_t buttons, float dt) {
        controls.D_003C98A8 = buttons;
        float v[4]{};
        controls.FMAP_getHoukouKeyVector(0, v, 0.14634146f, 1.4811428f, 0.54678184f);
        // Forward is local -Z. The retail spawn yaw faces the corridor at -Z.
        float angle = yaw - 3.14159265f, c = std::cos(angle), s = std::sin(angle);
        float dx = (v[0] * c - v[2] * s) * dt * 30, dz = (v[0] * s + v[2] * c) * dt * 30;
        Point previous = pos;
        int steps = std::max(1, int(std::ceil(std::hypot(dx, dz) / 0.3f)));
        dx /= steps;
        dz /= steps;
        for (int i = 0; i < steps; ++i) {
            if (!step(dx, dz)) {
                step(dx, 0);
                step(0, dz);
            }
        }
        dx = pos.x - previous.x;
        dz = pos.z - previous.z;
        float distance = std::hypot(dx, dz);
        int next = distance < .0001f ? 0 : ((buttons & 0x80) ? 2 : 1);
        if (motion != next)
            animation_time = 0;
        motion = next;
        if (motion)
            facing = std::atan2(dx, dz);
        animation_time += motion ? distance / (motion == 1 ? 6.8f : 22.f) : dt;
    }
};

// Small perspective-correct depth buffer for the room's native textured strips.
// The finished frame is presented by the same Vulkan renderer as the movie.
constexpr int width = 512, height = 384;
struct CamVertex {
    float x, y, z, u, v, r, g, b;
};
struct Screen {
    float x, y, iz, u, v, r, g, b;
};
CamVertex cut(CamVertex a, CamVertex b, float t) {
    return {std::lerp(a.x, b.x, t), std::lerp(a.y, b.y, t), std::lerp(a.z, b.z, t), std::lerp(a.u, b.u, t),
            std::lerp(a.v, b.v, t), std::lerp(a.r, b.r, t), std::lerp(a.g, b.g, t), std::lerp(a.b, b.b, t)};
}
Screen project(CamVertex p) {
    float iz = 1.f / p.z;
    return {width * .5f + p.x * 280 * iz,
            height * .5f - p.y * 280 * iz,
            iz,
            p.u * iz,
            p.v * iz,
            p.r * iz,
            p.g * iz,
            p.b * iz};
}
struct Viewport {
    std::vector<uint32_t> pixels = std::vector<uint32_t>(width * height);
    std::vector<float> depth = std::vector<float>(width * height);
    std::unique_ptr<SDL_Texture, decltype(&SDL_DestroyTexture)> frame;
    SDL_Texture* font;
    Viewport(SDL_Renderer* r, SDL_Texture* atlas)
        : frame(SDL_CreateTexture(r, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING, width, height),
                SDL_DestroyTexture),
          font(atlas) {
        check(bool(frame));
    }

    void triangle(Screen a, Screen b, Screen c, const Atlas& tex) {
        float bx = b.x - a.x, by = b.y - a.y, cx = c.x - a.x, cy = c.y - a.y;
        float area = bx * cy - by * cx;
        if (std::abs(area) < .01f)
            return;
        float left = std::max(0.f, std::min({a.x, b.x, c.x})),
              right = std::min(float(width - 1), std::max({a.x, b.x, c.x}));
        float top = std::max(0.f, std::min({a.y, b.y, c.y})),
              bottom = std::min(float(height - 1), std::max({a.y, b.y, c.y}));
        if (left > right || top > bottom)
            return;
        for (int y = int(top); y <= int(bottom); ++y) {
            float t = y + .5f - a.y;
            for (int x = int(left); x <= int(right); ++x) {
                float s = x + .5f - a.x;
                float wb = (s * cy - t * cx) / area, wc = (t * bx - s * by) / area, wa = 1 - wb - wc;
                if (std::min({wa, wb, wc}) < 0)
                    continue;
                float z = wa * a.iz + wb * b.iz + wc * c.iz;
                auto i = y * width + x;
                if (z <= depth[i])
                    continue;
                float scale = 1 / z;
                float u = (wa * a.u + wb * b.u + wc * c.u) * scale,
                      v = (wa * a.v + wb * b.v + wc * c.v) * scale;
                unsigned tx = std::min(tex.width - 1, unsigned((u - std::floor(u)) * tex.width));
                unsigned ty = std::min(tex.height - 1, unsigned((v - std::floor(v)) * tex.height));
                const auto* rgba = &tex.rgba[4 * (ty * tex.width + tx)];
                if (rgba[3] < 80)
                    continue;
                auto channel = [&](unsigned col, float shade) {
                    return unsigned(std::clamp(col * shade * scale / 255.f, 0.f, 255.f));
                };
                pixels[i] = 0xff000000u | channel(rgba[0], wa * a.r + wb * b.r + wc * c.r) |
                            (channel(rgba[1], wa * a.g + wb * b.g + wc * c.g) << 8) |
                            (channel(rgba[2], wa * a.b + wb * b.b + wc * c.b) << 16);
                depth[i] = z;
            }
        }
    }
    void render(SDL_Renderer* r, const Room& room, const Player& player, const std::string& pilot,
                float pitch) {
        std::fill(pixels.begin(), pixels.end(), 0xff151010u);
        std::fill(depth.begin(), depth.end(), 0.f);
        float angle = player.yaw - 3.14159265f, c = std::cos(angle), s = std::sin(angle),
              cp = std::cos(pitch), sp = std::sin(pitch);
        auto camera = [&](const Vertex& v) {
            float dx = v.p.x - player.pos.x, dz = v.p.z - player.pos.z, y = v.p.y - player.pos.y - 13.f,
                  f = dx * s - dz * c + 24.f;
            return CamVertex{dx * c + dz * s, y * cp - f * sp, y * sp + f * cp, v.u, v.v,
                             float(v.r),      float(v.g),      float(v.b)};
        };
        constexpr float near_z = .3f;
        auto draw_triangle = [&](const Triangle& t) {
            CamVertex points[]{camera(t.a), camera(t.b), camera(t.c)};
            if (std::max({points[0].z, points[1].z, points[2].z}) < near_z)
                return;
            CamVertex poly[4];
            int count = 0;
            for (int i = 0; i < 3; ++i) {
                auto p = points[i], q = points[(i + 1) % 3];
                if (p.z >= near_z)
                    poly[count++] = p;
                if ((p.z >= near_z) != (q.z >= near_z))
                    poly[count++] = cut(p, q, (near_z - p.z) / (q.z - p.z));
            }
            for (int i = 2; i < count; ++i)
                triangle(project(poly[0]), project(poly[i - 1]), project(poly[i]), room.textures[t.texture]);
        };
        for (const auto& t : room.triangles)
            draw_triangle(t);
        using namespace DirectX;
        auto& clip = room.clips[player.motion];
        float time = std::fmod(player.animation_time, 1.f) * clip.duration;
        std::vector<XMMATRIX> pose(room.rig.size());
        auto anchor =
            XMMatrixRotationY(player.facing) * XMMatrixTranslation(player.pos.x, player.pos.y, player.pos.z);
        for (size_t i = 0; i < room.rig.size(); ++i) {
            auto bone = room.rig[i];
            auto local = XMMatrixIdentity();
            if (bone.track >= 0) {
                const auto& keys = clip.tracks[bone.track];
                auto upper = std::upper_bound(keys.begin(), keys.end(), time,
                                              [](float sample, const Key& key) { return sample < key.time; });
                const Key& b = upper == keys.end() ? keys.back() : *upper;
                const Key& a = upper == keys.begin() ? keys.front() : *(upper - 1);
                float t = b.time > a.time ? (time - a.time) / (b.time - a.time) : 0;
                auto quat = [](const Key& k) { return XMVectorSet(k.q[0], k.q[1], k.q[2], k.q[3]); };
                auto q = XMQuaternionSlerp(quat(a), quat(b), t);
                local = XMMatrixRotationQuaternion(q) * XMMatrixTranslation(std::lerp(a.p.x, b.p.x, t),
                                                                            std::lerp(a.p.y, b.p.y, t),
                                                                            std::lerp(a.p.z, b.p.z, t));
            }
            pose[i] = local * (bone.parent < 0 ? anchor : pose[bone.parent]);
        }
        for (const auto& part : room.suit) {
            for (auto t : part.triangles) {
                for (auto* v : {&t.a, &t.b, &t.c}) {
                    auto xyz =
                        XMVector3TransformCoord(XMVectorSet(v->p.x, v->p.y, v->p.z, 1), pose[part.bone]);
                    v->p = {XMVectorGetX(xyz), XMVectorGetY(xyz), XMVectorGetZ(xyz)};
                    v->r = v->g = v->b = 225;
                }
                draw_triangle(t);
            }
        }
        check(SDL_UpdateTexture(frame.get(), nullptr, pixels.data(), width * 4));
        check(SDL_SetRenderDrawColor(r, 0, 0, 0, 255));
        check(SDL_RenderClear(r));
        SDL_FRect dst{0, 0, 640, 480};
        check(SDL_RenderTexture(r, frame.get(), nullptr, &dst));
        check(SDL_SetRenderDrawColor(r, 12, 20, 30, 218));
        check(SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND));
        SDL_FRect bar{0, 450, 640, 30};
        check(SDL_RenderFillRect(r, &bar));
        check(SDL_SetRenderDrawColor(r, 240, 243, 249, 255));
        check(SDL_RenderDebugText(r, 12, 461, "G SYSTEM 01   /"));
        draw_font_g22(r, font, {146, 454, 8, 20}, pilot);
        check(SDL_RenderDebugText(r, 315, 461, "WASD Move   Q/E Turn   Shift Run   Esc"));
        check(SDL_RenderPresent(r));
    }
};
} // namespace
} // namespace field

bool explore_starting_room(SDL_Renderer* r, const std::filesystem::path& archive,
                           const std::filesystem::path& mods, const std::string& pilot, SDL_Texture* font,
                           bool smoke) {
    using namespace field;
    const Room room = load_room(archive, mods);
    Player player(room);
    Viewport view(r, font);
    float pitch = -.34f;
    if (smoke) {
        view.render(r, room, player, pilot, pitch);
        Point spawn = player.pos;
        for (int i = 0; i < 60; ++i)
            player.move(0x1000, 1.f / 60);
        if (std::hypot(player.pos.x - spawn.x, player.pos.z - spawn.z) < 1 || player.step(1000, 1000))
            throw std::runtime_error("Starting room movement or floor test failed");
        // A held run reaches the far side of the room and stops at its floor boundary.
        Point walked = player.pos;
        for (int i = 0; i < 360; ++i)
            player.move(0x1080, 1.f / 60);
        if (walked.z - player.pos.z < 100 || player.pos.z < -139)
            throw std::runtime_error("The starting room corridor is not traversable");
        view.render(r, room, player, pilot, pitch);
        std::cout << "G System 01: " << pilot << " entered at " << spawn.x << ", " << spawn.z
                  << " and moved to " << player.pos.x << ", " << player.pos.z << "\n";
        return true;
    }
    auto prev = SDL_GetTicksNS();
    for (;;) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT)
                return false;
            if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat && event.key.key == SDLK_ESCAPE)
                return true;
        }
        auto now = SDL_GetTicksNS();
        float dt = std::min(.1f, float(now - prev) * 1e-9f);
        prev = now;
        auto* k = SDL_GetKeyboardState(nullptr);
        uint16_t buttons = 0;
        if (k[SDL_SCANCODE_W] || k[SDL_SCANCODE_UP])
            buttons |= 0x1000;
        if (k[SDL_SCANCODE_S] || k[SDL_SCANCODE_DOWN])
            buttons |= 0x4000;
        if (k[SDL_SCANCODE_A] || k[SDL_SCANCODE_LEFT])
            buttons |= 0x8000;
        if (k[SDL_SCANCODE_D] || k[SDL_SCANCODE_RIGHT])
            buttons |= 0x2000;
        if (k[SDL_SCANCODE_LSHIFT] || k[SDL_SCANCODE_RSHIFT])
            buttons |= 0x80;
        player.yaw += (int(k[SDL_SCANCODE_E]) - int(k[SDL_SCANCODE_Q])) * dt * 1.9f;
        player.move(buttons, dt);
        view.render(r, room, player, pilot, pitch);
    }
}
