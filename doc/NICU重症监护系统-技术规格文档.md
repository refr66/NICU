# NICU 重症监护系统 — 技术规格文档

---

## 1. 系统概述

### 1.1 项目定位

NICU（Neurological Intensive Care Unit）重症监护系统是一个**中心监护台软件**，用于实时监测和调控重症病房内的多台诊疗器械，为医护人员提供统一的患者生命体征监控界面。

### 1.2 业务背景

ICU 即重症加强护理病房（Intensive Care Unit），为重症或昏迷患者提供隔离场所和设备。系统覆盖 ICU 常用的四类诊疗器械：

| 模块 | 临床用途 | 系统功能 |
|------|----------|----------|
| **心电图（ECG）** | 记录心脏电活动变化图形 | 12导联心电波形实时显示，心率监测 |
| **血透仪（Hemodialysis）** | 急慢性肾功能衰竭的肾脏替代治疗 | 全流程透析控制（自检→填充→连接动静脉→开启血泵），异常警报（回血/进气/漏血） |
| **血压仪（Blood Pressure）** | 动态连续血压监测 | 收缩压/舒张压/脉搏实时曲线，三色曲线提示 |
| **呼吸机（Ventilator）** | 人工替代自主通气 | 潮气量/分钟通气量/漏气量/呼吸频率等监测，锁定防误触，警报 |

---

## 2. 技术栈

### 2.1 核心技术

| 层级 | 技术 | 版本 | 用途 |
|------|------|------|------|
| **语言** | C++ | C++11/14 | 面向对象核心逻辑 |
| **UI 框架** | Qt | 5.10.0 | 跨平台 GUI 应用程序框架 |
| **编译器** | MSVC | 2015 (32-bit) | Windows 平台编译 |
| **图表库** | QWT | 6.2.0 | 技术应用绘图（心电图波形、血压曲线） |
| **串口通信** | QtSerialPort | Qt 内置 | 模拟医疗器械数据传输 |
| **UI 设计器** | Qt Designer | Qt Creator 集成 | `.ui` 文件可视化设计 |
| **样式** | QSS（Qt Style Sheets） | — | 界面皮肤/主题统一管理 |

### 2.2 开发环境

| 工具 | 说明 |
|------|------|
| **Qt Creator** | 集成开发环境，含 Qt Designer、编译器集成 |
| **Visual Studio 2015** | MSVC 编译器后端 |
| **VSPD（Virtual Serial Port Driver）** | 虚拟串口工具，用于模拟客户端-服务端串口通信 |

### 2.3 Qt 核心技术点

#### 2.3.1 信号与槽（Signals & Slots）

Qt 对象间通信的核心机制，替代回调函数，降低耦合：

```cpp
// 信号声明（仅声明，不实现）
signals:
    void dataReady(QByteArray data);

// 槽声明
private slots:
    void onDataReceived();

// 绑定：对象A发射信号 → 对象B的槽函数处理
connect(sender, SIGNAL(dataReady(QByteArray)), receiver, SLOT(onDataReceived()));

// 触发
emit dataReady(payload);
```

规则：
- 类必须直接或间接继承 `QObject`，并使用 `Q_OBJECT` 宏
- 信号无返回值（void），参数列表可自定义
- 槽函数参数个数可少于信号（多余参数被忽略），但顺序必须一致

#### 2.3.2 QSS 样式表

语法兼容 CSS，实现界面皮肤分离：

```css
/* 选择器 { 属性: 值 } */
QTabBar::tab {
    background-color: rgb(200, 200, 200);
    color: rgb(0, 0, 0);
    font: 9pt "微软雅黑";
}
QTabBar::tab::selected {
    background-color: rgb(22, 81, 115);
    color: rgb(255, 255, 255);
    font: 10pt "微软雅黑";
}

/* 按 ObjectName 选择 */
selector #objectName { attribute: value }
```

#### 2.3.3 QWT 库

全称 Qt Widgets for Technical Applications，LGPL 协议开源，提供：

