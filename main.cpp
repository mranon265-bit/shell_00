#include "builtin.h"
#include "parse.h"
#include "pipeline.h"
#include "tokenise.h"
#include "types.h"
#include <array>
#include <cstdlib>
#include <fcntl.h>
#include <iostream>
#include <sstream>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

int main() {
  while (1) {
    std::cout << "@";
    std::string cmd;
    if (getline(std::cin, cmd)) {
      auto pipelines = parse(cmd);
      bool should_exit = false;
      for (auto &p : pipelines)
      {
        run_pipeline(p, should_exit);
        if (should_exit)
          exit(0);
      }
      
    } else {
      break;
    }
  }
}