// Verify the non-static data members synthesized for closures using P2034
// capture qualifiers, both as explicit per-capture qualifiers and via qualified
// capture-defaults. This is the AST-level equivalent of inspecting the closure's
// NSDMs via reflection (std::meta::type_of / is_mutable_member): a `mutable`
// capture yields a `mutable` member with top-level const stripped, a `const`
// capture yields a `const`-qualified (non-mutable) member, and a `const&`
// capture yields a reference-to-const member.

// Without serialization:
// RUN: %clang_cc1 -std=c++2d -ast-dump -ast-dump-filter test_p2034 %s | FileCheck %s

// With serialization (exercises ASTWriter/ASTReader of the capture qualifier):
// RUN: %clang_cc1 -std=c++2d -emit-pch -o %t %s
// RUN: %clang_cc1 -std=c++2d -x c++ -include-pch %t -ast-dump-all -ast-dump-filter test_p2034 /dev/null | FileCheck %s

// A mix of explicit per-capture qualifiers in one closure.
auto test_p2034_explicit() {
  const int x = 0;
  int y = 0, z = 0;
  return [mutable x, const y, const& z]() { (void)x; (void)y; (void)z; };
}
// CHECK-LABEL: FunctionDecl {{.*}} test_p2034_explicit
// CHECK: CXXMethodDecl {{.*}} operator() 'void () const'
// `mutable x`: top-level const dropped, member declared mutable.
// CHECK: FieldDecl {{.*}} implicit 'int' mutable
// `const y`: genuinely const, not mutable.
// CHECK: FieldDecl {{.*}} implicit 'const int'
// `const& z`: a reference to const.
// CHECK: FieldDecl {{.*}} implicit 'const int &'

// A qualified capture-default applies its qualifier to every implicit capture.
auto test_p2034_default_const() {
  int x = 0, y = 0;
  return [const =]() { return x + y; };
}
// CHECK-LABEL: FunctionDecl {{.*}} test_p2034_default_const
// CHECK: FieldDecl {{.*}} implicit 'const int'
// CHECK: FieldDecl {{.*}} implicit 'const int'

auto test_p2034_default_mutable() {
  int x = 0, y = 0;
  return [mutable =]() { return x + y; };
}
// CHECK-LABEL: FunctionDecl {{.*}} test_p2034_default_mutable
// CHECK: FieldDecl {{.*}} implicit 'int' mutable
// CHECK: FieldDecl {{.*}} implicit 'int' mutable

auto test_p2034_default_ref() {
  int x = 0, y = 0;
  return [const&]() { return x + y; };
}
// CHECK-LABEL: FunctionDecl {{.*}} test_p2034_default_ref
// CHECK: FieldDecl {{.*}} implicit 'const int &'
// CHECK: FieldDecl {{.*}} implicit 'const int &'

// An explicit per-capture qualifier overrides the capture-default when it
// differs from it -- including a by-copy capture under a by-copy default. Here
// `x` overrides the `const =` default to `mutable`, while implicit `y` stays
// const.
auto test_p2034_override_copy() {
  int x = 0, y = 0;
  return [const =, mutable x]() { return x + y; };
}
// CHECK-LABEL: FunctionDecl {{.*}} test_p2034_override_copy
// CHECK: FieldDecl {{.*}} implicit 'int' mutable
// CHECK: FieldDecl {{.*}} implicit 'const int'

// The same override applies to a by-reference capture under a by-reference
// default: `x` overrides the plain `&` default to `const&`, while implicit `y`
// stays a plain reference.
auto test_p2034_override_ref() {
  int x = 0, y = 0;
  return [&, const& x]() { return x + y; };
}
// CHECK-LABEL: FunctionDecl {{.*}} test_p2034_override_ref
// CHECK: FieldDecl {{.*}} implicit 'const int &'
// CHECK: FieldDecl {{.*}} implicit 'int &'
