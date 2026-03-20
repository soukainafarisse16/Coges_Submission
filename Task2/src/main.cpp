#include <QApplication>
#include <QLabel>
#include <QVBoxLayout>
#include <QWidget>
#include <thread>
#include "ipc_module.hpp"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // GUI Layout
    QWidget window;
    QVBoxLayout *layout = new QVBoxLayout(&window);
    QLabel *titleLabel = new QLabel("<b>IPC Monitor</b>");
    QLabel *dataLabel = new QLabel("Waiting for data...");
    layout->addWidget(titleLabel);
    layout->addWidget(dataLabel);
    window.resize(300, 200);
    window.show();

    const std::string sock_path = "/tmp/coges.sock";
    const std::string input_path = "./fake_sysfs_input";
    
    Producer prod(input_path, sock_path);
    Consumer cons(sock_path);

    // Update label on signal
    QObject::connect(&cons, &Consumer::dataReceived, [&](int val) {
        dataLabel->setText(QString("Received Value: %1").arg(val));
    });

    // Start background worker threads
    std::thread p_thread(&Producer::run, &prod);
    std::thread c_thread(&Consumer::run, &cons);

    int result = app.exec();

    // Cleanup and join
    prod.stop();
    cons.stop();
    p_thread.join();
    c_thread.join();

    return result;
}