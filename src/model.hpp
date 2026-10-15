#pragma once
#include "ghq.hpp"
#include <array>
#include <map>
#include <string>

namespace toy::model {
using Vec3 = std::array<float, 3>;
struct Corner {
  Vec3 position, normal;
  std::array<float, 2> uv;
};
struct Group {
  std::uint32_t material, texture, extra;
  std::uint16_t flags;
  std::vector<std::array<Corner, 3>> triangles;
};
struct Mesh {
  std::size_t index, source_vertices, source_normals, source_primitives;
  std::vector<Group> groups;
};
struct Scene {
  std::map<std::size_t, ghq::Bytes> sections;
};
Scene load(const std::filesystem::path &path);
std::vector<std::span<const std::uint8_t>> indexed(std::span<const std::uint8_t> bytes);
Mesh mesh(std::span<const std::uint8_t> bytes, std::size_t index);
void export_mesh(const Mesh &mesh, const Scene &scene, const Scene &system,
                 const std::filesystem::path &output);
} // namespace toy::model
