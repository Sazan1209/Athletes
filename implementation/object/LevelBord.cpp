//
// Created by mikhail on 04.04.2022.
//

#include "LevelBord.h"
#include "GameMap.h"
#include "enums.h"
#include "globals.h"

using namespace moveTypeEnum;

std::vector<int> LevelBord::getDirOffsets(int dir) { return {}; }

int LevelBord::getDirMoveType(int dir) { return NONE; }

void LevelBord::place(GameMap &m, size_t coord) {
    for (auto currCoord : absTileCoord){
        m.set(currCoord, id);
    }
}

void LevelBord::displace(GameMap &m, size_t coord) { }

std::vector<sf::Sprite> &LevelBord::get_sprites() { return sprites; }

LevelBord::LevelBord() : Object(1) {}
