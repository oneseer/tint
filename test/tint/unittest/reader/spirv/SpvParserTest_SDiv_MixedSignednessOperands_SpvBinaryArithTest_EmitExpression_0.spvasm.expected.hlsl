int value_or_one_if_zero_int(int value) {
  return value == 0 ? 1 : value;
}

void main_1() {
  const int x_1 = (30 / value_or_one_if_zero_int(asint(10u)));
  return;
}

void main() {
  main_1();
  return;
}
