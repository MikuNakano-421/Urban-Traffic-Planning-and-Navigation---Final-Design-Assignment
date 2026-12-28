#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>

class QCheckBox;
class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QSpinBox;
class QTableWidget;
class QTextBrowser;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

    // 同时供文件对话框和自动化冒烟测试调用
    bool loadGraphFromFile(const QString &path);
    bool saveGraphToFile(const QString &path);

private slots:
    void onAddCity();
    void onAddEdge();
    void onRemoveSelectedEdges();
    void onLoadFile();
    void onSaveFile();
    void onRunQuery();
    void onCheckConnectivity();
    void onBuildMST();

private:
    void buildMenus();
    void buildUi();
    void refreshAll(const QString &operationMessage = QString());
    void refreshCityTable();
    void refreshEdgeTable();
    void refreshCityCombo(QComboBox *combo, int fallbackIndex);
    void updateStatusBar();
    void setResult(const QString &text, const QString &statusMessage = QString());
    void setInitialResult();

    QString currentFile_;

    // 城市管理
    QLineEdit *cityNameEdit = nullptr;
    QPushButton *addCityBtn = nullptr;
    QTableWidget *cityTable = nullptr;

    // 线路管理
    QComboBox *edgeModeBox = nullptr;
    QComboBox *edgeStartBox = nullptr;
    QComboBox *edgeEndBox = nullptr;
    QSpinBox *costSpin = nullptr;
    QSpinBox *timeSpin = nullptr;
    QSpinBox *distanceSpin = nullptr;
    QPushButton *addEdgeBtn = nullptr;
    QTableWidget *edgeTable = nullptr;
    QPushButton *removeSelectedEdgesBtn = nullptr;

    // 查询与工具
    QComboBox *queryStartBox = nullptr;
    QComboBox *queryEndBox = nullptr;
    QCheckBox *roadCheck = nullptr;
    QCheckBox *railwayCheck = nullptr;
    QCheckBox *airCheck = nullptr;
    QComboBox *objectiveBox = nullptr;
    QComboBox *algorithmBox = nullptr;
    QPushButton *runQueryBtn = nullptr;
    QPushButton *connectivityBtn = nullptr;
    QPushButton *mstBtn = nullptr;

    // 结果与状态
    QTextBrowser *resultBrowser = nullptr;
    QLabel *fileLabel = nullptr;
    QLabel *cityCountLabel = nullptr;
    QLabel *edgeCountLabel = nullptr;
};

#endif // MAINWINDOW_H
