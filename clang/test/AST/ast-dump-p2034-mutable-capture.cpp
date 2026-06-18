// Verify the closure of a `mutable` capture (P2034): the non-static data member
// is declared `mutable`, its type has any top-level const stripped, and the call
// operator remains `const`.

// Without serialization:
// RUN: %clang_cc1 -std=c++2d -ast-dump -ast-dump-filter test_p2034 %s | FileCheck %s

// With serialization (exercises ASTWriter/ASTReader of the capture qualifier):
// RUN: %clang_cc1 -std=c++2d -emit-pch -o %t %s
// RUN: %clang_cc1 -std=c++2d -x c++ -include-pch %t -ast-dump-all -ast-dump-filter test_p2034 /dev/null | FileCheck %s

auto test_p2034() {
  const int c = 0;
  return [mutable c]() { (void)c; };
}

// CHECK: FunctionDecl {{.*}} test_p2034
// CHECK: CXXRecordDecl {{.*}} class definition
// The call operator stays const; the captured `const int` becomes a
// `mutable int` member (top-level const dropped).
// CHECK: CXXMethodDecl {{.*}} operator() 'void () const'
// CHECK: FieldDecl {{.*}} implicit 'int' mutable
