//
// Created by mikhail on 12.03.2022.
//

#ifndef ATHLETES_MAPOBJECT_H
#define ATHLETES_MAPOBJECT_H

#include <vector>
#include "Object.h"

class GameMap;

class MapObject : virtual public Object{
public:
    virtual std::vector<int> getDirOffsets(int dir) = 0;
    virtual int getDirMoveType(int dir) = 0;
    virtual void place(GameMap &m, size_t coord) = 0;
    virtual void displace(GameMap &m, size_t coord) = 0;
};


#endif //ATHLETES_MAPOBJECT_H
