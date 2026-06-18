// The explicit `const` lambda-specifier (P2034) is a C++29 feature: an extension
// before C++29, and a compatibility warning under -Wpre-c++29-compat.

// RUN: %clang_cc1 -std=c++2c -fsyntax-only -verify=ext %s
// RUN: %clang_cc1 -std=c++2d -fsyntax-only -verify=compat -Wpre-c++29-compat %s
// RUN: %clang_cc1 -std=c++2d -fsyntax-only -verify=silent %s

// silent-no-diagnostics

void f() {
  auto a = []() const {};
  // ext-warning@-1 {{an explicit 'const' specifier on a lambda is a C++29 extension}}
  // compat-warning@-2 {{an explicit 'const' specifier on a lambda is incompatible with C++ standards before C++29}}
  (void)a;
}
