#include "parse.h"
#include "tokenise.h"
#include <iostream>

std::vector<char *> build_args(std::vector<std::string> &tokens) {
  std::vector<char *> args;
  for (auto &t : tokens) {
    args.push_back(t.data());
  }
  args.push_back(nullptr);
  return args;
}

std::vector<Pipeline> parse(const std::string &line) {

  std::vector<Pipeline> result;
  std::vector<std::vector<std::string>> segments;
  std::vector<std::string> seg;
  std::vector<std::string> tokens = tokenise(line);
  if (tokens.size() == 0) return result;

  for (auto &t : tokens) {
    if (t == ";") {
      segments.push_back(seg);
      seg.clear();
    } else seg.push_back(t);
  }
  segments.push_back(seg);

  for (auto &tokens : segments) {
    Pipeline p;
    std::vector<std::vector<std::string>> groups;
    std::vector<std::string> current;

    for (auto &t : tokens) {
      if (t == "|") {
        groups.push_back(current);
        current.clear();
      } else current.push_back(t);
    }
    groups.push_back(current);

    bool error = false;

    for (auto &g : groups) {
      if (g.empty()) {
        std::cerr << "parse error : empty command\n";
        p.commands.clear();
        error = true;
        break;
      }

      Command cmd;
      for (size_t i = 0; i < g.size();) {
        if (g[i] == ">>") {
          if (i + 1 >= g.size()) {
            std::cerr << "syntax error: no file after >>\n";
            error = true;
            break;
          }
          cmd.redirect_out = g[i + 1];
          cmd.append_out = true;
          g.erase(g.begin() + i, g.begin() + i + 2);
        } else if (g[i] == ">") {
          if (i + 1 >= g.size()) {
            std::cerr << "syntax error: no file after >\n";
            error = true;
            break;
          }
          cmd.redirect_out = g[i + 1];
          cmd.append_out = false;
          g.erase(g.begin() + i, g.begin() + i + 2);
        } else if (g[i] == "<") {
          if (i + 1 >= g.size()) {
            std::cerr << "syntax error: no file after <\n";
            error = true;
            break;
          }
          cmd.redirect_in = g[i + 1];
          g.erase(g.begin() + i, g.begin() + i + 2);
        } else if (g[i] == "2>") {
          if (i + 1 >= g.size()) {
            std::cerr << "syntax error: no file after 2>\n";
            error = true;
            break;
          }
          cmd.redirect_err = g[i + 1];
          g.erase(g.begin() + i, g.begin() + i + 2);
        } else {
          i++;
        }
      }

      if (error) break;

      cmd.args = g;
      if (!cmd.args.empty()) {
        p.commands.push_back(cmd);
      }
    }

    if (error) continue;
    result.push_back(p);
  }

  return result;
}