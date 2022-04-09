//
// Created by mikhail on 04.04.2022.
//

#ifndef ATHLETES_SINGLE_H
#define ATHLETES_SINGLE_H

#include "MapObject.h"

class Single : virtual public MapObject{

public:
    std::vector<int> getDirOffsets(int dir) override;
    int getDirMoveType(int dir) override;
    void place(GameMap &m, size_t coord) override;
    void displace(GameMap &m, size_t coord) override;

    Single(int id, int mapWidth, std::vector<int> dirMoveType);
    ~Single() = default;

private:
    const int mapWidth;
    std::vector<int> dirMoveType;
};


#endif //ATHLETES_SINGLE_H
