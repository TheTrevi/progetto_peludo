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
    src/app/Application.cpp
    src/graph/Function.cpp
    src/graph/SurfaceSampler.cpp
    src/math/Vec2.cpp
    src/math/Vec3.cpp
    src/render/Render2D.cpp
    src/render/Render3D.cpp
    src/render/TextRender.cpp
    src/render/OrbitCamera.cpp
    src/system/Window.cpp
    src/system/Events.cpp
    src/ui/Sidebar.cpp
    src/ui/Button.cpp
    src/ui/InputBox.cpp
)

target_include_directories(gradient_descent PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/extern/include
)

target_compile_options(gradient_descent PRIVATE -O2 -Wall -Wextra)
target_link_libraries(gradient_descent PRIVATE glfw OpenGL::GL)
