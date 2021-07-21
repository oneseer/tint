void quantizeToF16_2cddf3() {
  float2 res = float2(min16float2(float2(0.0f, 0.0f)));
}

struct tint_symbol {
  float4 value : SV_Position;
};

tint_symbol vertex_main() {
  quantizeToF16_2cddf3();
  const tint_symbol tint_symbol_1 = {float4(0.0f, 0.0f, 0.0f, 0.0f)};
  return tint_symbol_1;
}

void fragment_main() {
  quantizeToF16_2cddf3();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  quantizeToF16_2cddf3();
  return;
}
