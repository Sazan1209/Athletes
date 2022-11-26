//
// Created by mikhail on 04.04.2022.
//

#include "Empty.h"

Empty::Empty() : Object(0) {}

void Empty::place(GameMap& m, int coord) {}

void Empty::displace(GameMap& m, int coord) {}

bool Empty::move(MapMaster& master, MoveState& state, int direction) {
  return true;
}
