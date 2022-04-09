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
    void setAnimation(AnimationSetter *setter) override;
    void nextAnimationFrame() override;
    std::vector<sf::Sprite> &get_sprites() override;
    Block(int id, int mapWidth);
    ~Block() = default;

private:
    std::vector<sf::Sprite> body;
    sf::Vector2f moveOffset{};
    int moveFrameCount = 0;
    friend BlockFactory;
};


#endif //ATHLETES_BLOCK_H
