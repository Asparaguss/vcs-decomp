extern "C" void startScriptThread(int);
extern "C" void startMainScript(){
    startScriptThread(0);
}
