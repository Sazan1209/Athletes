//
// Created by mikhail on 06.04.2022.
//

#ifndef ATHLETES_BLOCK_H
#define ATHLETES_BLOCK_H


#include "Single.h"
#include "AnimatedObject.h"

class BlockFactory;

class Block : virtual public Single, virtual public AnimatedObject  {
public:
    int set_animation(AnimationSetter &setter) override;
    void next_animation_frame() override;
    void render(sf::RenderWindow &window) override;
    explicit Block(int id);
    ~Block() override = default;

private:
    sf::Sprite body;
    sf::Vector2f moveOffset{};
    int moveFrameCount = 0;
    friend BlockFactory;
};


#endif //ATHLETES_BLOCK_H
