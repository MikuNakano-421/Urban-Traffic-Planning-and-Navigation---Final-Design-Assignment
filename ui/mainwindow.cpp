#include "mainwindow.h"

#include <QAbstractItemView>
#include <QAction>
#include <QCheckBox>
#include <QComboBox>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QFontDatabase>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QKeySequence>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMenuBar>
#include <QModelIndex>
#include <QPushButton>
#include <QRegularExpression>
#include <QSet>
#include <QSpinBox>
#include <QSplitter>
#include <QStatusBar>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QTextBrowser>
#include <QToolBar>
#include <QVBoxLayout>
#include <QWidget>

#include <algorithm>
#include <string>
#include <vector>

#include "cityMap.h"
#include "config.h"
#include "corebridge.h"
#include "fileio.h"
#include "graph.h"

namespace {

QString toQStringUtf8(const std::string &text) {
    return QString::fromUtf8(text.data(), static_cast<int>(text.size()));
}

QString transportModeName(int mode) {
    switch (mode) {
        case 0: return QStringLiteral("公路");
        case 1: return QStringLiteral("铁路");
        case 2: return QStringLiteral("航空");
        default: return QStringLiteral("未知");
    }
}

QWidget *createLabeledField(const QString &labelText, QWidget *field, QWidget *parent) {
    QWidget *container = new QWidget(parent);
    QVBoxLayout *layout = new QVBoxLayout(container);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(3);

    QLabel *label = new QLabel(labelText, container);
    field->setParent(container);
    layout->addWidget(label);
    layout->addWidget(field);
    return container;
}

void configureTable(QTableWidget *table) {
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setAlternatingRowColors(true);
    table->setSortingEnabled(false);
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(24);
    table->horizontalHeader()->setHighlightSections(false);
}

} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {
    buildUi();
    buildMenus();
    refreshAll();
    setInitialResult();
    statusBar()->showMessage(QStringLiteral("就绪"), 3000);
}

void MainWindow::buildMenus() {
    QMenu *fileMenu = menuBar()->addMenu(QStringLiteral("文件(&F)"));

    QAction *loadAction = fileMenu->addAction(QStringLiteral("加载路网文件..."));
    loadAction->setShortcut(QKeySequence::Open);
    connect(loadAction, &QAction::triggered, this, &MainWindow::onLoadFile);

    QAction *saveAction = fileMenu->addAction(QStringLiteral("保存路网文件..."));
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainWindow::onSaveFile);

    fileMenu->addSeparator();
    QAction *quitAction = fileMenu->addAction(QStringLiteral("退出"));
    quitAction->setShortcut(QKeySequence::Quit);
    connect(quitAction, &QAction::triggered, this, &QWidget::close);

    QToolBar *toolBar = addToolBar(QStringLiteral("文件"));
    toolBar->setObjectName(QStringLiteral("mainToolBar"));
    toolBar->setMovable(false);
    toolBar->addAction(loadAction);
    toolBar->addAction(saveAction);

    QMenu *queryMenu = menuBar()->addMenu(QStringLiteral("查询(&Q)"));

    QAction *runAction = queryMenu->addAction(QStringLiteral("执行出行查询"));
    runAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+Return")));
    connect(runAction, &QAction::triggered, this, &MainWindow::onRunQuery);

    QAction *connectivityAction = queryMenu->addAction(QStringLiteral("判断城市连通性"));
    connect(connectivityAction, &QAction::triggered, this, &MainWindow::onCheckConnectivity);

    QAction *mstAction = queryMenu->addAction(QStringLiteral("道路修建（最小生成树）"));
    connect(mstAction, &QAction::triggered, this, &MainWindow::onBuildMST);
}

