#pragma once

#include <string_view>
#include <cstddef>

bool isLetter(char t_inputChar);
bool isDigit(char t_inputChar);
bool isWord(char t_inputChar);
bool isEqualOperator(char t_inputChar);
bool isLogicalOperator(char t_inputChar);
bool isArithmeticOperator(char t_inputChar);
bool isSeparator(char t_inputChar);
bool isWhiteSpace(char t_inputChar);

std::string_view parseWord(std::string_view t_input);
std::string_view parseNumber(std::string_view t_input);
std::string_view parseEqualsOperator(std::string_view t_input);
std::string_view parseLogicalOperator(std::string_view t_input);
std::string_view parseArithmeticOperator(std::string_view t_input);
std::string_view parseSeparator(std::string_view t_input);

std::size_t skipIndentation(std::string_view t_input);