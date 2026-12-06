#pragma once

#include <tuple>
#include <string>

enum class TokenType {
    LiteralArit,
    LiteralBool,
    Keyword,
    Type,
    ArithmeticOp,
    AssignOp,
    ComparisonOp,
    Separator,
    Identifier,
};

enum class TokenSubType {
    Fn,
    Ret,
    If,
    Elif,
    Else,

    I32,
    Void,

    Plus,
    Minus,
    Multiply,
    Divide,

    Assign,
    AssignAdd,

    Equals,
    Less,
    Greater,
    LessEqual,
    GreaterEqual,

    LCurlyBracket,
    RCurlyBracket,
    LParen,
    RParen,
    Comma,
    Ranges,

    EndOfEnum,

    Identifier,
    I32Literal,
    True,
    False,
};

using TokenInfo = std::tuple<TokenType, TokenSubType>;

struct Token {
    Token(const TokenType t_type, const TokenSubType t_subType, const std::string_view t_lexeme, const int t_line)
        : type{t_type}, subType{t_subType}, lexeme{t_lexeme}, line{t_line} {}

    TokenType type;
    TokenSubType subType;
    std::string lexeme;
    int line;
};