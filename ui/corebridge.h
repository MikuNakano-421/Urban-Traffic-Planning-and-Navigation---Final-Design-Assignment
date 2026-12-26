#ifndef COREBRIDGE_H
#define COREBRIDGE_H

#include <QString>
#include <functional>

#include "config.h"

namespace CoreBridge {

struct OperationResult {
    bool ok = false;
    QString output;
};

struct MSTResult {
    bool connected = false;
    QString output;
};

// 重定向 cout/cerr，把现有核心模块的控制台输出转换为 Qt 字符串
QString captureOutput(const std::function<void()> &action);

// 执行 Dijkstra 或 Floyd 查询
QString runQuery(int start, int end,
                 const ModeSelection &selected,
                 QueryObjective objective,
                 bool useFloyd);

// 复用现有连通性判断（全部交通方式、有向可达、允许换乘）
bool checkReachable(int start, int end);

// 执行道路修建最小生成树，并返回是否连通以及结果文本
MSTResult runMST();

// 加载/保存路网文件；失败时 output 中带核心模块写入 cerr 的错误信息
OperationResult loadGraphFile(const QString &filename);
OperationResult saveGraphFile(const QString &filename);

} // namespace CoreBridge

#endif // COREBRIDGE_H
