#pragma once
#include "types.h"
#include <string>
#include <vector>
bool consume_redirect(std::vector<std::string> &g, size_t &i, Command &cmd, bool &error) ;
std::vector<char *> build_args(std::vector<std::string> &tokens);
std::vector<Pipeline> parse(const std::string &line) ;