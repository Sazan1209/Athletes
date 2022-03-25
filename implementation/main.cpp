//
// Created by mikhail on 18.03.2022.
//

#include "GameMap.h"
#include "MapMaster.h"
#include "MapObject.h"
#include "Special.h"
#include "LevelTechLoader.h"
#include "enums.h"

size_t n = 0, m = 0;
size_t flag_coord = 0;
char *graphic;


int c(int x, int y) { return y * m + x; }
void printMap(GameMap &map) {
    for (size_t i = 1; i < n; i++) {
        for (size_t j = 1; j < m - 1; j++) {
            if (c(j, i) == flag_coord && map.getId(c(j, i)) == 0) {
                printf("P");
                continue;
            }
            printf("%c", graphic[map.getId(c(j, i))]);
        }
        printf("\n");
    }
}

void play_level(){
    char inp = ' ';
    int level = 0;
    while (inp != 'z'){
        if (!std::isspace(inp))printf("Choose level (1, 2)\n");
        scanf("%c", &inp);
        switch (inp) {
            case '1': level = 1;
                      inp = 'z';
                      break;
            case '2': level = 2;
                      inp = 'z';
                      break;
            case 'z': return;
            default:  break;
        }
    }

    char level1[] = "../files/Level1.bin";
    char level2[] = "../files/Level2.bin";
    char graphic2[] = ".B12345678N";
    char graphic1[] = ".B12N";


    char *fileName;
    if (level == 1){
        fileName = level1;
        n = 7;
        m = 11;
        flag_coord = 3 * m + 9;
        graphic = graphic1;
    }

    if (level == 2){
        fileName = level2;
        n = 10;
        m = 13;
        flag_coord = 11 + 2 * m;
        graphic = graphic2;
    }

    LevelTechLoader levelTechLoader;
    MapMaster *mapMaster = levelTechLoader.load_level(fileName);
    GameMap &gameMap = mapMaster->m;

    inp = '\0';
    vector<int> ids = {};
    while (inp != 'z') {
        switch (inp) {
            case 'w':
                mapMaster->move(ids, UP);
                break;
            case 'd':
                mapMaster->move(ids, RIGHT);
                break;
            case 's':
                mapMaster->move(ids, DOWN);
                break;
            case 'a':
                mapMaster->move(ids, LEFT);
                break;
            case 'c': {
                ids = {};
                int curr;
                while (true) {
                    scanf("%d", &curr);
                    if (curr == 0) break;
                    ids.push_back(curr + 1);
                }
                break;
            }
            case 'r': {
                delete mapMaster;
                mapMaster = levelTechLoader.load_level(fileName);
            }
            default:
                break;
        }
        if (mapMaster->didWin) {
            printf("A winner is you!\n\n");
            break;
        }
        if (!std::isspace(inp))
            printMap(gameMap);
        scanf("%c", &inp);
    }

}

int main() {
    LevelTechLoader levelTechLoader;
    char inp = '\0';
    while (inp != 'z'){
        if (!std::isspace(inp))
            printf("h for controls\n"
                   "s for level select\n");
        scanf("%c", &inp);
        switch (inp) {
            case 'h': printf("Control with wasd\n"
                             "r - for restart, z - for exit\n"
                             "c - for choosing athletes (list the numbers of the athletes, ending with 0)\n"
                             "P is the goal, N is a movable block, B is the level border, numbers are athletes\n");
                      break;
            case 's': printf("Choose level (1, 2)\n");
                      play_level();
            default:  break;
        }
    }

    MapMaster *mapMaster = levelTechLoader.load_level("../files/Level2.bin");
    GameMap &gameMap = mapMaster->m;
    flag_coord = c(11, 2);
    printf("Control with wasd\n"
           "r - for restart, z - for exit\n"
           "c - for choosing athletes (list the numbers of the athletes, ending with 0)\n"
           "P is the goal, N is a movable block, B is the level border, 1, 2 are athletes\n");
    vector<int> ids = {};
    while (inp != 'z') {
        switch (inp) {
            case 'w':
                mapMaster->move(ids, UP);
                break;
            case 'd':
                mapMaster->move(ids, RIGHT);
                break;
            case 's':
                mapMaster->move(ids, DOWN);
                break;
            case 'a':
                mapMaster->move(ids, LEFT);
                break;
            case 'c': {
                ids = {};
                int curr;
                while (true) {
                    scanf("%d", &curr);
                    if (curr == 0) break;
                    ids.push_back(curr + 1);
                }
                break;
            }
            case 'r': {
                delete mapMaster;
                mapMaster = levelTechLoader.load_level("../files/Level2.bin");
            }
            default:
                break;
        }
        if (mapMaster->didWin) {
            printf("A winner is you!\n");
            break;
        }
        if (!std::isspace(inp))
            printMap(gameMap);
        scanf("%c", &inp);
    }
}