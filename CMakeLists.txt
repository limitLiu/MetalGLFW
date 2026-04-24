cmake_minimum_required(VERSION 3.16)
project(MetalGLFW VERSION 1.0.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(MACOSX_BUNDLE_INFO_STRING "Metal Triangle Demo")
set(MACOSX_BUNDLE_GUI_IDENTIFIER "net.wu-chinese.MetalGLFW")
set(MACOSX_BUNDLE_BUNDLE_NAME "MetalGLFW")
set(MACOSX_BUNDLE_BUNDLE_VERSION "1.0.0")
set(MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0.0")

include(FetchContent)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
    GIT_SHALLOW TRUE
)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

#FetchContent_Declare(
#    metal-cpp
#    SOURCE_DIR ${CMAKE_SOURCE_DIR}/metal-cpp-cmake
#)

FetchContent_Declare(
    metal-cpp
    GIT_REPOSITORY https://github.com/crab-game-lab/metal-cpp-cmake
    GIT_TAG main
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.17.0
)

FetchContent_Declare(
    entt
    GIT_REPOSITORY https://github.com/skypjack/entt.git
    GIT_TAG v3.15.0
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(glfw metal-cpp spdlog entt)

add_executable(${PROJECT_NAME} MACOSX_BUNDLE
    src/main.cc
    src/RenderSystem.cc
    src/MetalImpl.cc
    src/Game.cc
    src/Input.cc
)

include_directories(${PROJECT_SOURCE_DIR}/include)

target_link_libraries(${PROJECT_NAME} PRIVATE
    glfw
    metal-cpp::metal-cpp
    spdlog::spdlog
    EnTT::EnTT
    "-framework Cocoa"
    "-framework CoreVideo"
)

set(METAL_SHADER ${CMAKE_SOURCE_DIR}/src/Shaders.metal)
set(METALLIB ${CMAKE_BINARY_DIR}/default.metallib)

add_custom_command(
    OUTPUT ${METALLIB}
    COMMAND xcrun -sdk macosx metal -c ${METAL_SHADER} -o ${CMAKE_BINARY_DIR}/Shaders.air
    COMMAND xcrun -sdk macosx metallib ${CMAKE_BINARY_DIR}/Shaders.air -o ${METALLIB}
    DEPENDS ${METAL_SHADER}
    COMMENT "Compiling Metal shaders"
)

add_custom_target(shaders ALL DEPENDS ${METALLIB})
add_dependencies(${PROJECT_NAME} shaders)

set_target_properties(${PROJECT_NAME} PROPERTIES
    MACOSX_BUNDLE TRUE
    RESOURCE "${METALLIB}"
)

target_sources(${PROJECT_NAME} PRIVATE ${METALLIB})
set_source_files_properties(${METALLIB} PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
