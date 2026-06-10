// RUN: %clang_cc1 -ast-print -std=c++2d %s | FileCheck %s

// P2034: a `mutable`-qualified capture round-trips through the pretty-printer.

void f() {
  int counter = 0;
  auto a = [mutable counter]() { ++counter; };
  // CHECK: [mutable counter]()
  (void)a;

  auto b = [mutable n = 5]() { return ++n; };
  // CHECK: [mutable n = 5]()
  (void)b;
}
