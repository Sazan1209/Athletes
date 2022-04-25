//
// Created by mikhail on 23.04.22.
//


#include "LevelCreator.h"

void level4(){
    LevelCreator levelCreator("../files/Level4.bin",10, 13);
    levelCreator.begin_level();
    char lBord[] =
            "............."
            "............."
            "............."
            "...........B."
            ".BBB...BBBBB."
            "........BBBB."
            "........BBBB."
            ".BB...BBBBBB."
            "............."
            ".BBBBBBBBBBB."
            ".............";
    levelCreator.write_level_bord(lBord);
    char wonky[] =
            "......"
            "..BBB."
            "...B.."
            "...B.."
            ".BBB.."
            "......";
    levelCreator.write_wonky(2, 3, 4, wonky, 6, 6);
    int selectable = 0;
    for (auto curr : {3, 4, 5, 6, 7, 8, 9})
        selectable |= 1 << curr;
    levelCreator.write_flag(9, selectable, 11, 2);
    levelCreator.write_ath(3, 2, 3);
    levelCreator.write_ath(4, 3, 8);
    levelCreator.write_ath(5, 4, 8);
    levelCreator.write_ath(6, 5, 8);
    levelCreator.write_ath(7, 6, 8);
    levelCreator.write_ath(8, 7, 8);
    levelCreator.write_ath(9, 8, 8);
}