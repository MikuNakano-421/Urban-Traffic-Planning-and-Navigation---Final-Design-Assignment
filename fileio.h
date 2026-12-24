#ifndef FILEIO_H
#define FILEIO_H

/*
保存/加载交通图
*/

#include "graph.h"
#include "cityMap.h"
#include <fstream>
#include <iostream>
//总边数
int countEdges(int n);
//保存图
bool saveGraph(const string& filename);
//加载图
bool loadGraph(const string& filename);
//把当前路网序列化为文件文本
string serializeGraph();

#endif