// RuleEngine.cpp
// by Saud Abdullah Almasoodi
// تعبت فيه شوي لين ضبطت العدادات، بس الحمدلله اشتغل
#include "RuleEngine.h"
#include <iostream>
#include <fstream>
using namespace std;

RuleEngine::RuleEngine(Logger* log) {
    logger = log;
    totalPackets = 0;
    totalAttacks = 0;
    loadBlockedIPs(); // اول ما يشتغل، يجيب المحظورين القدام من الملف
}

void RuleEngine::loadBlockedIPs() {
    ifstream f("blocked_ips.txt");
    string ip;
    while (getline(f, ip)) {
        if (!ip.empty()) blockedIPs.insert(ip);
    }
    f.close();
}

void RuleEngine::saveBlockedIP(string ip) {
    ofstream f("blocked_ips.txt", ios::app);
    f << ip << endl;
    f.close();
}

bool RuleEngine::isBlocked(string ip) {
    return blockedIPs.find(ip) != blockedIPs.end();
}

void RuleEngine::blockIP(string ip, string reason) {
    if (isBlocked(ip)) return;
    blockedIPs.insert(ip);
    saveBlockedIP(ip);
    totalAttacks++;
    logger->logAlert(ip, reason, 9);
    cout << ">>> [FIREWALL] IP " << ip << " Has Been BLOCKED! Reason: " << reason << endl;
}

bool RuleEngine::checkBruteForce(Packet p) {
    // by Saud Abdullah Almasoodi - الفكرة: اذا فشل 5 مرات ورا بعض، هذا هاكر مو مستخدم ناسي كلمة سره
    if (p.payload.find("login_failed") != string::npos) {
        failedLoginCount[p.sourceIP]++;
        if (failedLoginCount[p.sourceIP] >= 5) return true;
    }
    if (p.payload.find("login_success") != string::npos) {
        failedLoginCount[p.sourceIP] = 0; // اذا نجح، نصفر العداد
    }
    return false;
}

bool RuleEngine::checkPortScan(Packet p) {
    auto& ports = portScanTracker[p.sourceIP];
    bool exists = false;
    for (int port : ports) if (port == p.destPort) exists = true;
    if (!exists) ports.push_back(p.destPort);
    if (ports.size() > 10) return true; // اكثر من 10 بورتات = قاعد يفحص الشبكة
    return false;
}

bool RuleEngine::checkDDoS(Packet p) {
    requestCount[p.sourceIP]++;
    if (requestCount[p.sourceIP] > 20) return true; // 20 طلب ورا بعض كثير، اكيد هجوم
    return false;
}

bool RuleEngine::checkMaliciousPayload(Packet p) {
    // by Saud Abdullah Almasoodi - هذي تواقيع هجمات مشهورة، تعلمتها من كورس سايبر سكيورتي
    vector<string> signatures = {
        "DROP TABLE", "UNION SELECT", "' OR '1'='1",
        "<script>", "rm -rf", "wget http", "cmd.exe", "SELECT * FROM",
        "admin'--", "OR 1=1", "xp_cmdshell"
    };
    for (string sig : signatures) {
        if (p.payload.find(sig) != string::npos) return true;
    }
    return false;
}

void RuleEngine::analyze(Packet p) {
    totalPackets++;
    if (isBlocked(p.sourceIP)) {
        cout << "[BLOCKED] Packet from " << p.sourceIP << " dropped. IP is in blacklist." << endl;
        return;
    }
    if (checkMaliciousPayload(p)) {
        blockIP(p.sourceIP, "SQL Injection / Malicious Payload");
        return;
    }
    if (checkBruteForce(p)) {
        blockIP(p.sourceIP, "Brute Force Attack - 5 Failed Logins");
        return;
    }
    if (checkPortScan(p)) {
        blockIP(p.sourceIP, "Port Scan Attack - Scanning >10 Ports");
        return;
    }
    if (checkDDoS(p)) {
        blockIP(p.sourceIP, "DDoS Attack - Flooding Network");
        return;
    }
    cout << "[SAFE] ";
    p.display();
}

void RuleEngine::showStats() {
    cout << "\n========== WATAN SHIELD STATS ==========" << endl;
    cout << "Total Packets Analyzed: " << totalPackets << endl;
    cout << "Total Attacks Blocked: " << totalAttacks << endl;
    cout << "Blocked IPs Count: " << blockedIPs.size() << endl;
    cout << "System Status: ACTIVE - Protecting Homeland Network" << endl;
    cout << "Developer: Saud Abdullah Almasoodi" << endl;
    cout << "=========================================" << endl;
}

void RuleEngine::showBlockedIPs() {
    cout << "\n--- BLOCKED IP BLACKLIST ---" << endl;
    if (blockedIPs.empty()) cout << "No IPs blocked yet. Network is clean." << endl;
    for (string ip : blockedIPs) cout << " - " << ip << " [BLOCKED]" << endl;
}

void RuleEngine::unblockIP(string ip) {
    blockedIPs.erase(ip);
    cout << "IP " << ip << " has been unblocked." << endl;
}