# Project3

城市间交通规划与导航系统（数据结构综合实验）。本项目在原有控制台程序的基础上，完成了交通方式组合选择、费用/时间/距离多指标查询、自定义最小堆优化 Dijkstra、Floyd 全源最短路径、城市连通性判断、单向线路删除、道路修建最小生成树，以及 Qt Widgets 图形界面。

---

## 1. 功能说明

### 1.1 基础功能

- **城市管理**：添加城市、按名称查询编号、按编号查询名称、清空城市；城市数量上限 `MAXN = 100`。
- **线路管理**：支持公路、铁路、航空三种交通方式，每条线路包含费用、时间、距离三项权值；支持新增/更新线路、删除指定单向线路。
- **文件持久化**：支持将当前路网保存为文本文件，也支持从文本文件加载路网；加载会先清空原有城市和线路，再恢复新数据。

### 1.2 查询功能

- **交通方式选择**：使用 `ModeSelection` 结构体（没有使用位掩码），三个 `bool` 分别表示公路、铁路、航空是否允许；支持 7 种组合（仅公路、仅铁路、仅航空、公路+铁路、公路+航空、铁路+航空、三种均可），路径中可以跨交通方式换乘。
- **查询指标选择**：使用 `QueryObjective`，支持仅查询“费用最少”“时间最短”“距离最短”，或“三种方案对比”一次输出三套结果。
- **Dijkstra**：固定起点求单源最短路径，使用自定义最小堆，允许堆中保留同一城市的旧距离记录，弹出时通过 `cur.dist != dist[u]` 跳过过期记录。
- **Floyd**：动态规划求全源最短路径矩阵，再取起点到终点的结果；支持与 Dijkstra 相同的交通方式与指标选择。
- **路径输出**：输出完整路径、每段使用的交通方式，以及该方案的总费用、总时间、总距离三项总计（Dijkstra 与 Floyd 均输出）。

### 1.3 扩展功能

- **城市连通性判断**：使用 BFS 按当前线路方向判断起点到终点是否可达，允许在三种交通方式之间换乘；起点等于终点视为可达。
- **单向线路删除**：`removeEdge(mode, u, v)` 只删除指定方式、指定方向的 `u -> v` 线路，不修改反向边或其他交通方式。
- **道路修建最小生成树**：使用 Prim 算法，只考虑公路（`mode = 0`）；将公路按无向道路处理，`u -> v` 和 `v -> u` 都存在时取费用较小者，只有单向时使用该方向；铁路和航空不参与。道路不连通时明确报告未连通城市和已连通城市数，不输出不完整的树。
- **输入校验**：城市名为空、城市名含空白字符、起终点相同、线路费用/时间/距离为负或超过上限、查询起点终点相同、未选择任何交通方式、无效菜单选项等都会给出提示。

### 1.4 图形界面

Qt Widgets 界面包含：

- 左侧 **城市管理**（输入城市名添加、城市表格）；
- 左侧 **线路管理**（选择交通方式、起点、终点，输入费用/时间/距离，添加或更新线路；线路表格；选中行后删除线路）；
- 右侧 **出行查询**（起点/终点下拉框、公路/铁路/航空复选框、查询指标下拉框、Dijkstra/Floyd 算法切换、执行查询）；
- 右侧 **工具入口**（判断连通性、道路修建 MST）；
- **结果区**（显示查询路径、连通性结果或 MST 结果）；
- 菜单栏/工具栏（加载路网文件、保存路网文件、退出、执行查询、判断连通性、道路修建）；
- 状态栏（当前文件、城市数、线路数）。

界面状态刷新：添加城市/线路、删除线路、加载文件后，会自动更新城市表、线路表、所有下拉框和状态栏，并提示“路网已更新，请重新查询”。

### 1.5 控制台程序

原控制台程序保留为 `transport_cli` 目标，菜单如下：

