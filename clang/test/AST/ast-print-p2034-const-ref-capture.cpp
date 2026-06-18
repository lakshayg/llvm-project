// RUN: %clang_cc1 -ast-print -std=c++2d %s | FileCheck %s

// P2034: a `const&` capture round-trips through the pretty-printer.

void f() {
  int x = 0;
  auto a = [const& x]() { return x; };
  // CHECK: [const &x]
  (void)a;
}
