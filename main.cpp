#include <array>
#include <cstdlib>
#include <fcntl.h>
#include <iostream>
#include <sstream>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>
#include "types.h"
#include "tokenise.h"
#include "parse.h"
#include "pipeline.h"
int main() {
  while (1) {
    std::cout << "@";
    std::string cmd;
    if (getline(std::cin, cmd)) {
      struct Pipeline p = parse(cmd);
      run_pipeline(p);
      // you got a line (it may be empty)
    } else {
      break;
      // there is no more input
    }
  }
}