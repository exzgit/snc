#include "data.h"
#include "lexer.h"
#include "parser.h"
#include <iostream>
#include <iomanip>
#include <optional>

namespace snc {

Data::Data(const std::string& name, const Value& value) 
    : name_(name), value_(value) {}

Data Data::get(const std::string& key) const {
    for (const auto& child : children_) {
        if (child->getName() == key) {
            return *child;
        }
    }
    throw std::runtime_error("Key not found: " + key);
}

Data Data::operator[](size_t index) const {
    if (index >= children_.size()) {
        throw std::out_of_range("Index out of range");
    }
    return *children_[index];
}

bool Data::isOk(const std::string& key) const {
    for (const auto& child : children_) {
        if (child->getName() == key) {
            return true;
        }
    }
    return false;
}

std::optional<Data> Data::find(const std::string& key) const {
    for (const auto& child : children_) {
        if (child->getName() == key) {
            return *child;
        }
    }
    return std::nullopt;
}

void Data::add(const std::shared_ptr<Data>& child) {
    children_.push_back(child);
}

void Data::push(const std::shared_ptr<Data>& child) {
    children_.push_back(child);
}

void Data::print(int indent) const {
    std::string indent_str(indent * 2, ' ');
    
    // Skip empty root nodes
    if (name_.empty() && children_.empty()) {
        return;
    }
    
    // Print simple values
    if (isString() || isInt() || isDouble() || isBool()) {
        if (!name_.empty()) {
            std::cout << indent_str << name_ << ": ";
            if (isString()) {
                std::cout << "\"" << asString() << "\"";
            } else if (isInt()) {
                std::cout << asInt();
            } else if (isDouble()) {
                std::cout << asDouble();
            } else if (isBool()) {
                std::cout << (asBool() ? "true" : "false");
            }
            std::cout << std::endl;
        }
        return;
    }
    
    // Print containers (blocks/objects)
    if (!children_.empty()) {
        if (!name_.empty()) {
            std::cout << indent_str << name_ << " {" << std::endl;
        } else {
            std::cout << indent_str << "{" << std::endl;
        }
        
        for (const auto& child : children_) {
            child->print(indent + 1);
        }
        
        std::cout << indent_str << "}" << std::endl;
    }
}

// API functions
Data create() {
    return Data("", std::string{""});
}

std::shared_ptr<Data> createField(const std::string& name, const Value& value) {
    return std::make_shared<Data>(name, value);
}

std::shared_ptr<Data> createList(const std::string& name) {
    auto list = std::make_shared<Data>(name, std::string{""});
    list->is_list_ = true;
    return list;
}

std::shared_ptr<Data> createMap(const std::string& name) {
    auto map = std::make_shared<Data>(name, std::string{""});
    map->is_map_ = true;
    return map;
}

// API functions
Data read(const std::string& filename) {
    Lexer lexer(filename);
    auto tokens = lexer.collect();
    
    Parser parser(tokens);
    return parser.parse();
}

} // namespace snc