```text
1. 添加城市
2. 添加公路线路
3. 添加铁路线路
4. 添加航空线路
5. 查询最优出行方案(Dijkstra,自选交通方式与指标)
6. 查询出行方案(Floyd,自选交通方式与指标)
7. 打印交通图
8. 保存文件
9. 加载文件
10. 判断城市连通性（BFS，允许换乘）
11. 删除单向线路
12. 道路修建（最小生成树）
0. 退出
```

---

## 2. 目录结构

项目根目录（与 `main.cpp`、`CMakeLists.txt` 同一层）：

```text
Project3/
├─ CMakeLists.txt                 # CMake 构建配置（CLI + GUI 两个可执行目标）
├─ README.md                      # 本说明文档
├─ text1.txt                      # 原样例数据（20 城市，MST 预期 19 条/333）
├─ city_transport_full_test.txt   # 综合测试数据（8 城市 A~H，21 条线路）
│
├─ config.h                       # 全局常量、TransportMode、Metric、ModeSelection、QueryObjective 等
├─ graph.h / graph.cpp            # 邻接矩阵、添加/删除边、取边权、打印图
├─ cityMap.h / cityMap.cpp        # 城市名与编号映射（STL unordered_map）
├─ fileio.h / fileio.cpp          # 保存/加载路网文件
├─ minHeap.h / minHeap.cpp        # 自定义二叉最小堆（全局数组 + 自由函数）
├─ dijkstra.h / dijkstra.cpp      # 单源最短路径、三指标查询
├─ floyd.h / floyd.cpp            # 全源最短路径、三指标查询
├─ pathprinter.h / pathprinter.cpp# 路径回溯、输出与三项总计
├─ connectivity.h / connectivity.cpp # BFS 连通性判断
├─ mst.h / mst.cpp                # Prim 道路最小生成树
│
├─ main.cpp                       # 控制台入口
├─ menu.h / menu.cpp              # 控制台菜单处理
│
└─ ui/                            # Qt Widgets 界面层
   ├─ main_ui.cpp                 # QApplication 入口
   ├─ mainwindow.h / mainwindow.cpp # 主窗口布局、控件、槽函数、状态刷新
   └─ corebridge.h / corebridge.cpp # 核心算法输出桥接（捕获 cout/cerr、封装查询/MST/文件）
```

> 说明：构建目录（如 `build_vscode`、`build-...`）由 CMake/Qt Creator 自动生成，建议放在源码目录之外；不要把构建产物和源码混在一起。

---

## 3. 算法与数据结构说明

### 3.1 图存储

`graph.cpp` 使用三维邻接矩阵：

```cpp
EdgeInfo graph[3][MAXN][MAXN]; // [交通方式][起点][终点]
```

`EdgeInfo` 保存 `cost/time/dist/exist`。`getWeight(mode, u, v, metric)` 根据查询指标返回对应权值，边不存在或参数非法时返回 `INF`。

### 3.2 自定义最小堆

- 结点 `HeapNode { int vertex; int dist; }`，全局数组 `heapData[MAX_HEAP]`，`MAX_HEAP = MAXN * MAXN * 3 + 5`。
- 使用数组层序存储完全二叉树：`i` 的父结点 `(i-1)/2`，左孩子 `2*i+1`，右孩子 `2*i+2`。
- `heapLess` 先比较 `dist`，相等时按 `vertex` 编号，使相同距离时输出顺序确定。
- `heapPush` 尾部插入后 `siftUp`；`heapPop` 将堆尾移到根后 `siftDown`。
- Dijkstra 不对堆中旧记录做 `decreaseKey`，而是每次成功松弛都压入新 `(city, newDist)`；弹出时用 `cur.dist != dist[u]` 过滤过期记录。

### 3.3 Dijkstra

1. 初始化 `dist` 为 `INF`、`dist[start] = 0`，起点入堆；
2. 每次取堆顶最小记录 `(u, d)`，若 `d != dist[u]` 跳过；
3. 对 `u` 枚举所有城市 `v` 和三种交通方式，只保留 `selected.isAllowed(mode)` 的方式；
4. 若 `dist[u] + w < dist[v]`，更新 `dist[v]`、前驱 `preInfo[v]` 和交通方式，并把 `(v, dist[v])` 入堆；
5. 堆为空后得到起点到所有城市的单源最短距离。

