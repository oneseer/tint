SKIP: FAILED

#version 310 es
precision mediump float;

layout(location = 0) flat in int x_3_param_1;
layout(location = 0) flat out int x_4_1_1;
vec4 x_2 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
int x_3 = 0;
int x_4 = 0;
void main_1() {
  int x_33_phi = 0;
  vec4 x_18 = x_2;
  int x_28 = x_3;
  x_33_phi = 0;
  if (((((int(x_18.x) & 1) + (int(x_18.y) & 1)) + x_28) == int(x_18.z))) {
    while (true) {
      int x_34 = 0;
      int x_33 = x_33_phi;
      if ((uint(x_33) < uint(10))) {
      } else {
        break;
      }
      {
        x_34 = (x_33 + 1);
        x_33_phi = x_34;
      }
    }
  }
  x_4 = 1;
  return;
}

struct main_out {
  int x_4_1;
};

main_out tint_symbol(vec4 x_2_param, int x_3_param) {
  x_2 = x_2_param;
  x_3 = x_3_param;
  main_1();
  main_out tint_symbol_1 = main_out(x_4);
  return tint_symbol_1;
}

void main() {
  main_out inner_result = tint_symbol(vec4(gl_FragCoord), x_3_param_1);
  x_4_1_1 = inner_result.x_4_1;
  return;
}
Error parsing GLSL shader:
ERROR: 0:5: 'flat/smooth/noperspective' : can't use interpolation qualifier on a fragment output 
ERROR: 0:5: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



