cmake_minimum_required(VERSION 3.16)
project(code_search CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

include_directories(include)

add_executable(code_search
    src/main.cpp
    src/Tokenizer.cpp
    src/InvertedIndex.cpp
    src/Ranker.cpp
)
