cmake_minimum_required(VERSION 3.23)
project(main)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(glfw3 REQUIRED)

add_library(EngineLibrary)
target_sources(EngineLibrary
  PRIVATE

  ./src/Engine.cpp
  ./src/glad/glad.c
  

  ./src/core/Window.cpp

  PUBLIC
  FILE_SET headers
  TYPE HEADERS
  BASE_DIRS
  ./src/
  FILES
  
  ./src/Engine.hpp
  ./src/glad/glad.h

  ./src/logger/Logger.hpp

  ./src/WindowConfig.hpp

  ./src/core/Window.hpp
  
  ./src/error/Exception.hpp
  ./src/error/GLFW_Error.hpp
  

)

add_executable(main

  ./main.cpp
)


target_link_libraries(main PRIVATE
  EngineLibrary
  GL 
  glfw
  fmt
)