void MainWindow::buildUi() {
    setWindowTitle(QStringLiteral("城市交通规划与导航系统"));
    resize(1320, 820);
    setMinimumSize(1080, 680);

    QWidget *central = new QWidget(this);
    QHBoxLayout *rootLayout = new QHBoxLayout(central);
    rootLayout->setContentsMargins(12, 12, 12, 12);
    rootLayout->setSpacing(12);

    QSplitter *mainSplitter = new QSplitter(Qt::Horizontal, central);
    mainSplitter->setChildrenCollapsible(false);

    // ------------------------------------------------------------------
    // 左侧：城市与线路管理
    // ------------------------------------------------------------------
    QWidget *leftPanel = new QWidget(mainSplitter);
    leftPanel->setMinimumWidth(540);
    QVBoxLayout *leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->setSpacing(10);

    QGroupBox *cityGroup = new QGroupBox(QStringLiteral("城市管理"), leftPanel);
    QVBoxLayout *cityLayout = new QVBoxLayout(cityGroup);
    cityLayout->setSpacing(8);

    QHBoxLayout *cityInputLayout = new QHBoxLayout();
    cityNameEdit = new QLineEdit(cityGroup);
    cityNameEdit->setObjectName(QStringLiteral("cityNameEdit"));
    cityNameEdit->setPlaceholderText(QStringLiteral("输入城市名称（不含空格）"));
    cityNameEdit->setClearButtonEnabled(true);

    addCityBtn = new QPushButton(QStringLiteral("添加城市"), cityGroup);
    addCityBtn->setObjectName(QStringLiteral("addCityBtn"));
    cityInputLayout->addWidget(cityNameEdit, 1);
    cityInputLayout->addWidget(addCityBtn);
    cityLayout->addLayout(cityInputLayout);

    cityTable = new QTableWidget(0, 2, cityGroup);
    cityTable->setObjectName(QStringLiteral("cityTable"));
    cityTable->setHorizontalHeaderLabels(
        {QStringLiteral("编号"), QStringLiteral("城市名")});
    configureTable(cityTable);
    cityTable->setSelectionMode(QAbstractItemView::SingleSelection);
    cityTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    cityTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    cityLayout->addWidget(cityTable, 1);

    leftLayout->addWidget(cityGroup, 2);

    QGroupBox *edgeGroup = new QGroupBox(QStringLiteral("线路管理"), leftPanel);
    QVBoxLayout *edgeLayout = new QVBoxLayout(edgeGroup);
    edgeLayout->setSpacing(8);

    QGridLayout *edgeForm = new QGridLayout();
    edgeForm->setHorizontalSpacing(8);
    edgeForm->setVerticalSpacing(6);

    edgeModeBox = new QComboBox(edgeGroup);
    edgeModeBox->setObjectName(QStringLiteral("edgeModeBox"));
    edgeModeBox->addItem(QStringLiteral("公路"), static_cast<int>(TransportMode::ROAD));
    edgeModeBox->addItem(QStringLiteral("铁路"), static_cast<int>(TransportMode::RAILWAY));
    edgeModeBox->addItem(QStringLiteral("航空"), static_cast<int>(TransportMode::AIR));

    edgeStartBox = new QComboBox(edgeGroup);
    edgeStartBox->setObjectName(QStringLiteral("edgeStartBox"));
    edgeEndBox = new QComboBox(edgeGroup);
    edgeEndBox->setObjectName(QStringLiteral("edgeEndBox"));

    auto createWeightSpin = [edgeGroup](const QString &objectName) {
        QSpinBox *spin = new QSpinBox(edgeGroup);
        spin->setObjectName(objectName);
        spin->setRange(0, 1000000);
        spin->setToolTip(QStringLiteral("取值范围：0 ~ 1000000"));
        return spin;
    };
    costSpin = createWeightSpin(QStringLiteral("costSpin"));
    timeSpin = createWeightSpin(QStringLiteral("timeSpin"));
    distanceSpin = createWeightSpin(QStringLiteral("distanceSpin"));

    edgeForm->addWidget(createLabeledField(QStringLiteral("交通方式"), edgeModeBox, edgeGroup), 0, 0);
    edgeForm->addWidget(createLabeledField(QStringLiteral("起点城市"), edgeStartBox, edgeGroup), 0, 1);
    edgeForm->addWidget(createLabeledField(QStringLiteral("终点城市"), edgeEndBox, edgeGroup), 0, 2);
    edgeForm->addWidget(createLabeledField(QStringLiteral("费用"), costSpin, edgeGroup), 1, 0);
    edgeForm->addWidget(createLabeledField(QStringLiteral("时间"), timeSpin, edgeGroup), 1, 1);
    edgeForm->addWidget(createLabeledField(QStringLiteral("距离"), distanceSpin, edgeGroup), 1, 2);
    edgeForm->setColumnStretch(0, 1);
    edgeForm->setColumnStretch(1, 1);
    edgeForm->setColumnStretch(2, 1);
    edgeLayout->addLayout(edgeForm);

    QHBoxLayout *addEdgeRow = new QHBoxLayout();
    addEdgeRow->addStretch();
    addEdgeBtn = new QPushButton(QStringLiteral("添加 / 更新线路"), edgeGroup);
    addEdgeBtn->setObjectName(QStringLiteral("addEdgeBtn"));
    addEdgeRow->addWidget(addEdgeBtn);
    edgeLayout->addLayout(addEdgeRow);

    edgeTable = new QTableWidget(0, 6, edgeGroup);
    edgeTable->setObjectName(QStringLiteral("edgeTable"));
    edgeTable->setHorizontalHeaderLabels({
        QStringLiteral("方式"),
        QStringLiteral("起点"),
        QStringLiteral("终点"),
        QStringLiteral("费用"),
        QStringLiteral("时间"),
        QStringLiteral("距离")
    });
    configureTable(edgeTable);
    edgeTable->setSelectionMode(QAbstractItemView::ExtendedSelection);
    edgeTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    QHBoxLayout *edgeActionRow = new QHBoxLayout();
    QLabel *edgeHint = new QLabel(QStringLiteral("选中线路表格中的一行或多行后可删除"), edgeGroup);
    edgeHint->setStyleSheet(QStringLiteral("color: #666666;"));
    removeSelectedEdgesBtn = new QPushButton(QStringLiteral("删除选中线路"), edgeGroup);
    removeSelectedEdgesBtn->setObjectName(QStringLiteral("removeSelectedEdgesBtn"));
    edgeActionRow->addWidget(edgeHint, 1);
    edgeActionRow->addWidget(removeSelectedEdgesBtn);
    edgeLayout->addLayout(edgeActionRow);
    edgeLayout->addWidget(edgeTable, 1);

    leftLayout->addWidget(edgeGroup, 5);

    // ------------------------------------------------------------------
    // 右侧：出行查询、连通性/MST 与结果区
    // ------------------------------------------------------------------
    QWidget *rightPanel = new QWidget(mainSplitter);
    rightPanel->setMinimumWidth(500);
    QVBoxLayout *rightLayout = new QVBoxLayout(rightPanel);
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setSpacing(10);

    QGroupBox *queryGroup = new QGroupBox(QStringLiteral("出行查询与工具"), rightPanel);
    QGridLayout *queryLayout = new QGridLayout(queryGroup);
    queryLayout->setHorizontalSpacing(10);
    queryLayout->setVerticalSpacing(8);

    queryStartBox = new QComboBox(queryGroup);
    queryStartBox->setObjectName(QStringLiteral("queryStartBox"));
    queryEndBox = new QComboBox(queryGroup);
    queryEndBox->setObjectName(QStringLiteral("queryEndBox"));

    objectiveBox = new QComboBox(queryGroup);
    objectiveBox->setObjectName(QStringLiteral("objectiveBox"));
    objectiveBox->addItem(QStringLiteral("费用最少"), static_cast<int>(QueryObjective::COST));
    objectiveBox->addItem(QStringLiteral("时间最短"), static_cast<int>(QueryObjective::TIME));
    objectiveBox->addItem(QStringLiteral("距离最短"), static_cast<int>(QueryObjective::DIST));
    objectiveBox->addItem(QStringLiteral("三种方案对比"), static_cast<int>(QueryObjective::ALL));

    algorithmBox = new QComboBox(queryGroup);
    algorithmBox->setObjectName(QStringLiteral("algorithmBox"));
    algorithmBox->addItem(QStringLiteral("Dijkstra（自定义最小堆）"), false);
    algorithmBox->addItem(QStringLiteral("Floyd（多源最短路径）"), true);

    QWidget *modeWidget = new QWidget(queryGroup);
    QHBoxLayout *modeLayout = new QHBoxLayout(modeWidget);
    modeLayout->setContentsMargins(0, 0, 0, 0);
    modeLayout->setSpacing(12);
    roadCheck = new QCheckBox(QStringLiteral("公路"), modeWidget);
    roadCheck->setObjectName(QStringLiteral("roadCheck"));
    railwayCheck = new QCheckBox(QStringLiteral("铁路"), modeWidget);
    railwayCheck->setObjectName(QStringLiteral("railwayCheck"));
    airCheck = new QCheckBox(QStringLiteral("航空"), modeWidget);
    airCheck->setObjectName(QStringLiteral("airCheck"));
    roadCheck->setChecked(true);
    railwayCheck->setChecked(true);
    airCheck->setChecked(true);
    modeLayout->addWidget(roadCheck);
    modeLayout->addWidget(railwayCheck);
    modeLayout->addWidget(airCheck);
    modeLayout->addStretch();

    queryLayout->addWidget(createLabeledField(QStringLiteral("起点城市"), queryStartBox, queryGroup), 0, 0);
    queryLayout->addWidget(createLabeledField(QStringLiteral("终点城市"), queryEndBox, queryGroup), 0, 1);
    queryLayout->addWidget(createLabeledField(QStringLiteral("查询指标"), objectiveBox, queryGroup), 0, 2);
    queryLayout->addWidget(createLabeledField(QStringLiteral("交通方式（可多选）"), modeWidget, queryGroup), 1, 0, 1, 2);
    queryLayout->addWidget(createLabeledField(QStringLiteral("查询算法"), algorithmBox, queryGroup), 1, 2);

    QLabel *helperLabel = new QLabel(
        QStringLiteral("交通方式可自由组合并混搭；连通性沿用全部交通方式的有向可达判断（允许换乘）；MST 按道路费用计算。"),
        queryGroup);
    helperLabel->setWordWrap(true);
    helperLabel->setStyleSheet(QStringLiteral("color: #666666;"));
    queryLayout->addWidget(helperLabel, 2, 0, 1, 3);

    runQueryBtn = new QPushButton(QStringLiteral("执行出行查询"), queryGroup);
    runQueryBtn->setObjectName(QStringLiteral("runQueryBtn"));
    runQueryBtn->setStyleSheet(QStringLiteral("font-weight: 600; padding: 6px 12px;"));
    connectivityBtn = new QPushButton(QStringLiteral("判断连通性"), queryGroup);
    connectivityBtn->setObjectName(QStringLiteral("connectivityBtn"));
    mstBtn = new QPushButton(QStringLiteral("道路修建（MST）"), queryGroup);
    mstBtn->setObjectName(QStringLiteral("mstBtn"));

    QHBoxLayout *toolButtonRow = new QHBoxLayout();
    toolButtonRow->setSpacing(8);
    toolButtonRow->addWidget(runQueryBtn, 1);
    toolButtonRow->addWidget(connectivityBtn);
    toolButtonRow->addWidget(mstBtn);
    queryLayout->addLayout(toolButtonRow, 3, 0, 1, 3);

    queryLayout->setColumnStretch(0, 1);
    queryLayout->setColumnStretch(1, 1);
    queryLayout->setColumnStretch(2, 1);
    rightLayout->addWidget(queryGroup);

    QGroupBox *resultGroup = new QGroupBox(QStringLiteral("结果区"), rightPanel);
    QVBoxLayout *resultLayout = new QVBoxLayout(resultGroup);
    resultBrowser = new QTextBrowser(resultGroup);
    resultBrowser->setObjectName(QStringLiteral("resultBrowser"));
    resultBrowser->setOpenExternalLinks(false);
    resultBrowser->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    resultBrowser->setPlaceholderText(QStringLiteral("查询结果、连通性判断和道路修建结果会显示在这里。"));
    resultLayout->addWidget(resultBrowser, 1);
    rightLayout->addWidget(resultGroup, 1);

    mainSplitter->addWidget(leftPanel);
    mainSplitter->addWidget(rightPanel);
    mainSplitter->setStretchFactor(0, 1);
    mainSplitter->setStretchFactor(1, 1);
    mainSplitter->setSizes({630, 660});
    rootLayout->addWidget(mainSplitter);
    setCentralWidget(central);

    // 状态栏
    fileLabel = new QLabel(QStringLiteral("当前文件：未加载"), this);
    fileLabel->setObjectName(QStringLiteral("fileLabel"));
    fileLabel->setMinimumWidth(220);
    cityCountLabel = new QLabel(QStringLiteral("城市数：0"), this);
    cityCountLabel->setObjectName(QStringLiteral("cityCountLabel"));
    cityCountLabel->setMinimumWidth(86);
    edgeCountLabel = new QLabel(QStringLiteral("线路数：0"), this);
    edgeCountLabel->setObjectName(QStringLiteral("edgeCountLabel"));
    edgeCountLabel->setMinimumWidth(86);
    statusBar()->addPermanentWidget(fileLabel);
    statusBar()->addPermanentWidget(cityCountLabel);
    statusBar()->addPermanentWidget(edgeCountLabel);

    // 信号连接
    connect(addCityBtn, &QPushButton::clicked, this, &MainWindow::onAddCity);
    connect(cityNameEdit, &QLineEdit::returnPressed, this, &MainWindow::onAddCity);
    connect(addEdgeBtn, &QPushButton::clicked, this, &MainWindow::onAddEdge);
    connect(removeSelectedEdgesBtn, &QPushButton::clicked, this, &MainWindow::onRemoveSelectedEdges);
    connect(runQueryBtn, &QPushButton::clicked, this, &MainWindow::onRunQuery);
    connect(connectivityBtn, &QPushButton::clicked, this, &MainWindow::onCheckConnectivity);
    connect(mstBtn, &QPushButton::clicked, this, &MainWindow::onBuildMST);
}

