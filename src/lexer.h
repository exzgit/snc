// @file  lexer.h

#include <string>
#include <vector>
#include <cctype>
#include "token.h"
#include <filesystem>
#include <fstream>
#include <sstream>

namespace snc {
  class Lexer {
    public:
      Lexer(std::string file) : file(file), index(0), line(1) {}
      ~Lexer() = default;

      std::vector<Token> collect();

    private:
      Token read_string(char mark);
      Token read_number();
      Token read_ident();
      Token read_punct();

      void skip_comment();

      void advance();
      char peek();

    private:
      std::string source;
      std::string file;

      int index;
      int line;
  };
}
