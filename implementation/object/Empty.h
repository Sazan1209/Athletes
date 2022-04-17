//
// Created by mikhail on 04.04.2022.
//

#ifndef ATHLETES_EMPTY_H
#define ATHLETES_EMPTY_H

#include "MapObject.h"

class Empty : public MapObject {
public:
    void place(GameMap &m, size_t coord) override;
    void displace(GameMap &m, size_t coord) override;
    std::vector<int> getDirOffsets(int dir) override;
    int getDirMoveType(int dir) override;
    Empty();
    ~Empty() = default;
};

#endif //ATHLETES_EMPTY_H
