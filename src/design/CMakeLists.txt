cmake_minimum_required(VERSION 3.16)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(design LANGUAGES CXX)

add_library(${PROJECT_NAME} STATIC
  src/singleton.cpp
  src/crtp.cpp
  src/data_access.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(${PROJECT_NAME} PUBLIC
)

add_library(vtb::${PROJECT_NAME} ALIAS ${PROJECT_NAME})