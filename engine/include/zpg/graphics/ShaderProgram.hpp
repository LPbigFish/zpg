#pragma once
#include "zpg/core/CameraObserver.hpp"
#include "zpg/core/GlType.hpp"
#include "zpg/graphics/Material.hpp"
#include "zpg/graphics/Shader.hpp"
#include <concepts>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/vector_float3.hpp>
#include <print>
#include <string_view>
#include <type_traits>
#include <utility>

namespace zpg::core {
class Renderer;
}

namespace zpg::graphics {

class ShaderProgram final: public core::CameraObserver {
    GLuint id;
    glm::mat4 camera_view{1.f};
    glm::mat4 camera_projection{1.f};
    bool camera_dirty{true};

    friend class core::Renderer;
    auto upload_camera() -> void;

  public:
    ShaderProgram() = delete;
    ~ShaderProgram();
    ShaderProgram(const VertexShader& vertex, const FragmentShader& fragment);

    ShaderProgram(ShaderProgram&& other) noexcept;

    ShaderProgram(const ShaderProgram&) = delete;
    auto operator=(const ShaderProgram&) -> ShaderProgram& = delete;
    auto operator=(ShaderProgram&&) -> ShaderProgram& = delete;

    auto set_shader_program() const noexcept -> void;
    auto unset_shader_program() const noexcept -> void;

    auto on_camera_changed(const glm::mat4& view, const glm::mat4& projection)
        -> void override;

    [[nodiscard]] auto get_uniform_location(std::string_view path) const
        -> GLint;

    template<core::GlTypeConstrain T>
    auto set_uniform(GLint location, T v0) -> void {
        if (location == -1) {
            std::println(
                stderr, "Invalid location for uniform in shader program: {}", id
            );
            return;
        }

        // removeneme reference a const reference
        using U = std::remove_cvref_t<T>;

        if constexpr (std::same_as<U, GLfloat>) {
            glUniform1f(location, v0);
        } else if constexpr (std::same_as<U, GLuint>) {
            glUniform1ui(location, v0);
        } else if constexpr (std::same_as<U, GLint>
                             || std::same_as<U, GLboolean>) {
            glUniform1i(location, v0);
        }
    }

    template<core::GlTypeConstrain T>
    auto set_uniform(GLint location, T v0, T v1) -> void {
        if (location == -1) {
            std::println(
                stderr, "Invalid location for uniform in shader program: {}", id
            );
            return;
        }

        // removeneme reference a const reference
        using U = std::remove_cvref_t<T>;

        if constexpr (std::same_as<U, GLfloat>) {
            glUniform2f(location, v0, v1);
        } else if constexpr (std::same_as<U, GLuint>) {
            glUniform2ui(location, v0, v1);
        } else if constexpr (std::same_as<U, GLint>
                             || std::same_as<U, GLboolean>) {
            glUniform2i(location, v0, v1);
        }
    }

    template<core::GlTypeConstrain T>
    auto set_uniform(GLint location, T v0, T v1, T v2) -> void {
        if (location == -1) {
            std::println(
                stderr, "Invalid location for uniform in shader program: {}", id
            );
            return;
        }

        // removeneme reference a const reference
        using U = std::remove_cvref_t<T>;

        if constexpr (std::same_as<U, GLfloat>) {
            glUniform3f(location, v0, v1, v2);
        } else if constexpr (std::same_as<U, GLuint>) {
            glUniform3ui(location, v0, v1, v2);
        } else if constexpr (std::same_as<U, GLint>
                             || std::same_as<U, GLboolean>) {
            glUniform3i(location, v0, v1, v2);
        }
    }

    template<core::GlTypeConstrain T>
    auto set_uniform(GLint location, T v0, T v1, T v2, T v3) -> void {
        if (location == -1) {
            std::println(
                stderr, "Invalid location for uniform in shader program: {}", id
            );
            return;
        }

        // removeneme reference a const reference
        using U = std::remove_cvref_t<T>;

        if constexpr (std::same_as<U, GLfloat>) {
            glUniform4f(location, v0, v1, v2, v3);
        } else if constexpr (std::same_as<U, GLuint>) {
            glUniform4ui(location, v0, v1, v2, v3);
        } else if constexpr (std::same_as<U, GLint>
                             || std::same_as<U, GLboolean>) {
            glUniform4i(location, v0, v1, v2, v3);
        }
    }

    template<typename... Args>
    auto send(std::string_view name, Args&&... args) -> void {
        set_shader_program();
        if (const auto location = get_uniform_location(name); location != -1) {
            set_uniform(location, std::forward<Args>(args)...);
        }
    }

    auto send(std::string_view name, const glm::vec3& value) -> void;

    auto send_material(const Material& m) -> void;

    auto set_uniform(GLint location, const glm::mat4& matrix) -> void;

    auto set_uniform(GLint location, const glm::mat3& matrix) -> void;
};

} // namespace zpg::graphics
