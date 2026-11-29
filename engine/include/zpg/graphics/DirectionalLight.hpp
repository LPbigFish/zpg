#pragma once

#include <glm/vec3.hpp>

namespace zpg::graphics {

struct DirectionalLight {
    glm::vec3 direction{0.f, -1.f, 0.f};
    glm::vec3 color{1.f};

    float intensity{1.f};
};

}