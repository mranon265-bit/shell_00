#pragma once
#include <string>
#include <vector>

struct Command {
  std::vector<std::string> args;
  std::string redirect_out;
  std::string redirect_in;
  std::string redirect_err;
  bool append_out= false;
};

struct Pipeline {
  std::vector<Command> commands;
};