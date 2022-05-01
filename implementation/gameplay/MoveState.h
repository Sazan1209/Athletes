//
// Created by mikhail on 20.04.22.
//

#ifndef ATHLETES_MOVESTATE_H
#define ATHLETES_MOVESTATE_H

#include <vector>
#include <stack>
#include <bitset>
#include "globals.h"

class MoveState {
public:
    void save();
    void discard();
    void merge();
    void add(int id);
    void set_stuck(int id);
    bool is_moving(int id);
    bool is_stuck(int id);
    std::vector<int>& getIds();
    MoveState();
private:
    std::stack<std::bitset<Globals::maxObjCount>> movable;
    std::stack<int> idCount;
    std::bitset<Globals::maxObjCount> stuck;
    std::vector<int> ids;
};


#endif //ATHLETES_MOVESTATE_H
