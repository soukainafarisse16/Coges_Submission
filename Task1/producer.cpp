#include "producer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <time.h>
#include <atomic>

// Shared with main.cpp to show status in GUI
extern std::atomic<bool> isCooling;

#define TASK_SOCK "/tmp/task_ipc.sock"
#define INPUT_FILE "./fake_sysfs_input"

// Requirement 1: Data Structure
struct DataPacket {
    int value;
    long timestamp;
};

void ProducerThread() {
    char buf[128];
    srand(time(NULL));

    while (1) {
        // Requirement 1.1: Jitter (0.5s to 5s)
        int jitter_ms = 500 + (rand() % 4500);
        usleep(jitter_ms * 1000);

        // Requirement 1.2: Read sysfs-like file using Linux syscalls
        int fd = open(INPUT_FILE, O_RDONLY);
        if (fd < 0) {
            fprintf(stderr, "[Producer] File missing/error. Retrying...\n");
            sleep(1); 
            continue; 
        }

        memset(buf, 0, sizeof(buf));
        ssize_t bytes = read(fd, buf, sizeof(buf) - 1);
        close(fd);

        if (bytes <= 0) {
            printf("[Producer] File empty. Retry.\n");
            sleep(1);
            continue;
        }

        // Requirement 1.3: Fault Logic (7s Cool-down)
        if (strstr(buf, "error: temp too high")) {
            printf("[Producer] Thermal Fault Detected! Cooling 7s...\n");
            isCooling = true;
            sleep(7);
            isCooling = false;
            continue;
        }

        // Only send if the trigger is '1'
        if (buf[0] == '1') {
            int val = rand() % 100;

            int sock = socket(AF_UNIX, SOCK_STREAM, 0);
            if (sock < 0) continue;

            struct sockaddr_un addr;
            memset(&addr, 0, sizeof(addr));
            addr.sun_family = AF_UNIX;
            strncpy(addr.sun_path, TASK_SOCK, sizeof(addr.sun_path) - 1);

            // Connect and send the DataPacket struct
            if (connect(sock, (struct sockaddr*)&addr, sizeof(addr)) == 0) {
                struct DataPacket pkt = {val, (long)time(NULL)};
                write(sock, &pkt, sizeof(pkt));
                printf("[Producer] Sent Value: %d\n", val);
            }
            close(sock);
        }
    }
}