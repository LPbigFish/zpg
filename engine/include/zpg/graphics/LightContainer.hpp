#pragma once

#include "zpg/graphics/DirectionalLight.hpp"
#include "zpg/graphics/Light.hpp"
#include "zpg/graphics/PointLight.hpp"
#include "zpg/graphics/SpotLight.hpp"
#include <array>
#include <concepts>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <variant>

namespace zpg::graphics {
using Light = std::variant<PointLight, DirectionalLight, SpotLight>;

template<typename T>
concept LightSource
    = std::same_as<T, PointLight> || std::same_as<T, DirectionalLight>
   || std::same_as<T, SpotLight>;

class LightContainer {
    std::array<Light, MAX_LIGHTS> container{};
    size_t size{0};

  public:
    template<LightSource T> auto add(T light) -> T& {
        if (size >= container.size()) {
            throw std::length_error{"Exceeding maximum light count in scene"};
        }

        auto& l = container.at(size++).template emplace<T>(std::move(light));

        return l;
    }

    [[nodiscard]] auto get_lights() const noexcept -> std::span<const Light> {
        return {container.data(), size};
    }

    [[nodiscard]] auto get_count() const noexcept -> size_t {
        return size;
    }
};

} // namespace zpg::graphics