复杂度：邻接矩阵扫描 O(n²)，堆操作最多 O(n²) 次、每次 O(log n)，总体最坏 O(n² log n)，空间 O(n²)。

### 3.4 Floyd

1. `dist[i][i] = 0`，其余初始为 `INF`；
2. 初始化直接边：对每个 `(u, v)` 在允许的交通方式中取当前指标下权值最小的那条边，记录对应 `preInfo`；
3. 三重循环：`dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])`，同时 `preInfo[i][j] = preInfo[k][j]`；
4. 结束后所有点对最短距离保存在二维 `dist` 中。

复杂度：时间 O(n³)，空间 O(n²)。

### 3.5 连通性

`isReachable(start, end)` 使用 `std::queue<int>` 做 BFS，按当前有向边方向枚举三种交通方式，允许换乘；当前接口只接受起终点，固定使用全部三种交通方式。起点或终点非法返回 `false`，起点等于终点返回 `true`。

### 3.6 道路修建 MST（Prim）

- 无向道路费用由 `getRoadPairCost(u, v)` 计算：只检查公路 `mode = 0`，若 `u -> v` 和 `v -> u` 都存在则取费用较小者，只有单向则使用该方向，都没有返回 `INF`。
- Prim 从城市 0 开始，维护 `lowCost[v]`（未选城市到已选集合的最小费用）和 `parent[v]`（对应已选端点），每次选 `lowCost` 最小的未选城市加入，记录边并累加成本，再更新其他未选城市。
- 若某轮找不到可加入的未选城市，则道路不连通；不输出部分树，只报告未连通城市和已连通城市数。
- 复杂度：时间 O(n²)，空间 O(n)（额外数组） + O(n²) 图存储。

---

## 4. 环境要求与编译运行

### 4.1 环境要求

- 操作系统：Windows 10/11（64 位）
- Qt：Qt 6.12.x（MinGW 64-bit），安装目录示例 `C:\Qt\6.12.1\mingw_64`
- 编译器：Qt 自带的 MinGW 64-bit（示例 `C:\Qt\Tools\mingw1510_64\bin`）
- CMake：3.21 及以上（Qt 安装器中的 `C:\Qt\Tools\CMake_64\bin\cmake.exe` 可用）
- 可选：Qt Creator（用于图形化打开/构建/运行项目）

> 不要使用系统里其他 MinGW 版本或 MSVC 与 Qt 的 MinGW 库混链，以免出现 ABI/DLL 不兼容问题。

### 4.2 使用 Qt Creator 构建

1. 打开 Qt Creator，`文件 → 打开文件或项目`；
2. 选择项目根目录下的 `CMakeLists.txt`；
3. 在 `Configure Project` 页面勾选 `Desktop Qt 6.12.x MinGW 64-bit`，点击 `Configure Project`；
4. 左下角选择目标：
   - `transport_cli`：原控制台程序；
   - `transport_gui`：Qt Widgets 图形界面程序；
5. 点击构建（锤子）后运行（绿色三角）。

构建目录建议使用 Qt Creator 自动生成的影子构建目录，不要放在源码目录内部。

### 4.3 使用 PowerShell / CMake 命令行构建

```powershell
cd <项目根目录>

# 临时把 Qt 自带 MinGW、Qt 和 CMake 加入当前 PowerShell PATH
$env:PATH = "C:\Qt\Tools\mingw1510_64\bin;C:\Qt\6.12.1\mingw_64\bin;C:\Qt\Tools\CMake_64\bin;" + $env:PATH

cmake -S . -B build_vscode -G "MinGW Makefiles" `
      -DCMAKE_BUILD_TYPE=Release `
      -DCMAKE_PREFIX_PATH="C:/Qt/6.12.1/mingw_64"

cmake --build build_vscode --target transport_gui transport_cli -j 4
```

