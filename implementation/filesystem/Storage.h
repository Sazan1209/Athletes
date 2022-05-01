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
    void add_object(Object *obj);
    void add_map_obj(MapObject *obj, int coord);
    void add_anim_obj(AnimatedObject *obj, bool alwaysSet = false);
    void add_special(Special *obj);
    void add_graph_obj(GraphicObject *obj);
    void add_button(Button *obj);

    void add_tileSet(std::vector<sf::Texture>* tileSet, int type);
    void add_level(GraphicLogic *log, MapMaster *mast, AnimationSetter *set, AnimationHandler *hand, Renderer *rend,
                   Interface *inter);
    void add_menu(Renderer *rend, Interface *inter);
    void *get(int type);
    void clear();
private:
    std::vector<Object *> objList;
    GraphicLogic *graphicLogic;
    MapMaster *mapMaster;
    AnimationSetter *animationSetter;
    AnimationHandler *animationHandler;
    Renderer *renderer;
    Interface *interface;
    std::vector<std::vector<sf::Texture> *> tileSets{filesConstants::tileSetsNum};
};


#endif //ATHLETES_STORAGE_H
