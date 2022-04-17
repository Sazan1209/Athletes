//
// Created by mikhail on 03.04.2022.
//

#ifndef ATHLETES_GRAPHICOBJECT_H
#define ATHLETES_GRAPHICOBJECT_H

#include "SFML/Graphics.hpp"
#include "Object.h"

class GraphicObject : virtual public Object {
public:
    virtual std::vector<sf::Sprite> &get_sprites() = 0;
};


#endif //ATHLETES_GRAPHICOBJECT_H
