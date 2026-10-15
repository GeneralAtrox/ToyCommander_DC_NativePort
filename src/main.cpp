#include "ghq.hpp"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {
std::string filename(std::size_t slot) {
  std::ostringstream text;
  text << "section-" << std::setfill('0') << std::setw(2) << slot << ".bin";
  return text.str();
}

int run(int argc, wchar_t **argv) {
  if (argc < 3) {
    throw std::runtime_error("usage: toy_ghq list|verify ARCHIVE | extract ARCHIVE NEW_DIRECTORY");
  }
  const std::wstring command = argv[1];
  const bool extract = command == L"extract";
  if ((extract && argc != 4) || (!extract && argc != 3) ||
      (!extract && command != L"list" && command != L"verify")) {
    throw std::runtime_error("Invalid command or argument count");
  }
  auto archive = toy::ghq::read(argv[2]);
  if (command == L"list") {
    std::cout << "slot\toffset\ttype\tpacked_bytes\tdecoded_bytes\n";
    for (const auto &section : archive.sections) {
      std::cout << section.slot << '\t' << section.offset << '\t' << section.type << '\t'
                << section.packed_size << '\t' << section.decoded_size << '\n';
    }
    return 0;
  }
  const std::filesystem::path output = extract ? argv[3] : L"";
  if (extract && std::filesystem::exists(output)) {
    throw std::runtime_error("Output directory already exists; choose a new directory");
  }
  // Decode every section before writing, so malformed input creates no output files.
  std::vector<toy::ghq::Decoded> decoded;
  for (const auto &section : archive.sections) {
    try {
      decoded.push_back(
          toy::ghq::decode(archive.payload(section), section.decoded_size, section.type));
    } catch (const std::exception &error) {
      throw std::runtime_error("Section " + std::to_string(section.slot) + ": " + error.what());
    }
  }
  if (extract) {
    if (!std::filesystem::create_directories(output)) {
      throw std::runtime_error("Could not create a new output directory");
    }
    for (std::size_t i = 0; i < decoded.size(); ++i) {
      const auto &data = decoded[i].bytes;
      std::ofstream stream(output / filename(archive.sections[i].slot), std::ios::binary);
      if (!stream.write(reinterpret_cast<const char *>(data.data()),
                        static_cast<std::streamsize>(data.size()))) {
        throw std::runtime_error("Could not write decoded section");
      }
    }
  }
  std::size_t total = 0;
  for (const auto &section : archive.sections) {
    total += section.decoded_size;
  }
  std::cout << "Decoded " << decoded.size() << " sections, " << total
            << " bytes; all payloads consumed and sizes matched.\n";
  return 0;
}
} // namespace

int wmain(int argc, wchar_t **argv) {
  try {
    return run(argc, argv);
  } catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
