//
// Created by mikhail on 12.03.2022.
//

#include "enums.h"
#include "MapMaster.h"
#include "MapObject.h"
#include "Special.h"
#include <bitset>
using std::bitset;
using std::vector;

void MapMaster::move(const vector<int> &ids, int dir) {
    vector<int> moved;
    std::bitset<maxObjCount> movable = {};
    std::bitset<maxObjCount> stuck = {};
    for (auto currId : ids){
        bitset<maxObjCount> temp_movable(movable);
        vector<int> temp_moved = {};
        if (move_obj(currId, dir, temp_moved, temp_movable, stuck) ){
            moved.insert(moved.end(), temp_moved.begin(), temp_moved.end());
            movable |= temp_movable;
        }
    }
    for (auto currId : moved){
        MapObject &obj = m.getById(currId);
        size_t newCoord = obj.coord + step[dir];
        obj.displace(m);
        obj.place(m, newCoord);
        //todo send messages to graphic module
    }
    if (!moved.empty()){
        check_special();
        move(objIds, DOWN);
    }
}


bool MapMaster::move_obj(int id, int dir, vector<int> &moved, bitset<maxObjCount> &movable, bitset<maxObjCount> &stuck) {
    if (movable[id]) return true;
    if (stuck[id]) return false;
    MapObject &curr = m.getById(id);
    int type = curr.dirMoveType[dir];
    switch (type) {
        case EMPTY: return movable[id] = true; //returns true and sets movable[id] as true
        case NONE: return !(stuck[id] = true); // returns false and sets stuck[id] as true
        case SIMPLE: return move_simple(curr, dir, moved, movable, stuck);
        case ATHLETE_DOWN: return move_ath(curr, dir, moved, movable, stuck);
        default: return false; //ideally this should raise some kind of error
    }
}

bool MapMaster::move_simple(MapObject &curr, int dir, vector<int> &moved, bitset<maxObjCount> &movable,
                            bitset<maxObjCount> &stuck) {
    movable[curr.id] = true;
    moved.push_back(curr.id);
    for (auto offset : curr.dirOffsets[dir]){
        if (!move_obj(m.getId(curr.coord + offset), dir, moved, movable, stuck)){
            stuck[curr.id] = true;
            return false;
        }
    }
    return true;
}

bool MapMaster::move_ath(MapObject &curr, int dir, vector<int> &moved, bitset<maxObjCount> &movable,
                         bitset<maxObjCount> &stuck) {
    //should probably raise some kind of error if dir != DOWN
    movable[curr.id] = true;
    moved.push_back(curr.id);
    if (!move_obj(m.getId(curr.coord + step[DOWN]), dir, moved, movable, stuck)){
        stuck[curr.id] = true;
        return false;
    }
    vector<int> temp_moved;
    bitset<maxObjCount> temp_movable(movable);
    if (move_obj(m.getId(curr.coord + step[DOWN] + step[RIGHT]), dir, temp_moved, temp_movable, stuck)){
        moved.insert(moved.end(), temp_moved.begin(), temp_moved.end());
        movable |= temp_movable;
        return true;
    }
    if (move_obj(m.getId(curr.coord + step[DOWN] + step[LEFT]), dir, moved, movable, stuck)){
        return true;
    }
    stuck[curr.id] = true;
    return false;
}

bool MapMaster::check_special() {
    bool checkUpdates = false;
    for (Special *obj : specList){
        if (obj -> checkIfRun(m)){
            switch (obj -> specialType) {
                case FLAG:{
                    //todo send message to graphic module
                    didWin = true;
                }
            }
            //todo implement actions based on specialType
        }
    }
    return checkUpdates;
}

void MapMaster::place_obj(MapObject *curr, size_t coord) {
    m.place(curr, coord);
    objIds.push_back(curr->id);
}

void MapMaster::place_spec(Special *curr) {specList.push_back(curr);}

MapMaster::~MapMaster() {
    for (auto curr : specList){
        delete curr;
    }
}

MapMaster::MapMaster(size_t n, size_t m) : m(n, m),
                                           step{-static_cast<int>(m), 1, static_cast<int>(m), -1 }{ }



