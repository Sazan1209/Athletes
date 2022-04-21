//
// Created by mikhail on 04.04.2022.
//

#include "Single.h"
#include "MoveState.h"
#include "MapMaster.h"

void Single::place(GameMap &m, int coord) {
    m.set(coord, id);
}

void Single::displace(GameMap &m, int coord) {
    m.unset(coord, id);
}

Single::Single(int id) : Object(id) {}

bool Single::move_simple(MapMaster &master, MoveState &state, int dir){
    state.add(id);
    int coord = master.getCoord(id);
    auto &next = master.getByCoord(coord + master.step[dir]);
    if (next.move(master, state, dir))
        return true;
    else{
        state.set_stuck(id);
        return false;
    }
}

bool Single::move(MapMaster &master, MoveState &state, int dir) {
    if (state.is_stuck(id))
        return false;
    if (state.is_moving(id))
        return true;
    return move_simple(master, state, dir);
}