运行：

```powershell
.\build_vscode\transport_gui.exe    # Qt 界面
.\build_vscode\transport_cli.exe    # 控制台程序
```

如果单独双击 `transport_gui.exe` 提示缺少 Qt DLL，在 PowerShell 当前会话已加入 `C:\Qt\6.12.1\mingw_64\bin` 的情况下运行即可；发布可执行程序时使用：

```powershell
& "C:\Qt\6.12.1\mingw_64\bin\windeployqt.exe" .\build_vscode\transport_gui.exe
```

### 4.4 CMakeLists 关键说明（避免找不到 `ui` 源文件）

`CMakeLists.txt` 中 `transport_gui` 的 5 个界面源文件建议写成带源码目录前缀的绝对路径，避免 CMake 在构建目录下寻找 `ui/main_ui.cpp`：

```cmake
qt_add_executable(transport_gui
    ${CMAKE_CURRENT_SOURCE_DIR}/ui/main_ui.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ui/mainwindow.h
    ${CMAKE_CURRENT_SOURCE_DIR}/ui/mainwindow.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ui/corebridge.h
    ${CMAKE_CURRENT_SOURCE_DIR}/ui/corebridge.cpp
)
set_target_properties(transport_gui PROPERTIES WIN32_EXECUTABLE TRUE)
target_link_libraries(transport_gui PRIVATE transport_core Qt6::Widgets)
```

同时需要：

```cmake
set(CMAKE_AUTOMOC ON) # 为含 Q_OBJECT 的 MainWindow 自动生成 moc 代码
find_package(Qt6 REQUIRED COMPONENTS Widgets)
```

如果修改 `CMakeLists.txt` 后 Qt Creator 仍使用旧配置，删除原构建目录后重新选择 `CMakeLists.txt` 配置项目。

---

## 5. 交通数据文件格式

文本文件使用 UTF-8 编码，格式如下：

```text
第一行：n m                 （n 个城市，m 条有向线路）
第二行：city1 city2 ...     （n 个城市名，空格分隔）
之后 m 行：mode from to cost time dist
```

字段含义：

- `mode`：`0` 公路、`1` 铁路、`2` 航空；
- `from` / `to`：城市名称，必须出现在第二行中且不能相同；
- `cost` / `time` / `dist`：整数，范围 `0 ~ 1000000`，不能为负；
- 每条记录是一条**有向边** `from -> to`，如需双向需分别写出两个方向。

示例（节选）：

```text
4 4
A B C D
0 A B 10 20 15
0 B C 8 15 10
1 A C 30 2 25
2 C D 70 2 100
```

加载时如果文件不存在、城市数量非法、边使用了未知城市、边权为负或超过上限，会输出错误提示并返回加载失败；加载前已有的城市和线路会被清空。

---

## 6. 操作步骤

### 6.1 图形界面（`transport_gui`）

1. **加载数据**：菜单 `文件 → 加载路网文件...`（或工具栏按钮），选择 `text1.txt` 或 `city_transport_full_test.txt` 或自己准备的数据文件；加载成功后左侧城市表/线路表、右侧起终点下拉框和状态栏自动刷新。
2. **添加城市**：左侧“城市管理”输入城市名（不能包含空格），点击“添加城市”；若城市已存在会提示编号，若达到 `MAXN` 上限会提示已达上限。
3. **添加/更新线路**：左侧“线路管理”选择交通方式、起点城市、终点城市，填写费用、时间、距离（非负），点击“添加 / 更新线路”；若同方式同起终点的线路已存在会更新并明确提示。
4. **删除线路**：在线路表中选中一行或多行，点击“删除选中线路”；只删除选中方向的那条线路，不影响反向线路和其他交通方式。
5. **出行查询**：
   - 右侧选择起点城市、终点城市；
   - 勾选允许的交通方式（公路/铁路/航空，可任意组合，至少选一种）；
   - 选择查询指标：费用最少 / 时间最短 / 距离最短 / 三种方案对比；
   - 选择算法：Dijkstra（自定义最小堆）或 Floyd（多源最短路径）；
   - 点击“执行出行查询”或按 `Ctrl+Return`，结果区显示路径、每段方式以及总费用/总时间/总距离。
