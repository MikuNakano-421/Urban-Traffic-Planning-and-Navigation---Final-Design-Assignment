#include "menu.h"

void printMenu() {
    cout << "\n=== 城市间交通规划与导航 ===" << endl;
    cout << "1. 添加城市" << endl;
    cout << "2. 添加公路线路" << endl;
    cout << "3. 添加铁路线路" << endl;
    cout << "4. 添加航空线路" << endl;
    cout << "5. 查询最优出行方案(Dijkstra,自选交通方式与指标)" << endl;
    cout << "6. 查询出行方案(Floyd,自选交通方式与指标)" << endl;
    cout << "7. 打印交通图" << endl;
    cout << "8. 保存文件" << endl;
    cout << "9. 加载文件" << endl;
    cout << "10. 判断城市连通性（BFS/DFS，允许换乘）" << endl;
    cout << "11. 删除单向线路" << endl;
    cout << "12. 道路修建（最小生成树）" << endl;
    cout << "13. 查询所有可行路线（按单一指标排序）" << endl;
    cout << "14. 交通网络环路检测" << endl;
    cout << "15. 查找城市并排序所有可达目的地" << endl;
    cout << "0. 退出" << endl;
    cout << "请输入选择: ";
}

int main(){
    int choice = 0;

    while(true){
        printMenu();

        if (!(cin >> choice)) {
            if (cin.eof()) return 0;
            cin.clear();
            cin.ignore(1024, '\n');
            cout << "输入非法，请输入数字" << endl;
            continue;
        }

        switch(choice){
            case 1:
                handleAddCity();
                break;
            case 2:
                handleAddEdge(0);
                break;
            case 3:
                handleAddEdge(1);
                break;
            case 4:
                handleAddEdge(2);
                break;
            case 5:
                handleQuery();
                break;
            case 6:
                handleQueryFloyd();
                break;
            case 7:
                printGraph();
                break;
            case 8:
                handleSave();
                break;
            case 9:
                handleLoad();
                break;
            case 10:
                handleConnectivity();
                break;
            case 11:
                handleRemoveEdge();
                break;
            case 12:
                handleMST();
                break;
            case 13:
                handleAllPaths();
                break;
            case 14:
                handleCycleDetection();
                break;
            case 15:
                handleReachableCities();
                break;
            case 0:
                cout << "退出程序" << endl;
                return 0;
            default:
                cout << "无效选择，请重新输入" << endl;
                break;
        }
    }
}
