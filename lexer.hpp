#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

enum class TokenType {
  LEFT_BRACKET,
  RIGHT_BRACKET,
  COMMA,
  COLON,
  STRING,
  NUMBER,
  TRUE,
  FALSE,
  NULL_VALUE,
  END,
  INVALID,
};

struct Token {
  TokenType t;
  std::optional<std::string> text;
};

class Lexer {
public:
  Lexer(const std::string &f, size_t &p) {
    fileContent = f;
    pos = p;
  }

  char peek(size_t);

  void advance();

  std::vector<Token> fileLoop();

private:
  std::string fileContent;
  size_t pos;
};
