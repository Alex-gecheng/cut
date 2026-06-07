cmake_minimum_required(VERSION 3.16)
project(miq_uv_obj)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(LIBIGL_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(LIBIGL_BUILD_TUTORIALS OFF CACHE BOOL "" FORCE)
set(LIBIGL_GLFW OFF CACHE BOOL "" FORCE)
set(LIBIGL_IMGUI OFF CACHE BOOL "" FORCE)
set(LIBIGL_OPENGL OFF CACHE BOOL "" FORCE)
set(LIBIGL_COPYLEFT_COMISO ON CACHE BOOL "" FORCE)

find_package(Eigen3 CONFIG QUIET)
find_package(CoMISo CONFIG QUIET)

add_subdirectory(../external/libigl external/libigl)

add_executable(miq_uv_obj main.cpp)
target_link_libraries(miq_uv_obj PRIVATE igl::core igl_copyleft::comiso)
