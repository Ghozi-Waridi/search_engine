#ifndef EVALUATOR_H
#define EVALUATOR_H

#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

class Evaluator {
public:
  static void
  evaluate(const std::string &query,
           const std::vector<std::pair<int, double>> &search_results,
           const std::unordered_set<int> &ground_truth);
};

#endif // EVALUATOR_H
