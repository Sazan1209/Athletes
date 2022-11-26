//
// Created by mikhail on 03.04.2022.
//

#ifndef ATHLETES_GRAPHICOBJECT_H
#define ATHLETES_GRAPHICOBJECT_H

#include "Object.h"
#include "SFML/Graphics.hpp"

class GraphicObject : virtual public Object {
 public:
  virtual void render(sf::RenderWindow& window) = 0;
  ~GraphicObject() override = default;
};

#endif  // ATHLETES_GRAPHICOBJECT_H
