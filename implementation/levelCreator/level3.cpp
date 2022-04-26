//
// Created by mikhail on 26.04.22.
//

#include "LevelCreator.h"

void level3(){

    LevelCreator levelCreator("../files/Level3.bin", 9, 12);
    levelCreator.begin_level();
    char lBord[] =
            "............"
            "............"
            ".......N..F."
            ".B..N..N..B."
            ".B..B..B..B."
            ".Ba.N..B..B."
            ".BaaB.aB.aB."
            ".BBBBBBBBBB."
            "............";
    levelCreator.write_level_bord(lBord);
    int selectable = 0;
    for (auto id : {4, 5, 6, 7, 8})
        selectable |= 1 << id;
    levelCreator.write_flag(9, selectable, 10, 2);
    levelCreator.write_ath(4, 2, 6);
    levelCreator.write_ath(5, 3, 6);
    levelCreator.write_ath(6, 2, 5);
    levelCreator.write_ath(7, 6, 6);
    levelCreator.write_ath(8, 9, 6);
    levelCreator.write_block(10, 4, 5);
    levelCreator.write_block(11, 4, 3);
    levelCreator.write_block(12, 7, 3);
    levelCreator.write_block(13, 7, 2);
}
