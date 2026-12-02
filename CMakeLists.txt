cmake_minimum_required(VERSION 3.18)

project(JsonParser)

add_executable(parser)

target_sources(parser
  PRIVATE
    main.cpp
    lexer.cpp
)
