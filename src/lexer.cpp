// @file  lexer.cpp

#include "lexer.h"
#include <iostream>

namespace fs = std::filesystem;

namespace snc {
  std::vector<Token> Lexer::collect() {
   
    std::vector<Token> tokens;

    fs::path fp(file);
    if (!fs::exists(fp)) {
      std::cout << "IO Error: file not found '" << file << "'"<< std::endl;
      return tokens; 
    }

    std::ifstream f(file);
    std::stringstream buffer;
    buffer << f.rdbuf();

    source = buffer.str();

    while (peek() != '\0') {
      // Skip comments starting with #
      if (peek() == '#') {
        skip_comment();
        continue;
      }
      if (std::iswspace(peek()))
      {
        while (std::iswspace(peek())) {
          advance(); // skip whitespace
        }
        continue;
      }
      if (std::isdigit(peek())) tokens.push_back(read_number());
      else if (peek() == '"' || peek() == '\'') tokens.push_back(read_string(peek()));
      else if (std::isalnum(peek()) || peek() == '_') tokens.push_back(read_ident());
      else tokens.push_back(read_punct());
    }

    Token token = Token();
    token.type = TokenType::Eof;
    token.value = "\0";
    token.file = file;
    token.line = line;

    tokens.push_back(token);

    return tokens;
  }
  
  Token Lexer::read_string(char mark) {
    std::string value;

    advance();
  
    while (peek() != mark) {
      value += peek();
      advance();

      if (peek() == '\\') {
        advance();
        if (peek() == mark) {
          value += peek();
          advance();
        } else if (peek() == '\\') {
          value += '\\';
          advance();
        } else if (peek() == 'n') {
          value += '\n';
          advance();
        } else if (peek() == 't') {
          value += '\t';
          advance();
        } else if (peek() == 'r') {
          value += '\r';
          advance();
        } else {
          std::cout << "Warning at line " << line << ": unknown escape sequence '\\w'. Did you mean '\\\\w'?" << std::endl;
        }
      } else if (peek() == '\n' || peek() == '\t' || peek() == '\r') {
        std::cout << "Warning at line " << line << ": unknown escape sequence '\\w'. Did you mean '\\\\w'?" << std::endl;
      }
    }

    if (peek() != mark) 
      std::cout << "Warning at line " << line << ": unknown escape sequence '\\w'. Did you mean '\\\\w'?" << std::endl;
    else 
      advance();

    Token token = Token();
    token.type = TokenType::String;
    token.value = value;
    token.file = file;
    token.line = line;

    return token; 
  }
  
  Token Lexer::read_number() {
    std::string value;
    
    while (std::isdigit(peek())) {
      value += peek();
      advance();
    }

    if (peek() == '.') {
      value += peek();
      advance();
      
      while (std::isdigit(peek())) {
        value += peek();
        advance();
      }
    }

    Token token = Token();
    token.type = TokenType::Number;
    token.value = value;
    token.file = file;
    token.line = line;

    return token;
  }
  
  Token Lexer::read_ident() {
    std::string value;

    while (peek() == '_' || std::isalnum(peek())) {
      value += peek();
      advance();
    }

    Token token = Token();
    token.value = value;
    token.type = TokenType::Identifier;
    token.file = file;
    token.line = line;

    if (value == "true" || value == "yes" || value == "false" || value == "no") {
      token.type = TokenType::Bool;
    }

    return token;
  }
  
  Token Lexer::read_punct() {
    char c = peek();

    Token token = Token();
    token.value = std::string(1, c);
    token.file = file;
    token.line = line;

    advance();

    if (c == ':') token.type = TokenType::Colon;
    else if (c == ',') token.type = TokenType::Comma;
    else if (c == '.') token.type = TokenType::Error; // period not used in this syntax
    else if (c == '{') token.type = TokenType::LeftBrace;
    else if (c == '}') token.type = TokenType::RightBrace; 
    else token.type = TokenType::Error;

    return token;
  }

  void Lexer::skip_comment() {
    advance(); // skip first #
    while (peek() != '\n' && peek() != '\0') {
      advance();
    }
    // Don't advance past newline, let main loop handle it
  }

  void Lexer::advance() {
    if (source.length() <= index) return;
    
    if (peek() == '\n') line++;
    index++;
  }

  char Lexer::peek() {
    if (index >= source.length()) return '\0';
    return source[index];
  }
}
