#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>

// Every build-dependent value lives here.
// Source for all RVAs/offsets below: user-supplied dump.cs + script.json (Il2CppDumper output).
// In that dump RVA == Offset == VA and the values are small (no 0x1_0000_0000 base), so they are
// offsets from the Mach-O header of the image that contains Assembly-CSharp code.
// They are image-relative RVAs, not runtime VAs and not raw file offsets into a fat binary.
namespace fogreveal::config {

// ASSUMPTION (not in the dump): the IL2CPP code lives in UnityFramework. Change if your image differs.
inline constexpr std::string_view kTargetImageSuffix = "UnityFramework";

// StickWar3.Game.FogOfWarView.IManagedTick.ManagedTick, dump.cs RVA 0x1FC6AD8,
// script.json Address 33319640 (0x1FC6AD8).
inline constexpr std::uintptr_t kRvaFogOfWarViewManagedTick = 0x1FC6AD8;

// StickWar3.Game.FogOfWarView.alwaysVisible (bool), dump.cs field offset 0x50.
// Il2CppDumper field offsets include the 0x10 object header, so this is added to the object pointer directly.
inline constexpr std::size_t kOffsetFogOfWarViewAlwaysVisible = 0x50;

// UNSET: first 8 bytes (two arm64 instructions) of ManagedTick on your exact build.
// nullopt means "not provided, prologue is not checked", which is different from all-zero bytes.
inline constexpr std::optional<std::array<std::uint8_t, 8>> kExpectedPrologue = std::nullopt;

}  // namespace fogreveal::config
