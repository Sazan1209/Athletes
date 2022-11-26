//
// Created by mikhail on 07.04.2022.
//

#include "Storage.h"

#include "AnimationHandler.h"
#include "AnimationSetter.h"
#include "GraphicLogic.h"
#include "Interface.h"
#include "MapMaster.h"
#include "Object.h"
#include "Renderer.h"
#include "filesEnum.h"

using namespace storageTypesEnum;

void Storage::add_tileSet(std::vector<sf::Texture>* tileSet, int type) {
  tileSets[type] = tileSet;
}

void Storage::add_level(GraphicLogic* log, MapMaster* master,
                        AnimationSetter* setter, AnimationHandler* handler,
                        Renderer* renderer1, Interface* interface1) {
  graphicLogic = log;
  mapMaster = master;
  animationSetter = setter;
  animationHandler = handler;
  renderer = renderer1;
  interface = interface1;
}

void Storage::clear() {
  delete graphicLogic;
  graphicLogic = nullptr;
  delete mapMaster;
  mapMaster = nullptr;
  delete animationSetter;
  animationSetter = nullptr;
  delete animationHandler;
  animationHandler = nullptr;
  delete renderer;
  renderer = nullptr;
  delete interface;
  interface = nullptr;
  for (auto& curr : objectList) {
    delete curr;
    curr = nullptr;
  }
  for (auto& curr : tileSets) {
    delete curr;
    curr = nullptr;
  }
}

void* Storage::get(int type) {
  switch (type) {
    case INTERFACE:
      return interface;
    case MAP_MASTER:
      return mapMaster;
    case GRAPHIC_LOGIC:
      return graphicLogic;
    default:
      return nullptr;
  }
}

void Storage::add_object(Object* object) { objectList.push_back(object); }

void Storage::add_map_obj(MapObject* object, int coord) {
  mapMaster->place_object(reinterpret_cast<MapObject*>(object), coord);
  animationSetter->add_object(reinterpret_cast<MapObject*>(object), coord);
}

void Storage::add_anim_obj(AnimatedObject* object, bool alwaysSet) {
  animationSetter->add_animated_object(object, alwaysSet);
  animationHandler->add_object(object);
}

void Storage::add_special(Special* object) {
  mapMaster->place_special(reinterpret_cast<Special*>(object));
}

void Storage::add_graph_obj(GraphicObject* object) {
  renderer->add_object(reinterpret_cast<GraphicObject*>(object));
}

void Storage::add_button(Button* object) {
  interface->add_button(reinterpret_cast<Button*>(object));
}

void Storage::add_menu(Renderer* renderer1, Interface* interface1) {
  renderer = renderer1;
  interface = interface1;
}
