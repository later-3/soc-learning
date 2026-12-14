# Lab 1 从开关到逻辑门：CMOS 与数字抽象

> 层：H1a 器件 ｜ 前置：无 ｜ 投入：6h（读 2h + 做 3h + 答 1h）
> 参考：Nand2Tetris P1、DDCA §1.4–1.5、hneemann/Digital、HDLBits。
> **对标**：Nand2Tetris P1（项目即课程、从门开始）+ 一生一芯 F3（数字逻辑前置）。
> 裁剪说明：不做 Nand2Tetris 的 Java Hardware Simulator（直接用工业开源 Verilator，
> 见 docs/tools.md 原则③）。

## 一、前置知识（读什么、读到什么程度）

### 1.1 MOSFET：受控开关
- NMOS：栅=1 导通，擅下拉（连 0）；传 1 会衰减（阈值损失）
- PMOS：栅=0 导通，擅上拉（连 1）；传 0 会衰减
- 画法：NMOS 下半区（GND），PMOS 上半区（VDD）

### 1.2 CMOS：上拉网络 + 下拉网络互补
- 反相器：PMOS 上拉 + NMOS 下拉，栅同接
- 规则：**P 网络与 N 网络逻辑对偶**（N 串 ⇔ P 并），任一时刻恰一个网络导通
  → 无直通电流 → 静态功耗≈0
- NAND：N 串联（全 1 才拉低）⇔ P 并联（任一 0 拉高）

### 1.3 数字抽象的代价
- 收益：连续电压 → 0/1，设计从物理级降到逻辑级
- 代价：噪声容限、传播延迟（→ L3 建立保持；→ L17 时序）

### 1.4 读什么（~2h）
| 材料 | 深度 |
|---|---|
| DDCA §1.4–1.5 | §1.5 精读 |
| Nand2Tetris P1 前置 | 跳读 |
| Digital 示例 cmos/* | 逐相位走一遍 |
| HDLBits Getting Started | 前 5 题 |

## 二、实操

### A. Digital 图形化（1h）
安装：brew install hneemann--digital
1. 打开 cmos/Inverter 示例，手动拨输入，观察两管导通路径
2. 自画 NAND：N 串 + P 并，验证 4 组输入
3. 截图 4 张存 evidence/L1/

### B. Verilog 门级模型（1.5h）
写 gates.v（NOT/AND/OR/NAND/NOR/XOR/MUX2，assign 实现）
+ tb_gates.v（真值表穷扫 + 期望比对 + RESULT 行）+ Makefile。

### C. XOR 组合（0.5h）
只用 NOT/AND/OR 实例化拼 XOR（禁用 ^ 运算符），穷举 4 组验证。

## 三、验收句
```
make run → === RESULT: PASS (0 errors, 14 checks) ===
Digital 截图 4 张入 evidence/L1/
XOR 无 ^ 运算符
```

## 四、思考题（写 ANSWER.md）
1. CMOS 反相器静态功耗为何≈0？额外漏电何时出现？
2. NMOS 传 1 衰减的原因？由此推出 CMOS 摆放规则？
3. 用对偶规则推出 OR 的 CMOS 结构（文字+图）。
4. 数字抽象丢了哪些物理信息？它们在哪个 Lab 以什么形式回来？

## 五、与知识树的回指
| 回指 | 说明 |
|---|---|
| H1a | 本 Lab |
| → H2 L2/L3 | 组合/时序建立在本层抽象上 |
| → L17 | 门延迟在 WNS 报告中回归 |
| → L21 | 标准单元（NAND/NOR 库）是 MC 版图原子 |
