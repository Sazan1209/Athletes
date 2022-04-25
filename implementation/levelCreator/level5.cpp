//
// Created by mikhail on 24.04.22.
//


#include "LevelCreator.h"

void level5(){
    LevelCreator levelCreator("../files/Level5.bin",7, 12);
    levelCreator.begin_level();
    char lBord[] =
            "............"
            "............"
            ".B.......BB."
            ".B.......BB."
            ".B.......BB."
            ".BBBBBBBBBB."
            "............";
    levelCreator.write_level_bord(lBord);
    char wonky1[] =
            "......."
            ".BBBBB."
            ".......";
    levelCreator.write_wonky(2, 3, 2, wonky1, 3, 7);
    char wonky2[] =
            "....."
            ".BBB."
            ".....";
    levelCreator.write_wonky(3, 4, 3, wonky2, 3, 5);
    levelCreator.write_block(4, 5, 4);
    levelCreator.write_flag(8, 1 << 6 | 1 << 7, 10, 1);
    levelCreator.write_ath(6, 6, 4);
    levelCreator.write_ath(7, 7, 4);
}