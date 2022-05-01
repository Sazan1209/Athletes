//
// Created by mikhail on 25.04.22.
//

#include "DoorFactory.h"
#include "Storage.h"
#include "globals.h"
#include "enums.h"

using namespace dirEnum;
using namespace Globals;
using namespace sf;

Door *DoorFactory::makeDoor(int id, int buttonX, int buttonY, int doorX, int doorY, int dir) {
    auto door = new Door(id);
    door->doorCoord = doorY * mapWidth + doorX;
    door->buttonCoord = buttonY * mapWidth + buttonX;
    door->button.setTexture((*tileSet)[0]);
    Vector2i temp(buttonX * tileWidth, buttonY * tileHeight);
    door->button.move(static_cast<Vector2f>(temp) + graphicOffset);
    door->body.setTexture((*tileSet)[dir + 1]);
    temp = {doorX * tileWidth, doorY * tileHeight};
    door->body.move(static_cast<Vector2f>(temp) + graphicOffset);
    switch (dir) {
        case UP :{
            door->moveOffset = static_cast<sf::Vector2f>(sf::Vector2i(0, -tileHeight / 3));
            break;
        }
        case RIGHT :{
            door->moveOffset = static_cast<sf::Vector2f>(sf::Vector2i(tileWidth / 3, 0));
            break;
        }
        case DOWN :{
            door->moveOffset = static_cast<sf::Vector2f>(sf::Vector2i(0, tileHeight / 3));
            break;
        }
        case LEFT :{
            door->moveOffset = static_cast<sf::Vector2f>(sf::Vector2i(-tileWidth / 3, 0));
            break;
        }
        default:
            break;
    }
    storage->add_anim_obj(door);
    storage->add_graph_obj(door);
    storage->add_map_obj(door, -1);
    storage->add_object(door);
    storage->add_special(door);
    return door;
}

DoorFactory::DoorFactory(int mapWidth, Storage *storage, sf::Vector2f graphicOffset) :
storage(storage), mapWidth(mapWidth), graphicOffset(graphicOffset), tileSet(new std::vector<Texture>(5)){
    (*tileSet)[0].loadFromFile("../files/Button.png");
    for (int i = 0; i < 4; i ++){
        Rect<int> texture(i * tileWidth, 0, tileWidth, tileHeight);
        (*tileSet)[i + 1].loadFromFile("../files/Door.png", texture);
    }
    storage->add_tileSet(tileSet, entityTypeEnum::DOOR_TILE_SET);
}
