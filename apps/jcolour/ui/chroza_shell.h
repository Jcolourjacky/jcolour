#pragma once

// ChrozaShell — JColour 的主窗口外壳（Chroza VI · 设计稿 “JColour & GColour 介面設計”）。
//
// 顶栏：JColour 啄木鸟标志 + 四个模块页签 + 界面语言（简 / 繁 / EN）+ 设置 / 关于。
// 功能区（Ribbon，ErgoSoft 式）：每个模块一排分组按钮，按钮直接调用现有实现。
// 模块：
//   0 作业中心 JobCenter      — 打印机列表 + 真实 RIP 队列（PrintQueueWidget）+ 作业记录
//   1 作业编排 JobComposer    — 现有 LayoutWindow（拼版画布、属性栏、预检、队列监控条）
//   2 打印环境 Print Envs     — 现有 CalibrationPage（配置库 + 校准流程）及各校准工具
//   3 生产与成本               — 仪表板 + 墨水管理 + 作业核算
// 原来的 LayoutWindow 仍可单独运行（JCOLOUR_LAYOUT=1），经典界面仍是 JCOLOUR_CLASSIC=1。

#include <QMainWindow>
#include <QVector>
#include <QPair>

class QStackedWidget;
class QPushButton;
class QLabel;
class QListWidget;
class QTabWidget;
class QToolButton;
class QDialog;
class PrintQueueWidget;

namespace jcolour::ui {

class LayoutWindow;

class ChrozaShell : public QMainWindow {
    Q_OBJECT
public:
    enum Module { JobCenter = 0, JobComposer, PrintEnvironments, ProductionCost, ModuleCount };

    explicit ChrozaShell(QWidget* parent = nullptr);

    void setModule(int m);
    LayoutWindow* composer() const { return composer_; }

private:
    QWidget* buildTopBar();
    QWidget* buildRibbon(int module);
    QWidget* buildJobCenter();
    QWidget* buildPrintEnvironments();
    QWidget* buildProductionCost();
    void     buildStatusBar();
    void     reloadPrinters();
    void     openSettings();
    void     retranslate();
    void     applyLanguage(int lang);

    // 记下需要随语言切换的文字：控件 + 翻译键
    void tr_(QPushButton* w, const char* key);
    void tr_(QToolButton* w, const char* key);
    void tr_(QLabel* w, const char* key);
    void trTab_(QTabWidget* t, int index, const char* key);

    LayoutWindow*      composer_   = nullptr;
    PrintQueueWidget*  queue_      = nullptr;
    QStackedWidget*    pages_      = nullptr;
    QStackedWidget*    ribbons_    = nullptr;
    QVector<QPushButton*> moduleTabs_;
    QVector<QPushButton*> langBtns_;
    QListWidget*       printers_   = nullptr;
    QDialog*           settings_   = nullptr;

    QVector<QPair<QPushButton*, const char*>> trPush_;
    QVector<QPair<QToolButton*, const char*>> trTool_;
    QVector<QPair<QLabel*, const char*>>      trLabel_;
    struct TabKey { QTabWidget* tabs; int index; const char* key; };
    QVector<TabKey> trTabs_;
};

}  // namespace jcolour::ui
