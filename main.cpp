#include <fstream>
#include <iostream>
#include <string>

#include "code_generation/CodeGen.hpp"
#include "lexer/Lexer.hpp"
#include "parser/Parser.hpp"
#include "static_analysis/StaticCheck.hpp"

int main(int argc, char** argv) {
    FileReader fileReader(argv[1]);

    Lexer lexer;
    lexer.tokenize(fileReader);
    const auto tokens = lexer.getTokens();

    int i{};

    /*Parser parser{tokens};
    const auto program = parser.parse();

    StaticCheck staticCheck;
    staticCheck.staticAnalysis(program);

    CodeGen codeGen{program};
    codeGen.print();*/
}
