//
// Created by mikhail on 12.03.2022.
//

#ifndef ATHLETES_MAPMASTER_H
#define ATHLETES_MAPMASTER_H

#include <bitset>
#include <queue>
#include "GameMap.h"

using std::vector;

class GameMap;
class Special;

class MapMaster {

private:
    int step[4];
    const static size_t maxObjCount = 64;
    std::queue<std::bitset<maxObjCount>> toUpdate;
    vector<Special *> specList;

    bool checkSpecial();
    void checkUpdates(std::bitset<maxObjCount> &checkFall);
    bool moveObj(int id, int dir, std::bitset<maxObjCount> &currMove);
public:
    bool didWin = false; //todo remove this
    GameMap m; //todo move m back to private

    MapMaster(size_t n, size_t m);
    ~MapMaster();

    void move(const vector<int> &athleteId, int dir);
    void update(int id);
    void placeObj(MapObject *curr, size_t coord);
    void placeSpec(Special *curr);
};


#endif //ATHLETES_MAPMASTER_H
