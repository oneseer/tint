SKIP: FAILED

#version 310 es
precision mediump float;

struct theSSBO {
  int out_data;
};

theSSBO x_4;

void main_1() {
  mat2 x_30 = mat2(0.0f, 0.0f, 0.0f, 0.0f);
  mat2 x_30_phi = mat2(0.0f, 0.0f, 0.0f, 0.0f);
  int x_32_phi = 0;
  x_4.out_data = 42;
  x_30_phi = mat2(vec2(0.0f, 0.0f), vec2(0.0f, 0.0f));
  x_32_phi = 1;
  while (true) {
    int x_33 = 0;
    x_30 = x_30_phi;
    int x_32 = x_32_phi;
    if ((x_32 > 0)) {
    } else {
      break;
    }
    {
      x_33 = (x_32 - 1);
      x_30_phi = mat2(vec2(1.0f, 0.0f), vec2(0.0f, 1.0f));
      x_32_phi = x_33;
    }
  }
  vec2 x_41 = (vec2(1.0f, 1.0f) * mat2((x_30[0u] - vec2(1.0f, 0.0f)), (x_30[1u] - vec2(0.0f, 1.0f))));
  while (true) {
    if ((1.0f < x_41.x)) {
      break;
    }
    GroupMemoryBarrierWithGroupSync();
    break;
  }
  return;
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


Error parsing GLSL shader:
ERROR: 0:36: 'GroupMemoryBarrierWithGroupSync' : no matching overloaded function found 
ERROR: 0:36: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



