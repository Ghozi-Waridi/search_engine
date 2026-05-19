#ifndef TEXT_PROCESSOR_H
#define TEXT_PROCESSOR_H

#include <string>
#include <vector>

// Utility class for text processing
class TextProcessor {
public:
  // Simple tokenizer: lowercases and extracts alphabetic words
  static std::vector<std::string> tokenize(const std::string &text);
};

#endif // TEXT_PROCESSOR_H
