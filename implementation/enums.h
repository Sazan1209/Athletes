//
// Created by mikhail on 12.03.2022.
//

#ifndef ATHLETES_ENUMS_H
#define ATHLETES_ENUMS_H

namespace specialTypeEnum{
    enum specialType{
        FLAG
    };
}

namespace dirEnum{
    enum dir{
        UP,
        RIGHT,
        DOWN,
        LEFT,
        MIDDLE
    };
}

namespace commTypeEnum{
    enum commType{
        ESC_PRESS,
        ARR_PRESS,
        LEVEL_SEL,
        WIN,
        ADD_ATH,
        CLEAR_ATH,
        MOVE_EVENT,
        SPECIAL_EVENT
    };
}
#endif //ATHLETES_ENUMS_H
