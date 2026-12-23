#pragma once
#include "types.h"
#include <string>

std::vector<char *> build_args(std::vector<std::string> &tokens);
Pipeline parse(const std::string &line) ;