void MainWindow::refreshAll(const QString &operationMessage) {
    refreshCityCombo(edgeStartBox, 0);
    refreshCityCombo(edgeEndBox, 1);
    refreshCityCombo(queryStartBox, 0);
    refreshCityCombo(queryEndBox, 1);
    refreshCityTable();
    refreshEdgeTable();
    updateStatusBar();

    if (!operationMessage.isEmpty()) {
        resultBrowser->setPlainText(operationMessage);
    }
}

void MainWindow::refreshCityCombo(QComboBox *combo, int fallbackIndex) {
    const bool hadSelection = combo->currentIndex() >= 0;
    const int previousCount = combo->count();
    const QString previousText = hadSelection ? combo->currentText() : QString();

    combo->blockSignals(true);
    combo->clear();

    const int n = getCityNum();
    for (int i = 0; i < n; ++i) {
        combo->addItem(toQStringUtf8(getCityName(i)), i);
    }

    int index = -1;
    if (hadSelection && !previousText.isEmpty()) {
        index = combo->findText(previousText);
    }
    // 从 1 个城市增加到 2 个及以上时，终点下拉框默认切到第二个城市
    if (hadSelection && previousCount == 1 && fallbackIndex == 1 && combo->count() >= 2) {
        index = 1;
    }
    if (index < 0 && combo->count() > 0) {
        index = qMin(fallbackIndex, combo->count() - 1);
    }
    combo->setCurrentIndex(index);
    combo->blockSignals(false);
}

