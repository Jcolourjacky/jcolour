#include "translations.h"
#include <QApplication>

namespace jcolour {

Translator::Translator(QObject* parent) : QObject(parent) {
    initTranslations();
}

Translator& Translator::instance() {
    static Translator instance;
    return instance;
}

void Translator::initTranslations() {
    // key -> { English, 简体中文, 繁體中文 }（繁体由简体经 OpenCC s2t 生成）
    translations_ = {
        // File menu
        { "File",          { "&File",          "文件(&F)", "文件(&F)" } },
        { "Open Image…",   { "Open Image…",    "打开图像…", "打開圖像…" } },
        { "Print…",        { "Print…",         "打印…", "打印…" } },
        { "Quit",          { "&Quit",          "退出(&Q)", "退出(&Q)" } },

        // Edit menu
        { "Edit",          { "&Edit",          "编辑(&E)", "編輯(&E)" } },
        { "Undo",          { "Undo",           "撤销", "撤銷" } },
        { "Redo",          { "Redo",           "重做", "重做" } },
        { "Cut",           { "Cut",            "剪切", "剪切" } },
        { "Copy",          { "Copy",           "复制", "複製" } },
        { "Paste",         { "Paste",         "粘贴", "粘貼" } },

        // View menu
        { "View",          { "&View",          "视图(&V)", "視圖(&V)" } },
        { "Toggle Inspector", { "Toggle Inspector", "切换检查器", "切換檢查器" } },
        { "Toggle Sidebar",   { "Toggle Sidebar",   "切换侧边栏", "切換側邊欄" } },

        // Tools menu
        { "Tools",         { "&Tools",         "工具(&T)", "工具(&T)" } },
        { "Measure Target (i1Pro3)…", { "Measure Target (i1Pro3)…", "测量目标 (i1Pro3)…", "測量目標 (i1Pro3)…" } },
        { "Settings…",     { "Settings…",      "设置…", "設置…" } },

        // Help menu
        { "Help",          { "&Help",          "帮助(&H)", "幫助(&H)" } },
        { "About jcolour", { "About jcolour",  "关于 jcolour", "關於 jcolour" } },

        // Inspector tabs
        { "Input",         { "Input",          "输入", "輸入" } },
        { "Color",         { "Color",          "色彩", "色彩" } },
        { "Print",         { "Print",          "打印", "打印" } },
        { "Finishing",     { "Finishing",      "印后加工", "印後加工" } },
        { "System",        { "System",         "色彩校正", "色彩校正" } },

        // Color sub-tabs
        { "Adjust",        { "Adjust",         "调整", "調整" } },
        { "Mgmt",          { "Mgmt",           "管理", "管理" } },
        { "B&W",           { "B&W",            "黑白", "黑白" } },
        { "Curve",         { "Curve",          "曲线", "曲線" } },

        // Inspector labels
        { "Image",               { "Image",               "图像", "圖像" } },
        { "Source profile",      { "Source profile",      "源配置文件", "源配置文件" } },
        { "Channel corrections", { "Channel corrections", "通道校正", "通道校正" } },
        { "Brightness / contrast / saturation", { "Brightness / contrast / saturation", "亮度 / 对比度 / 饱和度", "亮度 / 對比度 / 飽和度" } },
        { "Sharpen / soften",    { "Sharpen / soften",    "锐化 / 柔化", "銳化 / 柔化" } },
        { "Output ICC profile",  { "Output ICC profile",  "输出 ICC 配置文件", "輸出 ICC 配置文件" } },
        { "Rendering intent",   { "Rendering intent",    "渲染意图", "渲染意圖" } },
        { "Soft proofing",       { "Soft proofing",       "软打样", "軟打樣" } },
        { "Paper",               { "Paper",               "纸张", "紙張" } },
        { "Margins",             { "Margins",             "边距", "邊距" } },
        { "Position",            { "Position",            "位置", "位置" } },
        { "Printer",             { "Printer",             "打印机", "打印機" } },
        { "Edition",             { "Edition",             "版本", "版本" } },
        { "Contact sheet",       { "Contact sheet",       "联系单", "聯繫單" } },
        { "Calibration",         { "Calibration",         "校准", "校準" } },
        { "Inks",                { "Inks",                "墨水", "墨水" } },
        { "Profiles",            { "Profiles",            "配置文件", "配置文件" } },
        { "Subscription",       { "Subscription",       "订阅", "訂閱" } },
        { "Reset",              { "Reset",              "重置", "重置" } },

        // Settings dialog
        { "Settings",            { "Settings",            "设置", "設置" } },
        { "Language",            { "Language",            "语言", "語言" } },
        { "English",             { "English",             "English", "English" } },
        { "简体中文",            { "Simplified Chinese",  "简体中文", "簡體中文" } },
        { "Apply",               { "Apply",              "应用", "應用" } },
        { "Cancel",              { "Cancel",             "取消", "取消" } },
        { "OK",                  { "OK",                 "确定", "確定" } },

        // Toolbar
        { "Open",                { "Open",                "打开", "打開" } },
        { "Add",                 { "Add",                 "添加", "添加" } },
        { "Print",               { "Print",               "打印", "打印" } },
        { "Hold",                { "Hold",                "暂停", "暫停" } },
        { "Cancel",              { "Cancel",              "取消", "取消" } },
        { "Approve",             { "Approve",             "批准", "批准" } },
        { "Reject",              { "Reject",              "拒绝", "拒絕" } },
        { "Job Explorer",        { "Job Explorer",        "作业浏览器", "作業瀏覽器" } },
        { "System Manager",      { "System Manager",      "流程设定", "流程設定" } },

        // Status bar
        { "Total",               { "Total",               "总计", "總計" } },
        { "Held",                { "Held",                "暂停", "暫停" } },
        { "Printing",            { "Printing",            "打印中", "打印中" } },
        { "Printer",             { "Printer",             "打印机", "打印機" } },
        { "Connected",           { "Connected",           "已连接", "已連接" } },
        { "Disconnected",        { "Disconnected",        "已断开", "已斷開" } },
        { "Warning",             { "Warning",             "警告", "警告" } },

        // Workflow sidebar
        { "Group by",            { "Group by",            "分组依据", "分組依據" } },
        { "All Jobs",             { "All Jobs",             "所有作业", "所有作業" } },

        // Messages
        { "No Job Selected",      { "No Job Selected",      "未选择作业", "未選擇作業" } },
        { "Select a job in the table below before printing.", { "请先在下方表格中选择一个作业后再打印。", } },
        { "Image loaded:",        { "Image loaded:",        "图像已加载：", "圖像已加載：" } },
        { "Sent to",              { "Sent to",              "已发送至", "已發送至" } },
        { "Waiting for i1Pro3…", { "Waiting for i1Pro3…", "正在等待 i1Pro3…", "正在等待 i1Pro3…" } },

        // Input tab options
        { "Embedded (auto)",      { "Embedded (auto)",      "嵌入（自动）", "嵌入（自動）" } },
        { "sRGB IEC61966-2.1",    { "sRGB IEC61966-2.1",    "sRGB IEC61966-2.1", "sRGB IEC61966-2.1" } },
        { "Adobe RGB (1998)",      { "Adobe RGB (1998)",      "Adobe RGB (1998)", "Adobe RGB (1998)" } },
        { "ProPhoto RGB",         { "ProPhoto RGB",         "ProPhoto RGB", "ProPhoto RGB" } },
        { "Display P3",           { "Display P3",           "Display P3", "Display P3" } },

        // Rendering intents
        { "Perceptual",               { "Perceptual",               "可感知", "可感知" } },
        { "Relative Colorimetric",    { "Relative Colorimetric",     "相对比色", "相對比色" } },
        { "Saturation",               { "Saturation",               "饱和度", "飽和度" } },
        { "Absolute Colorimetric",    { "Absolute Colorimetric",    "绝对比色", "絕對比色" } },

        // Paper sizes
        { "A4",                 { "A4",                 "A4", "A4" } },
        { "A3",                 { "A3",                 "A3", "A3" } },
        { "A3+",                { "A3+",                "A3+", "A3+" } },
        { "A2",                 { "A2",                 "A2", "A2" } },
        { "17×22",              { "17×22",              "17×22", "17×22" } },
        { "24×36",              { "24×36",              "24×36", "24×36" } },
        { "Custom",             { "Custom",             "自定义", "自定義" } },

        // Margin labels
        { "Top",                { "Top",                "上", "上" } },
        { "Right",              { "Right",              "右", "右" } },
        { "Bottom",             { "Bottom",             "下", "下" } },
        { "Left",               { "Left",               "左", "左" } },
        { "X",                  { "X",                  "X", "X" } },
        { "Y",                  { "Y",                  "Y", "Y" } },
        { "Rot",                { "Rot",                "旋转", "旋轉" } },
        { "W",                  { "W",                  "宽", "寬" } },
        { "H",                  { "H",                  "高", "高" } },
        { "Copies",             { "Copies",             "份数", "份數" } },

        // Buttons
        { "Nesting…",           { "Nesting…",           "嵌套…", "嵌套…" } },
        { "Test print…",        { "Test print…",        "试印…", "試印…" } },
        { "Open edition manager…", { "Open edition manager…", "打开版本管理器…", "打開版本管理器…" } },
        { "Generate contact sheet…", { "Generate contact sheet…", "生成联系单…", "生成聯繫單…" } },
        { "G7 calibration wizard…", { "G7 calibration wizard…", "G7 校准向导…", "G7 校準嚮導…" } },
        { "Monitor calibration check…", { "Monitor calibration check…", "显示器校准检查…", "顯示器校準檢查…" } },
        { "Manage ink cartridges…", { "Manage ink cartridges…", "管理墨盒…", "管理墨盒…" } },
        { "Open profile library…", { "Open profile library…", "打开配置文件库…", "打開配置文件庫…" } },
        { "Manage subscription…", { "Manage subscription…", "管理订阅…", "管理訂閱…" } },
        { "Browse…",            { "Browse…",            "浏览…", "瀏覽…" } },
        { "Black Point Compensation", { "Black Point Compensation", "黑点补偿", "黑點補償" } },

        // Status
        { "Free trial · 14 days remaining", { "Free trial · 14 days remaining", "免费试用 · 剩余 14 天", "免費試用 · 剩餘 14 天" } },
        { "no image loaded",          { "(no image loaded)",         "（未加载图像）", "（未加載圖像）" } },

        // Device Center
        { "Device Center",           { "Device Center",              "设备中心", "設備中心" } },
        { "Devices",                 { "Devices",                    "设备", "設備" } },
        { "Add",                     { "Add",                        "添加", "添加" } },
        { "Discover",                { "Discover",                   "发现", "發現" } },
        { "Ready",                   { "Ready",                      "就绪", "就緒" } },
        { "Offline",                 { "Offline",                    "离线", "離線" } },
        { "Printing",                { "Printing",                   "打印中", "打印中" } },
        { "Warning",                 { "Warning",                   "警告", "警告" } },
        { "IP",                      { "IP",                         "IP地址", "IP地址" } },
        { "Connection",              { "Connection",                 "连接", "連接" } },
        { "TCP/IP",                  { "TCP/IP",                    "TCP/IP", "TCP/IP" } },
        { "USB",                     { "USB",                        "USB", "USB" } },
        { "Ink Mode",                { "Ink Mode",                   "墨水模式", "墨水模式" } },
        { "Photo Black",             { "Photo Black",               "照片黑", "照片黑" } },
        { "Matte Black",             { "Matte Black",               "哑光黑", "啞光黑" } },
        { "Resolution",              { "Resolution",                 "分辨率", "分辨率" } },
        { "dpi",                     { "dpi",                        "dpi", "dpi" } },
        { "Ink Levels",              { "Ink Levels",                 "墨水余量", "墨水餘量" } },
        { "Workflow",                { "Workflow",                   "工作流程", "工作流程" } },
        { "B&W Multi-Channel",       { "B&W Multi-Channel",         "黑白多通道", "黑白多通道" } },
        { "B&W Single Black",        { "B&W Single Black",          "黑白单黑", "黑白單黑" } },
        { "Color Photo",             { "Color Photo",                "彩色照片", "彩色照片" } },
        { "Ink Curves",              { "Ink Curves",                 "墨水曲线", "墨水曲線" } },
        { "Input",                   { "Input",                       "输入", "輸入" } },
        { "Output",                  { "Output",                     "输出", "輸出" } },
        { "Brightness",              { "Brightness",                 "亮度", "亮度" } },
        { "Reset",                   { "Reset",                       "重置", "重置" } },
        { "Test Print",              { "Test Print",                  "试印", "試印" } },
        // ChrozaShell（Chroza VI 外壳）
        { "JobCenter", { "JobCenter", "作业中心", "作業中心" } },
        { "JobComposer", { "JobComposer", "作业编排", "作業編排" } },
        { "Print Environments", { "Print Environments", "打印环境", "打印環境" } },
        { "Production & Cost", { "Production & Cost", "生产与成本", "生產與成本" } },
        { "Interface language", { "Interface language", "界面语言", "界面語言" } },
        { "Queue", { "Queue", "队列", "隊列" } },
        { "Printed", { "Printed", "已打印", "已打印" } },
        { "Printers", { "Printers", "打印机", "打印機" } },
        { "Default printer", { "Default printer", "默认打印机", "默認打印機" } },
        { "No printer configured", { "No printer configured", "尚未设置打印机", "尚未設置打印機" } },
        { "Printer settings…", { "Printer settings…", "打印机设置…", "打印機設置…" } },
        { "Start", { "Start", "开始处理", "開始處理" } },
        { "Pause", { "Pause", "暂停", "暫停" } },
        { "Reorder", { "Reorder", "按黑墨重排", "按黑墨重排" } },
        { "Job cost", { "Job cost", "作业核算", "作業覈算" } },
        { "Open composer", { "Open composer", "打开作业编排", "打開作業編排" } },
        { "Import", { "Import", "导入图像", "導入圖像" } },
        { "Rotate", { "Rotate", "旋转", "旋轉" } },
        { "Duplicate", { "Duplicate", "复制", "複製" } },
        { "Delete", { "Delete", "删除", "刪除" } },
        { "Nesting", { "Nesting", "自动排版", "自動排版" } },
        { "Align left", { "Align left", "左对齐", "左對齊" } },
        { "Align centre", { "Align centre", "居中对齐", "居中對齊" } },
        { "Align top", { "Align top", "顶对齐", "頂對齊" } },
        { "Crop marks", { "Crop marks", "裁切标记", "裁切標記" } },
        { "Grid", { "Grid", "网格", "網格" } },
        { "Rulers", { "Rulers", "标尺", "標尺" } },
        { "Guides", { "Guides", "参考线", "參考線" } },
        { "Print layout", { "Print layout", "打印整版", "打印整版" } },
        { "Fit", { "Fit", "适合窗口", "適合窗口" } },
        { "Zoom in", { "Zoom in", "放大", "放大" } },
        { "Zoom out", { "Zoom out", "缩小", "縮小" } },
        { "Side panel", { "Side panel", "右侧面板", "右側面板" } },
        { "Environment manager", { "Environment manager", "打印环境管理器", "打印環境管理器" } },
        { "Ink limit (TIL)", { "Ink limit (TIL)", "墨量上限 TIL", "墨量上限 TIL" } },
        { "Linearization", { "Linearization", "线性化", "線性化" } },
        { "Recalibrate", { "Recalibrate", "再校准", "再校準" } },
        { "G7+ RGB", { "G7+ RGB", "G7+ RGB 校正", "G7+ RGB 校正" } },
        { "Spot tuner", { "Spot tuner", "专色调校", "專色調校" } },
        { "Spot library", { "Spot library", "专色库", "專色庫" } },
        { "Out-of-gamut A/B", { "Out-of-gamut A/B", "色域外 A/B 对比", "色域外 A/B 對比" } },
        { "Measurement devices", { "Measurement devices", "测量设备", "測量設備" } },
        { "Ink management", { "Ink management", "墨水管理", "墨水管理" } },
        { "Layout", { "Layout", "排版", "排版" } },
        { "Marks", { "Marks", "标记", "標記" } },
        { "Environment", { "Environment", "打印环境", "打印環境" } },
        { "Colour tools", { "Colour tools", "色彩工具", "色彩工具" } },
        { "Reports", { "Reports", "报表", "報表" } },
        { "About", { "About", "关于", "關於" } },
        { "Dashboard", { "Dashboard", "仪表板", "儀表板" } },
        { "Job history", { "Job history", "作业记录", "作業記錄" } },
        { "繁體中文", { "繁體中文", "繁體中文", "繁體中文" } },
        // ChrozaShell：接入原有全部功能（2026-12）
        { "Photo", { "Photo", "照片工作流", "照片工作流" } },
        { "B&&W tone", { "B&&W tone", "黑白色调", "黑白色調" } },
        { "A/B soft proof", { "A/B proof", "软打样", "軟打樣" } },
        { "Contact sheet", { "Contact sheet", "联系表", "聯繫表" } },
        { "Step && repeat", { "Step && repeat", "多重复制", "多重複製" } },
        { "Test print", { "Test print", "测试打印", "測試打印" } },
        { "G7 wizard (CMYK)", { "G7 wizard", "G7 向导", "G7 嚮導" } },
        { "Profile library", { "Profile library", "Profile 库", "Profile 庫" } },
        { "Colour management", { "Colour management", "色彩管理", "色彩管理" } },
        { "Calibration", { "Calibration", "建档校准", "建檔校準" } },
        { "Gamut advisor", { "Gamut advisor", "色域建议", "色域建議" } },
        { "Paper feed (metre rule)", { "Paper feed (metre rule)", "米尺走纸校正", "米尺走紙校正" } },
        { "Check linearity", { "Check linearity", "检查线性", "檢查線性" } },
        { "Profiles", { "Profiles", "特性文件", "特性文件" } },
    };
}

QString Translator::translate(const char* key) const {
    QString k(key);
    if (translations_.contains(k)) {
        const QStringList& v = translations_[k];
        int idx = currentLang_ == Language::English ? 0 : currentLang_ == Language::Chinese ? 1 : 2;
        if (idx == 2 && v.size() < 3) idx = 1;   // 没有繁体时退回简体
        if (idx < v.size()) return v[idx];
    }
    return key;
}

void Translator::setLanguage(Language lang) {
    if (currentLang_ != lang) {
        currentLang_ = lang;
        emit languageChanged();
    }
}

} // namespace jcolour