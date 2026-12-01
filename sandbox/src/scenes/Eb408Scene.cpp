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

using zg::load_texture;
} // namespace

// NOLINTNEXTLINE
auto SceneBuilder::create_eb408_scene(
    // NOLINTNEXTLINE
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

    auto& room_object = room.add_object(
        model(ModelId::Eb408Room), shader_program, room_texture
    );
    scene->make_interactable(
        room_object, [](const zc::InteractionEvent&) -> bool { return false; }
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
        std::vector<std::shared_ptr<MovingChair>> moving;
    };

    const auto interaction = std::make_shared<Interaction>();

    const auto spawn
        = [scene_ptr = scene.get(), shader_program, chair_texture, interaction](
              glm::vec3 position,
              std::optional<glm::vec3> destination = std::nullopt
          ) -> zc::InteractionId {
        auto translation = std::make_unique<zg::Translation>(position);
        auto* translation_ptr = translation.get();

        auto& chair = scene_ptr->add_object(
            model(ModelId::OrangeChair), shader_program, chair_texture
        );

        chair.add_transformation(std::move(translation))
            .add_transformation(zg::Rotation{'x', -90.f})
            .add_transformation(zg::Rotation{'z', -90.f});

        if (!destination) {
            return zc::NO_INTERACTION;
        }

        auto state = std::make_shared<MovingChair>(MovingChair{
          .translation = translation_ptr, .a = position, .b = *destination
        });

        const auto id = scene_ptr->make_interactable(
            chair,
            [state, interaction](const zc::InteractionEvent& event) -> bool {
                if (event.mode != zc::ClickMode::Select) {
                    return false;
                }

                interaction->first_point.reset();
                state->paused = !state->paused;

                std::println(
                    "Chair {}: {}",
                    static_cast<unsigned>(event.id),
                    state->paused ? "paused" : "moving"
                );

                return true;
            }
        );

        interaction->moving.push_back(std::move(state));

        return id;
    };

    scene->set_click_handler(
        [interaction, spawn, scene_ptr = scene.get()](
            zc::ClickMode mode, GLuint id, std::optional<glm::vec3> world
        ) -> void {
            switch (mode) {
                case zc::ClickMode::Select: {
                    interaction->first_point.reset();

                    if (id != 0) {
                        std::println("Selected object {}", id);
                    }

                    return;
                }

                case zc::ClickMode::Insert: {
                    interaction->first_point.reset();

                    if (!world) {
                        return;
                    }

                    spawn(*world);

                    return;
                }

                case zc::ClickMode::Move: {
                    if (!world) {
                        interaction->first_point.reset();
                        return;
                    }

                    if (!interaction->first_point) {
                        interaction->first_point = *world;

                        return;
                    }

                    const auto a = *interaction->first_point;
                    const auto b = *world;

                    if (glm::distance(a, b) < 0.01f) {
                        std::println("Choose a point at least 0.01 units away");

                        return;
                    }

                    if (!scene_ptr->can_allocate_interaction()) {
                        interaction->first_point.reset();

                        return;
                    }

                    const auto chair_id = spawn(a, b);

                    interaction->first_point.reset();

                    std::println(
                        "Moving chair {};", static_cast<unsigned>(chair_id)
                    );

                    return;
                }
            }
        }
    );

    scene->set_update([interaction](float dt) -> void {
        for (auto& chair : interaction->moving) {
            chair->update(dt);
        }
    });

    return scene;
}
