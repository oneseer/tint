#version 310 es

void insertBits_87826b() {
  uvec3 res = bitfieldInsert(uvec3(0u, 0u, 0u), uvec3(0u, 0u, 0u), int(1u), int(1u));
}

vec4 vertex_main() {
  insertBits_87826b();
  return vec4(0.0f, 0.0f, 0.0f, 0.0f);
}

void main() {
  vec4 inner_result = vertex_main();
  gl_Position = inner_result;
  gl_Position.y = -(gl_Position.y);
  gl_Position.z = ((2.0f * gl_Position.z) - gl_Position.w);
  return;
}
#version 310 es
precision mediump float;

void insertBits_87826b() {
  uvec3 res = bitfieldInsert(uvec3(0u, 0u, 0u), uvec3(0u, 0u, 0u), int(1u), int(1u));
}

void fragment_main() {
  insertBits_87826b();
}

void main() {
  fragment_main();
  return;
}
#version 310 es

void insertBits_87826b() {
  uvec3 res = bitfieldInsert(uvec3(0u, 0u, 0u), uvec3(0u, 0u, 0u), int(1u), int(1u));
}

void compute_main() {
  insertBits_87826b();
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void main() {
  compute_main();
  return;
}
