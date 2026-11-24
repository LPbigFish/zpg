#pragma once

#include <cmath>
#include <glad/gl.h>
#include <glm/ext/matrix_projection.hpp>
#include <glm/glm.hpp>
#include <optional>

namespace zpg::core {
struct PixelHit {
    GLuint id{};
    float depth{1.f};
    glm::ivec2 pixel{};

    [[nodiscard]] auto unproject(
        const glm::mat4& view, const glm::mat4& projection, glm::ivec4 viewport
    ) const -> std::optional<glm::vec3> {
        if (!std::isfinite(depth) || depth < 0.f || depth >= 1.f
            || viewport.z <= 0 || viewport.w <= 0 || pixel.x < viewport.x
            || pixel.y < viewport.y || pixel.x >= viewport.x + viewport.z
            || pixel.y >= viewport.y + viewport.w) {
            return std::nullopt;
        }
        return glm::unProject(
            glm::vec3{
              static_cast<float>(pixel.x) + 0.5f,
              static_cast<float>(pixel.y) + 0.5f,
              depth
            },
            view,
            projection,
            glm::vec4{viewport}
        );
    }
};
} // namespace zpg::core
