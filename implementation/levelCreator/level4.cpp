//
// Created by mikhail on 25.04.22.
//

#include "LevelCreator.h"
#include "enums.h"

using namespace dirEnum;

void level4(){
    LevelCreator levelCreator("../files/Level4.bin",7, 9);
    levelCreator.begin_level();
    char lBord[] =
            "........."
            "........."
            "....B...."
            ".BBBBB.B."
            ".B.....B."
            ".B.....B."
            ".BBBBBBB."
            ".........";
    levelCreator.write_door(2, 2, 5, 6, 3, RIGHT);
    levelCreator.write_level_bord(lBord);
    int selectable = 0;
    for (auto id : {3, 4, 5, 6})
        selectable |= 1 << id;
    levelCreator.write_flag(7, selectable, 1, 2);
    levelCreator.write_ath(3, 3, 5);
    levelCreator.write_ath(4, 4, 5);
    levelCreator.write_ath(5, 5, 5);
    levelCreator.write_ath(6, 6, 5);
}