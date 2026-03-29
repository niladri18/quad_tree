cmake_minimum_required(VERSION 3.16)

project(QuadtreeVisualizer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(quadtree quadtree.cpp)

enable_testing()
add_test(NAME quadtree_smoke_test COMMAND quadtree)
