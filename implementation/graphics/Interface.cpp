//
// Created by mikhail on 03.04.2022.
//

#include "Interface.h"
#include "Button.h"
#include "Control.h"
#include "Renderer.h"
#include "Message.h"
#include "enums.h"

using namespace commTypeEnum;

using namespace sf;


void Interface::add_button(Button *button) {buttonList.push_back(button); }

void Interface::read_input() {
    Event event{};
    while (window->pollEvent(event)){
        switch (event.type) {
            case Event::KeyPressed: {
                if (handle_key(event) )
                    return;
                break;
            }
            case Event::MouseButtonPressed: {
                if (handle_click(event) )
                    return;
                break;
            }
            case Event::MouseMoved: {
                if (handle_move(event) )
                    return;
                break;
            }
            case Event::KeyReleased:{
                handle_key_release(event);
            }
            default: break;
        }
        renderer->render();
    }
}

bool Interface::handle_key(const Event &event) {
    switch (event.key.code) {
        case Keyboard::Escape:{
            control->add_message({ESC_PRESS, {}});
            return true;
        }
        case Keyboard::Right:{
            control->add_message({RI_PRESS, {}});
            return true;
        }
        case Keyboard::Left:{
            control->add_message({LE_PRESS, {}});
            return true;
        }
        case Keyboard::Down:{
            control->add_message({DO_PRESS, {}});
            return true;
        }
        case Keyboard::Up:{
            control->add_message({UP_PRESS, {}});
            return true;
        }
        case Keyboard::LShift:
        case Keyboard::RShift: shiftPressed = true;
        default: return false;
    }
}

bool Interface::handle_click(const Event &event) {
    bool res = false;
    for (auto curr : buttonList){
        res |= curr->click(event, shiftPressed);
    }
    return res;
}

bool Interface::handle_move(const Event &event) {
    bool res = false;
    for (auto curr : buttonList){
        res |= curr->mouseover(event);
    }
    return res;
}

void Interface::clear_buttons() { buttonList = {}; }

bool Interface::handle_key_release(const Event &event) {
    switch (event.key.code) {
        case sf::Keyboard::LShift:
        case sf::Keyboard::RShift: shiftPressed = false;
        default: return false;
    }
}

void Interface::set_links(sf::Window *wind, Control *cont, Renderer *renderer1) {
    window = wind;
    control = cont;
    renderer = renderer1;
}


