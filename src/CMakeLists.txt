FILE(GLOB_RECURSE SOURCES "*.cpp")
add_executable(${PROJECT_NAME} ${SOURCES})

target_link_libraries(${PROJECT_NAME} PRIVATE OpenGL::GL glfw imgui stb)
target_include_directories(${PROJECT_NAME} PRIVATE CharArt CharArt/Canvas CharArt/Entities UI)

add_dependencies(${PROJECT_NAME} imgui glfw copy_resources)