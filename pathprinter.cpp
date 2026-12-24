/*
栈逆转路径、输出每段方式、累加总指标
*/

#include "pathprinter.h"

string getModeName(TransportMode mode) {
    switch (mode) {
        case TransportMode::ROAD:    return "公路";
        case TransportMode::RAILWAY: return "铁路";
        case TransportMode::AIR:     return "航空";
        default:                     return "未知";
    }
}

string getModeSelectionName(const ModeSelection &selected) {
    string result;
    if (selected.road) result += "公路";
    if (selected.railway) {
        if (!result.empty()) result += "+";
        result += "铁路";
    }
    if (selected.air) {
        if (!result.empty()) result += "+";
        result += "航空";
    }
    if (result.empty()) result = "无";
    return result;
}

void printPath(int start, int end,vector<int> dist,vector<PreInfo> preInfo,Metric metric){
    //1. 标题
    if (metric == Metric::COST)      cout << "【最省钱方案】" << endl;
    else if (metric == Metric::TIME) cout << "【最省时方案】" << endl;
    else                             cout << "【最短距离方案】" << endl;

    //2. 不可达
    if (dist[end] == INF) {
        cout << "不可达" << endl << endl;
        return;
    }

    //3. 栈逆转路径
    stack<PathStep> st;

    int cur = end;
    while(cur != start){
        int pre = preInfo[cur].preVex;
        if(pre == -1){
            cout << "路径记录错误：无法回溯到起点" << endl << endl;
            return;
        }
        st.push(PathStep{cur,preInfo[cur]});
        cur = pre;
    }

    //4. 总指标
    if (metric == Metric::COST)
        cout << "总费用: " << dist[end] << endl;
    else if (metric == Metric::TIME)
        cout << "总时间: " << dist[end] << endl;
    else
        cout << "总距离: " << dist[end] << endl;

    //5. 输出路径并累加三项
    int totalCost = 0, totalTime = 0, totalDist = 0;
    cout << getCityName(start);

    int from = start;
    while(!st.empty()){
        PathStep s = st.top();
        st.pop();

        int mode = static_cast<int>(s.info.transportMode);
        EdgeInfo e = getEdge(mode,from,s.to);

        totalCost += e.cost;
        totalTime += e.time;
        totalDist += e.dist;

        cout << " --" << getModeName(s.info.transportMode)
             << "--> " << getCityName(s.to);

        from = s.to;
    }
    cout << endl;

    // 6. 该方案下的指标
    cout << "该方案总费用: " << totalCost
         << "，总时间: " << totalTime
         << "，总距离: " << totalDist << endl << endl;
}

void printAllPlans(int start, int end, const ModeSelection &selected,
                   vector<int> distCost, vector<PreInfo> preCost,
                   vector<int> distTime, vector<PreInfo> preTime,
                   vector<int> distDist, vector<PreInfo> preDist){
    cout << "========== 出行方案 ==========" << endl;
    cout << "起点: " << getCityName(start)
         << "，终点: " << getCityName(end) << endl;
    cout << "允许交通方式: " << getModeSelectionName(selected) << endl << endl;

    printPath(start, end, distCost, preCost, Metric::COST);
    printPath(start, end, distTime, preTime, Metric::TIME);
    printPath(start, end, distDist, preDist, Metric::DIST);
}

void printSelectedPlan(int start, int end, const ModeSelection &selected,
                       Metric metric, vector<int> dist, vector<PreInfo> preInfo) {
    cout << "========== 出行方案 ==========" << endl;
    cout << "起点: " << getCityName(start)
         << "，终点: " << getCityName(end) << endl;
    cout << "允许交通方式: " << getModeSelectionName(selected) << endl << endl;

    printPath(start, end, dist, preInfo, metric);
}

void printPathFloyd(int start, int end,vector<vector<int>>& dist,vector<vector<PreInfo>>& preInfo,Metric metric){
    if (metric == Metric::COST)      cout << "【最省钱方案】" << endl;
    else if (metric == Metric::TIME) cout << "【最省时方案】" << endl;
    else                             cout << "【最短距离方案】" << endl;

    if (dist[start][end] == INF) {
        cout << "不可达" << endl << endl;
        return;
    }

    stack<PathStep> st;
    int cur = end;
    while (cur != start) {
        int pre = preInfo[start][cur].preVex;
        if (pre == -1) {
            cout << "路径记录错误：无法回溯到起点" << endl << endl;
            return;
        }
        st.push(PathStep{cur, preInfo[start][cur]});
        cur = pre;
    }

    if (metric == Metric::COST)
        cout << "总费用: " << dist[start][end] << endl;
    else if (metric == Metric::TIME)
        cout << "总时间: " << dist[start][end] << endl;
    else
        cout << "总距离: " << dist[start][end] << endl;

    int totalCost = 0, totalTime = 0, totalDist = 0;
    cout << getCityName(start);

    int from = start;
    while (!st.empty()) {
        PathStep s = st.top();
        st.pop();

        int mode = static_cast<int>(s.info.transportMode);
        EdgeInfo e = getEdge(mode, from, s.to);

        totalCost += e.cost;
        totalTime += e.time;
        totalDist += e.dist;

        cout << " --" << getModeName(s.info.transportMode)
             << "--> " << getCityName(s.to);

        from = s.to;
    }
    cout << endl;

    // 该方案的总费用、总时间、总距离
    cout << "该方案总费用: " << totalCost
         << "，总时间: " << totalTime
         << "，总距离: " << totalDist << endl << endl;
}

void printAllPlansFloyd(int start, int end, const ModeSelection &selected,
                        vector<vector<int>>& distCost, vector<vector<PreInfo>>& preCost,
                        vector<vector<int>>& distTime, vector<vector<PreInfo>>& preTime,
                        vector<vector<int>>& distDist, vector<vector<PreInfo>>& preDist)
{
    cout << "========== 出行方案（Floyd） ==========" << endl;
    cout << "起点: " << getCityName(start)
         << "，终点: " << getCityName(end) << endl;
    cout << "允许交通方式: " << getModeSelectionName(selected) << endl << endl;

    printPathFloyd(start, end, distCost, preCost, Metric::COST);
    printPathFloyd(start, end, distTime, preTime, Metric::TIME);
    printPathFloyd(start, end, distDist, preDist, Metric::DIST);
}

void printSelectedPlanFloyd(int start, int end, const ModeSelection &selected,
                            Metric metric, vector<vector<int>> &dist,
                            vector<vector<PreInfo>> &preInfo) {
    cout << "========== 出行方案（Floyd） ==========" << endl;
    cout << "起点: " << getCityName(start)
         << "，终点: " << getCityName(end) << endl;
    cout << "允许交通方式: " << getModeSelectionName(selected) << endl << endl;

    printPathFloyd(start, end, dist, preInfo, metric);
}





