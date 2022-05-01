//
// Created by mikhail on 22.04.22.
//

#include "Message.h"
#include "MenuButton.h"
#include "Interface.h"
#include "enums.h"

bool MenuButton::click(sf::Event event, Interface &interface) {
    if (event.mouseButton.button == sf::Mouse::Left){
        auto temp = sf::Vector2i(event.mouseButton.x, event.mouseButton.y);
        auto point = static_cast<sf::Vector2f>(temp);
        if (body.getGlobalBounds().contains(point)){
            interface.send_message({commTypeEnum::LEVEL_SEL, {levelNum}});
            return true;
        }
    }
    return false;
}

void MenuButton::render(sf::RenderWindow &window) {
    window.draw(body);
    window.draw(text);
}

MenuButton::MenuButton(int id, int levelNum) : Object(id), levelNum(levelNum) { }
