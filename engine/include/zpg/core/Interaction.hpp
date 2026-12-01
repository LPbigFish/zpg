#pragma once

#include <cstdint>
#include <functional>
#include <glm/vec3.hpp>
#include <optional>

namespace zpg::core {

using InteractionId = std::uint8_t;

inline constexpr InteractionId NO_INTERACTION{0};

enum class ClickMode : std::uint8_t {
    Select,
    Insert,
    Move,
};

struct InteractionEvent {
    InteractionId id{};
    ClickMode mode{};
    std::optional<glm::vec3> world_position = std::nullopt;
};

using InteractionHandler
    = std::move_only_function<bool(const InteractionEvent&)>;

} // namespace zpg::core
