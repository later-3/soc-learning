// tb_gates.v — 真值表穷扫 + 期望比对（X1 验证方法学第一次成型）
`timescale 1ns/1ps
module tb_gates;
  logic a, b, y; int errors = 0, checks = 0;

  // TODO(you): 逐门实例化 DUT 并穷扫真值表
  // 结构建议：每个门 4 组输入 {a,b}=00/01/10/11，期望值先在纸上写
  // 结尾打印：
  //   === RESULT: PASS (0 errors, N checks) ===

  initial begin
    $display("TODO: fill tb_gates");
    $display("=== RESULT: FAIL (not implemented) ===");
    $finish;
  end
endmodule
