#pragma once
#include "assets.h"
#include <array>

namespace field {
struct Point {
    float x, y, z;
};
struct Vertex {
    Point p;
    float u, v;
    uint8_t r, g, b;
};
struct Triangle {
    Vertex a, b, c;
    unsigned texture;
};
struct Face {
    std::array<std::array<float, 2>, 3> vertices;
    std::array<float, 4> plane;
};
struct Bone {
    int parent, track;
};
struct Key {
    float time;
    std::array<float, 4> q;
    Point p;
};
struct Clip {
    float duration;
    std::vector<std::vector<Key>> tracks;
};
struct Part {
    int bone;
    std::vector<Triangle> triangles;
};
struct Room {
    std::vector<Bone> rig;
    std::vector<Part> suit;
    std::array<Clip, 3> clips;
    std::vector<Atlas> textures;
    std::vector<Triangle> triangles;
    std::vector<Face> floor;
    Point start{};
    float yaw{};
};
Room load_room(const std::filesystem::path& archive, const std::filesystem::path& mods);
} // namespace field
