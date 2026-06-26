#include <QApplication>
#include "maindialog/maindialog.h"
#include "common/databridge.h"
#include "common/dataworker.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // 启动数据工作线程 — 所有解析/缓冲在独立线程，UI 零阻塞
    DataWorker *worker = new DataWorker(/*ringCapacity=*/65536, /*uiPushInterval=*/16);
    worker->start();

    // DataBridge → DataWorker 桥接（跨线程 QueuedConnection）
    g_worker = worker;
    auto *bridge = DataBridge::instance();
    QObject::connect(bridge, &DataBridge::ecgDataReady,
                     worker, &DataWorker::ingestRawECG);
    QObject::connect(bridge, &DataBridge::bpDataReady,
                     worker, &DataWorker::ingestRawBP);
    QObject::connect(bridge, &DataBridge::breathDataReady,
                     worker, &DataWorker::ingestRawBreath);
    QObject::connect(bridge, &DataBridge::emergencyReceived,
                     worker, &DataWorker::ingestEmergency);

    MainDialog mainDialog;
    mainDialog.show();
    return app.exec();
}
