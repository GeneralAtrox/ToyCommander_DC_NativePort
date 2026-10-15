#include "model.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>

int wmain(int argc, wchar_t **argv) {
  try {
    if (argc != 4 && argc != 5) {
      throw std::runtime_error("usage: toy_model SCENE.GHQ MENU.GHQ NEW_DIRECTORY [OBJECT_INDEX]");
    }
    const std::filesystem::path output = argv[3];
    if (std::filesystem::exists(output)) {
      throw std::runtime_error("Choose a new output directory");
    }
    const auto scene = toy::model::load(argv[1]), system = toy::model::load(argv[2]);
    const auto records = toy::model::indexed(scene.sections.at(4));
    const std::size_t begin = argc == 5 ? std::stoul(argv[4]) : 0;
    const std::size_t end = argc == 5 ? begin + 1 : records.size();
    if (begin >= records.size()) {
      throw std::runtime_error("Object index out of bounds");
    }
    std::filesystem::create_directories(output);
    std::ofstream inventory(output / "models.tsv");
    inventory << "index\tsource_vertices\tsource_normals\tsource_primitives\ttriangles\tgroups\n";
    for (std::size_t i = begin; i < end; ++i) {
      try {
        const auto mesh = toy::model::mesh(records[i], i);
        toy::model::export_mesh(mesh, scene, system, output);
        std::size_t triangles = 0;
        for (const auto &group : mesh.groups) {
          triangles += group.triangles.size();
        }
        inventory << i << '\t' << mesh.source_vertices << '\t' << mesh.source_normals << '\t'
                  << mesh.source_primitives << '\t' << triangles << '\t' << mesh.groups.size()
                  << '\n';
      } catch (const std::exception &e) {
        throw std::runtime_error("Object " + std::to_string(i) + ": " + e.what());
      }
    }
    std::cout << "Exported " << end - begin
              << " objects with original indexed geometry and available UV textures\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
