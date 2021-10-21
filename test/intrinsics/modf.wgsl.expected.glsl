SKIP: FAILED

struct modf_result {
  float fract;
  float whole;
};
modf_result tint_modf(float param_0) {
  float whole;
  float fract = modf(param_0, whole);
  modf_result result = {fract, whole};
  return result;
}

#version 310 es
precision mediump float;

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void tint_symbol() {
  modf_result res = tint_modf(1.230000019f);
  float fract = res.fract;
  float whole = res.whole;
  return;
}
void main() {
  tint_symbol();
}


Error parsing GLSL shader:
ERROR: #version: statement must appear first in es-profile shader; before comments or newlines
ERROR: 0:8: '{ } style initializers' : not supported with this profile: es
ERROR: 0:8: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



