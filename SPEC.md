# LRU / LFU Cache Visualizer Specification

## 1. 项目名称

**Cache Visualizer：LRU / LFU 缓存可视化模拟器**

---

## 2. 项目目标

本项目旨在使用 C++ 实现一个完整的缓存策略模拟器，同时实现 **LRU（Least Recently Used）** 与 **LFU（Least Frequently Used）** 两种缓存算法，并提供统一的命令接口、统计系统和可视化输出。

项目从一开始即采用模块化架构，同时支持两种缓存实现，而不是先实现单独的 LRU 再扩展。

项目核心目标包括：

1. 实现统一的缓存接口 `ICache`。
2. 同时实现 **LRU Cache** 与 **LFU Cache**。
3. 实现 **TTL（Time To Live）过期机制**。
4. 实现缓存统计系统。
5. 实现终端可视化输出。
6. 实现 Compare 模式，对同一操作序列同时驱动 LRU 与 LFU。
7. 支持 Trace 文件批量执行。
8. 使用 CMake 构建完整项目。
9. 提供单元测试与示例数据。

---

# 3. 技术栈

## 3.1 编程语言

项目使用：

```text
C++17 或更高版本
```

必须使用：

```text
C++17
CMake
```

推荐使用：

```text
GoogleTest
```

---

## 3.2 标准库依赖

项目应尽量使用 C++ 标准库完成：

```cpp
#include <unordered_map>
#include <list>
#include <map>
#include <chrono>
#include <optional>
#include <string>
#include <sstream>
#include <iostream>
#include <fstream>
#include <memory>
#include <iomanip>
#include <vector>
```

---

## 3.3 非必须第三方库

可选：

```text
fmt
rang
GoogleTest
CLI11
```

第一版不强制要求。

---

# 4. 项目范围

## 4.1 必须实现

```text
统一 ICache 接口
LRU Cache
LFU Cache
TTL 过期机制
容量限制
缓存统计
命令行交互
Trace 文件执行
Compare 模式
终端可视化
CMake 构建
单元测试
README
```

---

## 4.2 可选实现

```text
彩色终端输出
JSON 导出
CSV 导出
Benchmark
GUI 可视化
多线程版本
```

---

## 4.3 明确不做

```text
Redis 协议兼容
网络服务
分布式缓存
持久化数据库
多进程共享缓存
生产级高并发缓存
```

---

# 5. 核心概念

## 5.1 LRU

LRU（Least Recently Used）：

```text
淘汰最近最少使用的数据。
```

推荐结构：

```text
unordered_map<Key, list<Node>::iterator>
list<Node>
```

复杂度要求：

| 操作    | 时间复杂度 |
| ----- | ----- |
| get   | O(1)  |
| put   | O(1)  |
| erase | O(1)  |

---

## 5.2 LFU

LFU（Least Frequently Used）：

```text
淘汰访问频率最低的数据。
```

平局规则：

```text
频率相同时，淘汰最久未访问的数据。
```

推荐结构：

```text
unordered_map<Key, Node>
unordered_map<int, list<Key>>
unordered_map<Key, list<Key>::iterator>
minFreq
```

复杂度要求：

| 操作    | 时间复杂度 |
| ----- | ----- |
| get   | O(1)  |
| put   | O(1)  |
| erase | O(1)  |

---

## 5.3 TTL

TTL 表示缓存项生命周期。

```cpp
expireAt = now + ttlMs;
```

过期条件：

```cpp
now >= expireAt
```

过期元素必须：

```text
从缓存中删除
计入 expired 统计
不参与容量计算
```

---

# 6. 系统运行模式

程序必须支持三种运行模式：

```text
lru
lfu
compare
```

---

## 6.1 LRU 模式

仅运行 LRU Cache。

所有命令作用于：

```text
LRUCache
```

---

## 6.2 LFU 模式

仅运行 LFU Cache。

所有命令作用于：

```text
LFUCache
```

---

## 6.3 Compare 模式

同时运行：

```text
LRUCache
LFUCache
```

所有命令同时作用于两个缓存。

例如：

```text
put A 100 5000
```

应同时执行：

```text
LRU.put(...)
LFU.put(...)
```

统计独立维护。

---

# 7. 功能需求

## 7.1 基础命令

```text
put <key> <value> <ttl_ms>
get <key>
del <key>
sleep <ms>
stats
print
compare
reset
load <file>
help
exit
```

---

## 7.2 put

格式：

```text
put <key> <value> <ttl_ms>
```

要求：

```text
不存在则插入
存在则更新
TTL 更新
容量满时执行淘汰
puts++
```

边界条件：

```text
ttl_ms <= 0
capacity = 0
重复 key
空 key
```

---

## 7.3 get

格式：

```text
get <key>
```

要求：

```text
命中返回 value
未命中返回 MISS
过期返回 MISS
hits++
misses++
expired++
```

LRU：

```text
移动到最近使用位置
```

LFU：

```text
freq++
```

---

## 7.4 del

