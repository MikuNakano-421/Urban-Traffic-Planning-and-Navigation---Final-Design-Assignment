/*
三方式混搭 Dijkstra、三目标查询
*/


#include "dijkstra.h"
#include "pathprinter.h"
#include "minHeap.h"

void dijkstra(int start, Metric metric, const ModeSelection &selected,
              vector<int> &dist, vector<PreInfo> &preInfo) {
    int n = getCityNum();

    //初始化
    vector<bool> visited(n,false);
    dist.assign(n,INF);
    preInfo.assign(n, PreInfo{-1, TransportMode::ROAD});
    dist[start] = 0;

    heapInit();
    heapPush(start,0);

    while(!heapEmpty()){
        HeapNode cur = heapTop();
        heapPop();

        int u = cur.vertex;
        // 堆中可能有同一个城市的旧记录，距离已过期就跳过
        if(cur.dist != dist[u]) continue;

        //循环三种交通方式,找出在相同方案下数值最小的交通方式
        for (int v = 0; v < n; v++) {
            for (int mode = 0; mode < 3; mode++) {
                if (!selected.isAllowed(mode)) continue;

                int w = getWeight(mode, u, v, metric);
                if (w == INF) continue;

                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    preInfo[v].preVex = u;
                    preInfo[v].transportMode = static_cast<TransportMode>(mode);
                    heapPush(v, dist[v]);
                }
            }
        }
    }
}

void queryAll(int start, int end, const ModeSelection &selected,QueryObjective objective) {
    vector<int> distCost, distTime, distDist;
    vector<PreInfo> preCost, preTime, preDist;

    // 只查用户选择的指标
    if (objective == QueryObjective::COST) {
        dijkstra(start, Metric::COST, selected, distCost, preCost);
        printSelectedPlan(start, end, selected, Metric::COST, distCost, preCost);
        return;
    }
    if (objective == QueryObjective::TIME) {
        dijkstra(start, Metric::TIME, selected, distTime, preTime);
        printSelectedPlan(start, end, selected, Metric::TIME, distTime, preTime);
        return;
    }
    if (objective == QueryObjective::DIST) {
        dijkstra(start, Metric::DIST, selected, distDist, preDist);
        printSelectedPlan(start, end, selected, Metric::DIST, distDist, preDist);
        return;
    }

    // 三种指标对比，按选择的方式混搭
    dijkstra(start, Metric::COST, selected, distCost, preCost);
    dijkstra(start, Metric::TIME, selected, distTime, preTime);
    dijkstra(start, Metric::DIST, selected, distDist, preDist);

    //路径输出模块，输出三个方案
    printAllPlans(start, end, selected,
                  distCost, preCost, distTime, preTime, distDist, preDist);
}