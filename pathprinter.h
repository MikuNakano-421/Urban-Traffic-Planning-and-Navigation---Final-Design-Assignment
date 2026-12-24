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

// 将交通方式选择转换为显示文字，如 "公路+铁路"
string getModeSelectionName(const ModeSelection &selected);

// 打印单个方案（Dijkstra）
void printPath(int start, int end,vector<int> dist,vector<PreInfo> preInfo,Metric metric);
// 按用户选择的指标打印一个方案（Dijkstra）
void printSelectedPlan(int start, int end, const ModeSelection &selected,
                       Metric metric, vector<int> dist, vector<PreInfo> preInfo);
// 打印所有方案的最小路径（Dijkstra）
void printAllPlans(int start, int end, const ModeSelection &selected,
                   vector<int> distCost, vector<PreInfo> preCost,
                   vector<int> distTime, vector<PreInfo> preTime,
                   vector<int> distDist, vector<PreInfo> preDist);

// Floyd 版本：打印某个指标
void printPathFloyd(int start, int end,vector<vector<int>>& dist,vector<vector<PreInfo>>& preInfo,Metric metric);
// 按用户选择的指标打印一个方案（Floyd）
void printSelectedPlanFloyd(int start, int end, const ModeSelection &selected,
                            Metric metric, vector<vector<int>> &dist,
                            vector<vector<PreInfo>> &preInfo);
// 打印所有方案的最小路径（Floyd）
void printAllPlansFloyd(int start, int end, const ModeSelection &selected,
                        vector<vector<int>>& distCost, vector<vector<PreInfo>>& preCost,
                        vector<vector<int>>& distTime, vector<vector<PreInfo>>& preTime,
                        vector<vector<int>>& distDist, vector<vector<PreInfo>>& preDist);
#endif
