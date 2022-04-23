//
// Created by mikhail on 23.04.22.
//


#include "LevelCreator.h"

int main(){
    LevelCreator levelCreator("../files/Level4.bin",9, 13);
    levelCreator.begin_level();
    char lBord[] =
            "............."
            "............."
            "...........B."
            ".BBB...BBBBB."
            "............."
            "............."
            ".BB....BBBBB."
            "............."
            ".BBBBBBBBBBB."
            ".............";
    levelCreator.write_level_bord(lBord);
    char wonky[] =
            "......"
            "..BBB."
            "...B.."
            "...B.."
            ".BBBB."
            "......";
    levelCreator.write_wonky(2, 3, 3, wonky, 6, 6);
    int selectable = 0;
    for (auto curr : {3, 4, 5, 6, 7, 8, 9})
        selectable |= 1 << curr;
    levelCreator.write_flag(9, selectable, 11, 1);
    levelCreator.write_ath(3, 2, 2);
    levelCreator.write_ath(4, 3, 7);
    levelCreator.write_ath(5, 4, 7);
    levelCreator.write_ath(6, 5, 7);
    levelCreator.write_ath(7, 6, 7);
    levelCreator.write_ath(8, 7, 7);
    levelCreator.write_ath(9, 8, 7);
}