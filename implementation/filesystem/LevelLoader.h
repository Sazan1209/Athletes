//
// Created by mikhail on 08.04.2022.
//

#ifndef ATHLETES_LEVELLOADER_H
#define ATHLETES_LEVELLOADER_H

#include "SFML/Graphics.hpp"
#include "fstream"

class Control;
class Storage;

class LevelLoader {
 public:
  void load_level(int level, sf::RenderWindow* window, Control* control,
                  Storage* storage);
  LevelLoader() = default;
  ~LevelLoader() = default;

 private:
  std::ifstream file;
  int read();
  sf::Vector2f graphicOffset;
  void init_level(int n, int m, sf::RenderWindow* window, Control* control,
                  Storage* storage);
};
#endif  // ATHLETES_LEVELLOADER_H
