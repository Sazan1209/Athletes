//
// Created by mikhail on 04.04.2022.
//

#include "GraphicLogic.h"
#include "AnimationHandler.h"
#include "AnimationSetter.h"
#include "Renderer.h"
#include "Message.h"
#include "enums.h"

using namespace commTypeEnum;

void GraphicLogic::add_event(const Message &message) {eventLog.push(message);}

void GraphicLogic::graphic_loop() {
    while (!eventLog.empty()){
        auto &event = eventLog.front();
        int animFrames = 0;
        switch (event.type) {
            case MOVE_EVENT:
                animFrames = setter->set_move_anim( event.data[0],{event.data.begin() + 1, event.data.end()});
                break;
            case SPECIAL_EVENT:
                animFrames = setter->set_special_anim(event.data);
                break;
            case WIN:
                return;
        }
        eventLog.pop();
        animationHandler->animate(animFrames);
        setter->set_still_anim();
    }
    renderer->render();
}

void GraphicLogic::set_links(AnimationSetter *aSetter, AnimationHandler *aHandler, Renderer *rend) {
    setter = aSetter;
    animationHandler = aHandler;
    renderer = rend;
}
