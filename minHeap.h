#ifndef MIN_HEAP_H
#define MIN_HEAP_H

/*
自定义最小堆
堆中允许同一个城市出现多条记录，Dijkstra 弹出时跳过过期记录
*/

#include "config.h"

// 堆的最大容量：每个有向交通边最多成功松弛一次，加上起点
const int MAX_HEAP = MAXN * MAXN * 3 + 5;

// 堆结点：vertex 为城市编号，dist 为当前最短估计值
typedef struct HeapNode {
    int vertex;
    int dist;
} HeapNode;

// 清空堆
void heapInit();
// 入堆
void heapPush(int vertex, int dist);
// 取堆顶
HeapNode heapTop();
// 弹出堆顶
void heapPop();
// 判断堆是否为空
bool heapEmpty();

#endif