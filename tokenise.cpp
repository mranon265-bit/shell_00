#include"tokenise.h"

std::vector<std::string> tokenise(const std::string &line) {

  std::vector<std::string> tokens;
  std::string current;
  bool in_quotes = false;
  bool has_content = false; // track so "" produces an empty token

  for (char c : line) {
    if (in_quotes) {
      if (c == '"') {
        in_quotes = false;
      } else {
        current += c;
      }
    } else if (!in_quotes) {

      if (c == '"') {
        in_quotes = true;
        has_content = true; // "" is a real (empty) argument
      } else if (c == ' ' || c == '\t') {
        if (has_content) {
          tokens.push_back(current);
          current.clear();
          has_content = false;
        }
      } else {
        current += c;
        has_content = true;
      }
    }
  }
  if (has_content) {
    tokens.push_back(current);
  }
  return tokens;
}