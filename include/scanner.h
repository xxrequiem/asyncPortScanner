#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <queue>
#include <atomic>
#include <functional>

using namespace std;

class portScanner {
public:
    using resultCallback = function<void(int, const string&)>;
    
    portScanner(const string& host,
                const vector<int>& ports,
                int thread_count, int timeout_ms);
                
    ~portScanner();
                
void start();
void stop();
void setCallback(resultCallback callback);

private:
    void workerThread();
    bool tryConnect(int port);
    string grabBanner(int sockfd);
    
    string host_;
    vector<int> ports_;
    int threadCount_;
    int timeout_;
    
    queue<int> portsQueue_;
    mutex queueMutex_;
    
    atomic<bool> running_{false};
    vector<thread> threads_;
    
    resultCallback callback_;
};