//
// Created by mikhail on 07.04.2022.
//

#ifndef ATHLETES_FLAGFACTORY_H
#define ATHLETES_FLAGFACTORY_H

#include "Flag.h"
#include "SFML/Graphics.hpp"

class Storage;
class Control;

class FlagFactory {
public:
    Flag* make_flag(int id, int selectable, int x, int y);
    FlagFactory(int mapWidth, Storage *storage, sf::Vector2f graphicOffset);

private:
    sf::Vector2f graphicOffset;
    sf::Sprite body, victoryScreen;
    int mapWidth;
    Storage* storage;
};


#endif //ATHLETES_FLAGFACTORY_H
