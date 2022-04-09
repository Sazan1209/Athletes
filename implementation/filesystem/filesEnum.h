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
        FLAG_TILE, //Tile sets have to go first
        ATHLETE,
        BLOCK,
        LEVEL_BORD,
        FLAG
    };
}

namespace filesConstants{
    constexpr int tileSetsNum = 4;
}

namespace storageTypesEnum{
    enum storageTypes{
        ANIMATED = 1,
        BUTTON = 2,
        GRAPHIC = 4,
        MAP = 8,
        SPECIAL = 16,
        INTERFACE,
        GRAPHIC_LOGIC,
        MAP_MASTER
    };
}

#endif //ATHLETES_FILESENUM_H
