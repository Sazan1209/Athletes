cmake_minimum_required(VERSION 3.21)
project(athletes)

option(MAKE_LEVELS ON)

set(
        dirs
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/gameplay
        ${CMAKE_SOURCE_DIR}/filesystem
        ${CMAKE_SOURCE_DIR}/graphics
        ${CMAKE_SOURCE_DIR}/control
        ${CMAKE_SOURCE_DIR}/object
        ${CMAKE_SOURCE_DIR}/object/interfaces
)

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
        control/Interface.cpp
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
        gameplay/MoveState.cpp gameplay/MoveState.h object/MenuButton.cpp object/MenuButton.h filesystem/MenuButtonFactory.cpp filesystem/MenuButtonFactory.h filesystem/MenuLoader.cpp filesystem/MenuLoader.h)

add_executable(
        athletes
        main.cpp
        ${src}
)

target_include_directories(
        athletes
        PRIVATE
        ${dirs}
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
        ${dirs}
)

add_executable(
        levelCreator2
        levelCreator/LevelCreator.cpp
        levelCreator/level2.cpp
)

target_include_directories(
        levelCreator2
        PRIVATE
        ${dirs}
)


if (MAKE_LEVELS)
endif()

set(EXECUTABLE_OUTPUT_PATH  ${CMAKE_SOURCE_DIR}/exe)