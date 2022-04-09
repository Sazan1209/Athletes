//
// Created by mikhail on 04.04.2022.
//

#include "Empty.h"
#include "enums.h"

using namespace moveTypeEnum;

Empty::Empty() : Object(0) { }

void Empty::place(GameMap &m, size_t coord) { }

void Empty::displace(GameMap &m, size_t coord) { }

std::vector<int> Empty::getDirOffsets(int dir) { return {}; }

int Empty::getDirMoveType(int dir) { return EMPTY; }
