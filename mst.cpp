/*
道路修建：按无向道路求最小生成树（Prim 算法）
道路权值取 u -> v 和 v -> u 两个方向中较小的费用
*/

#include "mst.h"

// 最小生成树结果：最多 n - 1 条道路，n <= MAXN
MSTEdge mstEdges[MAXN];
int mstEdgeCount = 0;
long long mstTotalCost = 0;
bool mstVisited[MAXN];
bool mstConnected = false;

// 取一对城市之间的道路费用：两个方向都存在时取成本较小者
static int getRoadPairCost(int u, int v) {
    if (u == v) return INF;

    int best = INF;
    if (hasEdge(0, u, v)) {
        EdgeInfo e = getEdge(0, u, v);
        if (e.cost < best) best = e.cost;
    }
    if (hasEdge(0, v, u)) {
        EdgeInfo e = getEdge(0, v, u);
        if (e.cost < best) best = e.cost;
    }
    return best;
}

bool buildRoadMST() {
    int n = getCityNum();

    mstEdgeCount = 0;
    mstTotalCost = 0;
    mstConnected = false;
    for (int i = 0; i < MAXN; i++) mstVisited[i] = false;

    // 0 个或 1 个城市时不需要修路
    if (n <= 1) {
        mstConnected = true;
        return true;
    }

    int lowCost[MAXN];
    int parent[MAXN];

    for (int i = 0; i < n; i++) {
        lowCost[i] = INF;
        parent[i] = -1;
    }
    lowCost[0] = 0;

    for (int step = 0; step < n; step++) {
        // 找未加入集合中 lowCost 最小的城市
        int u = -1;
        int best = INF;
        for (int v = 0; v < n; v++) {
            if (!mstVisited[v] && lowCost[v] < best) {
                best = lowCost[v];
                u = v;
            }
        }

        // 剩余城市都无法从已选集合到达，说明道路不连通
        if (u == -1) break;

        mstVisited[u] = true;

        if (parent[u] != -1) {
            mstEdges[mstEdgeCount].u = parent[u];
            mstEdges[mstEdgeCount].v = u;
            mstEdges[mstEdgeCount].cost = lowCost[u];
            mstEdgeCount++;
            mstTotalCost += lowCost[u];
        }

        // 用 u 更新其他未访问城市的连接成本
        for (int v = 0; v < n; v++) {
            if (mstVisited[v]) continue;

            int cost = getRoadPairCost(u, v);
            if (cost < lowCost[v]) {
                lowCost[v] = cost;
                parent[v] = u;
            }
        }
    }

    mstConnected = (mstEdgeCount == n - 1);
    return mstConnected;
}

void printRoadMST() {
    int n = getCityNum();

    cout << "========== 道路修建（最小生成树） ==========" << endl;

    if (n == 0) {
        cout << "当前没有城市，无需修建道路" << endl;
        return;
    }
    if (n == 1) {
        cout << "只有 1 个城市，无需修建道路，总成本: 0" << endl;
        return;
    }

    if (!mstConnected) {
        cout << "道路不连通，无法修建连接所有城市的最小生成树" << endl;
        cout << "未连通城市: ";
        for (int i = 0; i < n; i++) {
            if (!mstVisited[i]) {
                cout << getCityName(i) << " ";
            }
        }
        cout << endl;
        cout << "已连通城市数: " << mstEdgeCount + 1 << " / " << n << endl;
        return;
    }

    for (int i = 0; i < mstEdgeCount; i++) {
        cout << getCityName(mstEdges[i].u)
             << " -- " << getCityName(mstEdges[i].v)
             << "  费用: " << mstEdges[i].cost << endl;
    }
    cout << "共修建 " << mstEdgeCount << " 条道路，总成本: "
         << mstTotalCost << endl;
}

void queryRoadMST() {
    buildRoadMST();
    printRoadMST();
}