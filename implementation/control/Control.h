//
// Created by mikhail on 03.04.2022.
//

#ifndef ATHLETES_CONTROL_H
#define ATHLETES_CONTROL_H

#include <vector>
#include "Interface.h"
#include "Troupe.h"
#include "SFML/Graphics.hpp"
#include "queue"

class MapMaster;
class LevelLoader;
class Message;
class Storage;
class GraphicLogic;

class Control {
public:
    Control();
    ~Control();
    void add_message(const Message &message);
    void level_loop(int levelLoop);
    void menu_loop();
    void move(int dir);
    void quit();

private:
    Troupe troupe;
    Interface *interface;
    MapMaster *mapMaster;
    GraphicLogic *graphicLogic;
    LevelLoader *loader;
    Storage *storage;
    sf::RenderWindow window;
    std::queue<Message> commandLog;
};


#endif //ATHLETES_CONTROL_H
