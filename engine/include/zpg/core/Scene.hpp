#pragma once

#include "zpg/core/Camera.hpp"
#include "zpg/core/InteractionRegistry.hpp"
#include "zpg/graphics/DrawableObject.hpp"
#include "zpg/graphics/Group.hpp"
#include "zpg/graphics/LightContainer.hpp"
#include "zpg/graphics/SceneNode.hpp"
#include "zpg/graphics/Skybox.hpp"
#include <concepts>
#include <functional>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

namespace zpg::core {

class Scene {
    using ClickHandler
        = std::function<void(ClickMode, GLuint, std::optional<glm::vec3>)>;
    using UpdateHandler = std::function<void(float)>;

    InteractionRegistry interactions;

    graphics::LightContainer lights;

    graphics::Group root;
    core::Camera camera;
    std::unique_ptr<graphics::Skybox> skybox;

    UpdateHandler update_callback;
    ClickHandler click_callback;

    std::vector<std::weak_ptr<graphics::ShaderProgram>> camera_programs;
    std::vector<std::weak_ptr<graphics::ShaderProgram>> lighting_programs;

    graphics::SpotLight* flashlight{nullptr};
    glm::vec3 ambient_light{0.15f};

    friend class Renderer;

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
    ) -> graphics::DrawableObject&;

    auto add_node(std::unique_ptr<graphics::SceneNode> node)
        -> graphics::SceneNode&;

    auto set_skybox(std::unique_ptr<graphics::Skybox> skybox) -> void;

    auto set_click_handler(ClickHandler handler) -> void;

    auto click(ClickMode mode, GLuint id, std::optional<glm::vec3> world)
        -> void;

    auto add_group() -> graphics::Group&;

    template<std::derived_from<graphics::TransformationComponent> T>
    auto add_group(T transformation) -> graphics::Group& {
        return root.add_group(std::move(transformation));
    }

    template<typename F>
        requires std::constructible_from<InteractionHandler, F>
    auto make_interactable(graphics::DrawableObject& object, F&& handler)
        -> InteractionId {
        if (object.is_interactable()) {
            throw std::logic_error{"Object is already interactable"};
        }

        const auto id = interactions.add(std::forward<F>(handler));

        object.interaction_id = id;

        return id;
    }

    auto remove_interaction(graphics::DrawableObject& object) noexcept -> void;

    [[nodiscard]]
    auto can_allocate_interaction() const noexcept -> bool;

    template<graphics::LightSource T> auto add_light(T light) -> T& {
        return lights.add(std::move(light));
    }

    auto set_ambient_light(const glm::vec3& color) noexcept -> void;

    auto register_lighting_program(
        const std::shared_ptr<graphics::ShaderProgram>& program
    ) -> void;

    auto create_flashlight(graphics::SpotLight light) -> graphics::SpotLight&;

    auto toggle_flashlight() noexcept -> void;

    auto cycle_flashlight_falloff() noexcept -> void;
};

} // namespace zpg::core
