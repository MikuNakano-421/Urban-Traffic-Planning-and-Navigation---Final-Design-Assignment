#ifndef CONNECTIVITY_H
#define CONNECTIVITY_H

#include <vector>

// 按当前交通图的线路方向判断是否可达，允许换乘。

// BFS 广度优先搜索
bool isReachableBFS(int start, int end);

// DFS 深度优先搜索
bool isReachableDFS(int start, int end);

// 返回找到的第一条有向环路，首尾城市相同。空数组表示无环。
std::vector<int> findTrafficCycle();

#endif // CONNECTIVITY_H
