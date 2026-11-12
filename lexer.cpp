#include "lexer.hpp"
#include <format>
#include <fstream>
#include <iostream>
#include <optional>
#include <ostream>
#include <string>
#include <vector>

struct TokenType {
  char ch;
  std::optional<std::string> str;
};

TokenType Tokenizer(const std::string &token) {

  std::string subToken;

  if (token.front() == '{') {
    TokenType t;
    t.ch = '{';

    return t;
  }
  if (token.front() == '}') {
    TokenType t;
    t.ch = '}';

    return t;
  }
  if (token.front() == ' ') {
    for (char ch : token) {
      if (std::isspace(static_cast<unsigned char>(ch))) {
        continue;
      }
      subToken += ch;

      if (ch == ':') {
        break;
      }
    }

    TokenType t;
    t.ch = '"';
    t.str = subToken;
    return t;
  }
  // if (token == "{") {return TokenType::LEFT_BRACKET; }
  // if (token == "{") {return TokenType::LEFT_BRACKET; }

  TokenType t;
  t.ch = ' ';
  return t;
}

void LexAnalysis(const std::string FileName) {

  std::string jsonText;

  std::ifstream JsonFile(FileName);

  std::vector<std::string> lexArray;

  while (std::getline(JsonFile, jsonText)) {

    TokenType t;
    t = Tokenizer(jsonText);

    if (t.ch == '{') {
      lexArray.push_back("LEFT_BRACKET");
    } else if (t.ch == '}') {
      lexArray.push_back("RIGHT_BRACKET");
    } else if (t.ch == '"') {
      std::string fmtString = std::format("STRING({})", t.str.value_or("null"));
      lexArray.push_back(fmtString);
    } else if (t.ch == ' ') {
      lexArray.push_back("EMPTY");
    } else {
      std::cout << "Invalid char in json file";
      break;
    }
  };

  for (int i = 0; i < lexArray.size(); i++) {
    std::cout << lexArray[i] << std::endl;
  }
}
