//
// Created by mikhail on 20.03.2022.
//

#include "LevelCreator.h"

void level1() {
    LevelCreator levelCreator("../files/Level1.bin",6, 13);
    levelCreator.begin_level();
    char lBord[] =
            "............."
            "............."
            "............."
            ".......BBB..."
            ".BBBBBBBBBBB."
            ".............";
    levelCreator.write_level_bord(lBord);
    levelCreator.write_flag(6, 4 | 8 | 16, 3, 1);
    levelCreator.write_ath(2, 3, 3);
    levelCreator.write_ath(3, 2, 3);
    levelCreator.write_ath(4, 10, 3);
    levelCreator.write_block(5, 8, 2);
}