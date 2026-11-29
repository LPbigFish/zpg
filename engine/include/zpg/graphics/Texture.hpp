#pragma once
#include <array>
#include <expected>
#include <glad/gl.h>
#include <memory>
#include <print>
#include <string>

namespace zpg::graphics {
class Texture {
    GLuint id{};

    explicit Texture(GLuint id);

  public:
    Texture() = delete;
    Texture(Texture&& other) noexcept;
    ~Texture();

    Texture(const Texture&) = delete;
    auto operator=(const Texture&) -> Texture& = delete;
    auto operator=(Texture&&) -> Texture& = delete;

    static auto create(const std::string& path)
        -> std::expected<Texture, std::string>;

    static auto create_cubemap(const std::array<std::string_view, 6>& paths)
        -> std::expected<Texture, std::string>;

    [[nodiscard]] auto get_id() const noexcept -> GLuint;
};

[[nodiscard]] static inline auto load_texture(const std::string& path)
    -> std::shared_ptr<Texture> {
    auto texture = Texture::create(path);
    if (!texture) {
        std::println(stderr, "Failed to load texture: {}", texture.error());
        return nullptr;
    }
    return std::make_shared<Texture>(std::move(*texture));
}
} // namespace zpg::graphics
