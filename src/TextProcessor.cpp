#include "TextProcessor.h"
#include <cctype>

std::vector<std::string> TextProcessor::tokenize(const std::string &text) {
  std::vector<std::string> tokens;
  std::string current_token;

  for (char c : text) {
    if (std::isalpha(static_cast<unsigned char>(c))) {
      current_token += std::tolower(static_cast<unsigned char>(c));
    } else if (!current_token.empty()) {
      tokens.push_back(current_token);
      current_token.clear();
    }
  }
  if (!current_token.empty()) {
    tokens.push_back(current_token);
  }
  return tokens;
}
