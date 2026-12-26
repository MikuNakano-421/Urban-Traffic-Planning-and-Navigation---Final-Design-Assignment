#ifndef CONNECTIVITY_H
#define CONNECTIVITY_H

#include <vector>
using namespace std;

// 扩展点3：判断两个城市是否联通

// 按当前交通图的线路方向判断是否可达，允许换乘。
bool isReachable(int start, int end);
bool isReachableDFS(int start, int end);

// DFS 版本
// start: 起点城市编号, target: 终点城市编号
// adj: 邻接表, adj[i] 为城市 i 可直达的城市列表
bool isConnected_DFS(int start, int target, const vector<vector<int>> &adj);

// BFS 版本
bool isConnected_BFS(int start, int target, const vector<vector<int>> &adj);

#endif // CONNECTIVITY_H
