//
// Created by mikhail on 22.04.22.
//

#include "MenuButtonFactory.h"

#include "MenuButton.h"
#include "Storage.h"
#include "globals.h"

using namespace Globals;

MenuButton* MenuButtonFactory::make_menu_button(int id, int levelNum,
                                                sf::Vector2f graphCoord) {
  auto menuButton = new MenuButton(id, levelNum);
  menuButton->body.setTexture((*textures)[0]);
  menuButton->body.move(graphCoord);
  menuButton->text.setTexture((*textures)[levelNum + 1]);
  sf::Vector2i temp = {tileHeight / 3 * 2, tileWidth / 3 * 4};
  graphCoord += static_cast<sf::Vector2f>(temp);
  menuButton->text.move(graphCoord);
  storage->add_object(menuButton);
  storage->add_button(menuButton);
  storage->add_graph_obj(menuButton);
  return menuButton;
}

MenuButtonFactory::MenuButtonFactory(Storage* storage) : storage(storage) {
  textures = new std::vector<sf::Texture>(11);
  (*textures)[0].loadFromFile("../files/menuButton.png", {
                                                             0,
                                                             18,
                                                             12 * 9,
                                                             18 * 5,
                                                         });
  for (int i = 0; i < 10; i++) {
    (*textures)[i + 1].loadFromFile("../files/menuButton.png",
                                    {i * 9, 0, 9, 18});
  }
  storage->add_tileSet(textures, entityTypeEnum::MENU_BUTTON_TILE_SET);
}