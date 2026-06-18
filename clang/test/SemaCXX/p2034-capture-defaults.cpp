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
// P2034: an explicit capture whose const/mutable qualifier differs from the
// capture-default's overrides the default for that entity and is permitted,
// even when it is a by-copy capture under a by-copy default (or a by-reference
// capture under a by-reference default). A capture that merely restates the
// default's qualifier is redundant and remains ill-formed.
void f() {
  int x = 0;

  // By-copy capture under a by-copy default: allowed when the qualifier differs.
  auto a = [const =, mutable x]() { return ++x; };  // x mutable, overrides const
  a();
  auto b = [mutable =, const x]() { return x; };    // x const, overrides mutable
  b();
  auto c = [=, mutable x]() { return ++x; };        // x mutable, overrides plain
  c();
  auto d = [=, const x]() { return x; };            // x const, overrides plain
  d();

  // Redundant: the explicit qualifier matches the default. Still ill-formed.
  auto e = [=, x]() { return x; };                  // expected-error {{redundant capture of 'x'; it is already captured by copy by the capture default}}
  (void)e;
  auto g = [const =, const x]() { return x; };      // expected-error {{redundant capture of 'x'; it is already captured by copy by the capture default}}
  (void)g;
  auto h = [mutable =, mutable x]() { return x; };  // expected-error {{redundant capture of 'x'; it is already captured by copy by the capture default}}
  (void)h;

  // By-reference capture under a by-reference default: same principle.
  auto i = [&, const& x]() { return x; };           // x const ref, overrides plain &
  i();
  auto j = [const&, & x]() { return ++x; };         // x plain ref, overrides const&
  j();
  auto k = [&, &x]() { return x; };                 // expected-error {{redundant capture of 'x'; it is already captured by reference by the capture default}}
  (void)k;
  auto l = [const&, const& x]() { return x; };      // expected-error {{redundant capture of 'x'; it is already captured by reference by the capture default}}
  (void)l;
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
