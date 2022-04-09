//
// Created by mikhail on 03.04.2022.
//

#ifndef ATHLETES_BUTTON_H
#define ATHLETES_BUTTON_H

#include <SFML/Window.hpp>
#include "Object.h"

class Button : virtual public Object{
public:
    virtual bool click(sf::Event, bool shift) = 0;
    virtual bool mouseover(sf::Event) = 0;
};


#endif //ATHLETES_BUTTON_H
