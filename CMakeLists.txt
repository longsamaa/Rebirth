cmake_minimum_required(VERSION 3.25)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/external/vcpkg/scripts/buildsystems/vcpkg.cmake"
        CACHE STRING "vcpkg toolchain file")
endif()

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/vcpkg/scripts/buildsystems/vcpkg.cmake")
    message(FATAL_ERROR "vcpkg submodule missing. Run: git submodule update --init --recursive")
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
    src/platform/sdl_context.hpp
    src/platform/sdl_context.cpp
    src/platform/window.hpp
    src/platform/window.cpp
    src/render/renderer.hpp
    src/render/renderer.cpp
)

add_executable(rebirth ${REBIRTH_SOURCES})

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/src PREFIX "src" FILES ${REBIRTH_SOURCES})

target_include_directories(rebirth PRIVATE
    src
    ${Stb_INCLUDE_DIR}
    ${MINIAUDIO_INCLUDE_DIR}
)

target_link_libraries(rebirth PRIVATE
    bgfx::bgfx
    bgfx::bx
    bgfx::bimg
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
