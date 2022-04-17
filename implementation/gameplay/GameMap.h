//
// Created by mikhail on 12.03.2022.
//

#ifndef ATHLETES_GAMEMAP_H
#define ATHLETES_GAMEMAP_H

#include <unordered_map>
#include <vector>


class MapObject;

class GameMap {
public:
    const int step[4];
    // Sets the grid cell with coordinate coord with id
    // Does not check for out of bound errors
    void set(size_t coord, int id);
    void unset(size_t coord, int id);
    // Returns the object at coordinate coord
    int getId(size_t coord);
    MapObject& getByCoord(size_t coord);
    MapObject& getById(int id);
    //Places an object on map with coordinate coord
    //Cannot be called more than once per object
    void place(MapObject *curr, size_t coord);
    void move(int id, int dir);
    void move(const std::vector<int> &ids, int dir);
    size_t getCoord(int id);
    GameMap(int n, int m);
    ~GameMap();

private:
    int* grid;
    std::unordered_map<int, std::pair<MapObject *, unsigned>> objList;
};


#endif //ATHLETES_GAMEMAP_H
