//
// Created by mikhail on 04.04.2022.
//

#include "AnimationHandler.h"
#include "AnimatedObject.h"
#include "Renderer.h"

void AnimationHandler::animate(int minFrames) {
    //I feel like this is a bad idea, but I don't know why
    do{
        if (timer.getElapsedTime() >= frameLen){
            for (auto curr : objList){
                curr->next_animation_frame();
            }
            minFrames --;
            timer.restart();
        }
        renderer->render();
    } while (minFrames > 0);
}

void AnimationHandler::set_links(Renderer *rend) {
    renderer = rend;
}

void AnimationHandler::add_obj(AnimatedObject *obj) {
    objList.push_back(obj);
}

