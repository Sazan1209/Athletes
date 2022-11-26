//
// Created by mikhail on 03.04.2022.
//

#ifndef ATHLETES_TROUPE_H
#define ATHLETES_TROUPE_H

#include <unordered_set>
#include <vector>

class Troupe {
 public:
  void add(int id);
  void clear();
  std::vector<int> get_ath_ids();

 private:
  std::unordered_set<int> ids;
};

#endif  // ATHLETES_TROUPE_H
