#ifndef CITYMAP_H
#define CITYMAP_H

#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;


//添加城市
int addCity(const string &name);
//城市编号
int getCityId(const string &name);
//城市名称
string getCityName(int id);
//城市数量
int getCityNum();
//清空所有城市（供重新加载/清空路网使用）
void clearCities();

#endif