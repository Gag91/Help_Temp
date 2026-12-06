#pragma once

#include <algorithm>
#include <iostream>
#include <string>

template <typename T>
inline std::string to_lower(T &&str) {
    std::string lower_str = std::string(str);
    std::transform(lower_str.begin(), lower_str.end(), lower_str.begin(), [](unsigned char c) { return std::tolower(c); });
    return lower_str;
}

inline void print_error(const std::string &message) {
    std::cerr << "\033[1;31mError:\033[0m " << message << std::endl;
}