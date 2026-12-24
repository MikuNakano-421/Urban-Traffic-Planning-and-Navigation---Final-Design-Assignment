#ifndef PATHPRINTER_H
#define PATHPRINTER_H

/*
栈逆转路径、输出每段方式、累加总指标
*/

#include "graph.h"
#include "cityMap.h"
#include <vector>
#include "config.h"
#include <stack>

// Dijkstra 版本：三方式混搭，三个方案
//打印某个方案最小路径
void printPath(int start, int end,vector<int> dist,vector<PreInfo> preInfo,Metric metric);
//打印所有方案的最小路径
void printAllPlans(int start, int end,vector<int> distCost,vector<PreInfo> preCost,vector<int> distTime,vector<PreInfo> preTime,vector<int> distDist,vector<PreInfo> preDist);

// Floyd 版本：指定单方式，三个方案
void printPathFloyd(int start, int end,vector<vector<int>>& dist,vector<vector<PreInfo>>& preInfo,Metric metric);

void printAllPlansFloyd(int start, int end, int mode,vector<vector<int>>& distCost,vector<vector<PreInfo>>& preCost,vector<vector<int>>& distTime,vector<vector<PreInfo>>& preTime,vector<vector<int>>& distDist,vector<vector<PreInfo>>& preDist);


#endif
