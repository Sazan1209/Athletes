//
// Created by mikhail on 08.04.2022.
//

#include "LevelLoader.h"
#include <string>
#include "MapMaster.h"
#include "GraphicLogic.h"
#include "AnimationSetter.h"
#include "Renderer.h"
#include "AnimationHandler.h"
#include "Interface.h"
#include "filesEnum.h"
#include "BlockFactory.h"
#include "LevelBordFactory.h"
#include "AthFactory.h"
#include "FlagFactory.h"
#include "Storage.h"
#include "WonkyFactory.h"
#include "DoorFactory.h"

using namespace entityTypeEnum;
using namespace Globals;

void LevelLoader::load_level(int level, sf::RenderWindow *window, Control *control, Storage *storage) {
    std::string fileName = "../files/Level" + std::to_string(level) + ".bin";
    file.open(fileName, std::ios::binary | std::ios::in);
    if (!file.is_open()){
        throw std::invalid_argument(fileName + " does not exist");
    }
    int n = read(), m = read();

    init_level(n, m, window, control, storage);

    FlagFactory flagFactory(m, storage, graphicOffset);
    LevelBordFactory levelBordFactory(m, n,  storage, graphicOffset);
    BlockFactory blockFactory(m, storage, graphicOffset);
    AthFactory athFactory(m, storage, graphicOffset);
    WonkyFactory wonkyFactory(m, storage, graphicOffset);
    DoorFactory doorFactory(m, storage, graphicOffset);

    while (!file.eof()){
        int type = read();
        switch (type) {
            case BLOCK:{
                int id = read(), x = read(), y = read();
                blockFactory.make_block(id, x, y);
                break;
            }
            case ATHLETE:{
                int id = read(), x = read(), y = read();
                athFactory.make_athlete(id, x, y);
                break;
            }
            case FLAG:{
                int id = read(), selectable = read(), x = read(), y = read();
                flagFactory.make_flag(id, selectable, x, y);
                break;
            }
            case LEVEL_BORD:{
                int size = read();
                std::vector<std::tuple<int, int, int>> spec(size);
                for (; size; size --){
                    spec[size - 1] = {read(), read(), read()};
                }
                levelBordFactory.make_level(spec);
                break;
            }
            case WONKY:{
                int id = read(), x = read(), y = read(), size = read();
                std::vector<std::tuple<int, int, int>> spec(size);
                for (; size; size --){
                    spec[size - 1] = {read(), read(), read()};
                }
                wonkyFactory.make_wonky(id, x, y, spec);
                break;
            }
            case DOOR:{
                int id = read(), buttonX = read(), buttonY = read();
                int doorX = read(), doorY = read(), dir = read();
                doorFactory.makeDoor(id, buttonX, buttonY, doorX, doorY, dir);
                break;
            }
            default: break;
        }
    }
    file.close();
}

int LevelLoader::read() {
    int inp = 0;
    file.read(reinterpret_cast<char *>(&inp), 4);
    return inp;
}

void LevelLoader::init_level(int n, int m, sf::RenderWindow *window, Control *control, Storage *storage) {
    sf::Vector2i temp = sf::Vector2i((windowWidth - (m - 2) * tileWidth) / 2, (windowHeight - (n - 2) * tileHeight) / 2);
    temp.y = windowHeight / 2 - temp.y;
    graphicOffset = static_cast<sf::Vector2f>(temp);
    auto graphicLogic = new GraphicLogic;
    auto mapMaster = new MapMaster(n, m);
    auto animationSetter = new AnimationSetter(n, m);
    auto animationHandler = new AnimationHandler;
    auto renderer = new Renderer;
    auto interface = new Interface;
    animationHandler->set_links(renderer);
    graphicLogic->set_links(animationSetter, animationHandler, renderer);
    mapMaster->set_links(graphicLogic, control);
    renderer->set_window(window);
    interface->set_links(window, control, renderer);
    storage->add_level(graphicLogic, mapMaster, animationSetter, animationHandler,
                       renderer, interface);
}