| 类 | 用途 |
|-----|------|
| `QwtPlot` | 二维画图控件（地基容器） |
| `QwtPlotCurve` | 曲线绘制 |
| `QwtPlotGrid` | 网格 |
| `QwtPlotCanvas` | 画布 |
| `QwtLegend` | 图例标注 |
| `QwtSeriesData<T>` | 数据抽象接口（虚基类：`size()`, `sample()`, `boundingRect()`） |
| `QwtPlotPanner` | 鼠标平移器 |
| `QwtScaleMap` | 比例图 |
| `QwtPlotLayout` | 布局管理器 |

核心 API：

```cpp
setAxisTitle(axisId, title);           // 设置轴标题
setAxisScale(axisId, min, max, step);   // 禁用自动缩放，指定比例尺
insertLegend(legend);                   // 添加图例
setPen(pen);                            // 设置画笔
setData(data);                          // 设置曲线数据
setStyle(style);                        // 曲线形式：点/直线/虚线
attach(plot);                           // 把曲线附加到 QwtPlot
```

#### 2.3.4 Qt 属性动画（QPropertyAnimation）

用于血透仪进度动画：

```cpp
// 1. 创建动画对象
QPropertyAnimation *anim = new QPropertyAnimation(target, "propertyName");
// 2. 属性需通过 Q_PROPERTY 宏声明（含 getter/setter）
// 3. 设置起止值和时长
anim->setStartValue(0);
anim->setEndValue(100);
anim->setDuration(2000);
// 4. 启动
anim->start();
```

#### 2.3.5 QPainter 绘图

核心 API：

```cpp
// 画线
painter.drawLine(startPoint, endPoint);
// 画椭圆（宽高一致则为圆）
painter.drawEllipse(-radius, -radius, radius * 2, radius * 2);
// 画圆弧（包围矩形，起始角，跨度角 — 单位：1/16 度）
painter.drawArc(rectangle, startAngle * 16, spanAngle * 16);
// 坐标平移
painter.translate(x, y);
// 线性渐变笔刷
QLinearGradient gradient(0, -radius, 0, radius);
gradient.setColorAt(0, startColor);
gradient.setColorAt(1, endColor);
painter.setBrush(gradient);
```

---

## 3. 系统架构

### 3.1 架构概览

```
┌─────────────────────────────────────────────────────────┐
│                    NICU 中心监护台                        │
│                                                         │
│  ┌──────────┐  ┌──────────┐  ┌──────────┐  ┌──────────┐│
│  │   心电图  │  │  血透仪   │  │  血压仪   │  │  呼吸机   ││
│  │  Module  │  │  Module  │  │  Module  │  │  Module  ││
│  └────┬─────┘  └────┬─────┘  └────┬─────┘  └────┬─────┘│
│       │              │              │              │     │
│       └──────────────┴──────────────┴──────────────┘     │
│                          │                               │
│                    ┌─────┴─────┐                         │
│                    │ SerialTool │  ← 串口数据接收         │
│                    └─────┬─────┘                         │
└──────────────────────────┼──────────────────────────────┘
                           │ 串口 (VSPD 虚拟)
                           │
┌──────────────────────────┼──────────────────────────────┐
│             数据传输客户端 (SerialDialog)                 │
│                          │                               │
│  模拟发送：心电图数据 / 血压数据 / 呼吸机数据 / 紧急信号   │
└─────────────────────────────────────────────────────────┘
```

### 3.2 模块分层

```
┌──────────────────────────────┐
│        表示层 (UI)           │  ← .ui 文件 + QSS 样式
├──────────────────────────────┤
│        业务逻辑层             │  ← Dialog 类 (.h/.cpp)
├──────────────────────────────┤
│        数据访问层             │  ← HeartData / PlotData / SerialTool
├──────────────────────────────┤
│      基础设施层 (Qt)          │  ← Qt Widgets / QWT / QtSerialPort
└──────────────────────────────┘
```

### 3.3 项目文件结构

