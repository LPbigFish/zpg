#include "../SceneBuilder.hpp"
#include "zpg/graphics/Rotation.hpp"
#include "zpg/graphics/Scale.hpp"
#include "zpg/graphics/Texture.hpp"
#include "zpg/graphics/Translation.hpp"
#include <cmath>
#include <memory>
#include <optional>
#include <print>
#include <utility>
#include <vector>

namespace {
struct MovingChair {
    GLuint id;
    zg::Translation* translation;
    glm::vec3 a;
    glm::vec3 b;
    float phase{0.f};
    bool paused{false};

    auto update(float dt) -> void {
        if (paused || dt <= 0.f) {
            return;
        }
        phase = std::fmod(phase + (dt / 2.f), 2.f);
        const auto t = phase <= 1.f ? phase : 2.f - phase;
        translation->change_translation(a + t * (b - a));
    }
};

[[nodiscard]] auto load_texture(const std::string& path)
    -> std::shared_ptr<zg::Texture> {
    auto texture = zg::Texture::create(path);
    if (!texture) {
        std::println(stderr, "Failed to load texture: {}", texture.error());
        return nullptr;
    }
    return std::make_shared<zg::Texture>(std::move(*texture));
}
} // namespace

auto SceneBuilder::create_eb408_scene(
    const std::shared_ptr<zg::ShaderProgram>& shader_program,
    const std::shared_ptr<zg::ShaderProgram>& fixed_shader_program
) -> std::unique_ptr<zc::Scene> {
    auto scene = std::make_unique<zc::Scene>();

    const auto room_texture = load_texture("assets/textures/eb408/T_EB408.png");
    const auto chair_texture
        = load_texture("assets/textures/eb408/T_OrangeChair_BaseColor.png");
    const auto table_texture
        = load_texture("assets/textures/eb408/T_Table_BaseColor.png");
    const auto whiteboard_texture
        = load_texture("assets/textures/eb408/T_Whiteboard_BaseColor_Text.png");
    const auto door_texture = load_texture("assets/textures/door.png");

    if (!room_texture || !chair_texture || !table_texture || !whiteboard_texture
        || !door_texture) {
        return scene;
    }

    auto& room = scene->add_group();

    room.add_transformation(zg::Translation{0, -0.55f, 0})
        .add_transformation(zg::Rotation{'x', -90});

    const auto room_id = static_cast<GLuint>(
        room.add_object(model(ModelId::Eb408Room), shader_program, room_texture)
            .get_id()
    );

    /* for (int col = 0; col < 3; ++col) {
        for (int row = 0; row < 6; ++row) {
            room.add_object(
                    model(ModelId::OrangeChair), shader_program, chair_texture
            )
                .add_transformation(
                    zg::Translation{
                      {(1.6f * static_cast<float>(col)) - 1.f,
                       (0.9f * static_cast<float>(row)) - 5.4f,
                       0.f}
                    }
                )
                .add_transformation(zg::Rotation{'z', -90.f});
        }
    } */

    for (int col = 0; col < 3; ++col) {
        for (int row = 0; row < 3; ++row) {
            room.add_object(
                    model(ModelId::Table), shader_program, table_texture
            )
                .add_transformation(
                    zg::Translation{
                      {(1.6f * static_cast<float>(col)) - 1.6f,
                       (1.8f * static_cast<float>(row)) - 4.95f,
                       0.f}
                    }
                )
                .add_transformation(zg::Rotation{'z', -90.f});
        }
    }

    room.add_object(
            model(ModelId::Whiteboard), shader_program, whiteboard_texture
    )
        .add_transformation(zg::Translation{-3.75f, -2.f, 0.f});

    auto& door_group = scene->add_group();

    door_group.add_transformation(zg::Translation{0.f, -0.55f, -2.f})
        .add_transformation(zg::Translation{-2.43f, 0.f, 9.8f})
        .add_transformation(zg::Scale{1.f, 1.f, -1.f});

    door_group
        .add_object(model(ModelId::DoorFrame), shader_program, door_texture)
        .add_transformation(zg::Rotation{'x', -90.f})
        .add_transformation(zg::Scale{1.f, -1.f, 1.f})
        .add_transformation(zg::Scale{0.01f})
        .add_transformation(zg::Translation{0.f, 0.f, 0.f});

    door_group.add_object(model(ModelId::Door), shader_program, door_texture)
        .add_transformation(zg::Rotation{'x', -90.f})
        .add_transformation(zg::Scale{0.01f, -0.01f, 0.01f});

    add_signature(scene, fixed_shader_program);

    struct Interaction {
        std::optional<glm::vec3> first_point;
        std::vector<MovingChair> moving;
    };

    const auto interaction = std::make_shared<Interaction>();

    const auto spawn = [scene_ptr = scene.get(), shader_program, chair_texture](
                           glm::vec3 position
                       ) -> std::pair<GLuint, zg::Translation*> {
        auto translation = std::make_unique<zg::Translation>(position);
        auto* translation_ptr = translation.get();
        auto& chair = scene_ptr->add_object(
            model(ModelId::OrangeChair), shader_program, chair_texture
        );
        chair.add_transformation(std::move(translation))
            .add_transformation(zg::Rotation{'x', -90.f})
            .add_transformation(zg::Rotation{'z', -90.f});
        return {static_cast<GLuint>(chair.get_id()), translation_ptr};
    };

    scene->set_click_handler(
        [interaction, spawn, room_id](
            zc::ClickMode mode, GLuint id, std::optional<glm::vec3> world
        ) -> void {
            if (mode == zc::ClickMode::Select) {
                interaction->first_point.reset();
                if (id != 0) {
                    std::println("Selected object {}", id);
                }
                for (auto& chair : interaction->moving) {
                    if (chair.id == id) {
                        chair.paused = !chair.paused;
                        std::println(
                            "Chair {}: {}",
                            id,
                            chair.paused ? "paused" : "moving"
                        );
                        break;
                    }
                }
                return;
            }

            if (!world) {
                interaction->first_point.reset();
                return;
            }
            if (id != room_id) {
                return;
            }
            if (!zg::DrawableObject::can_allocate_pick_id()) {
                interaction->first_point.reset();
                std::println("Cannot insert: all 255 stencil IDs are used");
                return;
            }
            if (mode == zc::ClickMode::Insert) {
                interaction->first_point.reset();
                const auto [chair_id, translation] = spawn(*world);
                std::println("Inserted chair {}", chair_id);
                return;
            }
            if (!interaction->first_point) {
                interaction->first_point = world;
                std::println(
                    "First point selected; click a different room point"
                );
                return;
            }
            if (glm::distance(*interaction->first_point, *world) < 0.01f) {
                std::println("Choose a point at least 0.01 units away");
                return;
            }

            const auto [chair_id, translation]
                = spawn(*interaction->first_point);
            interaction->moving.push_back(
                {chair_id, translation, *interaction->first_point, *world}
            );
            interaction->first_point.reset();
            std::println(
                "Moving chair {}; P and click to pause/resume", chair_id
            );
        }
    );
    scene->set_update([interaction](float dt) -> void {
        for (auto& chair : interaction->moving) {
            chair.update(dt);
        }
    });

    return scene;
}