void MainWindow::refreshCityTable() {
    const int n = getCityNum();
    cityTable->setUpdatesEnabled(false);
    cityTable->clearContents();
    cityTable->setRowCount(n);

    for (int i = 0; i < n; ++i) {
        QTableWidgetItem *idItem = new QTableWidgetItem(QString::number(i));
        idItem->setData(Qt::UserRole, i);
        idItem->setTextAlignment(Qt::AlignCenter);

        QTableWidgetItem *nameItem = new QTableWidgetItem(toQStringUtf8(getCityName(i)));
        nameItem->setData(Qt::UserRole, i);

        cityTable->setItem(i, 0, idItem);
        cityTable->setItem(i, 1, nameItem);
    }
    cityTable->setUpdatesEnabled(true);
}

void MainWindow::refreshEdgeTable() {
    struct EdgeRow {
        int mode;
        int u;
        int v;
    };

    std::vector<EdgeRow> rows;
    const int n = getCityNum();
    for (int mode = 0; mode < 3; ++mode) {
        for (int u = 0; u < n; ++u) {
            for (int v = 0; v < n; ++v) {
                if (hasEdge(mode, u, v)) {
                    rows.push_back({mode, u, v});
                }
            }
        }
    }

    edgeTable->setUpdatesEnabled(false);
    edgeTable->clearContents();
    edgeTable->setRowCount(static_cast<int>(rows.size()));

    for (int r = 0; r < static_cast<int>(rows.size()); ++r) {
        const EdgeRow &row = rows[static_cast<size_t>(r)];
        const EdgeInfo edge = getEdge(row.mode, row.u, row.v);

        QTableWidgetItem *modeItem = new QTableWidgetItem(transportModeName(row.mode));
        modeItem->setData(Qt::UserRole, row.mode);
        modeItem->setTextAlignment(Qt::AlignCenter);

        QTableWidgetItem *uItem = new QTableWidgetItem(toQStringUtf8(getCityName(row.u)));
        uItem->setData(Qt::UserRole, row.u);
        QTableWidgetItem *vItem = new QTableWidgetItem(toQStringUtf8(getCityName(row.v)));
        vItem->setData(Qt::UserRole, row.v);

        QTableWidgetItem *costItem = new QTableWidgetItem(QString::number(edge.cost));
        costItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        QTableWidgetItem *timeItem = new QTableWidgetItem(QString::number(edge.time));
        timeItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        QTableWidgetItem *distItem = new QTableWidgetItem(QString::number(edge.dist));
        distItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

        edgeTable->setItem(r, 0, modeItem);
        edgeTable->setItem(r, 1, uItem);
        edgeTable->setItem(r, 2, vItem);
        edgeTable->setItem(r, 3, costItem);
        edgeTable->setItem(r, 4, timeItem);
        edgeTable->setItem(r, 5, distItem);
    }
    edgeTable->setUpdatesEnabled(true);
}

