cmake_minimum_required(VERSION 3.10)
project(Peludo CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(OpenGL_GL_PREFERENCE GLVND)
find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 CONFIG REQUIRED)

add_executable(gradient_descent
    src/main.cpp
    src/Application.cpp
    src/Vec2.cpp
    src/Vec3.cpp
    src/OpenGl/Render.cpp
    src/OpenGl/TextRender.cpp
    src/OpenGl/Events.cpp
    src/OpenGl/OrbitCamera.cpp
    src/UIElements/Menu.cpp
    src/UIElements/Button.cpp
    src/UIElements/InputBox.cpp
)

target_include_directories(gradient_descent PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/extern/include
)

target_compile_options(gradient_descent PRIVATE -O2 -Wall -Wextra)
target_link_libraries(gradient_descent PRIVATE glfw OpenGL::GL)
