// faulty_sensor_reader_patched.cxx

#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>
#include <cstring>
#include <cstdlib>

// Buffer must hold 256 readings (one per sample)
// FIX: Adjusted to 256 to match the requirement mentioned in the comment
#define SENSOR_BUF_SIZE 256

class SensorReader {
public:
    SensorReader() {
        dataBuffer = new int[SENSOR_BUF_SIZE]; 
        bufferSizeBytes = SENSOR_BUF_SIZE; 
        
        // FIX: Changed <= to < to prevent off-by-one memory corruption at index 256
        for (size_t i = 0; i < bufferSizeBytes; ++i) {
            dataBuffer[i] = -1;
        }
        reading.store(false);
    }

    ~SensorReader() {
        // FIX: Changed delete to delete[] to properly deallocate array memory
        delete[] dataBuffer; 
        
        // Ensure thread is handled before destruction
        if (readingThread.joinable()) {
            readingThread.join();
        }
    }

    void startReading() {
        // FIX: Prevent starting multiple threads or blocking the caller if already running
        if (reading.load()) {
            return; 
        }
        
        if (readingThread.joinable()) {
            readingThread.join();
        }
        
        reading.store(true);
        readingThread = std::thread(&SensorReader::readSensorData, this);
    }

    void stopReading() {
        // Signal the thread to stop (though the loop needs to check this flag)
        reading.store(false); 
        if (readingThread.joinable()) {
            readingThread.join();
        }
    }

    void printData() {
        // FIX: Changed <= to < to prevent reading past the end of the buffer
        for (size_t i = 0; i < bufferSizeBytes; ++i) { 
            std::cout << "Data[" << i << "]: " << dataBuffer[i] << std::endl;
        }
    }

private:
    void readSensorData() {
        for (size_t i = 0; i < SENSOR_BUF_SIZE; ++i) {
            // Safety check: Exit loop if reading was signaled to stop
            if (!reading.load()) break;

            // FIX: Changed multiplier from 10 to 8 to match the technical spec (index * 8)
            dataBuffer[i] = static_cast<int>(i * 8); 
            std::this_thread::sleep_for(std::chrono::microseconds(10));
        }
        reading.store(false);
    }

    int* dataBuffer;
    size_t bufferSizeBytes; 
    std::thread readingThread;
    std::atomic<bool> reading;
};

int main() {
    SensorReader reader;
    reader.startReading();

    // Let the reader run for a bit
    std::this_thread::sleep_for(std::chrono::milliseconds(2));

    reader.stopReading();
    reader.printData();

    return 0;
}