#ifndef MENU_H
#define MENU_H


#include "dijkstra.h"
#include "fileio.h"
#include "floyd.h"



//添加城市
void handleAddCity();
//添加边
void handleAddEdge(int mode);
void handleConnectivity();
void handleRemoveEdge();
//打印最短路径(迪杰斯特拉)
void handleQuery();
//打印一个交通方式最优方案（弗洛伊德）
void handleQueryFloyd();
//保存文件
void handleSave();
//加载文件
void handleLoad();
// 道路修建（最小生成树）
void handleMST();
void handleAllPaths();
void handleCycleDetection();
void handleReachableCities();


#endif
