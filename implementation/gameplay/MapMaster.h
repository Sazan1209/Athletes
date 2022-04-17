//
// Created by mikhail on 12.03.2022.
//

#ifndef ATHLETES_MAPMASTER_H
#define ATHLETES_MAPMASTER_H

#include <bitset>
#include <queue>
#include "GameMap.h"
#include "globals.h"

class Special;
class GraphicLogic;

class MapMaster {

public:

    MapMaster(int n, int m);
    void set_graphic_logic(GraphicLogic *graphicLogic);

    void move(const std::vector<int> &athleteId, int dir);
    void place_obj(MapObject *curr, size_t coord);
    void place_spec(Special *curr);

private:
    constexpr static size_t maxObjCount = Globals::maxObjCount;
    std::vector<int> objIds;
    std::vector<Special *> specList;
    int currTurn = 0;

    void check_special();
    bool move_obj(int id, int dir, std::vector<int> &moved, std::bitset<maxObjCount> &movable,
                  std::bitset<maxObjCount> &stuck);
    bool move_simple(MapObject &curr, int dir, std::vector<int> &moved, std::bitset<maxObjCount> &movable,
                     std::bitset<maxObjCount> &stuck);
    bool move_ath(MapObject &curr, int dir, std::vector<int> &moved, std::bitset<maxObjCount> &movable,
                  std::bitset<maxObjCount> &stuck);

    GameMap gameMap;
    GraphicLogic *graphicLogic = nullptr;
};


#endif //ATHLETES_MAPMASTER_H