```
NICU/
├── maindialog.ui              # 主界面 UI 设计
├── maindialog.h               # 主界面头文件
├── maindialog.cpp             # 主界面实现
├── userdata.h                 # 患者信息数据类
├── serialtool.h               # 串口通信工具（服务端）
├── serialtool.cpp
│
├── ecg/                       # 心电监护模块
│   ├── ecgtestdialog.ui
│   ├── ecgtestdialog.h
│   ├── ecgtestdialog.cpp
│   ├── heartdata.h
│   └── heartdata.cpp
│
├── hemodialysis/              # 血透仪模块
│   ├── hemodialysisdialog.ui
│   ├── hemodialysisdialog.h
│   ├── hemodialysisdialog.cpp
│   ├── myprogressbar.h
│   ├── myprogressbar.cpp
│   ├── splashprogressbar.h
│   ├── splashprogressbar.cpp
│   ├── roundprogressbar.h
│   └── roundprogressbar.cpp
│
├── bloodpressure/             # 血压仪模块
│   ├── bloodpressuredialog.ui
│   ├── bloodpressuredialog.h
│   ├── bloodpressuredialog.cpp
│   ├── plotdata.h
│   └── plotdata.cpp
│
├── ventilator/                # 呼吸机模块
│   ├── ventilatordialog.ui
│   ├── ventilatordialog.h
│   ├── ventilatordialog.cpp
│   ├── alarmlight.h
│   └── alarmlight.cpp
│
├── serial/                    # 数据传输客户端
│   ├── serialdialog.ui
│   ├── serialdialog.h
│   └── serialdialog.cpp
│
├── images/                    # 图片资源
└── NICU.pro                   # Qt 项目文件
```

---

## 4. 数据传输架构

### 4.1 通信模型

采用**串口（Serial Port）模拟**客户端-服务端模式：

- **客户端（SerialDialog）**：模拟医疗设备，通过定时器周期性生成并发送数据
- **服务端（SerialTool）**：各监护模块通过 `SerialTool` 接收串口数据

### 4.2 串口配置

```cpp
// 统一配置
portName:   "COM4"（或用户选择）
baudRate:   QSerialPort::Baud115200
dataBits:   QSerialPort::Data8
parity:     QSerialPort::NoParity
stopBits:   QSerialPort::OneStop
mode:       QIODevice::ReadWrite
```

### 4.3 数据协议

#### 心电数据（发送间隔 200ms）

```
格式：12个导联数据以逗号分隔
示例："17,19,20,17,18,12,8,6,-1,2,-3,-7"
12通道对应：I, II, III, aVR, aVL, aVF, V1, V2, V3, V4, V5, V6
```

#### 血压数据（发送间隔 1000ms）

```
格式：3字节二进制
Byte 0: 收缩压（高压），范围 120-129
Byte 1: 舒张压（低压），范围 80-84
Byte 2: 脉搏，范围 65-69
```

#### 呼吸机数据（发送间隔 1000ms）

```
格式：2个浮点数逗号分隔
示例："140.0,20.0"
字段：潮气量,漏气量
```

#### 紧急信号

```
格式：单字符 "e"
触发：客户端"紧急"按钮 → 接收端报警灯变红
```

### 4.4 数据接收流程

```
串口 readyRead 信号
    → receiveData() 槽函数
        → readAll() 读取
        → split(',') 解析
        → 更新对应 UI 控件 / 数据模型
        → repaint() 重绘
```

---

## 5. 模块详细设计

### 5.1 主界面（MainDialog）

**功能**：系统入口，四个功能模块的导航中心

**UI 布局**：

```
┌──────────────────────────────────┐
│  标题栏：「重症监护系统」         │
├────────┬────────┬────────┬───────┤
│ 心电图 │ 血透仪 │ 血压仪 │ 呼吸机│  ← QTabWidget / 按钮组
├────────┴────────┴────────┴───────┤
│         患者信息 / 状态面板       │
├──────────────────────────────────┤
│            关闭按钮               │
└──────────────────────────────────┘
```

**核心逻辑**：

```cpp
class MainDialog : public QDialog {
    // 四个槽函数：点击按钮 → new 对应 Dialog → show()
    void on_heartButton_clicked();     // → ECGTestDialog
    void on_bloodButton_clicked();     // → HemodialysisDialog
    void on_pressureButton_clicked();  // → BloodPressureDialog
    void on_breathButton_clicked();    // → VentilatorDialog
};
```

**样式要点**：
- 无边框窗口：`setWindowFlags(Qt::FramelessWindowHint)`
- Tab 切换高亮选中态

---

### 5.2 心电图模块（ECGTestDialog）

#### 5.2.1 数据结构

**UserData** — 患者基本信息：

```cpp
class UserData {
    QString m_name;    // 患者姓名
    int     m_age;     // 患者年龄
};
```

