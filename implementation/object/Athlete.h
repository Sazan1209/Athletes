//
// Created by mikhail on 04.04.2022.
//

#ifndef ATHLETES_ATHLETE_H
#define ATHLETES_ATHLETE_H

#include "Button.h"
#include "Single.h"
#include "AnimatedObject.h"


class AthFactory;
class Control;

class Athlete : virtual public Button, virtual public Single, virtual public AnimatedObject{
public:
    bool mouseover(sf::Event) override;
    bool click(sf::Event, bool shift) override;
    void setAnimation(AnimationSetter *setter) override;
    void nextAnimationFrame() override;
    std::vector<sf::Sprite> &get_sprites() override;
    Athlete(int id, int mapWidth);
    ~Athlete() = default;

private:
    void move(int moveDir);

    Control *control = nullptr;
    sf::RectangleShape hitBox;
    std::vector<sf::Sprite> sprites;
    std::vector<sf::Sprite> tileSet;
    sf::Vector2f graphCoord;
    const int *currAnimationSpec[4] = {nullptr, nullptr, nullptr, nullptr}; //body, lHand, rHand, legs

    friend AthFactory;
};

namespace athleteEnums{
    enum animSpec{
        STEP_L, STEP_R, STILL,
        R_LOWERED, R_RAISED,
        L_LOWERED, L_RAISED,
        PUSH, BODY_TILE,
        PASS, END, MOVE //MOVE has to be last
    };
    constexpr static const int animationSpec[5][4] ={
            {MOVE + 0, MOVE + 0, MOVE + 0, END}, //move up
            {MOVE + 1, MOVE + 1, MOVE + 1, END}, //move right
            {MOVE + 2, MOVE + 2, MOVE + 2, END}, //move down
            {MOVE + 3, MOVE + 3, MOVE + 3, END}, //move left
    };
    enum animSpecType{
        MOVE_U, MOVE_R, MOVE_D, MOVE_L,
        L_PUSH_A, L_RAISE_A,
        R_PUSH_A, R_RAISE_A,
        WALK_R, WALK_L
    };
    enum bodyPart{
        BODY, L_HAND, R_HAND, LEGS
    };
}

#endif //ATHLETES_ATHLETE_H
