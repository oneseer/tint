SKIP: FAILED

intrinsics/ignore/runtime_array.wgsl:10:5 warning: use of deprecated intrinsic
    ignore(s.arr);
    ^^^^^^

#version 310 es
precision mediump float;

struct S {
  int arr[0];
};

S s;

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void tint_symbol() {
  s.arr;
  return;
}
void main() {
  tint_symbol();
}


Error parsing GLSL shader:
ERROR: 0:5: '' : array size must be a positive integer
ERROR: 0:5: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