格式：

```text
del <key>
```

要求：

```text
存在则删除
不存在不报错
不计入 eviction
```

---

## 7.5 sleep

格式：

```text
sleep <ms>
```

要求：

```text
暂停指定时间
用于 TTL 测试
```

---

## 7.6 stats

输出：

```text
capacity
current_size
puts
hits
misses
hit_rate
evictions
expired
```

Compare 模式：

```text
同时输出 LRU 与 LFU
```

---

## 7.7 print

LRU 示例：

```text
LRU Cache:
Most Recent -> [A] [B] [C] <- Least Recent
```

LFU 示例：

```text
LFU Cache:
freq=1: [D]
freq=2: [B]
freq=4: [A]
```

Compare 模式：

```text
同时输出两种缓存状态
```

---

## 7.8 compare

仅在 Compare 模式下有效。

输出：

```text
Algorithm | Hits | Misses | Hit Rate | Evictions | Expired
LRU       | ...
LFU       | ...
```

---

## 7.9 reset

要求：

```text
清空缓存
清空统计
恢复初始状态
```

---

## 7.10 load

格式：

```text
load <file>
```

要求：

```text
逐行执行
支持注释
支持空行
错误不中断执行
```

---

# 8. 命令行参数

程序启动时支持：

```text
--capacity <n>
--mode <lru|lfu|compare>
--trace <file>
--silent
--no-color
--help
```

示例：

```bash
cache_visualizer --capacity 3 --mode compare
```

---

# 9. 模块设计

## 9.1 项目结构

```text
cache-visualizer/
├── CMakeLists.txt
├── README.md
├── SPEC.md
├── include/
│   ├── ICache.hpp
│   ├── CacheStats.hpp
│   ├── CacheEntry.hpp
│   ├── LRUCache.hpp
│   ├── LFUCache.hpp
│   ├── Command.hpp
│   ├── CommandParser.hpp
│   ├── Simulator.hpp
│   ├── CompareSimulator.hpp
│   └── Renderer.hpp
├── src/
│   ├── LRUCache.cpp
│   ├── LFUCache.cpp
│   ├── CommandParser.cpp
│   ├── Simulator.cpp
│   ├── CompareSimulator.cpp
│   ├── Renderer.cpp
│   └── main.cpp
├── tests/
│   ├── test_lru.cpp
│   ├── test_lfu.cpp
│   ├── test_ttl.cpp
│   ├── test_compare.cpp
│   └── test_parser.cpp
├── examples/
│   ├── basic.trace
│   ├── ttl.trace
│   └── compare.trace
└── docs/
    └── design.md
```

---

## 9.2 ICache 接口

所有缓存实现必须继承：

```cpp
class ICache {
public:
    virtual ~ICache() = default;

    virtual std::optional<std::string> get(
        const std::string& key
    ) = 0;

    virtual void put(
        const std::string& key,
        const std::string& value,
        int ttlMs
    ) = 0;

    virtual bool erase(
        const std::string& key
    ) = 0;

    virtual void clear() = 0;

    virtual void cleanupExpired() = 0;

    virtual CacheStats stats() const = 0;

    virtual std::string render() const = 0;

    virtual std::string name() const = 0;
};
```

---

## 9.3 CacheStats

```cpp
struct CacheStats {
    long long puts = 0;
    long long hits = 0;
    long long misses = 0;
    long long evictions = 0;
    long long expired = 0;

    double hitRate() const;
};
```

---

## 9.4 CacheEntry

```cpp
struct CacheEntry {
    std::string key;
    std::string value;
    std::chrono::steady_clock::time_point expireAt;
};
```

LFU：

```cpp
struct LFUEntry {
    std::string key;
    std::string value;
    int freq;
    std::chrono::steady_clock::time_point expireAt;
};
```

---

# 10. LRU 详细要求

## 10.1 数据结构

```cpp
std::list<CacheEntry> items;
std::unordered_map<
    std::string,
    std::list<CacheEntry>::iterator
> table;
```

---

## 10.2 不变量

```text
table.size() == items.size()
链表头部为最近使用
链表尾部为最久未使用
所有 iterator 有效
```

---

## 10.3 淘汰规则

容量满时：

```text
淘汰链表尾部元素
```

---

# 11. LFU 详细要求

## 11.1 数据结构

```cpp
struct Node {
    std::string key;
    std::string value;
    int freq;
    TimePoint expireAt;
};

std::unordered_map<std::string, Node> nodes;
std::unordered_map<int, std::list<std::string>> freqLists;
std::unordered_map<
    std::string,
    std::list<std::string>::iterator
> positions;

int minFreq;
```

---

## 11.2 不变量

```text
每个 key 只属于一个频率桶
minFreq 始终正确
空缓存时 minFreq = 0
```

---

## 11.3 淘汰规则

容量满时：

```text
从 freqLists[minFreq] 尾部淘汰
```

即：

```text
最低频率
且最久未访问
```

---

# 12. TTL 要求

必须使用：

