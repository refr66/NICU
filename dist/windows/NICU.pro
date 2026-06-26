QT       += core gui serialport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

TARGET = NICU
TEMPLATE = app

SOURCES += \
    main.cpp \
    common/databridge.cpp \
    common/serialtool.cpp \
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
    serial/serialdialog.cpp

HEADERS += \
    common/databridge.h \
    common/serialtool.h \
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

# ===================================================
# QWT — 根据你的 Qt 安装路径修改下面两行
# ===================================================
# 示例（Qt 5.10.0 MSVC 2015 32-bit）:
#   LIBS += -L"C:/Qt/Qt5.10.0/build-qwt-.../lib" -lqwt
#   INCLUDEPATH += C:/Qt/Qt5.10.0/5.10.0/msvc2015/include/qwt
#
LIBS += -L"C:/Qt/Qt5.10.0/build-qwt-Desktop_Qt_5_10_0_MSVC2015_32bit-Debug/lib" -lqwtd
INCLUDEPATH += C:/Qt/Qt5.10.0/5.10.0/msvc2015/include/qwt

DEFINES += QT_DLL QWT_DLL
