#version 310 es
precision mediump float;

void first_shader_1() {
  return;
}

void first_shader() {
  first_shader_1();
  return;
}
void main() {
  first_shader();
}


#version 310 es
precision mediump float;

void first_shader_1() {
  return;
}

void second_shader() {
  first_shader_1();
  return;
}
void main() {
  second_shader();
}


