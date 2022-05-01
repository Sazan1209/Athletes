//
// Created by mikhail on 23.04.22.
//

#ifndef ATHLETES_WONKY_H
#define ATHLETES_WONKY_H

#include "AnimatedObject.h"
#include "MapObject.h"
class WonkyFactory;

class Wonky : public MapObject, public AnimatedObject{
    bool move(MapMaster &master, MoveState &state, int dir) override;
    void place(GameMap &m, int coord) override;
    void displace(GameMap &m, int coord) override;
    void render(sf::RenderWindow &window) override;
    int set_animation(AnimationSetter &setter) override;
    void next_animation_frame() override;
    ~Wonky() override = default;
    explicit Wonky(int id);
private:
    std::vector<sf::Sprite> sprites;
    std::vector<int> offsets;
    sf::Vector2f moveOffset;
    int moveFrameCount = 0;
    friend WonkyFactory;
};


#endif //ATHLETES_WONKY_H
