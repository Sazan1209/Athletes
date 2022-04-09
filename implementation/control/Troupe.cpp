//
// Created by mikhail on 03.04.2022.
//

#include "Troupe.h"

void Troupe::add(int id) { ids.insert(id); }

void Troupe::clear() { ids = {}; }

std::vector<int> Troupe::get_ath_ids() {
    return {ids.begin(), ids.end()};
}
