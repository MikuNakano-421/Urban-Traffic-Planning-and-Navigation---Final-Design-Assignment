
#include "menu.h"
#include "config.h"
#include "mst.h"
#include "connectivity.h"
#include "allPaths.h"
#include "pathprinter.h"
#include <algorithm>

// 读取交通方式选择：1~7 对应不同组合
static bool readModeSelection(ModeSelection &selected){
    int choice;
    cout << "请选择交通方式：" << endl;
    cout << "1. 仅公路" << endl;
    cout << "2. 仅铁路" << endl;
    cout << "3. 仅航空" << endl;
    cout << "4. 公路 + 铁路" << endl;
    cout << "5. 公路 + 航空" << endl;
    cout << "6. 铁路 + 航空" << endl;
    cout << "7. 三种均可" << endl;
    cout << "请输入选择: ";

    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(1024, '\n');
        cout << "输入非法，请输入数字" << endl;
        return false;
    }

    if (choice == 1) {
        selected = ModeSelection(true, false, false);
    } else if (choice == 2) {
        selected = ModeSelection(false, true, false);
    } else if (choice == 3) {
        selected = ModeSelection(false, false, true);
    } else if (choice == 4) {
        selected = ModeSelection(true, true, false);
    } else if (choice == 5) {
        selected = ModeSelection(true, false, true);
    } else if (choice == 6) {
        selected = ModeSelection(false, true, true);
    } else if (choice == 7) {
        selected = ModeSelection(true, true, true);
    } else {
        cout << "无效选择" << endl;
        return false;
    }

    return true;
}

// 读取查询指标：费用、时间、距离或三种对比
static bool readQueryObjective(QueryObjective &objective){
    int choice;
    cout << "请选择查询指标：" << endl;
    cout << "1. 费用最少" << endl;
    cout << "2. 时间最短" << endl;
    cout << "3. 距离最短" << endl;
    cout << "4. 三种方案对比" << endl;
    cout << "请输入选择: ";

    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(1024, '\n');
        cout << "输入非法，请输入数字" << endl;
        return false;
    }

    if (choice == 1) {
        objective = QueryObjective::COST;
    } else if (choice == 2) {
        objective = QueryObjective::TIME;
    } else if (choice == 3) {
        objective = QueryObjective::DIST;
    } else if (choice == 4) {
        objective = QueryObjective::ALL;
    } else {
        cout << "无效选择" << endl;
        return false;
    }

    return true;
}

void handleAddCity() {
    string name;
    cout << "请输入城市名称: ";
    cin >> name;

    if (name.empty()) {
        cout << "城市名称不能为空" << endl;
        return;
    }

    int n = getCityNum();
    int id = addCity(name);

    if (id == -1) {
        cout << "城市数量已达上限（最多 " << MAXN << " 个）" << endl;
        return;
    }

    if (getCityNum() == n) {
        cout << "城市已存在，编号为 " << id << endl;
    } else {
        cout << "添加成功，城市 " << name << " 的编号为 " << id << endl;
    }
}

void handleAddEdge(int mode){
    string modeName;
    if (mode == 0) modeName = "公路";
    else if (mode == 1) modeName = "铁路";
    else modeName = "航空";

    string uName,vName;
    int cost,time,dist;

    cout << "请输入" << modeName << "起点城市: ";
    cin >> uName;
    cout << "请输入" << modeName << "终点城市: ";
    cin >> vName;

    int u = getCityId(uName);
    int v = getCityId(vName);

    if (u == -1 || v == -1) {
        cout << "城市不存在，请先添加城市" << endl;
        return;
    }
    if (u == v) {
        cout << "起点和终点不能相同" << endl;
        return;
    }

    cout << "请输入费用: ";
    cin >> cost;
    cout << "请输入时间: ";
    cin >> time;
    cout << "请输入距离: ";
    cin >> dist;

    if (cost < 0 || time < 0 || dist < 0) {
        cout << "费用/时间/距离不能为负数" << endl;
        return;
    }

    addEdge(mode, u, v, cost, time, dist);
    cout << "添加成功: " << uName << " -> " << vName
         << "（" << modeName << "）" << endl;
}

static bool readEndpoints(int& start, int& end) {
    string startName, endName;
    cout << "请输入起点城市: ";
    if (!(cin >> startName)) return false;
    cout << "请输入终点城市: ";
    if (!(cin >> endName)) return false;

    start = getCityId(startName);
    end = getCityId(endName);
    if (start == -1 || end == -1) {
        cout << "城市不存在" << endl;
        return false;
    }
    return true;
}

void handleConnectivity() {
    int choice;
    cout << "请选择搜索算法（1 BFS 广度优先，2 DFS 深度优先）: ";
    if (!(cin >> choice)) return;
    if (choice != 1 && choice != 2) {
        cout << "无效选择，请输入 1 或 2" << endl;
        return;
    }

    int start, end;
    if (!readEndpoints(start, end)) return;
    bool reachable = choice == 1 ? isReachableBFS(start, end) : isReachableDFS(start, end);
    cout << (choice == 1 ? "BFS " : "DFS ")
         << getCityName(start) << " -> " << getCityName(end)
         << (reachable ? " 可达" : " 不可达") << endl;
}

void handleRemoveEdge() {
    int choice;
    cout << "请选择要删除的交通方式（1 公路，2 铁路，3 航空）: ";
    if (!(cin >> choice)) return;
    if (choice < 1 || choice > 3) {
        cout << "无效选择" << endl;
        return;
    }
    int start, end;
    if (!readEndpoints(start, end)) return;
    cout << (removeEdge(choice - 1, start, end) ? "删除成功" : "指定线路不存在") << endl;
}

