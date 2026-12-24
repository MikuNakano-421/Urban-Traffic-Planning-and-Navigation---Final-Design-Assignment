/*
保存/加载交通图
*/

#include "fileio.h"
#include <sstream>
#include <unordered_map>
#include <vector>

int countEdges(int n){
    int cnt = 0;
    for(int mode = 0; mode < 3; mode++){
        for(int u = 0; u < n; u++){
            for(int v = 0; v < n; v++){
                if(getEdge(mode,u,v).exist){
                    cnt++;
                }
            }
        }
    }

    return cnt;
}

string serializeGraph(){
    ostringstream out;
    int n = getCityNum();
    int m = countEdges(n);

    //城市数，边数
    out << n << " " << m << "\n";

    //城市名
    for(int i = 0; i < n; i++){
        out << getCityName(i);
        if (i + 1 < n) out << " ";
    }
    out << "\n";

    //所有边：方式 起点 终点 费用 时间 距离
    for (int mode = 0; mode < 3; ++mode) {
        for (int u = 0; u < n; ++u) {
            for (int v = 0; v < n; ++v) {
                EdgeInfo e = getEdge(mode, u, v);
                if (!e.exist) continue;
                out << mode << " "
                    << getCityName(u) << " "
                    << getCityName(v) << " "
                    << e.cost << " "
                    << e.time << " "
                    << e.dist << "\n";
            }
        }
    }

    return out.str();
}

bool saveGraph(const string& filename){
    ofstream out(filename);
    if (!out) {
        cerr << "无法打开文件用于写入: " << filename << endl;
        return false;
    }

    out << serializeGraph();
    out.close();

    return true;
}

bool loadGraph(const string& filename){
    ifstream in(filename);
    if (!in) {
        cerr << "无法打开文件: " << filename << endl;
        return false;
    }

    int n = 0 , m = 0;
    if (!(in >> n >> m)) {
        cerr << "文件格式错误：无法读取城市数和边数" << endl;
        return false;
    }

    if (n <= 0 || n > MAXN) {
        cerr << "城市数量非法: " << n << endl;
        return false;
    }
    if (m < 0 || m > 3 * MAXN * MAXN) {
        cerr << "边数量非法: " << m << endl;
        return false;
    }

    vector<string> names;
    unordered_map<string, int> nameToId;

    for(int i = 0; i < n; i++){
        string name;
        if (!(in >> name)) {
            cerr << "文件格式错误：城市名不足 " << n << " 个" << endl;
            return false;
        }
        if (nameToId.find(name) == nameToId.end()) {
            nameToId[name] = static_cast<int>(names.size());
            names.push_back(name);
        }
    }

    struct TempEdge {
        int mode, u, v, cost, time, dist;
    };
    vector<TempEdge> edges;
    edges.reserve(m);

    for (int k = 0; k < m; ++k) {
        int mode, cost, time, dist;
        string uName, vName;

        if (!(in >> mode >> uName >> vName >> cost >> time >> dist)) {
            cerr << "文件格式错误：第 " << k + 1 << " 条边读取失败" << endl;
            return false;
        }

        if (mode < 0 || mode > 2) {
            cerr << "交通方式非法: " << mode << endl;
            return false;
        }

        auto iu = nameToId.find(uName);
        auto iv = nameToId.find(vName);
        if (iu == nameToId.end() || iv == nameToId.end()) {
            std::cerr << "边中存在未知城市: " << uName << " / " << vName << std::endl;
            return false;
        }
        if (iu->second == iv->second) {
            cerr << "边的起点和终点不能相同: " << uName << endl;
            return false;
        }
        if (cost < 0 || time < 0 || dist < 0 || cost > 1000000 || time > 1000000 || dist > 1000000) {
            cerr << "边权值非法：需在 0 ~ 1000000 之间" << endl;
            return false;
        }

        edges.push_back(TempEdge{mode, iu->second, iv->second, cost, time, dist});
    }

    in.close();

    clearCities();
    clearGraph();

    for (const auto& name : names) addCity(name);
    for (const auto& e : edges) addEdge(e.mode, e.u, e.v, e.cost, e.time, e.dist);

    return true;
}
