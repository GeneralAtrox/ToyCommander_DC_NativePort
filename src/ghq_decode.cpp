#include "ghq.hpp"
#include <stdexcept>
#include <string>

namespace toy::ghq {
Decoded decode(std::span<const std::uint8_t> input, std::size_t expected_size, std::uint16_t type) {
  if (expected_size > 64 * 1024 * 1024) {
    throw std::runtime_error("Decoded section exceeds supported bounds");
  }
  if (type == 0) {
    if (input.size() != expected_size) {
      throw std::runtime_error("Stored GHQ section has inconsistent sizes");
    }
    return {Bytes(input.begin(), input.end()), input.size()};
  }
  if (type != 1 && type != 2) {
    throw std::runtime_error("Unsupported GHQ compression type " + std::to_string(type));
  }
  Decoded result;
  result.consumed = 0;
  result.bytes.reserve(expected_size);
  auto get = [&]() -> std::uint8_t {
    if (result.consumed == input.size()) {
      throw std::runtime_error("Truncated GHQ compression token");
    }
    return input[result.consumed++];
  };
  // Original European 1GUTH.BIN: SH-4 routine 0x8c04c928.
  // Callers supply r7 = section type + 1. Flags are consumed least-significant bit first.
  while (result.bytes.size() < expected_size) {
    auto flags = get();
    for (int bit = 0; bit < 8 && result.bytes.size() < expected_size; ++bit, flags >>= 1) {
      const auto low = get();
      if (flags & 1) {
        result.bytes.push_back(low);
        continue;
      }
      const auto token = std::uint16_t(low) | (std::uint16_t(get()) << 8);
      const std::size_t distance = (token >> 4) + 1;
      const std::size_t length = (token & 15) + type + 1;
      if (distance > result.bytes.size()) {
        throw std::runtime_error("GHQ match refers before decoded output");
      }
      if (length > expected_size - result.bytes.size()) {
        throw std::runtime_error("GHQ match exceeds declared output size");
      }
      // Forward byte copying is required: overlapping matches can repeat their own output.
      for (std::size_t i = 0; i < length; ++i) {
        const auto value = result.bytes[result.bytes.size() - distance];
        result.bytes.push_back(value);
      }
    }
  }
  if (result.consumed != input.size()) {
    throw std::runtime_error("Unused bytes inside declared GHQ compressed payload");
  }
  return result;
}
} // namespace toy::ghq
