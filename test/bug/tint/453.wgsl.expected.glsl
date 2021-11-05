SKIP: FAILED

#version 310 es
precision mediump float;

Texture2D<uint4> Src;
RWTexture2D<uint4> Dst;

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void tint_symbol() {
  uvec4 srcValue = uvec4(0u, 0u, 0u, 0u);
  uvec4 x_22 = Src.Load(ivec3(0, 0, 0));
  srcValue = x_22;
  uint x_24 = srcValue.x;
  uint x_25 = (x_24 + 1u);
  Dst[ivec2(0, 0)] = srcValue.xxxx;
  return;
}
void main() {
  tint_symbol();
}


Error parsing GLSL shader:
ERROR: 0:4: '' :  syntax error, unexpected IDENTIFIER
ERROR: 1 compilation errors.  No code generated.



