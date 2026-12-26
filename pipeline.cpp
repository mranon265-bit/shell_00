#include "pipeline.h"
#include "builtin.h"
#include "parse.h"
#include <fcntl.h>
#include <iostream>
#include <sys/wait.h>
#include <unistd.h>
int last_status = 0; // definition of $?
void close_all_pipe(std::vector<std::array<int, 2>> &pipes) {
  for (int i = 0; i < pipes.size(); i++) {
    close(pipes[i][0]);
    close(pipes[i][1]);
  }
}

void run_pipeline(struct Pipeline &pipeline, bool &should_exit) {
  if (pipeline.commands.size() == 1 &&
      pipeline.commands[0].redirect_out.empty()) {
    bool is_built_in = run_builtin(pipeline.commands[0].args, should_exit);
    if (is_built_in)
      return;
  }

  int N = pipeline.commands.size();
  for (auto &cmd : pipeline.commands)
    for (auto &arg : cmd.args)
      if (arg == "$?")
        arg = std::to_string(last_status);
  std::vector<std::array<int, 2>> pipes;

  for (int i = 0; i < N - 1; i++) {
    int fds[2];
    pipe(fds);
    pipes.push_back({fds[0], fds[1]});
  }
  std::vector<pid_t> pids;
  // inside loop, on successful fork in parent:

  for (int i = 0; i < N; i++) {

    pid_t pid = fork();
    pids.push_back(pid);
    if (pid == 0) {
      struct Command cmd = pipeline.commands[i];

      // all commands except the first one change their stdin to read end of the
      // pipe
      if (i > 0) {
        dup2(pipes[i - 1][0], STDIN_FILENO);
      }
      // all commands except the last one change their stdout to wirte  end of
      // the pipe
      if (i < N - 1) {
        dup2(pipes[i][1], STDOUT_FILENO);
      }

      // child has to close all its pipes
      close_all_pipe(pipes);

      if (!cmd.redirect_out.empty()) {
        int flags = O_WRONLY | O_CREAT | (cmd.append_out ? O_APPEND : O_TRUNC);

        int fd = open(cmd.redirect_out.data(), flags, 0644);
        if (fd < 0) {
          perror("open");
          _exit(1);
        }
        dup2(fd, STDOUT_FILENO);
        close(fd);
      }

      if (!cmd.redirect_in.empty()) {
        int fd = open(cmd.redirect_in.c_str(), O_RDONLY);
        if (fd < 0) {
          perror("open");
          _exit(1);
        }

        dup2(fd, STDIN_FILENO);
        close(fd);
      }
      if (!cmd.redirect_err.empty()) {
        int fd =
            open(cmd.redirect_err.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0) {
          perror("open");
          _exit(1);
        }
        dup2(fd, STDERR_FILENO);
        close(fd);
      }
      std::vector<char *> args = build_args(cmd.args);
      execvp(args[0], args.data());
      perror("Exec failed");
      _exit(1);
    } else if (pid < 0) {
      perror("fork failed.");
    }
  }
  // after forking all children:
  close_all_pipe(pipes);
  int status;
  for (pid_t p : pids) {
    waitpid(p, &status, 0);
  }
  last_status = WEXITSTATUS(status);
}
