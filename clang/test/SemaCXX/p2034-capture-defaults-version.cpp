// Qualified capture-defaults (P2034) are a C++29 feature: an extension before
// C++29, and a compatibility warning under -Wpre-c++29-compat.

// RUN: %clang_cc1 -std=c++2c -fsyntax-only -verify=ext %s
// RUN: %clang_cc1 -std=c++2d -fsyntax-only -verify=compat -Wpre-c++29-compat %s
// RUN: %clang_cc1 -std=c++2d -fsyntax-only -verify=silent %s

// silent-no-diagnostics

void f() {
  int x = 0;
  auto a = [const =]() mutable { return x; };
  // ext-warning@-1 {{const lambda captures are a C++29 extension}}
  // compat-warning@-2 {{const lambda captures are incompatible with C++ standards before C++29}}
  a();
  auto b = [mutable =]() { return x; };
  // ext-warning@-1 {{mutable lambda captures are a C++29 extension}}
  // compat-warning@-2 {{mutable lambda captures are incompatible with C++ standards before C++29}}
  b();
  auto c = [const&]() { return x; };
  // ext-warning@-1 {{const lambda captures are a C++29 extension}}
  // compat-warning@-2 {{const lambda captures are incompatible with C++ standards before C++29}}
  c();
}
