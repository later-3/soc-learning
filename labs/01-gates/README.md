# Lab 1 从开关到逻辑门（自包含讲义，跟着本文档走完全程）

> H1a 器件层 ｜ 总投入 6h ｜ 本文档**自包含**：知识本体直接写在下面（带图），
> 你不需要去读任何一本书；外部链接只是延伸阅读。
> 对标：Nand2Tetris P1 + 一生一芯 F3 ｜ 工具：Digital + Icarus Verilog（全开源）

---

## 第 0 步 准备工具（30 分钟，一次性）

| 工具 | 下载 | 说明 |
|---|---|---|
| **Icarus Verilog**（仿真器，含 vvp + GTKWave） | http://bleyer.org/icarus/ → 下 `iverilog-...exe` 安装，勾选"加入 PATH" | 把 Verilog 变成可执行仿真 |
| **Digital**（画电路，可视化） | https://github.com/hneemann/Digital/releases → 下 `digital.zip` 解压，运行 `digital.exe` | 画电路看电流路径（需要 Java） |
| **Java 17+**（Digital 需要） | https://adoptium.net → Temurin 17 Windows .msi | 装完 `java -version` 有输出 |
| Git Bash | https://git-scm.com/download/win | 已装跳过 |

装完验证（Git Bash）：
```bash
iverilog -V && vvp -V && java -version
cd /d/soc-learning/labs/01-gates && make run    # 应显示 FAIL (not implemented) = 起点
```
> 链接打不开就告诉我域名，我换镜像。

---

## 第 1 步 晶体管 = 一个受控开关（学 15 分钟 → 做 45 分钟）

### 知识本体

芯片里数十亿个"晶体管"，在数字电路里只当**开关**用。它有三个脚：

```
      栅极 G（Gate）—— 控制端：决定开还是关
      │
   ┌──┴──┐
   │     │
 源极 S ─┼─ 漏极 D —— 电流端：导通时电流从一端流到另一端
```

两种极性，行为**刚好相反**：

| 类型 | 栅极=1（高电平） | 栅极=0（低电平） | 天生擅长 |
|---|---|---|---|
| **NMOS**（N 沟道） | **导通** ✅ | 截止 | 把节点拉到 **0**（接 GND） |
| **PMOS**（P 沟道） | 截止 | **导通** ✅ | 把节点拉到 **1**（接 VDD） |

**为什么各有所长**（重点，记住这个）：NMOS 传 0 能传到真正的 0V；但它传 1 只能传到 **VDD − 0.7V 左右**（差一个"开启电压"，这就是"阈值损失"）。PMOS 正好相反。所以规则是：
> **NMOS 只用来拉低（连 GND），PMOS 只用来拉高（连 VDD）。**

### 动手 1（Digital，45 分钟）

1. 打开 Digital → 新建电路 → 左侧元件库找 `Transistors` → 放一个 **NMOS** 和一个 **PMOS**
   （找不到就用 `N-Transistor` / `P-Transistor`，或菜单 `组件→晶体管`）
2. 接成反相器：

```
        VDD（电源，用 P 型管接）
         │
      ┌──┴──┐
      │PMOS │ ← 栅极
      └──┬──┘
IN ──────┼────── OUT
      ┌──┴──┐
      │NMOS │ ← 栅极
      └──┬──┘
         │
        GND
```
   Digital 里：电源用 `电力→电源` 和 `地`；两管栅极连同一个输入开关；漏极连在一起接一个探针（LED/探针元件）。
3. 拨输入开关 0↔1，**逐相位观察**：哪只管子"亮"（导通）？OUT 被拉到哪？
4. **截图 2 张**存 `evidence/L1/`。

**自检（过不了别走）**：输入=1 时，是 PMOS 还是 NMOS 导通？OUT 为什么是 0？
（答案：NMOS 导通，OUT 经它接到 GND=0；PMOS 截止所以 VDD 断开）

---

## 第 2 步 CMOS：互补网络，静态功耗≈0（学 15 分钟 → 做 45 分钟）

### 知识本体

反相器已经展示结构：**P 在上、N 在下、输入共用**。这个套路可以造所有门：

**NAND（与非门）的 CMOS 结构**——想要 `输出=0 当且仅当 a=1 且 b=1`：

```
            VDD
      ┌──────┴──────┐
    ┌─┴─┐        ┌──┴─┐
    │P_a│        │P_b │    P 网络：两个 PMOS **并联**
    └─┬─┘        └──┬─┘    （a=0 或 b=0，任一导通 → 拉高）
      │      │      │
      └──────┼──────┴─── OUT
           ┌─┴─┐
           │N_a│                N 网络：两个 NMOS **串联**
         ┌─┴───┴─┐              （a=1 且 b=1 才导通 → 拉低）
           │N_b│
           └─┬─┘
            GND
```

