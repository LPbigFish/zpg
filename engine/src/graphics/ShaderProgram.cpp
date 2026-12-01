#include "zpg/graphics/ShaderProgram.hpp"
#include "zpg/core/GlType.hpp"
#include "zpg/graphics/Shader.hpp"
#include <glm/gtc/type_ptr.hpp>
#include <print>
#include <string>
#include <string_view>
#include <utility>

namespace zpg::graphics {
ShaderProgram::ShaderProgram(
    const VertexShader& vertex, const FragmentShader& fragment
): id{glCreateProgram()} {
    glAttachShader(id, vertex.get());
    glAttachShader(id, fragment.get());

    glLinkProgram(id);
}

auto ShaderProgram::set_shader_program() const noexcept -> void {
    glUseProgram(id);
}

// NOLINTNEXTLINE
auto ShaderProgram::unset_shader_program() const noexcept -> void {
    glUseProgram(0);
}

ShaderProgram::~ShaderProgram() {
    glDeleteProgram(id);
}

ShaderProgram::ShaderProgram(ShaderProgram&& other) noexcept:
    id{std::exchange(other.id, 0)}, camera_view{other.camera_view},
    camera_projection{other.camera_projection},
    camera_dirty{std::exchange(other.camera_dirty, false)} {}

auto ShaderProgram::get_uniform_location(std::string_view path) const -> GLint {
    std::string temp{path};
    return glGetUniformLocation(this->id, temp.c_str());
}

auto ShaderProgram::on_camera_changed(
    const glm::mat4& view, const glm::mat4& projection
) -> void {
    camera_dirty = camera_dirty || camera_view != view
                || camera_projection != projection;
    camera_view = view;
    camera_projection = projection;
}

auto ShaderProgram::upload_camera() -> void {
    if (!camera_dirty) {
        return;
    }
    set_shader_program();
    send("viewMatrix", camera_view);
    send("projectionMatrix", camera_projection);
    unset_shader_program();
    camera_dirty = false;
}

auto ShaderProgram::send(std::string_view name, const glm::vec3& value)
    -> void {
    send(name, value.x, value.y, value.z);
}

auto ShaderProgram::send_material(const Material& m) -> void {
    send("material.ambient", m.ambient);
    send("material.diffuse", m.diffuse);
    send("material.specular", m.specular);
    send("material.shininess", m.shininess);
}

auto ShaderProgram::set_uniform(GLint location, const glm::mat4& matrix)
    -> void {
    if (location == -1) {
        std::println(
            stderr, "Invalid location for uniform in shader program: {}", id
        );
        return;
    }

    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
}

auto ShaderProgram::set_uniform(GLint location, const glm::mat3& matrix)
    -> void {
    if (location == -1) {
        std::println(
            stderr, "Invalid location for uniform in shader program: {}", id
        );
        return;
    }

    glUniformMatrix3fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
}
} // namespace zpg::graphics