void MainWindow::updateStatusBar() {
    const int n = getCityNum();
    const int m = countEdges(n);

    cityCountLabel->setText(QStringLiteral("城市数：%1").arg(n));
    edgeCountLabel->setText(QStringLiteral("线路数：%1").arg(m));

    if (currentFile_.isEmpty()) {
        fileLabel->setText(QStringLiteral("当前文件：未加载"));
        fileLabel->setToolTip(QString());
        setWindowTitle(QStringLiteral("城市交通规划与导航系统"));
    } else {
        const QFileInfo info(currentFile_);
        fileLabel->setText(QStringLiteral("当前文件：%1").arg(info.fileName()));
        fileLabel->setToolTip(QDir::toNativeSeparators(info.absoluteFilePath()));
        setWindowTitle(QStringLiteral("城市交通规划与导航系统 - %1").arg(info.fileName()));
    }
}

void MainWindow::setResult(const QString &text, const QString &statusMessage) {
    resultBrowser->setPlainText(text);
    if (!statusMessage.isEmpty()) {
        statusBar()->showMessage(statusMessage, 6000);
    }
}

void MainWindow::setInitialResult() {
    setResult(QStringLiteral(
        "欢迎使用城市交通规划与导航系统。\n\n"
        "1. 在左侧添加城市和线路，或通过“文件”菜单加载路网文件。\n"
        "2. 在右侧选择起点、终点、交通方式和查询指标，执行 Dijkstra / Floyd 查询。\n"
        "3. 可点击“判断连通性”或“道路修建（MST）”查看对应结果。"));
}

