#pragma once

#include <vector>
#include <utilities/FileHandler.hpp>

#include "Token.hpp"

class Lexer {
public:
    Lexer() = default;

    void tokenize(FileReader&);
    const std::vector<Token>& getTokens() const;
private:
    std::vector<Token> tokens;
};