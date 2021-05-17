
void foo() {
  int tint_symbol[2];
  int implict[2];
  implict = tint_symbol;
}

[numthreads(1, 1, 1)]
void unused_entry_point() {
  return;
}

