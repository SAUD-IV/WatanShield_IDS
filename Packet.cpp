// Packet.cpp
// by Saud Abdullah Almasoodi
// هنا التنفيذ حق الكلاس
#include "Packet.h"
#include <iostream>
#include <ctime>
using namespace std;

Packet::Packet(string src, string dst, int port, string proto, string data, string time) {
    sourceIP = src;
    destIP = dst;
    destPort = port;
    protocol = proto;
    payload = data;
    timestamp = time;
}

// جبت الوقت من جهازي عشان يكون حقيقي مو وهمي
string Packet::getCurrentTime() {
    time_t now = time(0);
    char buf[26];
    ctime_s(buf, sizeof(buf), &now);
    string t = buf;
    t.pop_back();
    return t;
}

void Packet::display() const {
    cout << "[" << timestamp << "] " << sourceIP << " -> " << destIP
        << ":" << destPort << " [" << protocol << "] " << payload << endl;
}