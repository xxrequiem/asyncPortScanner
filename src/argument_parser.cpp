#include "argument_parser.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

vector<int> argumentParser::parsePortRange(const string& portStr)
{
    vector<int> ports;
    stringstream ss(portStr);
    string item;
    
    while (getline(ss, item, ',')) {
        size_t dashPos = item.find('-');
        if (dashPos != string::npos) {
            int start = stoi(item.substr(0, dashPos));
            int end = stoi(item.substr(dashPos + 1));
            
            if (start > end || start < 1 || end > 65535) {
                throw runtime_error("Invalid port range: " + item);
            }
            
            for (int port = start; port <= end; ++port) {
                ports.push_back(port);
            }
        } else {
            int port = stoi(item);
            if (port < 1 || port > 65535) {
                throw runtime_error("Invalid port: " + item);
            }
            ports.push_back(port);
        }
    }
    
    if (ports.empty()) {
        throw runtime_error("No ports included");
    }
    
    return ports;
}

scanConfig argumentParser::parse(int argc, char* argv[])
{
    scanConfig config;
    
    if (argc < 2) {
        throw std::runtime_error("Not enough arguments");
    }
    
    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        
        if (arg == "--host" || arg == "-h") {
            if (i + 1 < argc) {
                config.host = argv[++i];
            } else {
                throw runtime_error("Missing value for --host");
            }
        } else if (arg == "--ports" || arg == "-p") {
            if (i + 1 < argc) {
                config.ports = parsePortRange(argv[++i]);
            } else {
                throw runtime_error("Missing value for --ports");
            }
        } else if (arg == "--help") {
            printUsage();
            exit(0);
        } else {
            throw runtime_error("Unknown argument: " + arg);
        }
    }
    
    if (config.host.empty()) {
        throw runtime_error("Host not specified");
    }
    
    if (config.ports.empty()) {
        throw runtime_error("Ports not specified");
    }
    
    return config;
}

void argumentParser::printUsage()
{
    cout << R"(Usage: port_scanner [OPTIONS]
    
Options:
-h, --host    HOST       Target host (IP or domain)
-p, --ports   PORTS      Ports to scan (80, 1-100, 22,80,443)
-t, --threads COUNT      Number of threads (default: 10)
-T, --timeout MS         Timeout in milliseconds (default: 1000)
--help                   Show this help message)" << endl;
}