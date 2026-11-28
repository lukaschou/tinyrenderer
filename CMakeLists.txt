cmake_minimum_required(VERSION 3.23)

project(TinyRenderer)

add_executable(TinyRenderer)
target_sources(TinyRenderer
    PRIVATE
        src/main.cpp
        src/tga.cpp
        src/obj.cpp
)
