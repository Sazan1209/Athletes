//
// Created by mikhail on 20.04.22.
//

#include "MoveState.h"

void MoveState::save() {
    movable.emplace(movable.top());
    idCount.emplace(0);
}

void MoveState::discard() {
    movable.pop();
    ids.resize(ids.size() - idCount.top());
    idCount.pop();
}

void MoveState::merge() {
    auto currMovable = movable.top();
    movable.pop();
    movable.top() |= currMovable;
    auto currIdCount = idCount.top();
    idCount.pop();
    idCount.top() += currIdCount;
}

void MoveState::add(int id) {
    if (movable.top()[id])
        return;
    movable.top()[id] = true;
    idCount.top() ++;
    ids.push_back(id);
}

void MoveState::set_stuck(int id) {
    stuck[id] = false;
}

bool MoveState::is_moving(int id) {
    return movable.top()[id];
}

bool MoveState::is_stuck(int id) {
    return stuck[id];
}

std::vector<int> &MoveState::getIds() {
    return ids;
}

MoveState::MoveState() {
    movable.emplace(0);
    idCount.emplace(0);
    stuck = 0;
}
