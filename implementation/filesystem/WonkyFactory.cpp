//
// Created by mikhail on 23.04.22.
//

#include "WonkyFactory.h"

#include "Storage.h"
#include "Wonky.h"
#include "globals.h"

using namespace Globals;

Wonky* WonkyFactory::make_wonky(
    int id, int centerX, int centerY,
    const std::vector<std::tuple<int, int, int>>& description) {
  auto wonky = new Wonky(id);
  wonky->sprites.resize(description.size());
  wonky->offsets.resize(description.size());
  for (size_t i = 0; i < description.size(); i++) {
    int x, y, type;
    std::tie(x, y, type) = description[i];
    wonky->offsets[i] = y * mapWidth + x;
    wonky->sprites[i].setTexture((*textures)[type]);
    sf::Vector2i temp((x + centerX) * tileWidth, (y + centerY) * tileHeight);
    wonky->sprites[i].move(static_cast<sf::Vector2f>(temp) + graphicOffset);
  }
  storage->add_object(wonky);
  storage->add_map_obj(wonky, centerY * mapWidth + centerX);
  storage->add_graph_obj(wonky);
  storage->add_anim_obj(wonky);
  return wonky;
}

WonkyFactory::WonkyFactory(int mapWidth, Storage* storage,
                           sf::Vector2f graphicOffset)
    : mapWidth(mapWidth), storage(storage), graphicOffset(graphicOffset) {
  textures = new std::vector<sf::Texture>(16);
  for (int i = 0; i < 16; i++) {
    (*textures)[i].loadFromFile(
        "../files/Wonky.png",
        sf::Rect<int>(i * tileWidth, 0, tileWidth, tileHeight));
  }
  storage->add_tileSet(textures, entityTypeEnum::WONKY_TILE_SET);
}
