#pragma once

#include <string>

namespace snc {
  enum class TokenType {
    Error,
    Eof,

    Identifier,
    String,
    Number,
    Bool,

    Colon,
    Comma,
    LeftBrace,
    RightBrace,
  };

  struct Token {
    TokenType type;
    std::string value;
    std::string file;
   
    int line;

    Token() = default;
  };
}
