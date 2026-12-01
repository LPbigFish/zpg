#pragma once

#include "zpg/core/Interaction.hpp"

#include <array>
#include <concepts>
#include <cstddef>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

namespace zpg::core {

class InteractionRegistry {
    static constexpr std::size_t CAPACITY
        = std::numeric_limits<InteractionId>::max();

    std::array<std::shared_ptr<InteractionHandler>, CAPACITY + 1> handlers{};

    std::size_t next_id{1};

  public:
    static constexpr auto capacity() noexcept -> std::size_t {
        return CAPACITY;
    }

    [[nodiscard]] auto can_allocate() const noexcept -> bool;

    template<typename Handler>
        requires std::constructible_from<InteractionHandler, Handler>
    [[nodiscard]] auto add(Handler&& handler) -> InteractionId {
        if (!can_allocate()) {
            throw std::overflow_error{"InteractionRegistry is full"};
        }

        auto entry = std::make_shared<InteractionHandler>(
            std::forward<Handler>(handler)
        );

        if (!*entry) {
            throw std::invalid_argument{"Empty interaction handler"};
        }

        handlers.at(next_id) = std::move(entry);

        return static_cast<InteractionId>(next_id++);
    }

    auto remove(InteractionId id) noexcept -> void;

    [[nodiscard]] auto contains(InteractionId id) const noexcept -> bool;

    [[nodiscard]] auto dispatch(const InteractionEvent& event) const -> bool;
};

} // namespace zpg::core
