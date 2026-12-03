#include "analyzer.hpp"
#include <map>

std::map<std::string, Generic> Analyzer::parse() {
  std::map<std::string, Generic> ParseOutput;

  for (int i = 0; i < arr.size(); i++) {

    if (arr[i].t == TokenType::COLON) {
      ParseOutput[arr[i - 1].text.value_or("Value not found")] =
          arr[i + 1].text.value_or("Value not found");
    }
  };

  return ParseOutput;
};
