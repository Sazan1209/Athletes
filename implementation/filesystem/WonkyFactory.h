//
// Created by mikhail on 23.04.22.
//

#ifndef ATHLETES_WONKYFACTORY_H
#define ATHLETES_WONKYFACTORY_H

#include <vector>

#include "SFML/Graphics.hpp"

class Storage;
class Wonky;

class WonkyFactory {
 public:
  Wonky* make_wonky(int id, int centerX, int centerY,
                    const std::vector<std::tuple<int, int, int>>& description);
  WonkyFactory(int mapWidth, Storage* storage, sf::Vector2f graphicOffset);

 private:
  sf::Vector2f graphicOffset;
  int mapWidth;
  Storage* storage;
  std::vector<sf::Texture>* textures;
};

#endif  // ATHLETES_WONKYFACTORY_H
