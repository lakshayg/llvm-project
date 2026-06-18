// Verify the non-static data members synthesized for a closure with a mix of
// P2034 capture qualifiers. This is the AST-level equivalent of inspecting the
// closure's NSDMs via reflection (std::meta::type_of / is_mutable_member): a
// `mutable` capture yields a `mutable` member with top-level const stripped, a
// `const` capture yields a `const`-qualified (non-mutable) member, and a
// `const&` capture yields a reference-to-const member.

// Without serialization:
// RUN: %clang_cc1 -std=c++2d -ast-dump -ast-dump-filter test_p2034 %s | FileCheck %s

// With serialization (exercises ASTWriter/ASTReader of the capture qualifier):
// RUN: %clang_cc1 -std=c++2d -emit-pch -o %t %s
// RUN: %clang_cc1 -std=c++2d -x c++ -include-pch %t -ast-dump-all -ast-dump-filter test_p2034 /dev/null | FileCheck %s

auto test_p2034() {
  const int x = 0;
  int y = 0, z = 0;
  return [mutable x, const y, const& z]() { (void)x; (void)y; (void)z; };
}

// CHECK: FunctionDecl {{.*}} test_p2034
// CHECK: CXXRecordDecl {{.*}} class definition
// CHECK: CXXMethodDecl {{.*}} operator() 'void () const'
// `mutable x`: top-level const dropped, member declared mutable.
// CHECK: FieldDecl {{.*}} implicit 'int' mutable
// `const y`: genuinely const, not mutable.
// CHECK: FieldDecl {{.*}} implicit 'const int'
// `const& z`: a reference to const.
// CHECK: FieldDecl {{.*}} implicit 'const int &'
