#pragma once

namespace zpg::graphics {

class ShaderProgram;
class LightContainer;

auto send_lights(ShaderProgram& program, const LightContainer& container)
    -> void;

} // namespace zpg::graphics
