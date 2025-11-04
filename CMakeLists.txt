cmake_minimum_required(VERSION 3.16)

project(MinimalPhotoViewer VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set Qt path (adjust to your installation)
set(CMAKE_PREFIX_PATH "C:/Qt/6.10.0/msvc2022_64")

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/main.cpp
    src/photoviewer.cpp
)

set(HEADERS
    include/photoviewer.h
)

add_executable(MinimalPhotoViewer WIN32
    ${SOURCES}
    ${HEADERS}
)

target_link_libraries(MinimalPhotoViewer PRIVATE Qt6::Widgets)