cmake_minimum_required(VERSION 3.21)
project(athletes)

option(MAKE_LEVELS ON)

set(
        src
        gameplay/MapMaster.cpp
        gameplay/GameMap.cpp
        filesystem/AthFactory.cpp
        filesystem/BlockFactory.cpp
        filesystem/FlagFactory.cpp
        filesystem/LevelBordFactory.cpp
        filesystem/LevelLoader.cpp
        filesystem/Storage.cpp
        control/Control.cpp
        control/Troupe.cpp
        graphics/Interface.cpp
        graphics/Renderer.cpp
        graphics/GraphicLogic.cpp
        graphics/AnimationSetter.cpp
        graphics/AnimationHandler.cpp
        object/Empty.cpp
        object/LevelBord.cpp
        object/Single.cpp
        object/Athlete.cpp
        object/Block.cpp
        object/Flag.cpp
)

add_executable(
        athletes
        main.cpp
        ${src}
)

target_include_directories(
        athletes
        PRIVATE
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/gameplay
        ${CMAKE_SOURCE_DIR}/filesystem
        ${CMAKE_SOURCE_DIR}/gameplay/MapObject
        ${CMAKE_SOURCE_DIR}/graphics
        ${CMAKE_SOURCE_DIR}/control
        ${CMAKE_SOURCE_DIR}/object
        ${CMAKE_SOURCE_DIR}/object/interfaces
)

target_link_libraries(
        athletes
        sfml-graphics sfml-window sfml-system
        )

add_executable(
        levelCreator1
        levelCreator/LevelCreator.cpp
        levelCreator/level1.cpp
)

target_include_directories(
        levelCreator1
        PRIVATE
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/gameplay
        ${CMAKE_SOURCE_DIR}/filesystem
        ${CMAKE_SOURCE_DIR}/gameplay/MapObject
        ${CMAKE_SOURCE_DIR}/graphics
        ${CMAKE_SOURCE_DIR}/control
        ${CMAKE_SOURCE_DIR}/object
        ${CMAKE_SOURCE_DIR}/object/interfaces
)


if (MAKE_LEVELS)
endif()

set(EXECUTABLE_OUTPUT_PATH  ${CMAKE_SOURCE_DIR}/exe)