void MainWindow::onAddCity() {
    const QString name = cityNameEdit->text().trimmed();
    if (name.isEmpty()) {
        setResult(QStringLiteral("添加失败：城市名称不能为空。"), QStringLiteral("添加失败：城市名称为空"));
        return;
    }

    const QRegularExpression whitespace(QStringLiteral("\\s"));
    if (name.contains(whitespace)) {
        setResult(QStringLiteral("添加失败：城市名称不能包含空格或制表符（路网文件按空白分隔城市名）。"),
                  QStringLiteral("添加失败：城市名称包含空白字符"));
        return;
    }

    const int before = getCityNum();
    const int id = addCity(name.toUtf8().toStdString());
    if (id == -1) {
        setResult(QStringLiteral("添加失败：城市数量已达上限（最多 %1 个）。").arg(MAXN),
                  QStringLiteral("添加失败：城市数量已达上限"));
        return;
    }

    const bool added = getCityNum() > before;
    if (added) {
        cityNameEdit->clear();
        refreshAll(QStringLiteral("已添加城市：%1（编号 %2）。\n路网已更新，请重新查询。")
                       .arg(name).arg(id));
        statusBar()->showMessage(QStringLiteral("城市添加成功"), 5000);
    } else {
        setResult(QStringLiteral("城市已存在：%1，编号为 %2。").arg(name).arg(id),
                  QStringLiteral("城市已存在"));
    }
}

void MainWindow::onAddEdge() {
    const int n = getCityNum();
    if (n < 2) {
        setResult(QStringLiteral("操作失败：至少需要两个城市才能添加线路。"),
                  QStringLiteral("请先添加至少两个城市"));
        return;
    }

    const int mode = edgeModeBox->currentData().toInt();
    const int u = edgeStartBox->currentData().toInt();
    const int v = edgeEndBox->currentData().toInt();
    if (mode < 0 || mode > 2 || u < 0 || u >= n || v < 0 || v >= n) {
        setResult(QStringLiteral("操作失败：请选择有效的线路交通方式和起终点城市。"),
                  QStringLiteral("线路输入无效"));
        return;
    }
    if (u == v) {
        setResult(QStringLiteral("操作失败：线路起点和终点不能相同。"),
                  QStringLiteral("起点和终点不能相同"));
        return;
    }

    const int cost = costSpin->value();
    const int time = timeSpin->value();
    const int dist = distanceSpin->value();
    const bool existed = hasEdge(mode, u, v);
    addEdge(mode, u, v, cost, time, dist);

    const QString uName = toQStringUtf8(getCityName(u));
    const QString vName = toQStringUtf8(getCityName(v));
    const QString message = QStringLiteral("%1线路：%2 --%3--> %4（费用 %5，时间 %6，距离 %7）。\n路网已更新，请重新查询。")
                                .arg(existed ? QStringLiteral("已更新") : QStringLiteral("已添加"))
                                .arg(uName)
                                .arg(transportModeName(mode))
                                .arg(vName)
                                .arg(cost)
                                .arg(time)
                                .arg(dist);
    refreshAll(message);
    statusBar()->showMessage(existed ? QStringLiteral("线路已更新") : QStringLiteral("线路已添加"), 5000);
}

