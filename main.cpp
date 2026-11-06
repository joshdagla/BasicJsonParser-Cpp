#include "lexer.hpp"
#include <iostream>
#include <ostream>
#include <stdexcept>
#include <string>

void ArgCount(int count) {

  if (count > 2) {
    throw 404;
  }
}

int main(int argc, char *argv[]) {
  try {
    ArgCount(argc);

    std::string JsonFile = argv[1];

    LexAnalysis(JsonFile);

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
