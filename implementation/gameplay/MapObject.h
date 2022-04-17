//
// Created by mikhail on 12.03.2022.
//

#ifndef ATHLETES_MAPOBJECT_H
#define ATHLETES_MAPOBJECT_H

#include <vector>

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
    virtual ~MapObject() = default;
};

class Single : public MapObject {
public:
    void place(GameMap &m, size_t coord) override;
    void displace(GameMap &m) override;
    Single(int id, int m, const int dirMoveType[4]);
    ~Single() override = default;
};

class Wonky : public MapObject {
public:
    void place(GameMap &m, size_t coord) override;
    void displace(GameMap &m) override;
    Wonky(int id, const vector<int> dirOffsets[4], const int dirMoveType[4], vector<int> &bordOffset);
    vector<int>& get_bord();
private:
    vector<int> bordOffset;
};

class LevelBord : public MapObject {
public:
    void place(GameMap &m, size_t coord) override;
    void displace(GameMap &m) override;
    explicit LevelBord(const vector<int> &bordAbsolute);
    ~LevelBord() override = default;
    vector<int> &get_bord();
private:
    vector<int> bordAbsolute;
};

class Empty : public MapObject{
public:
    void place(GameMap &m, size_t coord) override;
    void displace(GameMap &m) override;
    Empty();
    ~Empty() override = default;
};

#endif //ATHLETES_MAPOBJECT_H
