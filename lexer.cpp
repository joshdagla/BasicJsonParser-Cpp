#include "lexer.hpp"
#include <fstream>
#include <iostream>
#include <ostream>
#include <string>
#include <vector>

enum class TokenType {
  LEFT_BRACKET,
  COLON,
  RIGHT_BRACKET,
  STRING,
  INT,
  BOOL,
  EMPTY
};

TokenType Tokenizer(const std::string &token) {

  if (token == "{") {
    return TokenType::LEFT_BRACKET;
  }
  if (token == "}") {
    return TokenType::RIGHT_BRACKET;
  }
  if (token == ":") {
    return TokenType::COLON;
  }
  if (token == "\"") {
    return TokenType::STRING;
  }
  // if (token == "{") {return TokenType::LEFT_BRACKET; }
  // if (token == "{") {return TokenType::LEFT_BRACKET; }

  return TokenType::EMPTY;
}

void LexAnalysis(const std::string FileName) {

  std::string jsonText;

  std::ifstream JsonFile(FileName);

  std::vector<std::string> lexArray;

  while (std::getline(JsonFile, jsonText)) {

    switch (Tokenizer(jsonText)) {
    case TokenType::LEFT_BRACKET:
      lexArray.push_back("LEFT_BRACKET");
      break;
    case TokenType::RIGHT_BRACKET:
      lexArray.push_back("RIGHT_BRACKET");
      break;
    case TokenType::COLON:
      lexArray.push_back("COLON");
      break;
    case TokenType::STRING:
      lexArray.push_back("STRING");
      break;
    case TokenType::EMPTY:
      lexArray.push_back("EMPTY");
      break;
    default:
      std::cout << "Invalid char in json file";
      break;
    }
  };

  for (int i = 0; i < lexArray.size(); i++) {
    std::cout << lexArray[i] << std::endl;
  }
}
