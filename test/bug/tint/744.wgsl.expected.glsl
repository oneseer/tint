SKIP: FAILED

#version 310 es
precision mediump float;

struct Uniforms {
  uvec2 aShape;
  uvec2 bShape;
  uvec2 outShape;
};
struct Matrix {
  uint numbers[0];
};

Matrix firstMatrix;
Matrix secondMatrix;
Matrix resultMatrix;
uniform Uniforms uniforms;

struct tint_symbol_2 {
  uvec3 global_id;
};

void tint_symbol_inner(uvec3 global_id) {
  uvec2 resultCell = uvec2(global_id.y, global_id.x);
  uint dimInner = uniforms.aShape.y;
  uint dimOutter = uniforms.outShape.y;
  uint result = 0u;
  {
    for(uint i = 0u; (i < dimInner); i = (i + 1u)) {
      uint a = (i + (resultCell.x * dimInner));
      uint b = (resultCell.y + (i * dimOutter));
      result = (result + (firstMatrix.numbers[a] * secondMatrix.numbers[b]));
    }
  }
  uint index = (resultCell.y + (resultCell.x * dimOutter));
  resultMatrix.numbers[index] = result;
}

layout(local_size_x = 2, local_size_y = 2, local_size_z = 1) in;
void tint_symbol(tint_symbol_2 tint_symbol_1) {
  tint_symbol_inner(tint_symbol_1.global_id);
  return;
}
void main() {
  tint_symbol_2 inputs;
  inputs.global_id = gl_GlobalInvocationID;
  tint_symbol(inputs);
}


Error parsing GLSL shader:
ERROR: 0:10: '' : array size must be a positive integer
ERROR: 0:10: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



