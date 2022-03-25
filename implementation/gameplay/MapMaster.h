//
// Created by mikhail on 12.03.2022.
//

#ifndef ATHLETES_MAPMASTER_H
#define ATHLETES_MAPMASTER_H

#include <bitset>
#include <queue>
#include "GameMap.h"

class GameMap;
class Special;

class MapMaster {

private:
    int step[4];
    const static size_t maxObjCount = 32;
    std::vector<int> objIds;
    std::vector<Special *> specList;

    bool check_special();
    bool move_obj(int id, int dir, std::vector<int> &moved, std::bitset<maxObjCount> &movable, std::bitset<maxObjCount> &stuck);
    bool move_simple(MapObject &curr, int dir, std::vector<int> &moved, std::bitset<maxObjCount> &movable,
                     std::bitset<maxObjCount> &stuck);
    bool move_ath(MapObject &curr, int dir, std::vector<int> &moved, std::bitset<maxObjCount> &movable,
                  std::bitset<maxObjCount> &stuck);
public:
    bool didWin = false; //todo remove this
    GameMap m; //todo move m back to private

    MapMaster(size_t n, size_t m);
    ~MapMaster();

    void move(const std::vector<int> &athleteId, int dir);
    void place_obj(MapObject *curr, size_t coord);
    void place_spec(Special *curr);
};


#endif //ATHLETES_MAPMASTER_H
