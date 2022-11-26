//
// Created by mikhail on 08.04.2022.
//

#include "LevelBordFactory.h"

#include "Storage.h"
#include "filesEnum.h"
#include "globals.h"

using namespace Globals;
using namespace storageTypesEnum;
using namespace entityTypeEnum;

LevelBord* LevelBordFactory::make_level(
    const std::vector<std::tuple<int, int, int>>& description) {
  auto levelBord = new LevelBord();
  levelBord->sprites.resize(description.size());
  levelBord->tileAbsoluteCoord.resize(description.size());
  for (size_t i = 0; i < description.size(); i++) {
    int x, y, type;
    std::tie(x, y, type) = description[i];
    levelBord->tileAbsoluteCoord[i] = y * mapWidth + x;
    levelBord->sprites[i].setTexture((*textures)[type]);
    sf::Vector2i temp(x * tileWidth, y * tileHeight);
    levelBord->sprites[i].move(static_cast<sf::Vector2f>(temp) + graphicOffset);
  }
  for (int i = 0; i < mapWidth; i++) {
    levelBord->tileAbsoluteCoord.push_back(i);
  }
  for (int i = mapWidth; i < mapHeight * mapWidth; i += mapWidth) {
    levelBord->tileAbsoluteCoord.push_back(i);
    levelBord->tileAbsoluteCoord.push_back(i + mapWidth - 1);
  }
  storage->add_object(levelBord);
  storage->add_map_obj(levelBord, -1);
  storage->add_graph_obj(levelBord);
  return levelBord;
}

LevelBordFactory::LevelBordFactory(int mapWidth, int mapHeight,
                                   Storage* storage, sf::Vector2f graphicOffset)
    : mapWidth(mapWidth),
      mapHeight(mapHeight),
      storage(storage),
      graphicOffset(graphicOffset) {
  textures = new std::vector<sf::Texture>(16);
  for (int i = 0; i < 16; i++) {
    (*textures)[i].loadFromFile(
        "../files/LevelBord.png",
        sf::Rect<int>(i * tileWidth, 0, tileWidth, tileHeight));
  }
  storage->add_tileSet(textures, L_BORD_TILE_SET);
}
