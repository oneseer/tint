SKIP: FAILED

uint tint_pack2x16snorm(vec2 param_0) {
  int2 i = int2(round(clamp(param_0, -1.0, 1.0) * 32767.0)) & 0xffff;
  return asuint(i.x | i.y << 16);
}

#version 310 es
precision mediump float;

void pack2x16snorm_6c169b() {
  uint res = tint_pack2x16snorm(vec2(0.0f, 0.0f));
}

struct tint_symbol {
  vec4 value;
};

vec4 vertex_main_inner() {
  pack2x16snorm_6c169b();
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
ERROR: 0:2: 'int2' : undeclared identifier 
ERROR: 0:2: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



uint tint_pack2x16snorm(vec2 param_0) {
  int2 i = int2(round(clamp(param_0, -1.0, 1.0) * 32767.0)) & 0xffff;
  return asuint(i.x | i.y << 16);
}

#version 310 es
precision mediump float;

void pack2x16snorm_6c169b() {
  uint res = tint_pack2x16snorm(vec2(0.0f, 0.0f));
}

struct tint_symbol {
  vec4 value;
};

void fragment_main() {
  pack2x16snorm_6c169b();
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



uint tint_pack2x16snorm(vec2 param_0) {
  int2 i = int2(round(clamp(param_0, -1.0, 1.0) * 32767.0)) & 0xffff;
  return asuint(i.x | i.y << 16);
}

#version 310 es
precision mediump float;

void pack2x16snorm_6c169b() {
  uint res = tint_pack2x16snorm(vec2(0.0f, 0.0f));
}

struct tint_symbol {
  vec4 value;
};

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void compute_main() {
  pack2x16snorm_6c169b();
  return;
}
void main() {
  compute_main();
}


Error parsing GLSL shader:
ERROR: #version: statement must appear first in es-profile shader; before comments or newlines
ERROR: 0:2: 'int2' : undeclared identifier 
ERROR: 0:2: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