void MainWindow::onRemoveSelectedEdges() {
    if (getCityNum() == 0) {
        setResult(QStringLiteral("当前没有城市和线路可删除。"), QStringLiteral("当前没有线路"));
        return;
    }

    QSet<int> rowSet;
    const QModelIndexList selectedRows = edgeTable->selectionModel()->selectedRows();
    for (const QModelIndex &index : selectedRows) {
        rowSet.insert(index.row());
    }
    if (rowSet.isEmpty()) {
        const QModelIndexList selectedIndexes = edgeTable->selectionModel()->selectedIndexes();
        for (const QModelIndex &index : selectedIndexes) {
            rowSet.insert(index.row());
        }
    }

    if (rowSet.isEmpty()) {
        setResult(QStringLiteral("删除失败：请先在线路表格中选择至少一行线路。"),
                  QStringLiteral("请先选择要删除的线路"));
        return;
    }

    QList<int> rows = rowSet.values();
    std::sort(rows.begin(), rows.end());

    int removed = 0;
    for (int row : rows) {
        QTableWidgetItem *modeItem = edgeTable->item(row, 0);
        QTableWidgetItem *uItem = edgeTable->item(row, 1);
        QTableWidgetItem *vItem = edgeTable->item(row, 2);
        if (!modeItem || !uItem || !vItem) {
            continue;
        }
        const int mode = modeItem->data(Qt::UserRole).toInt();
        const int u = uItem->data(Qt::UserRole).toInt();
        const int v = vItem->data(Qt::UserRole).toInt();
        if (removeEdge(mode, u, v)) {
            ++removed;
        }
    }

    if (removed == 0) {
        setResult(QStringLiteral("未删除任何线路：所选线路可能已不存在。"),
                  QStringLiteral("未删除线路"));
        return;
    }

    refreshAll(QStringLiteral("已删除 %1 条线路。\n路网已更新，请重新查询。").arg(removed));
    statusBar()->showMessage(QStringLiteral("已删除 %1 条线路").arg(removed), 5000);
}

bool MainWindow::loadGraphFromFile(const QString &path) {
    const QString cleanPath = path.trimmed();
    if (cleanPath.isEmpty()) {
        setResult(QStringLiteral("加载失败：未指定文件路径。"), QStringLiteral("加载失败：路径为空"));
        return false;
    }

    const CoreBridge::OperationResult result = CoreBridge::loadGraphFile(cleanPath);
    if (!result.ok) {
        QString message = QStringLiteral("加载失败：%1").arg(QDir::toNativeSeparators(cleanPath));
        if (!result.output.trimmed().isEmpty()) {
            message += QStringLiteral("\n") + result.output.trimmed();
        }
        setResult(message, QStringLiteral("路网文件加载失败"));
        return false;
    }

    currentFile_ = cleanPath;
    const int n = getCityNum();
    const int m = countEdges(n);
    const QString message = QStringLiteral("已加载路网文件：%1\n城市数：%2，线路数：%3\n\n请选择起点、终点和查询条件后执行查询。")
                                .arg(QDir::toNativeSeparators(cleanPath))
                                .arg(n)
                                .arg(m);
    refreshAll(message);
    statusBar()->showMessage(QStringLiteral("已加载路网文件（%1 个城市，%2 条线路）").arg(n).arg(m), 5000);
    return true;
}

bool MainWindow::saveGraphToFile(const QString &path) {
    const QString cleanPath = path.trimmed();
    if (cleanPath.isEmpty()) {
        setResult(QStringLiteral("保存失败：未指定文件路径。"), QStringLiteral("保存失败：路径为空"));
        return false;
    }

    const CoreBridge::OperationResult result = CoreBridge::saveGraphFile(cleanPath);
    if (!result.ok) {
        QString message = QStringLiteral("保存失败：%1").arg(QDir::toNativeSeparators(cleanPath));
        if (!result.output.trimmed().isEmpty()) {
            message += QStringLiteral("\n") + result.output.trimmed();
        }
        setResult(message, QStringLiteral("路网文件保存失败"));
        return false;
    }

    currentFile_ = cleanPath;
    updateStatusBar();
    const int n = getCityNum();
    const int m = countEdges(n);
    setResult(QStringLiteral("已保存路网文件：%1\n城市数：%2，线路数：%3")
                  .arg(QDir::toNativeSeparators(cleanPath)).arg(n).arg(m),
              QStringLiteral("路网文件保存成功"));
    return true;
}

void MainWindow::onLoadFile() {
    const QString initialDir = currentFile_.isEmpty()
        ? QDir::currentPath()
        : QFileInfo(currentFile_).absolutePath();
    const QString path = QFileDialog::getOpenFileName(
        this,
        QStringLiteral("加载路网文件"),
        initialDir,
        QStringLiteral("路网文本文件 (*.txt);;所有文件 (*)"));
    if (path.isEmpty()) {
        return;
    }
    loadGraphFromFile(path);
}

