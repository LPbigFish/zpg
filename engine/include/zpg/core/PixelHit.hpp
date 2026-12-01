#pragma once

#include <cstdint>
#include <glm/mat4x4.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <optional>

namespace zpg::core {
struct PixelHit {
    std::uint32_t id{};
    float depth{1.f};
    glm::ivec2 pixel{};

    [[nodiscard]] auto unproject(
        const glm::mat4& view, const glm::mat4& projection, glm::ivec4 viewport
    ) const -> std::optional<glm::vec3>;
};
} // namespace zpg::core
