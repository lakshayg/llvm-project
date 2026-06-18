// RUN: %clang_cc1 -std=c++11 %s -verify -Wno-c++14-extensions

class X0 {
  void explicit_capture() {
    int foo;

    (void)[foo, foo] () {}; // expected-error {{'foo' can appear only once}}
    (void)[this, this] () {}; // expected-error {{'this' can appear only once}}
    (void)[=, foo] () {}; // expected-error {{redundant capture of 'foo'; it is already captured by copy by the capture default}}
    (void)[=, &foo] () {};
    (void)[=, this] () {}; // expected-warning {{C++20 extension}}
    (void)[&, foo] () {};
    (void)[&, &foo] () {}; // expected-error {{redundant capture of 'foo'; it is already captured by reference by the capture default}}
    (void)[&, this] () {};
  }
};

struct S2 { 
  void f(int i); 
  void g(int i);
};

void S2::f(int i) {
  (void)[&, i]{ };
  (void)[&, &i]{ }; // expected-error{{redundant capture of 'i'; it is already captured by reference by the capture default}}
  (void)[=, this]{ }; // expected-warning{{C++20 extension}}
  (void)[=]{ this->g(i); };
  (void)[i, i]{ }; // expected-error{{'i' can appear only once in a capture list}}
  (void)[i(0), i(1)]{ }; // expected-error{{'i' can appear only once in a capture list}}
  (void)[i, i(1)]{ }; // expected-error{{'i' can appear only once in a capture list}}
  (void)[i(0), i]{ }; // expected-error{{'i' can appear only once in a capture list}}
}
