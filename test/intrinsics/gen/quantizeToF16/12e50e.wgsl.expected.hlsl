void quantizeToF16_12e50e() {
  float res = float(min16float(1.0f));
}

struct tint_symbol {
  float4 value : SV_Position;
};

tint_symbol vertex_main() {
  quantizeToF16_12e50e();
  const tint_symbol tint_symbol_1 = {float4(0.0f, 0.0f, 0.0f, 0.0f)};
  return tint_symbol_1;
}

void fragment_main() {
  quantizeToF16_12e50e();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  quantizeToF16_12e50e();
  return;
}
