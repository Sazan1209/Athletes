//
// Created by mikhail on 07.04.2022.
//

#include "FlagFactory.h"

#include "Storage.h"
#include "filesEnum.h"
#include "globals.h"

using namespace Globals;
using namespace sf;
using namespace storageTypesEnum;
using namespace entityTypeEnum;

Flag* FlagFactory::make_flag(int id, int selectable, int x, int y) {
  auto flag = new Flag(id);
  flag->coord = y * mapWidth + x;
  flag->body = {body};
  flag->body.move(
      static_cast<Vector2f>(Vector2i(x * tileWidth, y * tileHeight)) +
      graphicOffset);
  flag->victoryScreen = victoryScreen;
  flag->victoryScreen.move(static_cast<Vector2f>(
      Vector2i((windowWidth - 126) / 2, (windowHeight - 90) / 2)));
  flag->selectable = selectable;
  storage->add_object(flag);
  storage->add_special(flag);
  storage->add_graph_obj(flag);
  storage->add_anim_obj(flag);
  return flag;
}

FlagFactory::FlagFactory(int mapWidth, Storage* storage,
                         sf::Vector2f graphicOffset)
    : mapWidth(mapWidth), storage(storage), graphicOffset(graphicOffset) {
  auto text = new std::vector<Texture>(2);
  (*text)[0].loadFromFile("../files/flag.png");
  (*text)[1].loadFromFile("../files/victory.png");
  storage->add_tileSet(text, FLAG_TILE);
  body.setTexture((*text)[0]);
  victoryScreen.setTexture((*text)[1]);
}
