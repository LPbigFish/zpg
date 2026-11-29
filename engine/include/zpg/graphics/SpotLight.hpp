#pragma once

#include "zpg/graphics/Light.hpp"
#include <glm/vec3.hpp>

namespace zpg::graphics {

struct SpotLight {
    glm::vec3 position{0.f};
    glm::vec3 direction{0.f, -1.f, 0.f};
    glm::vec3 color{1.f};

    float intensity{1.f};

    float constant{1.f};
    float linear{0.09f};
    float quadratic{0.032f};

    float inner_angle{12.5f};
    float outer_angle{25.f};

    SpotFalloff falloff{SpotFalloff::Smooth};

    bool enabled{true};
};

} // namespace zpg::graphics
