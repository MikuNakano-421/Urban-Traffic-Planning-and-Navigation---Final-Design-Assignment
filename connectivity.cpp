#include "connectivity.h"
#include "graph.h"
#include <queue>

// 深度优先搜索：沿一条线路深入，找不到终点时回到上一层。
static bool dfs(int u, int end, bool visited[], int n) {
    visited[u] = true;
    if (u == end) return true;

    for (int v = 0; v < n; ++v) {
        if (visited[v]) continue;
        for (int mode = 0; mode < 3; ++mode) {
            if (hasEdge(mode, u, v)) {
                if (dfs(v, end, visited, n)) return true;
                // 同一城市只需搜索一次，即使有多种交通方式。
                break;
            }
        }
    }
    return false;
}

bool isReachableDFS(int start, int end) {
    int n = getCityNum();
    if (start < 0 || start >= n || end < 0 || end >= n) return false;

    bool visited[MAXN] = {};
    return dfs(start, end, visited, n);
}

// 广度优先搜索：使用队列逐层访问城市。
bool isReachable(int start, int end) {
    int n = getCityNum();
    if (start < 0 || start >= n || end < 0 || end >= n) return false;

    bool visited[MAXN] = {};
    std::queue<int> pending;
    visited[start] = true;
    pending.push(start);

    while (!pending.empty()) {
        int u = pending.front();
        pending.pop();
        if (u == end) return true;

        for (int v = 0; v < n; ++v) {
            if (visited[v]) continue;
            for (int mode = 0; mode < 3; ++mode) {
                if (hasEdge(mode, u, v)) {
                    visited[v] = true;
                    pending.push(v);
                    break;
                }
            }
        }
    }
    return false;
}
