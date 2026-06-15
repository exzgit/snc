#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <variant>
#include <memory>
#include <optional>

namespace snc {

using Value = std::variant<std::string, int, double, bool>;

class Data {
private:
    std::string name_;
    Value value_;
    std::vector<std::shared_ptr<Data>> children_;
    bool is_list_ = false;
    bool is_map_ = false;

    // Allow createList/createMap to access private members
    friend std::shared_ptr<Data> createList(const std::string& name);
    friend std::shared_ptr<Data> createMap(const std::string& name);

public:
    Data() = default;
    Data(const std::string& name, const Value& value);
    
    // Getters
    std::string getName() const { return name_; }
    Value getValue() const { return value_; }
    bool isList() const { return is_list_; }
    bool isMap() const { return is_map_; }
    
    // Access methods
    Data get(const std::string& key) const;
    Data operator[](size_t index) const;
    
    // Field operations
    bool isOk(const std::string& key) const;
    std::optional<Data> find(const std::string& key) const;
    
    // List/Map operations
    void add(const std::shared_ptr<Data>& child);
    void push(const std::shared_ptr<Data>& child);
    
    // Utility
    size_t size() const { return children_.size(); }
    bool empty() const { return children_.empty(); }
    
    // Type checking
    bool isString() const { return std::holds_alternative<std::string>(value_); }
    bool isInt() const { return std::holds_alternative<int>(value_); }
    bool isDouble() const { return std::holds_alternative<double>(value_); }
    bool isBool() const { return std::holds_alternative<bool>(value_); }
    
    // Value getters
    std::string asString() const { return std::get<std::string>(value_); }
    int asInt() const { return std::get<int>(value_); }
    double asDouble() const { return std::get<double>(value_); }
    bool asBool() const { return std::get<bool>(value_); }
    
    // For debugging
    void print(int indent = 0) const;
};

// API functions
Data read(const std::string& filename);
Data create();
std::shared_ptr<Data> createField(const std::string& name, const Value& value);
std::shared_ptr<Data> createList(const std::string& name);
std::shared_ptr<Data> createMap(const std::string& name);

} // namespace snc
