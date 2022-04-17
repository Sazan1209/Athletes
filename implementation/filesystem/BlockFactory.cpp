//
// Created by mikhail on 07.04.2022.
//

#include "BlockFactory.h"
#include "Storage.h"
#include "filesEnum.h"
#include "globals.h"

using namespace Globals;
using namespace storageTypesEnum;
using namespace entityTypeEnum;
using namespace sf;

Block *BlockFactory::make_block(int id, int x, int y) {
    auto block = new Block(id, mapWidth);
    block->body = {body};
    block->body[0].move(static_cast<Vector2f>(Vector2i(x * tileWidth, y * tileHeight)));
    storage->add_object(block);
    storage->add_anim_obj(block);
    storage->add_map_obj(block, y * mapWidth + x);
    storage->add_graph_obj(block);
    return block;
}

BlockFactory::BlockFactory(int mapWidth, Storage *storage) : mapWidth(mapWidth), storage(storage), body{}{
    auto text = new std::vector<sf::Texture>(1);
    (*text)[0].loadFromFile("../files/block.png");
    storage->add_tileSet(text, entityTypes::BLOCK_TILE_SET);
    body.setTexture((*text)[0]);
}
