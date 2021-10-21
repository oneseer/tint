SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_symbol_2 {
  vec4 position;
  bool front_facing;
  uint sample_index;
  uint sample_mask;
};

void tint_symbol_inner(vec4 position, bool front_facing, uint sample_index, uint sample_mask) {
  if (front_facing) {
    vec4 foo = position;
    uint bar = (sample_index + sample_mask);
  }
}

void tint_symbol(tint_symbol_2 tint_symbol_1) {
  tint_symbol_inner(tint_symbol_1.position, tint_symbol_1.front_facing, tint_symbol_1.sample_index, tint_symbol_1.sample_mask);
  return;
}
void main() {
  tint_symbol_2 inputs;
  inputs.position = gl_Position;
  inputs.front_facing = gl_FrontFacing;
  inputs.sample_index = uint(gl_SampleID);
  inputs.sample_mask = uint(gl_SampleMask);
  tint_symbol(inputs);
}


Error parsing GLSL shader:
ERROR: 0:24: 'gl_Position' : undeclared identifier 
ERROR: 0:24: 'assign' :  cannot convert from ' temp float' to ' global mediump 4-component vector of float'
ERROR: 0:24: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



