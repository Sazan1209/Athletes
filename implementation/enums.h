//
// Created by mikhail on 12.03.2022.
//

#ifndef ATHLETES_ENUMS_H
#define ATHLETES_ENUMS_H


namespace moveTypeEnum{
    enum moveType{
        ATHLETE_DOWN,
        SIMPLE,
        NONE,
        EMPTY
    };
}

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
        RI_PRESS,
        LE_PRESS,
        UP_PRESS,
        DO_PRESS,
        WIN,
        ADD_ATH,
        CLEAR_ATH,
        MOVE_UP_EVENT,
        MOVE_RI_EVENT,
        MOVE_DO_EVENT,
        MOVE_LE_EVENT,
        SPECIAL_EVENT
    };
}
#endif //ATHLETES_ENUMS_H