6. **判断连通性**：点击“判断连通性”，使用当前查询起终点，按全部交通方式、有向、允许换乘的规则输出“可达/不可达”。
7. **道路修建**：点击“道路修建（MST）”，输出选中的 7 条 / n-1 条道路及总成本；若道路不连通，输出未连通城市和已连通城市数。
8. **保存数据**：菜单 `文件 → 保存路网文件...`，输入或选择路径保存当前路网；之后可通过加载恢复（包括已删除的线路状态）。
9. **退出**：`文件 → 退出`。

查询时起点终点相同会提示“起点和终点相同，费用/时间/距离均为 0”；城市不存在、未选择任何交通方式、指标/方式非法等都会在结果区或状态栏给出提示。

### 6.2 控制台程序（`transport_cli`）

运行 `transport_cli.exe` 后按菜单编号操作：

- 菜单 1～4：添加城市、添加公路/铁路/航空线路；
- 菜单 5 / 6：查询出行方案，按提示依次输入起点、终点、交通方式（1～7）和查询指标（1 费用 / 2 时间 / 3 距离 / 4 三种对比）；
- 菜单 7：打印交通图；
- 菜单 8 / 9：保存 / 加载文件；
- 菜单 10：判断城市连通性；
- 菜单 11：删除单向线路；
- 菜单 12：道路修建最小生成树；
- 菜单 0：退出。

交通方式编号对应：

```text
1 仅公路   2 仅铁路   3 仅航空
4 公路+铁路  5 公路+航空  6 铁路+航空  7 三种均可
```

---

## 7. 测试数据与预期结果

### 7.1 原样例 `text1.txt`

- 共 20 个城市 `V0 ~ V19`、60 条有向线路；
- 用菜单 / 界面执行“道路修建（最小生成树）”应得到 **19 条道路、总成本 333**；
- 可用于回归验证 Dijkstra、Floyd、连通性和 MST 在较大数据上的结果。

### 7.2 综合测试数据 `city_transport_full_test.txt`

```text
8 21
A B C D E F G H
0 A B 10 20 15
0 B A 14 18 12
0 B C 8 15 10
0 C D 12 10 18
0 D C 20 8 16
0 D E 6 12 8
0 E F 10 12 20
0 F E 4 14 18
0 F G 9 10 9
0 G H 7 8 7
0 A D 50 25 40
0 A E 60 30 45
1 A C 30 2 25
1 C B 9 4 7
1 C E 4 3 9
1 E G 5 2 10
2 A F 80 1 120
2 B F 55 2 90
2 C H 70 2 100
2 G H 60 1 80
2 H A 90 2 130
```

设计覆盖：单方式/两方式/三方式组合、三种指标差异、多路径与不可达、单向与双向不同权、跨方式换乘、重复松弛、连通/不连通、MST 双向取小成本、增删线路及保存加载。

#### 关键查询预期（Dijkstra 与 Floyd 结果应一致）

