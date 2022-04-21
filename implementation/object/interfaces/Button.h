//
// Created by mikhail on 03.04.2022.
//

#ifndef ATHLETES_BUTTON_H
#define ATHLETES_BUTTON_H

#include <SFML/Window.hpp>
#include "Object.h"

class Interface;

class Button : virtual public Object{
public:
    virtual bool click(sf::Event, Interface &interface) = 0;
    ~Button() override = default;
};


#endif //ATHLETES_BUTTON_H
