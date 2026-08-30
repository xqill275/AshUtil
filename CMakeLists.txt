cmake_minimum_required(VERSION 3.20)

project(AshUtil
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# -------------------------
# AshUtil library
# -------------------------

add_library(AshUtil
    src/ArgParse.cpp
    src/FileParse.cpp
)

target_include_directories(AshUtil
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

# -------------------------
# Projects
# -------------------------

option(ASHUTIL_BUILD_PROJECTS "Build AshUtil projects" ON)

if(ASHUTIL_BUILD_PROJECTS)
    add_subdirectory(projects)
endif()