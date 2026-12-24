#ifndef DIJKSTRA_H
#define DIJKSTRA_H

/*
三方式混搭 Dijkstra、三目标查询
*/


#include "config.h"
#include "graph.h"
#include "cityMap.h"
#include <vector>

//算出给定方案的最短路径，三种方式混搭
void dijkstra(int start, Metric metric, const ModeSelection &selected,
              vector<int> &dist, vector<PreInfo> &preInfo);
//算出每个方案的最少搭配
void queryAll(int start, int end, const ModeSelection &selected = ModeSelection(),QueryObjective objective = QueryObjective::ALL);

#endif