**对偶规则**（造一切 CMOS 门的钥匙）：
> 下拉网络（N）怎么串并，上拉网络（P）就**反着来**：串联↔并联互换。

NAND：N 串联 ⇔ P 并联。NOR：N 并联 ⇔ P 串联（自己验证：任一输入=1 拉低；全 0 才拉高）。

**静态功耗为什么≈0**：任何输入组合下，P 网络和 N 网络**恰好一个导通、另一个截止**——
VDD 到 GND 没有直通路径，所以不耗电。只有**翻转瞬间**（充放电）耗"动态功耗"。

### 动手 2（Digital，45 分钟）

1. 按上图画 NAND；用两个输入开关 + 探针
2. 穷举 4 组输入（00/01/10/11），每次观察**哪个网络在导通**，记录输出
3. 得到真值表（应该是：11→0，其余→1）；截图 2 张
4. （加分）按对偶规则画 NOR，验证：00→1，其余→0

**自检**：a=1,b=0 时，P_a 截止、P_b 导通 → OUT=1？N_a 导通但 N_b 截止 → 拉不下来？

---

## 第 3 步 数字抽象：我们丢了什么（学 15 分钟，无动手）

### 知识本体

真实电压是连续的（0V…3.3V 之间随便停）。数字电路的约定是把它**切成区间**：

```
 0V          V_IL     禁止区     V_IH        VDD
  ├───────────┤────────────├───────────┤
  │  合法"0"   │  ✗ 不允许   │  合法"1"   │
  └───────────┘────────────┘───────────┘
     噪声容限 NML        ↑        噪声容限 NMH
                      输出不许停在这里
```

- 器件保证：输出只落在"合法 0"或"合法 1"区间
- 所以输入即使被噪声污染一点，只要不跨进禁止区，后级照样认对
- **这就是数字电路抗噪声的全部秘密：不是消灭噪声，而是留余量**

### 我们丢了什么（这个问题贯穿全课程）

| 被抽象丢掉的 | 它在哪里回来 |
|---|---|
| 电压翻转需要时间（上升/下降沿） | **L3**：时钟、建立/保持时间 |
| 每个门有传播延迟（串得越多越慢） | **L2**（加法器关键路径）→ **L17**（真实 WNS 时序报告） |
| 电流与功耗 | **L21**（标准单元的 .lib 里每个 cell 都带功耗表——MC 生成的 views 之一） |
| 晶体管级细节 | **L21**（版图/工艺概念） |

记住这张表，后面每遇到一次，回来打一个勾。

---

## 第 4 步 第一次写 Verilog（学 15 分钟 → 做 40 分钟）

### 知识本体（就三个概念，够了）

**1. module = 电路的"零件"**，端口就是引脚：
```verilog
module NOT1(input a, output y);   // 一个输入 a，一个输出 y
  assign y = ~a;                  // assign = "这根线永远是这个值"（组合逻辑）
endmodule
```

**2. assign 右边只允许组合运算**：`~` 非、`&` 与、`|` 或、`^` 异或、`&~`等位运算——它们生成的电路**没有时钟、没有状态**（就是第 1-2 步的门）。

**3. testbench（TB）= 不被综合的测试脚本**：它在"电路外面"，负责给输入、采样输出、比对期望。

### 动手 3（Icarus Verilog，40 分钟）

仓库里 `labs/01-gates/` 已有骨架。你只做两件事：

**① 补 `gates.v`**（每个 module 里一行 assign）：
```verilog
module AND2(input a, b, output y);
  assign y = a & b;      // 就这样
endmodule
// NOT1 / OR2 / NAND2 / NOR2 / XOR2 / MUX2 按同样方式补全
// MUX2: sel=0 选 a，sel=1 选 b → assign y = sel ? b : a;
```

**② 补 `tb_gates.v`**（把骨架里的 TODO 换成真代码，骨架里有注释引导）：
```verilog
  // 例：AND2 的期望表——{a,b} 00/01/10/11 → y 0/0/0/1
  // check2("AND2", '{0,0,0,1});
```
然后：
```bash
cd /d/soc-learning/labs/01-gates
iverilog -o tb.vvp gates.v tb_gates.v && vvp tb.vvp
```

**自检**：7 个门全 PASS？哪个 FAIL 就回第 1-2 步查真值表。

---

## 第 5 步 组合出 XOR：抽象由下层而来（做 30 分钟）

### 知识本体

`XOR = (a|b) & ~(a&b)` ——用三个基本门就能拼。**任何布尔函数都能由 AND/OR/NOT 组合出来**（Nand2Tetris P1 整章在证明这件事；甚至只用 NAND 一种门也行——这也是 L21 标准单元库以 NAND/NOR 为原子出名的原因）。

