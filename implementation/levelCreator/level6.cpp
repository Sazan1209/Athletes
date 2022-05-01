//
// Created by mikhail on 25.04.22.
//


#include "LevelCreator.h"
#include "enums.h"

using namespace dirEnum;

void level6(){
    LevelCreator levelCreator("../files/Level6.bin",7, 16);
    levelCreator.begin_level();
    char lBord[] =
            "................"
            "...BB..........."
            "...BB..........."
            "...BB.......D.P."
            "...BB....a_BBBB."
            "._aDD..a_BBBBBB."
            ".BBBBBBBBBBBBBB."
            "................";
    levelCreator.write_door(2, 8, 5, 3, 5, DOWN);
    levelCreator.write_door(3, 10, 4, 4, 5, DOWN);
    levelCreator.write_door(4, 1, 5, 12, 3, DOWN);
    levelCreator.write_level_bord(lBord);
    int selectable = 0;
    for (auto id : {5, 6, 7})
        selectable |= 1 << id;
    levelCreator.write_flag(8, selectable, 14, 3);
    levelCreator.write_ath(5, 2, 5);
    levelCreator.write_ath(6, 7, 5);
    levelCreator.write_ath(7, 9, 4);
}
