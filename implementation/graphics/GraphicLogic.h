//
// Created by mikhail on 04.04.2022.
//

#ifndef ATHLETES_GRAPHICLOGIC_H
#define ATHLETES_GRAPHICLOGIC_H

#include <queue>

#include "Message.h"

class AnimationSetter;
class AnimationHandler;
class Renderer;
class GameMap;

class GraphicLogic {
 public:
  void graphic_loop();
  void add_event(const Message& message);
  void set_links(AnimationSetter* animationSetter,
                 AnimationHandler* animationHandler, Renderer* renderer);
  GraphicLogic() = default;
  ~GraphicLogic() = default;

 private:
  std::queue<Message> eventLog;
  AnimationSetter* setter = nullptr;
  AnimationHandler* animationHandler = nullptr;
  Renderer* renderer = nullptr;
};

#endif  // ATHLETES_GRAPHICLOGIC_H
