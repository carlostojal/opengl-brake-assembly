cmake_minimum_required(VERSION 3.20)
project(opengl_brake_assembly VERSION 0.1.0 LANGUAGES C CXX)

set(SOURCES
	src/main.cpp
	src/Application.cpp
)

add_executable(brake_assembly ${SOURCES})
