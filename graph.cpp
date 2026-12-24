/*
图存储：三种方式邻接矩阵、添加线路、取边权、打印图
*/

#include "graph.h"

//三维数组存储三种不同的运输方式
EdgeInfo graph[3][MAXN][MAXN];

void addEdge(int mode,int u,int v,int cost,int time,int dist){
    if (mode < 0 || mode >= 3) return;

    if (u < 0 || u >= MAXN || v < 0 || v >= MAXN) return;

    graph[mode][u][v].cost = cost;
    graph[mode][u][v].time = time;
    graph[mode][u][v].dist = dist;
    graph[mode][u][v].exist = true;
    
}

bool removeEdge(int mode, int u, int v) {
    if (!hasEdge(mode, u, v)) return false;
    graph[mode][u][v] = EdgeInfo();
    return true;
}

int getWeight(int mode, int u, int v, Metric metric){

    if (mode < 0 || mode >= 3) return INF;

    if (u < 0 || u >= MAXN || v < 0 || v >= MAXN) return INF;

    //边不存在
    if (!graph[mode][u][v].exist) return INF;

    //按指标返回
    switch (metric) {
        case Metric::COST: return graph[mode][u][v].cost;
        case Metric::TIME: return graph[mode][u][v].time;
        case Metric::DIST: return graph[mode][u][v].dist;
        default:           return INF;
    }
}

void printGraph(){
    int n = getCityNum();
    const char* modeName[3] = {"公路", "铁路", "航空"};

    for(int i = 0; i < 3; i++){
        cout << "===== " << modeName[i] << " =====" << endl;
        bool hasAny = false;

        for (int u = 0; u < n; u++) {
            for (int v = 0; v < n; v++) {
                if (!graph[i][u][v].exist) continue;

                hasAny = true;
                cout << getCityName(u)
                     << " -> "
                     << getCityName(v)
                     << "  费用: " << graph[i][u][v].cost
                     << "  时间: " << graph[i][u][v].time
                     << "  距离: " << graph[i][u][v].dist
                     << endl;
            }
        }

        if (!hasAny) {
            cout << "（无）" << endl;
        }
        cout << endl;
    }
}

bool hasEdge(int mode,int u,int v){
    if (mode < 0 || mode >= 3) return false;

    if (u < 0 || u >= MAXN || v < 0 || v >= MAXN) return false;

    if(graph[mode][u][v].exist) return true;

    return false;
}

EdgeInfo getEdge(int mode,int u,int v){

    return graph[mode][u][v];

}

void clearGraph(){
    for (int mode = 0; mode < 3; mode++) {
        for (int u = 0; u < MAXN; u++) {
            for (int v = 0; v < MAXN; v++) {
                graph[mode][u][v] = EdgeInfo();
            }
        }
    }
}
