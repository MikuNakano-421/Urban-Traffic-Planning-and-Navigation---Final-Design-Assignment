#ifndef CONNECTIVITY_H
#define CONNECTIVITY_H

// 按当前交通图的线路方向判断是否可达，允许换乘。

// BFS 广度优先搜索
bool isReachableBFS(int start, int end);

// DFS 深度优先搜索
bool isReachableDFS(int start, int end);

// 兼容旧调用，默认使用 BFS。
bool isReachable(int start, int end);

#endif // CONNECTIVITY_H
