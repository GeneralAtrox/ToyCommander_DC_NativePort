#include "model.hpp"
#include "binary.hpp"
#include <cmath>
#include <stdexcept>

namespace toy::model {
using lodoss::setup::read_le;
Scene load(const std::filesystem::path &path) {
  Scene result;
  auto archive = ghq::read(path);
  for (const auto &s : archive.sections) {
    result.sections.emplace(s.slot, ghq::decode(archive.payload(s), s.decoded_size, s.type).bytes);
  }
  return result;
}

std::vector<std::span<const std::uint8_t>> indexed(std::span<const std::uint8_t> bytes) {
  const auto count = read_le<std::uint32_t>(bytes, 0);
  if (count > bytes.size() / 4 - 1) {
    throw std::runtime_error("Invalid indexed bank count");
  }
  std::vector<std::span<const std::uint8_t>> records;
  for (std::size_t i = 0; i < count; ++i) {
    const auto begin = read_le<std::uint32_t>(bytes, 4 + i * 4);
    const auto end = i + 1 == count ? bytes.size() : read_le<std::uint32_t>(bytes, 8 + i * 4);
    if (begin < (count + 1) * 4 || end < begin || end > bytes.size()) {
      throw std::runtime_error("Invalid indexed bank offset");
    }
    records.push_back(bytes.subspan(begin, end - begin));
  }
  return records;
}

Mesh mesh(std::span<const std::uint8_t> bytes, std::size_t index) {
  if (read_le<std::uint16_t>(bytes, 0) != 5) {
    throw std::runtime_error("Not object format 5");
  }
  Mesh result{index,
              read_le<std::uint32_t>(bytes, 32),
              read_le<std::uint32_t>(bytes, 40),
              read_le<std::uint32_t>(bytes, 48),
              {}};
  const auto positions = read_le<std::uint32_t>(bytes, 36);
  const auto normals = read_le<std::uint32_t>(bytes, 44);
  std::size_t cursor = read_le<std::uint32_t>(bytes, 52), remaining = result.source_primitives;
  auto vector = [&](std::size_t offset) {
    Vec3 v;
    for (std::size_t i = 0; i < 3; ++i) {
      v[i] = read_le<float>(bytes, offset + i * 4);
      if (!std::isfinite(v[i])) {
        throw std::runtime_error("Non-finite model vector");
      }
    }
    return v;
  };
  // Node records partition the vertex/normal arrays in order. Their translations
  // are parent-relative; retaining all parts at their local origins collapses
  // wheels, propellers and turrets into the middle of the object.
  const auto node_count = read_le<std::uint32_t>(bytes, 24);
  const auto node_offset = read_le<std::uint32_t>(bytes, 28);
  if (node_count > bytes.size() / 36) {
    throw std::runtime_error("Invalid object node count");
  }
  std::vector<Vec3> node_positions, vertex_offsets;
  std::size_t normal_count = 0;
  for (std::size_t node = 0; node < node_count; ++node) {
    const auto at = node_offset + node * 36;
    if (read_le<std::uint32_t>(bytes, at) != 0) {
      throw std::runtime_error("Unresolved object node flags");
    }
    const auto parent = read_le<std::uint32_t>(bytes, at + 4);
    auto translation = vector(at + 8);
    if (parent != 0xffffffff) {
      if (parent >= node) {
        throw std::runtime_error("Invalid object node parent");
      }
      for (std::size_t axis = 0; axis < 3; ++axis) {
        translation[axis] += node_positions[parent][axis];
      }
    }
    node_positions.push_back(translation);
    const auto vertex_count = read_le<std::uint32_t>(bytes, at + 20);
    normal_count += read_le<std::uint32_t>(bytes, at + 24);
    if (vertex_count > result.source_vertices - vertex_offsets.size() ||
        normal_count > result.source_normals) {
      throw std::runtime_error("Object node ranges exceed geometry arrays");
    }
    vertex_offsets.insert(vertex_offsets.end(), vertex_count, translation);
  }
  if (vertex_offsets.size() != result.source_vertices || normal_count != result.source_normals) {
    throw std::runtime_error("Object node ranges do not cover geometry arrays");
  }
  // Original group iterator: 0x8c080dd8 / 0x8c080e02.
  while (remaining) {
    Group group{read_le<std::uint32_t>(bytes, cursor),
                read_le<std::uint32_t>(bytes, cursor + 4),
                read_le<std::uint32_t>(bytes, cursor + 16),
                read_le<std::uint16_t>(bytes, cursor + 8),
                {}};
    const auto triangles = read_le<std::uint16_t>(bytes, cursor + 10);
    const auto quads = read_le<std::uint16_t>(bytes, cursor + 12);
    const auto strips = read_le<std::uint16_t>(bytes, cursor + 14);
    const std::size_t count = triangles + quads + strips;
    if (!count || count > remaining) {
      throw std::runtime_error("Invalid model primitive count");
    }
    remaining -= count;
    cursor += 20;
    auto corners = [&](std::size_t count) {
      if (count < 3 || count > 65535) {
        throw std::runtime_error("Invalid primitive vertex count");
      }
      std::vector<Corner> out;
      for (std::size_t i = 0; i < count; ++i) {
        const auto vi = read_le<std::uint16_t>(bytes, cursor + i * 4);
        const auto ni = read_le<std::uint16_t>(bytes, cursor + i * 4 + 2);
        if (vi >= result.source_vertices || ni >= result.source_normals) {
          throw std::runtime_error("Model vertex or normal reference out of bounds");
        }
        Corner corner{vector(positions + vi * 12), vector(normals + ni * 12), {0, 0}};
        for (std::size_t axis = 0; axis < 3; ++axis) {
          corner.position[axis] += vertex_offsets[vi][axis];
        }
        if (group.flags & 1) {
          for (std::size_t k = 0; k < 2; ++k) {
            corner.uv[k] = read_le<float>(bytes, cursor + count * 4 + i * 8 + k * 4);
            if (!std::isfinite(corner.uv[k])) {
              throw std::runtime_error("Non-finite UV");
            }
          }
        }
        out.push_back(corner);
      }
      cursor += count * ((group.flags & 1) ? 12 : 4);
      return out;
    };
    auto strip = [&](const auto &v) {
      for (std::size_t i = 2; i < v.size(); ++i) {
        group.triangles.push_back(i % 2 ? std::array{v[i - 1], v[i - 2], v[i]}
                                        : std::array{v[i - 2], v[i - 1], v[i]});
      }
    };
    for (std::size_t i = 0; i < triangles; ++i) {
      strip(corners(3));
    }
    for (std::size_t i = 0; i < quads; ++i) {
      strip(corners(4));
    }
    for (std::size_t i = 0; i < strips; ++i) {
      const auto n = read_le<std::uint16_t>(bytes, cursor);
      if (read_le<std::uint16_t>(bytes, cursor + 2) != 0) {
        throw std::runtime_error("Unresolved strip header flags");
      }
      cursor += 4;
      strip(corners(n));
    }
    result.groups.push_back(std::move(group));
  }
  if (cursor != bytes.size()) {
    throw std::runtime_error("Unconsumed object record bytes");
  }
  return result;
}
} // namespace toy::model
