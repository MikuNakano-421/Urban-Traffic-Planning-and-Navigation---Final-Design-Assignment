#ifndef MST_H
#define MST_H

/*
道路修建：按无向道路求最小生成树（Prim 算法）
道路权值取 u -> v 和 v -> u 两个方向中较小的费用
*/

#include "config.h"
#include "graph.h"
#include "cityMap.h"

// 最小生成树中的一条道路
typedef struct MSTEdge {
    int u;
    int v;
    int cost;
} MSTEdge;

// 求道路最小生成树，结果保存在全局数组 mstEdges 中；
// 道路不连通时返回 false
bool buildRoadMST();
// 输出道路修建结果、总成本或道路不连通报告
void printRoadMST();
// 计算并输出道路修建最小生成树
void queryRoadMST();

#endif