//
// Created by mikhail on 03.04.2022.
//

#ifndef ATHLETES_OBJECT_H
#define ATHLETES_OBJECT_H


class Object {
public:
    inline explicit Object(int id) : id(id) {}
    virtual ~Object() = default;
    const int id;
};


#endif //ATHLETES_OBJECT_H
