#include "ipc_module.hpp"
#include <iostream>
#include <fstream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <fcntl.h>
#include <time.h>
#include <random>

Producer::Producer(const std::string& input_path, const std::string& socket_path) 
    : input_file(input_path), sock_path(socket_path), running(true), is_cooling(false) {}

int Producer::process_input(const std::string& raw) {
    if (raw.empty()) return -1; 
    
    // Requirement 3c: Thermal fault detection
    if (raw.find("error: temp too high") != std::string::npos) return -2;
    
    // Strip prefix if present (e.g. #VAL=)
    std::string clean = raw;
    size_t pos = raw.find('='); 
    if (pos != std::string::npos) clean = raw.substr(pos + 1);

    try {
        return std::stoi(clean); 
    } catch (...) {
        return -3; // Conversion error
    }
}

void Producer::run() {
    // 2-3s interval + 2s jitter setup
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 5000); 

    while (running) {
        std::ifstream fs(input_file);
        std::string line;
        if (std::getline(fs, line)) {
            int res = process_input(line);
            
            if (res == -2) {
                // Thermal fault: 7s cooling period
                is_cooling = true;
                sleep(7); 
                is_cooling = false;
            } else if (res >= 0) {
                // IPC Socket logic
                int sock = socket(AF_UNIX, SOCK_STREAM, 0);
                struct sockaddr_un addr;
                memset(&addr, 0, sizeof(addr));
                addr.sun_family = AF_UNIX;
                strncpy(addr.sun_path, sock_path.c_str(), sizeof(addr.sun_path)-1);

                if (connect(sock, (struct sockaddr*)&addr, sizeof(addr)) == 0) {
                    struct DataPacket pkt = {res, (long)time(NULL)};
                    // Send without SIGPIPE crash risk
                    send(sock, &pkt, sizeof(pkt), MSG_NOSIGNAL);
                }
                close(sock);
                
                // Apply random interval
                usleep(dis(gen) * 1000); 
            }
        }
        usleep(200000); // Poll delay
    }
}

Consumer::Consumer(const std::string& socket_path) 
    : sock_path(socket_path), active(true), msg_count(0) {}

void Consumer::run() {
    int sfd = socket(AF_UNIX, SOCK_STREAM, 0);
    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, sock_path.c_str(), sizeof(addr.sun_path)-1);

    // Socket setup and cleanup
    unlink(sock_path.c_str());
    bind(sfd, (struct sockaddr*)&addr, sizeof(addr));
    listen(sfd, 5);
    
    // Non-blocking mode for loop responsiveness
    fcntl(sfd, F_SETFL, O_NONBLOCK); 

    while (active) {
        int cfd = accept(sfd, NULL, NULL);
        if (cfd >= 0) {
            struct DataPacket pkt;
            if (read(cfd, &pkt, sizeof(pkt)) > 0) {
                msg_count++;
                emit dataReceived(pkt.value);
            }
            close(cfd);
        }
        usleep(10000); 
    }
    close(sfd);
}