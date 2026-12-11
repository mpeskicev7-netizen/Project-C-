cmake_minimum_required(VERSION 3.14)
project(cow_string_project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(neuron_demo 
    src/main.cpp 
    src/neuron.cpp
    src/normalize.cpp
)