//
// Created by mikhail on 07.04.2022.
//

#include "Storage.h"
#include "filesEnum.h"
#include "GraphicLogic.h"
#include "AnimationSetter.h"
#include "Renderer.h"
#include "MapMaster.h"
#include "AnimationHandler.h"
#include "Interface.h"
#include "Object.h"

using namespace storageTypesEnum;

void Storage::add_tileSet(std::vector<sf::Texture> *tileSet, int type) { tileSets[type] = tileSet; }

void Storage::add_level(GraphicLogic *log, MapMaster *mast, AnimationSetter *set, AnimationHandler *hand,
                        Renderer *rend, Interface *inter) {
    graphicLogic = log;
    mapMaster = mast;
    animationSetter = set;
    animationHandler = hand;
    renderer = rend;
    interface = inter;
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
    for (auto &curr : objList){
        delete curr;
        curr = nullptr;
    }
    for (auto &curr : tileSets){
        delete curr;
        curr = nullptr;
    }
}

void *Storage::get(int type) {
    switch (type) {
        case INTERFACE:
            return interface;
        case MAP_MASTER:
            return mapMaster;
        case GRAPHIC_LOGIC:
            return graphicLogic;
        default: return nullptr;
    }
}

void Storage::add_object(Object *obj) {
    objList.push_back(obj);
}

void Storage::add_map_obj(MapObject *obj, int coord) {
    mapMaster->place_obj(reinterpret_cast<MapObject *>(obj), coord);
    animationSetter->add_obj(reinterpret_cast<MapObject *>(obj), coord);
}

void Storage::add_anim_obj(AnimatedObject *obj, bool alwaysSet) {
    animationSetter->add_anim_obj(obj, alwaysSet);
    animationHandler->add_obj(obj);
}

void Storage::add_special(Special *obj) {
    mapMaster->place_spec(reinterpret_cast<Special *>(obj));
}

void Storage::add_graph_obj(GraphicObject *obj) {
    renderer->add_obj(reinterpret_cast<GraphicObject *>(obj));
}

void Storage::add_button(Button *obj) {
    interface->add_button(reinterpret_cast<Button *>(obj));
}

void Storage::add_menu(Renderer *rend, Interface *inter) {
    renderer = rend;
    interface = inter;
}
