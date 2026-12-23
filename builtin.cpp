#include "builtin.h"

bool run_builtin(const std::vector<std::string> &args,bool &should_exit){
    if(args.empty()){
        return false;
    }
    if(args[0]=="exit"){
        should_exit=true;
        return true;
    }

    return false;
}