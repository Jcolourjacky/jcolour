#include "chroza_shell.h"

#include "layout_window.h"
#include "calibration_page.h"
#include "page_dashboard.h"
#include "page_history.h"
#include "page_ink_management.h"
#include "page_measurement_devices.h"
#include "page_color_management.h"
#include "icons.h"
#include "../printer_manager.h"
#include "../queue.h"
#include "../translations.h"
#include "../bw_mode_widget.h"
#include "../ab_softproof_view.h"
#include "../g7_wizard.h"
#include "../test_print.h"
#include "../contact_sheet.h"
#include "../step_repeat.h"
#include "../profile_drag_drop.h"
#include "../gamut_advisor_widget.h"

#include <QApplication>
#include <QButtonGroup>
#include <QDialog>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QMenuBar>
#include <QPixmap>
#include <QPushButton>
#include <QRegularExpression>
#include <QSettings>
#include <QSplitter>
#include <QStackedWidget>
#include <QStatusBar>
#include <QTabWidget>
#include <QToolButton>
#include <QVBoxLayout>

#include <functional>

namespace jcolour::ui {

namespace {

// Chroza VI：墨色 #1A1A1A · 浅灰 #F5F5F3 · JColour 洋红 #D6007E（只用于 JColour）
const char* kInk = "#1A1A1A";
const char* kAcc = "#D6007E";

const QString kShellQss = QStringLiteral(
    "#chrozaTop{background:#FFFFFF;border-bottom:1px solid #E4E4E0;}"
    "#chrozaTop QLabel#pname{font-size:20px;color:#1A1A1A;}"
    "#chrozaTop QLabel#by{font-size:13px;font-weight:300;color:#5E5E5B;}"
    "#chrozaTop QPushButton#modTab{border:none;border-bottom:2px solid transparent;background:transparent;"
    "  color:#4A4A48;font-size:14px;padding:18px 13px 16px;}"
    "#chrozaTop QPushButton#modTab:hover{color:#1A1A1A;}"
    "#chrozaTop QPushButton#modTab:checked{color:#1A1A1A;font-weight:500;border-bottom-color:#D6007E;}"
    "#chrozaTop QFrame#langSeg{border:1px solid #D8D8D4;border-radius:17px;background:#FFFFFF;}"
    "#chrozaTop QPushButton#lang{border:none;border-radius:13px;background:transparent;color:#4A4A48;"
    "  font-size:13px;padding:0 11px;min-height:26px;max-height:26px;}"
    "#chrozaTop QPushButton#lang:checked{background:#1A1A1A;color:#FFFFFF;}"
    "#chrozaTop QToolButton#round{border:1px solid #E0E0DC;border-radius:18px;background:#FFFFFF;"
    "  min-width:36px;min-height:36px;}"
    "#ribbon{background:#FFFFFF;border-bottom:1px solid #E4E4E0;}"
    "#ribbon QToolButton{border:none;border-radius:8px;background:transparent;color:#1A1A1A;"
    "  font-size:12px;padding:6px 2px 4px;min-width:48px;}"
    "#ribbon QToolButton:hover{background:#F5F5F3;}"
    "#ribbon QToolButton:pressed{background:#FCE8F3;color:#A8005F;}"
    "#ribbon QLabel#cap{font-size:11px;color:#5E5E5B;}"
    "#ribbon QFrame#sep{background:#EEEEEA;}"
    "#pane{background:#FFFFFF;border-right:1px solid #E4E4E0;}"
    "#pane QLabel#paneHd{font-size:11px;color:#5E5E5B;padding:12px 16px 6px;}"
    "#pane QListWidget{border:none;font-size:13px;}"
    "#pane QListWidget::item{padding:8px 12px;}"
    "#pane QListWidget::item:selected{background:#FCE8F3;color:#1A1A1A;}"
    "#pane QPushButton{border:1px solid #CFCFCB;border-radius:16px;background:#FFFFFF;padding:6px 14px;margin:10px 16px;}"
    "QTabWidget#modTabs::pane{border:none;background:#F5F5F3;}"
    "QTabWidget#modTabs QTabBar::tab{background:transparent;border:none;border-bottom:2px solid transparent;"
    "  padding:10px 12px 8px;color:#4A4A48;font-size:13px;}"
    "QTabWidget#modTabs QTabBar::tab:selected{color:#1A1A1A;border-bottom-color:#D6007E;}"
    "QStatusBar#chrozaFoot{background:#FFFFFF;border-top:1px solid #E4E4E0;color:#5E5E5B;font-size:12px;}"
    "QStatusBar#chrozaFoot QLabel#wm{letter-spacing:3px;font-weight:500;color:#1A1A1A;font-size:11px;padding-right:8px;}");

// 翻译表里菜单项带助记符（"&View"）：去掉单个 &，保留 "&&" 为字面 &。
QString plain(const char* key) {
    QString t = TR(key);
    t.replace(QStringLiteral("&&"), QStringLiteral("\x01"));
    t.remove(QRegularExpression(QStringLiteral("&(?=[^\\s])")));   // 只去掉助记符（& 后紧跟字符）
    t.replace(QStringLiteral("\x01"), QStringLiteral("&"));
    return t;
}
// 按钮 / 页签会把 & 当助记符，字面 & 要写成 &&
QString btnText(const char* key) { return plain(key).replace(QLatin1Char('&'), QStringLiteral("&&")); }

QFrame* vline() {
    auto* f = new QFrame;
    f->setObjectName("sep");
    f->setFixedWidth(1);
    return f;
}

// 原有功能部件（QWidget）以独立窗口打开：包一层对话框，关闭即销毁。
void showTool(QWidget* parent, QWidget* content, const QString& title,
              const QSize& size = QSize(860, 640)) {
    auto* dlg = new QDialog(parent);
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    dlg->setWindowTitle(title);
    dlg->resize(size);
    auto* v = new QVBoxLayout(dlg);
    v->setContentsMargins(12, 12, 12, 12);
    content->setParent(dlg);
    v->addWidget(content);
    dlg->show();
    dlg->raise();
    dlg->activateWindow();
}

}  // namespace

// ---------------------------------------------------------------------------

ChrozaShell::ChrozaShell(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(QStringLiteral("JColour by Chroza"));
    resize(1440, 920);
    setMinimumSize(1180, 760);
    setStyleSheet(kShellQss);

    // 作业编排 = 现有 LayoutWindow，嵌入为子控件；菜单栏交给外壳（macOS 全局菜单）。
    composer_ = new LayoutWindow;
    composer_->setWindowFlags(Qt::Widget);
    if (QMenuBar* mb = composer_->menuBar()) setMenuBar(mb);
    queue_ = composer_->detachQueueWidget();

    auto* central = new QWidget;
    auto* col = new QVBoxLayout(central);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(0);
    col->addWidget(buildTopBar());

    ribbons_ = new QStackedWidget;
    for (int m = 0; m < ModuleCount; ++m) ribbons_->addWidget(buildRibbon(m));
    ribbons_->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    col->addWidget(ribbons_);

    pages_ = new QStackedWidget;
    pages_->addWidget(buildJobCenter());
    pages_->addWidget(composer_);
    pages_->addWidget(buildPrintEnvironments());
    pages_->addWidget(buildProductionCost());
    col->addWidget(pages_, 1);
    setCentralWidget(central);

    buildStatusBar();

    connect(&Translator::instance(), &Translator::languageChanged, this, [this] { retranslate(); });
    QSettings s;
    applyLanguage(s.value(QStringLiteral("ui/language"), 2).toInt());   // 默认繁体
    setModule(s.value(QStringLiteral("ui/module"), JobComposer).toInt());
}

void ChrozaShell::setModule(int m) {
    if (m < 0 || m >= ModuleCount) m = JobComposer;
    pages_->setCurrentIndex(m);
    ribbons_->setCurrentIndex(m);
    for (int i = 0; i < moduleTabs_.size(); ++i) moduleTabs_[i]->setChecked(i == m);
    ribbons_->setFixedHeight(ribbons_->currentWidget()->sizeHint().height());
    QSettings().setValue(QStringLiteral("ui/module"), m);
}

// ---- 顶栏 -------------------------------------------------------------------

QWidget* ChrozaShell::buildTopBar() {
    auto* top = new QWidget;
    top->setObjectName("chrozaTop");
    top->setAttribute(Qt::WA_StyledBackground);
    auto* h = new QHBoxLayout(top);
    h->setContentsMargins(20, 0, 20, 0);
    h->setSpacing(0);

    auto* logo = new QLabel;
    QPixmap bird(QStringLiteral(":/jcolour-bird.png"));
    const qreal dpr = devicePixelRatioF();
    bird = bird.scaledToHeight(int(30 * dpr), Qt::SmoothTransformation);
    bird.setDevicePixelRatio(dpr);
    logo->setPixmap(bird);
    auto* name = new QLabel(QStringLiteral("JColour"));
    name->setObjectName("pname");
    auto* by = new QLabel(QStringLiteral("by Chroza"));
    by->setObjectName("by");
    h->addWidget(logo);
    h->addSpacing(9);
    h->addWidget(name);
    h->addSpacing(8);
    h->addWidget(by);
    h->addSpacing(28);

    static const char* kModules[ModuleCount] = {"JobCenter", "JobComposer", "Print Environments", "Production & Cost"};
    auto* group = new QButtonGroup(this);
    group->setExclusive(true);
    for (int m = 0; m < ModuleCount; ++m) {
        auto* b = new QPushButton;
        b->setObjectName("modTab");
        b->setCheckable(true);
        b->setCursor(Qt::PointingHandCursor);
        tr_(b, kModules[m]);
        group->addButton(b, m);
        moduleTabs_.push_back(b);
        h->addWidget(b);
        connect(b, &QPushButton::clicked, this, [this, m] { setModule(m); });
    }
    h->addStretch(1);

    auto* seg = new QFrame;
    seg->setObjectName("langSeg");
    seg->setFixedHeight(34);
    auto* sl = new QHBoxLayout(seg);
    sl->setContentsMargins(3, 3, 3, 3);
    sl->setSpacing(0);
    auto* lg = new QButtonGroup(this);
    const QPair<int, QString> langs[] = {{1, QStringLiteral("简")}, {2, QStringLiteral("繁")}, {0, QStringLiteral("EN")}};
    for (const auto& [id, label] : langs) {
        auto* b = new QPushButton(label);
        b->setObjectName("lang");
        b->setCheckable(true);
        b->setCursor(Qt::PointingHandCursor);
        b->setProperty("langId", id);
        lg->addButton(b, id);
        langBtns_.push_back(b);
        sl->addWidget(b);
        connect(b, &QPushButton::clicked, this, [this, id] { applyLanguage(id); });
    }
    h->addWidget(seg);
    h->addSpacing(10);

    auto round = [&](ic::Icon icon, const char* key, auto slot) {
        auto* b = new QToolButton;
        b->setObjectName("round");
        b->setIcon(ic::icon(icon, QColor(kInk), 18));
        b->setIconSize({18, 18});
        b->setCursor(Qt::PointingHandCursor);
        b->setProperty("tipKey", QByteArray(key));
        b->setToolTip(plain(key));
        connect(b, &QToolButton::clicked, this, slot);
        h->addWidget(b);
        h->addSpacing(8);
        return b;
    };
    round(ic::Icon::Settings, "Settings", [this] { openSettings(); });
    auto* about = round(ic::Icon::Settings, "About", [this] { composer_->runCommand(QStringLiteral("about")); });
    about->setIcon(QIcon());
    about->setText(QStringLiteral("?"));
    about->setStyleSheet(QStringLiteral("font-size:15px;font-weight:500;color:#1A1A1A;"));
    top->setMinimumHeight(58);
    return top;
}

// ---- 功能区（Ribbon）--------------------------------------------------------

QWidget* ChrozaShell::buildRibbon(int module) {
    struct Btn { ic::Icon icon; const char* key; std::function<void()> run; };
    struct Grp { const char* caption; QVector<Btn> buttons; };
    auto cmd = [this](const char* c) { return [this, c] { composer_->runCommand(QString::fromLatin1(c)); }; };
    QVector<Grp> groups;

    switch (module) {
    case JobCenter:
        groups = {
            {"Queue", {
                {ic::Icon::Printer, "Start", [this] { if (queue_) queue_->startProcessing(); }},
                {ic::Icon::Minus,   "Pause", [this] { if (queue_) queue_->pauseProcessing(); }},
                {ic::Icon::StepRepeat, "Reorder", [this] { if (queue_) queue_->reorderJobs(); }},
            }},
            {"Output", {
                {ic::Icon::ContactSheet, "Job cost", cmd("cost")},
                {ic::Icon::FolderOpen, "Open composer", [this] { setModule(JobComposer); }},
            }},
            {"Devices", {
                {ic::Icon::Settings, "Printer settings…", [this] { openSettings(); }},
            }},
        };
        break;
    case JobComposer:
        groups = {
            {"Image", {
                {ic::Icon::ImagePlus, "Import", cmd("import")},
                {ic::Icon::RotateCw,  "Rotate", cmd("rotate")},
                {ic::Icon::Copy,      "Duplicate", cmd("duplicate")},
                {ic::Icon::Trash,     "Delete", cmd("delete")},
            }},
            {"Layout", {
                {ic::Icon::Grid,        "Nesting", cmd("nest")},
                {ic::Icon::AlignLeftIc, "Align left", cmd("align-left")},
                {ic::Icon::AlignLeftIc, "Align centre", cmd("align-hcenter")},
                {ic::Icon::AlignLeftIc, "Align top", cmd("align-top")},
            }},
            {"Marks", {
                {ic::Icon::CropMarks, "Crop marks", cmd("marks")},
                {ic::Icon::Grid3,     "Grid", cmd("grid")},
                {ic::Icon::RulerIc,   "Rulers", cmd("rulers")},
                {ic::Icon::TilingIc,  "Guides", cmd("guides")},
            }},
            {"Photo", {
                {ic::Icon::Eye,          "B&&W tone", [this] {
                    showTool(this, new BWModeWidget, plain("B&&W tone")); }},
                {ic::Icon::Copy,         "A/B soft proof", [this] {
                    showTool(this, new ABSoftProofView, plain("A/B soft proof"), {1100, 720}); }},
                {ic::Icon::ContactSheet, "Contact sheet", [this] {
                    showTool(this, new ContactSheetDialog, plain("Contact sheet")); }},
                {ic::Icon::StepRepeat,   "Step && repeat", [this] {
                    auto* d = new StepRepeatDialog(this);
                    d->setAttribute(Qt::WA_DeleteOnClose);
                    d->show(); }},
                {ic::Icon::Printer,      "Test print", [this] {
                    auto* d = new TestPrintDialog(this);
                    d->setAttribute(Qt::WA_DeleteOnClose);
                    d->show(); }},
            }},
            {"Output", {
                {ic::Icon::Printer,      "Print layout", cmd("submit")},
                {ic::Icon::ContactSheet, "Job cost", cmd("cost")},
            }},
            {"View", {
                {ic::Icon::FitView, "Fit", cmd("fit")},
                {ic::Icon::ZoomIn,  "Zoom in", cmd("zoomin")},
                {ic::Icon::ZoomOut, "Zoom out", cmd("zoomout")},
                {ic::Icon::Eye,     "Side panel", cmd("panel")},
            }},
        };
        break;
    case PrintEnvironments:
        groups = {
            {"Environment", {
                {ic::Icon::Sliders, "Environment manager", cmd("env")},
            }},
            {"Colour tools", {
                {ic::Icon::Measure,  "Ink limit (TIL)", cmd("til")},
                {ic::Icon::Sliders,  "Linearization", cmd("lin")},
                {ic::Icon::Clock,    "Recalibrate", cmd("recal")},
                {ic::Icon::Eye,      "G7+ RGB", cmd("g7rgb")},
                {ic::Icon::Eye,      "G7 wizard (CMYK)", [this] {
                    showTool(this, new G7Wizard, plain("G7 wizard (CMYK)"), {1000, 720}); }},
                {ic::Icon::AlertTriangle, "Out-of-gamut A/B", cmd("oogab")},
                {ic::Icon::AlertTriangle, "Gamut advisor", [this] {
                    showTool(this, new GamutAdvisorWidget, plain("Gamut advisor"), {560, 480}); }},
            }},
            {"Profiles", {
                {ic::Icon::FolderOpen, "Profile library", [this] {
                    showTool(this, new ProfileLibraryBrowser, plain("Profile library"), {760, 560}); }},
            }},
            {"Spot library", {
                {ic::Icon::Copies, "Spot tuner", cmd("spottuner")},
                {ic::Icon::ContactSheet, "Spot library", cmd("spotlib")},
            }},
            {"Devices", {
                {ic::Icon::Measure, "Measurement devices", [this] { openSettings(); }},
            }},
        };
        break;
    case ProductionCost:
        groups = {
            {"Reports", {
                {ic::Icon::ContactSheet, "Job cost", cmd("cost")},
            }},
            {"Devices", {
                {ic::Icon::Printer, "Printer settings…", [this] { openSettings(); }},
            }},
        };
        break;
    }

    auto* bar = new QWidget;
    bar->setObjectName("ribbon");
    bar->setAttribute(Qt::WA_StyledBackground);
    auto* h = new QHBoxLayout(bar);
    h->setContentsMargins(14, 6, 14, 4);
    h->setSpacing(0);
    for (int gi = 0; gi < groups.size(); ++gi) {
        const Grp& g = groups[gi];
        if (gi > 0) h->addWidget(vline());
        auto* gw = new QWidget;
        auto* gv = new QVBoxLayout(gw);
        gv->setContentsMargins(5, 0, 5, 0);
        gv->setSpacing(2);
        auto* row = new QHBoxLayout;
        row->setSpacing(2);
        for (const Btn& b : g.buttons) {
            auto* tb = new QToolButton;
            tb->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
            tb->setIcon(ic::icon(b.icon, QColor(kInk), 20));
            tb->setIconSize({20, 20});
            tb->setCursor(Qt::PointingHandCursor);
            tr_(tb, b.key);
            auto run = b.run;
            connect(tb, &QToolButton::clicked, this, [run] { run(); });
            row->addWidget(tb);
        }
        gv->addLayout(row);
        auto* cap = new QLabel;
        cap->setObjectName("cap");
        cap->setAlignment(Qt::AlignHCenter);
        tr_(cap, g.caption);
        gv->addWidget(cap);
        h->addWidget(gw);
    }
    h->addStretch(1);
    return bar;
}

// ---- 作业中心 ---------------------------------------------------------------

QWidget* ChrozaShell::buildJobCenter() {
    auto* split = new QSplitter(Qt::Horizontal);
    split->setChildrenCollapsible(false);
    split->setHandleWidth(1);

    auto* pane = new QWidget;
    pane->setObjectName("pane");
    pane->setAttribute(Qt::WA_StyledBackground);
    pane->setMinimumWidth(220);
    pane->setMaximumWidth(320);
    auto* pv = new QVBoxLayout(pane);
    pv->setContentsMargins(0, 0, 0, 0);
    pv->setSpacing(0);
    auto* hd = new QLabel;
    hd->setObjectName("paneHd");
    tr_(hd, "Printers");
    pv->addWidget(hd);
    printers_ = new QListWidget;
    pv->addWidget(printers_, 1);
    auto* setBtn = new QPushButton;
    tr_(setBtn, "Printer settings…");
    connect(setBtn, &QPushButton::clicked, this, [this] { openSettings(); });
    pv->addWidget(setBtn);
    reloadPrinters();

    auto* tabs = new QTabWidget;
    tabs->setObjectName("modTabs");
    tabs->setDocumentMode(true);
    if (queue_) {
        auto* qwrap = new QWidget;
        auto* qv = new QVBoxLayout(qwrap);
        qv->setContentsMargins(16, 16, 16, 16);
        qv->addWidget(queue_);
        tabs->addTab(qwrap, QString());
    } else {
        tabs->addTab(new QWidget, QString());
    }
    trTab_(tabs, 0, "Queue");
    tabs->addTab(new PageHistory, QString());
    trTab_(tabs, 1, "Printed");

    split->addWidget(pane);
    split->addWidget(tabs);
    split->setStretchFactor(1, 1);
    split->setSizes({260, 1100});
    return split;
}

void ChrozaShell::reloadPrinters() {
    if (!printers_) return;
    printers_->clear();
    QSettings s;   // 与 PrinterManagerWidget 同一套存储
    const int n = s.beginReadArray(QStringLiteral("printers"));
    for (int i = 0; i < n; ++i) {
        s.setArrayIndex(i);
        const QString name = s.value(QStringLiteral("name")).toString();
        const QString host = s.value(QStringLiteral("host")).toString();
        const bool    def  = s.value(QStringLiteral("isDefault"), false).toBool();
        auto* it = new QListWidgetItem(ic::icon(ic::Icon::Printer, QColor(def ? kAcc : kInk), 16),
                                       host.isEmpty() ? name : name + QStringLiteral("\n") + host);
        if (def) it->setToolTip(TR("Default printer"));
        printers_->addItem(it);
    }
    s.endArray();
    if (n == 0) {
        auto* it = new QListWidgetItem(TR("No printer configured"));
        it->setFlags(Qt::NoItemFlags);
        printers_->addItem(it);
    }
}

// ---- 打印环境 / 生产与成本 ---------------------------------------------------

QWidget* ChrozaShell::buildPrintEnvironments() {
    auto* tabs = new QTabWidget;
    tabs->setObjectName("modTabs");
    tabs->setDocumentMode(true);
    tabs->addTab(new CalibrationPage, QString());   // 配置库 + 校准流程（建档向导）
    trTab_(tabs, 0, "Calibration");
    tabs->addTab(new PageColorManagement, QString());   // 介质 / ICC / 渲染意图
    trTab_(tabs, 1, "Colour management");
    return tabs;
}

QWidget* ChrozaShell::buildProductionCost() {
    auto* tabs = new QTabWidget;
    tabs->setObjectName("modTabs");
    tabs->setDocumentMode(true);
    tabs->addTab(new PageDashboard, QString());
    trTab_(tabs, 0, "Dashboard");
    tabs->addTab(new PageInkManagement, QString());
    trTab_(tabs, 1, "Ink management");
    return tabs;
}

void ChrozaShell::buildStatusBar() {
    auto* sb = statusBar();
    sb->setObjectName("chrozaFoot");
    sb->setSizeGripEnabled(false);
    sb->addWidget(new QLabel(QStringLiteral("JColour %1").arg(QApplication::applicationVersion())));
    auto* wm = new QLabel(QStringLiteral("CHROZA"));
    wm->setObjectName("wm");
    sb->addPermanentWidget(wm);
}

void ChrozaShell::openSettings() {
    if (!settings_) {
        settings_ = new QDialog(this);
        settings_->resize(920, 640);
        auto* v = new QVBoxLayout(settings_);
        v->setContentsMargins(0, 0, 0, 0);
        auto* tabs = new QTabWidget;
        tabs->setObjectName("modTabs");
        tabs->setDocumentMode(true);
        auto* pm = new PrinterManagerWidget;
        tabs->addTab(pm, QString());
        trTab_(tabs, 0, "Printers");
        tabs->addTab(new PageMeasurementDevices, QString());
        trTab_(tabs, 1, "Measurement devices");
        v->addWidget(tabs);
        connect(settings_, &QDialog::finished, this, [this] { reloadPrinters(); });
        retranslate();
    }
    settings_->setWindowTitle(plain("Settings"));
    settings_->show();
    settings_->raise();
    settings_->activateWindow();
}

// ---- 语言 -------------------------------------------------------------------

void ChrozaShell::applyLanguage(int lang) {
    if (lang < 0 || lang > 2) lang = 2;
    QSettings().setValue(QStringLiteral("ui/language"), lang);
    for (auto* b : langBtns_) b->setChecked(b->property("langId").toInt() == lang);
    const auto l = static_cast<Translator::Language>(lang);
    if (Translator::instance().language() != l) Translator::instance().setLanguage(l);   // 发 languageChanged → retranslate
    else retranslate();
}

void ChrozaShell::tr_(QPushButton* w, const char* key) { trPush_.push_back({w, key}); w->setText(btnText(key)); }
void ChrozaShell::tr_(QToolButton* w, const char* key) { trTool_.push_back({w, key}); w->setText(btnText(key)); }
void ChrozaShell::tr_(QLabel* w, const char* key)      { trLabel_.push_back({w, key}); w->setText(plain(key)); }
void ChrozaShell::trTab_(QTabWidget* t, int i, const char* key) { trTabs_.push_back({t, i, key}); t->setTabText(i, btnText(key)); }

void ChrozaShell::retranslate() {
    for (auto& [w, k] : trPush_)  w->setText(btnText(k));
    for (auto& [w, k] : trTool_)  w->setText(btnText(k));
    for (auto& [w, k] : trLabel_) w->setText(plain(k));
    for (auto& t : trTabs_)       t.tabs->setTabText(t.index, btnText(t.key));
    for (auto* b : findChildren<QToolButton*>(QStringLiteral("round")))
        b->setToolTip(plain(b->property("tipKey").toByteArray().constData()));
    if (settings_) settings_->setWindowTitle(plain("Settings"));
    reloadPrinters();
    if (ribbons_ && ribbons_->currentWidget())
        ribbons_->setFixedHeight(ribbons_->currentWidget()->sizeHint().height());
}

}  // namespace jcolour::ui
