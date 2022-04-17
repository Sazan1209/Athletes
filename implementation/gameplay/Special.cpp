//
// Created by mikhail on 12.03.2022.
//

#include "enums.h"
#include "Special.h"
#include "GameMap.h"
#include "MapObject.h"

Special::Special(int id, int specialType) : id(id), specialType(specialType){ }

void Flag::specialAct() { }

bool Flag::checkIfRun(GameMap &m) { return m.getByCoord(coord).isSelectable; }

Flag::Flag(int id, size_t coord) : Special(id, FLAG), coord(coord) { }

size_t Flag::get_coord() { return coord; }
