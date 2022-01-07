warning: code is unreachable
#version 310 es
precision mediump float;

uint var_1 = 0u;

void main_1() {
  while (true) {
    if (false) {
      var_1 = 1u;
      {
        var_1 = 3u;
      }
      continue;
    }
    var_1 = 2u;
    {
      var_1 = 3u;
    }
  }
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


