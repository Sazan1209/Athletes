//
// Created by mikhail on 04.04.2022.
//

#include "AnimationSetter.h"
#include "AnimatedObject.h"
#include "GameMap.h"
#include "enums.h"

using namespace commTypeEnum;
using namespace dirEnum;

void AnimationSetter::set_animation(const std::pair<int, std::vector<int>> &event) {
    int eventType = event.first;
    if (eventType == MOVE_UP_EVENT) set_move_animation(UP, event.second);
    else if (eventType == MOVE_RI_EVENT) set_move_animation(RIGHT, event.second);
    else if (eventType == MOVE_DO_EVENT) set_move_animation(DOWN, event.second);
    else if (eventType == MOVE_LE_EVENT) set_move_animation(LEFT, event.second);
    //else if (eventType == SPECIAL_EVENT) set_special_animation(event.second);
}

void AnimationSetter::set_move_animation(int dir, const std::vector<int> &ids) {
    currDir = dir;
    for (auto currId : ids){
        animObjList[currId].second = true;
    }
    for (auto currId : ids){
        animObjList[currId].first->setAnimation(this);
    }
    move(ids, dir);
    for (auto currId : ids){
        animObjList[currId].second = false;
    }
    currDir = MIDDLE;
}

bool AnimationSetter::isMoving(int id) {
    return (animObjList.find(id) != animObjList.end()) && animObjList[id].second;
}

int AnimationSetter::getMoveDir() { return currDir; }

AnimationSetter::AnimationSetter(int n, int m) : GameMap(n, m){ }

void AnimationSetter::add_anim_obj(AnimatedObject *obj) {
    animObjList[obj->id] = {obj, false};
}


