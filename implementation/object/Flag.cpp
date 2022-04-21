//
// Created by mikhail on 06.04.2022.
//

#include "Flag.h"
#include "GameMap.h"
#include "Message.h"
#include "enums.h"
#include "MapMaster.h"


bool Flag::specialAct(MapMaster &master) {
    if (selectable[master.getId(coord)]){
        master.win(id);
        return true;
    }
    return false;
}

Flag::Flag(int id) : Object(id), coord(-1){}

void Flag::render(sf::RenderWindow &window) {
    window.draw(body);
    if (displayVictoryScreen)
        window.draw(victoryScreen);
}

int Flag::set_animation(AnimationSetter &setter) {
    displayVictoryScreen = true;
    return 20;
}

void Flag::next_animation_frame() { }
