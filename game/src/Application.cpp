#include "Application.hpp"
#include "zpg/core/GFObserver.hpp"
#include "zpg/core/Renderer.hpp"
#include <functional>
#include <stdexcept>
#define GLAD_GL_IMPLEMENTATION
#include <GLFW/glfw3.h>
#include <glad/gl.h>
#include <memory>
#include <print>

namespace {
auto error_callback(int /*error*/, const char* description) -> void {
    std::println(stderr, "{}", description);
}
}; // namespace

namespace zpg::core {

Application::Application():
    glfw_context{GLFWContext()}, window{std::make_unique<Window>()} {}

auto Application::print_info() noexcept -> void {
    Renderer::print_info();
    int major{};
    int minor{};
    int revision{};
    glfwGetVersion(&major, &minor, &revision);
    std::println("Using GLFW {}.{}.{}", major, minor, revision);
}

auto Application::init() -> void {
    glfwSetErrorCallback(error_callback);
    window->make_context();
    glfwSwapInterval(1);

    if (!gladLoadGL(glfwGetProcAddress)) {
        throw std::runtime_error{"GLAD initialization failed"};
    }

    int width{};
    int height{};
    glfwGetFramebufferSize(window->get(), &width, &height);
    Renderer::set_viewport(width, height);

    glfwSetFramebufferSizeCallback(
        window->get(),
        // NOLINTNEXTLINE
        [](GLFWwindow*, int width, int height) -> void {
            Renderer::set_viewport(width, height);
        }
    );

    Application::print_info();

    namespace gfo = zpg::core::gfobserver;
    namespace events = gfo::events;

    gfo::GlfwObserver::instance().subscribe<events::KeyEvent>(
        [](const events::KeyEvent& event) -> void {
            std::println(
                "key_callback [{},{},{},{}]",
                event.key,
                event.scancode,
                event.action,
                event.mods
            );
        }
    );
}

auto Application::run(const std::function<void()>& loop_program) -> void {
    Renderer::setup_rendering();
    while (!glfwWindowShouldClose(window->get())) {
        Renderer::setup_frame();

        loop_program();

        glfwSwapBuffers(window->get());
        glfwPollEvents();
    }
}
} // namespace zpg::core
