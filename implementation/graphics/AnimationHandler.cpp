//
// Created by mikhail on 04.04.2022.
//

#include "AnimationHandler.h"

#include "AnimatedObject.h"
#include "Renderer.h"

void AnimationHandler::animate(int minFrames) {
  // I feel like this is a bad idea, but I don't know why
  do {
    if (timer.getElapsedTime() >= frameLength) {
      for (auto curr : objects) {
        curr->next_animation_frame();
      }
      minFrames--;
      timer.restart();
    }
    renderer->render();
  } while (minFrames > 0);
}

void AnimationHandler::set_links(Renderer* renderer_1) {
  renderer = renderer_1;
}

void AnimationHandler::add_object(AnimatedObject* object) {
  objects.push_back(object);
}
