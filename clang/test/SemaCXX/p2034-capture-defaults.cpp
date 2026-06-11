// RUN: %clang_cc1 -std=c++2d -fsyntax-only -verify %s

// P2034: a capture-default may be qualified. [const =]/[mutable =] capture every
// implicitly-captured entity by const/mutable copy; [const&] by const
// reference; [mutable&] is ill-formed. A qualified capture-default does not
// implicitly capture *this.

namespace const_copy_default {
void f() {
  int x = 0;
  auto a = [const =]() mutable { return x; }; // x by const copy; read OK
  a();
  auto b = [const =]() mutable { x = 1; }; // expected-error {{read-only variable is not assignable}}
  (void)b;
}
} // namespace const_copy_default

namespace mutable_copy_default {
void f() {
  int x = 0;
  // x by mutable copy: writable through the const call operator.
  auto a = [mutable =]() { return ++x; };
  a();
}
} // namespace mutable_copy_default

namespace const_ref_default {
void f() {
  int x = 0;
  auto a = [const&]() { return x; }; // x by const reference; read OK
  a();
  auto b = [const&]() { x = 1; }; // expected-error {{read-only variable is not assignable}}
  (void)b;
}
} // namespace const_ref_default

namespace mutable_ref_ill_formed {
void f() {
  int x = 0;
  auto a = [mutable&] { (void)x; }; // expected-error {{'mutable' cannot be applied to a capture by reference}}
  (void)a;
}
} // namespace mutable_ref_ill_formed

namespace no_implicit_this {
struct S {
  int m;
  void f() {
    auto a = [const =] { return m; }; // expected-error {{'this' cannot be implicitly captured in this context}} expected-note {{explicitly capture 'this'}}
    (void)a;
    auto b = [const =, this] { return m; }; // OK: 'this' captured explicitly
    (void)b;
  }
};
} // namespace no_implicit_this
