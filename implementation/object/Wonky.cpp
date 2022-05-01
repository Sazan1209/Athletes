//
// Created by mikhail on 23.04.22.
//

#include "Wonky.h"
#include "MapMaster.h"
#include "MoveState.h"
#include "AnimationSetter.h"
#include "enums.h"
#include "globals.h"

using namespace Globals;
using namespace dirEnum;

bool Wonky::move(MapMaster &master, MoveState &state, int dir) {
    if (state.is_moving(id))
        return true;
    if (state.is_stuck(id))
        return false;
    state.add(id);
    int coord = master.getCoord(id);
    for (auto offset : offsets){
        auto &next = master.getByCoord(coord + offset + master.step[dir]);
        if (!next.move(master, state, dir))
            return false;
    }
    return true;
}

void Wonky::place(GameMap &map, int coord) {
    for (auto offset : offsets){
        map.set(coord + offset, id);
    }
}

void Wonky::displace(GameMap &map, int coord) {
    for (auto offset : offsets){
        map.unset(coord + offset, id);
    }
}

void Wonky::render(sf::RenderWindow &window) {
    for (auto &curr : sprites)
        window.draw(curr);
}

Wonky::Wonky(int id) : Object(id) { }

int Wonky::set_animation(AnimationSetter &setter) {
    if (!setter.isMoving(id))
        return 0;
    switch (setter.getMoveDir()) {
        case UP :{
            moveOffset = static_cast<sf::Vector2f>(sf::Vector2i(0, -tileHeight / 3));
            break;
        }
        case RIGHT :{
            moveOffset = static_cast<sf::Vector2f>(sf::Vector2i(tileWidth / 3, 0));
            break;
        }
        case DOWN :{
            moveOffset = static_cast<sf::Vector2f>(sf::Vector2i(0, tileHeight / 3));
            break;
        }
        case LEFT :{
            moveOffset = static_cast<sf::Vector2f>(sf::Vector2i(-tileWidth / 3, 0));
            break;
        }
    }
    return moveFrameCount = 3;
}

void Wonky::next_animation_frame() {
    if (!moveFrameCount)
        return;
    for (auto &curr : sprites)
        curr.move(moveOffset);
    moveFrameCount --;
}


