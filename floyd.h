#ifndef FLOYD_H
#define FLOYD_H

#include "config.h"
#include "graph.h"
#include "cityMap.h"
#include <vector>
using namespace std;

// 求任意两点在给定目标和允许交通方式下的最短路径
void floyd(const ModeSelection &selected, Metric metric,
           vector<vector<int>>& dist, vector<vector<PreInfo>>& preInfo);
// 按用户选择的指标和交通方式求方案并输出
void queryAllFloyd(int start, int end,
                   const ModeSelection &selected = ModeSelection(),
                   QueryObjective objective = QueryObjective::ALL);

#endif