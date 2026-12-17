cmake_minimum_required(VERSION 3.12)
project(main)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


add_library(EngineLibrary)


find_package(fmt REQUIRED)
find_package(SDL3 REQUIRED)
find_package(assimp REQUIRED)


target_sources(EngineLibrary
  PRIVATE
  ./src/glad/glad.c

  ./src/Engine.cpp
  ./src/core/Window.cpp
  ./src/context/Context.cpp


  PUBLIC
  FILE_SET headers
  TYPE HEADERS
  BASE_DIRS
  ./src
  ./lib/spdlog/include/
  FILES
  ./src/glad/glad.h

  ./src/Engine.hpp

  ./src/logger/Logger.hpp
  ./src/error/Exception.hpp

  ./src/WindowConfig.hpp
  ./src/ContextConfig.hpp

  ./src/core/Window.hpp
  ./src/context/Context.hpp

)

add_executable(main
  main.cpp
)


target_link_libraries(main 
  PRIVATE 
  EngineLibrary
  fmt
  SDL3
  assimp


)
