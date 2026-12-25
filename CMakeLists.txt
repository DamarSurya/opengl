cmake_minimum_required(VERSION 3.23)
project(main)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(glfw3 REQUIRED)

set(CMAKE_CXX_STANDARD 23)
add_compile_options(-Wall -Wextra)

add_library(EngineLibrary)
target_sources(EngineLibrary
  PRIVATE

  ./src/Engine.cpp
  ./src/glad/glad.c

  ./src/time/Time.cpp

  ./src/core/Window.cpp

  ./src/scene/SceneInterface.cpp

  ./src/event/Event.cpp

  ./src/graphics/GLVertexArray.cpp
  ./src/graphics/GLBuffer.cpp
  ./src/graphics/GLShader.cpp
  ./src/graphics/GLProgram.cpp
  ./src/graphics/ShaderProgram.cpp

  ./src/camera/CameraOrbital.cpp
  ./src/graphics/Model.cpp

  PUBLIC
  FILE_SET headers
  TYPE HEADERS
  BASE_DIRS
  ./src/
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


  ./src/graphics/GLVertexArray.hpp
  ./src/graphics/GLBuffer.hpp
  ./src/graphics/GLShader.hpp
  ./src/graphics/GLProgram.hpp
  ./src/graphics/ShaderProgram.hpp
  
  

)

add_executable(main

  ./main.cpp
)


target_link_libraries(main PRIVATE
  EngineLibrary
  GL 
  glfw
  fmt
  assimp

  -fsanitize=address
  -g
)
