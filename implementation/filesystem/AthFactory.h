//
// Created by mikhail on 07.04.2022.
//

#ifndef ATHLETES_ATHFACTORY_H
#define ATHLETES_ATHFACTORY_H

#include "Athlete.h"
#include "SFML/Graphics.hpp"

class Control;
class Storage;

class AthFactory {
public:
    AthFactory(int mapWidth, Storage *storage, sf::Vector2f graphicOffset);
    Athlete *make_athlete(int id, int x, int y);
private:
    sf::Vector2f graphicOffset;
    int mapWidth;
    std::vector<sf::Sprite> tileSet;
    Storage* storage;
};


#endif //ATHLETES_ATHFACTORY_H
