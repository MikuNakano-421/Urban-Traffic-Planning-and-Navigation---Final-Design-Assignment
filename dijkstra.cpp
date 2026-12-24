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

    for(int i = 0; i < n; i++){
        //找未访问中 dist 最小的城市 u
        int u = -1;
        int min = INF;
        for(int w = 0; w < n; w++){
            if( !visited[w] && dist[w] < min){
                u = w;
                min = dist[w];
            }
        } 
        
        if(u == -1 || dist[u] == INF) break;

        visited[u] = true;

        //循环三种交通方式,找出在相同方案下数值最小的交通方式
        for(int v = 0; v < n; v++){
            for(int mode = 0; mode < 3; mode++){
                int w = getWeight(mode,u,v,metric);
                
                if(!visited[v] && (dist[u] + w) < dist[v]){
                    dist[v] = dist[u] + w;
                    preInfo[v].preVex = u;
                    preInfo[v].transportMode = static_cast<TransportMode>(mode);
                }
            }
        }
    } 
}

void queryAll(int start, int end, const ModeSelection &selected) {
    vector<int> distCost, distTime, distDist;
    vector<PreInfo> preCost, preTime, preDist;

    //费用最少，按选择的方式混搭
    dijkstra(start, Metric::COST, selected, distCost, preCost);

    //时间最短，按选择的方式混搭
    dijkstra(start, Metric::TIME, selected, distTime, preTime);

    //距离最短，按选择的方式混搭
    dijkstra(start, Metric::DIST, selected, distDist, preDist);

    //路径输出模块，输出三个方案
    printAllPlans(start, end, distCost, preCost, distTime, preTime, distDist, preDist);
}