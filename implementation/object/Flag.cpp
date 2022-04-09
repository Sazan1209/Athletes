//
// Created by mikhail on 06.04.2022.
//

#include "Flag.h"
#include "GameMap.h"
#include "Message.h"
#include "enums.h"

std::vector<sf::Sprite> &Flag::get_sprites() { return body; }

bool Flag::checkIfRun(GameMap &m) { return selectable[m.getId(coord)]; }

void Flag::specialAct() { }

int Flag::getSpecialType() { return specialTypeEnum::FLAG; }

Flag::Flag(int id) : Object(id), coord(-1u){}

