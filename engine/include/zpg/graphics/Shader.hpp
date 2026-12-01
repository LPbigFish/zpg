#pragma once
#include <cstdint>
#include <expected>
#include <filesystem>
#include <glad/gl.h>
#include <string>
#include <string_view>

namespace zpg::graphics {

enum class ShaderType : uint8_t {
    VERTEX,
    FRAGMENT,
};

template<ShaderType Type> class Shader {
    GLuint id{};
    friend class ShaderProgram;

    static auto gl_type() noexcept -> GLenum;
    static auto shader_name() noexcept -> std::string_view;
    explicit Shader(GLuint id);
    [[nodiscard]] auto get() const noexcept -> GLuint;

  public:
    static auto create(const std::filesystem::path& path)
        -> std::expected<Shader, std::string>;

    Shader(Shader&& other) noexcept;
    ~Shader();

    Shader() = delete;
    Shader(const Shader&) = delete;
    auto operator=(const Shader&) -> Shader& = delete;
    auto operator=(Shader&&) -> Shader& = delete;
};

extern template class Shader<ShaderType::VERTEX>;
extern template class Shader<ShaderType::FRAGMENT>;

using VertexShader = Shader<ShaderType::VERTEX>;
using FragmentShader = Shader<ShaderType::FRAGMENT>;

} // namespace zpg::graphics
