# Round 0 任务：astra-sim 核心代码冗余清理与命名规范化

## 强制执行规则
你必须遵守 pbr-codex-builder skill。若未加载该 skill，也必须遵守：
1. 你是唯一 Builder，只写代码。
2. 不做 review 判断。
3. 不执行任何 git 命令。
4. 完成后必须写入指定 summary 文件。
5. 不做文件删除操作（除非明确确认无引用）。
6. 所有变更必须通过 patch 或 write_file 工具完成，不直接输出代码到对话中。
7. 每次修改文件后，检查是否有 include 路径需要更新。
8. 修改前先在相关文件中搜索所有引用，确认修改的安全性。

## 项目目录
/share/guolidong-nfs/SeeSpace/SCSP_v1/astra-sim

## 核心代码目录
/share/guolidong-nfs/SeeSpace/SCSP_v1/astra-sim/astra-sim/

## 本轮需完成的工作

基于以下 plan.md 的要求，完成所有 AC 的实现：

---

# astra-sim 核心代码冗余清理与命名规范化

## Goal Description

对 astra-sim 核心代码目录（`astra-sim/astra-sim/`）进行非破坏性的冗余清理与命名规范化，消除重复文件、裸 `assert(false)`、无意义占位符，统一文件与变量命名风格，降低代码混乱性。不触碰 `extern/` 第三方子模块、`.github/` CI 工作流、`build/` 构建产物。所有改动必须保证现有功能不被破坏。

## Acceptance Criteria

- **AC-1: 重复文件去重**
  - Positive Tests：核心代码目录下内容完全相同的重复头文件/源文件已被识别，仅保留一份在合理位置，其余副本删除，所有 `#include` 引用路径已更新并可通过文本搜索验证无残留旧路径。
  - Negative Tests：不允许删除唯一副本导致编译引用断裂；不允许子模块（`extern/`）内的文件被移动或删除。

- **AC-2: 裸 assert(false) 规范化**
  - Positive Tests：核心代码中所有裸 `assert(false);`（无消息或仅注释说明）已替换为带描述性消息的 `throw std::runtime_error(...)` 或 `std::invalid_argument(...)`，或保留 `assert(false && "描述");` 形式，使得错误原因在崩溃日志中可读。
  - Negative Tests：不允许替换为改变控制流逻辑的代码；不允许引入新的编译错误。

- **AC-3: 空模板与无意义占位符清理**
  - Positive Tests：核心代码中已识别出无实现体、无调用、或仅有空语句的函数/类/文件，已添加 `[[deprecated]]` 标记或注释说明，或已删除经确认确实未引用的空文件；TODO 注释中仅保留有实际跟踪价值的条目，清理掉无意义的占位 TODO（如 `// TODO: fix`、`// TODO: implement` 等无上下文的条目）。
  - Negative Tests：不允许删除仍有调用链的函数或文件；不允许清理掉带有具体上下文和指派人的有效 TODO。

- **AC-4: 文件命名与变量命名规范化**
  - Positive Tests：核心代码目录下，文件名混用 CamelCase/snake_case/UPPER_CASE 等风格的不一致项已被识别并统一为一种风格（优先与项目现有主流风格保持一致）；明显具有误导性或拼写错误的变量/类/文件名已被重命名（如 `ns3_log_monkey_patch.h` 等语义不清的文件名进行评估），所有引用路径已同步更新。
  - Negative Tests：不允许重命名公共 API 中已被外部依赖的头文件；不允许引入破坏性重命名（即重命名后 `#include` 路径断裂）。

- **AC-5: 无回归验证**
  - Positive Tests：清理后的代码在语法层面无错误（通过 `python3 -m py_compile` 对任何 Python 脚本进行验证，或通过 C++ 编译器/语法检查工具对修改过的 `.cc`/`.hh` 文件进行编译验证）；项目根目录 `CMakeLists.txt` 仍可正常配置（如环境允许执行 `cmake -B build_test` 且不报错）。
  - Negative Tests：不允许引入语法错误、头文件缺失或路径断裂；不允许导致现有单元测试或示例脚本失败。

## Implementation Notes

- **Git 重新初始化要求**：执行清理前，必须先删除现有 `.git/` 目录，重新 `git init` 初始化仓库，并在用户 GitHub 账号（`guold1107`）下新建远端仓库 `astra-sim`，配置远端后执行首次 commit。原有未暂存修改（Dockerfile、.github/workflows 等外围文件）在清理阶段不纳入新仓库，仅提交核心代码相关的规范化变更。
- 代码中禁止出现 AC-、Milestone、Step、Phase 等 plan 标记。
- 所有文件删除操作前，必须先全局搜索确认该文件无任何 `#include`、源文件引用或构建系统引用。
- 重命名文件使用 `git mv` 以保持历史可追溯。
- C++ 项目编译验证：若环境具备依赖，可执行 `cmake -B build_test` 做配置验证；若缺少 ns-3 等外部依赖导致 cmake 报错，则仅要求语法层面无头文件引用错误（通过 `grep -r` 验证 include 路径）。
- 对于命名规范，优先以当前项目已有文件的主流风格为准（观察 `BaseStream.cc`, `CollectivePhase.cc`, `Sys.cc` 等核心文件，项目主流风格为 PascalCase 文件名 + CamelCase 类名）。
- 不修改 `extern/`, `.github/`, `build/`, `docs/` 等目录内容。
- 所有变更必须通过 `git diff` 可审查，禁止隐式或批量重写不可读。

