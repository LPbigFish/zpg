#include "zpg/core/Scene.hpp"
#include "zpg/graphics/LightSender.hpp"
#include <algorithm>
#include <glm/ext/vector_float3.hpp>
#include <utility>

namespace zpg::core {

Scene::Scene():
    root{[this](const auto& program) -> void { camera.attach(program); }} {}

auto Scene::render() -> void {
    if (flashlight) {
        flashlight->position = camera.get_position();
        flashlight->direction = camera.front();
    }

    for (const auto& entry : lighting_programs) {
        if (auto program = entry.lock()) {
            program->set_shader_program();

            graphics::send_lights(*program, lights);

            program->send(
                "ambientLight",
                ambient_light.x,
                ambient_light.y,
                ambient_light.z
            );
            program->send("viewPosition", camera.get_position());

            program->unset_shader_program();
        }
    }

    if (skybox) {
        skybox->render(camera);
    }

    root.render(glm::mat4{1.f});
}

auto Scene::get_camera() noexcept -> Camera& {
    return camera;
}

auto Scene::activate() -> void {
    camera.publish();
}

auto Scene::observe_program(
    const std::shared_ptr<graphics::ShaderProgram>& program
) -> void {
    camera.attach(program);
}

auto Scene::set_update(std::function<void(float)> callback) -> void {
    update_callback = std::move(callback);
}

auto Scene::update(float dt) -> void {
    if (update_callback) {
        update_callback(dt);
    }
}

auto Scene::add_node(std::unique_ptr<graphics::SceneNode> node)
    -> graphics::SceneNode& {
    return root.add(std::move(node));
}

auto Scene::set_skybox(std::unique_ptr<graphics::Skybox> _skybox) -> void {
    skybox = std::move(_skybox);
}

auto Scene::add_group() -> graphics::Group& {
    return root.add_group();
}

auto Scene::register_lighting_program(
    const std::shared_ptr<graphics::ShaderProgram>& program
) -> void {
    const auto exists = std::ranges::any_of(
        lighting_programs,
        [&](const auto& entry) -> auto { return entry.lock() == program; }
    );

    if (!exists) {
        lighting_programs.emplace_back(program);
    }
}

auto Scene::create_flashlight(graphics::SpotLight light)
    -> graphics::SpotLight& {
    if (flashlight) {
        *flashlight = light;
        return *flashlight;
    }

    flashlight = &add_light(light);

    return *flashlight;
}

auto Scene::toggle_flashlight() noexcept -> void {
    if (flashlight) {
        flashlight->enabled = !flashlight->enabled;
    }
}

auto Scene::cycle_flashlight_falloff() noexcept -> void {
    if (!flashlight) {
        return;
    }

    using enum graphics::SpotFalloff;

    switch (flashlight->falloff) {
        case Hard: flashlight->falloff = Linear; break;

        case Linear: flashlight->falloff = Smooth; break;

        case Smooth: flashlight->falloff = Focused; break;

        case Focused: flashlight->falloff = Hard; break;
    }
}
} // namespace zpg::core
