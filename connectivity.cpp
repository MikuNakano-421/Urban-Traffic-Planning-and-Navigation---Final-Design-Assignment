#include "connectivity.h"
#include "graph.h"
#include <queue>
#include <algorithm>

enum class VisitState { Unseen, Active, Finished };

// path 保存当前递归路径。只有回到路径中的城市才构成有向环。
static bool searchCycle(int u, VisitState state[], std::vector<int>& path) {
    state[u] = VisitState::Active;
    path.push_back(u);
    for (int v = 0; v < getCityNum(); ++v) {
        if (state[v] == VisitState::Finished) continue;
        if (!hasEdge(0, u, v) && !hasEdge(1, u, v) && !hasEdge(2, u, v)) continue;

        if (state[v] == VisitState::Active) {
            // 去掉进入环路之前的路段，再补上回到起点的最后一段。
            path.erase(path.begin(), std::find(path.begin(), path.end(), v));
            path.push_back(v);
            return true;
        }
        if (searchCycle(v, state, path)) return true;
    }
    path.pop_back();
    state[u] = VisitState::Finished;
    return false;
}

std::vector<int> findTrafficCycle() {
    VisitState state[MAXN] = {};
    std::vector<int> path;
    // 路网可能分成多个互不可达的区域，从每个未访问的城市继续搜索。
    for (int u = 0; u < getCityNum(); ++u) {
        if (state[u] == VisitState::Unseen && searchCycle(u, state, path)) break;
    }
    return path;
}

// DFS 深度优先搜索：沿一条线路深入，找不到终点时回到上一层。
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

// DFS 入口：每次查询使用独立的访问标记，递归时共享该数组。
bool isReachableDFS(int start, int end) {
    int n = getCityNum();
    if (start < 0 || start >= n || end < 0 || end >= n) return false;

    bool visited[MAXN] = {};
    return dfs(start, end, visited, n);
}

// BFS 广度优先搜索：用先进先出的队列，按经过的线路数逐层搜索。
bool isReachableBFS(int start, int end) {
    int n = getCityNum();
    if (start < 0 || start >= n || end < 0 || end >= n) return false;

    bool visited[MAXN] = {};
    std::queue<int> pending;
    // 入队时立即标记，避免多条路径将同一城市重复加入队列。
    visited[start] = true;
    pending.push(start);

    while (!pending.empty()) {
        int u = pending.front();
        pending.pop();
        if (u == end) return true;

        // 检查从 u 出发的有向线路，公路、铁路、航空任一种可达即可入队。
        for (int v = 0; v < n; ++v) {
            if (visited[v]) continue;
            for (int mode = 0; mode < 3; ++mode) {
                if (hasEdge(mode, u, v)) {
                    visited[v] = true;
                    pending.push(v);
                    // 已找到通往 v 的线路，跳过其余交通方式。
                    break;
                }
            }
        }
    }
    return false;
}
