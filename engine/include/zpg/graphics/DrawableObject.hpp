#pragma once

#include "zpg/core/Interaction.hpp"
#include "zpg/graphics/Material.hpp"
#include "zpg/graphics/Model.hpp"
#include "zpg/graphics/SceneNode.hpp"
#include "zpg/graphics/ShaderProgram.hpp"
#include "zpg/graphics/Texture.hpp"
#include <glad/gl.h>
#include <glm/ext/matrix_float4x4.hpp>
#include <memory>
#include <optional>

namespace zpg::core {
class Scene;
}

namespace zpg::graphics {
class DrawableObject final: public SceneNode {
    friend class core::Scene;

    core::InteractionId interaction_id{core::NO_INTERACTION};

    std::shared_ptr<const Model> model;
    std::shared_ptr<ShaderProgram> shader_program;
    std::optional<std::shared_ptr<Texture>> texture;
    Material material{};

    auto render_in_world(const glm::mat4& mat) -> void override;

  public:
    DrawableObject() = delete;

    explicit DrawableObject(
        std::shared_ptr<const Model> model,
        std::shared_ptr<ShaderProgram> shader_program,
        std::optional<std::shared_ptr<Texture>> texture = std::nullopt
    );

    auto draw() noexcept -> void;

    [[nodiscard]]
    auto get_material() const noexcept -> const Material& {
        return material;
    }

    auto set_material(const Material& value) noexcept -> DrawableObject& {
        material = value;
        return *this;
    }

    [[nodiscard]]
    auto get_interaction_id() const noexcept -> core::InteractionId {
        return interaction_id;
    }

    [[nodiscard]]
    auto is_interactable() const noexcept -> bool {
        return interaction_id != core::NO_INTERACTION;
    }

    [[nodiscard]] auto get_program() const -> const ShaderProgram&;

    DrawableObject(DrawableObject&& other) noexcept;

    ~DrawableObject() override = default;
    auto operator=(DrawableObject&& other) noexcept -> DrawableObject& = delete;
    DrawableObject(const DrawableObject& other) = delete;
    auto operator=(const DrawableObject& other) -> DrawableObject& = delete;
};
} // namespace zpg::graphics
