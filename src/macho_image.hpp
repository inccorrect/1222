#pragma once

#include <cstdint>
#include <optional>
#include <string_view>

namespace fogreveal {

struct LoadedImage {
  std::uintptr_t base = 0;       // runtime address of the Mach-O header
  std::uintptr_t textBegin = 0;  // runtime start of __TEXT
  std::uintptr_t textEnd = 0;    // one past the end of __TEXT
};

// Finds a loaded arm64 Mach-O image whose path ends with `suffix` and has a parseable __TEXT segment.
std::optional<LoadedImage> FindLoadedImage(std::string_view suffix);

}  // namespace fogreveal
