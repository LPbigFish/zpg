#pragma once

#include "zpg/core/PixelHit.hpp"
#include <cstdint>
#include <glm/vec2.hpp>
#include <glm/vec4.hpp>
#include <optional>

namespace zpg::core {

class Scene;

class Renderer {
  public:
    static void render(Scene& scene);
    static void set_viewport(int32_t width, int32_t height);
    [[nodiscard]] static auto get_viewport() -> glm::ivec4;
    static auto print_info() -> void;

    [[nodiscard]] static auto window_to_framebuffer(
        glm::dvec2 cursor, glm::ivec2 window_size, glm::ivec2 framebuffer_size
    ) -> std::optional<glm::ivec2>;

    // Read the rendered back buffer before swapping buffers.
    [[nodiscard]] static auto
    pick(glm::dvec2 cursor, glm::ivec2 window_size, glm::ivec2 framebuffer_size)
        -> std::optional<PixelHit>;

    static void setup_frame();
    static void setup_stencil();
    static void setup_rendering();
};

} // namespace zpg::core
