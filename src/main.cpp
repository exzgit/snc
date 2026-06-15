// @file  main.cpp

#include <iostream>
#include <string>

#include "data.h"

int main(int argc, char* argv[]) {
  if (argc <= 1) {
    std::cout << "snc v" << APP_VERSION << std::endl;
    return 0;
  }

  try {
    // Read config file
    auto config = snc::read(argv[1]);
    
    // Example usage
    std::cout << "=== Reading config ===" << std::endl;
    std::cout << "Config size: " << config.size() << std::endl;
    config.print();
    
    auto project = config.get("project");
    std::string name = project.get("name").asString();
    std::cout << "Project name: " << name << std::endl;
    
    // Access list items
    auto dependencies = config.get("dependencies");
    auto dep1 = dependencies[0];
    std::cout << "First dependency name: " << dep1.get("name").asString() << std::endl;
    
    std::cout << "\n=== Creating new config ===" << std::endl;
    auto newConfig = snc::create();
    auto fieldName = snc::createField("name", "MyNewApp");
    newConfig.add(fieldName);
    
    auto fieldVersion = snc::createField("version", "1.0.0");
    fieldName->push(fieldVersion); // Add to list/map
    
    std::cout << "New config created successfully!" << std::endl;
    
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << std::endl;
    return 1;
  }

  return 0;
}
