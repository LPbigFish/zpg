#include "../SceneBuilder.hpp"
#include "zpg/graphics/Translation.hpp"
#include <memory>

auto SceneBuilder::create_specular_scene(
    const std::shared_ptr<zg::ShaderProgram>& wrong_program,
    const std::shared_ptr<zg::ShaderProgram>& right_program,
    const std::shared_ptr<zg::ShaderProgram>& fixed_shader_program
) -> std::unique_ptr<zc::Scene> {
    auto scene = std::make_unique<zc::Scene>();
    for (const auto& program : {wrong_program, right_program}) {
        program->set_shader_program();
        program->send("shininess", 1.f);
        program->send("lightPosition", 0.f, 0.f, -6.f);
        program->send("color", 0.85f, 0.25f, 0.15f);
        program->unset_shader_program();
    }

    auto add_ball
        = [&scene](
              const std::shared_ptr<zg::ShaderProgram>& program, float x
          ) -> void {
        scene->add_object(model(ModelId::SphereNormal), program)
            .add_transformation(zg::Translation{{x, 0.f, 0.f}});
    };

    add_ball(wrong_program, -1.6f);
    add_ball(right_program, 1.6f);

    scene->get_camera().set_position({0.f, 0.f, 5.f});

    add_signature(scene, fixed_shader_program);

    return scene;
}
