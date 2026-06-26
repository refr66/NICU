#include "common/databridge.h"

DataBridge *DataBridge::s_instance = nullptr;

DataBridge *DataBridge::instance()
{
    if (!s_instance)
        s_instance = new DataBridge();
    return s_instance;
}

DataBridge::DataBridge(QObject *parent)
    : QObject(parent)
{
}

