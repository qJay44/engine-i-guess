include(./.env.cmake OPTIONAL RESULT_VARIABLE LOCAL_ENV)
message(STATUS "Local .env.cmake: ${LOCAL_ENV}")

cmake_minimum_required(VERSION 3.21)

set(CMAKE_COLOR_DIAGNOSTICS ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/Run)

project(MyProject VERSION 1.0)

# ===== System packages =========================================== #

find_package(Vulkan REQUIRED)
find_package(glslang REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

# ===== GLAD ====================================================== #

add_library(GLAD STATIC ${GLAD_PATH}/src/gl.c)
message(STATUS "${GLAD_PATH}")
target_include_directories(GLAD PUBLIC ${GLAD_PATH}/include)

# ===== Main ====================================================== #

file(GLOB_RECURSE SOURCES ${PROJECT_SOURCE_DIR}/src/*.cpp)
add_executable(${PROJECT_NAME} ${SOURCES})

target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)

target_precompile_headers(${PROJECT_NAME} PRIVATE ${PROJECT_SOURCE_DIR}/src/pch.hpp)

target_include_directories(${PROJECT_NAME} PRIVATE
  ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(${PROJECT_NAME} PRIVATE
  Vulkan::Vulkan
  glslang::glslang
  glslang::SPIRV
  glslang::glslang-default-resource-limits
  glfw
  glm::glm
  GLAD
)

if(MINGW)
  target_link_libraries(MyProject PRIVATE stdc++exp)
endif()

if (UNIX)
  target_link_libraries(${PROJECT_NAME} PRIVATE m) # math library
endif()

