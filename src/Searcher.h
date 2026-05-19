#ifndef SEARCHER_H
#define SEARCHER_H

#include "Indexer.h"
#include <utility>
#include <vector>
class Searcher {
private:
  const Indexer &indexer;

public:
  Searcher(const Indexer &idx);
  std::vector<std::pair<int, double>> search(const std::string &query);
};
#endif // !SEARCHER_H
