//
// Created by mikhail on 23.04.22.
//

#include "LevelCreator.h"

void level0(){
    LevelCreator levelCreator("../files/Level0.bin",6, 11);
    levelCreator.begin_level();
    char lBord[] =
            "..........."
            "..........."
            "..........."
            "..........."
            ".BBBBBBBBB."
            "...........";
    levelCreator.write_level_bord(lBord);
    levelCreator.write_flag(3, 4, 9, 3);
    levelCreator.write_ath(2, 1, 3);
}