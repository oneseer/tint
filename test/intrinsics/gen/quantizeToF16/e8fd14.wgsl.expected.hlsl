void quantizeToF16_e8fd14() {
  float3 res = float3(min16float3(float3(0.0f, 0.0f, 0.0f)));
}

struct tint_symbol {
  float4 value : SV_Position;
};

tint_symbol vertex_main() {
  quantizeToF16_e8fd14();
  const tint_symbol tint_symbol_1 = {float4(0.0f, 0.0f, 0.0f, 0.0f)};
  return tint_symbol_1;
}

void fragment_main() {
  quantizeToF16_e8fd14();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  quantizeToF16_e8fd14();
  return;
}
