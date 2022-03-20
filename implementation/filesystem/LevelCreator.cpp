//
// Created by mikhail on 20.03.2022.
//

#include "LevelCreator.h"
#include "filesEnum.h"

LevelCreator::LevelCreator(const char *fileName) : level(fileName, std::ios::binary | std::ios::out | std::ios::trunc) { }


void LevelCreator::write(int curr) { level.write(reinterpret_cast<char *>(&curr), sizeof(int)); }

void LevelCreator::begin_level(int n, int m) {
    write(n);
    write(m);
}


void LevelCreator::write_map_object(MapObject &mapObject) {
    write(mapObject.id);
    write(static_cast<int>(mapObject.coord));
    for (auto &curr : mapObject.dirOffsets){
        write(static_cast<int>(curr.size()));
        for (auto j : curr)
            write(j);
    }
    for (auto type : mapObject.dirMoveType)
        write(type);
}

void LevelCreator::write_single(Single &single) {
    if (single.isSelectable)
        write(ATHLETE);
    else
        write(BLOCK);
    write(single.id);
    write(static_cast<int>(single.coord));
    write(single.dirOffsets[2][0]); // writes m
    for (auto type : single.dirMoveType)
        write(type);

}

void LevelCreator::write_wonky(Wonky &wonky) {
    write(WONKY);
    write_map_object(wonky);
    write(static_cast<int>(wonky.get_bord().size()));
    for (auto curr : wonky.get_bord())
        write(curr);
}

void LevelCreator::write_level_bord(LevelBord &levelBord) {
    write(LEVEL_BORD);
    write(static_cast<int>(levelBord.get_bord().size()));
    for (auto curr : levelBord.get_bord())
        write(curr);
}

void LevelCreator::write_flag(Flag &flag) {
    write(FLAG);
    write(flag.id);
    write(flag.specialType);
    write(static_cast<int>(flag.get_coord()));
}
