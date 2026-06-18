// RUN: %clang_cc1 -std=c++2d -fsyntax-only -verify %s

// P2034 "Partially Mutable Lambda Captures": a by-copy capture may be qualified
// with `mutable`, declaring the closure's non-static data member `mutable` so it
// can be modified through the (still `const`) call operator.

namespace simple {
void f() {
  int counter = 0;
  auto a = [mutable counter]() { ++counter; }; // const call operator, mutable member
  a();
  const auto &r = a; // the mutable member is writable through a const closure
  r();
}
} // namespace simple

namespace init_capture {
void f() {
  auto a = [mutable n = 0]() { return ++n; };
  a();
}
} // namespace init_capture

namespace drops_top_level_const {
void f() {
  const int c = 5;
  // Deduced as if by `auto`: the top-level const is dropped, so the member is
  // `mutable int`, not the ill-formed `mutable const int`.
  auto a = [mutable c]() { c = 0; };
  a();
}
} // namespace drops_top_level_const

namespace redundant_on_mutable_lambda {
void f() {
  int x = 0;
  // Well-formed but redundant: the lambda is already mutable.
  auto a = [mutable x]() mutable { x = 1; };
  a();
}
} // namespace redundant_on_mutable_lambda

namespace distinct_types {
void f() {
  int x = 0;
  auto a = [x]() mutable { ++x; };
  auto b = [mutable x]() mutable { ++x; };
  static_assert(!__is_same(decltype(a), decltype(b)));
}
} // namespace distinct_types

namespace packs {
template <class... Ts> auto make(Ts... ts) {
  return [mutable ...xs = ts]() { return (... + ++xs); };
}
void f() {
  auto l = make(1, 2, 3);
  l();
}
} // namespace packs

namespace generic {
void f() {
  int s = 0;
  auto l = [mutable s](auto v) { s += v; return s; };
  l(1);
  l(2.0);
}
} // namespace generic

namespace errors {
void f() {
  int x = 0;
  // `mutable` references do not exist.
  auto a = [mutable & x] {}; // expected-error {{'mutable' cannot be applied to a capture by reference}}
  (void)a;
  (void)x;
}
} // namespace errors
