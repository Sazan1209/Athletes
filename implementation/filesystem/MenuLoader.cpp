//
// Created by mikhail on 22.04.22.
//

#include "MenuLoader.h"

#include "Interface.h"
#include "MenuButtonFactory.h"
#include "Renderer.h"
#include "Storage.h"
#include "globals.h"

MenuLoader::MenuLoader(sf::RenderWindow* window, Control* control,
                       Storage* storage)
    : storage(storage), control(control), window(window) {}

void MenuLoader::init_menu() {
  auto renderer = new Renderer;
  auto interface = new Interface;
  renderer->set_window(window);
  interface->set_links(window, control, renderer);
  storage->add_menu(renderer, interface);
}

void MenuLoader::load_menu() {
  init_menu();
  MenuButtonFactory factory(storage);
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 5; j++) {
      int levelNum = i * 5 + j;
      auto temp = sf::Vector2i{x_coords[j], y_coords[i]};
      sf::Vector2f graphCoord = static_cast<sf::Vector2f>(temp);
      factory.make_menu_button(Globals::maxObjectCount + levelNum, levelNum,
                               graphCoord);
    }
  }
}
