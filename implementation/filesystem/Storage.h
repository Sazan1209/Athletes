//
// Created by mikhail on 07.04.2022.
//

#ifndef ATHLETES_STORAGE_H
#define ATHLETES_STORAGE_H

#include "SFML/Graphics.hpp"
#include "filesEnum.h"

class Object;
class GraphicLogic;
class MapMaster;
class AnimationHandler;
class AnimationSetter;
class Renderer;
class Interface;
class MapObject;
class GraphicObject;
class AnimatedObject;
class Button;
class Special;

class Storage {
 public:
  void add_object(Object* object);
  void add_map_obj(MapObject* object, int coord);
  void add_anim_obj(AnimatedObject* object, bool alwaysSet = false);
  void add_special(Special* object);
  void add_graph_obj(GraphicObject* object);
  void add_button(Button* object);

  void add_tileSet(std::vector<sf::Texture>* tileSet, int type);
  void add_level(GraphicLogic* logic, MapMaster* master,
                 AnimationSetter* setter, AnimationHandler* handler,
                 Renderer* renderer, Interface* interface);
  void add_menu(Renderer* renderer, Interface* interface);
  void* get(int type);
  void clear();

 private:
  std::vector<Object*> objectList;
  GraphicLogic* graphicLogic;
  MapMaster* mapMaster;
  AnimationSetter* animationSetter;
  AnimationHandler* animationHandler;
  Renderer* renderer;
  Interface* interface;
  std::vector<std::vector<sf::Texture>*> tileSets{filesConstants::tileSetsNum};
};

#endif  // ATHLETES_STORAGE_H
