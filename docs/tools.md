# 工具选型：一生一芯式「真实工具 + 自建装置」

> 原则（2026-12-14 与用户对齐）：**向一生一芯的思路对齐**——
> ① 底层用真实工业工具（Verilator/GCC/Vivado/Qt），不自建低水平复制品；
> ② **教学装置本身就是实验**（一生一芯自建 NEMU 模拟器/difftest 对拍框架/AM 运行时——
> "造工具"就是学习内容），我们对应自建：ISS 指令级模拟器、difftest 对拍、迷你汇编器、自研编译器、Qt 上位机；
> ③ 不复刻 Nand2Tetris/LC-3 的自制 Java 模拟器路线（那是他们因课程需要手搓的；
> 我们的课程目标含工业能力，所以仿真器直接用工业级 Verilator）。

## 每个 Lab 的工具

| Lab | 仿真/实现工具 | 自建装置（实验本身） | 参考 |
|---|---|---|---|
| L1 门级 | **Digital**（CMOS 可视化）+ **Verilator**（门级 TB） | 第一次手写 TB（真值表穷扫+比对） | DDCA §1.5, HDLBits |
| L2 ALU | Verilator | **C 参考模型 + 软硬对拍**（第一次 difftest 雏形） | 一生一芯 difftest 思想 |
| L3 UART/FSM | Verilator + **FST 波形 dump + GTKWave** | 波形阅读能力（第一次看波形调 bug） | fpga4fun |
| L4 寄存器堆 | Verilator | TB（旁路用例） | DDCA ch8 |
| L5 SRAM | Verilator | mirror 对拍 TB ✅ | — |
| L6 WB slave | Verilator | — | Wishbone B4 |
| L7 AXI-Lite | Verilator | 功能+压力双 TB ✅ | IHI0022, PG016 |
| L8 桥 | Verilator | — | — |
| L9 量化 | Verilator + **Python 扫描/CSV/JSON 管线** | 扫描框架 ✅ | — |
| L10 单周期核 | Verilator + **自建 ISS（C 语言指令级模拟器）** + **difftest 对拍** | ISS 是一生一芯 NEMU 的对应物，**自建 ISS 就是本 Lab 的核心内容** | NEMU, RISC-V 手册 |
| L11 集成 CPU | Verilator（VexRiscv） | 手汇编程序 | — |
| L12 LiteX | LiteX + Verilator | add_slave 集成 ✅ | LiteX 文档 |
| L13 Linux | Buildroot + OpenSBI（现成） | 引导链分析 | — |
| L15 devmem | devmem/_busybox_ | — | — |
| L16 上板 I | Vivado HW Manager + litex_term | 验机清单 | — |
| L17 上板 II | **Vivado**（synth/impl/bitstream）+ 时序报告 | 板级 XDC 约束 | UG901/904 |
| L18 7020 | PetaLinux/设备树 + **UIO 驱动（自写）** | 内核模块/设备树节点 | UG585 |
| L19 ELF/链接 | gcc/objdump/readelf + **自建迷你汇编器**（两遍扫描） | 迷你汇编器 = Nand2Tetris P6 对应物 | CSAPP ch7 |
| L20 编译器 | **自建编译器**（Python/C）→ 用 L19 汇编器 → L11 SoC 跑通 | 编译器全套 = P10/P11 对应物 | Crafting Interpreters |
| L21 tiling/views | Python 生成器 + Qt 预览 | 生成器 = mini-MC（`02f`/`02q`） | OpenRAM |
| L22 OpenLane | OpenLane + sky130 | — | OpenLane 文档 |
| L23 Qt | **Qt Creator + C++** | 上位机全套（JD 技能6） | Qt 文档 |

## 自建装置与一生一芯的对应

| 一生一芯 | 我们 | 所在 Lab |
|---|---|---|
| NEMU（自己写 x86/RISC-V 模拟器） | **ISS（C 指令级模拟器）** | L10 |
| Diff-test（NPC vs NEMU 逐指令对拍） | **软硬对拍框架**（C 模型/ISS vs RTL） | L2 起步，L10 成型 |
| AM（抽象机器运行时） | 简化为「同一 C 程序在宿主/ISS/RTL 三处跑」（L19-L20） | L19/L20 |
| GTKWave 调试 | GTKWave（L3 引入） | L3 |
| 每阶段学习记录 | 每章验收句 + 思考题书面作答 | 全程 |

## 待安装清单

| 工具 | 机器 | 状态 |
|---|---|---|
| Verilator 5.020 | AI 服务器 | ✅ |
| xPack riscv-none-elf-gcc 15.2.0 | AI 服务器 | ✅ |
| Digital（CMOS 可视化，GUI） | Mac | 🔵 用户安装（brew install hneemann--digital） |
| GTKWave + FST dump | AI 服务器 | 🔵 待装（apt install gtkwave；Verilator --trace） |
| Vivado 2025.2 | AI 服务器 | ⏸ 等直链 |
| Qt 6.4.2 | AI 服务器 | ✅ |
| Digital 备选：Logisim-evolution | Mac | 可选 |
