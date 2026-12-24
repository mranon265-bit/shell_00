#pragma once
#include <string>
#include <vector>

struct Command {
  std::vector<std::string> args;
  std::string redirect_out;
  std::string redirect_in;
};

struct Pipeline {
  std::vector<Command> commands;
};