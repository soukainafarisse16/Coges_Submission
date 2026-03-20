#ifndef IPC_MODULE_HPP
#define IPC_MODULE_HPP

#include <QObject>
#include <string>
#include <atomic>

// Packet format for UDS transmission
struct DataPacket {
    int value;
    long timestamp;
};

class Producer {
public:
    Producer(const std::string& input, const std::string& sock);
    
    // Parses sysfs strings into status codes or values
    int process_input(const std::string& raw); 
    
    // Polling and transmission loop
    void run();
    
    // Stop trigger for background thread
    void stop() { running = false; }
    
    // Status check for UI
    bool is_in_cooldown() const { return is_cooling.load(); }

private:
    std::string input_file;
    std::string sock_path;
    
    // Thread-safe state flags
    std::atomic<bool> running{true};
    std::atomic<bool> is_cooling{false}; 
};

class Consumer : public QObject {
    Q_OBJECT
public:
    Consumer(const std::string& sock);
    void run();
    void stop() { active = false; }
    
    // Message counter for test verification
    int get_count() const { return msg_count.load(); }

signals:
    // Signal for UI data updates
    void dataReceived(int value);

private:
    std::string sock_path;
    std::atomic<bool> active{true};
    std::atomic<int> msg_count{0};
};

#endif