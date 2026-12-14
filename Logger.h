// Logger.h
// by Saud Abdullah Almasoodi
#pragma once
#include <string>
#include <fstream>
using namespace std;

class Logger {
private:
    ofstream logFile;
public:
    Logger();
    ~Logger();
    void logAlert(string ip, string attackType, int severity);
    void logInfo(string msg);
};