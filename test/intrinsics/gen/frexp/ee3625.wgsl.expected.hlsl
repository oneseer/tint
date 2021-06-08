struct tint_symbol {
  float4 value : SV_Position;
};

void frexp_ee3625() {
  uint2 arg_1 = uint2(0u, 0u);
  float2 res = frexp(float2(0.0f, 0.0f), arg_1);
}

tint_symbol vertex_main() {
  frexp_ee3625();
  const tint_symbol tint_symbol_1 = {float4(0.0f, 0.0f, 0.0f, 0.0f)};
  return tint_symbol_1;
}

void fragment_main() {
  frexp_ee3625();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  frexp_ee3625();
  return;
}

