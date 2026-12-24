#ifndef GRAPH_H
#define GRAPH_H

/*
图存储：三种方式邻接矩阵、添加线路、取边权、打印图
*/

#include "config.h"
#include <iostream>
#include "cityMap.h"
using namespace std;


//添加有向边
void addEdge(int mode,int u,int v,int cost,int time,int dist);
bool removeEdge(int mode, int u, int v);
//取给定数据的边权重
int getWeight(int mode, int u, int v, Metric metric);
//打印图
void printGraph();
//判断边存在
bool hasEdge(int mode,int u,int v);
//返回边
EdgeInfo getEdge(int mode,int u,int v);
//清空所有线路（供重新加载/清空路网使用）
void clearGraph();


#endif