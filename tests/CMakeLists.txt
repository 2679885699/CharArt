file(GLOB_RECURSE TEST_SOURCES "*.cpp")
file(GLOB_RECURSE SOURCE_FILES "../src/CharArt/*.cpp")
add_executable(${PROJECT_NAME}_tests ${TEST_SOURCES} ${SOURCE_FILES})

target_link_libraries(${PROJECT_NAME}_tests PRIVATE gtest gtest_main OpenGL::GL glfw imgui stb)
target_include_directories(${PROJECT_NAME}_tests PRIVATE ../src/CharArt ../src/CharArt/Canvas ../src/CharArt/Entities)

add_dependencies(${PROJECT_NAME}_tests gtest gtest_main)

add_test(NAME ${PROJECT_NAME}_tests COMMAND ${PROJECT_NAME}_tests)