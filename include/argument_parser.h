#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

struct scanConfig {
    string host;
    vector<int> ports;
    int threadCount = 10;
    int timeout = 1000;
    bool showBanners = true;
}

class argumentParser {
public:
    static scanConfig parse(int argc, char* argv[]);
    static void printUsage();
    
private:
    static vector<int> parsePortRange(const string& portStr);
};