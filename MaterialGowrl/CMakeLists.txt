cmake_minimum_required(VERSION 3.16)
project(MaterialGowrl LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)

set(IMGUI_DIR      ${CMAKE_CURRENT_LIST_DIR}/includes/imgui)
set(IMNODEFLOW_DIR ${CMAKE_CURRENT_LIST_DIR}/includes/ImNodeFlow)

include(FetchContent)

# Disable GLFW extras before fetching
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(glfw
    GIT_REPOSITORY "https://github.com/glfw/glfw.git"
    GIT_TAG        "3.3.8"
)
FetchContent_MakeAvailable(glfw)

FetchContent_Declare(imgui
    GIT_REPOSITORY "https://github.com/ocornut/imgui.git"
    GIT_TAG        "docking"
    SOURCE_DIR     ${IMGUI_DIR}
)
FetchContent_MakeAvailable(imgui)

FetchContent_Declare(ImNodeFlow
    GIT_REPOSITORY "https://github.com/Fattorino/ImNodeFlow.git"
    GIT_TAG        "master"
    SOURCE_DIR     ${IMNODEFLOW_DIR}
)
FetchContent_MakeAvailable(ImNodeFlow)

list(APPEND IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/misc/cpp/imgui_stdlib.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

list(APPEND IMNODEFLOW_SOURCES
    ${IMNODEFLOW_DIR}/src/ImNodeFlow.cpp
)

file(GLOB_RECURSE PROJECT_SOURCE_FILES 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp" 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
)

file(GLOB_RECURSE PROJECT_NODE_FILES 
    "${CMAKE_CURRENT_SOURCE_DIR}/nodes/*.cpp" 
    "${CMAKE_CURRENT_SOURCE_DIR}/nodes/*.h"
)

source_group("Source Files\\MatGowrl" FILES ${PROJECT_SOURCE_FILES})
source_group("Source Files\\MatGowrl\\Nodes" FILES ${PROJECT_NODE_FILES})

# Add files to your target

find_package(OpenGL REQUIRED)

add_executable(MaterialGowrl
    ${PROJECT_SOURCE_FILES}
    ${PROJECT_NODE_FILES}
    glad/src/glad.c
    ${IMGUI_SOURCES}
    ${IMNODEFLOW_SOURCES}
)

target_include_directories(MaterialGowrl PRIVATE
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
    ${IMNODEFLOW_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/includes
    ${CMAKE_CURRENT_SOURCE_DIR}/nodes
    ${CMAKE_CURRENT_SOURCE_DIR}/glad/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_definitions(MaterialGowrl PRIVATE
    IMGUI_DEFINE_MATH_OPERATORS
    IMGUI_EXTRA_MATH_IMPLEMENT_INLINE_OPERATORS
)

target_link_libraries(MaterialGowrl PRIVATE OpenGL::GL glfw)
set_property(TARGET MaterialGowrl PROPERTY CXX_STANDARD 17)