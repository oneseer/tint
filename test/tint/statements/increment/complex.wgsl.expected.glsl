#version 310 es

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void unused_entry_point() {
  return;
}
struct S {
  ivec4 a[4];
};

layout(binding = 0, std430) buffer tint_symbol_block_1 {
  S inner[];
} tint_symbol;
uint v = 0u;
int idx1() {
  v = (v + 1u);
  return 1;
}

int idx2() {
  v = (v + 1u);
  return 2;
}

int idx3() {
  v = (v + 1u);
  return 3;
}

void tint_symbol_1() {
  while (true) {
    if (!((v < 10u))) {
      break;
    }
    {
    }
    {
      int tint_symbol_4 = idx1();
      int tint_symbol_5 = idx2();
      int tint_symbol_2_save = tint_symbol_4;
      int tint_symbol_2_save_1 = tint_symbol_5;
      int tint_symbol_3 = idx3();
      tint_symbol.inner[tint_symbol_2_save].a[tint_symbol_2_save_1][tint_symbol_3] = (tint_symbol.inner[tint_symbol_2_save].a[tint_symbol_2_save_1][tint_symbol_3] + 1);
    }
  }
}

