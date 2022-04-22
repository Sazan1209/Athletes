//
// Created by mikhail on 22.04.22.
//

#ifndef ATHLETES_MENUBUTTONFACTORY_H
#define ATHLETES_MENUBUTTONFACTORY_H

#include "SFML/Graphics.hpp"
class MenuButton;
class Storage;

class MenuButtonFactory {
public:
    MenuButton* make_menu_button(int id, int levelNum, sf::Vector2f graphCoord);
    explicit MenuButtonFactory(Storage *storage);
private:
    std::vector<sf::Texture> *textures;
    Storage *storage;
};


#endif //ATHLETES_MENUBUTTONFACTORY_H
