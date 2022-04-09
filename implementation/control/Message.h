//
// Created by mikhail on 03.04.2022.
//

#ifndef ATHLETES_MESSAGE_H
#define ATHLETES_MESSAGE_H

#include <vector>

class Message {
public:
    inline Message(int type, std::vector<int> data) : type(type), data(std::move(data)){};
    inline Message(const Message &m) = default;
    int type;
    std::vector<int> data;
};


#endif //ATHLETES_MESSAGE_H
