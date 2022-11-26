//
// Created by mikhail on 04.04.2022.
//

#include "Single.h"

#include "MapMaster.h"
#include "MoveState.h"

void Single::place(GameMap& map, int coord) { map.set(coord, id); }

void Single::displace(GameMap& map, int coord) { map.unset(coord, id); }

Single::Single(int id) : Object(id) {}

bool Single::move_simple(MapMaster& master, MoveState& state, int direction) {
  state.add(id);
  int coord = master.getCoord(id);
  auto& next = master.getByCoord(coord + master.step[direction]);
  if (next.move(master, state, direction))
    return true;
  else {
    state.set_stuck(id);
    return false;
  }
}

bool Single::move(MapMaster& master, MoveState& state, int direction) {
  if (state.is_stuck(id)) return false;
  if (state.is_moving(id)) return true;
  return move_simple(master, state, direction);
}
