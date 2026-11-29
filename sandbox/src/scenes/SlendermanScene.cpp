#include "ModelManager.hpp"
#include "SceneBuilder.hpp"
#include "zpg/graphics/Light.hpp"
#include "zpg/graphics/Material.hpp"
#include "zpg/graphics/Rotation.hpp"
#include "zpg/graphics/Scale.hpp"
#include "zpg/graphics/ShaderProgram.hpp"
#include "zpg/graphics/Skybox.hpp"
#include "zpg/graphics/SpotLight.hpp"
#include "zpg/graphics/Texture.hpp"
#include "zpg/graphics/Translation.hpp"
#include "zpg/utils/poissonDisk.hpp"
#include <memory>
#include <random>
#include <ranges>
#include <string_view>

constinit const std::array<std::string_view, 6> skybox_faces{
  "assets/textures/night_skybox/posx.png",
  "assets/textures/night_skybox/negx.png",
  "assets/textures/night_skybox/posy.png",
  "assets/textures/night_skybox/negy.png",
  "assets/textures/night_skybox/posz.png",
  "assets/textures/night_skybox/negz.png"
};

auto SceneBuilder::create_slenderman_scene(
    // NOLINTNEXTLINE
    const std::shared_ptr<zg::ShaderProgram>& skybox_program,
    const std::shared_ptr<zg::ShaderProgram>& shader_program,
    const std::shared_ptr<zg::ShaderProgram>& fixed_shader_program
) -> std::unique_ptr<zc::Scene> {
    auto scene = std::make_unique<zc::Scene>();
    scene->register_lighting_program(shader_program);

    scene->set_skybox(
        std::make_unique<zg::Skybox>(*zg::Skybox::create(
            skybox_program, model(ModelId::Skybox), skybox_faces
        ))
    );

    auto terrain_texture = zg::load_texture("assets/textures/grass.png");

    scene->add_object(model(ModelId::Slenderman), shader_program)
        .set_material(zpg::graphics::materials::slenderman)
        .add_transformation(zg::Translation{{-0.5f, -0.f, 0.f}})
        .add_transformation(zg::Rotation{{0.f, 1.f, 0.f}, 0.f})
        .add_transformation(zg::Scale{2.f});

    auto& terrain
        = scene
              ->add_object(
                  model(ModelId::Terrain), shader_program, terrain_texture
              )
              .set_material(zg::materials::grass);

    terrain.add_transformation(zg::Translation{0.f, -2.f, 0.f})
        .add_transformation(zg::Scale{1.f});

    add_signature(scene, fixed_shader_program);

    scene->set_ambient_light(glm::vec3{0.2f});

    scene->create_flashlight(
        zg::SpotLight{
          .intensity = 1.7f,
          .quadratic = 0.001f,
          .inner_angle = 29.f,
          .outer_angle = 32.f,
          .falloff = zg::SpotFalloff::Focused,
        }
    );

    auto points
        = zpg::utils::poisson_disk(666, {-30, -30}, glm::vec2{30, 30}, 5.5f);
    auto bush_points
        = zpg::utils::poisson_disk(667, {-30, -30}, glm::vec2{30, 30}, 4.f);

    std::mt19937 random{666};
    std::uniform_real_distribution<float> rotation{0.f, 360.f};
    std::uniform_real_distribution<float> scale{0.8f, 1.2f};

    auto& forest_group = scene->add_group();
    auto& bush_group = scene->add_group();

    for (glm::vec2 p : std::views::take(points, 76)) {
        auto& tree_group = forest_group.add_group();
        const float tree_scale = scale(random);

        tree_group.add_transformation(zg::Translation{{p.x, -1.f, p.y}});

        tree_group.add_object(model(ModelId::TreeColored), shader_program)
            .set_material(zg::materials::wood)
            .add_transformation(zg::Translation{{0, -1, 0}})
            .add_transformation(zg::Rotation{{0.f, 1.f, 0.f}, rotation(random)})
            .add_transformation(
                zg::Scale{
                  {2.3f * tree_scale, 5.f * tree_scale, 2.3f * tree_scale}
                }
            );
    }

    for (glm::vec2 p : std::views::take(bush_points, 100)) {
        const float bush_scale = scale(random);

        bush_group.add_object(model(ModelId::BushColored), shader_program)
            .set_material(zg::materials::wood)
            .add_transformation(zg::Translation{{p.x, -2.f, p.y}})
            .add_transformation(zg::Scale{2.f * bush_scale})
            .add_transformation(zg::Rotation{{0, 1, 0}, rotation(random)});
    }

    return scene;
}
