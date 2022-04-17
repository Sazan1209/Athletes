//
// Created by mikhail on 04.04.2022.
//

#include "Single.h"
#include "GameMap.h"

#include "enums.h"

using namespace dirEnum;

std::vector<int> Single::getDirOffsets(int dir) {
    if (dir == UP) return {-mapWidth};
    if (dir == RIGHT) return {1};
    if (dir == DOWN) return {mapWidth};
    if (dir == LEFT) return {-1};
    return {};
}

int Single::getDirMoveType(int dir) { return dirMoveType[dir]; }

void Single::place(GameMap &m, size_t coord) { m.set(coord, id); }

void Single::displace(GameMap &m, size_t coord) { m.unset(coord, id); }

Single::Single(int id, int mapWidth, std::vector<int> dirMoveType) : Object(id), mapWidth(mapWidth),
dirMoveType(std::move(dirMoveType)){
}



