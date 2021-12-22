[numthreads(1, 1, 1)]
void unused_entry_point() {
  return;
}

static int a = 0;
static float b = 0.0f;

void foo(int maybe_zero) {
  a /= 1;
  a %= 1;
  a /= (maybe_zero == 0 ? 1 : maybe_zero);
  a %= (maybe_zero == 0 ? 1 : maybe_zero);
  b /= 0.0f;
  b %= 0.0f;
  b /= float(maybe_zero);
  b %= float(maybe_zero);
}
