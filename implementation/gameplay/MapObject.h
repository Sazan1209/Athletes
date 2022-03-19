//
// Created by mikhail on 12.03.2022.
//

#ifndef ATHLETES_MAPOBJECT_H
#define ATHLETES_MAPOBJECT_H

#include <vector>
#include "../enums.h"

using std::vector;

class GameMap;

class MapObject {
public:

    const int id;

    bool isSelectable = false;
    size_t coord;
    vector<int> dirOffsets[4];
    int dirMoveType[4];

    virtual void place(GameMap &m, size_t coord) = 0;
    virtual void displace(GameMap &m) = 0;
    MapObject(int id, const vector<int> dirOffsets[4], const int dirMoveType[4]);
    //Used for non-movable objects. Does not initialise dirOffsets
    MapObject(int id, int moveType);
};

class Single : public MapObject {
public:
    void place(GameMap &m, size_t coord) override;
    void displace(GameMap &m) override;
    Single(int id, int m, const int dirMoveType[4]);
};

class Wonky : public MapObject {
public:
    void place(GameMap &m, size_t coord) override;

    void displace(GameMap &m) override;

private:
    vector<int> bordOffset;

};

class levelBord : public MapObject {
public:
    void place(GameMap &m, size_t coord) override;
    void displace(GameMap &m) override;
    explicit levelBord(const vector<int> &bordAbsolute);
private:
    vector<int> bordAbsolute;
};

class Empty : public MapObject{
public:
    void place(GameMap &m, size_t coord) override;
    void displace(GameMap &m) override;
    Empty();
};

#endif //ATHLETES_MAPOBJECT_H
