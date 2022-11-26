//
// Created by mikhail on 04.04.2022.
//

#include "Renderer.h"

#include "GraphicObject.h"

using namespace sf;

void Renderer::render() {
  window->clear(Color(48, 10, 36));
  for (auto& object : objects) object->render(*window);
  window->display();
}

void Renderer::add_object(GraphicObject* obj) { objects.push_back(obj); }

void Renderer::set_window(sf::RenderWindow* wind) { window = wind; }
