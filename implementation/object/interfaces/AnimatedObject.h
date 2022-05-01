//
// Created by mikhail on 04.04.2022.
//

#ifndef ATHLETES_ANIMATEDOBJECT_H
#define ATHLETES_ANIMATEDOBJECT_H

#include "GraphicObject.h"
class AnimationSetter;

class AnimatedObject : virtual public GraphicObject{
public:
    virtual void next_animation_frame() = 0;
    virtual int set_animation(AnimationSetter &setter) = 0;

    ~AnimatedObject() override = default;
};

#endif //ATHLETES_ANIMATEDOBJECT_H
