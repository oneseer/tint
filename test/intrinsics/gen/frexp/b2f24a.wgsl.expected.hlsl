struct tint_symbol {
  float4 value : SV_Position;
};

void frexp_b2f24a() {
  uint arg_1 = 0u;
  float res = frexp(1.0f, arg_1);
}

tint_symbol vertex_main() {
  frexp_b2f24a();
  const tint_symbol tint_symbol_1 = {float4(0.0f, 0.0f, 0.0f, 0.0f)};
  return tint_symbol_1;
}

void fragment_main() {
  frexp_b2f24a();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  frexp_b2f24a();
  return;
}

