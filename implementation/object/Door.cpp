//
// Created by mikhail on 24.04.22.
//

#include "Door.h"
#include "MapMaster.h"
#include "AnimationSetter.h"

bool Door::specialAct(MapMaster &master) {
    if (locked && master.getId(buttonCoord)){
        master.unset(doorCoord, id);
        locked = false;
        return true;
    }
    if (!locked && !master.getId(buttonCoord) && !master.getId(doorCoord)){
        master.set(doorCoord, id);
        locked = true;
        return true;
    }
    return false;
}

void Door::next_animation_frame() {
    if (!animFrames)
        return;
    body.move(moveOffset); //if animation ended then reverse move direction
    if (!--animFrames)
        moveOffset = -moveOffset;
}

int Door::set_animation(AnimationSetter &setter) {
    if (setter.getId(doorCoord))
        setter.unset(doorCoord, id);
    else
        setter.set(doorCoord, id);
    return animFrames = 3;
}

bool Door::move(MapMaster &master, MoveState &state, int dir) {
    return false;
}

void Door::render(sf::RenderWindow &window) {
    window.draw(body);
    window.draw(button);
}

void Door::place(GameMap &map, int coord) {
    map.set(doorCoord, id);
}

void Door::displace(GameMap &map, int coord) {
    map.unset(doorCoord, id);
}

Door::Door(int id) : Object(id) { }
