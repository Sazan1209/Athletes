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
    bool click(sf::Event, Interface &interface) override;

    int set_animation(AnimationSetter &setter) override;
    void next_animation_frame() override;

    void render(sf::RenderWindow &window) override;

    bool move(MapMaster &master, MoveState &state, int dir) override;

    explicit Athlete(int id);
    ~Athlete() override = default;

private:
    bool move_ath_down(MapMaster &master, MoveState &state);
    void move_sprites(int moveDir);

    std::vector<sf::Sprite> sprites;
    static std::vector<sf::Texture> *tileSet;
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
    constexpr static const int animationSpec[10][4] ={
            {MOVE + 0, MOVE + 0, MOVE + 0, END}, //move up
            {MOVE + 1, MOVE + 1, MOVE + 1, END}, //move right
            {MOVE + 2, MOVE + 2, MOVE + 2, END}, //move down
            {MOVE + 3, MOVE + 3, MOVE + 3, END}, //move left
            {PUSH, PASS, L_LOWERED, END},
            {PUSH, PASS, R_LOWERED, END},
            {L_LOWERED, PUSH, L_RAISED, END},
            {R_LOWERED, PUSH, R_RAISED, END},
            {STEP_L, STEP_L, STILL, END},
            {STEP_R, STEP_R, STILL, END}

    };
    enum animSpecType{
        MOVE_U,
        PUSH_L_A = 4, PUSH_R_A,
        L_RAISE_A, R_RAISE_A,
        WALK_R, WALK_L
    };
    enum bodyPart{
        BODY, L_HAND, R_HAND, LEGS
    };
}

#endif //ATHLETES_ATHLETE_H
