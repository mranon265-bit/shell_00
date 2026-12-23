#pragma once

#include "types.h"
#include <array>
#include <vector>


void run_pipeline(struct Pipeline &pipeline, bool &should_exit) ;
void close_all_pipe(std::vector<std::array<int, 2>> &pipes) ;