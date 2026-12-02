#include "lexer.hpp"
#include <iostream>
#include <string>
#include <vector>

std::vector<Token> Lexer::fileLoop() {
  std::vector<Token> tokens;
  std::vector<std::string> tokenArr;

  for (char ch : fileContent) {
    if (std::isspace(static_cast<unsigned char>(ch))) {
      continue;
    }

    Token token;
    if (ch == '{') {
      token.t = TokenType::LEFT_BRACKET;
      tokenArr.push_back("LEFT_BRACKET");
    } else if (ch == '}') {
      token.t = TokenType::RIGHT_BRACKET;
      tokenArr.push_back("RIGHT_BRACKET");
    } else if (ch == ':') {
      token.t = TokenType::COLON;
      tokenArr.push_back("COLON");
    } else if (ch == ',') {
      token.t = TokenType::COMMA;
      tokenArr.push_back("COMMA");
    } else {
      token.t = TokenType::INVALID;
      tokenArr.push_back("INVALID");
    }

    tokens.push_back(token);
  }

  Token endToken;
  endToken.t = TokenType::END;
  tokens.push_back(endToken);
  tokenArr.push_back("END");

  for (const std::string &str : tokenArr) {
    std::cout << str << '\n';
  }

  return tokens;
}
