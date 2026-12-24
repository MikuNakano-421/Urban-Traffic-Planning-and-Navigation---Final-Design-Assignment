/*
求给定目标下的最短时间，最少费用以及最短距离
*/
#include "floyd.h"
#include "pathprinter.h"

// 求任意两点在给定目标下的最短路径
void floyd(int mode, Metric metric,vector<vector<int>>& dist,vector<vector<PreInfo>>& preInfo){
    int n = getCityNum();

    dist.assign(n,vector<int>(n,INF));
    preInfo.assign(n,vector<PreInfo>(n,PreInfo{-1,TransportMode::ROAD}));

    //初始化：自己到自己为 0
    for(int i = 0; i < n; i++) dist[i][i] = 0;

    //各队顶点之间初始已知路径及距离
    for(int u = 0; u < n; u++){
        for(int v = 0; v < n; v++){
            int w = getWeight(mode,u,v,metric);

            if(w < INF && u != v){
                dist[u][v] = w;
                preInfo[u][v].preVex = u;
                preInfo[u][v].transportMode = static_cast<TransportMode>(mode);
            }
        }
    }

    //Floyd三重循环：从i经k到j的一条最短路径
    for(int k = 0; k < n; k++){
        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                if(dist[i][k] + dist[k][j] < dist[i][j]){
                    dist[i][j] = dist[i][k] + dist[k][j];
                    preInfo[i][j] = preInfo[k][j];
                }
            }
        }
    }
}

// 分别求费用/时间/距离三个方案，并输出
void queryAllFloyd(int start, int end,int mode){
    vector<vector<int>> distCost, distTime, distDist;
    vector<vector<PreInfo>> preCost, preTime, preDist;

    // 同一方式内，分别求三个目标
    floyd(mode, Metric::COST, distCost, preCost);
    floyd(mode, Metric::TIME, distTime, preTime);
    floyd(mode, Metric::DIST, distDist, preDist);

    printAllPlansFloyd(start, end, mode,distCost, preCost,distTime, preTime,distDist, preDist);
    
}