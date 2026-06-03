# Plan Quiz

## Q1：关于重复文件去重的策略
在 `astra-sim/astra-sim/` 下发现 `common/AstraSimDataAPI.hh` 和 `system/AstraSimDataAPI.hh` 内容完全相同（MD5一致）。根据 Plan 的 AC-1，正确的处理方式是什么？

A. 只保留 `common/` 下的副本，删除 `system/` 下的副本，不更新任何 include 路径  
B. 保留一份在 `common/` 下，删除 `system/` 下的副本，并将所有引用 `system/AstraSimDataAPI.hh` 的 `#include` 路径更新为 `common/AstraSimDataAPI.hh`  
C. 保留一份在 `system/` 下，删除 `common/` 下的副本，并更新所有 include 路径  
D. 同时保留两份，在 Plan 中标注但不删除，避免破坏任何引用  

## Q2：关于裸 assert(false) 的处理
在 `CommunicatorGroup.cc`、`Sys.cc` 等文件中发现裸 `assert(false);`（无描述性消息）。根据 Plan 的 AC-2，以下哪种替换方式**不被允许**？

A. `assert(false && "Unsupported collective algorithm type");`  
B. `throw std::runtime_error("Unsupported collective algorithm type");`  
C. `std::cerr << "Error: unsupported type" << std::endl; return -1;`  
D. `throw std::invalid_argument("Unsupported collective algorithm type");`  
