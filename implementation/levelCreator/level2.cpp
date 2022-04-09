//
// Created by mikhail on 20.03.2022.
//

#include "enums.h"
#include "MapObject.h"
#include "Special.h"
#include "LevelCreator.h"



int n = 10, m = 13;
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
    vector<std::pair<int, int>>
    lBordInit = {{1, 4}, {2, 4}, {3, 4}, {4, 4}, {8, 4}, {9, 4}, {10, 4}, {11, 4},
                 {11, 3}, {1, 7}, {2, 7}, {3, 7}, {8, 7}, {9, 7}, {10, 7}, {11, 7}};

    for (auto i : lBordInit)
        lBord.push_back(c(i.first, i.second));

    auto lBordObj = new LevelBord(lBord);

    int athDirMoveType[4] = {SIMPLE, SIMPLE, ATHLETE_DOWN, SIMPLE};
    auto ath1 = new Single(2, m, athDirMoveType);
    ath1 -> coord = c(4, 3);
    ath1 -> isSelectable = true;
    auto ath2 = new Single(3, m, athDirMoveType);
    ath2 -> coord = c(3, 8);
    ath2 -> isSelectable = true;
    auto ath3 = new Single(4, m, athDirMoveType);
    ath3 -> coord = c(4, 8);
    ath3 -> isSelectable = true;
    auto ath4 = new Single(5, m, athDirMoveType);
    ath4 -> coord = c(5, 8);
    ath4 -> isSelectable = true;
    auto ath5 = new Single(6, m, athDirMoveType);
    ath5 -> coord = c(6, 8);
    ath5 -> isSelectable = true;
    auto ath6 = new Single(7, m, athDirMoveType);
    ath6 -> coord = c(7, 8);
    ath6 -> isSelectable = true;
    auto ath7 = new Single(8, m, athDirMoveType);
    ath7 -> coord = c(8, 8);
    ath7 -> isSelectable = true;
    auto ath8 = new Single(9, m, athDirMoveType);
    ath8 -> coord = c(9, 8);
    ath8 -> isSelectable = true;


    vector<int> wonkyDirOffsets[4];
    wonkyDirOffsets[0] = {-m, -m + 1, -m + 2, 2 * m - 1, 2 * m, 2 * m + 2};
    wonkyDirOffsets[1] = {3, m + 2, 2 * m + 2, 3 * m + 3};
    wonkyDirOffsets[2] = {m, m + 2, 4 * m - 1, 4 * m, 4 * m + 1, 4 * m + 2};
    wonkyDirOffsets[3] = {-1, m, 2 * m, 3 * m - 2};

    int blockDirMoveType[4] = {SIMPLE, SIMPLE, SIMPLE, SIMPLE};

    vector<int> wonkyBordOffset = {0, 1, 2, m + 1, 2 * m + 1, 3 * m - 1, 3 * m, 3 * m + 1, 3 * m + 2};

    auto wonky = new Wonky(10, wonkyDirOffsets, blockDirMoveType, wonkyBordOffset);
    wonky -> coord = c(5, 4);

    flag_coord = c(11, 2);
    auto flag = new Flag(3, flag_coord);

    LevelCreator levelCreator("../../files/Level2.bin");
    levelCreator.begin_level(n, m);
    levelCreator.write_level_bord(*lBordObj);
    levelCreator.write_single(*ath1);
    levelCreator.write_single(*ath2);
    levelCreator.write_single(*ath3);
    levelCreator.write_single(*ath4);
    levelCreator.write_single(*ath5);
    levelCreator.write_single(*ath6);
    levelCreator.write_single(*ath7);
    levelCreator.write_single(*ath8);
    levelCreator.write_wonky(*wonky);
    levelCreator.write_flag(*flag);
}