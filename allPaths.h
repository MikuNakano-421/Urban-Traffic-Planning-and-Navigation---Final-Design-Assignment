#ifndef ALL_PATHS_H
#define ALL_PATHS_H

#include "config.h"
#include <vector>

struct Route {
    std::vector<PathStep> steps;  // 每段的终点和交通方式，起点由查询参数给出
    long long cost = 0;
    long long time = 0;
    long long dist = 0;
};

// start、end 为城市编号，selected 限制可用方式，metric 指定唯一升序指标。
// 返回所有不重复经过城市的路线，同一段采用不同交通方式算不同方案。
std::vector<Route> findAllPaths(int start, int end, const ModeSelection& selected,
                                Metric metric);

#endif
