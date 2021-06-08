struct tint_symbol {
  float4 value : SV_Position;
};

void frexp_5a141e() {
  int3 arg_1 = int3(0, 0, 0);
  float3 res = frexp(float3(0.0f, 0.0f, 0.0f), arg_1);
}

tint_symbol vertex_main() {
  frexp_5a141e();
  const tint_symbol tint_symbol_1 = {float4(0.0f, 0.0f, 0.0f, 0.0f)};
  return tint_symbol_1;
}

void fragment_main() {
  frexp_5a141e();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  frexp_5a141e();
  return;
}

