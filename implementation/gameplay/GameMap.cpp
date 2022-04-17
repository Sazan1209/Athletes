//
// Created by mikhail on 12.03.2022.
//

#include "GameMap.h"
#include "MapObject.h"

GameMap::GameMap(size_t n, size_t m): n(n), m(m) {
    grid = new int[n * m]{};
    auto empty = new Empty();
    objList.insert({0, empty});
}

GameMap::~GameMap() {
    for (auto i: objList){
        delete i.second;
    }
    delete[] grid;
}

void GameMap::set(size_t coord, int id) { grid[coord] = id; }

MapObject& GameMap::getByCoord(size_t coord) { return *objList.at(grid[coord]);}

void GameMap::place(MapObject *curr, size_t coord) {
    objList.insert({curr -> id, curr});
    curr -> place(*this, coord);
}

MapObject &GameMap::getById(int id) { return *objList.at(id); }

int GameMap::getId(size_t coord) {return grid[coord]; }

//if grid[coord] == id then grid[coord] = 0
void GameMap::unset(size_t coord, int id) {grid[coord] *= (grid[coord] != id);}