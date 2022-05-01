//
// Created by mikhail on 04.04.2022.
//

#ifndef ATHLETES_ANIMATIONHANDLER_H
#define ATHLETES_ANIMATIONHANDLER_H

class AnimatedObject;
class Renderer;

#include "SFML/System.hpp"
#include <vector>

class AnimationHandler {
public:
    void animate(int minFrames);
    void set_links(Renderer *renderer);
    void add_obj(AnimatedObject* obj);
    AnimationHandler() = default;
    ~AnimationHandler() = default;
private:
    sf::Clock timer;
    std::vector<AnimatedObject *> objList;
    const sf::Time frameLen = sf::microseconds(80000); //todo set frameLen
    Renderer *renderer = nullptr;
};


#endif //ATHLETES_ANIMATIONHANDLER_H
