#include <QApplication> // Manages GUI control flow and main settings
#include <QLabel>       // Display widget for text
#include <QVBoxLayout>  // Layout manager for vertical stacking
#include <QWidget>      // Base class for all UI objects
#include <QTimer>       // Provides repetitive and single-shot timers
#include <thread>       // C++11 standard threading
#include <atomic>       // Lock-free thread-safe variables
#include "producer.h"
#include "consumer.h"


std::atomic<int> latestValue{-1};
std::atomic<bool> isCooling{false};

int main(int argc, char *argv[]) {
    // QApplication: Initializes the framework and handles events (clicks, painting)
    QApplication app(argc, argv);

    QWidget window;
    QVBoxLayout *layout = new QVBoxLayout(&window);
    
    QLabel *dataLabel = new QLabel("Data: --", &window);
    QLabel *statusLabel = new QLabel("Status: OK", &window);

    layout->addWidget(dataLabel);
    layout->addWidget(statusLabel);
    window.setWindowTitle("Coges Task 1");
    window.resize(250, 150);
    window.show();

    // launches the C-functions in the background
    std::thread p(ProducerThread);
    std::thread c(ConsumerThread);
    
    // allows the threads to run independently of the main thread
    p.detach();
    c.detach();

   
    QTimer timer;
    QObject::connect(&timer, &QTimer::timeout, [&]() {
        //reads the value from the background thread
        dataLabel->setText(QString("Value: %1").arg(latestValue.load()));
        
        if (isCooling.load()) {
            statusLabel->setText("!! THERMAL FAULT !!");
            statusLabel->setStyleSheet("color: red;");
        } else {
            statusLabel->setText("SYSTEM ACTIVE");
            statusLabel->setStyleSheet("color: green;");
        }
    });
    timer.start(100);

    // enters the main event loop. GUI stays open until you close it.
    return app.exec();
}