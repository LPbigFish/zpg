#pragma once

#include "zpg/graphics/Model.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <memory>
#include <string>

enum class ModelId : std::uint8_t {
    TriangleA,
    TriangleB,
    Text,
    SphereColor,
    SphereNormal,
    Plain,
    TreeColored,
    BushColor,
    BushColored,
    Clock,
    Slenderman,
    Sun,
    Earth,
    Moon,
    Satellite,
    UvPlain,
    Fiona,
    Shrek,
    Door,
    DoorFrame,
    Skybox,
    Eb408Room,
    OrangeChair,
    Table,
    Whiteboard,
    Terrain,
    // DO NOT ADD ANYTHING UNDER
    Count,
};

class ModelManager {
    static constexpr auto MODEL_COUNT
        = static_cast<std::size_t>(ModelId::Count);

    std::array<std::shared_ptr<const zpg::graphics::Model>, MODEL_COUNT> models;

    auto load(ModelId id, const zpg::graphics::MeshData& mesh)
        -> std::expected<void, std::string>;

  public:
    static auto instance() -> ModelManager&;

    auto preload() -> std::expected<void, std::string>;

    [[nodiscard]] auto get(ModelId id) const
        -> const std::shared_ptr<const zpg::graphics::Model>&;

    auto clear() -> void;
};
