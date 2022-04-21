//
// Created by mikhail on 07.04.2022.
//

#include "FlagFactory.h"
#include "globals.h"
#include "Storage.h"
#include "filesEnum.h"

using namespace Globals;
using namespace sf;
using namespace storageTypesEnum;
using namespace entityTypeEnum;

Flag *FlagFactory::make_flag(int id, int selectable, int x, int y) {
    auto flag = new Flag(id);
    flag->coord = y * mapWidth + x;
    flag->body = {body};
    flag->body.move(static_cast<Vector2f>(Vector2i(x * tileWidth, y * tileHeight)));
    flag->selectable = selectable;
    storage->add_object(flag);
    storage->add_special(flag);
    storage->add_graph_obj(flag);
    storage->add_anim_obj(flag);
    return flag;
}

FlagFactory::FlagFactory(int mapWidth, Storage *storage) : mapWidth(mapWidth), storage(storage) {
    auto text = new std::vector<Texture>(1);
    (*text)[0].loadFromFile("../files/flag.png");
    storage->add_tileSet(text, FLAG_TILE);
    body.setTexture((*text)[0]);
}
