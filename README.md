# Sonic Config Library

A lightweight C++ configuration language and parser library for structured data representation.

## Features

- **Simple Syntax**: Clean, readable configuration format
- **Type Safety**: Support for strings, numbers, booleans, lists, and maps
- **Modern C++**: C++20 standard with smart pointers and variants
- **Easy API**: Intuitive read/write interface

## Building

```bash
mkdir build && cd build
cmake ..
make
```

This creates:
- `libsnc.a` - Static library for linking
- `snc-cli` - Command-line tool for testing

## Usage

### Basic Reading

```cpp
#include <snc/data.h>

int main() {
    // Read config file
    auto config = snc::read("config.snc");
    
    // Access properties
    auto project = config.get("project");
    std::string name = project.get("name").asString();
    
    // Access list items
    auto dependencies = config.get("dependencies");
    auto dep1 = dependencies[0];
    std::cout << dep1.get("name").asString() << std::endl;
    
    return 0;
}
```

### Creating Data

```cpp
// Create new config
auto config = snc::create();

// Create fields
auto fieldName = snc::createField("name", "MyApp");
auto fieldVersion = snc::createField("version", "1.0.0");

// Add to config
config.add(fieldName);
config.add(fieldVersion);

// Create lists/maps
auto list = snc::createList("dependencies");
auto item = snc::createField("name", "std");
list->push(item);
config.add(list);
```

## Syntax Example

```snc
project {
    name: "MyApp"
    version: "1.0.0"
    author: "John Doe"
    website: "https://example.com"
}

build {
    optimization: "O2"
    target: "linux"
    arch: "x86_64"
}

dependencies {
    { name: "std" version: "1.0.0" }
    { name: "http" version: "2.0.0" }
}
```

## API Reference

### Reading Functions
- `snc::read(filename)` - Parse config file
- `data.get(key)` - Get property by name
- `data[index]` - Get list item by index

### Creating Functions
- `snc::create()` - Create empty config
- `snc::createField(name, value)` - Create field
- `snc::createList(name)` - Create list
- `snc::createMap(name)` - Create map

### Modifying Functions
- `data.add(child)` - Add child element
- `data->push(child)` - Add to list/map

### Type Checking
- `data.isString()`, `data.isInt()`, `data.isBool()`
- `data.asString()`, `data.asInt()`, `data.asBool()`

## Linking

When using as a library, link against `libsnc.a` and include `src` in your include path:

```bash
g++ -std=c++20 -I/path/to/sonic-config/src myapp.cpp -L/path/to/build -lsnc
```

## License

See LICENSE file for details.