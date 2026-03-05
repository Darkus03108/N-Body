cmake_minimum_required(VERSION 3.14.0)
project(nBody VERSION 1.0.0)

add_executable(nBody ./dependencies/glad/src/glad.c ./src/main.cpp)

target_compile_options(nBody PRIVATE "-g" "-Wall" "-Wextra")
target_include_directories(nBody PRIVATE ${CMAKE_SOURCE_DIR}/dependencies/glfw-3.4/include/ ${CMAKE_SOURCE_DIR}/dependencies/glad/include/)
target_link_libraries(nBody PRIVATE ${CMAKE_SOURCE_DIR}/dependencies/glfw-3.4/build/src/libglfw3.a X11 Xrandr Xi Xxf86vm Xinerama Xcursor GL dl pthread m)