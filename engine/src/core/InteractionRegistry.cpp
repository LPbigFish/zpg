#include "zpg/core/InteractionRegistry.hpp"

namespace zpg::core {

auto InteractionRegistry::can_allocate() const noexcept -> bool {
    return next_id <= CAPACITY;
}

auto InteractionRegistry::remove(InteractionId id) noexcept -> void {
    if (id != NO_INTERACTION) {
        handlers.at(id).reset();
    }
}

auto InteractionRegistry::contains(InteractionId id) const noexcept -> bool {
    return id != NO_INTERACTION && handlers.at(id) != nullptr;
}

auto InteractionRegistry::dispatch(const InteractionEvent& event) const
    -> bool {
    if (event.id == NO_INTERACTION) {
        return false;
    }

    auto handler = handlers.at(event.id);
    return handler ? (*handler)(event) : false;
}

} // namespace zpg::core
