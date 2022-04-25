//
// Created by mikhail on 20.03.2022.
//

#include "LevelCreator.h"

void level1() {
    LevelCreator levelCreator("../files/Level1.bin",7, 11);
    levelCreator.begin_level();
    char lBord[] =
             "..........."
             "..........."
             ".BBB......."
             "..........."
             ".........B."
             ".BBB...BBB."
             ".BBBBBBBBB."
             "...........";
    levelCreator.write_level_bord(lBord);
    levelCreator.write_flag(5, 4 | 8, 9, 3);
    levelCreator.write_ath(2, 2, 1);
    levelCreator.write_ath(3, 2, 4);
    levelCreator.write_block(4, 3, 1);
}