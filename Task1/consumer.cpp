#include "consumer.h"
#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <fcntl.h>
#include <atomic>

extern std::atomic<int> latestValue;

#define TASK_SOCK "/tmp/task_ipc.sock"

struct DataPacket {
    int value;
    long timestamp;
};

void ConsumerThread() {
    int server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    struct sockaddr_un addr;
    
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, TASK_SOCK, sizeof(addr.sun_path) - 1);

    unlink(TASK_SOCK); // Deletes the socket file if it already exists from a previous crash
    bind(server_fd, (struct sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 5);

    // Requirement 2: Non-blocking socket

    fcntl(server_fd, F_SETFL, O_NONBLOCK);//Set the socket to non-blocking mode so accept() returns immediately if no connection is pending

    while (1) {
        int client_fd = accept(server_fd, NULL, NULL);
        if (client_fd >= 0) {
            struct DataPacket pkt;
            if (read(client_fd, &pkt, sizeof(pkt)) > 0) {
                // Requirement 2: Print to console and update GUI state
                printf("[Consumer] Received: %d at timestamp %ld\n", pkt.value, pkt.timestamp);
                latestValue = pkt.value;
            }
            close(client_fd);
        }
        usleep(50000); // Small delay to prevent high CPU usage
    }
}