## Path Boundaries

- **可接受的实现范围**：`astra-sim/astra-sim/` 目录下的 `.cc`, `.hh`, `.h`, `.cpp`, `.hpp` 文件；项目根目录下与核心代码直接相关的脚本（如 `utils/` 下非安装类的辅助脚本）。
- **不可接受的方向**：修改 `extern/` 下任何子模块内容；修改 `.github/workflows` 或 CI 脚本；修改 `Dockerfile` 或构建环境；删除仍有外部引用的文件；进行大规模重构改变类结构或 API 签名。

---

## 已知需要处理的问题清单（来自前置检查）

1. **重复文件**：
   - `astra-sim/common/AstraSimDataAPI.hh` 与 `astra-sim/system/AstraSimDataAPI.hh` MD5 完全相同
   - `astra-sim/common/Common.hh` 与 `astra-sim/system/Common.hh` 内容需确认
   - `astra-sim/network_frontend/analytical/congestion_aware/main.cc` 与 `astra-sim/network_frontend/analytical/congestion_unaware/main.cc` 需确认

2. **裸 assert(false)**：
   - `astra-sim/system/CommunicatorGroup.cc:    assert(false);`
   - `astra-sim/system/Sys.cc:    assert(false);`
   - `astra-sim/workload/LocalMemUsageTracker.cc:      assert(false);`
   - `astra-sim/workload/Statistics.cc:        assert(false);`

3. **TODO 注释**：
   - `network_frontend/ns3/AstraSimNetwork.cc: // TODO: Migrate to yaml`
   - `network_frontend/ns3/entry.h: // TODO: It seems we *can* obtain the tag...`
   - `system/Sys.cc: // TODO(jinsun): For custom collective...`
   - `system/Sys.cc: // TODO: Need to find a better way for negative queue id...`
   - `workload/HardwareResource.cc: // TODO: HardwareResource.cc should be moved...`
   - `workload/Workload.cc: // TODO: parametrize the number of available hardware resources`
   - `workload/Workload.cc: // TODO: someway to identify this metadata node...`
   - `workload/Workload.cc: // TODO: comm_tag? which is used to distinguish...`
   - `workload/Workload.cc: // TODO: implement broadcast, for now just replay`
   - `system/astraccl/custom_collectives/CustomAlgorithm.cc: // TODO(jinsun): Solve.`
   - `system/astraccl/custom_collectives/CustomAlgorithm.hh: * TODO: Add a verifier...`
   - `system/astraccl/custom_collectives/CustomAlgorithm.hh: * TODO: merge with impl in Workload layer.`
   - `system/astraccl/CollectiveImplLookup.hh: * TODO: There is currently no safeguard...`

4. **命名不一致**：
   - `ns3_log_monkey_patch.h` 语义不清
   - `main.cc` 在不同目录下重复出现

## 具体要求

请按以下顺序执行：

### 步骤 1：识别重复文件
使用 find + md5sum 或 diff 找出所有内容完全相同的文件对，记录结果。

### 步骤 2：处理重复文件
对于每对重复文件：
- 搜索所有 `#include` 引用，确认引用情况
- 决定保留哪个副本（优先保留被引用更多的，或位于更核心位置的）
- 更新所有 include 路径
- 删除多余副本
- 验证无残留旧路径引用

### 步骤 3：处理裸 assert(false)
对于每个裸 `assert(false)`：
- 阅读上下文，理解其触发条件
- 替换为带描述性消息的 `assert(false && "描述")` 或 `throw std::runtime_error("...")`
- 确保替换不改变控制流

### 步骤 4：清理 TODO 注释
对于每个 TODO：
- 判断是否有具体上下文和指派人（如 `TODO(jinsun)` 是有效的）
- 无意义的占位 TODO（如仅 `TODO: fix`、`TODO: implement`）可删除
- 保留有具体上下文的 TODO

### 步骤 5：命名规范化
评估以下命名问题：
- `ns3_log_monkey_patch.h` 是否需要更清晰的名称
- `main.cc` 在不同目录下的重复问题
- 其他命名不一致问题

### 步骤 6：验证
- 搜索所有修改过的 include 路径，确保无断裂
- 检查是否有语法错误
- 运行 `cmake -B build_test` 验证（如果环境允许）

## Summary 文件写入路径
完成后将 summary 写入：
/share/guolidong-nfs/SeeSpace/SCSP_v1/astra-sim/tasks/astra-sim-cleanup/impl/round-0-summary.md

Summary 必须包含以下部分：
1. **本轮实现内容**：列出所有修改的文件和具体改动
2. **AC 推进情况**：逐条说明每个 AC 的完成状态
3. **遗留问题**：未完成或需要下一轮处理的问题
4. **Goal Tracker 更新请求**：如果有状态需要更新
5. **Lesson Delta**：本轮学到的经验
