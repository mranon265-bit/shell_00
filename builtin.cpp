#include "builtin.h"
#include <unistd.h>
#include <cstdlib>
bool run_builtin(const std::vector<std::string> &args,bool &should_exit){
    if(args.empty()){
        return false;
    }
    if(args[0]=="exit"){
        should_exit=true;
        return true;
    }
    if(args[0]=="cd"){
        should_exit=false;
        std::string target;
        if(args.size()>1){
            target=args[1]; 
        }
        else {
           if(getenv("HOME")==nullptr) target="/";
           else target=getenv("HOME");
        }

        int res= chdir(target.c_str());
        if(res==-1){
            perror("cd failed");
            return true;
        }
        else if(res==0){
            return true;
        }
    }
    return false;
}