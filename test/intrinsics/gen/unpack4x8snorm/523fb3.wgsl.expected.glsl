SKIP: FAILED

vec4 tint_unpack4x8snorm(uint param_0) {
  int j = int(param_0);
  int4 i = int4(j << 24, j << 16, j << 8, j) >> 24;
  return clamp(float4(i) / 127.0, -1.0, 1.0);
}

#version 310 es
precision mediump float;

void unpack4x8snorm_523fb3() {
  vec4 res = tint_unpack4x8snorm(1u);
}

struct tint_symbol {
  vec4 value;
};

vec4 vertex_main_inner() {
  unpack4x8snorm_523fb3();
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
ERROR: 0:3: 'int4' : undeclared identifier 
ERROR: 0:3: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



vec4 tint_unpack4x8snorm(uint param_0) {
  int j = int(param_0);
  int4 i = int4(j << 24, j << 16, j << 8, j) >> 24;
  return clamp(float4(i) / 127.0, -1.0, 1.0);
}

#version 310 es
precision mediump float;

void unpack4x8snorm_523fb3() {
  vec4 res = tint_unpack4x8snorm(1u);
}

struct tint_symbol {
  vec4 value;
};

void fragment_main() {
  unpack4x8snorm_523fb3();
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



vec4 tint_unpack4x8snorm(uint param_0) {
  int j = int(param_0);
  int4 i = int4(j << 24, j << 16, j << 8, j) >> 24;
  return clamp(float4(i) / 127.0, -1.0, 1.0);
}

#version 310 es
precision mediump float;

void unpack4x8snorm_523fb3() {
  vec4 res = tint_unpack4x8snorm(1u);
}

struct tint_symbol {
  vec4 value;
};

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void compute_main() {
  unpack4x8snorm_523fb3();
  return;
}
void main() {
  compute_main();
}


Error parsing GLSL shader:
ERROR: #version: statement must appear first in es-profile shader; before comments or newlines
ERROR: 0:3: 'int4' : undeclared identifier 
ERROR: 0:3: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



