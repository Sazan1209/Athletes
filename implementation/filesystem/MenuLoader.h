//
// Created by mikhail on 22.04.22.
//

#ifndef ATHLETES_MENULOADER_H
#define ATHLETES_MENULOADER_H

#include "SFML/Graphics.hpp"

class Storage;
class Control;

class MenuLoader {
 public:
  void load_menu();
  void init_menu();
  explicit MenuLoader(sf::RenderWindow* window, Control* control,
                      Storage* storage);

 private:
  Storage* storage;
  sf::RenderWindow* window;
  Control* control;

  int x_coords[5] = {100, 300, 500, 700, 900};
  int y_coords[2] = {200, 400};
};

#endif  // ATHLETES_MENULOADER_H
