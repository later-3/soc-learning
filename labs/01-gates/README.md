# Lab 1 从开关到逻辑门（步进式：lab 带着知识领你走）

> H1a 器件层 ｜ 总投入 6h，拆 6 步，每步 30–60 分钟，随时可停。
> 用法：**从上往下逐步做**。每步 = 学一小块（≤15 分钟读）→ 立刻动手 → 自检通过才进下一步。
> 不要先通读全部知识再动手——卡住再回头查，才是正常节奏。
> 对标：Nand2Tetris P1（项目即课程）+ 一生一芯 F3。工具：Digital（开源）+ Verilator（开源）。

---

## 第 0 步 环境就绪（Windows，约 30 分钟）

> 实验主力环境四选一（**本机能做的不上服务器**）：Windows（Digital+Icarus）、Mac（Digital+Verilator）、
> Linux 开发机（WSL/树莓派/单板，iverilog/verilator 小型子集）、AI 服务器（仅重载：全 SoC 仿真/批量扫描）。
> L1 任意一档都够用；四环境共享同一 GitHub 仓库（Git 同步）。

**Windows 安装（一次性）**：
1. **Digital**：GitHub Releases 下 `digital.jar`（需 Java 17+，装 Temurin JDK 17），
   双击运行：`java -jar digital.jar`；建议做桌面快捷方式。
2. **Icarus Verilog**：官网下载 iverilog Windows 安装包（含 vvp、GTKWave，
   安装时勾选"添加到 PATH"）。
3. **Git + Git Bash**：已装则跳过；仓库克隆到如 `D:\soc-learning`。
4. 验证（Git Bash 里）：
   ```bash
   iverilog -V && vvp -V          # 两个都打印版本 = OK
   java -jar digital.jar          # 能打开界面 = OK
   ```

**跑 L1**（Git Bash 中）：
```bash
cd /d/soc-learning/labs/01-gates
iverilog -o tb_gates.vvp gates.v tb_gates.v && vvp tb_gates.vvp
```
看到 `=== RESULT: FAIL (not implemented) ===` —— 这就是你的起点，正确。

**自检**：Digital 能打开？iverilog/vvp 都有版本号？tb 跑出 FAIL 行？

---

## 第 1 步 看见开关：晶体管只是一个受控开关（45 分钟）
**学（15 分钟，只抓两点）**：DDCA §1.5 开头 + 一张 NMOS/PMOS 图。
- NMOS：栅极=1 时导通，天生擅长**把节点拉到 0**（接 GND）
- PMOS：栅极=0 时导通，天生擅长**把节点拉到 1**（接 VDD）
- 记住画法：N 在下半区（GND），P 在上半区（VDD）

**做**：打开 Digital → 示例/自画 **CMOS 反相器**（1 个 PMOS 上拉 + 1 个 NMOS 下拉，栅极同接输入）。
手动拨输入 0↔1，**逐相位观察**：输入=1 时哪只管子导通？输出节点被拉向 VDD 还是 GND？
截图 2 张存 `evidence/L1/`。

**自检（过不了就别走）**：输入=1 时，是 PMOS 还是 NMOS 在导通？输出为什么是 0？

---

## 第 2 步 互补网络：静态功耗为什么≈0（45 分钟）
**学（15 分钟）**：CMOS 的规则——**上拉网络（P）与下拉网络（N）逻辑对偶**：
N 里两个管串联 ⇔ P 里两个管并联；任一时刻**恰好一个网络导通** → VDD 到 GND 没有直通路径 → 静态功耗≈0。

**做**：Digital 自画 **NAND**（N：两管串联；P：两管并联），穷举 4 组输入，
每次确认"另一个网络确实截止"。截图 2 张。

**自检**：输入 a=1,b=1 时，P 网络两个管子的栅极都是 1 → PMOS 全截止？输出为什么是 0？

---

## 第 3 步 第一次写 Verilog：NOT/AND/OR（40 分钟）
**学（15 分钟）**：HDLBits「Getting Started」前 3 题（module 结构 + assign = 持续赋值，就是"导线"）。
**做**：`gates.v` 补 NOT1/AND2/OR2；`tb_gates.v` 加对应三组真值表期望（**先在纸上写真值表再填**）。
```bash
make run    # 目标：三行 PASS
```
**自检**：三行 PASS 了吗？把 `#1` 去掉再跑一次会怎样？（理解"仿真时间"是什么）

---

## 第 4 步 NAND/NOR/XOR/MUX2（30 分钟）
**学（10 分钟）**：HDLBits 后 2 题。
**做**：补全剩余 4 个门 + 期望表。
**自检**：`make run` 全 PASS。第 2 步画的 CMOS NAND 和你写的 `assign y=~(a&b)` 是什么关系？
（答：逻辑等价；后者会被综合成前者那样的标准单元——这就是 L21 的伏笔）

---

## 第 5 步 组合出 XOR：抽象由下层而来（30 分钟）
**做**：新 module `XOR2_composed`，**只允许实例化** NOT1/AND2/OR2（禁 `^` 和 XOR2），
TB 里原 XOR2 与组合版并列跑，穷举 4 组必须一致。
**自检**：两种实现等价说明了什么？（答：同一逻辑函数有无穷多种电路实现——选择是设计空间问题）

---

## 第 6 步 收尾与回指（30 分钟）
**做**：`ANSWER.md` 答 4 道思考题 → `git add -A && git commit -m "Lab1 done" && git push`。
**思考题**：
1. CMOS 反相器静态功耗为何≈0？什么情况下额外漏电？
2. NMOS 传 1 衰减的原因？由此推出 CMOS 摆放规则？
3. 用对偶规则推出 OR 的 CMOS 结构（文字+图，可手绘拍照）。
4. **数字抽象丢了哪些物理信息？它们在 L3/L17/L21 各以什么形式回来？**（跨 Lab 题，答不上可先留空，做完 L3 再补）

## 验收句
```
make run → === RESULT: PASS (0 errors, 14 checks) ===
evidence/L1/ 截图 ≥4 张
ANSWER.md 4 题书面作答
git push 完成
```
完成后叫 Agent 验收 → 发 Lab 2（ALU + 第一次软硬对拍）。

---

## 卡住怎么办
- Verilator 语法报错 → 先读报错第一行；再不行把报错贴给 Agent
- Digital 找不到 CMOS 示例 → 按"第 1 步"自画（本来就要求会画）
- 概念卡住 → 只回查对应步骤的"学"块，不要通读 DDCA
