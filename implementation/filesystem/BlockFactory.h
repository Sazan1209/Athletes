//
// Created by mikhail on 07.04.2022.
//

#ifndef ATHLETES_BLOCKFACTORY_H
#define ATHLETES_BLOCKFACTORY_H

#include "Block.h"
#include "SFML/Graphics.hpp"

class Storage;

class BlockFactory {
public:
    BlockFactory(int mapWidth, Storage *storage);
    Block *make_block(int id, int x, int y);

private:
    int mapWidth;
    sf::Sprite body;
    Storage *storage;
};


#endif //ATHLETES_BLOCKFACTORY_H
