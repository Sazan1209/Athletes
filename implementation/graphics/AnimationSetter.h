//
// Created by mikhail on 04.04.2022.
//

#ifndef ATHLETES_ANIMATIONSETTER_H
#define ATHLETES_ANIMATIONSETTER_H

#include <vector>
#include <unordered_map>
#include "GameMap.h"
#include "enums.h"

class AnimatedObject;

class AnimationSetter : public GameMap{
public:
    void set_still_anim();
    int set_move_anim(int dir, const std::vector<int> &ids);
    int set_special_anim(const std::vector<int> &ids);
    bool isMoving(int id);
    int getMoveDir();
    AnimationSetter(int n, int m);
    ~AnimationSetter() override = default;
    void add_anim_obj(AnimatedObject *obj, bool alwaysSet = false);
    void add_obj(MapObject *obj, int coord);
private:
    int set_animation(const std::vector<int> &ids);
    std::unordered_map<int, std::pair<AnimatedObject *, bool>> animObjList{};
    std::vector<int> alwaysSet;
    int currDir = dirEnum::MIDDLE;

};

#endif //ATHLETES_ANIMATIONSETTER_H
