#include "zpg/core/Renderer.hpp"
#include "zpg/core/Scene.hpp"
#include "zpg/graphics/LightSender.hpp"
#include <cmath>
#include <glad/gl.h>
#include <print>
#include <stdexcept>

namespace zpg::core {

void Renderer::render(Scene& scene) {
    scene.camera.publish();
    for (const auto& entry : scene.camera_programs) {
        if (auto program = entry.lock()) {
            program->upload_camera();
        }
    }

    for (const auto& entry : scene.lighting_programs) {
        if (auto program = entry.lock()) {
            program->set_shader_program();
            graphics::send_lights(*program, scene.lights);
            program->send(
                "ambientLight",
                scene.ambient_light.x,
                scene.ambient_light.y,
                scene.ambient_light.z
            );
            program->send("viewPosition", scene.camera.get_position());
            program->unset_shader_program();
        }
    }

    if (scene.skybox) {
        scene.skybox->render(scene.camera);
    }
    scene.root.render(glm::mat4{1.f});
}

void Renderer::set_viewport(int32_t width, int32_t height) {
    glViewport(0, 0, width, height);
}

auto Renderer::get_viewport() -> glm::ivec4 {
    glm::ivec4 viewport{};
    glGetIntegerv(GL_VIEWPORT, &viewport[0]);
    return viewport;
}

auto Renderer::print_info() -> void {
    const auto* version
        // NOLINTNEXTLINE
        = reinterpret_cast<const char*>(glGetString(GL_VERSION));
    // NOLINTNEXTLINE
    const auto* vendor = reinterpret_cast<const char*>(glGetString(GL_VENDOR));
    const auto* renderer
        // NOLINTNEXTLINE
        = reinterpret_cast<const char*>(glGetString(GL_RENDERER));
    // NOLINTNEXTLINE
    const auto* shading_language_version = reinterpret_cast<const char*>(
        glGetString(GL_SHADING_LANGUAGE_VERSION)
    );

    std::println("OpenGL Version: {}", version);
    std::println("Vendor {}", vendor);
    std::println("Renderer {}", renderer);
    std::println("GLSL {}", shading_language_version);
}

auto Renderer::window_to_framebuffer(
    glm::dvec2 cursor, glm::ivec2 window_size, glm::ivec2 framebuffer_size
) -> std::optional<glm::ivec2> {
    if (window_size.x <= 0 || window_size.y <= 0 || framebuffer_size.x <= 0
        || framebuffer_size.y <= 0 || !std::isfinite(cursor.x)
        || !std::isfinite(cursor.y) || cursor.x < 0 || cursor.x >= window_size.x
        || cursor.y < 0 || cursor.y >= window_size.y) {
        return std::nullopt;
    }

    return glm::ivec2{
      static_cast<int>(cursor.x * framebuffer_size.x / window_size.x),
      framebuffer_size.y - 1
          - static_cast<int>(cursor.y * framebuffer_size.y / window_size.y)
    };
}

auto Renderer::pick(
    glm::dvec2 cursor, glm::ivec2 window_size, glm::ivec2 framebuffer_size
) -> std::optional<PixelHit> {
    const auto pixel
        = window_to_framebuffer(cursor, window_size, framebuffer_size);
    if (!pixel) {
        return std::nullopt;
    }

    PixelHit hit{.pixel = *pixel};
    glReadBuffer(GL_BACK);
    glReadPixels(
        pixel->x, pixel->y, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &hit.depth
    );
    glReadPixels(
        pixel->x, pixel->y, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &hit.id
    );
    return hit;
}

void Renderer::setup_frame() {
    glStencilMask(0xFF);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}

void Renderer::setup_rendering() {
    glEnable(GL_DEPTH_TEST);
    setup_stencil();
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
}

void Renderer::setup_stencil() {
    GLint stencil_bits{};
    glGetFramebufferAttachmentParameteriv(
        GL_FRAMEBUFFER,
        GL_STENCIL,
        GL_FRAMEBUFFER_ATTACHMENT_STENCIL_SIZE,
        &stencil_bits
    );
    if (stencil_bits < 8) {
        throw std::runtime_error{"Stencil buffer doesnt have 8 bits"};
    }
    glEnable(GL_STENCIL_TEST);
    glStencilMask(0xFF);
    glClearStencil(0);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
}
} // namespace zpg::core
