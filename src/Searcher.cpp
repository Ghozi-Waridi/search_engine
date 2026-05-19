#include "Searcher.h"
#include "TextProcessor.h"
#include <algorithm>
#include <cmath>
#include <unordered_map>

Searcher::Searcher(const Indexer &idx) : indexer(idx) {}

std::vector<std::pair<int, double>> Searcher::search(const std::string &query) {
  std::vector<std::string> query_tokens = TextProcessor::tokenize(query);
  if (query_tokens.empty())
    return {};

  // Calculate Query TF (using raw frequency)
  std::unordered_map<std::string, int> query_tf;
  for (const std::string &token : query_tokens) {
    query_tf[token]++;
  }

  std::unordered_map<int, double> scores;
  double query_length_sq = 0.0;
  int N = indexer.getTotalDocument();

  for (const auto &[term, q_tf] : query_tf) {
    const auto *postings = indexer.getPostings(term);
    if (!postings)
      continue;

    double df = postings->size();
    double idf = std::log(static_cast<double>(N) / df);
    double q_tf_idf = q_tf * idf;

    query_length_sq += (q_tf_idf * q_tf_idf);

    // Calculate dot product (Query Vector * Doc Vector)
    for (const auto &[doc_id, d_tf] : *postings) {
      double d_tf_idf = d_tf * idf;
      scores[doc_id] += (q_tf_idf * d_tf_idf);
    }
  }

  if (query_length_sq == 0.0)
    return {};
  double query_length = std::sqrt(query_length_sq);

  std::vector<std::pair<int, double>> results;
  for (const auto &[doc_id, dot_product] : scores) {
    double doc_length = indexer.getDocumentLenght(doc_id);
    // Cosine Similarity = (A . B) / (|A| * |B|)
    double cosine_similarity = dot_product / (query_length * doc_length);
    results.push_back({doc_id, cosine_similarity});
  }

  // Sort descending by score
  std::sort(results.begin(), results.end(),
            [](const auto &a, const auto &b) { return a.second > b.second; });

  return results;
}