| 查询 | 交通方式 | 费用 | 时间 | 距离 | 说明 |
| --- | --- | --- | --- | --- | --- |
| A→H | 仅公路 | 62 | 60 | 81 | 公路链可达 H |
| A→H | 仅铁路 | 不可达 | 不可达 | 不可达 | 铁路没有到 H 的边 |
| A→H | 仅航空 | 不可达 | 不可达 | 不可达 | 航空 A→F 后无法到 H |
| A→H | 公路+铁路 | 34 | 15 | 51 | 跨方式换乘 |
| A→H | 公路+航空 | 62 | 12 | 81 | 时间利用航空段 |
| A→H | 铁路+航空 | 99 | 4 | 124 | 费用/距离与时间走不同路径 |
| A→H | 三种均可 | 34 | 4 | 51 | 三种方式综合 |
| A→D | 仅公路 | 30 | 25 | 40 | 费用走绕行、时间/距离走直达 |
| A→D | 仅铁路/仅航空/铁路+航空 | 不可达 | 不可达 | 不可达 | D 只能由公路到达 |
| A→D | 公路+铁路 | 30 | 12 | 40 | 时间走铁路 A→C + 公路 C→D |
| A→D | 三种均可 | 30 | 12 | 40 | 指标差异 |
| A→F | 仅公路 | 46 | 42 | 65 | 公路链 |
| A→F | 仅铁路 | 不可达 | 不可达 | 不可达 | 铁路没有到 F 的方向 |
| A→F | 仅航空 | 80 | 1 | 120 | 航空最快但最贵 |
| A→F | 公路+铁路 | 32 | 17 | 54 | 混合方式更便宜/更短 |
| A→F | 三种均可 | 32 | 1 | 54 | 时间选航空，费用/距离选混合方式 |
| A→B | 仅公路 | 10 | 20 | 15 | 正向便宜 |
| A→B | 仅铁路 | 39 | 6 | 32 | A→C→B 铁路更快但贵 |
| A→B | 仅航空 | 不可达 | 不可达 | 不可达 | 航空 A→F 后不能到 B |
| A→B | 三种均可 | 10 | 6 | 15 | 费用/距离选公路，时间选铁路 |
| B→H | 仅公路 | 52 | 67 | 72 | 公路链 |
| B→H | 仅铁路 / 仅航空 | 不可达 | 不可达 | 不可达 | B 无铁路出边，B→F 后无到 H 航空 |
| B→H | 公路+铁路 | 24 | 28 | 36 | 公路+铁路费用路径 |
| B→H | 公路+航空 | 52 | 13 | 72 | B--航空-->F--公路-->G--航空-->H |
| B→H | 三种均可 | 24 | 13 | 36 | 时间/费用分别选不同方式 |
| C→B | 仅公路 | 不可达 | 不可达 | 不可达 | 只有 B→C 公路，单向性测试 |
| C→B | 仅铁路 | 9 | 4 | 7 | C→B 铁路可达 |
| C→B | 三种均可 | 9 | 4 | 7 | 跨方式后仍走铁路 |
| F→E | 仅公路 | 4 | 14 | 18 | 反向更便宜但更慢 |
| E→F | 仅公路 | 10 | 12 | 20 | 正向费用高、距离长 |
| E→F | 三种均可 | 10 | 6 | 20 | 时间走 E→G 铁路 + 航空 G→H→A→F |
| C→H | 仅公路 | 44 | 52 | 62 | 公路绕行 |
| C→H | 仅铁路 | 不可达 | 不可达 | 不可达 | 铁路到 G 后无到 H |
| C→H | 仅航空 | 70 | 2 | 100 | 航空直达 |
| C→H | 公路+铁路 | 16 | 13 | 26 | 铁路到 G + 公路 G→H |
| C→H | 三种均可 | 16 | 2 | 26 | 费用/距离走混合，时间走航空 |
| A→G | 仅公路 | 55 | 52 | 74 | 公路链 |
| A→G | 仅铁路 | 39 | 7 | 44 | 铁路 A→C→E→G |
| A→G | 三种均可 | 27 | 7 | 44 | 费用/距离混合，时间铁路 |
| H→A | 仅公路 / 仅铁路 | 不可达 | 不可达 | 不可达 | H 只有航空出边 |
| H→A | 仅航空 | 90 | 2 | 130 | H→A 航空可达 |
| H→A | 三种均可 | 90 | 2 | 130 | 反方向可达 |

> 注意：以上结果假设 Floyd 正确按所勾选交通方式过滤。如果 `floyd.cpp` 中 `if (selected.isAllowed(mode)) continue;` 缺少 `!`，Floyd 查询结果会与上表不符，应改为 `if (!selected.isAllowed(mode)) continue;`。

#### 初始道路最小生成树

加载 `city_transport_full_test.txt` 后执行“道路修建（MST）”：

