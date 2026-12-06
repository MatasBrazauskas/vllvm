#include "Lexer.hpp"
#include "LexerUtils.hpp"
#include "Token.hpp"

#include <iostream>
#include <functional>
#include <unordered_map>

static const std::unordered_map<std::string_view, TokenSubType> keywords = {
    {"fn", TokenSubType::Fn},
    {"ret", TokenSubType::Ret},
    {"if", TokenSubType::If},
    {"elif", TokenSubType::Elif},
    {"else", TokenSubType::Else},
    {"i32", TokenSubType::I32},
    {"void", TokenSubType::Void},
};

static const std::unordered_map<std::string_view, TokenSubType> logicalOp = {
    {"<", TokenSubType::Less},
    {">", TokenSubType::Greater},
    {">=", TokenSubType::LessEqual},
    {"<=", TokenSubType::GreaterEqual},
};

static const std::unordered_map<std::string_view, TokenSubType> arithmeticOp = {
    {"+", TokenSubType::Plus},
    {"-", TokenSubType::Minus},
    {"*", TokenSubType::Multiply},
    {"/", TokenSubType::Divide},
    {"+=", TokenSubType::AssignAdd},
};

static const std::unordered_map<std::string_view, TokenSubType> separators = {
    {"{", TokenSubType::LCurlyBracket},
    {"}", TokenSubType::RCurlyBracket},
    {"(", TokenSubType::LParen},
    {")", TokenSubType::RParen},
    {",", TokenSubType::Comma},
    {"..", TokenSubType::Ranges},
};

static TokenInfo identifyKeyword(const std::string_view t_keyWord) {
    if (const auto it = keywords.find(t_keyWord); it != keywords.end()) {
        return std::make_tuple(TokenType::Keyword, it->second);
    }

    if (t_keyWord == "false") {
        return std::make_tuple(TokenType::LiteralBool, TokenSubType::False);
    } else if (t_keyWord == "true") {
        return std::make_tuple(TokenType::LiteralBool, TokenSubType::True);
    }

    return std::make_tuple(TokenType::Identifier, TokenSubType::Identifier);
}

static TokenInfo identifyNumberLiteral(const std::string_view t_word) {
    return std::make_tuple(TokenType::LiteralArit, TokenSubType::I32Literal);
}

static TokenInfo identifyEqualsOperator(const std::string_view t_word) {
    if (t_word == "=") {
        return {TokenType::AssignOp, TokenSubType::Assign};
    }

    return {TokenType::ComparisonOp, TokenSubType::Equals};
}

static TokenInfo identifyLogicalOperator(const std::string_view t_word) {
    const auto it = logicalOp.find(t_word);
    return std::make_tuple(TokenType::ComparisonOp, it->second);
}

static TokenInfo identifyArithmeticOperator(const std::string_view t_word) {
    const auto it = arithmeticOp.find(t_word);
    return std::make_tuple(TokenType::ArithmeticOp, it->second);
}

static TokenInfo identifySeparator(const std::string_view t_word) {
    const auto it = separators.find(t_word);
    return std::make_tuple(TokenType::Separator, it->second);
}

using ParserFn = std::function<std::string_view(std::string_view)>;
using IdentFn = std::function<std::tuple<TokenType, TokenSubType>(std::string_view)>;

static std::size_t helperFn(const ParserFn& t_p, const IdentFn& t_i, std::vector<Token>& t_result, const std::string_view t_line, const std::size_t t_rowIndex) {
    const auto token = t_p(t_line);
    const auto [type, subType] = t_i(token);

    t_result.emplace_back(type, subType, token, t_rowIndex);

    return token.size();
}

static std::vector<Token> consumeLine(const std::string_view t_line, const std::size_t t_rowIndex) {
    std::vector<Token> result;

    for (int index{}; index < t_line.length();) {
        const auto subString = t_line.substr(index);
        if (isLetter(t_line[index])) {
            index += helperFn(parseWord,identifyKeyword, result, subString, t_rowIndex);
        } else if (isDigit(t_line[index])) {
            index += helperFn(parseNumber,identifyNumberLiteral, result, subString, t_rowIndex);
        } else if (isEqualOperator(t_line[index])) {
            index += helperFn( parseEqualsOperator, identifyEqualsOperator, result, subString, t_rowIndex);
        } else if (isLogicalOperator(t_line[index])) {
            index += helperFn( parseLogicalOperator, identifyLogicalOperator, result, subString, t_rowIndex);
        } else if (isArithmeticOperator(t_line[index])) {
            index += helperFn(parseArithmeticOperator, identifyArithmeticOperator, result, subString, t_rowIndex);
        } else if (isSeparator(t_line[index])) {
            index += helperFn(parseSeparator, identifySeparator, result, subString, t_rowIndex);
        } else if (isWhiteSpace(t_line[index])) {
            index += skipIndentation(t_line.substr(index));
        } else {
            throw std::runtime_error("Lexer::tokenize() error");
        }
    }

    return result;
}

void Lexer::tokenize(FileReader& t_fileReader) {
    for (std::size_t i{0}; not t_fileReader.endOfFile(); i++) {
        const auto line = t_fileReader.readLine();
        const auto newTokens = consumeLine(line, i);

        tokens.insert(tokens.end(), newTokens.begin(),newTokens.end());
    }
}

const std::vector<Token>& Lexer::getTokens() const {
    return tokens;
}