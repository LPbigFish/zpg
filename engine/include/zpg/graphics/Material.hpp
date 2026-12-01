#pragma once

#include <glm/ext/vector_float3.hpp>
#include <glm/vec3.hpp>

namespace zpg::graphics {

struct Material {
    glm::vec3 ambient{0.1f};
    glm::vec3 diffuse{1.f};
    glm::vec3 specular{0.5f};

    float shininess{32.f};
};

namespace materials {
inline const Material wood{
  .ambient = glm::vec3{0.05f},
  .diffuse = glm::vec3{0.5f},
  .specular = glm::vec3{0.0f},
  .shininess = 1.f
};

inline const Material grass{
  .ambient = {0.15f, 0.15f, 0.15f},
  .diffuse = {0.08f, 0.18f, 0.05f},
  .specular = {0.02f, 0.02f, 0.02f},
  .shininess = 4.f
};

inline const Material metal{
  .ambient = {0.1f, 0.1f, 0.1f},
  .diffuse = {0.5f, 0.5f, 0.5f},
  .specular = {0.9f, 0.9f, 0.9f},
  .shininess = 128.f
};

inline const Material slenderman{
  .ambient = {0.2f, 0.2f, 0.2f},
  .diffuse = {1.f, 1.f, 1.f},
  .specular = {0.05f, 0.05f, 0.05f},
  .shininess = 2.f
};
} // namespace materials

} // namespace zpg::graphics
