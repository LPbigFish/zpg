#include "zpg/core/PixelHit.hpp"
#include <cmath>
#include <glm/ext/matrix_projection.hpp>

namespace zpg::core {

auto PixelHit::unproject(
    const glm::mat4& view, const glm::mat4& projection, glm::ivec4 viewport
) const -> std::optional<glm::vec3> {
    if (!std::isfinite(depth) || depth < 0.f || depth >= 1.f || viewport.z <= 0
        || viewport.w <= 0 || pixel.x < viewport.x || pixel.y < viewport.y
        || pixel.x >= viewport.x + viewport.z
        || pixel.y >= viewport.y + viewport.w) {
        return std::nullopt;
    }
    return glm::unProject(
        glm::vec3{
          static_cast<float>(pixel.x) + 0.5f,
          static_cast<float>(pixel.y) + 0.5f,
          depth
        },
        view,
        projection,
        glm::vec4{viewport}
    );
}

} // namespace zpg::core
