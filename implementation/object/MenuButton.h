//
// Created by mikhail on 22.04.22.
//

#ifndef ATHLETES_MENUBUTTON_H
#define ATHLETES_MENUBUTTON_H


#include "Button.h"
#include "GraphicObject.h"

class MenuButtonFactory;

class MenuButton : public Button, public GraphicObject {
    bool click(sf::Event, Interface &interface) override;
    void render(sf::RenderWindow &window) override;
    MenuButton(int id, int levelNum);
    ~MenuButton() override = default;
private:
    sf::Sprite body;
    sf::Sprite text;
    const int levelNum;
    friend MenuButtonFactory;
};


#endif //ATHLETES_MENUBUTTON_H