```text
连通，共 7 条道路，总成本 56
A -- B  费用: 10
B -- C  费用: 8
C -- D  费用: 12
D -- E  费用: 6
E -- F  费用: 4
F -- G  费用: 9
G -- H  费用: 7
```

其中 A-B 取双向较小费用 10，C-D 取 12，**E-F 取双向较小费用 4**（F→E 费用 4 小于 E→F 的 10），铁路/航空边不参与。

#### 删除、新增与保存加载测试

1. 删除公路 `G -> H`：
   - 道路 MST 不连通，输出“未连通城市: H”、“已连通城市数: 7 / 8”；
   - 仅公路查询 A→H 变为不可达；三种方式均可查询 A→H 仍可达（可走航空）。
2. 在删除 G→H 的基础上新增公路 `D -> H`（费用 20、时间 9、距离 12）：
   - MST 重新连通，共 7 条道路，总成本 **69**；
   - 选中边：A-B 10、B-C 8、C-D 12、D-E 6、E-F 4、F-G 9、D-H 20。
3. 继续删除铁路 `C -> B`，保存到新文件后重新加载：
   - C→B 仅铁路从 9/4/7 变为不可达；
   - 加载后公路 G→H 仍不存在、公路 D→H 仍存在、铁路 C→B 仍不存在，城市数仍为 8，其他线路不变。

#### 连通性测试步骤

初始加载后 `isReachable`（全部交通方式、有向、允许换乘）应满足：

- A→H、H→A、C→B、B→C、A→G、A→D 均可达；
- 删除公路 G→H 后，A→H 仍可达（全方式利用航空），但仅公路 A→H 不可达；
- 再删除航空 H→A 后，H→A 不可达（H 无出边），A→H 仍可达；
- 再删除航空 C→H 和 G→H 后，H 成为孤立城市，A→H 和 H→A 均不可达。

---

## 8. 常见问题与注意事项

1. **Qt Creator 报 `Cannot find source file: .../ui/main_ui.cpp`**：确认 `project3\ui` 下存在 `main_ui.cpp`、`mainwindow.h`、`mainwindow.cpp`、`corebridge.h`、`corebridge.cpp`；并把 `CMakeLists.txt` 中 `qt_add_executable` 的 5 个 `ui/...` 路径改为 `${CMAKE_CURRENT_SOURCE_DIR}/ui/...`。
2. **报 `does not appear to contain CMakeLists.txt`**：确认 Qt Creator 打开的是同时包含 `main.cpp` 和 `CMakeLists.txt` 的项目根目录，而不是父目录或构建目录；清理旧构建目录后重新打开 `CMakeLists.txt`。
3. **CMake 找不到 Qt6**：在 Qt Creator 中选择 `Desktop Qt 6.12.x MinGW 64-bit` Kit；命令行构建时设置 `-DCMAKE_PREFIX_PATH="C:/Qt/6.12.1/mingw_64"`。
4. **链接报 MinGW 不匹配或运行时 DLL 错误**：使用 Qt 安装器自带的 MinGW 工具链（如 `C:\Qt\Tools\mingw1510_64\bin`），不要混用系统其他 MinGW；发布时用 `windeployqt` 复制 Qt DLL 和插件。
5. **中文乱码**：源文件统一保存为 UTF-8；`CMakeLists.txt` 已为 MSVC 添加 `/utf-8`，为 MinGW 添加 `-finput-charset=UTF-8 -fexec-charset=UTF-8`。
6. **Floyd 查询交通方式结果不对**：检查 `floyd.cpp` 中交通方式过滤是否为 `if (!selected.isAllowed(mode)) continue;`（`!` 不能少）。
7. **自定义哈希表未实现**：按课程项目最终决定保留 STL `unordered_map` 存储城市名映射，不实现自定义哈希表。
8. **MST 与路径算法的无向/有向差异**：路径查询、连通性按现有有向边处理；道路修建 MST 只使用公路并按无向道路取双向较小成本。
