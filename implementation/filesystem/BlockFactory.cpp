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

Block* BlockFactory::make_block(int id, int x, int y) {
  auto block = new Block(id);
  block->body = {body};
  block->body.move(
      static_cast<Vector2f>(Vector2i(x * tileWidth, y * tileHeight)) +
      graphicOffset);
  storage->add_object(block);
  storage->add_anim_obj(block);
  storage->add_map_obj(block, y * mapWidth + x);
  storage->add_graph_obj(block);
  return block;
}

BlockFactory::BlockFactory(int mapWidth, Storage* storage,
                           sf::Vector2f graphicOffset)
    : mapWidth(mapWidth), storage(storage), graphicOffset(graphicOffset) {
  auto text = new std::vector<sf::Texture>(1);
  (*text)[0].loadFromFile("../files/block.png");
  storage->add_tileSet(text, entityTypes::BLOCK_TILE_SET);
  body.setTexture((*text)[0]);
}
