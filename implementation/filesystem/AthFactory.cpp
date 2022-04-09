//
// Created by mikhail on 07.04.2022.
//

#include "AthFactory.h"
#include "globals.h"
#include "Storage.h"
#include "filesEnum.h"

using namespace Globals;
using namespace athleteEnums;
using namespace storageTypesEnum;
using namespace entityTypeEnum;
using namespace sf;

Athlete *AthFactory::make_athlete(int id, int x, int y) {
    auto ath = new Athlete(id, mapWidth);
    ath->control = control;
    sf::Vector2i graphCoord(x * tileWidth, y * tileHeight);
    ath->hitBox.setSize(static_cast<Vector2f>(Vector2i(tileWidth, tileHeight)));
    ath->hitBox.setPosition(x * tileWidth, y * tileHeight);
    ath->sprites = {tileSet[BODY_TILE], tileSet[L_LOWERED], tileSet[R_LOWERED], tileSet[STILL]};
    ath->sprites[BODY].move(static_cast<Vector2f>(graphCoord + Vector2i(tileWidth / 3, 0)));
    ath->sprites[L_HAND].move(static_cast<Vector2f>(graphCoord));
    ath->sprites[R_HAND].move(static_cast<Vector2f>(graphCoord + Vector2i(tileWidth / 3 * 2, 0)));
    ath->sprites[LEGS].move(static_cast<Vector2f>(graphCoord + Vector2i(0, tileHeight / 3 * 2)));
    ath->graphCoord = static_cast<Vector2f>(graphCoord);
    storage->add_object(ath);
    storage->add_anim_obj(ath);
    storage->add_map_obj(ath, y * mapWidth + x);
    storage->add_graph_obj(ath);
    storage->add_button(ath);
    return ath;
}

AthFactory::AthFactory(int mapWidth, Control *control, Storage *storage):
mapWidth(mapWidth), control(control), storage(storage), tileSet(9){
    auto textures = new std::vector<Texture>(9);
    const char file[] = "../files/athlete.png";
    (*textures)[STILL].loadFromFile(file, Rect<int>(0, 20, 27, 18));
    (*textures)[STEP_L].loadFromFile(file, Rect<int>(0, 2, 27, 18));
    (*textures)[STEP_R].loadFromFile(file, Rect<int>(27, 2, 27, 18));
    (*textures)[R_RAISED].loadFromFile(file, Rect<int>(63, 2, 9, 36));
    (*textures)[R_LOWERED].loadFromFile(file, Rect<int>(54, 2, 9, 36));
    (*textures)[L_RAISED].loadFromFile(file, Rect<int>(81, 2, 9, 36));
    (*textures)[L_LOWERED].loadFromFile(file, Rect<int>(72, 2, 9, 36));
    (*textures)[PUSH].loadFromFile(file, Rect<int>(90, 2, 9, 36));
    (*textures)[BODY_TILE].loadFromFile(file, Rect<int>(99, 2, 9, 36));
    storage->add_tileSet(textures, ATHLETE_TILE_SET);
    for (int i = 0 ; i < 9; i ++){
        tileSet[i].setTexture((*textures)[i]);
    }
}
