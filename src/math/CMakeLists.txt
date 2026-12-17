cmake_minimum_required(VERSION 3.16)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(math LANGUAGES CXX)

add_library(${PROJECT_NAME} STATIC
  src/math.cpp
  src/vector.cpp
  src/vec_cal.cpp
  src/vector_base.cpp
  src/vector_storage.cpp
  src/vector_view.cpp
  src/vector_view_access.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(${PROJECT_NAME} PUBLIC
  vtb::defs
  vtb::geometry
)

add_library(vtb::${PROJECT_NAME} ALIAS ${PROJECT_NAME})