#pragma once

#include "zpg/core/Camera.hpp"
#include "zpg/graphics/DrawableObject.hpp"
#include "zpg/graphics/Group.hpp"
#include "zpg/graphics/LightContainer.hpp"
#include "zpg/graphics/SceneNode.hpp"
#include "zpg/graphics/Skybox.hpp"
#include <concepts>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <utility>

namespace zpg::core {

enum class ClickMode : std::uint8_t {
    Select,
    Insert,
    Move,
};

class Scene {
    using ClickHandler
        = std::function<void(ClickMode, GLuint, std::optional<glm::vec3>)>;
    using UpdateHandler = std::function<void(float)>;

    graphics::LightContainer lights;
    graphics::Group root;
    core::Camera camera;
    std::unique_ptr<graphics::Skybox> skybox;

    UpdateHandler update_callback;
    ClickHandler click_callback;

    std::vector<std::weak_ptr<graphics::ShaderProgram>> lighting_programs;

    graphics::SpotLight* flashlight{nullptr};
    glm::vec3 ambient_light{0.15f};

    friend class Renderer;
    auto render() -> void;

  public:
    Scene();

    ~Scene() = default;

    Scene(const Scene&) = delete;
    auto operator=(const Scene&) -> Scene& = delete;
    Scene(Scene&&) = delete;
    auto operator=(Scene&&) -> Scene& = delete;

    [[nodiscard]] auto get_camera() noexcept -> Camera&;

    auto activate() -> void;

    auto
    observe_program(const std::shared_ptr<graphics::ShaderProgram>& program)
        -> void;

    auto set_update(std::function<void(float)> callback) -> void;

    auto update(float dt) -> void;

    auto add_object(
        std::shared_ptr<const graphics::Model> model,
        std::shared_ptr<graphics::ShaderProgram> shader_program,
        std::optional<std::shared_ptr<graphics::Texture>> texture = std::nullopt
    ) -> graphics::DrawableObject& {
        return root.add_object(
            std::move(model), std::move(shader_program), std::move(texture)
        );
    }

    auto add_node(std::unique_ptr<graphics::SceneNode> node)
        -> graphics::SceneNode&;

    auto set_skybox(std::unique_ptr<graphics::Skybox> skybox) -> void;

    auto set_click_handler(ClickHandler handler) -> void {
        click_callback = std::move(handler);
    }

    auto click(ClickMode mode, GLuint id, std::optional<glm::vec3> world)
        -> void {
        if (click_callback) {
            click_callback(mode, id, world);
        }
    }

    auto add_group() -> graphics::Group&;

    template<std::derived_from<graphics::TransformationComponent> T>
    auto add_group(T transformation) -> graphics::Group& {
        return root.add_group(std::move(transformation));
    }

    template<graphics::LightSource T> auto add_light(T light) -> T& {
        return lights.add(std::move(light));
    }

    auto set_ambient_light(const glm::vec3& color) noexcept -> void {
        ambient_light = color;
    }

    auto register_lighting_program(
        const std::shared_ptr<graphics::ShaderProgram>& program
    ) -> void;

    auto create_flashlight(graphics::SpotLight light) -> graphics::SpotLight&;

    auto toggle_flashlight() noexcept -> void;

    auto cycle_flashlight_falloff() noexcept -> void;
};

} // namespace zpg::core
