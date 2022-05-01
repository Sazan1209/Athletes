//
// Created by mikhail on 04.04.2022.
//

#ifndef ATHLETES_EMPTY_H
#define ATHLETES_EMPTY_H

#include "MapObject.h"

class Empty : public MapObject {
public:

    bool move(MapMaster &master, MoveState &state, int dir) override;
    void place(GameMap &m, int coord) override;
    void displace(GameMap &m, int coord) override;
    Empty();
    ~Empty() override = default;
};

#endif //ATHLETES_EMPTY_H
