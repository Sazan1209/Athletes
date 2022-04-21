//
// Created by mikhail on 04.04.2022.
//

#include "LevelBord.h"
#include "GameMap.h"
#include "enums.h"
#include "globals.h"

void LevelBord::place(GameMap &m, int coord) {
    for (auto currCoord : absTileCoord){
        m.set(currCoord, id);
    }
}

void LevelBord::displace(GameMap &m, int coord) { }

LevelBord::LevelBord() : Object(1) {}

bool LevelBord::move(MapMaster &master, MoveState &state, int dir) {
    return false;
}

void LevelBord::render(sf::RenderWindow &window) {
    for (auto &sprite : sprites)
        window.draw(sprite);
}
