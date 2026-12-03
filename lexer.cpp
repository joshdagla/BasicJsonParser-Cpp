#include "lexer.hpp"
#include <cctype>
#include <cstddef>
#include <format>
#include <string>
#include <vector>

char Lexer::peek(size_t offset = 0) {
  if (pos + offset >= fileContent.size()) {
    return '\0';
  }

  return fileContent[pos + offset];
}

void Lexer::advance() { pos = pos + 1; }

std::vector<Token> Lexer::fileLoop() {
  std::vector<Token> tokens;
  pos = 0;

  while (pos < fileContent.length()) {
    char ch = peek();

    if (std::isspace(static_cast<unsigned char>(ch))) {
      advance();
      continue;
    }

    Token token;
    if (ch == '{') {
      token.t = TokenType::LEFT_BRACKET;
      advance();
    } else if (ch == '}') {
      token.t = TokenType::RIGHT_BRACKET;
      advance();
    } else if (ch == ':') {
      token.t = TokenType::COLON;
      advance();
    } else if (ch == ',') {
      token.t = TokenType::COMMA;
      advance();
    } else if (ch == '"') {
      token.t = TokenType::STRING;
      token.text.emplace();

      advance();

      while (pos < fileContent.size() && fileContent[pos] != '"') {
        token.text->push_back(fileContent[pos]);
        advance();
      }

      if (pos >= fileContent.size()) {
        token.t = TokenType::INVALID;
      } else {
        advance();
      }
    } else if (ch >= '0' && ch <= '9') {
      token.t = TokenType::NUMBER;
      token.text.emplace();

      while (pos < fileContent.size() && fileContent[pos] >= '0' &&
             fileContent[pos] <= '9') {
        token.text->push_back(fileContent[pos]);
        advance();
      }

      if (pos >= fileContent.size()) {
        token.t = TokenType::INVALID;
      } else {
        advance();
      }
    } else if (fileContent.compare(pos, 4, "true") == 0) {
      token.t = TokenType::TRUE;
      token.text = "true";
      pos += 4;
    } else if (fileContent.compare(pos, 5, "false") == 0) {
      token.t = TokenType::FALSE;
      token.text = "false";
      pos += 4;
    } else if (fileContent.compare(pos, 5, "null") == 0) {
      token.t = TokenType::FALSE;
      token.text = "null";
      pos += 4;
    } else {
      token.t = TokenType::INVALID;
      advance();
    }

    tokens.push_back(token);
  }

  Token endToken;
  endToken.t = TokenType::END;
  tokens.push_back(endToken);

  return tokens;
}
