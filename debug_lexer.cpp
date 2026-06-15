#include "src/lexer.h"
#include <iostream>

int main() {
    try {
        snc::Lexer lexer("../examples/data-1.snc");
        auto tokens = lexer.collect();
        
        std::cout << "Tokens: " << tokens.size() << std::endl;
        for (size_t i = 0; i < tokens.size(); ++i) {
            const auto& token = tokens[i];
            std::cout << i << ": Type=" << (int)token.type << " Value='" << token.value << "'" << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
