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
        gameplay/MoveState.cpp
        gameplay/GameMap.cpp
        filesystem/AthFactory.cpp
        filesystem/BlockFactory.cpp
        filesystem/FlagFactory.cpp
        filesystem/LevelBordFactory.cpp
        filesystem/WonkyFactory.cpp
        filesystem/DoorFactory.cpp
        filesystem/LevelLoader.cpp
        filesystem/MenuButtonFactory.cpp
        filesystem/MenuLoader.cpp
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
        object/MenuButton.cpp
        object/Wonky.cpp
        object/Door.cpp
)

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
        levelCreator
        levelCreator/LevelCreator.cpp
        levelCreator/levelGen.cpp
        levelCreator/level0.cpp
        levelCreator/level1.cpp
        levelCreator/level2.cpp
        levelCreator/level3.cpp
        levelCreator/level4.cpp
        levelCreator/level5.cpp
        levelCreator/level6.cpp
        levelCreator/level7.cpp
        levelCreator/level8.cpp
        ${src}
        levelCreator/level9.cpp)

target_include_directories(
        levelCreator
        PRIVATE
        ${dirs}
)

target_link_libraries(
        levelCreator
        sfml-graphics sfml-window sfml-system
)


if (MAKE_LEVELS)
endif ()

set(EXECUTABLE_OUTPUT_PATH ${CMAKE_SOURCE_DIR}/exe)