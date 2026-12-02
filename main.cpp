#include "lexer.hpp"
#include <cstddef>
#include <fstream>
#include <iostream>
#include <memory>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

void ArgCount(int count) {

  if (count > 2) {
    throw 404;
  }
}

std::string ReadFile(const std::string fileName) {
  std::ifstream file(fileName);

  if (!file.is_open()) {
    std::cerr << "An error has occured while reading the file" << '\n';
  }

  std::stringstream buffer;
  buffer << file.rdbuf();

  return buffer.str();
}

int main(int argc, char *argv[]) {
  try {
    ArgCount(argc);

    std::string JsonFile = argv[1];

    auto FileContent = ReadFile(JsonFile);

    size_t pos = 0;

    auto lexer = std::make_unique<Lexer>(FileContent, pos);

    std::vector<Token> tokenArray = lexer->fileLoop();

    return 0;

  } catch (std::logic_error ex) {
    std::cerr << "Caught Exception: No json file provided" << std::endl;

  } catch (int errCode) {
    std::cerr << "Caught Exception: More than one josn file provided, please "
                 "provide single file at a time"
              << '\n'
              << "Count: " << argc << std::endl;
  }
}
