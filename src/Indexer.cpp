#include "Indexer.h"
#include "TextProcessor.h"
#include <cmath>
#include <cstddef>
#include <string>
#include <unordered_map>

void Indexer::addDocument(int doc_id, const std::string &doc_name,
                          const std::string &content) {
  document_name[doc_id] = doc_name;
  std::vector<std::string> tokens = TextProcessor::tokenize(content);

  for (const std::string &token : tokens) {
    inverted_index[token][doc_id]++;
  }
  total_document++;
}

void Indexer::finalizedIndex() {
  std::unordered_map<int, double> doc_lenght_sq;

  for (const auto &[term, postings] : inverted_index) {
    double idf =
        std::log(static_cast<double>(total_document) / postings.size());

    for (const auto &[doc_id, tf] : postings) {
      double tf_idf = tf * idf;
      doc_lenght_sq[doc_id] += (tf_idf * tf_idf);
    }
  }

  for (const auto &[doc_id, lenght_sq] : doc_lenght_sq) {
    document_lenghts[doc_id] = std::sqrt(lenght_sq);
  }
}

int Indexer::getTotalDocument() const { return total_document; }

std::string Indexer::getDocuemtnName(int doc_id) const {
  auto it = document_name.find(doc_id);
  return it != document_name.end() ? it->second : "Unknown";
}

const std::unordered_map<int, int> *
Indexer::getPostings(const std::string &term) const {
  auto it = inverted_index.find(term);
  return it != inverted_index.end() ? &(it->second) : nullptr;
}

double Indexer::getDocumentLenght(int doc_id) const {
  auto it = document_lenghts.find(doc_id);
  return it != document_lenghts.end() ? it->second : 1.0;
}
