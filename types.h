#pragma once
#include <string>
#include <vector>

struct Command {
  std::vector<std::string> args;
  std::string redirect_out;
};

struct Pipeline {
  std::vector<Command> commands;
};