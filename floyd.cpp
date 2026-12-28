/*
求给定目标下的最短时间，最少费用以及最短距离
*/
#include "floyd.h"
#include "pathprinter.h"

// 求任意两点在给定目标下的最短路径
void floyd(const ModeSelection &selected, Metric metric,
           vector<vector<int>>& dist, vector<vector<PreInfo>>& preInfo){
    int n = getCityNum();

    dist.assign(n,vector<int>(n,INF));
    preInfo.assign(n,vector<PreInfo>(n,PreInfo{-1,TransportMode::ROAD}));

    //初始化：自己到自己为 0
    for(int i = 0; i < n; i++) dist[i][i] = 0;

    //各队顶点之间初始已知路径及距离
    for(int u = 0; u < n; u++){
        for(int v = 0; v < n; v++){
            if(u == v) continue;

            int bestWeight = INF;
            int bestMode = -1;

            for(int mode = 0; mode < 3; mode++){
                if(!selected.isAllowed(mode)) continue;

                int w = getWeight(mode,u,v,metric);
                if(w < bestWeight){
                    bestWeight = w;
                    bestMode = mode;
                }
            }

            if(bestMode != -1 && bestWeight < INF){
                dist[u][v] = bestWeight;
                preInfo[u][v].preVex = u;
                preInfo[u][v].transportMode = static_cast<TransportMode>(bestMode);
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

// 按用户选择的指标和交通方式求方案，并输出
void queryAllFloyd(int start, int end, const ModeSelection &selected,
                   QueryObjective objective){
    vector<vector<int>> distCost, distTime, distDist;
    vector<vector<PreInfo>> preCost, preTime, preDist;

    // 只查用户选择的指标
    if(objective == QueryObjective::COST){
        floyd(selected, Metric::COST, distCost, preCost);
        printSelectedPlanFloyd(start, end, selected, Metric::COST, distCost, preCost);
        return;
    }
    if(objective == QueryObjective::TIME){
        floyd(selected, Metric::TIME, distTime, preTime);
        printSelectedPlanFloyd(start, end, selected, Metric::TIME, distTime, preTime);
        return;
    }
    if(objective == QueryObjective::DIST){
        floyd(selected, Metric::DIST, distDist, preDist);
        printSelectedPlanFloyd(start, end, selected, Metric::DIST, distDist, preDist);
        return;
    }

    // 三种指标对比
    floyd(selected, Metric::COST, distCost, preCost);
    floyd(selected, Metric::TIME, distTime, preTime);
    floyd(selected, Metric::DIST, distDist, preDist);

    printAllPlansFloyd(start, end, selected,
                       distCost, preCost, distTime, preTime, distDist, preDist);
}