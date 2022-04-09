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
    void set_animation(const std::pair<int, std::vector<int>> &event);
    void set_move_animation(int dir, const std::vector<int> &ids);
    //void set_special_animation(const std::vector<int> &ids);
    bool isMoving(int id);
    int getMoveDir();
    AnimationSetter(int n, int m);
    ~AnimationSetter() = default;
    void add_anim_obj(AnimatedObject * obj);
private:
    std::unordered_map<int, std::pair<AnimatedObject *, bool>> animObjList{};
    int currDir = dirEnum::MIDDLE;
};

#endif //ATHLETES_ANIMATIONSETTER_H
