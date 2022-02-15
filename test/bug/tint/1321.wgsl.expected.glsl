#version 310 es
precision mediump float;

int foo() {
  return 1;
}

void tint_symbol() {
  float arr[4] = float[4](0.0f, 0.0f, 0.0f, 0.0f);
  int tint_symbol_1 = foo();
  int tint_symbol_2_save = tint_symbol_1;
  {
    for(; ; ) {
      float x = arr[tint_symbol_2_save];
      break;
    }
  }
}

void main() {
  tint_symbol();
  return;
}
