struct S_1 {
  uint field0;
};
struct S_2 {
  uint field0;
};

void main_1() {
  const S_1 x_2 = {10u};
  const S_2 x_3 = {10u};
  return;
}

[numthreads(1, 1, 1)]
void main() {
  main_1();
  return;
}
