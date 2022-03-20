//
// Created by mikhail on 12.03.2022.
//

#include "enums.h"
#include "MapObject.h"
#include "GameMap.h"

void Single::place(GameMap &m, size_t newCoord) { m.set(newCoord, id); coord = newCoord; }

void Single::displace(GameMap &m) { m.unset(coord, id); }

Single::Single(int id, int m, const int dirMoveType[4]) : MapObject(id, SIMPLE) {
    for (size_t i = 0; i < 4; i ++){
        this -> dirMoveType[i] = dirMoveType[i];
    }
    dirOffsets[UP] = {-m};
    dirOffsets[RIGHT] = {1};
    dirOffsets[DOWN] = {m};
    dirOffsets[LEFT] = {-1};
}


void Wonky::place(GameMap &m, size_t newCoord) {
    for (int i : bordOffset)
        m.set(newCoord + i, id);
    this ->coord = newCoord;
}

void Wonky::displace(GameMap &m) { for (int i : bordOffset) m.unset(coord + i, id); }

vector<int> &Wonky::get_bord() { return bordOffset; }

Wonky::Wonky(int id, const vector<int> *dirOffsets, const int *dirMoveType, vector<int> &bordOffset) :
MapObject(id, dirOffsets, dirMoveType), bordOffset(bordOffset){ }

void LevelBord::place(GameMap &m, size_t newCoord) { for(int i : bordAbsolute) m.set(i, id); }

void LevelBord::displace(GameMap &m) { for(int i : bordAbsolute) m.unset(i, id); }

LevelBord::LevelBord(const vector<int> &bordAbsolute) : bordAbsolute(bordAbsolute), MapObject(1, NONE) { }

vector<int> &LevelBord::get_bord() {return bordAbsolute; }

MapObject::MapObject(int id, const vector<int> dirOffsets[4], const int dirMoveType[4]) : id(id) {
    for (size_t i = 0; i < 4; i ++) {
        this -> dirOffsets[i] = dirOffsets[i];
        this -> dirMoveType[i] = dirMoveType[i];
    }
    coord = -1u;
}

MapObject::MapObject(int id, int moveType) : id(id), dirMoveType{moveType, moveType, moveType, moveType}{
    coord = -1u;
}

void Empty::place(GameMap &m, size_t coord) { }

void Empty::displace(GameMap &m) { }

Empty::Empty() : MapObject(0, EMPTY) { };
