// RUN: %clang_cc1 -ast-print -std=c++2d %s | FileCheck %s

// With the capture-default qualifier retained on LambdaExpr (P2034), a qualified
// capture-default round-trips through the pretty-printer.

void f() {
  int x = 0;
  auto a = [const =]() mutable { return x; };
  // CHECK: [const =]
  (void)a;
  auto b = [mutable =]() { return x; };
  // CHECK: [mutable =]
  (void)b;
  auto c = [const&]() { return x; };
  // CHECK: [const&]
  (void)c;
}
