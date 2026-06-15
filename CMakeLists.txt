cmake_minimum_required(VERSION 3.16)
project(SonicConfig VERSION 1.0.0 LANGUAGES CXX)

add_library(snc STATIC
    src/token.h
    src/lexer.h
    src/lexer.cpp
    src/data.h
    src/data.cpp
    src/parser.h
    src/parser.cpp
)

target_include_directories(snc PUBLIC src)
target_compile_features(snc PUBLIC cxx_std_20)

# Create executable for testing/examples
add_executable(snc-cli
    src/main.cpp
)

target_link_libraries(snc-cli snc)
target_compile_definitions(snc-cli PRIVATE
    APP_VERSION="${PROJECT_VERSION}"
)
