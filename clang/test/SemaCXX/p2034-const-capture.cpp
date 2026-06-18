// RUN: %clang_cc1 -std=c++2d -fsyntax-only -verify %s

// P2034: a by-copy capture may be qualified with `const`, declaring the
// closure's non-static data member `const`. The const is on the member and is
// independent of whether the call operator is const.

namespace simple {
void f() {
  int x = 0;
  auto a = [const x]() mutable { return x; }; // const member; reading is fine
  a();
}
} // namespace simple

namespace init_capture {
void f() {
  auto a = [const n = 0]() mutable { return n; };
  a();
}
} // namespace init_capture

namespace packs {
template <class... Ts> auto make(Ts... ts) {
  return [const ...xs = ts]() { return (... + xs); };
}
void f() {
  auto l = make(1, 2, 3);
  l();
}
} // namespace packs

namespace cannot_assign {
void f() {
  int x = 0;
  // The member is const even though the call operator is mutable.
  auto a = [const x]() mutable { x = 1; }; // expected-error {{read-only variable is not assignable}}
  (void)a;
}
} // namespace cannot_assign
