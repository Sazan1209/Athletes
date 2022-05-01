//
// Created by mikhail on 04.04.2022.
//

#ifndef ATHLETES_SINGLE_H
#define ATHLETES_SINGLE_H

#include "MapObject.h"

class Single : virtual public MapObject{

public:
    bool move(MapMaster &master, MoveState &state, int dir) override;
    void place(GameMap &m, int coord) override;
    void displace(GameMap &m, int coord) override;

    explicit Single(int id);
    ~Single() override = default;

protected:
    bool move_simple(MapMaster &master, MoveState &state, int dir);
};


#endif //ATHLETES_SINGLE_H
