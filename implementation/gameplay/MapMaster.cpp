//
// Created by mikhail on 12.03.2022.
//

#include "enums.h"
#include "MapMaster.h"
#include "MapObject.h"
#include "Special.h"
#include <bitset>

void MapMaster::move(const vector<int> &athleteId, int dir) {
    std::bitset<maxObjCount> isMoved = {};
    std::bitset<maxObjCount> checkFall = {};

    //Check which objects have to be moved
    for (int currId : athleteId){
        std::bitset<maxObjCount> currMove = isMoved;
        if (moveObj(currId, dir,  currMove) )
            isMoved |= currMove;
    }

    for (int currId = 0; currId < maxObjCount; currId ++){
        if (!isMoved[currId]) continue;
        MapObject& curr = m.getById(currId);
        checkFall[currId] = true;
        for (int offset : curr.dirOffsets[UP])
            checkFall[m.getId(curr.coord + offset)] = true;
        curr.displace(m);
        curr.place(m, curr.coord + step[dir]);
        //todo send updates to graphic module
    }

    if (checkSpecial())
        checkUpdates(checkFall);

    while (checkFall.any()){
        isMoved.reset();
        std::bitset<maxObjCount> newCheckFall = {};
        for(int currId = 0; currId < maxObjCount; currId ++){
            if (!checkFall[currId]) continue;
            std::bitset<maxObjCount> currMove = isMoved;
            if (moveObj(currId, DOWN,  currMove) )
                isMoved |= currMove;
        }

        for (int currId = 0; currId < maxObjCount; currId ++){
            if (!isMoved[currId]) continue;
            MapObject& curr = m.getById(currId);
            newCheckFall[currId] = true;
            for (int offset : curr.dirOffsets[UP])
                newCheckFall[m.getId(curr.coord + offset)] = true;
            curr.displace(m);
            curr.place(m, curr.coord + step[DOWN]);
            //todo send updates to graphic module
        }

        if (checkSpecial())
            checkUpdates(newCheckFall);

        checkFall = newCheckFall;
    }
}


bool MapMaster::moveObj(int id, int dir, std::bitset<maxObjCount> &currMove) {
    MapObject &curr = m.getById(id);
    if (currMove[curr.id]) return true;
    switch (curr.dirMoveType[dir]) {
        case EMPTY:
            return true;
        case NONE:
            return false;
        case SIMPLE: {
            currMove[id] = true;
            bool res = true;
            for (int offset: curr.dirOffsets[dir]) {
                int nextId = m.getId(curr.coord + offset);
                if ( !(res &= moveObj(nextId, dir, currMove)) ){} break; // If !res break
            }
            return res;
        }
        case ATHLETE_UP: {
            if  (currMove[m.getId(curr.coord + step[DOWN])] ||    //If the object below is moving up or there
                (m.getByCoord(curr.coord + step[RIGHT]).dirMoveType[dir] != EMPTY &&    //are non-void objects left and right
                 m.getByCoord(curr.coord + step[LEFT] ).dirMoveType[dir] != EMPTY) ){
                currMove[curr.id] = true;
                return moveObj(m.getId(curr.coord + step[UP]), dir, currMove);
            }
            else return false;
        }
        case ATHLETE_DOWN:{
            currMove[curr.id] = true;
            if (!moveObj((m.getId(curr.coord + step[DOWN])), dir, currMove))
                return false;
            if (m.getByCoord(curr.coord + step[RIGHT] + step[DOWN]).dirMoveType[dir] != EMPTY &&
                m.getByCoord(curr.coord + step[LEFT] + step[DOWN]).dirMoveType[dir] != EMPTY){
                std::bitset<maxObjCount> temp = currMove;
                if (moveObj((m.getId(curr.coord + step[RIGHT] + step[DOWN])), dir, temp)){
                    currMove |= temp;
                    return true;
                } else if (moveObj((m.getId(curr.coord + step[LEFT] + step[DOWN])), dir, currMove)){
                    return true;
                } else{
                    return false;
                }
            }
            return true;
        }
    }
    return false;
}

MapMaster::MapMaster(size_t n, size_t m) : m(n, m),
step{-static_cast<int>(m), 1, static_cast<int>(m), -1 },
toUpdate(){ }

bool MapMaster::checkSpecial() {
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

void MapMaster::checkUpdates(std::bitset<maxObjCount> &checkFall) {
    while (!toUpdate.empty()) {
        checkFall |= toUpdate.front();
        toUpdate.pop();
    }
}

void MapMaster::update(int id) {
    std::bitset<maxObjCount> checkFall = {};
    MapObject &curr = m.getById(id);
    for(int offset : curr.dirOffsets[UP])
        checkFall[m.getId(curr.coord + offset)] = true;
    toUpdate.push(checkFall);
}

void MapMaster::placeObj(MapObject *curr, size_t coord) { m.place(curr, coord); }

void MapMaster::placeSpec(Special *curr) {specList.push_back(curr);}

MapMaster::~MapMaster() {
    for (auto curr : specList){
        delete curr;
    }
}

