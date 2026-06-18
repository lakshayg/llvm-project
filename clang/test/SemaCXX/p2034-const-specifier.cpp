// RUN: %clang_cc1 -std=c++2d -fsyntax-only -verify %s

// P2034: the call operator's implicit `const` may be spelled explicitly. It has
// no semantic effect (the call operator is `const` iff neither `mutable` nor
// `static` is present, regardless of `const`).

void no_effect() {
  int x = 0;
  auto a = [x]() const { return x; };
  const auto &r = a; // call operator is const, so a const closure is callable
  (void)r();
}

void conflicts() {
  auto a = []() const mutable {}; // expected-error {{a lambda cannot be both 'const' and 'mutable'}}
  (void)a;
  auto b = []() const static {}; // expected-error {{a lambda cannot be both 'const' and 'static'}}
  (void)b;
}

void repeated() {
  auto a = []() const const {}; // expected-error {{'const' cannot appear multiple times in a lambda declarator}}
  (void)a;
}

void explicit_object() {
  // A lambda with an explicit object parameter cannot be const.
  auto a = [](this auto &&self) const {}; // expected-error {{a lambda with an explicit object parameter cannot be 'const'}}
  (void)a;
}
