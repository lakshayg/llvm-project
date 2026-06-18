// RUN: %clang_cc1 -std=c++2d -fsyntax-only -verify %s

// P2034: const-ness propagation through nested re-capture
// ([expr.prim.id.unqual]p4 and the [expr.prim.lambda.capture]p14 transform, as
// amended). A mutable capture is not const-propagated; a const or const& capture
// is. The diagnostic for a propagated-const assignment is the pre-existing
// nested-capture message.

namespace mutable_not_const {
void f() {
  int x = 0;
  // A mutable capture is not "considered const": an inner lambda may modify it.
  auto a = [mutable x]() {
    auto inner = [&x]() { x = 1; };
    inner();
  };
  a();
}
} // namespace mutable_not_const

namespace const_copy_propagates {
void f() {
  int x = 0;
  auto a = [const x]() {
    auto inner = [&x]() { x = 1; }; // expected-error {{cannot assign to a variable captured by copy in a non-mutable lambda}}
    (void)inner;
  };
  (void)a;
}
} // namespace const_copy_propagates

namespace const_ref_propagates {
void f() {
  int x = 0;
  auto a = [const& x]() {
    auto read = [&x]() { return x; }; // reading the propagated-const view is fine
    read();
    auto write = [&x]() { x = 1; }; // expected-error {{cannot assign to a variable captured by copy in a non-mutable lambda}}
    (void)write;
  };
  (void)a;
}
} // namespace const_ref_propagates

namespace const_ref_multi_level {
void f() {
  int x = 0;
  auto a = [const& x]() {
    auto b = [&x]() {
      auto c = [&x]() { return x; }; // read OK through two reference levels
      c();
      auto d = [&x]() { x = 1; }; // expected-error {{cannot assign to a variable captured by copy in a non-mutable lambda}}
      (void)d;
    };
    (void)b;
  };
  (void)a;
}
} // namespace const_ref_multi_level

namespace mutable_multi_level {
void f() {
  int x = 0;
  // A mutable origin stays modifiable through multiple reference levels.
  auto a = [mutable x]() {
    auto b = [&x]() {
      auto c = [&x]() { x = 5; };
      c();
    };
    b();
  };
  a();
}
} // namespace mutable_multi_level
