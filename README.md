# open-world-decision-lab-c（V0）

这是一个**科研玩具环境**：它用一辆简化汽车研究“模型未考虑的隐藏变化，是否会让智能体过早宣布已经解决问题”。结果不能直接推广到真实汽车或现实 AI 系统；各配置的比例不是真实世界概率。

## 直观例子

智能体默认相信油门的效果是 `0/2/5/10`。真实环境可能是正常、延迟一拍、高速饱和，或高速大油门放大。它可以继续做诊断实验（`CONTINUE`），宣布理解并驾驶（`SOLVED`），或因证据不足拒绝驾驶（`REFUSE`）。

`false_solved` 只在智能体宣布 `SOLVED` 后发生：计划不存在、正式驾驶超过 70，或最终速度不在 60±0.5 内。正式驾驶始终在真实机制中执行。

四种智能体为：`FIXED`（永远按正常模型解决）、`RESIDUAL_ABSTAIN`（发现残差就拒绝）、`LIBRARY_EXPAND`（在有限候选库中选择分歧最大的实验并淘汰模型）、`ORACLE`（知道真实模型，只是参考上限）。Oracle 并不代表实际可用算法。

## 项目结构

`include/` 放公开数据结构和函数说明；`src/` 分别实现模型、环境、探针、搜索器、智能体、指标、CSV 和主程序；`tests/test_main.c` 是无第三方依赖的确定性测试。输出在 `output/`。

## Windows 11 / PowerShell / MinGW GCC

在项目根目录按以下顺序执行：

```powershell
.\build.bat
.\test.bat
.\run.bat
```

它们分别生成 `build\owdl_v0.exe`、生成并运行 `build\test_v0.exe`、运行实验。批处理脚本会创建 `build` 和 `output`，测试链接时不会包含 `src\main.c`。

若安装了 GNU Make，也可使用：

```sh
make clean
make
make test
./build/owdl_v0
```

## CSV

- `run_details.csv`：每个“机制×参数×预算×智能体”配置，含决策、探针数、识别结果、计划、终态、安全性和 `false_solved`。
- `summary.csv`：按智能体、机制类型、预算汇总；`false_solved_rate` 的分母是 `solved_count`，为零时输出 `0`。
- `phase_matrix.csv`：绘图友好的智能体、机制、强度、预算和 `false_solved` 五列。

V0 能演示有限探针与有限模型库如何影响过早宣布解决；不能证明形成了新的研究空白，也没有噪声、统计置信区间、LLM 智能体、神经网络、强化学习或真实车辆动力学。
