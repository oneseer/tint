#version 310 es
precision mediump float;

struct S {
  float field0;
  float age;
};
struct S_1 {
  float field0;
  float ancientness;
};

S myvar = S(0.0f, 0.0f);
S_1 myvar2 = S_1(0.0f, 0.0f);

void main_1() {
  myvar.age = 42.0f;
  myvar2.ancientness = 420.0f;
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


