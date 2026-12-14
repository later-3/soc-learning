# 工具选型：全开源 + 自建装置（一生一芯式）

> 原则（2026-12-14 与用户对齐，后经用户强调修订）：
> ① **能开源则开源**：仿真器（Verilator）、波形（GTKWave）、CMOS 可视化（Digital）、EDA（OpenLane/Yosys）、
>    SoC（LiteX/VexRiscv）、OS（Buildroot/xv6）——全部用开源工具链；商业工具（Vivado）仅在上板烧录时不可避免时使用；
> ② **不自建低水平复制品**：LC-3/Nand2Tetris 自制 Java 模拟器是为屏蔽工业复杂度；我们不这样做，
>    仿真器直接用工业级开源 Verilator；
> ③ **教学装置本身就是实验**（一生一芯式）：ISS 指令级模拟器、difftest 对拍、迷你汇编器、自研编译器、
>    Qt 上位机——"造工具"就是学习内容；
> ④ 注意：一生一芯自身也是一套**自建体系**（NEMU/AM/ysyxSoC 都是他们的私有框架）；
>    我们**借它的思路与方法论**（边学边做、自建装置、difftest），但**不引入它的私有框架**（不搬 NEMU/AM 代码），
>    一切用开源生态自建。

## 每个 Lab 的工具

| Lab | 仿真/实现工具 | 自建装置（实验本身） | 参考 |
|---|---|---|---|
| L1 门级 | **Digital**（开源 CMOS 可视化）+ **Verilator**（门级 TB） | 第一次手写 TB（真值表穷扫+比对） | DDCA §1.5, HDLBits |
| L2 ALU | Verilator | **C 参考模型 + 软硬对拍**（第一次 difftest 雏形） | 一生一芯 difftest 思想 |
| L3 UART/FSM | Verilator + **FST 波形 dump + GTKWave** | 波形阅读能力（第一次看波形调 bug） | fpga4fun |
| L4 寄存器堆 | Verilator | TB（旁路用例） | DDCA ch8 |
| L5 SRAM | Verilator | mirror 对拍 TB ✅ | — |
| L6 WB slave | Verilator | — | Wishbone B4 |
| L7 AXI-Lite | Verilator | 功能+压力双 TB ✅ | IHI0022, PG016 |
| L8 桥 | Verilator | — | — |
| L9 量化 | Verilator + **Python 扫描/CSV/JSON 管线** | 扫描框架 ✅ | — |
| L10 单周期核 | Verilator + **自建 ISS（C 语言指令级模拟器）** + **difftest 对拍** | ISS 是一生一芯 NEMU 的对应物，**自建 ISS 就是本 Lab 的核心内容** | NEMU 思想, RISC-V 手册 |
| L11 集成 CPU | Verilator（VexRiscv） | 手汇编程序 | — |
| L12 LiteX | LiteX + Verilator | add_slave 集成 ✅ | LiteX 文档 |
| L13 Linux | Buildroot + OpenSBI（开源） | 引导链分析 | — |
| L15 devmem | devmem/busybox | — | — |
| L16 上板 I | OpenOCD/openFPGALoader + litex_term | 验机清单 | — |
| L17 上板 II | **Vivado（唯一商业件，仅因 Xilinx 7 系烧录生态）**；可探索 **yosys + nextpnr-xilinx** 开源替代（prjxray） | 板级 XDC 约束 / 开源综合对照 | UG901/904, nextpnr-xilinx |
| L18 7020 | PetaLinux 或纯 mainline + 设备树 + **UIO 驱动（自写）** | 内核模块/设备树节点 | UG585 |
| L19 ELF/链接 | gcc/objdump/readelf + **自建迷你汇编器**（两遍扫描） | 迷你汇编器 = Nand2Tetris P6 对应物 | CSAPP ch7 |
| L20 编译器 | **自建编译器**（Python/C）→ 用 L19 汇编器 → L11 SoC 跑通 | 编译器全套 = P10/P11 对应物 | Crafting Interpreters |
| L21 tiling/views | Python 生成器 + Qt 预览 | 生成器 = mini-MC（`02f`/`02q`） | OpenRAM |
| L22 OpenLane | **OpenLane + sky130（全开源 RTL→GDS）** | — | OpenLane 文档 |
| L23 Qt | **Qt Creator + C++** | 上位机全套（JD 技能6） | Qt 文档 |

