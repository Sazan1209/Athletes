//
// Created by mikhail on 03.04.2022.
//

#ifndef ATHLETES_INTERFACE_H
#define ATHLETES_INTERFACE_H

#include "vector"
#include "SFML/Window.hpp"
class Button;
class Control;
class Renderer;
class Message;

class Interface {
public:
    void read_input();
    Interface() = default;
    void set_links(sf::Window *window, Control *control, Renderer *renderer);
    void add_button(Button *button);
    void send_message(const Message& message);
    bool shift_is_pressed();
private:
    bool handle_key(const sf::Event &event);
    bool handle_click(const sf::Event &event);
    bool handle_key_release(const sf::Event &event);

    std::vector<Button *> buttonList;
    sf::Window *window = nullptr;
    Renderer *renderer = nullptr;
    Control *control = nullptr;
    bool shiftPressed = false;
};


#endif //ATHLETES_INTERFACE_H
