#include "parser.h"
#include <stdexcept>
#include <iostream>

namespace snc {

Parser::Parser(const std::vector<Token>& tokens) 
    : tokens_(tokens), current_(0) {}

Data Parser::parse() {
    auto root = std::make_shared<Data>("", std::string{""});
    
    while (!isAtEnd()) {
        if (check(TokenType::Identifier)) {
            auto block = std::make_shared<Data>(parseBlock());
            root->add(block);
        } else {
            advance(); // skip unexpected tokens
        }
    }
    
    return *root;
}

Token Parser::peek() const {
    if (isAtEnd()) {
        Token token;
        token.type = TokenType::Eof;
        token.value = "";
        token.file = "";
        token.line = 0;
        return token;
    }
    return tokens_[current_];
}

Token Parser::advance() {
    if (!isAtEnd()) current_++;
    return previous();
}

Token Parser::previous() const {
    return tokens_[current_ - 1];
}

bool Parser::isAtEnd() const {
    return current_ >= tokens_.size() || tokens_[current_].type == TokenType::Eof;
}

bool Parser::match(TokenType type) {
    if (check(type)) {
        advance();
        return true;
    }
    return false;
}

bool Parser::check(TokenType type) const {
    if (isAtEnd()) return false;
    return peek().type == type;
}

Token Parser::consume(TokenType type, const std::string& message) {
    if (check(type)) return advance();
    throw std::runtime_error(message + " at line " + std::to_string(peek().line));
}

Data Parser::parseBlock() {
    std::string name = advance().value; // identifier
    consume(TokenType::LeftBrace, "Expected '{' after block name");
    
    auto block = std::make_shared<Data>(name, std::string{""});
    parseProperties(block);
    
    consume(TokenType::RightBrace, "Expected '}' after block content");
    return *block;
}

Data Parser::parseObject() {
    consume(TokenType::LeftBrace, "Expected '{' to start object");
    
    auto obj = std::make_shared<Data>("", std::string{""});
    parseProperties(obj);
    
    consume(TokenType::RightBrace, "Expected '}' after object content");
    return *obj;
}

void Parser::parseProperties(std::shared_ptr<Data> parent) {
    while (!check(TokenType::RightBrace) && !isAtEnd()) {
        if (check(TokenType::LeftBrace)) {
            // Anonymous object
            auto obj = std::make_shared<Data>(parseObject());
            parent->add(obj);
        } else {
            // Named property
            std::string name = consume(TokenType::Identifier, "Expected property name").value;
            consume(TokenType::Colon, "Expected ':' after property name");
            
            Value value = parseValue();
            auto prop = std::make_shared<Data>(name, value);
            parent->add(prop);
        }
        
        // Optional comma
        if (check(TokenType::Comma)) {
            advance();
        }
    }
}

Value Parser::parseValue() {
    if (check(TokenType::String)) {
        return advance().value;
    } else if (check(TokenType::Number)) {
        return parseNumber();
    } else if (check(TokenType::Bool)) {
        return parseBool();
    } else if (check(TokenType::Identifier)) {
        // For identifiers, treat as string for now
        return advance().value;
    } else if (check(TokenType::LeftBrace)) {
        // Nested object - for now, we'll store as empty string
        // In a more complete implementation, we might store nested Data
        auto obj = std::make_shared<Data>(parseObject());
        return std::string{""}; // placeholder
    }
    
    throw std::runtime_error("Expected value at line " + std::to_string(peek().line));
}

double Parser::parseNumber() {
    std::string num_str = advance().value;
    try {
        return std::stod(num_str);
    } catch (const std::exception&) {
        throw std::runtime_error("Invalid number: " + num_str);
    }
}

bool Parser::parseBool() {
    std::string bool_str = advance().value;
    return (bool_str == "true" || bool_str == "yes");
}

} // namespace snc
