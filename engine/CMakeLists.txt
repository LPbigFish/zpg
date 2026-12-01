add_library(
  zpg_engine STATIC
  src/core/GLFWContext.cpp
  src/core/InputManager.cpp
  src/core/InteractionRegistry.cpp
  src/core/PixelHit.cpp
  src/core/Window.cpp
  src/graphics/Model.cpp
  src/graphics/Rotation.cpp
  src/graphics/RotationRepeat.cpp
  src/graphics/Scale.cpp
  src/graphics/Shader.cpp
  src/graphics/ShaderProgram.cpp
  src/graphics/LightSender.cpp
  src/graphics/TransformationComposite.cpp
  src/graphics/Translation.cpp
  src/graphics/VertexArray.cpp
  src/graphics/VertexBuffer.cpp
  src/graphics/Transformation.cpp
  src/graphics/SceneNode.cpp
  src/core/Scene.cpp
  src/graphics/DrawableObject.cpp
  src/graphics/Group.cpp
  src/core/Renderer.cpp
  src/core/Camera.cpp
  src/utils/poisonDisk.cpp
  src/utils/Time.cpp
  src/graphics/Texture.cpp
  src/graphics/Skybox.cpp)
add_library(ZPG::Engine ALIAS zpg_engine)

target_include_directories(zpg_engine PUBLIC include)
target_compile_definitions(zpg_engine PRIVATE GLFW_INCLUDE_NONE)
target_link_libraries(
  zpg_engine
  PUBLIC glm::glm glad
  PRIVATE glfw stb_image)
zpg_configure_target(zpg_engine)
