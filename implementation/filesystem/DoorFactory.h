//
// Created by mikhail on 25.04.22.
//

#ifndef ATHLETES_DOORFACTORY_H
#define ATHLETES_DOORFACTORY_H

#include "Door.h"
class Storage;

class DoorFactory {
 public:
  Door* makeDoor(int id, int buttonX, int buttonY, int doorX, int doorY,
                 int direction);
  DoorFactory(int mapWidth, Storage* storage, sf::Vector2f graphicOffset);

 private:
  std::vector<sf::Texture>* tileSet;
  Storage* storage;
  int mapWidth;
  sf::Vector2f graphicOffset;
};

#endif  // ATHLETES_DOORFACTORY_H
