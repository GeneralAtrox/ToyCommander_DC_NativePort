#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <span>
#include <vector>

namespace toy::ghq {
using Bytes = std::vector<std::uint8_t>;

struct Section {
  std::size_t slot;
  std::size_t offset;
  std::uint32_t decoded_size;
  std::uint32_t packed_size;
  std::uint16_t type;
};

struct Archive {
  Bytes bytes;
  std::vector<Section> sections;
  std::uint16_t header_word;
  std::span<const std::uint8_t> payload(const Section &section) const;
};

struct Decoded {
  Bytes bytes;
  std::size_t consumed;
};

Archive read(const std::filesystem::path &path);
Decoded decode(std::span<const std::uint8_t> input, std::size_t expected_size, std::uint16_t type);
} // namespace toy::ghq
