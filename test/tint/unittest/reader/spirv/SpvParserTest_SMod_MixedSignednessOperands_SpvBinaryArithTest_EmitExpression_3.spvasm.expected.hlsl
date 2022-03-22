int2 value_or_one_if_zero_int2(int2 value) {
  return value == int2(0, 0) ? int2(1, 1) : value;
}

void main_1() {
  const int2 x_1 = (int2(30, 40) % value_or_one_if_zero_int2(asint(uint2(10u, 20u))));
  return;
}

void main() {
  main_1();
  return;
}
