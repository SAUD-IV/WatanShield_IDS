// main.cpp
// WatanShield IDS - National Intrusion Detection System
// by Saud Abdullah Almasoodi
// الفكرة: نظام بسيط يراقب الشبكة ويحظر الهجمات تلقائيا
// بديت فيه عشان اتعلم سايبر سكيورتي وخدمة الوطن
// Version 2.1 - Final

#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <ctime>
#include <fstream>
#include <sstream>
#include "Packet.h"
#include "RuleEngine.h"
#include "Logger.h"
using namespace std;

string getTimeNowMain() {
    time_t now = time(0);
    char buf[26];
    ctime_s(buf, sizeof(buf), &now);
    string t = buf;
    t.pop_back();
    return t;
}

void showBanner() {
    cout << "==================================================" << endl;
    cout << "   WATAN SHIELD IDS - National IDS System       " << endl;
    cout << "   National Intrusion Detection System v2.1      " << endl;
    cout << "   Protecting Saudi National Infrastructure       " << endl;
    cout << "   by Saud Abdullah Almasoodi                    " << endl;
    cout << "==================================================" << endl;
    cout << "NOTE: Simulation uses TEST IPs for training." << endl;
    cout << "In real deployment, IPs are captured from live network." << endl;
    cout << "==================================================" << endl;
}

void runSimulation(RuleEngine& engine) {
    cout << "\n[*] Starting Live Traffic Simulation..." << endl;
    cout << "[*] Using TEST IPs - Not Real Attackers" << endl << endl;
    vector<Packet> traffic;
    string now = getTimeNowMain();
    // by Saud Abdullah Almasoodi - ترافيك عادي من مستخدمين طبيعيين
    traffic.push_back(Packet("192.168.1.10", "10.0.0.1", 80, "HTTP", "GET /index.html", now));
    traffic.push_back(Packet("192.168.1.11", "10.0.0.1", 443, "HTTPS", "GET /login", now));
    traffic.push_back(Packet("192.168.1.12", "10.0.0.1", 80, "HTTP", "GET /about", now));
    // هجوم تجربة كلمة السر - 6 محاولات
    for (int i = 0; i < 6; i++) {
        traffic.push_back(Packet("203.0.113.99", "10.0.0.1", 22, "SSH", "login_failed user=admin", now));
    }
    // فحص بورتات
    for (int port = 20; port < 35; port++) {
        traffic.push_back(Packet("198.51.100.77", "10.0.0.1", port, "TCP", "SYN Scan", now));
    }
    // محاولة حقن SQL
    traffic.push_back(Packet("192.0.2.44", "10.0.0.1", 80, "HTTP", "GET /search?q=' OR '1'='1", now));
    // هجوم اغراق DDoS
    for (int i = 0; i < 25; i++) {
        traffic.push_back(Packet("203.0.113.11", "10.0.0.1", 80, "HTTP", "GET /", now));
    }
    traffic.push_back(Packet("192.168.1.10", "10.0.0.1", 443, "HTTPS", "login_success user=ahmed", now));

    for (auto& p : traffic) {
        engine.analyze(p);
        this_thread::sleep_for(chrono::milliseconds(150));
    }
    cout << "\n[*] Simulation Finished." << endl;
}

void loadFromFile(RuleEngine& engine) {
    ifstream f("traffic.txt");
    if (!f.is_open()) {
        cout << "File traffic.txt not found. Create it first." << endl;
        cout << "Format: IP PORT PAYLOAD  Example: 1.2.3.4 80 login_failed" << endl;
        return;
    }
    string line;
    while (getline(f, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string ip, payload;
        int port;
        ss >> ip >> port;
        getline(ss, payload);
        Packet p(ip, "10.0.0.1", port, "TCP", payload, getTimeNowMain());
        engine.analyze(p);
    }
    cout << "[*] File analysis complete." << endl;
}

int main() {
    Logger logger;
    RuleEngine engine(&logger);
    int choice;
    showBanner();
    logger.logInfo("WatanShield IDS v2.1 Started - Monitoring National Network");
    do {
        cout << "\n--- MAIN MENU ---" << endl;
        cout << "1. Run Live Attack Simulation (TEST IPs)" << endl;
        cout << "2. Manual Packet Test" << endl;
        cout << "3. Load Traffic From File (traffic.txt)" << endl;
        cout << "4. Show Blocked IPs" << endl;
        cout << "5. Show System Stats" << endl;
        cout << "6. Unblock an IP" << endl;
        cout << "0. Exit System" << endl;
        cout << "Enter Choice: ";
        cin >> choice;
        if (choice == 1) {
            runSimulation(engine);
        }
        else if (choice == 2) {
            string ip, payload;
            int port;
            cout << "Enter Source IP: "; cin >> ip;
            cout << "Enter Port: "; cin >> port;
            cout << "Enter Payload: "; cin.ignore(); getline(cin, payload);
            Packet p(ip, "10.0.0.1", port, "TCP", payload, getTimeNowMain());
            engine.analyze(p);
        }
        else if (choice == 3) {
            loadFromFile(engine);
        }
        else if (choice == 4) {
            engine.showBlockedIPs();
        }
        else if (choice == 5) {
            engine.showStats();
        }
        else if (choice == 6) {
            string ip;
            cout << "Enter IP to unblock: "; cin >> ip;
            engine.unblockIP(ip);
        }
    } while (choice != 0);
    // by Saud Abdullah Almasoodi
    cout << "WatanShield Shutdown. Network Secured." << endl;
    return 0;
}