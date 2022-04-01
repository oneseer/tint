SKIP: FAILED


struct S {
  a : array<vec4<i32>, 4>,
}

@group(0) @binding(0) var<storage, read_write> buffer : array<S>;

var<private> v : u32;

fn idx1() -> i32 {
  v--;
  return 1;
}

fn idx2() -> i32 {
  v--;
  return 2;
}

fn idx3() -> i32 {
  v--;
  return 3;
}

fn main() {
  for(; (v < 10u); buffer[idx1()].a[idx2()][idx3()]--) {
  }
}

Failed to generate: error: unknown statement type: tint::ast::IncrementDecrementStatement
