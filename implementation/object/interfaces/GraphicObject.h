//
// Created by mikhail on 03.04.2022.
//

#ifndef ATHLETES_GRAPHICOBJECT_H
#define ATHLETES_GRAPHICOBJECT_H

#include "SFML/Graphics.hpp"
#include "Object.h"

class GraphicObject : virtual public Object {
public:
    virtual void render(sf::RenderWindow &window) = 0;
    ~GraphicObject() override = default;
};


#endif //ATHLETES_GRAPHICOBJECT_H
