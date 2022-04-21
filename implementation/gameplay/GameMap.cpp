//
// Created by mikhail on 12.03.2022.
//

#include "GameMap.h"
#include "MapObject.h"
#include "Empty.h"

void GameMap::set(int coord, int id) { grid[coord] = id; }

void GameMap::place(MapObject *obj, int coord) {
    objList.insert({obj -> id, {obj, coord}});
    obj -> place(*this, coord);
}

MapObject &GameMap::getById(int id) { return *objList.at(id).first; }

int GameMap::getId(int coord) { return grid[coord]; }

//if grid[coord] == id then grid[coord] = 0
void GameMap::unset(int coord, int id) { grid[coord] *= (grid[coord] != id); }

int GameMap::getCoord(int id) { return objList.at(id).second; }

void GameMap::change_coord(int id, int offset){
    auto &curr = getById(id);
    curr.displace(*this, objList.at(id).second);
    curr.place(*this, objList.at(id).second += offset);
}

void GameMap::change_coord(const std::vector<int> &ids, int offset){
    for (auto currId : ids){
        change_coord(currId, offset);
    }
}

GameMap::GameMap(int n, int m) : step{-m, 1, m, -1}, empty(){
    grid = new int[n * m]{};
    place(&empty, -1);
}

GameMap::~GameMap() {
    delete[] grid;
}

MapObject &GameMap::getByCoord(int coord){
    return *objList.at(grid[coord]).first;
}