**HeartData** — 单通道心电数据：

```cpp
class HeartData {
    QString    m_channelName;   // 导联名称（如 "I", "V1"）
    QJsonArray m_dataArr;       // 心电图数据数组（μV 单位）
    // 最多保留 MAX_DATA = 310 个数据点，FIFO 淘汰
};
```

#### 5.2.2 显示规格

```
通道布局：2 列 × 6 行 = 12 导联
┌───────────┬───────────┐
│    I      │   aVR     │
│    II     │   aVL     │
│   III     │   aVF     │
│    V1     │    V4     │
│    V2     │    V5     │
│    V3     │    V6     │
└───────────┴───────────┘
```

#### 5.2.3 坐标转换公式

```
横向（时间轴）：
  - 走速 = 25 mm/s
  - 1 像素 = 0.176 mm（144 PPI 下）
  - 定义 DOTS = 5（5 像素 = 1mm）
  - 横向一小格 = 0.04s，一大格（5小格）= 0.2s

纵向（电压轴）：
  - 增益 = 10 mm/mV
  - 数据单位 μV → mV：dfy = (data / 1000) * 50
  - 即：fpPerMv = 10 * DOTS, fpPerUv = 0.001 * fpPerMv
  - 纵向一小格 = 0.1mV，一大格（5小格）= 0.5mV
```

#### 5.2.4 渲染流程

```
paintEvent()
  ├── drawECGGrid()         → 绘制网格（细线 + 5格粗线）
  ├── drawHisECGWave()      → 绘制历史数据波形（从 JSON 文件加载）
  │     └── 遍历 12 通道 → QPoint 序列 → drawLine
  └── updateECGWave()       → 实时串口数据追加绘制
        └── addData() + 重新计算点集 → drawLine
```

#### 5.2.5 历史数据加载

从 `hisdata.txt`（嵌入为 Qt 资源 `:/hisdata.txt`）加载 JSON：

```json
[
  { "channel": "I",   "value": [16, 12, 9, ...] },
  { "channel": "II",  "value": [...] },
  ...
]
```

---

### 5.3 血透仪模块（HemodialysisDialog）

#### 5.3.1 操作流程

```
自检 → 清洗 → 连接动脉 → 连接静脉 → 打开血泵 → 填充透析液 → 开始透析
  │       │        │          │          │          │          │
  ▼       ▼        ▼          ▼          ▼          ▼          ▼
进度条1→进度条2→进度条3→进度条4→ 圆形进度1→圆形进度2→ 运行监控
```

#### 5.3.2 自定义控件

| 控件 | 继承 | 功能 |
|------|------|------|
| **MyProgressBar** | `QProgressBar` | 自定义绘制进度条，pixmap 背景/前景 + 百分比文字 |
| **SplashProgressBar** | `QSplashScreen` | 飞溅进度动画，递增到 100% 后启用下一按钮 |
| **RoundProgressBar** | `QWidget` | 圆形进度环，`QPropertyAnimation` 驱动，逆时针绘制圆弧 |

#### 5.3.3 RoundProgressBar 动画机制

```cpp
// 利用 Q_PROPERTY 声明的 m_value 属性
class RoundProgressBar : public QWidget {
    Q_OBJECT
    Q_PROPERTY(float m_value READ getMValue WRITE setMValue)

    void setValue(float value) {
        QPropertyAnimation *anim = new QPropertyAnimation(this, "m_value");
        anim->setStartValue(m_value);
        anim->setEndValue(value);
        anim->setDuration(2000);
        anim->start();
    }

    void setMValue(float value) {
        m_value = value;
        repaint();  // 触发 paintEvent → 重绘圆弧
    }
};
```

#### 5.3.4 异常警报

```cpp
// 紧急按钮 → 显示危险图标
ui->emergencyLabel->setStyleSheet(
    "border-image:url(:/images/danger.png);"
);
```

---

### 5.4 血压仪模块（BloodPressureDialog）

#### 5.4.1 数据结构 — PlotData

实现 `QwtSeriesData<QPointF>` 抽象接口，管理滚动曲线数据：

