#include "Evaluator.h"
#include <iostream>
#include <unordered_set>

void Evaluator::evaluate(
    const std::string &query,
    const std::vector<std::pair<int, double>> &search_results,
    const std::unordered_set<int> &ground_truth) {

  std::cout << "=== Evaluation for Query: \"" << query << "\" ===" << std::endl;

  if (ground_truth.empty()) {
    std::cout << "No ground truth provided for this query." << std::endl;
    return;
  }

  std::unordered_set<int> retrieved_docs;
  for (const auto &res : search_results) {
    retrieved_docs.insert(res.first);
  }

  int true_positives = 0;
  for (int doc_id : retrieved_docs) {
    if (ground_truth.find(doc_id) != ground_truth.end()) {
      true_positives++;
    }
  }

  double precision =
      retrieved_docs.empty()
          ? 0.0
          : static_cast<double>(true_positives) / retrieved_docs.size();

  double recall = ground_truth.empty() ? 0.0
                                       : static_cast<double>(true_positives) /
                                             ground_truth.size();

  double f1_score = (precision + recall == 0.0)
                        ? 0.0
                        : 2.0 * (precision * recall) / (precision + recall);

  std::cout << "Total Relevant (Ground Truth): " << ground_truth.size()
            << std::endl;
  std::cout << "Total Retrieved              : " << retrieved_docs.size()
            << std::endl;
  std::cout << "True Positives (Intersection): " << true_positives << std::endl;
  std::cout << "Precision : " << precision << std::endl;
  std::cout << "Recall    : " << recall << std::endl;
  std::cout << "F1-Score  : " << f1_score << std::endl;
  std::cout << "======================================\n\n";
}
