#include "ghq.hpp"
#include <fstream>
#include <stdexcept>
#include <string>

namespace toy::ghq {
namespace {
std::uint32_t word(std::span<const std::uint8_t> bytes, std::size_t at, std::size_t count = 4) {
  if (at > bytes.size() || count > bytes.size() - at) {
    throw std::runtime_error("Truncated GHQ field");
  }
  std::uint32_t value = 0;
  for (std::size_t i = 0; i < count; ++i) {
    value |= std::uint32_t(bytes[at + i]) << (8 * i);
  }
  return value;
}
} // namespace

std::span<const std::uint8_t> Archive::payload(const Section &section) const {
  const auto start = section.offset + 10;
  if (start > bytes.size() || section.packed_size > bytes.size() - start) {
    throw std::runtime_error("GHQ payload outside archive");
  }
  return std::span(bytes).subspan(start, section.packed_size);
}

Archive read(const std::filesystem::path &path) {
  const auto size = std::filesystem::file_size(path);
  if (size < 10 || size > 256 * 1024 * 1024) {
    throw std::runtime_error("GHQ file size outside supported bounds");
  }
  Archive archive;
  archive.bytes.resize(static_cast<std::size_t>(size));
  std::ifstream stream(path, std::ios::binary);
  if (!stream.read(reinterpret_cast<char *>(archive.bytes.data()),
                   static_cast<std::streamsize>(size))) {
    throw std::runtime_error("Could not read GHQ file");
  }
  const auto first = word(archive.bytes, 0);
  if (first < 10 || first > size || (first - 2) % 4 != 0) {
    throw std::runtime_error("Invalid GHQ offset table size");
  }
  const auto entries = (first - 2) / 4;
  archive.header_word = static_cast<std::uint16_t>(word(archive.bytes, first - 2, 2));
  if (word(archive.bytes, (entries - 1) * 4) != size) {
    throw std::runtime_error("GHQ final offset does not match file size");
  }
  std::size_t previous = 0;
  std::size_t total = 0;
  for (std::size_t slot = 0; slot + 1 < entries; ++slot) {
    const auto offset = word(archive.bytes, slot * 4);
    if (offset == 0) {
      continue; // Preserve absent slots instead of renumbering the scene sections.
    }
    if (offset < first || offset <= previous || offset > size - 10) {
      throw std::runtime_error("Invalid GHQ section offset at slot " + std::to_string(slot));
    }
    auto next = slot + 1;
    while (next < entries && word(archive.bytes, next * 4) == 0) {
      ++next;
    }
    const auto end = word(archive.bytes, next * 4);
    Section section{slot, offset, word(archive.bytes, offset), word(archive.bytes, offset + 4),
                    static_cast<std::uint16_t>(word(archive.bytes, offset + 8, 2))};
    if (end > size || end < offset + 10 || section.packed_size > end - offset - 10 ||
        section.decoded_size > 64 * 1024 * 1024) {
      throw std::runtime_error("Invalid GHQ section bounds at slot " + std::to_string(slot));
    }
    total += section.decoded_size;
    if (total > 256 * 1024 * 1024) {
      throw std::runtime_error("GHQ decoded data exceeds supported bounds");
    }
    archive.sections.push_back(section);
    previous = offset;
  }
  return archive;
}
} // namespace toy::ghq