void handleQuery(){
    string startName, endName;
    cout << "请输入起点城市: ";
    cin >> startName;
    cout << "请输入终点城市: ";
    cin >> endName;

    int start = getCityId(startName);
    int end   = getCityId(endName);

    if (start == -1 || end == -1) {
        cout << "城市不存在" << endl;
        return;
    }
    if (start == end) {
        cout << "起点和终点相同，费用/时间/距离均为 0" << endl;
        return;
    }

    ModeSelection selected;
    if (!readModeSelection(selected)) return;

    QueryObjective objective;
    if (!readQueryObjective(objective)) return;

    queryAll(start, end, selected, objective);
}

void handleQueryFloyd(){
    string startName, endName;
    cout << "请输入起点城市: ";
    cin >> startName;
    cout << "请输入终点城市: ";
    cin >> endName;

    int start = getCityId(startName);
    int end   = getCityId(endName);

    if (start == -1 || end == -1) {
        cout << "城市不存在" << endl;
        return;
    }
    if (start == end) {
        cout << "起点和终点相同，费用/时间/距离均为 0" << endl;
        return;
    }

    ModeSelection selected;
    if (!readModeSelection(selected)) return;

    QueryObjective objective;
    if (!readQueryObjective(objective)) return;

    queryAllFloyd(start, end, selected, objective);
}

void handleSave(){
    string filename;
    cout << "请输入保存文件名: ";
    cin >> filename;

    if (saveGraph(filename))
        cout << "保存成功" << endl;
    else
        cout << "保存失败" << endl;
}

void handleLoad(){
    string filename;
    cout << "请输入加载文件名: ";
    cin >> filename;

    if (loadGraph(filename))
        cout << "加载成功，共 " << getCityNum() << " 个城市" << endl;
    else
        cout << "加载失败" << endl;
}

void handleMST(){
    queryRoadMST();
}

void handleCycleDetection() {
    const auto cycle = findTrafficCycle();
    if (cycle.empty()) {
        cout << "交通网络中不存在有向环路" << endl;
        return;
    }
    cout << "发现有向环路: " << getCityName(cycle.front());
    for (size_t i = 1; i < cycle.size(); ++i) {
        cout << " -> " << getCityName(cycle[i]);
    }
    cout << endl;
}

// 菜单 13 和 15 共用一个排序指标，分别返回算法参数和显示名称。
static bool readSortMetric(Metric& metric, string& label) {
    cout << "请选择升序排序指标（1 总费用，2 总时间，3 总距离）: ";
    int choice;
    if (!(cin >> choice) || choice < 1 || choice > 3) {
        cout << "无效选择，请输入 1 至 3" << endl;
        return false;
    }
    const Metric metrics[] = {Metric::COST, Metric::TIME, Metric::DIST};
    const char* labels[] = {"总费用", "总时间", "总距离"};
    metric = metrics[choice - 1];
    label = labels[choice - 1];
    return true;
}

void handleReachableCities() {
    string name;
    cout << "请输入出发城市: ";
    if (!(cin >> name)) return;
    int start = getCityId(name);
    if (start == -1) {
        cout << "城市不存在" << endl;
        return;
    }

    Metric metric;
    string label;
    if (!readSortMetric(metric, label)) return;

    // 一次单源搜索得到所有目的地的最优值和前驱，允许三种方式换乘。
    vector<int> dist;
    vector<PreInfo> preInfo;
    dijkstra(start, metric, ModeSelection(), dist, preInfo);
    vector<int> cities;
    for (int v = 0; v < getCityNum(); ++v) {
        if (v != start && dist[v] != INF) cities.push_back(v);
    }
    if (cities.empty()) {
        cout << "从 " << name << " 无法到达其他城市" << endl;
        return;
    }

    // 仅按所选指标排序，同值时保持原城市编号顺序。
    stable_sort(cities.begin(), cities.end(), [&](int a, int b) {
        return dist[a] < dist[b];
    });
    cout << "从 " << name << " 可到达 " << cities.size() << " 个城市，按"
         << label << "升序排列" << endl;
    for (size_t i = 0; i < cities.size(); ++i) {
        cout << i + 1 << ". " << getCityName(cities[i]) << " ";
        printPath(start, cities[i], dist, preInfo, metric);
    }
}

void handleAllPaths() {
    int start, end;
    if (!readEndpoints(start, end)) return;
    if (start == end) {
        cout << "起点和终点相同，无需出行，费用、时间和距离均为 0" << endl;
        return;
    }

    ModeSelection selected;
    if (!readModeSelection(selected)) return;
    Metric metric;
    string label;
    if (!readSortMetric(metric, label)) return;
    const char* modes[] = {"公路", "铁路", "航空"};
    auto routes = findAllPaths(start, end, selected, metric);
    if (routes.empty()) {
        cout << "所选交通方式下无可行路线" << endl;
        return;
    }

    cout << "共找到 " << routes.size() << " 条路线，按" << label << "升序排列" << endl;
    for (size_t i = 0; i < routes.size(); ++i) {
        const Route& route = routes[i];
        cout << i + 1 << ". " << getCityName(start);
        for (const PathStep& step : route.steps) {
            int mode = static_cast<int>(step.info.transportMode);
            cout << " --" << modes[mode] << "--> " << getCityName(step.to);
        }
        cout << "  总费用: " << route.cost << "  总时间: " << route.time
             << "  总距离: " << route.dist << '\n';
    }
}
