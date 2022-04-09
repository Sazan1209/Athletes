//
// Created by mikhail on 04.04.2022.
//

#include "GraphicLogic.h"
#include "AnimationHandler.h"
#include "AnimationSetter.h"
#include "Renderer.h"
#include "Message.h"

void GraphicLogic::add_event(const Message &message) {eventLog.push(message);}

void GraphicLogic::graphic_loop() {
    while (!eventLog.empty()){
        std::pair<int, std::vector<int>> event(concat_event());
        animationSetter->set_animation(event);
        animationHandler->animate(animationFrames);
        renderer->render();
    }
    renderer->render();
}

std::pair<int, std::vector<int>> GraphicLogic::concat_event() {
    int currEventType = eventLog.front().type;
    int currTurn = eventLog.front().data[1];
    std::vector<int> res={};
    while (!eventLog.empty()){
        Message &currEvent = eventLog.front();
        if (currEvent.data[1] != currTurn)
            break;
        res.push_back(currEvent.data[0]); //Obj id
        eventLog.pop();
    }
    return {currEventType, res};
}

void GraphicLogic::set_links(AnimationSetter *aSetter, AnimationHandler *aHandler, Renderer *rend) {
    animationSetter = aSetter;
    animationHandler = aHandler;
    renderer = rend;
}
