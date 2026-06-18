// RUN: %clang_cc1 -std=c++2d -fsyntax-only -verify %s

// P2034 deferred / ill-formed combinations.

namespace qualified_this {
struct S {
  int m;
  void f() {
    // const/mutable on this/*this is deferred until experience is accrued.
    auto a = [const this]() { return m; };    // expected-error {{'const' cannot be applied to a capture of 'this'}}
    auto b = [mutable this]() { return m; };   // expected-error {{'mutable' cannot be applied to a capture of 'this'}}
    auto c = [const *this]() { return m; };    // expected-error {{'const' cannot be applied to a capture of '*this'}}
    auto d = [mutable *this]() { return m; };  // expected-error {{'mutable' cannot be applied to a capture of '*this'}}
    (void)a; (void)b; (void)c; (void)d;
  }
};
} // namespace qualified_this

namespace static_call_operator {
void f() {
  int x = 0;
  // A static lambda cannot have captures, qualified or not.
  auto a = [const x]() static { return 0; };   // expected-error {{a static lambda cannot have any captures}}
  auto b = [mutable x]() static { return 0; };  // expected-error {{a static lambda cannot have any captures}}
  (void)a;
  (void)b;
}
} // namespace static_call_operator

namespace mutable_capture_constexpr {
void f() {
  int x = 0;
  // A mutable capture is conservatively disallowed with constexpr/consteval.
  auto a = [mutable x]() constexpr {};  // expected-error {{a lambda with a mutable capture cannot be constexpr}}
  auto b = [mutable x]() consteval {};  // expected-error {{a lambda with a mutable capture cannot be consteval}}
  auto c = [mutable =]() constexpr { return x; }; // expected-error {{a lambda with a mutable capture cannot be constexpr}}
  (void)a;
  (void)b;
  (void)c;
  // const captures are fine in constexpr lambdas.
  auto d = [const x]() constexpr { return x; };
  (void)d;
}
} // namespace mutable_capture_constexpr
