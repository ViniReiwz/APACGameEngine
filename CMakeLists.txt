cmake_minimum_required(VERSION 3.16)
project(APACGameEngine LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(glfw3 3.5 REQUIRED CONFIG)
find_package(OpenGL REQUIRED)

add_executable(APACGameEngine
    src/main.c
    src/glad.c
    src/input.c
    src/aux.c
)

target_include_directories(APACGameEngine PRIVATE include)

target_link_libraries(APACGameEngine PRIVATE
    glfw
    OpenGL::GL
    ${CMAKE_DL_LIBS}
)