// Logger.cpp
// by Saud Abdullah Almasoodi
// هالكلاس يسجل كل شي في ملف security_log.txt عشان نرجع له بعدين
#include "Logger.h"
#include <iostream>
#include <ctime>
using namespace std;

string getTimeNow() {
    time_t now = time(0);
    char buf[26];
    ctime_s(buf, sizeof(buf), &now);
    string t = buf;
    t.pop_back();
    return t;
}

Logger::Logger() {
    logFile.open("security_log.txt", ios::app);
}

Logger::~Logger() {
    if (logFile.is_open()) logFile.close();
}

void Logger::logAlert(string ip, string attackType, int severity) {
    // by Saud Abdullah Almasoodi - قسمت الخطورة لثلاث مستويات
    string level = (severity >= 8) ? "CRITICAL" : (severity >= 5) ? "HIGH" : "MEDIUM";
    cout << "\n[!] ALERT [" << level << "] " << getTimeNow() << " IP: " << ip << " | Attack: " << attackType << endl;
    if (logFile.is_open()) {
        logFile << "[ALERT-" << level << "] " << getTimeNow() << " IP: " << ip << " Attack: " << attackType << endl;
    }
}

void Logger::logInfo(string msg) {
    cout << "[*] " << msg << endl;
    if (logFile.is_open()) logFile << "[INFO] " << getTimeNow() << " " << msg << endl;
}