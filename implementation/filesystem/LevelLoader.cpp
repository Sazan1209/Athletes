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

using namespace entityTypeEnum;

void LevelLoader::load_level(int level, sf::RenderWindow *window, Control *control, Storage *storage) {
    std::string fileName = "../files/Level" + std::to_string(level) + ".bin";
    file.open(fileName, std::ios::binary | std::ios::in);
    int n = read(), m = read();

    FlagFactory flagFactory(m, storage);
    LevelBordFactory levelBordFactory(m, n,  storage);
    BlockFactory blockFactory(m, storage);
    AthFactory athFactory(m, control, storage);

    init_level(n, m, window, control, storage);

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
    auto graphicLogic = new GraphicLogic;
    auto mapMaster = new MapMaster(n, m);
    auto animationSetter = new AnimationSetter(n, m);
    auto animationHandler = new AnimationHandler;
    auto renderer = new Renderer;
    auto interface = new Interface;
    animationHandler->set_links(renderer);
    graphicLogic->set_links(animationSetter, animationHandler, renderer);
    mapMaster->set_graphic_logic(graphicLogic);
    renderer->set_window(window);
    interface->set_links(window, control, renderer);
    storage->add_level(graphicLogic, mapMaster, animationSetter, animationHandler,
                       renderer, interface);
}