void MainWindow::onSaveFile() {
    const QString initialPath = currentFile_.isEmpty()
        ? QDir(QDir::currentPath()).filePath(QStringLiteral("road_network.txt"))
        : currentFile_;
    QString path = QFileDialog::getSaveFileName(
        this,
        QStringLiteral("保存路网文件"),
        initialPath,
        QStringLiteral("路网文本文件 (*.txt);;所有文件 (*)"));
    if (path.isEmpty()) {
        return;
    }
    if (QFileInfo(path).suffix().isEmpty()) {
        path += QStringLiteral(".txt");
    }
    saveGraphToFile(path);
}

void MainWindow::onRunQuery() {
    const int n = getCityNum();
    if (n < 2) {
        setResult(QStringLiteral("查询失败：至少需要两个城市才能查询出行方案。"),
                  QStringLiteral("请先添加或加载至少两个城市"));
        return;
    }

    const int start = queryStartBox->currentData().toInt();
    const int end = queryEndBox->currentData().toInt();
    if (start < 0 || start >= n || end < 0 || end >= n) {
        setResult(QStringLiteral("查询失败：请选择有效的起点和终点城市。"),
                  QStringLiteral("起终点无效"));
        return;
    }
    if (start == end) {
        setResult(QStringLiteral("起点和终点相同，费用/时间/距离均为 0。"),
                  QStringLiteral("起点和终点相同"));
        return;
    }

    const ModeSelection selected(roadCheck->isChecked(),
                                 railwayCheck->isChecked(),
                                 airCheck->isChecked());
    if (!selected.hasAny()) {
        setResult(QStringLiteral("查询失败：至少选择一种交通方式。"),
                  QStringLiteral("请至少选择一种交通方式"));
        return;
    }

    const QueryObjective objective =
        static_cast<QueryObjective>(objectiveBox->currentData().toInt());
    const bool useFloyd = algorithmBox->currentData().toBool();

    const QString output = CoreBridge::runQuery(start, end, selected, objective, useFloyd);
    if (output.trimmed().isEmpty()) {
        setResult(QStringLiteral("查询未返回结果，请检查路网数据或查询条件。"),
                  QStringLiteral("查询未返回结果"));
        return;
    }

    setResult(output);
    statusBar()->showMessage(
        QStringLiteral("已执行 %1 查询：%2 -> %3")
            .arg(useFloyd ? QStringLiteral("Floyd") : QStringLiteral("Dijkstra"))
            .arg(toQStringUtf8(getCityName(start)))
            .arg(toQStringUtf8(getCityName(end))),
        6000);
}

void MainWindow::onCheckConnectivity() {
    const int n = getCityNum();
    if (n == 0) {
        setResult(QStringLiteral("连通性判断失败：当前没有城市。"),
                  QStringLiteral("请先添加或加载城市"));
        return;
    }

    const int start = queryStartBox->currentData().toInt();
    const int end = queryEndBox->currentData().toInt();
    if (start < 0 || start >= n || end < 0 || end >= n) {
        setResult(QStringLiteral("连通性判断失败：请选择有效的起点和终点城市。"),
                  QStringLiteral("起终点无效"));
        return;
    }

    const bool reachable = CoreBridge::checkReachable(start, end);
    const QString startName = toQStringUtf8(getCityName(start));
    const QString endName = toQStringUtf8(getCityName(end));
    const QString message = QStringLiteral(
        "========== 连通性判断 ==========\n"
        "起点：%1\n"
        "终点：%2\n"
        "判断方式：全部交通方式，有向可达，允许换乘\n"
        "结果：%3\n")
        .arg(startName)
        .arg(endName)
        .arg(reachable ? QStringLiteral("可达") : QStringLiteral("不可达"));
    setResult(message,
              QStringLiteral("连通性判断：%1 -> %2 %3")
                  .arg(startName)
                  .arg(endName)
                  .arg(reachable ? QStringLiteral("可达") : QStringLiteral("不可达")));
}

void MainWindow::onBuildMST() {
    const CoreBridge::MSTResult result = CoreBridge::runMST();
    if (result.output.trimmed().isEmpty()) {
        setResult(QStringLiteral("道路修建失败：未返回结果。"),
                  QStringLiteral("道路修建未返回结果"));
        return;
    }

    if (result.connected) {
        setResult(result.output,
                  getCityNum() <= 1 ? QStringLiteral("道路修建：无需修路")
                                    : QStringLiteral("道路修建：最小生成树已生成"));
    } else {
        setResult(result.output, QStringLiteral("道路修建：道路不连通，无法生成最小生成树"));
    }
}
