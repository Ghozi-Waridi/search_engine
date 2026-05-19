#ifndef INDEXER_H
#define INDEXER_H

#include <string>
#include <unordered_map>
class Indexer {
private:
  std::unordered_map<std::string, std::unordered_map<int, int>> inverted_index;
  std::unordered_map<int, double> document_lenghts;
  std::unordered_map<int, std::string> document_name;
  int total_document = 0;

public:
  void addDocument(int doc_id, const std::string &doc_name,
                   const std::string &content);
  void finalizedIndex();

  int getTotalDocument() const;
  std::string getDocuemtnName(int doc_id) const;
  const std::unordered_map<int, int> *
  getPostings(const std::string &term) const;
  double getDocumentLenght(int doc_id) const;
};

#endif // !INDEXER_H
