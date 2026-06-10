TARGET = ToDoList

QT += core gui widgets

CONFIG += c++17 static
CONFIG -= app_bundle

# Static linking configuration for independent executable
QMAKE_LFLAGS += -static -static-libgcc -static-libstdc++

# List your C++ source and header files
SOURCES += \
    main.cpp \
    todolistwindow.cpp \
    AVL.cpp \
    FileStorage.cpp

HEADERS += \
    todolistwindow.h \
    AVL.h \
    FileStorage.h \
    Vector.h