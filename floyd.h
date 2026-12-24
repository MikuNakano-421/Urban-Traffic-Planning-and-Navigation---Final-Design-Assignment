#ifndef FLOYD_H
#define FLOYD_H

#include "config.h"
#include "graph.h"
#include "cityMap.h"
#include <vector>
using namespace std;

// 求任意两点在给定目标下的最短路径
void floyd(int mode, Metric metric,vector<vector<int>>& dist,vector<vector<PreInfo>>& preInfo);
// 分别求费用/时间/距离三个方案，并输出
void queryAllFloyd(int start, int end,int mode);

#endif