cmake_minimum_required(VERSION 3.10)
project(Peludo CXX)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(OpenGL_GL_PREFERENCE GLVND)
find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 CONFIG REQUIRED)
include_directories(src extern/include)
add_executable(gradient_descent
  src/main.cpp
target_compile_options(gradient_descent PRIVATE -O2 -Wall -Wextra)
target_link_libraries(gradient_descent PRIVATE glfw OpenGL::GL)
