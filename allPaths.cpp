#include "allPaths.h"
#include "graph.h"
#include <algorithm>

// u 为当前城市，onPath 只标记本条路线上的城市，current 保存已走的各段。
static void dfsAllPaths(int u, int end, const ModeSelection& selected,
                        bool onPath[], Route& current, std::vector<Route>& routes) {
    if (u == end) {
        routes.push_back(current);
        return;
    }

    onPath[u] = true;
    for (int v = 0; v < getCityNum(); ++v) {
        if (onPath[v]) continue;
        for (int mode = 0; mode < 3; ++mode) {
            if (!selected.isAllowed(mode) || !hasEdge(mode, u, v)) continue;
            EdgeInfo edge = getEdge(mode, u, v);
            current.steps.push_back({v, {u, static_cast<TransportMode>(mode)}});
            current.cost += edge.cost;
            current.time += edge.time;
            current.dist += edge.dist;

            dfsAllPaths(v, end, selected, onPath, current, routes);

            // 回溯时撤销本段，继续尝试同一对城市的其他交通方式。
            current.steps.pop_back();
            current.cost -= edge.cost;
            current.time -= edge.time;
            current.dist -= edge.dist;
        }
    }
    onPath[u] = false;
}

std::vector<Route> findAllPaths(int start, int end, const ModeSelection& selected,
                                Metric metric) {
    int n = getCityNum();
    if (start < 0 || start >= n || end < 0 || end >= n) return {};

    bool onPath[MAXN] = {};
    Route current;
    std::vector<Route> routes;
    dfsAllPaths(start, end, selected, onPath, current, routes);

    // 只比较用户指定的指标，同值时保留 DFS 的发现顺序。
    std::stable_sort(routes.begin(), routes.end(), [metric](const Route& a, const Route& b) {
        if (metric == Metric::COST) return a.cost < b.cost;
        if (metric == Metric::TIME) return a.time < b.time;
        return a.dist < b.dist;
    });
    return routes;
}
