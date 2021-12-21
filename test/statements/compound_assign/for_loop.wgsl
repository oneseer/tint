struct S {
  a : i32;
  b : vec4<f32>;
  c : mat2x2<f32>;
};
[[group(0), binding(0)]]
var<storage, read_write> v : S;

fn foo() {
  // Test a few compound assignments that use differently typed LHS and RHS.
  for (v.a <<= 2u; v.a < 100; v.a <<= 3u) {
  }
  for (v.b *= mat4x4<f32>(); v.b.x < 100.0; v.b *= mat4x4<f32>()) {
  }
  for (v.c *= 2.0; v.c[0].x < 100.0; v.c *= 2.0) {
  }
  // These overloads do not exist in MSL, so make sure we still generate a
  // single statement.
  for (v.c *= v.c; v.c[0].x < 100.0; v.c *= v.c) {
  }
  for (v.b.x %= 2.0; v.b.x < 100.0; v.b.x %= 3.0) {
  }
}
