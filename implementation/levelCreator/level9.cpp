//
// Created by mikhail on 26.04.22.
//

#include "LevelCreator.h"

void level9(){
    LevelCreator levelCreator("../files/Level9.bin", 10, 12);
    levelCreator.begin_level();
    char lBord[] =
            "............"
            "......F....."
            "............"
            "............"
            ".B........B."
            ".B......-.B."
            ".B.----.-.B."
            ".B........B."
            ".BBBBBBBBBB."
            "............";
    char wonky1[] =
            "......"
            ".BBBB."
            "......";
    char wonky2[] =
            "..."
            ".B."
            ".B."
            "...";
    levelCreator.write_level_bord(lBord);
    levelCreator.write_wonky(2, 3, 6, wonky1, 3, 6);
    levelCreator.write_wonky(3, 8, 5, wonky2, 4, 3);
    int selectable = 0;
    for (auto id : {4, 5, 6, 7})
        selectable |= 1 << id;
    levelCreator.write_flag(8, selectable, 6, 1);
    levelCreator.write_ath(4, 5, 7);
    levelCreator.write_ath(5, 6, 7);
    levelCreator.write_ath(6, 7, 7);
    levelCreator.write_ath(7, 8, 7);
}