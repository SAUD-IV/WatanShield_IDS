// Packet.h
// by Saud Abdullah Almasoodi
// هالملف يعرف شكل الباكت الواحد، زي الظرف اللي فيه معلومات الاتصال
#pragma once
#include <string>
using namespace std;

class Packet {
public:
    string sourceIP; // من وين جاي
    string destIP;   // رايح لوين
    int destPort;
    string protocol;
    string payload;  // محتوى الرسالة
    string timestamp; // وقتها

    Packet(string src, string dst, int port, string proto, string data, string time);
    void display() const;
    string getCurrentTime();
};