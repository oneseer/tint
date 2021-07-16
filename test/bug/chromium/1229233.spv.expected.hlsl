struct tint_padded_array_element {
  int el;
};

ByteAddressBuffer sspp962809899buildInformation : register(t2, space7995392);

typedef tint_padded_array_element tint_symbol_ret[656896];
tint_symbol_ret tint_symbol(ByteAddressBuffer buffer, uint offset) {
  tint_padded_array_element arr[656896] = (tint_padded_array_element[656896])0;
  {
    for(uint i = 0u; (i < 656896u); i = (i + 1u)) {
      arr[i].el = asint(buffer.Load((offset + (i * 4100u))));
    }
  }
  return arr;
}

void main_1() {
  int orientation[656896] = (int[656896])0;
  const tint_padded_array_element x_28[656896] = tint_symbol(sspp962809899buildInformation, 36u);
  orientation[0] = x_28[0u].el;
  orientation[1] = x_28[1u].el;
  const int x_33 = x_28[2u].el;
  orientation[2] = x_33;
  orientation[3] = x_28[3u].el;
  const int x_37 = x_28[4u].el;
  orientation[36] = x_33;
  orientation[5] = x_28[5u].el;
  return;
}

void main() {
  main_1();
  return;
}