```cpp
std::chrono::steady_clock
```

清理策略：

```text
get 时检查
put 前清理
print 前清理
```

允许：

```text
cleanupExpired() 为 O(n)
```

---

# 13. 可视化要求

必须展示：

```text
key
value
TTL
访问顺序
频率
```

Compare 模式：

```text
LRU 与 LFU 并排或连续展示
```

---

# 14. 错误处理要求

必须处理：

```text
未知命令
参数不足
非法整数
负 TTL
负 sleep
非法 mode
不存在文件
```

程序不得崩溃。

---

# 15. 边界条件

必须覆盖：

```text
capacity = 0
capacity = 1
ttl = 0
ttl = 1
重复 put
连续 get
连续淘汰
过期后访问
删除不存在 key
```

LRU 特殊测试：

```text
访问顺序变化
尾部淘汰
```

LFU 特殊测试：

```text
频率增长
minFreq 更新
同频率 LRU 淘汰
```

---

# 16. 测试要求

## 16.1 LRU

```text
命中
未命中
更新
淘汰
TTL
容量边界
```

---

## 16.2 LFU

```text
频率增长
minFreq
淘汰
TTL
容量边界
```

---

## 16.3 Compare

```text
同一操作驱动两个缓存
统计独立
结果正确
```

---

## 16.4 Parser

```text
合法命令
非法命令
trace 文件
注释
空行
```

---

# 17. 示例 Trace

## basic.trace

```text
put A 100 10000
put B 200 10000
put C 300 10000
get A
put D 400 10000
print
stats
```

---

## ttl.trace

```text
put A 100 1000
get A
sleep 1200
get A
stats
```

---

## compare.trace

```text
put A 100 10000
put B 200 10000
put C 300 10000
get A
get A
get B
put D 400 10000
compare
print
```

---

# 18. 性能要求

LRU：

```text
get O(1)
put O(1)
erase O(1)
```

LFU：

```text
get O(1)
put O(1)
erase O(1)
```

TTL 清理：

```text
允许 O(n)
```

---

# 19. 代码质量要求

```text
通过 C++17 编译
无内存泄漏
无悬空迭代器
无未定义行为
非法输入不崩溃
```

风格：

```text
PascalCase 类名
camelCase 函数名
模块化设计
避免超长函数
```

---

# 20. 开发里程碑

## Milestone 1：项目骨架

```text
CMake
目录结构
ICache
CacheStats
CommandParser
```

---

## Milestone 2：LRU 与 LFU 同步实现

```text
LRUCache
LFUCache
TTL
Stats
```

完成标准：

```text
两个缓存均可独立运行
```

---

## Milestone 3：Simulator

```text
命令解析
交互模式
Trace 执行
```

---

## Milestone 4：Compare 模式

```text
CompareSimulator
双缓存同步驱动
统计对比
```

---

## Milestone 5：测试与文档

```text
GoogleTest
README
Examples
Design Docs
```

---

# 21. README 最低要求

```text
项目简介
构建方法
运行方法
命令说明
LRU 原理
LFU 原理
TTL 原理
Compare 模式
示例 Trace
```

---

# 22. 验收标准

```text
1. 成功编译
2. LRU 正确
3. LFU 正确
4. TTL 正确
5. Compare 正确
6. Trace 正确
7. Stats 正确
8. 单元测试通过
9. README 完整
10. 非法输入不崩溃
```

---

# 23. 推荐实现顺序

```text
1. 项目结构与 CMake
2. CacheStats
3. ICache
4. LRUCache
5. LFUCache
6. TTL
7. Renderer
8. CommandParser
9. Simulator
10. CompareSimulator
11. Trace Loader
12. Unit Tests
13. README
```

---

# 24. 最小可交付版本

最小可交付版本必须包含：

```text
ICache
LRUCache
LFUCache
TTL
Stats
CommandParser
Simulator
Compare Mode
CMake
```

---

# 25. 完整版本可交付内容

```text
LRUCache
LFUCache
TTL
Compare Mode
Trace Loader
Renderer
Unit Tests
README
SPEC
Examples
CMake
```

---

# 26. 后续扩展方向

## 26.1 GUI

```text
Qt
Dear ImGui
SFML
Web 前端
```

---

## 26.2 更多缓存策略

```text
FIFO
MRU
ARC
2Q
TinyLFU
```

---

## 26.3 服务化

```text
TCP Server
HTTP Server
REST API
```

---

## 26.4 Benchmark

```text
吞吐量
延迟
内存占用
大规模 Trace
```

---

# 27. 总结

本项目从一开始即要求同时实现 LRU 与 LFU 两种缓存策略，并通过统一接口、统一命令系统和 Compare 模式进行对比分析。

项目重点在于理解：

```text
哈希表
双向链表
频率桶
TTL 生命周期管理
缓存淘汰策略
接口抽象
命令解析
测试设计
复杂度分析
```

最终目标是完成一个结构清晰、可扩展、可测试、可对比分析的缓存策略模拟器。
