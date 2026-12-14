# soc-learning — 自研 SoC 与存储子系统：从电路到应用的全栈实验课

> 结构对齐 LC-3 / Nand2Tetris / 一生一芯 / MIT xv6 labs。
> 一边学（前置知识）一边做（实操），每个实验都有验收句。

## 课程结构（23 个 Lab，详见 docs/curriculum.md）

```
S3 应用          L23 Qt 交互工具
S2 工具链/编译器   L19 ELF·链接 · L20 自研语言编译器
S1 固件/OS        L13 Linux 引导 · L15 用户态 MMIO · L18 UIO+带宽
═══════ ISA / 总线协议 / ABI ═══════
H6 SoC/物理       L12 LiteX 集成 · L16 预编译上板 · L17 自定义 bitstream · L18 7020
H5 微架构         L10 单周期核 · L11 集成 CPU · L14 流水线+cache(stretch)
H4 互连           L6 Wishbone · L7 AXI-Lite · L8 桥 · L9 延迟/吞吐/冲突
H3 存储           L4 寄存器堆 · L5 SRAM 子系统 · L9 冲突扫描
H2 数字逻辑       L2 ALU 对拍 · L3 UART/FSM
H1 器件           L1 从开关到逻辑门
横切 X1 验证方法学（TB/对拍/断言） X2 EDA/MC（L21 tiling+views · L22 OpenLane）X3 环境
```

## 状态

- ✅ 已完成（仿真侧）：L5/7/8/9/11/12/13/15（详见 docs/curriculum.md 的进度表）
- 🔵 进行中/待做：L1→L2→L3→L4→L6→L10（无硬件依赖，先行）
- ⏸ 等硬件：L16/17（Nexys Video 到货 + Vivado）、L18（7020 启动卡）
- ⚪ stretch：L14 自研核流水线、L22 OpenLane

## 输入源与覆盖

每个 Lab 文档内含「输入源清单与覆盖映射」：声明该 Lab 的知识内容实读自哪些原始资料
（0007 档案：DDCA 讲义/NPTEL 字幕全文/Patt-Patel 原书/Nand2Tetris 原书/EECS151 字幕/OpenRAM 源码…），
并列出对应课程章节——**学完实验 = 覆盖那些课程的对应章节**。

## 目录

- `labs/` — 每个实验一个子目录（RTL + testbench + Makefile + 笔记）
- `knowledge/` — 前置知识讲义/笔记（按层组织）
- `tools/` — 可复用脚本（仿真、扫描、Qt 工具）
- `docs/` — 课程大纲、决策记录、板卡资料
- `evidence/` — 验收证据（日志/截图/波形导出）

## 环境（2026-12-14 修订：四类环境，各司其职）

| 环境 | 角色 | 工具栈 | 什么时候用 |
|---|---|---|---|
| **Windows（OMEN）** | 日常实验主力 | Digital + Icarus Verilog（含 GTKWave）+ Git Bash | 小/中仿真、GUI、波形查看 |
| **Mac** | 日常实验备选 | Digital + Verilator（brew）+ GTKWave | 与 Windows 等价，随手用 |
| **Linux 开发机（WSL / 树莓派 / 单板）** | 轻量 Linux 侧 | 与服务器同栈的小型子集（iverilog/verilator/gcc/git） | Linux 侧日常开发与轻量验证 |
| **AI 服务器（Linux，Pop!_OS，32 核/62G）** | **重载专用**：大型构建、长仿真、综合、CI | Verilator/LiteX/Buildroot/Qt/Vivado(未来) | **仅当任务耗资源时**（全 SoC 仿真、bitstream、批量扫描）；一律后台跑+写日志 |

原则：**本机能做的不到服务器做**；上服务器必须 `nohup/setsid` 后台 + 日志落盘（连接会断，任务不能断）。
四环境共享同一 GitHub 仓库；Git 是唯一同步通道。

## 硬件

- Nexys Video（XC7A200T，Digilent 410-316）— 主板
- 正点原子 ZYNQ 7020（XC7Z020）— ARM 硬核 + 我们的 IP（辅）

## 相关

- 面试准备主线：Life OS Task 0007（ARM China Memory Compiler）
- 课程与决策细节：Life OS Task 0008 `02-learning.md` / `01-background.md`
