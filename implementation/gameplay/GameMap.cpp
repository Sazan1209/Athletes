//
// Created by mikhail on 12.03.2022.
//

#include "GameMap.h"
#include "MapObject.h"
#include "Empty.h"

void GameMap::set(size_t coord, int id) { grid[coord] = id; }

MapObject& GameMap::getByCoord(size_t coord) { return *objList.at(grid[coord]).first;}

void GameMap::place(MapObject *obj, size_t coord) {
    objList.insert({obj -> id, {obj, coord}});
    obj -> place(*this, coord);
}

MapObject &GameMap::getById(int id) { return *objList.at(id).first; }

int GameMap::getId(size_t coord) { return grid[coord]; }

//if grid[coord] == id then grid[coord] = 0
void GameMap::unset(size_t coord, int id) { grid[coord] *= (grid[coord] != id); }

size_t GameMap::getCoord(int id) { return objList[id].second; }

void GameMap::move(int id, int dir) {
    auto &curr = getById(id);
    curr.displace(*this, objList[id].second);
    curr.place(*this, objList[id].second += step[dir]);
}

void GameMap::move(const std::vector<int> &ids, int dir) {
    for (auto currId : ids){
        move(currId, dir);
    }
}

GameMap::GameMap(int n, int m) : step{-m, 1, m, -1}{
    grid = new int[n * m]{};
    auto empty = new Empty;
    place(empty, -1u);
}

GameMap::~GameMap() {
    delete[] grid;
    // todo delete &getById(0);
}