struct S {
  a : i32;
  b : vec4<f32>;
  c : mat2x2<f32>;
};

[[group(0), binding(0)]] var<storage, read_write> v : S;

fn foo() {
  for(v.a <<= 2u; (v.a < 100); v.a <<= 3u) {
  }
  for(v.b *= mat4x4<f32>(); (v.b.x < 100.0); v.b *= mat4x4<f32>()) {
  }
  for(v.c *= 2.0; (v.c[0].x < 100.0); v.c *= 2.0) {
  }
  for(v.c *= v.c; (v.c[0].x < 100.0); v.c *= v.c) {
  }
  for(v.b.x %= 2.0; (v.b.x < 100.0); v.b.x %= 3.0) {
  }
}
