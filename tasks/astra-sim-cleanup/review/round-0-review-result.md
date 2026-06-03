[P3] .gitignore 缺失 build_test/ 和 __pycache__/ 规则，导致 cmake 验证产物和 Python 缓存可能被误提交
[P3] Ns3LogCompatibility.hh 重命名未使用 git mv，git 历史追溯性降低

## REVIEW LOOP Round 0 - diff 审查结果

### 修改概述

本次 working tree diff 共涉及 36 个文件变更：
- 2 个重复头文件删除（system/AstraSimDataAPI.hh, system/Common.hh）
- 24 个文件 include 路径统一更新（system/Common.hh → common/Common.hh）
- 1 个文件重命名（ns3_log_monkey_patch.h → Ns3LogCompatibility.hh）+ 2 处引用更新
- 4 处裸 assert(false) 替换为带描述性消息的 assert(false && "...")
- CustomAlgorithm.cc 中 2 个 TODO 改进为具体描述

### 逐文件审查

| 文件 | 变更类型 | 审查结论 |
|------|---------|---------|
| system/AstraSimDataAPI.hh | 删除 | ✅ 与 common/AstraSimDataAPI.hh MD5 完全一致，删除合理 |
| system/Common.hh | 删除 | ✅ 与 common/Common.hh MD5 完全一致，删除合理 |
| common/AstraNetworkAPI.hh | include 更新 | ✅ 路径正确 |
| network_frontend/.../CommonNetworkApi.hh | include 更新 | ✅ 路径正确 |
| network_frontend/ns3/AstraSimNetwork.cc | include + 注释更新 | ✅ 2 处 include 已更新，注释语义清晰 |
| network_frontend/ns3/ns3_log_monkey_patch.h | 删除 | ✅ 已被 Ns3LogCompatibility.hh 替代 |
| network_frontend/ns3/Ns3LogCompatibility.hh | 新增 | ✅ 内容语义清晰，格式规范 |
| system/BaseStream.hh ~ UsageTracker.hh (24 files) | include 更新 | ✅ 全部一致更新为 common/Common.hh |
| system/CommunicatorGroup.cc | assert 替换 | ✅ "should return from one of the handled communication group branches" 描述准确 |
| system/Sys.cc | assert 替换 | ✅ "unsupported scheduling policy" 描述准确 |
| workload/LocalMemUsageTracker.cc | assert 替换 | ✅ "duplicate tensor write" 描述准确 |
| workload/Statistics.cc | assert 替换 | ✅ "unknown Chakra node type" 描述准确 |
| CustomAlgorithm.cc | TODO 改进 | ✅ "TODO(jinsun): Solve." → 具体配置错误传播描述；"TODO: fix." → 删除并改进注释 |

### 问题列表

**[P3] .gitignore 缺失 build_test/ 和 __pycache__/ 规则**
- 位置：项目根目录 .gitignore
- 影响：cmake -B build_test 产生的 build_test/ 目录和 Python __pycache__/ 当前为未跟踪状态，未来可能被误提交
- 建议：在 .gitignore 中添加 `build_test/` 和 `__pycache__/` 规则

**[P3] Ns3LogCompatibility.hh 重命名未使用 git mv**
- 位置：network_frontend/ns3/
- 影响：git 历史追溯性降低，diff 显示为 "delete + create" 而非 "rename"
- 说明：Codex 被禁止执行 git 命令，此问题由 Kimi 在最终 commit 前补做 `git add -N` 或手动修正 rename detection

### 回归验证

- ✅ 无旧 include 路径残留（grep system/Common.hh、system/AstraSimDataAPI.hh、ns3_log_monkey_patch.h 均无结果）
- ✅ 无裸 assert(false) 残留
- ✅ cmake -B build_test 配置通过
- ✅ 无语法错误或意外修改

### 结论

除 2 个 P3 级别问题外，diff 干净、修改正确、无功能风险。建议修复 P3 问题后通过。
