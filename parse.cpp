

#include "parse.h"
#include "tokenise.h"
#include <iostream>
#include <vector>

std::vector<char *> build_args(std::vector<std::string> &tokens) {
  std::vector<char *> args;
  for (auto &t : tokens) {
    args.push_back(t.data());
  }
  args.push_back(nullptr);
  return args;
}

Pipeline parse(const std::string &line) {

  Pipeline p;

  std::vector<std::string> tokens = tokenise(line);
  if (tokens.size() == 0) {
    return p;
  }
  // split on "|"==0
  std::vector<std::vector<std::string>> groups;
  std::vector<std::string> current;
  for (auto &t : tokens) {
    if (t == "|") {
      groups.push_back(current);
      current.clear();
    } else {
      current.push_back(t);
    }
  }
  groups.push_back(current);

  // for each group: build a Command, handle ">"
  for (auto &g : groups) {
    if (g.empty()) {
      std::cerr << "parse error : empty command\n";
      p.commands.clear();
      return p;
    }

    Command cmd;
    for (size_t i = 0; i < g.size();) {
      // handle append
      if(g[i]==">>")
      {
        if (i + 1 >= g.size()) {
          std::cerr << "syntax error: no file after >\n";
          p.commands.clear();
          return p;
        }
        cmd.redirect_out=g[i+1];
        cmd.append_out=true;
        g.erase(g.begin()+i, g.begin() + i + 2);
      }
      // handle redirect out
      else  if (g[i] == ">") 
      {
        if (i + 1 >= g.size()) {
          std::cerr << "syntax error: no file after >\n";
          p.commands.clear();
          return p;
        }
        cmd.redirect_out = g[i + 1];
        cmd.append_out= false;
        g.erase(g.begin() + i, g.begin() + i + 2);
        
      }
      else if (g[i] == "<") 
      {
        if (i + 1 >= g.size())
        {
          std::cerr << "syntax error : no file after < \n";
          p.commands.clear();
          return p;
        }
        cmd.redirect_in=g[i+1];
        g.erase(g.begin() + i, g.begin() + i + 2);
        
      }
      else if (g[i]=="2>")
      {
        if(i+1>=g.size())
        {
          std::cerr<<"sytanx error: no file after 2>\n";
          p.commands.clear();
          return p;
        }
        cmd.redirect_err=g[i+1];
        g.erase(g.begin()+i,g.begin()+i+2);
      }
      
      else 
      {
      i++;
      }
    }
    
    cmd.args = g;
    if (!cmd.args.empty()) {
      p.commands.push_back(cmd);
    }
  }

  return p;
}
