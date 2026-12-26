#include "parse.h"
#include "tokenise.h"
#include "pipeline.h"
#include <iostream>
std::vector<char *> build_args(std::vector<std::string> &tokens) {
  std::vector<char *> args;
  for (auto &t : tokens) {
    args.push_back(t.data());
  }
  args.push_back(nullptr);
  return args;
}

// if g[i] matches one of the redirect tokens, consume it + its file.
// returns true if consumed. sets error on missing file.
bool consume_redirect(std::vector<std::string> &g, size_t &i, Command &cmd, bool &error) {
  const std::string &tok = g[i];
  if (tok != ">" && tok != ">>" && tok != "<" && tok != "2>") return false;
  if (i + 1 >= g.size()) { error = true; return true; }
  const std::string &file = g[i + 1];
  if (tok == ">")  { cmd.redirect_out = file; cmd.append_out = false; }
  if (tok == ">>") { cmd.redirect_out = file; cmd.append_out = true;  }
  if (tok == "<")  { cmd.redirect_in  = file; }
  if (tok == "2>") { cmd.redirect_err = file; }
  g.erase(g.begin() + i, g.begin() + i + 2);
  return true;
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

  // 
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

    // process one command  at a time to the pipeline
    for (auto &g : groups) {
      if (g.empty()) {
        std::cerr << "parse error : empty command\n";
        p.commands.clear();
        error = true;
        break;
      }
      Command cmd;
      for (size_t i = 0; i < g.size();) 
      {
        if(consume_redirect(g,i,cmd,error))
        {
          if(error) break;
        }
        else i++;
      }

      if (error) break;

      cmd.args = g;
      // add the command to the pipeline
      if (!cmd.args.empty()) {
        p.commands.push_back(cmd);
      }
    }
    // all commands for that pipeline done 
    // if there was an error in the pipeline , skip all
    if (error) continue;
    result.push_back(p);
  }

  return result;
}