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

namespace default_override {
// P2034: an explicit capture combines with a capture-default per entity. A
// capture that restates the default's qualifier (same kind and same qualifier)
// is redundant and ill-formed; one whose const/mutable qualifier differs
// overrides the default for that entity and is permitted -- including a by-copy
// capture under a by-copy default and a by-reference capture under a
// by-reference default. The matrix below is the full cross product of the five
// capture-defaults with a plain, const, const&, plain &, and mutable explicit
// capture.
void f() {
  int x = 0;

  // Plain by-copy default '='.
  auto a1 = [=, x]() { (void)x; };         // expected-error {{redundant capture of 'x'; it is already captured by copy by the capture default}}
  auto a2 = [=, const x]() { (void)x; };   // override plain -> const
  auto a3 = [=, const& x]() { (void)x; };  // by-ref under '=': allowed
  auto a5 = [=, &x]() { (void)x; };        // plain by-ref under '=': allowed
  auto a4 = [=, mutable x]() { (void)x; };  // override plain -> mutable
  (void)a1; a2(); a3(); a5(); a4();

  // Plain by-reference default '&'. By-copy captures are always allowed here.
  auto b1 = [&, x]() { (void)x; };
  auto b2 = [&, const x]() { (void)x; };
  auto b3 = [&, const& x]() { (void)x; };  // override & -> const&
  auto b5 = [&, &x]() { (void)x; };        // expected-error {{redundant capture of 'x'; it is already captured by reference by the capture default}}
  auto b4 = [&, mutable x]() { (void)x; };
  b1(); b2(); b3(); (void)b5; b4();

  // const-copy default.
  auto c1 = [const =, x]() { (void)x; };        // override const -> plain
  auto c2 = [const =, const x]() { (void)x; };  // expected-error {{redundant capture of 'x'; it is already captured by copy by the capture default}}
  auto c3 = [const =, const& x]() { (void)x; }; // by-ref under '=': allowed
  auto c5 = [const =, &x]() { (void)x; };       // plain by-ref overrides const-copy
  auto c4 = [const =, mutable x]() { (void)x; }; // override const -> mutable
  c1(); (void)c2; c3(); c5(); c4();

  // const-reference default.
  auto d1 = [const&, x]() { (void)x; };         // by-copy under ref default
  auto d2 = [const&, const x]() { (void)x; };
  auto d3 = [const&, const& x]() { (void)x; };  // expected-error {{redundant capture of 'x'; it is already captured by reference by the capture default}}
  auto d5 = [const&, &x]() { (void)x; };        // override const& -> plain &
  auto d4 = [const&, mutable x]() { (void)x; };
  d1(); d2(); (void)d3; d5(); d4();

  // mutable-copy default.
  auto e1 = [mutable =, x]() { (void)x; };        // override mutable -> plain
  auto e2 = [mutable =, const x]() { (void)x; };  // override mutable -> const
  auto e3 = [mutable =, const& x]() { (void)x; }; // by-ref under '=': allowed
  auto e5 = [mutable =, &x]() { (void)x; };       // plain by-ref under '=': allowed
  auto e4 = [mutable =, mutable x]() { (void)x; }; // expected-error {{redundant capture of 'x'; it is already captured by copy by the capture default}}
  e1(); e2(); e3(); e5(); (void)e4;
}
} // namespace default_override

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
