#version 310 es
precision mediump float;

struct S {
  uint field0;
  float field1;
  uint field2[2];
};

void main_1() {
  bool a = false;
  int b = 0;
  uint c = 0u;
  float d = 0.0f;
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


