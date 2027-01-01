cmake_minimum_required(VERSION 3.23)
project(main)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(glfw3 REQUIRED)

set(CMAKE_CXX_STANDARD 23)
add_compile_options(-Wall -Wextra -O2 -march=native )

add_library(EngineLibrary)
target_sources(EngineLibrary
  PRIVATE

  ./src/Engine.cpp
  ./src/glad/glad.c

  ./src/time/Time.cpp

  ./src/core/Window.cpp
  ./src/core/Renderer.cpp

  ./src/scene/SceneInterface.cpp

  ./src/event/Event.cpp

  ./src/graphics/gl/GLVertexArray.cpp
  ./src/graphics/gl/GLBuffer.cpp
  ./src/graphics/gl/GLShader.cpp
  ./src/graphics/gl/GLProgram.cpp
  ./src/graphics/ShaderProgram.cpp

  ./src/camera/CameraOrbital.cpp
  ./src/camera/CameraFPS.cpp
  ./src/camera/Frustum.cpp
  ./src/graphics/Model.cpp
  ./src/graphics/Mesh.cpp
  ./src/graphics/Texture.cpp
  ./src/resource/Loader_Model.cpp
  ./src/resource/Loader_ShaderProgram.cpp

  ./src/resource/BasicResource.cpp


  PUBLIC
  FILE_SET headers
  TYPE HEADERS
  BASE_DIRS
  ./src/
  ./lib/math/include/
  ./lib/stb/include/
  FILES
  
  ./src/Engine.hpp
  ./src/glad/glad.h

  ./src/time/Time.hpp

  ./src/logger/Logger.hpp

  ./src/WindowConfig.hpp

  ./src/core/Window.hpp
  
  ./src/error/Exception.hpp
  ./src/error/GLFW_Error.hpp

  ./src/scene/SceneInterface.hpp

  ./src/event/EventInterface.hpp
  ./src/event/Event.hpp
  ./src/event/EventDispatcher.hpp
  ./src/event/KeyEvent.hpp


  ./src/graphics/gl/GLVertexArray.hpp
  ./src/graphics/gl/GLBuffer.hpp
  ./src/graphics/gl/GLShader.hpp
  ./src/graphics/gl/GLProgram.hpp
  ./src/graphics/ShaderProgram.hpp
  
)

add_executable(main

  ./main.cpp
)

target_include_directories(main PRIVATE
  "./lib/math/include/"
  "./lib/stb/include"
)

target_link_libraries(main PRIVATE
  EngineLibrary
  GL 
  glfw
  fmt
  assimp
  xxhash
)
