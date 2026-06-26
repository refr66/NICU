QT       += core gui serialport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

TARGET = NICU
TEMPLATE = app

SOURCES += \
    main.cpp \
    common/databridge.cpp \
    common/serialtool.cpp \
    common/dataworker.cpp \
    maindialog/maindialog.cpp \
    ecg/ecgtestdialog.cpp \
    ecg/heartdata.cpp \
    hemodialysis/hemodialysisdialog.cpp \
    hemodialysis/myprogressbar.cpp \
    hemodialysis/splashprogressbar.cpp \
    hemodialysis/roundprogressbar.cpp \
    bloodpressure/bloodpressuredialog.cpp \
    bloodpressure/bloodpressure.cpp \
    bloodpressure/plotdata.cpp \
    ventilator/ventilatordialog.cpp \
    ventilator/alarmlight.cpp \
    serial/serialdialog.cpp \

HEADERS += \
    common/databridge.h \
    common/serialtool.h \
    common/dataworker.h \
    common/ringbuffer.h \
    common/userdata.h \
    maindialog/maindialog.h \
    ecg/ecgtestdialog.h \
    ecg/heartdata.h \
    hemodialysis/hemodialysisdialog.h \
    hemodialysis/myprogressbar.h \
    hemodialysis/splashprogressbar.h \
    hemodialysis/roundprogressbar.h \
    bloodpressure/bloodpressuredialog.h \
    bloodpressure/bloodpressure.h \
    bloodpressure/plotdata.h \
    ventilator/ventilatordialog.h \
    ventilator/alarmlight.h \
    serial/serialdialog.h

FORMS += \
    maindialog/maindialog.ui \
    ecg/ecgtestdialog.ui \
    hemodialysis/hemodialysisdialog.ui \
    bloodpressure/bloodpressuredialog.ui \
    ventilator/ventilatordialog.ui \
    serial/serialdialog.ui

RESOURCES += resource.qrc

INCLUDEPATH += $$PWD

# QWT — locally built 6.3.0, installed to ~/.local
QWT_LOCAL = $$(HOME)/.local
INCLUDEPATH += $$QWT_LOCAL/include/qwt
LIBS += -L$$QWT_LOCAL/lib -lqwt
