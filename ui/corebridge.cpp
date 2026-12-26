#include "corebridge.h"

#include <iostream>
#include <sstream>
#include <string>

#include "connectivity.h"
#include "dijkstra.h"
#include "fileio.h"
#include "floyd.h"
#include "mst.h"

namespace CoreBridge {

QString captureOutput(const std::function<void()> &action) {
    std::ostringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());
    std::streambuf *oldCerr = std::cerr.rdbuf(buffer.rdbuf());

    try {
        action();
    } catch (...) {
        std::cerr.rdbuf(oldCerr);
        std::cout.rdbuf(oldCout);
        throw;
    }

    std::cerr.rdbuf(oldCerr);
    std::cout.rdbuf(oldCout);

    const std::string text = buffer.str();
    return QString::fromUtf8(text.data(), static_cast<int>(text.size()));
}

QString runQuery(int start, int end,
                 const ModeSelection &selected,
                 QueryObjective objective,
                 bool useFloyd) {
    return captureOutput([&]() {
        if (useFloyd) {
            queryAllFloyd(start, end, selected, objective);
        } else {
            queryAll(start, end, selected, objective);
        }
    });
}

bool checkReachable(int start, int end) {
    return isReachableDFS(start, end);
}

MSTResult runMST() {
    MSTResult result;
    result.connected = buildRoadMST();
    result.output = captureOutput([]() { printRoadMST(); });
    return result;
}

static std::string encodePath(const QString &filename) {
    // 核心模块使用 std::ifstream/ofstream 的窄字符路径；
    // 使用本地 8-bit 编码可兼容 Windows 下的中文路径。
    return filename.toLocal8Bit().toStdString();
}

OperationResult loadGraphFile(const QString &filename) {
    OperationResult result;
    const std::string path = encodePath(filename);
    result.output = captureOutput([&]() { result.ok = loadGraph(path); });
    return result;
}

OperationResult saveGraphFile(const QString &filename) {
    OperationResult result;
    const std::string path = encodePath(filename);
    result.output = captureOutput([&]() { result.ok = saveGraph(path); });
    return result;
}

} // namespace CoreBridge
