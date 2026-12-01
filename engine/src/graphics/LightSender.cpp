#include "zpg/graphics/LightSender.hpp"
#include "zpg/graphics/LightContainer.hpp"
#include "zpg/graphics/ShaderProgram.hpp"
#include <format>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <string>
#include <string_view>
#include <variant>

namespace zpg::graphics {

auto send_lights(ShaderProgram& program, const LightContainer& container)
    -> void {
    program.send("numberOfLights", static_cast<GLint>(container.get_count()));

    std::size_t index{0};
    for (const auto& light : container.get_lights()) {
        const auto prefix = std::format("lights[{}].", index++);
        const auto send
            = [&]<typename T>(std::string_view name, const T& value) -> void {
            program.send(prefix + std::string{name}, value);
        };

        std::visit(
            [&]<LightSource T>(const T& source) -> void {
                send("color", source.color);
                send("intensity", source.intensity);
                send("enabled", GLint{1});

                if constexpr (std::same_as<T, PointLight>) {
                    send("type", static_cast<GLint>(LightType::Point));
                }
                if constexpr (std::same_as<T, DirectionalLight>) {
                    send("type", static_cast<GLint>(LightType::Directional));
                    send("direction", glm::normalize(source.direction));
                }
                if constexpr (std::same_as<T, PointLight>
                              || std::same_as<T, SpotLight>) {
                    send("position", source.position);
                    send("constant", source.constant);
                    send("linear", source.linear);
                    send("quadratic", source.quadratic);
                }
                if constexpr (std::same_as<T, SpotLight>) {
                    send("type", static_cast<GLint>(LightType::Spot));
                    send("direction", glm::normalize(source.direction));
                    send(
                        "innerCutoff",
                        glm::cos(glm::radians(source.inner_angle))
                    );
                    send(
                        "outerCutoff",
                        glm::cos(glm::radians(source.outer_angle))
                    );
                    send("falloff", static_cast<GLint>(source.falloff));
                    send("enabled", static_cast<GLint>(source.enabled));
                }
            },
            light
        );
    }
}

} // namespace zpg::graphics