```cpp
class PlotData : public QwtSeriesData<QPointF> {
    // 必需实现
    size_t size() const;
    QPointF sample(size_t i) const;
    QRectF boundingRect() const;

    // 业务方法
    void setParam(int sampleRate, double xWidth);  // 采样率 + 时间窗口宽度
    bool updateCurveData(unsigned char recvdata);  // 追加新点（FIFO 滑窗）
    QwtInterval getXInterval();

    QVector<QPointF> m_value;        // 数据点集
    int  m_maxCount;                 // 最大点数 = sampleRate * xWidth + 1
    int  m_sampleRate;               // 采样率（次/秒）
    double m_xWidth;                 // X 轴时间宽度（秒）
    quint64 m_intergrationTime;      // 累积时间戳（X 轴坐标）
};
```

#### 5.4.2 QWT 初始化

```cpp
// 创建 plot、三条曲线、网格
QwtPlot *plot;
QwtPlotCurve *hbpCurve;  // 收缩压（高压）曲线
QwtPlotCurve *lbpCurve;  // 舒张压（低压）曲线
QwtPlotCurve *pulseCurve;// 脉搏曲线
QwtPlotGrid *grid;

void buildPlot() {
    hbpCurve->attach(plot);
    lbpCurve->attach(plot);
    pulseCurve->attach(plot);
    grid->attach(plot);
    plot->setAxisScale(QwtPlot::xBottom, 0, xWidth);
    plot->setAxisScale(QwtPlot::yLeft, minValue, maxValue);
}
```

#### 5.4.3 显示规范

```
三条曲线在同一 QwtPlot 上，颜色区分：
  - 收缩压（高压）：正常范围 90-140 mmHg
  - 舒张压（低压）：正常范围 60-90 mmHg
  - 脉搏：正常范围 60-100 次/分

右侧面板：实时数字显示当前值
测压范围：10-300 mmHg，精度 ±2 mmHg
```

---

### 5.5 呼吸机模块（VentilatorDialog）

#### 5.5.1 监测参数

| 参数 | 显示控件 | 单位 | 说明 |
|------|---------|------|------|
| 潮气量 | `wetvalue` (QLabel) | mL | 患者实时肺内潮气量 |
| 漏气量 | `leakvalue` (QLabel) | mL | >60 为异常，理想 ≈30 |
| 分钟通气量 | QLabel | L/min | 每分钟通气量 |
| 呼吸频率 | QLabel | 次/min | 自主呼吸频率 |
| 吸气时间 | QLabel | s | 吸气持续时间 |

#### 5.5.2 锁定功能

```cpp
void on_lockButton_clicked() {
    if (m_lock) {
        // 解锁：显示解锁图标，禁用参数设定控件
        m_lock = false;
    } else {
        // 锁定：显示锁定图标，防止误操作
        m_lock = true;
    }
}
```

#### 5.5.3 警报灯（AlarmLight）

自定义 `QWidget`，四级状态：

| 状态 | 颜色 | 含义 |
|------|------|------|
| 正常 | 绿色 `(24,189,155)` | 运行正常 |
| 注意 | 黄色 `(238,255,102)` | 需关注 |
| 警告 | 橙色 `(211,169,139)` | 参数异常 |
| 紧急 | 红色 `(255,107,107)` | 接收到紧急信号 "e" |

状态切换逻辑：
```
0 (绿) → 1 (黄) → 0 (绿) → ...（定时器 1000ms 轮转，模拟呼吸灯）
收到 "e" → 强制进入 2 (红) → 3 (橙) → 2 (红) → ...（闪烁报警）
```

#### 5.5.4 呼吸动画

使用 `QMovie` 播放 GIF：

```cpp
QMovie *movie = new QMovie(":/images/breathgif.gif");
ui->giflabel->setMovie(movie);
movie->start();
```

---

## 6. QWT 库集成指南

### 6.1 编译安装步骤

