struct strided_arr {
  uint el;
};

void main_1() {
  const strided_arr tint_symbol = {1u};
  const strided_arr tint_symbol_1 = {2u};
  strided_arr x_200[2] = {tint_symbol, tint_symbol_1};
  return;
}

void main() {
  main_1();
  return;
}
