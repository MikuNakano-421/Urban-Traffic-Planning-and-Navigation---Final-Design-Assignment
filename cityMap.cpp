/*
城市名与编号双向映射、添加城市、查城市编号
addCity、getCityId、getCityName、cityNum
*/
#include "cityMap.h"
#include "config.h"

unordered_map<string,int> citytoNo;
unordered_map<int,string> notoCity;
int cityNum = 0;

int addCity(const string &name) {
    if (name.empty()) return -1;

    auto it = citytoNo.find(name);
    if (it != citytoNo.end()) return it->second;

    if (cityNum >= MAXN) return -1;

    int id = cityNum++;
    citytoNo[name] = id;
    notoCity[id] = name;
    return id;
}

int getCityId(const string &name){
    auto it = citytoNo.find(name);

    if(it != citytoNo.end()) return it->second;

    return -1;
}

string getCityName(int id){
    auto it = notoCity.find(id);

    if(it != notoCity.end()) return it->second;

    return " ";
}

int getCityNum(){
    return cityNum;
}

void clearCities(){
    citytoNo.clear();
    notoCity.clear();
    cityNum = 0;
}
