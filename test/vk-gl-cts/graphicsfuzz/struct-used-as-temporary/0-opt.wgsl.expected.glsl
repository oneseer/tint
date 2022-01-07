#version 310 es
precision mediump float;

struct S {
  vec4 field0;
};
struct S_1 {
  vec4 field0;
};

vec4 x_3 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform S_2 {
  vec4 field0;
} x_5;

void main_1() {
  vec4 x_20 = x_5.field0;
  S_1 x_21_1 = S_1(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  x_21_1.field0 = x_20;
  x_3 = x_21_1.field0;
  return;
}

struct main_out {
  vec4 x_3_1;
};
struct tint_symbol_1 {
  vec4 x_3_1;
};

main_out tint_symbol_inner() {
  main_1();
  main_out tint_symbol_2 = main_out(x_3);
  return tint_symbol_2;
}

tint_symbol_1 tint_symbol() {
  main_out inner_result = tint_symbol_inner();
  tint_symbol_1 wrapper_result = tint_symbol_1(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_3_1 = inner_result.x_3_1;
  return wrapper_result;
}
out vec4 x_3_1;
void main() {
  tint_symbol_1 outputs;
  outputs = tint_symbol();
  x_3_1 = outputs.x_3_1;
}


