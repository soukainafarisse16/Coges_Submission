#include <gtest/gtest.h>
#include <QCoreApplication>
#include <thread>
#include <fstream>
#include <cstdio>
#include "ipc_module.hpp"

// Helper for sysfs simulation
void write_sysfs(const std::string& val) {
    std::ofstream ofs("./fake_sysfs_input");
    ofs << val;
    ofs.close();
}

// Flow verification with jitter handling
TEST(Task2_Tests, Test1_FiveTransmissions) {
    const std::string s_path = "/tmp/test_flow.sock";
    const std::string i_path = "./fake_sysfs_input";
    write_sysfs("1");
    
    Consumer cons(s_path);
    Producer prod(i_path, s_path);
    std::thread c_thread(&Consumer::run, &cons);
    std::thread p_thread(&Producer::run, &prod);

    int timeout = 0;
    while(cons.get_count() < 5 && timeout < 25) { 
        std::this_thread::sleep_for(std::chrono::seconds(1));
        timeout++;
    }

    EXPECT_GE(cons.get_count(), 5);
    prod.stop(); cons.stop();
    p_thread.join(); c_thread.join();
}

// Corrupted data parsing test
TEST(Task2_Tests, Test2_CorruptedData) {
    Producer p("./in", "/out");
    EXPECT_EQ(p.process_input("DATA_ERR"), -3);
}

// Sysfs edge case parsing test
TEST(Task2_Tests, Test3_SysfsEdgeCases) {
    Producer p("./in", "/out");
    EXPECT_EQ(p.process_input(""), -1);
    EXPECT_EQ(p.process_input("error: temp too high"), -2);
    EXPECT_EQ(p.process_input("#STATUS=99"), 99);
}

// Socket lifecycle stress test
TEST(Task2_Tests, Test4_StressTest) {
    const std::string s_path = "/tmp/stress.sock";
    for(int i = 0; i < 10; ++i) {
        Consumer* c = new Consumer(s_path);
        std::thread t(&Consumer::run, c);
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        c->stop(); t.join(); delete c;
    }
    SUCCEED();
}

// Resilience test for missing consumer
TEST(Task2_Tests, Test5_ConsumerCrash) {
    Producer p("./fake_sysfs_input", "/tmp/no_one.sock");
    write_sysfs("1");
    EXPECT_NO_THROW({ p.process_input("10"); });
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}