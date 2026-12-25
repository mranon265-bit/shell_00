#pragma once
#include "types.h"
#include <string>
#include <vector>
std::vector<char *> build_args(std::vector<std::string> &tokens);
std::vector<Pipeline> parse(const std::string &line) ;