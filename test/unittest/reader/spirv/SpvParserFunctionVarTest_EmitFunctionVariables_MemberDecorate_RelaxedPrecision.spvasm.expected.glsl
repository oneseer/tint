#version 310 es
precision mediump float;

struct strct {
  float field0;
};

void main_1() {
  strct myvar = strct(0.0f);
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


