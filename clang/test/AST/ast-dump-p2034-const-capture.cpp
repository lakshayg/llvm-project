// Verify the closure of a `const` capture (P2034): the non-static data member
// is genuinely `const` (not declared `mutable`), even though the call operator
// here is `mutable`.

// Without serialization:
// RUN: %clang_cc1 -std=c++2d -ast-dump -ast-dump-filter test_p2034 %s | FileCheck %s

// With serialization (exercises ASTWriter/ASTReader of the capture qualifier):
// RUN: %clang_cc1 -std=c++2d -emit-pch -o %t %s
// RUN: %clang_cc1 -std=c++2d -x c++ -include-pch %t -ast-dump-all -ast-dump-filter test_p2034 /dev/null | FileCheck %s

auto test_p2034() {
  int x = 0;
  return [const x]() mutable { return x; };
}

// CHECK: FunctionDecl {{.*}} test_p2034
// CHECK: CXXRecordDecl {{.*}} class definition
// The member is const; it is not declared mutable.
// CHECK: FieldDecl {{.*}} implicit 'const int'
