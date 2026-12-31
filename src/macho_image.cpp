#include "macho_image.hpp"

#include <cstddef>
#include <cstring>

#include <mach-o/dyld.h>
#include <mach-o/loader.h>
#include <mach/machine.h>

namespace fogreveal {
namespace {

bool EndsWith(std::string_view text, std::string_view suffix) {
  return text.size() >= suffix.size() && text.substr(text.size() - suffix.size()) == suffix;
}

std::optional<LoadedImage> ParseImage(const mach_header_64* header, std::intptr_t slide) {
  if (header == nullptr || header->magic != MH_MAGIC_64 || header->cputype != CPU_TYPE_ARM64) {
    return std::nullopt;
  }

  const auto* cursor = reinterpret_cast<const std::uint8_t*>(header + 1);
  const std::uint8_t* const end = cursor + header->sizeofcmds;

  for (std::uint32_t i = 0; i < header->ncmds; ++i) {
    const auto remaining = static_cast<std::size_t>(end - cursor);
    if (remaining < sizeof(load_command)) return std::nullopt;

    const auto* command = reinterpret_cast<const load_command*>(cursor);
    if (command->cmdsize < sizeof(load_command) || command->cmdsize > remaining) return std::nullopt;

    if (command->cmd == LC_SEGMENT_64 && command->cmdsize >= sizeof(segment_command_64)) {
      const auto* segment = reinterpret_cast<const segment_command_64*>(command);
      if (std::strncmp(segment->segname, SEG_TEXT, sizeof(segment->segname)) == 0) {
        LoadedImage image;
        image.base = reinterpret_cast<std::uintptr_t>(header);
        image.textBegin = static_cast<std::uintptr_t>(segment->vmaddr + static_cast<std::uint64_t>(slide));
        image.textEnd = image.textBegin + static_cast<std::uintptr_t>(segment->vmsize);
        return image;
      }
    }
    cursor += command->cmdsize;
  }
  return std::nullopt;
}

}  // namespace

std::optional<LoadedImage> FindLoadedImage(std::string_view suffix) {
  const std::uint32_t count = _dyld_image_count();
  for (std::uint32_t i = 0; i < count; ++i) {
    const char* name = _dyld_get_image_name(i);
    if (name == nullptr || !EndsWith(name, suffix)) continue;

    const auto* header = reinterpret_cast<const mach_header_64*>(_dyld_get_image_header(i));
    if (auto image = ParseImage(header, _dyld_get_image_vmaddr_slide(i))) return image;
  }
  return std::nullopt;
}

}  // namespace fogreveal