### 动手 4（30 分钟）

`gates.v` 里新写一个：
```verilog
module XOR2_composed(input a, b, output y);
  wire a_or_b, a_and_b, not_ab;
  OR2  u1(.a(a), .b(b),      .y(a_or_b));   // 只允许实例化，禁 ^
  AND2 u2(.a(a), .b(b),      .y(a_and_b));
  NOT1 u3(.a(a_and_b),       .y(not_ab));
  AND2 u4(.a(a_or_b), .b(not_ab), .y(y));
endmodule
```
TB 里把它和内置 `^` 版并列跑，4 组输入必须**逐位一致**。

**自检**：两种实现等价，说明什么？（答：同一逻辑函数有无穷多电路实现——**挑哪个是设计问题**，这是后面所有"设计空间"讨论的起点）

---

## 第 6 步 收尾（30 分钟）

1. `ANSWER.md` 答四道思考题：
   1. CMOS 反相器静态功耗为何≈0？什么时候产生额外漏电？
   2. NMOS 传 1 为什么衰减到 VDD−0.7V？由此解释"NMOS 只拉低"规则。
   3. 用对偶规则推出 OR 的 CMOS 结构（文字+手绘图，拍照放 evidence/L1/）。
   4. **第 3 步那张"丢了什么"表，你现在能补第 5 行吗？**（提示：电压→ 电平标准；还有别的吗）
2. `git add -A && git commit -m "Lab1 done" && git push`
3. 叫 Agent 验收 → 发 Lab 2

---

## 验收句

```
iverilog -o tb.vvp gates.v tb_gates.v && vvp tb.vvp
  → === RESULT: PASS (0 errors, 14 checks) ===
evidence/L1/ 截图 ≥6 张（反相器 2 + NAND 2 + OR 手绘 1 + 其他 1）
ANSWER.md 4 题作答
```

## 卡住怎么办

| 症状 | 先做什么 | 再做什么 |
|---|---|---|
| iverilog/java 命令找不到 | 重开 Git Bash（PATH 刷新） | 重装并勾选 PATH |
| Digital 打不开 | `java -version` 确认 17+ | 换 Temurin 17 重装 |
| TB 编译报错 | 读报错第一行（行号+原因） | 贴给我 |
| 逻辑 FAIL | 回第 1/2 步查真值表 | 贴 FAIL 行给我 |

## 输入源清单与覆盖映射（实读凭证）

> 本 Lab 的知识内容**不是凭记忆写的**：下列原始文件在 0007 档案
> `evidence/materials/` 中实读后消化重述。完成本 Lab = 同时覆盖下列课程/书籍的对应章节。

| 知识点 | 输入源（0007 档案路径） | 读取内容 | 对应课程/书章节 |
|---|---|---|---|
| K1 MOSFET 开关 | `harris-ddca/slides/DDCArv_Ch1.pdf` | nMOS/pMOS 行为页 | DDCA（Harris《数字设计与计算机体系结构》RISC-V 版）第 1 章；EECS151 Lec2 |
| K2 CMOS 互补结构 | 同上 + `rtl2gds/01,02-Basic-Concepts-of-IC-*.txt` | 反相器/NAND 结构、静态功耗 | DDCA ch1；NPTEL RTL2GDS Lec01-02；EECS151 Lec2 |
| K2' 万能门 | `books/Nand2Tetris-Elements-of-Computing-Systems.pdf` ch1 | NAND 单独可构造全部布尔运算 | Nand2Tetris 项目 1 |
| K3 数字抽象/噪声容限 | `DDCArv_Ch1.pdf`（logic values/noise margins） | 抽象代价与噪声容限 | DDCA ch1；EECS151 Lec2 |
| 自底向上叙事 | `books/Patt-Patel-Introduction-to-Computing-Systems.pdf`（LC-3 原书）+ Nand2Tetris 原书 | 叙事基准 | LC-3 ch1 / Nand2Tetris ch1 |

**实读凭证**（pdftotext 抽取 DDCA Ch1 原文）：
```
    nMOS: pass good 0's, so connect source to GND
    （DDCArv_Ch1.pdf "Transistors: nMOS/pMOS" 页原文——"NMOS 只拉低"规则的出处）
```
Nand2Tetris 原文："Each one of the operations And, Or, and Not can be constructed from it, and it alone"

---

## 延伸阅读（可选，文档已自包含）

- Digital 项目：github.com/hneemann/Digital
- HDLBits（Verilog 在线练习）：hdlbits.01xz.net
- Nand2Tetris P1：nand2tetris.org（项目材料免费）
