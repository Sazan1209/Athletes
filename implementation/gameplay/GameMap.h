//
// Created by mikhail on 12.03.2022.
//

#ifndef ATHLETES_GAMEMAP_H
#define ATHLETES_GAMEMAP_H

#include <unordered_map>
#include <vector>
#include "Empty.h"

class MapObject;

class GameMap {
public:
    const int step[4];
    // Sets the grid cell with coordinate coord with id
    // Does not check for out of bound errors
    void set(int coord, int id);
    // Sets the cell at coord to 0 if it was set with id
    void unset(int coord, int id);
    // Returns the object at coordinate coord
    int getId(int coord);
    MapObject& getByCoord(int coord);
    MapObject& getById(int id);
    int getCoord(int id);
    GameMap(int n, int m);
    virtual ~GameMap();
protected:
    //Places an object on map with coordinate coord
    //Cannot be called more than once per object
    void place(MapObject *curr, int coord);
    void change_coord(int id, int offset);
    void change_coord(const std::vector<int> &ids, int offset);
private:
    Empty empty;
    int* grid;
    std::unordered_map<int, std::pair<MapObject *, int>> objList;
};


#endif //ATHLETES_GAMEMAP_H
