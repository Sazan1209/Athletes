//
// Created by mikhail on 04.04.2022.
//

#ifndef ATHLETES_RENDERER_H
#define ATHLETES_RENDERER_H

#include "SFML/Graphics.hpp"

class GraphicObject;

class Renderer {
public:
    void add_obj(GraphicObject *obj);
    void render();
    void set_window(sf::RenderWindow *window);
    Renderer() = default;
    ~Renderer() = default;
private:
    sf::RenderWindow *window = nullptr;
    std::vector<GraphicObject *> objList;
};


#endif //ATHLETES_RENDERER_H
