// RUN: %clang_cc1 -std=c++2d -fsyntax-only -verify %s

// P2034: `[const& x]` captures x by reference but views the referent as const
// within the body (logical const). Because the const is on the reference, it
// applies the same way on a const or mutable lambda.

namespace read_only {
void f() {
  int big = 5;
  auto a = [const& big]() { return big; }; // read-only view, OK
  a();
}
} // namespace read_only

namespace cannot_modify {
void f() {
  int x = 5;
  auto a = [const& x]() { x = 0; }; // expected-error {{read-only variable is not assignable}}
  (void)a;
}
} // namespace cannot_modify

namespace same_on_mutable_lambda {
void f() {
  int x = 1;
  // The const is on the reference, so a mutable lambda does not remove it.
  auto a = [const& x]() mutable { x = 0; }; // expected-error {{read-only variable is not assignable}}
  (void)a;
}
} // namespace same_on_mutable_lambda

namespace init_capture {
void f() {
  int x = 3;
  auto a = [const& r = x]() { return r; };
  a();
  auto b = [const& r = x]() { r = 0; }; // expected-error {{read-only variable is not assignable}}
  (void)b;
}
} // namespace init_capture

namespace mutable_ref_still_rejected {
void f() {
  int x = 0;
  auto a = [mutable& x]() {}; // expected-error {{'mutable' cannot be applied to a capture by reference}}
  (void)a;
}
} // namespace mutable_ref_still_rejected
