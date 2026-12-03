#pragma once
#include "lexer.hpp"
#include <map>
#include <string>
#include <variant>
#include <vector>

using Generic = std::variant<int, bool, std::string>;

class Analyzer {
public:
  Analyzer(const std::vector<Token> &a) { arr = a; };

  std::map<std::string, Generic> parse();

private:
  std::vector<Token> arr;
};