## 自建装置与一生一芯的对应

| 一生一芯（自建体系） | 我们（开源生态自建） | 所在 Lab |
|---|---|---|
| NEMU（自己写模拟器） | **ISS（C 指令级模拟器）** | L10 |
| Diff-test（NPC vs NEMU 逐指令对拍） | **软硬对拍框架** | L2 起步，L10 成型 |
| AM（抽象机器运行时） | 简化为「同一 C 程序在宿主/ISS/RTL 三处跑」 | L19/L20 |
| GTKWave 调试 | GTKWave（L3 引入） | L3 |
| ysyxSoC（自建 SoC 框架） | LiteX（开源）+ 我们自己的总线集成 | L12 |
| 学习记录制度 | 验收句 + 思考题书面作答 | 全程 |

## 环境矩阵（2026-12-14 修订）

| 环境 | 定位 | 装什么 | 纪律 |
|---|---|---|---|
| Windows（OMEN） | 日常实验主力 | Digital + Icarus Verilog + GTKWave + Git Bash | 小中仿真在本地 |
| Mac | 日常备选 | Digital + Verilator + GTKWave | 同上 |
| Linux 开发机（WSL/树莓派/单板） | Linux 侧日常 | iverilog/verilator/gcc/git 轻量子集 | 轻量验证 |
| AI 服务器 | 重载专用 | Verilator/LiteX/Buildroot/Qt/Vivado | **仅重载**；后台+日志；本机能做的不上来 |

> 重载判定（经验值）：全 SoC 仿真（分钟级以上）、bitstream 生成、批量扫描（>100 组）、
> Buildroot 全量构建 → 上服务器；其余本地。
> 上服务器纪律：`nohup/setsid` + `flock` 单实例 + 日志落盘（2026-12-13 MaxStartups 教训）。

## 待安装清单

| 工具 | 机器 | 许可 | 状态 |
|---|---|---|---|
| Verilator 5.020 | AI 服务器 | 开源 LGPL | ✅ |
| xPack riscv-none-elf-gcc | AI 服务器 | 开源 GPL | ✅ |
| Digital（CMOS 可视化，GUI） | **Windows 主力** | 开源 (GPL) | 🔵 用户安装（GitHub Releases digital.jar + Temurin JDK17） |
| GTKWave | Windows（Icarus 自带）+ AI 服务器 | 开源 | 🔵 Windows 随 Icarus 安装；服务器 apt 待装 |
| Vivado 2025.2 | AI 服务器 | **免费但闭源**（仅 Xilinx 7 系烧录必需；开源自建可探索 yosys+nextpnr-xilinx） | ⏸ 等直链 |
| Qt 6.4.2 | AI 服务器 | 开源 (GPL/LGPL) | ✅ |
| LiteX / VexRiscv / Buildroot / OpenRAM / OpenLane / GTKWave | AI 服务器 | 全开源 | 部分 ✅ |
| Logisim-evolution（可选替代 Digital） | Windows/Mac | 开源 | 可选
| Verilator（L2 起需要） | AI 服务器（Windows 亦可用） | 开源 | ✅ 服务器已装 |

## 全开源程度自查（2026-12-14）

| 环节 | 是否开源 |
|---|---|
| CMOS 可视化 | ✔ Digital |
| RTL 仿真 | ✔ Verilator |
| 波形 | ✔ GTKWave/FST |
| CPU 核 | ✔ VexRiscv（MIT）→ 自研核 |
| SoC 框架 | ✔ LiteX（BSD） |
| Linux/OS | ✔ Buildroot/OpenSBI/xv6 |
| 交叉工具链 | ✔ riscv-none-elf-gcc（GPL） |
| ASIC RTL→GDS | ✔ OpenLane+sky130（Apache-2.0） |
| FPGA 综合（可选路线） | ✔ yosys+nextpnr-xilinx+prjxray |
| **仅有的闭源** | Vivado（烧录/时序签核用；上板必需，商业 FPGA 生态现状） |
