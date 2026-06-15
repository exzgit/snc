#pragma once

#include "token.h"
#include "data.h"
#include <vector>

namespace snc {

class Parser {
private:
    std::vector<Token> tokens_;
    size_t current_;
    
public:
    Parser(const std::vector<Token>& tokens);
    
    Data parse();
    
private:
    Token peek() const;
    Token advance();
    Token previous() const;
    bool isAtEnd() const;
    bool match(TokenType type);
    bool check(TokenType type) const;
    Token consume(TokenType type, const std::string& message);
    
    Data parseBlock();
    Data parseObject();
    void parseProperties(std::shared_ptr<Data> parent);
    Value parseValue();
    std::string parseString();
    double parseNumber();
    bool parseBool();
};

} // namespace snc