1. 下载 qwt-6.2.0：<https://sourceforge.net/projects/qwt/files/qwt/>
2. 解压到 Qt 安装目录（如 `C:\Qt\Qt5.10.0\`）
3. 用 Qt Creator 打开 `qwt-6.2.0/qwt.pro`
4. 打开 `qwtbuild.pri`，注释 `CONFIG += debug_and_release`
5. 构建（Release/Debug，约 10-15 分钟）
6. 复制产物：
   - `.dll` → `Qt安装目录/5.10.0/msvc2015/bin/`
   - `.a` → `Qt安装目录/5.10.0/msvc2015/lib/`
   - `qwt_designer_plugin.dll` → `Qt安装目录/Tools/QtCreator/bin/plugins/designer/`
   - `src/` 下全部文件 → `Qt安装目录/5.10.0/msvc2015/include/qwt/`

### 6.2 项目文件配置（.pro）

```qmake
CONFIG += qwt
DEFINES += QT_DLL QWT_DLL
LIBS += -L"C:/Qt/Qt5.10.0/build-qwt-.../lib" -lqwt
INCLUDEPATH += C:/Qt/Qt5.10.0/5.10.0/msvc2015/include/qwt
```

---

## 7. 项目文件配置（.pro）

```qmake
QT       += core gui serialport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = NICU
TEMPLATE = app

CONFIG += c++11 qwt
DEFINES += QT_DLL QWT_DLL

SOURCES += \
    main.cpp \
    maindialog.cpp \
    ecgtestdialog.cpp \
    heartdata.cpp \
    hemodialysisdialog.cpp \
    myprogressbar.cpp \
    splashprogressbar.cpp \
    roundprogressbar.cpp \
    bloodpressuredialog.cpp \
    plotdata.cpp \
    ventilatordialog.cpp \
    alarmlight.cpp \
    serialtool.cpp \
    serialdialog.cpp

HEADERS += \
    maindialog.h \
    ecgtestdialog.h \
    heartdata.h \
    userdata.h \
    hemodialysisdialog.h \
    myprogressbar.h \
    splashprogressbar.h \
    roundprogressbar.h \
    bloodpressuredialog.h \
    plotdata.h \
    ventilatordialog.h \
    alarmlight.h \
    serialtool.h \
    serialdialog.h

FORMS += \
    maindialog.ui \
    ecgtestdialog.ui \
    hemodialysisdialog.ui \
    bloodpressuredialog.ui \
    ventilatordialog.ui \
    serialdialog.ui

RESOURCES += resource.qrc

LIBS += -L"<qwt-lib-path>" -lqwt
INCLUDEPATH += <qwt-include-path>
```

---

## 8. 实施建议

### 8.1 构建顺序（按依赖）

```
Phase 1: 基础设施
    1. Qt 5.10 + MSVC 2015 环境搭建
    2. QWT 6.2.0 编译集成
    3. VSPD 虚拟串口安装配置

Phase 2: 核心框架
    4. 创建项目 + .pro 配置
    5. UserData 患者数据类
    6. SerialTool 串口工具类
    7. MainDialog 主界面

Phase 3: 功能模块（可并行）
    8. 心电图模块（HeartData + ECGTestDialog）
    9. 血透仪模块（自定义进度条 + 圆形进度条）
    10. 血压仪模块（PlotData + QWT 曲线）
    11. 呼吸机模块（AlarmLight + 锁定 + GIF 动画）

Phase 4: 数据传输
    12. SerialDialog 客户端（模拟数据发送）
    13. 端到端联调测试
```

### 8.2 关键技术决策

| 决策点 | 选择 | 理由 |
|--------|------|------|
| UI 描述方式 | Qt Designer `.ui` 文件 | 可视化设计 + 运行时动态加载，UI/逻辑分离 |
| 数据序列化 | QJsonDocument / QJsonArray | Qt 原生支持，轻量级，适合波形数据 |
| 实时渲染 | QPainter 直接绘制 | 心电图 12 通道数据量大，避免控件开销 |
| 图表渲染 | QWT 库 | 专为技术应用设计的成熟图表库 |
| 串口通信 | QtSerialPort 模块 | Qt 原生抽象，跨平台，信号驱动 |
| 动画表现 | QPropertyAnimation + QMovie | 血透进度用属性动画，呼吸动作用 GIF |
| 样式管理 | QSS 集中样式表 | 皮肤可统一替换，与逻辑完全解耦 |

### 8.3 潜在改进方向

1. **真实设备对接**：替换 VSPD 虚拟串口 → 真实医疗设备协议（HL7 / DICOM）
2. **数据持久化**：SQLite 存储历史监测数据，支持回放
3. **网络化**：TCP/IP 替换串口，支持远程监护
4. **多患者视图**：同时监控多个床位
5. **警报分级与日志**：结构化警报记录 + 声光联动
