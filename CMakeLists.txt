cmake_minimum_required(VERSION 3.31.0)
project(hello_window VERSION 1.0.0)

find_package(OpenGL REQUIRED) 

add_executable(hello_window 
    src/config.h 
    src/main.cpp 
    src/glad.c)

# This is needed to add the folder GLFW
target_include_directories(hello_window PRIVATE 
    ${CMAKE_SOURCE_DIR}/dependencies
    ${CMAKE_SOURCE_DIR}/dependencies/glfw-3.4.bin.WIN64/include
    ${OPENGL_INCLUDE_DIR}
    )

target_link_libraries(hello_window 
    PRIVATE
    ${OPENGL_gl_LIBRARY}
    ${CMAKE_SOURCE_DIR}/dependencies/glfw-3.4.bin.WIN64/lib-vc2022/glfw3.lib)