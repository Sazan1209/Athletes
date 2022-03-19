project(athletes)

add_executable(
        level1
        main.cpp
        gameplay/MapMaster.h
        gameplay/MapMaster.cpp
        gameplay/MapObject.h
        gameplay/MapObject.cpp
        gameplay/GameMap.h
        gameplay/GameMap.cpp
        gameplay/Special.cpp
        enums.h
)

set(EXECUTABLE_OUTPUT_PATH  ${CMAKE_SOURCE_DIR}/exe)