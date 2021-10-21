SKIP: FAILED

bvec2 tint_isNormal(vec2 param_0) {
  uint2 exponent = asuint(param_0) & 0x7f80000;
  uint2 clamped = clamp(exponent, 0x0080000, 0x7f00000);
  return clamped == exponent;
}

#version 310 es
precision mediump float;

void isNormal_b00ab1() {
  bvec2 res = tint_isNormal(vec2(0.0f, 0.0f));
}

struct tint_symbol {
  vec4 value;
};

vec4 vertex_main_inner() {
  isNormal_b00ab1();
  return vec4(0.0f, 0.0f, 0.0f, 0.0f);
}

tint_symbol vertex_main() {
  vec4 inner_result = vertex_main_inner();
  tint_symbol wrapper_result = tint_symbol(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.value = inner_result;
  return wrapper_result;
}
void main() {
  tint_symbol outputs;
  outputs = vertex_main();
  gl_Position = outputs.value;
}


Error parsing GLSL shader:
ERROR: #version: statement must appear first in es-profile shader; before comments or newlines
ERROR: 0:2: 'uint2' : undeclared identifier 
ERROR: 0:2: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



bvec2 tint_isNormal(vec2 param_0) {
  uint2 exponent = asuint(param_0) & 0x7f80000;
  uint2 clamped = clamp(exponent, 0x0080000, 0x7f00000);
  return clamped == exponent;
}

#version 310 es
precision mediump float;

void isNormal_b00ab1() {
  bvec2 res = tint_isNormal(vec2(0.0f, 0.0f));
}

struct tint_symbol {
  vec4 value;
};

void fragment_main() {
  isNormal_b00ab1();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: #version: statement must appear first in es-profile shader; before comments or newlines
ERROR: 0:1: 'float' : type requires declaration of default precision qualifier 
ERROR: 0:1: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



bvec2 tint_isNormal(vec2 param_0) {
  uint2 exponent = asuint(param_0) & 0x7f80000;
  uint2 clamped = clamp(exponent, 0x0080000, 0x7f00000);
  return clamped == exponent;
}

#version 310 es
precision mediump float;

void isNormal_b00ab1() {
  bvec2 res = tint_isNormal(vec2(0.0f, 0.0f));
}

struct tint_symbol {
  vec4 value;
};

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void compute_main() {
  isNormal_b00ab1();
  return;
}
void main() {
  compute_main();
}


Error parsing GLSL shader:
ERROR: #version: statement must appear first in es-profile shader; before comments or newlines
ERROR: 0:2: 'uint2' : undeclared identifier 
ERROR: 0:2: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



