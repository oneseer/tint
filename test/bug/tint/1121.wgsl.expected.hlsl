struct tint_symbol {
  float4x4 tint_symbol_1;
  float4 tint_symbol_2;
};
struct NotBuffer {
  float4x4 tint_symbol_1;
  float4 tint_symbol_2;
};

cbuffer cbuffer_uniform_buffer : register(b0, space0) {
  uint4 uniform_buffer[5];
};
static tint_symbol private_buffer = (tint_symbol)0;
static NotBuffer private_not_buffer = (NotBuffer)0;
static const float4x4 tint_symbol_1 = float4x4(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

void cast_required() {
  float4 ua = mul(asfloat(uniform_buffer[4]), tint_symbol_1);
  float4 ub = mul(tint_symbol_1, asfloat(uniform_buffer[4]));
  float4 uc = mul((asfloat(uniform_buffer[4]) + float4(0.0f, 0.0f, 0.0f, 0.0f)), tint_symbol_1);
  float4 ud = mul((float4(0.0f, 0.0f, 0.0f, 0.0f) * asfloat(uniform_buffer[4])), tint_symbol_1);
  float4 ue = mul(-(asfloat(uniform_buffer[4])), tint_symbol_1);
  float4 pa = mul(private_buffer.tint_symbol_2, tint_symbol_1);
  float4 pb = mul(tint_symbol_1, private_buffer.tint_symbol_2);
  float4 pc = mul((private_buffer.tint_symbol_2 + float4(0.0f, 0.0f, 0.0f, 0.0f)), tint_symbol_1);
  float4 pd = mul((float4(0.0f, 0.0f, 0.0f, 0.0f) * private_buffer.tint_symbol_2), tint_symbol_1);
  float4 pe = mul(-(private_buffer.tint_symbol_2), tint_symbol_1);
}

void cast_not_required() {
  float4 a = mul(private_not_buffer.tint_symbol_2, tint_symbol_1);
  float4 b = mul(tint_symbol_1, private_not_buffer.tint_symbol_2);
  float4 c = mul((private_not_buffer.tint_symbol_2 + float4(0.0f, 0.0f, 0.0f, 0.0f)), tint_symbol_1);
  float4 d = mul((float4(0.0f, 0.0f, 0.0f, 0.0f) * private_not_buffer.tint_symbol_2), tint_symbol_1);
  float4 e = mul(-(private_not_buffer.tint_symbol_2), tint_symbol_1);
  float4 swizzled = mul(asfloat(uniform_buffer[4]).xyzw, tint_symbol_1);
}

[numthreads(1, 1, 1)]
void main() {
  cast_required();
  cast_not_required();
  return;
}
