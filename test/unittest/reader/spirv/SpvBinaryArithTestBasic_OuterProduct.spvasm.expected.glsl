#version 310 es
precision mediump float;

void main_1() {
  vec3 x_1 = (vec3(50.0f, 60.0f, 70.0f) + vec3(50.0f, 60.0f, 70.0f));
  vec2 x_2 = (vec2(60.0f, 50.0f) + vec2(50.0f, 60.0f));
  mat2x3 x_3 = mat2x3(vec3((x_2.x * x_1.x), (x_2.x * x_1.y), (x_2.x * x_1.z)), vec3((x_2.y * x_1.x), (x_2.y * x_1.y), (x_2.y * x_1.z)));
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


