#pragma once

#include <cstddef>
#include <glad/gl.h>

namespace zpg::graphics {

inline constexpr std::size_t MAX_LIGHTS = 16;

// NOLINTNEXTLINE
enum class LightType : GLint {
    Point = 0,
    Directional = 1,
    Spot = 2,
};

// NOLINTNEXTLINE
enum class SpotFalloff : GLint {
    Hard = 0,
    Linear = 1,
    Smooth = 2,
    Focused = 3,
};

} // namespace zpg::graphics
