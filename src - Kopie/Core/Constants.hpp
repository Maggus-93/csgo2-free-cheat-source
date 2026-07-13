#pragma once
#include <cstdint>

namespace core::constants {

inline constexpr int kMaxEntities = 64;

inline constexpr float kDefaultFov = 80.0f;
inline constexpr float kMinFov = 20.0f;
inline constexpr float kMaxFov = 200.0f;

inline constexpr float kDefaultSmoothing = 2.0f;
inline constexpr float kMinSmoothing = 1.0f;
inline constexpr float kMaxSmoothing = 15.0f;

inline constexpr float kHeadOffset = 75.0f;
inline constexpr float kBodyOffset = 50.0f;
inline constexpr float kFeetOffset = 5.0f;
inline constexpr float kEspBoxRatio = 0.55f;

inline constexpr int kToggleKey = 0x2D;

inline constexpr float kUnitsToMeters = 0.0254f;
inline constexpr float kRadarRange = 3000.0f;
inline constexpr float kRadarSize = 180.0f;

} // namespace core::constants
