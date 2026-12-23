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
      struct Pipeline p = parse(cmd);
      bool should_exit = false;
      run_pipeline(p, should_exit);
      // you got a line (it may be empty)
      if (should_exit == true)
        exit(0);
    } else {
      break;
    }
  }
}