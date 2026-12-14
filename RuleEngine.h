// RuleEngine.h
// by Saud Abdullah Almasoodi
// هذا هو عقل النظام، هنا كل قوانين الكشف
#pragma once
#include "Packet.h"
#include "Logger.h"
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;

class RuleEngine {
private:
    unordered_map<string, int> failedLoginCount; // by Saud Abdullah Almasoodi - عشان نحسب محاولات الدخول الفاشلة
    unordered_map<string, vector<int>> portScanTracker; // نتبع البورتات اللي يفحصها
    unordered_map<string, int> requestCount; // نعد طلبات DDoS
    unordered_set<string> blockedIPs;
    Logger* logger;
    int totalPackets;
    int totalAttacks;

public:
    RuleEngine(Logger* log);
    void loadBlockedIPs();
    void saveBlockedIP(string ip);
    bool isBlocked(string ip);
    void analyze(Packet p);
    void blockIP(string ip, string reason);
    void showStats();
    void showBlockedIPs();
    void unblockIP(string ip);
    bool checkBruteForce(Packet p);
    bool checkPortScan(Packet p);
    bool checkDDoS(Packet p);
    bool checkMaliciousPayload(Packet p);
};