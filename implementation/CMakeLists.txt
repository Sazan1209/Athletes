cmake_minimum_required(VERSION 3.21)
project(athletes)

set(
        src
        gameplay/MapMaster.cpp
        gameplay/MapObject.cpp
        gameplay/GameMap.cpp
        gameplay/Special.cpp
        filesystem/LevelTechLoader.cpp
)

add_executable(
        athletes
        main.cpp
        ${src}
)

target_include_directories(
        athletes
        PRIVATE
        ${CMAKE_SOURCE_DIR}/gameplay
        ${CMAKE_SOURCE_DIR}/filesystem
        ${CMAKE_SOURCE_DIR}
)


add_executable(
        levelCreator
        filesystem/level1.cpp
        filesystem/LevelCreator.cpp
        ${src}
)

target_include_directories(
        levelCreator
        PRIVATE
        ${CMAKE_SOURCE_DIR}/gameplay
        ${CMAKE_SOURCE_DIR}/filesystem
        ${CMAKE_SOURCE_DIR}
)

set(EXECUTABLE_OUTPUT_PATH  ${CMAKE_SOURCE_DIR}/exe)