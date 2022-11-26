//
// Created by mikhail on 08.04.2022.
//

#ifndef ATHLETES_LEVELBORDFACTORY_H
#define ATHLETES_LEVELBORDFACTORY_H

#include "LevelBord.h"
#include "tuple"

class Storage;

class LevelBordFactory {
 public:
  LevelBord* make_level(
      const std::vector<std::tuple<int, int, int>>& description);
  LevelBordFactory(int mapWidth, int mapHeight, Storage* storage,
                   sf::Vector2f graphicOffset);

 private:
  sf::Vector2f graphicOffset;
  int mapWidth, mapHeight;
  Storage* storage;
  std::vector<sf::Texture>* textures;
};

#endif  // ATHLETES_LEVELBORDFACTORY_H
