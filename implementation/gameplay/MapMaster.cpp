//
// Created by mikhail on 12.03.2022.
//

#include "MapMaster.h"
#include "MapObject.h"
#include "Special.h"
#include <bitset>
#include "enums.h"
#include "GraphicLogic.h"

using namespace dirEnum;
using namespace moveTypeEnum;
using namespace specialTypeEnum;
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
        gameMap.move(currId, dir);
        graphicLogic->add_event({commTypeEnum::MOVE_UP_EVENT + dir, {currId, currTurn}});
    }
    currTurn ++;
    if (!moved.empty()){
        check_special();
        move(objIds, DOWN);
    }
}


bool MapMaster::move_obj(int id, int dir, vector<int> &moved, bitset<maxObjCount> &movable, bitset<maxObjCount> &stuck) {
    if (movable[id]) return true;
    if (stuck[id]) return false;
    MapObject &curr = gameMap.getById(id);
    int type = curr.getDirMoveType(dir);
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
    size_t currCoord = gameMap.getCoord(curr.id);
    for (auto offset : curr.getDirOffsets(dir)){
        if (!move_obj(gameMap.getId(currCoord + offset), dir, moved, movable, stuck)){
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
    size_t currCoord = gameMap.getCoord(curr.id);
    const int *step = gameMap.step;
    if (!move_obj(gameMap.getId(currCoord + step[DOWN]), dir, moved, movable, stuck)){
        stuck[curr.id] = true;
        return false;
    }
    vector<int> temp_moved;
    bitset<maxObjCount> temp_movable(movable);
    if (move_obj(gameMap.getId(currCoord + step[DOWN] + step[RIGHT]), dir, temp_moved, temp_movable, stuck)){
        moved.insert(moved.end(), temp_moved.begin(), temp_moved.end());
        movable |= temp_movable;
        return true;
    }
    if (move_obj(gameMap.getId(currCoord + step[DOWN] + step[LEFT]), dir, moved, movable, stuck)){
        return true;
    }
    stuck[curr.id] = true;
    return false;
}

void MapMaster::check_special() {
    for (Special *obj : specList){
        if (obj -> checkIfRun(gameMap)){
            switch (obj->getSpecialType()) {
                case FLAG:{
                    graphicLogic->add_event({commTypeEnum::WIN, {}});
                }
            }
        }
    }
}

void MapMaster::place_obj(MapObject *curr, size_t coord) {
    gameMap.place(curr, coord);
    objIds.push_back(curr->id);
}

void MapMaster::place_spec(Special *curr) {specList.push_back(curr);}

void MapMaster::set_graphic_logic(GraphicLogic *gcLogic) {
    graphicLogic = gcLogic;
}

MapMaster::MapMaster(int n, int m) : gameMap(n, m){

}





