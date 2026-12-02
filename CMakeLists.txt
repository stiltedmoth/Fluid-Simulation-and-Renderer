cmake_minimum_required(VERSION 4.0)
project(FluidSim VERSION 0.1.0 LANGUAGES C CXX)

add_executable(FluidSim src/main.cpp src/renderer/Renderer.cpp src/simulation/FluidSim.cpp)

set_property(TARGET FluidSim PROPERTY CXX_STANDARD 20)

#Dependencies
include(FetchContent)

find_package(Vulkan REQUIRED)
find_program(SLANGC_EXECUTABLE slangc HINTS $ENV{VULKAN_SDK}/Bin $ENV{VULKAN_SDK}/bin REQUIRED)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw
    GIT_TAG 3.5.1
)

FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm
    GIT_TAG 1.0.3
)

FetchContent_MakeAvailable(glfw)
FetchContent_MakeAvailable(glm)

target_include_directories(FluidSim PRIVATE ${Vulkan_INCLUDE_DIR})
target_link_libraries(FluidSim PRIVATE Vulkan::Vulkan glfw glm)

#Compile Shaders
function (add_slang_shader_target TARGET)
  cmake_parse_arguments ("SHADER" "" "" "SOURCES" ${ARGN})
  set (SHADERS_DIR ${CMAKE_CURRENT_LIST_DIR}/src/shaders)
  set (ENTRY_POINTS -entry vertMain -entry fragMain)
  add_custom_command (
          OUTPUT ${SHADERS_DIR}
          COMMAND ${CMAKE_COMMAND} -E make_directory ${SHADERS_DIR}
  )
  add_custom_command (
          OUTPUT ${SHADERS_DIR}/slang.spv
          COMMAND ${SLANGC_EXECUTABLE} ${SHADER_SOURCES} -target spirv -profile spirv_1_4 -emit-spirv-directly -fvk-use-entrypoint-name ${ENTRY_POINTS} -o slang.spv
          WORKING_DIRECTORY ${SHADERS_DIR}
          DEPENDS ${SHADERS_DIR} ${SHADER_SOURCES}
          COMMENT "Compiling Slang Shaders"
          VERBATIM
  )
  add_custom_target (${TARGET} DEPENDS ${SHADERS_DIR}/slang.spv)
endfunction()

#TODO: improve shader compilation
add_slang_shader_target(shader SOURCES ${CMAKE_CURRENT_LIST_DIR}/src/shaders/shader.slang)
add_dependencies(FluidSim shader)