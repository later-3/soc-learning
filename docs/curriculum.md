# 0008 学习线：实验总图（v5，按子层逐一规划）

> 2026-12-13。承接 v4 结构（两栈一界两轴）。
> **设计原则见 `docs/design-principles.md`（全课程强制）：对标一流课程、知识—实验强绑定、
> 验收可机械执行、跨 Lab 回指、开源优先、负载可控。每个 Lab 头部须标对标对象。**本文件把**每个子层对应的 Lab**
> 规划到"是什么/做什么/验收/投入"，是完整的实验手册目录。
> 参考：一生一芯 F/E/D/C/B/A 阶段实验、Nand2Tetris P1–P12、MIT xv6 labs、
> LC-3、Harris DDCA、HDLBits、南大 ICS/OS、0007 `02e/02f/02i/02g` 资产。

---

## 图例

✅ 完成（证据在案）｜🔵 待做｜⚪ stretch
投入单位：h（小时），一生一芯口径的"中等水平学员"
每个 Lab 编号 `L<n>`；子层编号 `子层字母`。

---

# 硬件栈 H（自底向上）

## H1 器件层

### 1a MOSFET/CMOS 结构 → **L1 从开关到逻辑门** 🔵 6h
- 是什么：数字抽象的物理起点。理解"电压表示 0/1、晶体管是受控开关"。
- 做什么：
  ① hneemann/**Digital**（图形化仿真）搭 CMOS 反相器 + 与非门，逐相位看导通路径；
  ② Verilog 写 AND/OR/NOT/MUX 门级行为模型 + TB（真值表全扫）。
- 验收：TB 全过；书面答"CMOS 反相器静态功耗为何≈0"、"NMOS 传 0 强传 1 弱的原因"。
- 参考：Nand2Tetris P1 前置、DDCA §1.4-1.5、Digital 项目示例电路。

### 1b 版图/工艺概念 → **并入 L21 知识侧**（无独立实操）
- 是什么：工艺节点/光刻/标准单元/DRC 的概念图景。
- 做什么：读 NPTEL RTL-to-GDS 前两讲 + `02e` MC 七阶段；画出"RTL→网表→版图→掩膜"流程图。
- 验收：流程图 + 一页"标准单元是什么"笔记。
- 参考：0007 `02e`、NPTEL、Harris 19。

---

## H2 数字逻辑层

### 2a 组合逻辑 → **L2 32 位 ALU 与对拍** 🔵 8h
- 是什么：无状态计算电路；加法器家族与关键路径概念。
- 做什么：半加→全加→32 位行波加法器；扩展成 ALU（add/and/or/slt/eq）；
  写 **C 参考模型**，随机 10⁴ 组软硬件对拍。
- 验收：对拍 0 差异；书面答"行波进位延迟 O(N) 的原因、SLT 的符号位来源"。
- 参考：Nand2Tetris P2、DDCA ch5、HDLBits 加法器系列。

### 2b 时序逻辑 → **L3 寄存器·计数器·UART 发送器** 🔵 8h
- 是什么：状态与时间进入电路；同步设计规则的来源。
- 做什么：D 触发器/寄存器/计数器 TB；**UART-Tx**（FSM+移位+波特率分频，115200）；
  波形验证起始位/数据位/停止位。
- 验收：帧波形正确；书面答"亚稳态为何只能概率化"、"两级同步器原理"。
- 参考：DDCA ch3、一生一芯 F3、fpga4fun UART 教程。

### 2c 时钟/复位/亚稳态/同步规则 → 并入 L3 知识侧 + L17 时序报告
- 做什么：L3 末尾增加"故意违反建立时间"的实验（仿真观察 X 态传播）；L17 读真实 WNS。

---

## H3 存储层

### 3a 寄存器堆 → **L4 2R1W 寄存器堆** 🔵 4h
- 是什么：CPU 的最小存储形态。
- 做什么：32×32b，2 读口 1 写口，x0 恒零，写读同地址旁路；TB 含旁路用例。
- 验收：TB 全过；书面答"2R1W 为什么是 CPU 标准配置"。
- 参考：DDCA ch8、一生一芯 E5、Nand2Tetris P3（PC/寄存器部分）。

### 3b SRAM 阵列 → **L5 参数化 SRAM 子系统** ✅ 10198 checks
- 已完成：bank 按位选、字节使能 mask、同步读、读写计数。

### 3c bank/多端口 → **L9 冲突与量化（存储侧）** ✅
- 已完成：4 端口 banked + 15 组扫描（eff 0.25–0.998）。

### 3d 宏与 views 概念 → **L21 的前置知识**（读 OpenRAM/`02f`）

---

## H4 互连层

### 4a MMIO → **L6 最小 Wishbone 从设备** 🔵 4h
- 是什么：外设=地址；CPU 用读写指令控制世界。
- 做什么：把 L4 寄存器堆 + 2 个 CSR（ID/CTRL）包成 Wishbone slave + TB。
- 验收：TB 过；书面答"CPU 写 0x90000000 时数据流经哪些部件"。
- 参考：Wishbone B4 spec、LiteX 总线文档。

### 4b Wishbone → 并入 L6
### 4c AXI4-Lite → **L7 AXI-Lite 从设备** ✅ 4512+4696 checks
### 4d 桥 → **L8 WB↔AXI-Lite 桥** ✅ 43 checks

### 4d' 仲裁与量化 → **L9 延迟·吞吐·bank 冲突** ✅ 写 5 拍/读 6 拍 + 15 组表

---

## H5 微架构层

### 5a ISA → 并入 L10 前置（读 RISC-V 手册卷一，RV32I 子集）

### 5b 单周期数据通路 → **L10 手写 RV32I 子集单周期核** 🔵 14h
- 是什么：自己第一次把"存储+ALU+寄存器堆+控制"连成能执行程序的机器。
- 做什么：支持 lui/auipc/addi/add/sw/lw/beq/jal；数据通路图先行；TB 用
  0007 迁移的 CAFE 程序 + 自写指令级对拍（与 ISS 逐指令比对 PC/寄存器）。
- 验收：CAFE 程序终态正确 + ISS 对拍 0 差异。
- 参考：Nand2Tetris P5、DDCA ch6（RISC-V 单周期）、一生一芯 E5/D5、LC-3 附录 A。

### 5c 流水线/冒险/前递 → **L14 自研核流水线** ⚪ stretch
- 做什么：五级流水 + 数据前递 + load-use 冒险 stall + 分支 flush。
- 验收：arch-test 子集全绿 + 与单周期对拍。
- 参考：DDCA ch7、一生一芯 B 阶段（流水线 20h）。

### 5d cache → **并入 L14**（直接映射 4KB + 命中率统计；对照 L9 的冲突数据）
- 参考：DDCA ch8（cache 部分）、一生一芯 B（cache 20h）。

### 5e 特权级/MMU/Sv32 → **知识侧**（读 Learn the Architecture 的 A-profile 对应篇 + RISC-V 特权规范）
- 做什么：书面梳理"为什么 Linux 需要 MMU"；对照 PS 侧 ARM 的两阶段页表。
- 验收：一页对照表（RISC-V Sv32 vs ARMv7-A LPAE）。
- 参考：RISC-V 特权规范、`02i §8.5`（Learn the Architecture）。

---

## H6 SoC/物理实现层

### 6a 集成与地址空间 → **L12 LiteX 集成** ✅ sram0 @0x90000000
### 6b 时钟/复位域 → 并入 L3/L17 知识侧
### 6c FPGA 结构与 bitstream → **L16 上板 I：预编译件到 login** 🔵 6h
- 是什么：第一次让真实硅片执行我们的链路。
- 做什么：验机（410-316/XC7A200T/电源/DDR3）→ 烧 `linux-on-litex-vexriscv`
  预编译 nexys_video bitstream → `litex_term` 装载镜像。
- 验收：板上串口 `buildroot login:`（录屏）。
- 参考：项目 README（预编译件流程）、`02U §6.7`。

### 6d 时序收敛 → **L17 上板 II：自定义 bitstream** 🔵 12h
- 是什么：我们的 RTL 走完 synth→impl→bitstream，读真实 WNS。
- 做什么：`sim_ours.py` 移植成 nexys_video board 版 → `--build --load` →
  板上 `devmem 0x90000000`；时序报告截图存证。
- 验收：板上读写一致 + WNS≥0 截图。
- 参考：Vivado UG901/UG904、LiteX make.py。

### 6e 上板 bring-up → **L18 7020 双世界** 🔵 16h
- 是什么：ARM 硬核 + 我们的 IP（岗位同构形态）。
- 做什么：7020 出厂 SD 卡启动验证 → `ax7020` target 或手挂 AXI-GP →
  UIO 驱动（uio_pdrv_genirq + 设备树节点）→ ARM Linux 用户态读写 → 带宽实测进 Qt。
- 验收：ARM 侧读写一致 + Qt 显示真机数字。
- 参考：UG585、xv6-on-rocket（PS/PL 地址硬划分先例）、正点原子资料。

---

# 分界线：ISA + 总线协议 + ABI（Lab 10/11/15 已分别落地）

---

# 软件栈 S（自底向上）

## S1 固件与 OS 层

### 1a 启动链 → **L13 Linux 引导** ✅（OpenSBI→kernel→init 全链路日志）
### 1b 设备树 → 并入 L13（bootargs/DT 实验）+ L18（自写 sram0 节点）
### 1c 中断异常/syscall → **并入 L14**（CLINT/PLIC + 自研核 trap）与 L18（GIC/UIO 中断）⚪
### 1d 用户态 MMIO/UIO/驱动 → **L15 用户态 devmem** ✅ → **L18 的 UIO 驱动部分** 🔵
### 1e Buildroot → 并入 L13（已用其镜像）；进阶：自建 Buildroot 配方 ⚪

## S2 工具链与编译器层

### 2a gcc/ELF/链接脚本 → **L19 交叉编译·ELF·链接解剖** 🔵 4h
- 是什么：编译器如何把 C 变成 Lab 10 那种机器码。
- 做什么：把 CAFE 程序用 C+gcc 重写；`objdump -d` 对照手汇编；`readelf` 看 section；
  改链接脚本把数据段锚到 0x90000000；同一 SoC 上跑通。
- 验收：gcc 版与手汇编版结果一致 + 链接脚本 diff 说明。
- 参考：CSAPP ch7、Nand2Tetris P6、一生一芯 D1。

### 2b 汇编器 → 并入 L19（手写两遍扫描迷你汇编器，支持 Lab 10 的 8 条指令）🔵 6h

### 2c 自研编译器 → **L20 极小语言 → RV32I** 🔵 30h（stretch，可裁剪）
- 是什么：词法→递归下降→AST→IR→ naïve 代码生成（栈式→寄存器式迭代）。
- 做什么：支持 int 变量/算术/if/while/函数调用；产出 RV32I 汇编 → 用 L19 工具链组装 → 我们的 SoC 跑通（递归算阶乘 + while 求和）。
- 验收：两个程序在 SoC 上结果正确；与 gcc -O0 版对拍。
- 参考：Nand2Tetris P10/P11、Crafting Interpreters、一生一芯（编译原理横切）。

## S3 应用层

### 3a/3b/3c → **L23 Qt 工具交互版** 🔵 16h
- 是什么：JD 技能6 的直接落点（配置→预览→测量→报告）。
- 做什么：窗口化 chart（菜单/参数面板/QTableView 大数据量虚拟化/真机-仿真切换）；
  数据源接入 L18 实测与 L21 生成物。
- 验收：改 tiling 参数 → 曲线实时更新；10⁵ 行表格滚动不掉帧（QS以下简称合成帧率）。
- 参考：JD 技能6、`02E` Qt 学习线、Model/View 官方文档。

---

# 横切轴 X

## X1 HDL 与验证方法学（渗透每个 Lab 的 TB）
- 已成型能力：mirror 对拍/负沿驱动/反压保持（L2/5/7）；后续加：断言（SVA immediate）、
  功能覆盖率（L14 用 arch-test 通过率当覆盖率代理）。

## X2 EDA 与 MC

### 2a 综合/STA → 并入 L17（真实 WNS/关键路径）🔵
### 2b views 四类与消费者 → **L21 tiling 生成器与 views** 🔵 16h（JD 核心）
- 是什么：MC 业务的玩具全流程：参数 → RTL+报告+简化 lib/lef 一条命令生成。
- 做什么：参数化生成器（深度/位宽/bank/CHUNK）输出 4 类文件；
  写一页"简化 lib 与真 lib 的边界"（无工艺角/NLDM 查表/AOCV）。
- 验收：3 种配置 12 个文件 + Qt 预览加载。
- 参考：`02e` MC 七阶段、`02f` OpenRAM tiling、Harris 19。

### 2c MC tiling 算法 → 并入 L21（把 `02f` 读过的算法实现两成）
### 2d OpenRAM/OpenLane → **L22 RTL→GDS** ⚪ 20h（投递后）
- 做什么：OpenLane + sky130 跑我们 SoC 出 GDS/面积/时序报告。
- 验收：报告一份（不追签核质量）。

## X3 环境与协作 ✅（Aux-0 已完成：Verilator/GCC/LiteX/后台纪律）

---

# 总览大图（子层 → Lab 一览）

```
应用层 S3 ──────────────────────────── L23 Qt 交互版 🔵
   ▲
工具链 S2 ── L19 ELF/链接 🔵 · L20 自研编译器 🔵
   ▲
固件OS S1 ── L13 引导 ✅ · L15 devmem ✅ · L18 UIO+带宽 🔵
══════════ ISA / 总线协议 / ABI ══════════
SoC  H6 ── L12 LiteX ✅ · L16 预编译上板 🔵 · L17 自定义 bit 🔵 · L18 7020 🔵
   ▲
微架构 H5 ── L10 单周期核 🔵 · L11 集成CPU ✅ · L14 流水线+cache ⚪ · (5e 知识侧)
   ▲
互连 H4 ── L6 WB slave 🔵 · L7 AXI-Lite ✅ · L8 桥 ✅ · L9 量化 ✅
   ▲
存储 H3 ── L4 寄存器堆 🔵 · L5 SRAM ✅ · L9 冲突 ✅ · (3d→L21)
   ▲
HDL/验证 X1 ──（渗透各 Lab 的 TB；Aux-0 Verilator ✅）
   ▲
数字逻辑 H2 ── L2 ALU 对拍 🔵 · L3 UART/FSM 🔵
   ▲
器件 H1 ── L1 CMOS 门 🔵 · (1b→L21 知识侧)
   ▲
EDA/MC X2 ── L17 时序报告 · L21 tiling+views 🔵 · L22 OpenLane ⚪（贯穿 H1–H6 的工具轴）
```

# 计数与排期建议

| 状态 | 数量 | Lab |
|---|---|---|
| ✅ | 8 | L5/7/8/9/11/12/13/15（+Aux-0） |
| 🔵 | 12 | L1/2/3/4/6/10/16/17/18/19/21/23 |
| 🔵（stretch 可裁） | 1 | L20 |
| ⚪ | 2 | L14/22 |
| **合计** | **23** | |

**排期原则**：
- 现在就能做（无硬件依赖）：L1→L2→L3→L4→L6（约 30h，2–3 周晚上）→ L10（14h）
- 硬件到位后：L16→L17→L18（约 34h，2–3 个周末）
- 与板解耦可并行：L19（4h）→ L21（16h）→ L23（16h）
- stretch：L14（60h+）/ L22（20h）→ 投递后
- 每完成一个 Lab：验收句+产物回填本文件；思考题书面作答；坑进 `cases/`
