#pragma once

#include <string>

int read_int(const std::string &prompt, bool required = true);
int read_int_ranged(const std::string &prompt, int minVal, int maxVal);
