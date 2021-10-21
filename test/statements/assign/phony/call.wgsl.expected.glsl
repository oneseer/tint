SKIP: FAILED

#version 310 es
precision mediump float;

int f(int a, int b, int c) {
  return ((a * b) + c);
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void tint_symbol() {
  (void) f(1, 2, 3);
  return;
}
void main() {
  tint_symbol();
}


Error parsing GLSL shader:
ERROR: 0:10: 'void' : cannot construct this type 
ERROR: 0:10: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



