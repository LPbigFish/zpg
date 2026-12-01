#include "zpg/graphics/Group.hpp"
#include "zpg/graphics/SceneNode.hpp"
#include <memory>
#include <utility>

namespace zpg::graphics {

Group::Group(ProgramObserver program_observer):
    observer{std::move(program_observer)} {}

auto Group::render_in_world(const glm::mat4& mat) -> void {
    for (auto& child : this->_children) {
        child->render(mat);
    }
}

auto Group::add(std::unique_ptr<SceneNode> child) -> SceneNode& {
    auto& result = *child;
    _children.push_back(std::move(child));
    return result;
}

auto Group::add_object(
    std::shared_ptr<const Model> model,
    std::shared_ptr<ShaderProgram> shader_program,
    std::optional<std::shared_ptr<Texture>> texture
) -> DrawableObject& {
    if (observer) {
        observer(shader_program);
    }

    return add(
        std::make_unique<DrawableObject>(
            std::move(model), std::move(shader_program), std::move(texture)
        )
    );
}

auto Group::add_group() -> Group& {
    return add(std::make_unique<Group>(observer));
}
} // namespace zpg::graphics
