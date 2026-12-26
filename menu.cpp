
#include "menu.h"
#include "config.h"
#include "mst.h"
#include "connectivity.h"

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
