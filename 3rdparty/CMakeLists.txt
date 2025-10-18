# glfw
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
add_subdirectory(glfw)

# imgui
FILE(GLOB IMGUI_SOURCES
    "imgui/*.cpp"
    "imgui/backends/imgui_impl_glfw.cpp"
    "imgui/backends/imgui_impl_opengl3.cpp"
    "imgui/misc/cpp/imgui_stdlib.cpp"
)
add_library(imgui STATIC ${IMGUI_SOURCES})
target_link_libraries(imgui PRIVATE OpenGL::GL glfw)
target_include_directories(imgui PUBLIC imgui)

# gtest
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
add_subdirectory(googletest)

# stb
add_library(stb INTERFACE)
target_include_directories(stb INTERFACE stb)