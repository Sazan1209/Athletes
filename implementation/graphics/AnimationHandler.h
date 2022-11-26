//
// Created by mikhail on 04.04.2022.
//

#ifndef ATHLETES_ANIMATIONHANDLER_H
#define ATHLETES_ANIMATIONHANDLER_H

class AnimatedObject;
class Renderer;

#include <vector>

#include "SFML/System.hpp"

class AnimationHandler {
 public:
  void animate(int minFrames);
  void set_links(Renderer* renderer);
  void add_object(AnimatedObject* object);
  AnimationHandler() = default;
  ~AnimationHandler() = default;

 private:
  sf::Clock timer;
  std::vector<AnimatedObject*> objects;
  const sf::Time frameLength = sf::microseconds(80000);  // todo set frameLength
  Renderer* renderer = nullptr;
};

#endif  // ATHLETES_ANIMATIONHANDLER_H
