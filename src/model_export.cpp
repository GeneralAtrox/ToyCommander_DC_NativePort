#include "model.hpp"
#include "binary.hpp"
#include "pvr.hpp"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace toy::model {
using lodoss::setup::read_le;
namespace {
struct Addressing {
  bool clamp_u, clamp_v, mirror_u, mirror_v;
};

Addressing addressing(std::uint16_t flags) {
  // GHQ addressing interpretation from the original UVs and polygon modes;
  // see MODEL_EXPORT.md for the current qualification boundary.
  const bool clamp_u = (flags & 0x40) != 0;
  const bool clamp_v = (flags & 0x20) != 0;
  return {clamp_u, clamp_v, !clamp_u && (flags & 0x100) != 0, !clamp_v && (flags & 0x80) != 0};
}

std::string export_texture(const std::filesystem::path &output, const std::string &stem,
                           std::span<const std::uint8_t> bytes, const Addressing &mode) {
  const auto texture = lodoss::setup::parse_pvr(bytes);
  const auto rgba = lodoss::setup::decode_rgba(texture);
  const auto original = stem + ".png";
  if (!std::filesystem::exists(output / original)) {
    lodoss::setup::write_png(output / original, texture.width, texture.height, rgba);
  }
  if (!mode.mirror_u && !mode.mirror_v) {
    return original;
  }
  // OBJ has no mirrored-repeat sampler. A reflected two-tile atlas plus
  // halved UVs reproduces it with ordinary repeat, including seam filtering.
  const auto name =
      stem + "-mirror-" + (mode.mirror_u ? "u" : "") + (mode.mirror_v ? "v" : "") + ".png";
  if (!std::filesystem::exists(output / name)) {
    const int width = texture.width * (mode.mirror_u ? 2 : 1);
    const int height = texture.height * (mode.mirror_v ? 2 : 1);
    lodoss::setup::Bytes atlas(static_cast<std::size_t>(width) * height * 4);
    for (int y = 0; y < height; ++y) {
      const int sy = y < texture.height ? y : height - 1 - y;
      for (int x = 0; x < width; ++x) {
        const int sx = x < texture.width ? x : width - 1 - x;
        const auto src = (static_cast<std::size_t>(sy) * texture.width + sx) * 4;
        const auto dst = (static_cast<std::size_t>(y) * width + x) * 4;
        std::copy_n(rgba.begin() + src, 4, atlas.begin() + dst);
      }
    }
    lodoss::setup::write_png(output / name, width, height, atlas);
  }
  return name;
}
} // namespace

void export_mesh(const Mesh &mesh, const Scene &scene, const Scene &system,
                 const std::filesystem::path &output) {
  std::ostringstream stem;
  stem << "object-" << std::setw(3) << std::setfill('0') << mesh.index;
  std::ofstream obj(output / (stem.str() + ".obj")), mtl(output / (stem.str() + ".mtl"));
  if (!obj || !mtl) {
    throw std::runtime_error("Cannot create model export");
  }
  obj << "# Toy Commander original object " << mesh.index
      << "; source node rest translations, clockwise source faces reversed for OBJ\nmtllib "
      << stem.str() << ".mtl\n"
      << std::setprecision(9);
  std::size_t vertex = 1;
  for (std::size_t g = 0; g < mesh.groups.size(); ++g) {
    const auto &group = mesh.groups[g];
    const auto mode = addressing(group.flags);
    const auto material_index = (group.material - 1) & 0xbfffffff;
    const auto &materials = (group.material & 0x40000000 ? system : scene).sections.at(3);
    if (group.material == 0 || material_index >= materials.size() / 52) {
      throw std::runtime_error("Material reference out of range");
    }
    mtl << "newmtl group_" << g << "\n# source material " << group.material << " texture "
        << group.texture << " polygon_flags " << group.flags << " extra " << group.extra << '\n';
    const auto material_flags = read_le<std::uint32_t>(materials, material_index * 52);
    mtl << "# material flags " << material_flags << '\n';
    mtl << "# original material words";
    for (std::size_t word = 0; word < 13; ++word) {
      mtl << ' ' << read_le<std::uint32_t>(materials, material_index * 52 + word * 4);
    }
    mtl << '\n';
    for (const auto &[name, offset] :
         std::array<std::pair<const char *, int>, 3>{{{"Ka", 4}, {"Kd", 16}, {"Ks", 28}}}) {
      mtl << name;
      for (int c = 0; c < 3; ++c) {
        // OBJ modulates every diffuse texture by Kd. The game's flags-zero
        // material uses the texture directly, so its unused zero Kd must be neutral.
        const bool texture_only = material_flags == 0 && offset == 16 && (group.flags & 1);
        mtl << ' '
            << (texture_only ? 1.0f
                             : read_le<float>(materials, material_index * 52 + offset + c * 4));
      }
      mtl << '\n';
    }
    mtl << "Ns " << read_le<float>(materials, material_index * 52 + 40) << "\nd "
        << read_le<float>(materials, material_index * 52 + 44) << '\n';
    if ((group.flags & 1) && group.texture != 0xffffffff && group.texture != 0xfffffffe) {
      const bool shared = (group.texture & 0x40000000) != 0;
      const auto texture_index = (group.texture - 1) & 0xbfffffff;
      const auto textures = indexed((shared ? system : scene).sections.at(1));
      if (!group.texture || texture_index >= textures.size()) {
        throw std::runtime_error("Texture reference out of range");
      }
      const auto name = export_texture(
          output, std::string(shared ? "system-" : "scene-") + std::to_string(texture_index),
          textures[texture_index], mode);
      // Standard MTL can clamp both axes together. Preserve independent axes
      // in metadata for the review renderer and other aware consumers.
      mtl << "# toy_clamp " << mode.clamp_u << ' ' << mode.clamp_v << '\n';
      mtl << "# toy_mirror_atlas " << mode.mirror_u << ' ' << mode.mirror_v << '\n';
      mtl << "map_Kd " << (mode.clamp_u && mode.clamp_v ? "-clamp on " : "") << name << '\n';
    }
    obj << "g group_" << g << "\nusemtl group_" << g << '\n';
    for (const auto &triangle : group.triangles) {
      for (const auto &v : triangle) {
        obj << "v " << v.position[0] << ' ' << v.position[1] << ' ' << v.position[2] << '\n';
        obj << "vt " << v.uv[0] * (mode.mirror_u ? 0.5f : 1.0f) << ' '
            << 1 - v.uv[1] * (mode.mirror_v ? 0.5f : 1.0f) << '\n';
        obj << "vn " << v.normal[0] << ' ' << v.normal[1] << ' ' << v.normal[2] << '\n';
      }
      obj << "f";
      for (std::size_t i : {vertex, vertex + 2, vertex + 1}) {
        obj << ' ' << i << '/' << i << '/' << i;
      }
      obj << '\n';
      vertex += 3;
    }
  }
  if (!obj || !mtl) {
    throw std::runtime_error("Model export write failed");
  }
}
} // namespace toy::model
