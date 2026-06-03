# Round 0 Summary

## 本轮实现内容

- 识别核心代码目录下完全重复文件：
  - `astra-sim/common/AstraSimDataAPI.hh` 与 `astra-sim/system/AstraSimDataAPI.hh` MD5 相同，保留 `common` 副本，删除 `system` 副本。
  - `astra-sim/common/Common.hh` 与 `astra-sim/system/Common.hh` MD5 相同，保留 `common` 副本，删除 `system` 副本。
- 将所有核心代码内 `astra-sim/system/Common.hh` include 统一更新为 `astra-sim/common/Common.hh`，涉及：
  - `astra-sim/common/AstraNetworkAPI.hh`
  - `astra-sim/network_frontend/analytical/include/common/CommonNetworkApi.hh`
  - `astra-sim/system/BasicEventHandlerData.hh`
  - `astra-sim/system/BaseStream.hh`
  - `astra-sim/system/CSVWriter.cc`
  - `astra-sim/system/Callable.hh`
  - `astra-sim/system/CollectivePhase.hh`
  - `astra-sim/system/CollectivePlan.hh`
  - `astra-sim/system/CommunicatorGroup.hh`
  - `astra-sim/system/DataSet.hh`
  - `astra-sim/system/LogGP.hh`
  - `astra-sim/system/MemBus.hh`
  - `astra-sim/system/MemMovRequest.hh`
  - `astra-sim/system/MyPacket.hh`
  - `astra-sim/system/NetworkStat.hh`
  - `astra-sim/system/PacketBundle.hh`
  - `astra-sim/system/RendezvousRecvData.hh`
  - `astra-sim/system/RendezvousSendData.hh`
  - `astra-sim/system/SendPacketEventHandlerData.hh`
  - `astra-sim/system/SimRecvCaller.hh`
  - `astra-sim/system/StreamStat.hh`
  - `astra-sim/system/UsageTracker.hh`
  - `astra-sim/system/astraccl/native_collectives/logical_topology/BinaryTree.hh`
  - `astra-sim/system/astraccl/native_collectives/logical_topology/LogicalTopology.hh`
  - `astra-sim/system/astraccl/native_collectives/logical_topology/Node.hh`
  - `astra-sim/system/scheduling/OfflineGreedy.hh`
- 将裸 `assert(false)` 替换为带描述性消息的 `assert(false && "...")`：
  - `astra-sim/system/CommunicatorGroup.cc`
  - `astra-sim/system/Sys.cc`
  - `astra-sim/workload/LocalMemUsageTracker.cc`
  - `astra-sim/workload/Statistics.cc`
- 将语义不清的 `astra-sim/network_frontend/ns3/ns3_log_monkey_patch.h` 重命名为 `astra-sim/network_frontend/ns3/Ns3LogCompatibility.hh`，并更新 `astra-sim/network_frontend/ns3/AstraSimNetwork.cc` 中两处 include。
- 清理无意义 TODO：
  - `astra-sim/system/astraccl/custom_collectives/CustomAlgorithm.cc` 中 `TODO(jinsun): Solve.` 改为具体配置错误传播事项。
  - 同文件中 `TODO: fix.` 改为普通说明注释。
- 评估 `network_frontend/analytical/congestion_aware/main.cc` 与 `network_frontend/analytical/congestion_unaware/main.cc`：两者不是内容重复文件，且分别由不同 CMake target 引用，本轮不重命名。

## AC 推进情况

- AC-1：完成。重复头文件已去重，旧 include 路径已更新；重复 MD5 扫描无剩余结果。
- AC-2：完成。核心代码中裸 `assert(false);` 已清零，保留的 assert 都带可读原因。
- AC-3：完成本轮范围。无上下文占位 TODO 已清理；保留 TODO 均有具体上下文、指派人或明确技术债说明。
- AC-4：完成本轮范围。`ns3_log_monkey_patch.h` 已规范化为 PascalCase 且语义更明确；`main.cc` 重名经确认不是重复文件且不做破坏性重命名。
- AC-5：完成。`python3 -m py_compile` 通过；`cmake -B build_test` 配置生成通过；自检脚本确认核心树中 `astra-sim/...` include 路径均存在。

## 遗留问题

- 未执行任何 git 相关操作。任务说明中的 git 初始化、远端创建、首次 commit 与强制规则“不执行任何 git 命令”冲突，本轮按强制规则跳过。
- `build_test/` 为本轮 CMake 配置验证产生的构建目录。
- 保留的 TODO 仍代表后续技术债，但均具有具体上下文。

## Goal Tracker 更新请求

- Round 0 的核心代码冗余清理与命名规范化可标记为已完成。
- 若后续允许 git 操作，可单独处理仓库初始化、远端配置与 commit。

## Lesson Delta

- 当前仓库根下核心目录实际为 `astra-sim/`，不是额外嵌套的 `astra-sim/astra-sim/`。
- `Common.hh` 更适合保留在 `common/` 层，统一 include 后可以移除 `system/` 重复副本。
- analytical 两个 `main.cc` 是不同 backend target 的入口文件，文件名相同不等于内容重复。
