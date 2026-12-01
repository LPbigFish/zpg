#include "zpg/core/Scene.hpp"
#include <algorithm>
#include <glm/ext/vector_float3.hpp>
#include <utility>

namespace zpg::core {

Scene::Scene():
    root{[this](const auto& program) -> void { observe_program(program); }} {}

auto Scene::get_camera() noexcept -> Camera& {
    return camera;
}

auto Scene::activate() -> void {
    camera.publish();
}

auto Scene::observe_program(
    const std::shared_ptr<graphics::ShaderProgram>& program
) -> void {
    const auto exists
        = std::ranges::any_of(camera_programs, [&](const auto& entry) -> bool {
              return entry.lock() == program;
          });
    if (!exists) {
        camera_programs.emplace_back(program);
    }
    camera.attach(program);
}

auto Scene::set_update(std::function<void(float)> callback) -> void {
    update_callback = std::move(callback);
}

auto Scene::update(float dt) -> void {
    if (update_callback) {
        update_callback(dt);
    }
    if (flashlight) {
        flashlight->position = camera.get_position();
        flashlight->direction = camera.front();
    }
}

auto Scene::add_object(
    std::shared_ptr<const graphics::Model> model,
    std::shared_ptr<graphics::ShaderProgram> shader_program,
    std::optional<std::shared_ptr<graphics::Texture>> texture
) -> graphics::DrawableObject& {
    return root.add_object(
        std::move(model), std::move(shader_program), std::move(texture)
    );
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

auto Scene::set_click_handler(ClickHandler handler) -> void {
    click_callback = std::move(handler);
}

auto Scene::click(ClickMode mode, GLuint id, std::optional<glm::vec3> world)
    -> void {
    if (id != 0 && id <= InteractionRegistry::capacity()) {
        const InteractionEvent event{
          .id = static_cast<InteractionId>(id),
          .mode = mode,
          .world_position = world
        };
        if (interactions.dispatch(event)) {
            return;
        }
    }

    if (click_callback) {
        click_callback(mode, id, world);
    }
}

auto Scene::remove_interaction(graphics::DrawableObject& object) noexcept
    -> void {
    interactions.remove(object.interaction_id);
    object.interaction_id = NO_INTERACTION;
}

auto Scene::can_allocate_interaction() const noexcept -> bool {
    return interactions.can_allocate();
}

auto Scene::set_ambient_light(const glm::vec3& color) noexcept -> void {
    ambient_light = color;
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
