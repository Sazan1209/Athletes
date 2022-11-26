//
// Created by mikhail on 04.04.2022.
//

#include "GraphicLogic.h"

#include "AnimationHandler.h"
#include "AnimationSetter.h"
#include "Message.h"
#include "Renderer.h"
#include "enums.h"

using namespace commTypeEnum;

void GraphicLogic::add_event(const Message& message) { eventLog.push(message); }

void GraphicLogic::graphic_loop() {
  while (!eventLog.empty()) {
    auto& event = eventLog.front();
    int frames = 0;
    switch (event.type) {
      case MOVE_EVENT:
        frames = setter->set_move_animation(
            event.data[0], {event.data.begin() + 1, event.data.end()});
        break;
      case SPECIAL_EVENT:
        frames = setter->set_special_animation(event.data);
        break;
      case WIN:
        return;
    }
    eventLog.pop();
    animationHandler->animate(frames);
    setter->set_still_animation();
  }
  renderer->render();
}

void GraphicLogic::set_links(AnimationSetter* setter1,
                             AnimationHandler* handler1, Renderer* renderer1) {
  setter = setter1;
  animationHandler = handler1;
  renderer = renderer1;
}
