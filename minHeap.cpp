/*
自定义最小堆
*/

#include "minHeap.h"
#include <utility>
using namespace std;

// 堆数组及当前元素个数
HeapNode heapData[MAX_HEAP];
int heapCount = 0;

// a 是否应排在 b 前面（dist 小者优先，dist 相同按城市编号）
static bool heapLess(const HeapNode &a, const HeapNode &b) {
    if (a.dist != b.dist) return a.dist < b.dist;
    return a.vertex < b.vertex;
}

// 从 index 向上调整
static void siftUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (!heapLess(heapData[index], heapData[parent])) break;

        swap(heapData[index], heapData[parent]);
        index = parent;
    }
}

// 从 index 向下调整
static void siftDown(int index) {
    while (true) {
        int left = index * 2 + 1;
        int right = index * 2 + 2;
        int smallest = index;

        if (left < heapCount && heapLess(heapData[left], heapData[smallest])) {
            smallest = left;
        }
        if (right < heapCount && heapLess(heapData[right], heapData[smallest])) {
            smallest = right;
        }
        if (smallest == index) break;

        swap(heapData[index], heapData[smallest]);
        index = smallest;
    }
}

void heapInit() {
    heapCount = 0;
}

void heapPush(int vertex, int dist) {
    if (heapCount >= MAX_HEAP) return;

    heapData[heapCount].vertex = vertex;
    heapData[heapCount].dist = dist;
    heapCount++;
    siftUp(heapCount - 1);
}

HeapNode heapTop() {
    return heapData[0];
}

void heapPop() {
    if (heapCount == 0) return;

    heapCount--;
    if (heapCount > 0) {
        heapData[0] = heapData[heapCount];
        siftDown(0);
    }
}

bool heapEmpty() {
    return heapCount == 0;
}