//
// Created by mikhail on 06.04.2022.
//

#include "Block.h"
#include "AnimationSetter.h"
#include "enums.h"
#include "globals.h"

using namespace dirEnum;
using namespace Globals;


void Block::next_animation_frame() {
    if (moveFrameCount){
        body.move(moveOffset);
        moveFrameCount--;
    }
}

int Block::set_animation(AnimationSetter &setter) {
    if (setter.isMoving(id)){
        switch (setter.getMoveDir()) {
            case UP :{
                moveOffset = static_cast<sf::Vector2f>(sf::Vector2i(0, -tileHeight / 3));
                break;
            }
            case RIGHT :{
                moveOffset = static_cast<sf::Vector2f>(sf::Vector2i(tileWidth / 3, 0));
                break;
            }
            case DOWN :{
                moveOffset = static_cast<sf::Vector2f>(sf::Vector2i(0, tileHeight / 3));
                break;
            }
            case LEFT :{
                moveOffset = static_cast<sf::Vector2f>(sf::Vector2i(-tileWidth / 3, 0));
                break;
            }
        }
        return moveFrameCount = 3;
    }
    return 0;
}

Block::Block(int id) : Object(id), Single(id) {}

void Block::render(sf::RenderWindow &window) {
    window.draw(body);
}
