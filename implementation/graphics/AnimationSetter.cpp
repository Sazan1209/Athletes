//
// Created by mikhail on 04.04.2022.
//

#include "AnimationSetter.h"
#include "AnimatedObject.h"
#include "GameMap.h"
#include "enums.h"

using namespace commTypeEnum;
using namespace dirEnum;

int AnimationSetter::set_move_anim(int dir, const std::vector<int> &ids) {
    currDir = dir;
    for (auto currId : ids){
        animObjList[currId].second = true;
    }
    auto animFrames = set_animation(ids);
    change_coord(ids, step[dir]);
    for (auto currId : ids){
        animObjList[currId].second = false;
    }
    currDir = MIDDLE;
    return animFrames;
}

bool AnimationSetter::isMoving(int id) {
    return (animObjList.find(id) != animObjList.end()) && animObjList[id].second;
}

int AnimationSetter::getMoveDir() { return currDir; }

AnimationSetter::AnimationSetter(int n, int m) : GameMap(n, m){ }

void AnimationSetter::add_anim_obj(AnimatedObject *obj, bool aSet) {
    animObjList[obj->id] = {obj, false};
    if (aSet)
        alwaysSet.push_back(obj->id);
}

void AnimationSetter::add_obj(MapObject *obj, int coord) {
    place(obj, coord);
}

int AnimationSetter::set_special_anim(const std::vector<int> &ids) {
    return set_animation(ids);
}

int AnimationSetter::set_animation(const std::vector<int> &ids) {
    int animFrames = 0;
    for (auto currId : ids)
        animFrames = std::max(animFrames, animObjList.at(currId).first->set_animation(*this));
    for (auto currId : alwaysSet){
        if (!animObjList.at(currId).second)
            animFrames = std::max(animFrames, animObjList.at(currId).first->set_animation(*this));
    }
    return animFrames;
}

void AnimationSetter::set_still_anim() {
    set_animation({});
}




