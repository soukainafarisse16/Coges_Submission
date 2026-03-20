QT       += core
QT       -= gui

TARGET = task2_tests
CONFIG += console c++17
CONFIG -= app_bundle

# Headers and Sources
INCLUDEPATH += include
HEADERS += include/ipc_module.hpp
SOURCES += src/ipc_module.cpp \
           tests/unit_tests.cpp

# Link GoogleTest and Threads
LIBS += -lgtest -lgtest_main -lpthread
