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
using namespace dirEnum;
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
            case Event::KeyReleased:{
                handle_key_release(event);
                break;
            }
            default: break;
        }
        renderer->render();
    }
}

bool Interface::handle_key(const Event &event) {
    switch (event.key.code) {
        case Keyboard::Escape:{
            send_message({ESC_PRESS, {}});
            return true;
        }
        case Keyboard::Right:{
            send_message({ARR_PRESS, {RIGHT}});
            return true;
        }
        case Keyboard::Left:{
            send_message({ARR_PRESS, {LEFT}});
            return true;
        }
        case Keyboard::Down:{
            send_message({ARR_PRESS, {DOWN}});
            return true;
        }
        case Keyboard::Up:{
            send_message({ARR_PRESS, {UP}});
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
        res |= curr->click(event, *this);
    }
    return res;
}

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

void Interface::send_message(const Message &message) {
    control->add_message(message);
}

bool Interface::shift_is_pressed() {
    return shiftPressed;
}
