#pragma once

#include <cstddef>
#include <glad/gl.h>

namespace zpg::graphics {

inline constexpr std::size_t MAX_LIGHTS = 16;

enum class LightType : GLint {
    Point,
    Directional,
    Spot,
};
enum class SpotFalloff : GLint {
    Hard,
    Linear,
    Smooth,
    Focused,
};


} // namespace zpg::graphics
