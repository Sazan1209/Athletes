//
// Created by mikhail on 20.03.2022.
//

#include "enums.h"
#include "MapObject.h"
#include "Special.h"
#include "LevelCreator.h"

size_t n = 7, m = 11;
size_t flag_coord = 0;

int c(int x, int y) { return y * m + x; }

int main() {
    vector<int> lBord;
    for (int i = 0; i < m; i++) {
        lBord.push_back(c(i, 0));
        lBord.push_back(c(i, n - 1));
    }
    for (int i = 1; i < n - 1; i++) {
        lBord.push_back(c(0, i));
        lBord.push_back(c(m - 1, i));
    }
    for (auto i: {c(1, 2), c(2, 2), c(3, 2), c(1, 5), c(2, 5), c(3, 5),
                  c(7, 5), c(8, 5), c(9, 4)}) {
        lBord.push_back(i);
    }

    auto lBordObj = new LevelBord(lBord);

    int athDirMoveType[4] = {ATHLETE_UP, SIMPLE, ATHLETE_DOWN, SIMPLE};
    auto ath1 = new Single(2, m, athDirMoveType);
    ath1->coord = c(2, 1);
    ath1->isSelectable = true;
    auto ath2 = new Single(3, m, athDirMoveType);
    ath2 -> coord = c(2, 4);
    ath2->isSelectable = true;

    int blockDirMoveType[4] = {SIMPLE, SIMPLE, SIMPLE, SIMPLE};
    auto block = new Single(4, m, blockDirMoveType);
    block -> coord = c(3, 1);
    flag_coord = c(9, 3);
    auto flag = new Flag(3, flag_coord);

    LevelCreator levelCreator("../files/Level1.bin");
    levelCreator.begin_level(n, m);
    levelCreator.write_level_bord(*lBordObj);
    levelCreator.write_single(*ath1);
    levelCreator.write_single(*ath2);
    levelCreator.write_single(*block);
    levelCreator.write_flag(*flag);
}