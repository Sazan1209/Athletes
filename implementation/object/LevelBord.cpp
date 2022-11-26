//
// Created by mikhail on 04.04.2022.
//

#include "LevelBord.h"

#include "GameMap.h"

void LevelBord::place(GameMap& map, int coord) {
  for (auto currCoord : tileAbsoluteCoord) {
    map.set(currCoord, id);
  }
}

void LevelBord::displace(GameMap& map, int coord) {}

LevelBord::LevelBord() : Object(1) {}

bool LevelBord::move(MapMaster& master, MoveState& state, int direction) {
  return false;
}

void LevelBord::render(sf::RenderWindow& window) {
  for (auto& sprite : sprites) window.draw(sprite);
}
