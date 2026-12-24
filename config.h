/*
数据结构,全局常量,枚举类
*/
#ifndef CONFIG_H
#define CONFIG_H
const int MAXN = 100;
const int INF = 0x3f3f3f3f;

//枚举3种交通方式：公路，铁路，航空
enum class TransportMode{ ROAD, RAILWAY,AIR};
//枚举3种方案：费用，时间，距离
enum class Metric { COST, TIME, DIST };

struct ModeSelection {
    bool road;
    bool railway;
    bool air;

    ModeSelection(bool useRoad = true,
                  bool useRailway = true,
                  bool useAir = true)
        : road(useRoad), railway(useRailway), air(useAir) {}

    bool isAllowed(int mode) const {
        if (mode == 0) return road;
        if (mode == 1) return railway;
        if (mode == 2) return air;
        return false;
    }

    bool isAllowed(TransportMode mode) const {
        return isAllowed(static_cast<int>(mode));
    }

    bool hasAny() const {
        return road || railway || air;
    }
};

// 查询目标：单项指标或三种方案对比
enum class QueryObjective { COST, TIME, DIST, ALL };

//边的权值
typedef struct EdgeInfo {
    int cost = INF;
    int time = INF;
    int dist = INF;
    bool exist = false;
}EdgeInfo;

//记录前驱节点
typedef struct PreInfo {
    int preVex = -1;
    TransportMode transportMode;
}PreInfo;

//记录当前节点
typedef struct PathStep {
    int to;
    PreInfo info;
}PathStep;

#endif