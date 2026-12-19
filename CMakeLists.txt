cmake_minimum_required(VERSION 3.16)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(vertebra LANGUAGES CXX)

add_subdirectory(src/control)
add_subdirectory(src/design)
add_subdirectory(src/generator)
add_subdirectory(src/math)
add_subdirectory(src/defs)
add_subdirectory(src/geometry)
add_subdirectory(src/tools)
add_subdirectory(src/matrix)

add_library(${PROJECT_NAME} STATIC
  src/vertebra.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(${PROJECT_NAME} PUBLIC
  vtb::control
  vtb::design
  vtb::generator
  vtb::math
  vtb::defs
  vtb::geometry
  vtb::tools
  vtb::matrix
)