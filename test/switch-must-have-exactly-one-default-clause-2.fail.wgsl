# v-0008: line 6: switch statement selector expression must be of a scalar integer type

entry_point vertex = main;
fn main() -> void {
  var a: i32 = 2;
  switch (a) {
    case 2: {}
    default: {}
    default: {}
  }
  return;
}

