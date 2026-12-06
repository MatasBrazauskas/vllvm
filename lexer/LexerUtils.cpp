#include "LexerUtils.hpp"

#include <string_view>
#include <ranges>
#include <functional>

static std::string_view parseWithPredicate(const std::string_view t_input, const std::function<bool(char)> &t_predicate) {
    const auto lastIt = std::ranges::find_if_not(t_input, t_predicate);
    const auto len = static_cast<std::size_t>(std::ranges::distance(t_input.begin(), lastIt));

    return t_input.substr(0, len);
}

bool isLetter(const char t_inputChar) {
    if (t_inputChar >= 'a' && t_inputChar <= 'z') {
        return true;
    }

    return t_inputChar >= 'A' && t_inputChar <= 'Z';
}

bool isDigit(const char t_inputChar) {
    return t_inputChar >= '0' && t_inputChar <= '9';
}

bool isWord(const char t_inputChar) {
    if (isLetter(t_inputChar)) {
        return true;
    }

    if (isDigit(t_inputChar)) {
        return true;
    }

    return t_inputChar == '_';
}

bool isArithmeticOperator(const char t_inputChar) {
    if (t_inputChar == '+' or t_inputChar == '-') {
        return true;
    }

    return t_inputChar == '*' or t_inputChar == '/';
}

bool isEqualOperator(const char t_inputChar) {
    return t_inputChar == '=';
}

bool isLogicalOperator(const char t_inputChar) {
    return t_inputChar == '>' or t_inputChar == '<';
}

bool isSeparator(const char t_inputChar) {
    if (t_inputChar == ',' or t_inputChar == ';') {
        return true;
    }

    if (t_inputChar == '(' or t_inputChar == ')') {
        return true;
    }

    return t_inputChar == '{' or t_inputChar == '}';
}

bool isWhiteSpace(const char t_inputChar) {
    return t_inputChar == ' ' || t_inputChar == '\r' || t_inputChar == '\t';
}


std::string_view parseWord(const std::string_view t_input) {
    return parseWithPredicate(t_input, isWord);
}

std::string_view parseNumber(const std::string_view t_input) {
    return parseWithPredicate(t_input, isDigit);
}

std::string_view parseArithmeticOperator(const std::string_view t_input) {
    int index{1};

    if (index + 1 < static_cast<int>(t_input.length()) and isEqualOperator(t_input[index])) {
        index++;
    }

    return t_input.substr(0, index);
}

std::string_view parseEqualsOperator(const std::string_view t_input) {
    if (2 <= t_input.length() and isEqualOperator(t_input[1])) {
        return t_input.substr(0, 2);
    }

    return t_input.substr(0, 1);
}

std::string_view parseLogicalOperator(const std::string_view t_input) {
    int index{1};

    if (index + 1 < static_cast<int>(t_input.length()) and isEqualOperator(t_input[index])) {
        index++;
    }

    return t_input.substr(0, index);
}

std::string_view parseSeparator(const std::string_view t_input) {
    if (t_input == "..") {
        return t_input.substr(0, 2);
    }

    return t_input.substr(0, 1);
}

std::size_t skipIndentation(const std::string_view t_input) {
    const auto skippedLetters = parseWithPredicate(t_input, isWhiteSpace);
    return skippedLetters.size();
}