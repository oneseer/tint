SKIP: FAILED

struct frexp_result {
  float sig;
  int exp;
};
frexp_result tint_frexp(float param_0) {
  float exp;
  float sig = frexp(param_0, exp);
  frexp_result result = {sig, int(exp)};
  return result;
}

#version 310 es
precision mediump float;

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void tint_symbol() {
  frexp_result res = tint_frexp(1.230000019f);
  int exp = res.exp;
  float sig = res.sig;
  return;
}
void main() {
  tint_symbol();
}


Error parsing GLSL shader:
ERROR: #version: statement must appear first in es-profile shader; before comments or newlines
ERROR: 0:7: 'frexp' : no matching overloaded function found 
ERROR: 0:7: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



