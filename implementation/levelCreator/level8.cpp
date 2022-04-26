//
// Created by mikhail on 23.04.22.
//

#include "LevelCreator.h"

void level8() {
    LevelCreator levelCreator("../files/Level8.bin", 8, 16);
    levelCreator.begin_level();
    char lBord[] =
            "................"
            "................"
            ".B...........BB."
            ".B...........BB."
            ".BBBB........BB."
            ".BBBB....BBBBBB."
            ".BBBBBBBBBBBBBB."
            "................";
    levelCreator.write_level_bord(lBord);
    levelCreator.write_flag(7, 1 << 2 | 1 << 3 | 1 << 4, 14, 1);
    levelCreator.write_ath(2, 5, 5);
    levelCreator.write_ath(3, 6, 5);
    levelCreator.write_ath(4, 7, 5);
    levelCreator.write_block(5, 4, 3);
    levelCreator.write_block(6, 9, 4);
}
