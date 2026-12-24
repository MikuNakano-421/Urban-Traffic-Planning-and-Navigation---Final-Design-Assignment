#include "connectivity.h"
#include "graph.h"
#include <queue>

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
