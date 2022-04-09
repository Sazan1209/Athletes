//
// Created by mikhail on 04.04.2022.
//

#include "Renderer.h"
#include "GraphicObject.h"

using namespace sf;

void Renderer::render() {
    window->clear(Color(48, 10, 36));
    for (auto &obj : objList){
        for (auto &sprite : obj->get_sprites()){
            window->draw(sprite);
        }
    }
    window->display();
}

void Renderer::add_obj(GraphicObject *obj) {
    objList.push_back(obj);
}

void Renderer::set_window(sf::RenderWindow *wind) {
    window = wind;
}
