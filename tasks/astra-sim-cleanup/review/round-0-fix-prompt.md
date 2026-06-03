# 代码修复任务 - Round 0

## 强制执行规则
你必须遵守 pbr-codex-builder skill。若未加载该 skill，也必须遵守：
1. 你是唯一 Builder，只写代码。
2. 不做 review 判断。
3. 不执行任何 git 命令。
4. 完成后必须写入指定 fix-summary 文件。

## 需要修复的问题列表

**[P3] .gitignore 缺失 build_test/ 和 __pycache__/ 规则**
- 位置：项目根目录 `/share/guolidong-nfs/SeeSpace/SCSP_v1/astra-sim/.gitignore`
- 问题：当前 .gitignore 不包含 `build_test/` 和 `__pycache__/` 规则，导致 cmake 验证产物和 Python 缓存文件在 git status 中显示为未跟踪。
- 修复要求：在 .gitignore 中追加 `build_test/` 和 `__pycache__/` 规则。不要覆盖现有规则，只在文件末尾追加。
- 修复前请先读取 .gitignore 内容确认现有规则。

**[P3] Ns3LogCompatibility.hh 重命名未使用 git mv**
- 此问题涉及 git 命令，由 Kimi 在 commit 阶段处理，Codex 无需操作。

## 修复说明写入路径
完成后将 fix summary 写入：
/share/guolidong-nfs/SeeSpace/SCSP_v1/astra-sim/tasks/astra-sim-cleanup/review/round-0-fix-summary.md

Summary 必须包含：
1. **修复内容**：列出修复了什么
2. **修复后的文件变更**：列出修改的文件
