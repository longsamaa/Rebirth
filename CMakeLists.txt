cmake_minimum_required(VERSION 3.25)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/external/vcpkg/scripts/buildsystems/vcpkg.cmake"
        CACHE STRING "vcpkg toolchain file")
endif()

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/vcpkg/scripts/buildsystems/vcpkg.cmake"
   OR NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/cute_headers/cute_aseprite.h")
    message(FATAL_ERROR "Submodules missing. Run: git submodule update --init --recursive")
endif()

project(Rebirth VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

find_package(bgfx CONFIG REQUIRED)
find_package(SDL3 CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(EnTT CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(Stb REQUIRED)
find_path(MINIAUDIO_INCLUDE_DIR miniaudio.h REQUIRED)

set(REBIRTH_SOURCES
    src/main.cpp
    src/application/app.hpp
    src/application/app.cpp
    src/application/config.hpp
    src/application/config.cpp
    src/core/file.hpp
    src/core/file.cpp
    src/platform/sdl_context.hpp
    src/platform/sdl_context.cpp
    src/platform/window.hpp
    src/platform/window.cpp
    src/render/core/bgfx_context.hpp
    src/render/core/bgfx_context.cpp
    src/render/core/renderer.hpp
    src/render/core/renderer.cpp
    src/render/batch/draw_call.hpp
    src/render/batch/draw_call.cpp
    src/render/batch/render_layer.hpp
    src/render/batch/render_layer.cpp
    src/render/resources/texture.hpp
    src/render/resources/texture.cpp
    src/render/resources/shader_program.hpp
    src/render/resources/shader_program.cpp
    src/render/resources/uniform.hpp
    src/render/resources/uniform.cpp
    src/render/batch/camera2d.hpp
    src/render/batch/camera2d.cpp
    src/render/sprite/sprite_sheet.hpp
    src/render/sprite/sprite_sheet.cpp
    src/render/sprite/sprite_animator.hpp
    src/render/sprite/sprite_animator.cpp
    src/render/sprite/tileset.hpp
    src/render/sprite/tileset.cpp
    src/third_party/cute_aseprite_impl.cpp
    src/resource/resource_manager.hpp
    src/resource/resource_manager.cpp
    src/scene/scene.hpp
    src/scene/scene.cpp
    src/scene/scene_manager.hpp
    src/scene/scene_manager.cpp
    src/scene/scenes/test_scene.hpp
    src/scene/scenes/test_scene.cpp
    src/scene/components.hpp
    src/scene/systems/sprite_system.hpp
    src/scene/systems/sprite_system.cpp
    src/scene/systems/tilemap_system.hpp
    src/scene/systems/tilemap_system.cpp
)

set(REBIRTH_ASSET_DIR "${CMAKE_CURRENT_SOURCE_DIR}/assets")
set(REBIRTH_SHADER_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/shaders")
set(REBIRTH_SHADER_OUT_DIR "${REBIRTH_ASSET_DIR}/shaders/bin")
set(REBIRTH_VARYING_DEF "${REBIRTH_SHADER_SRC_DIR}/varying.def.sc")

set(REBIRTH_VERTEX_SHADERS
    ${REBIRTH_SHADER_SRC_DIR}/vs_sprite.sc
)

set(REBIRTH_FRAGMENT_SHADERS
    ${REBIRTH_SHADER_SRC_DIR}/fs_sprite.sc
)

if(NOT COMMAND bgfx_compile_shaders)
    message(FATAL_ERROR "bgfx_compile_shaders not found: install bgfx with the 'tools' feature for the host triplet")
endif()

bgfx_compile_shaders(
    TYPE VERTEX
    SHADERS ${REBIRTH_VERTEX_SHADERS}
    VARYING_DEF ${REBIRTH_VARYING_DEF}
    OUTPUT_DIR ${REBIRTH_SHADER_OUT_DIR}
    OUT_FILES_VAR REBIRTH_VERTEX_SHADER_BINS
)

bgfx_compile_shaders(
    TYPE FRAGMENT
    SHADERS ${REBIRTH_FRAGMENT_SHADERS}
    VARYING_DEF ${REBIRTH_VARYING_DEF}
    OUTPUT_DIR ${REBIRTH_SHADER_OUT_DIR}
    OUT_FILES_VAR REBIRTH_FRAGMENT_SHADER_BINS
)

add_custom_target(rebirth_shaders ALL
    DEPENDS ${REBIRTH_VERTEX_SHADER_BINS} ${REBIRTH_FRAGMENT_SHADER_BINS}
    SOURCES ${REBIRTH_VERTEX_SHADERS} ${REBIRTH_FRAGMENT_SHADERS} ${REBIRTH_VARYING_DEF}
)
source_group("shaders" FILES ${REBIRTH_VERTEX_SHADERS} ${REBIRTH_FRAGMENT_SHADERS} ${REBIRTH_VARYING_DEF})

add_executable(rebirth ${REBIRTH_SOURCES})
add_dependencies(rebirth rebirth_shaders)

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/src PREFIX "src" FILES ${REBIRTH_SOURCES})

target_compile_definitions(rebirth PRIVATE
    REBIRTH_ASSET_DIR="${REBIRTH_ASSET_DIR}"
)

target_include_directories(rebirth PRIVATE
    src
)

target_include_directories(rebirth SYSTEM PRIVATE
    ${Stb_INCLUDE_DIR}
    ${MINIAUDIO_INCLUDE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/external/cute_headers
)

if(MSVC)
    set_source_files_properties(src/third_party/cute_aseprite_impl.cpp PROPERTIES COMPILE_OPTIONS "/W0")
else()
    set_source_files_properties(src/third_party/cute_aseprite_impl.cpp PROPERTIES COMPILE_OPTIONS "-w")
endif()

target_link_libraries(rebirth PRIVATE
    bgfx::bgfx
    bgfx::bx
    bgfx::bimg
    bgfx::bimg_decode
    SDL3::SDL3
    imgui::imgui
    EnTT::EnTT
    glm::glm
    spdlog::spdlog
    nlohmann_json::nlohmann_json
)

if(MSVC)
    target_compile_options(rebirth PRIVATE /W4 /permissive- /Zc:__cplusplus /Zc:preprocessor)
    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT rebirth)
    set_target_properties(rebirth PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")
else()
    target_compile_options(rebirth PRIVATE -Wall -Wextra)
endif()
