//
// Created by mikhail on 20.03.2022.
//

#ifndef ATHLETES_FILESENUM_H
#define ATHLETES_FILESENUM_H


namespace entityTypeEnum{
    enum entityTypes{
        ATHLETE_TILE_SET,
        BLOCK_TILE_SET,
        L_BORD_TILE_SET,
        WONKY_TILE_SET,
        FLAG_TILE,
        DOOR_TILE_SET,
        MENU_BUTTON_TILE_SET, //tile sets have to go first
        ATHLETE,
        BLOCK,
        LEVEL_BORD,
        DOOR,
        WONKY,
        FLAG
    };
}

namespace filesConstants{
    constexpr int tileSetsNum = 7;
}

namespace storageTypesEnum{
    enum storageTypes{
        INTERFACE,
        GRAPHIC_LOGIC,
        MAP_MASTER
    };
}

#endif //ATHLETES_FILESENUM_H
