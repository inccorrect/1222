#include <chrono>
#include <cstdint>
#include <cstring>
#include <optional>
#include <thread>

#include <os/log.h>

#include "config.hpp"
#include "dobby.h"
#include "macho_image.hpp"

namespace {

using ManagedTickFn = void (*)(void* self, const void* method);

constexpr std::chrono::seconds kImageWaitTimeout{120};
constexpr std::chrono::milliseconds kImagePollInterval{250};
constexpr std::uint64_t kUserAddressLimit = 1ULL << 48;

// Written by Dobby when the hook is installed. Null means the hook is not live yet.
ManagedTickFn g_originalManagedTick = nullptr;

void Log(const char* message) { os_log(OS_LOG_DEFAULT, "[FogReveal] %{public}s", message); }

bool IsPlausibleObject(std::uintptr_t address) {
  return address != 0 && (address & 7U) == 0 && address < kUserAddressLimit;
}

// FogOfWarView.ManagedTick: force alwaysVisible = true, then run the game's own tick.
void HookedManagedTick(void* self, const void* method) {
  const auto address = reinterpret_cast<std::uintptr_t>(self);
  if (IsPlausibleObject(address)) {
    *reinterpret_cast<volatile std::uint8_t*>(address + fogreveal::config::kOffsetFogOfWarViewAlwaysVisible) = 1;
  }
  if (g_originalManagedTick != nullptr) g_originalManagedTick(self, method);
}

std::optional<fogreveal::LoadedImage> WaitForTargetImage() {
  const auto deadline = std::chrono::steady_clock::now() + kImageWaitTimeout;
  while (std::chrono::steady_clock::now() < deadline) {
    if (auto image = fogreveal::FindLoadedImage(fogreveal::config::kTargetImageSuffix)) return image;
    std::this_thread::sleep_for(kImagePollInterval);
  }
  return std::nullopt;
}

void Install() {
  namespace cfg = fogreveal::config;

  const auto image = WaitForTargetImage();
  if (!image) {
    Log("target image not found, nothing hooked");
    return;
  }

  const std::uintptr_t target = image->base + cfg::kRvaFogOfWarViewManagedTick;
  if ((target & 3U) != 0 || target < image->textBegin || target + 8 > image->textEnd) {
    Log("ManagedTick address is outside the image __TEXT or misaligned, wrong build? nothing hooked");
    return;
  }

  if (cfg::kExpectedPrologue.has_value()) {
    if (std::memcmp(reinterpret_cast<const void*>(target), cfg::kExpectedPrologue->data(),
                    cfg::kExpectedPrologue->size()) != 0) {
      Log("ManagedTick prologue mismatch, wrong build? nothing hooked");
      return;
    }
  } else {
    Log("prologue check skipped, kExpectedPrologue is unset");
  }

  const auto fake = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(HookedManagedTick));
  const int status = DobbyHook(reinterpret_cast<void*>(target),
                               fake,
                               reinterpret_cast<void**>(&g_originalManagedTick));
  if (status != 0 || g_originalManagedTick == nullptr) {
    Log("DobbyHook failed, nothing hooked");
    return;
  }
  Log("ManagedTick hooked, FogOfWarView.alwaysVisible is forced to true");
}

// The dylib stays loaded for the life of the process: the hook may be reachable at any time,
// and quiescence cannot be proven, so there is deliberately no unload path.
__attribute__((constructor)) void FogRevealEntry() { std::thread(Install).detach(); }

}  // namespace
