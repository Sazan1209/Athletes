//
// Created by mikhail on 03.04.2022.
//

#include "Control.h"
#include "Message.h"
#include "enums.h"
#include "Storage.h"
#include "LevelLoader.h"
#include "MapMaster.h"
#include "GraphicLogic.h"
#include "SFML/Graphics.hpp"
#include "globals.h"
#include "filesEnum.h"

using namespace sf;
using namespace dirEnum;
using namespace commTypeEnum;

void Control::add_message(const Message &message) { commandLog.push(message); }

void Control::level_loop(int level_num) {
    loader->load_level(level_num, &window, this, storage);
    interface = reinterpret_cast<Interface *>(storage->get(storageTypesEnum::INTERFACE));
    mapMaster = reinterpret_cast<MapMaster *>(storage->get(storageTypesEnum::MAP_MASTER));
    graphicLogic = reinterpret_cast<GraphicLogic *>(storage->get(storageTypesEnum::GRAPHIC_LOGIC));
    while (true){
        interface->read_input();
        while (!commandLog.empty()){
            switch (commandLog.front().type) {
                case ADD_ATH:
                    troupe.add(commandLog.front().data[0]);
                    break;
                case CLEAR_ATH:
                    troupe.clear();
                    break;
                case RI_PRESS:
                    move(RIGHT);
                    break;
                case UP_PRESS:
                    move(UP);
                    break;
                case DO_PRESS:
                    move(DOWN);
                    break;
                case LE_PRESS:
                    move(LEFT);
                    break;
                case WIN:
                case ESC_PRESS:
                    quit();
                    return;
                default: break;
            }
            commandLog.pop();
        }
    }
}

Control::Control() : storage(new Storage), loader(new LevelLoader()){
   window.create(VideoMode(Globals::windowWidth, Globals::windowHeight),
                 "Athlete", Style::Titlebar);
   interface = nullptr;
   graphicLogic = nullptr;
   mapMaster = nullptr;
}

void Control::move(int dir) {
    mapMaster->move(troupe.get_ath_ids(), dir);
    graphicLogic->graphic_loop();
}

void Control::quit() {
    storage->clear();
    interface = nullptr;
    graphicLogic = nullptr;
    mapMaster = nullptr;
    while (!commandLog.empty())
        commandLog.pop();
}

Control::~Control() {
    window.close();
    delete storage;
    delete loader;
}

void Control::menu_loop() {

}

