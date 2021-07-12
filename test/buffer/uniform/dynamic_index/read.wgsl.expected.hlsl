float2x3 tint_symbol_8(uint4 buffer[88], uint offset) {
  const uint scalar_offset = ((offset + 0u)) / 4;
  const uint scalar_offset_1 = ((offset + 16u)) / 4;
  return float2x3(asfloat(buffer[scalar_offset / 4].xyz), asfloat(buffer[scalar_offset_1 / 4].xyz));
}

float3x2 tint_symbol_10(uint4 buffer[88], uint offset) {
  const uint scalar_offset_2 = ((offset + 0u)) / 4;
  uint4 ubo_load = buffer[scalar_offset_2 / 4];
  const uint scalar_offset_3 = ((offset + 8u)) / 4;
  uint4 ubo_load_1 = buffer[scalar_offset_3 / 4];
  const uint scalar_offset_4 = ((offset + 16u)) / 4;
  uint4 ubo_load_2 = buffer[scalar_offset_4 / 4];
  return float3x2(asfloat(((scalar_offset_2 & 2) ? ubo_load.zw : ubo_load.xy)), asfloat(((scalar_offset_3 & 2) ? ubo_load_1.zw : ubo_load_1.xy)), asfloat(((scalar_offset_4 & 2) ? ubo_load_2.zw : ubo_load_2.xy)));
}

typedef int4 tint_symbol_12_ret[4];
tint_symbol_12_ret tint_symbol_12(uint4 buffer[88], uint offset) {
  const uint scalar_offset_5 = ((offset + 0u)) / 4;
  const uint scalar_offset_6 = ((offset + 16u)) / 4;
  const uint scalar_offset_7 = ((offset + 32u)) / 4;
  const uint scalar_offset_8 = ((offset + 48u)) / 4;
  const int4 tint_symbol_13[4] = {asint(buffer[scalar_offset_5 / 4]), asint(buffer[scalar_offset_6 / 4]), asint(buffer[scalar_offset_7 / 4]), asint(buffer[scalar_offset_8 / 4])};
  return tint_symbol_13;
}

cbuffer cbuffer_s : register(b0, space0) {
  uint4 s[88];
};

struct tint_symbol_1 {
  uint idx : SV_GroupIndex;
};

[numthreads(1, 1, 1)]
void main(tint_symbol_1 tint_symbol) {
  const uint idx = tint_symbol.idx;
  const uint scalar_offset_9 = ((176u * idx)) / 4;
  const int3 a = asint(s[scalar_offset_9 / 4].xyz);
  const uint scalar_offset_10 = (((176u * idx) + 12u)) / 4;
  const int b = asint(s[scalar_offset_10 / 4][scalar_offset_10 % 4]);
  const uint scalar_offset_11 = (((176u * idx) + 16u)) / 4;
  const uint3 c = s[scalar_offset_11 / 4].xyz;
  const uint scalar_offset_12 = (((176u * idx) + 28u)) / 4;
  const uint d = s[scalar_offset_12 / 4][scalar_offset_12 % 4];
  const uint scalar_offset_13 = (((176u * idx) + 32u)) / 4;
  const float3 e = asfloat(s[scalar_offset_13 / 4].xyz);
  const uint scalar_offset_14 = (((176u * idx) + 44u)) / 4;
  const float f = asfloat(s[scalar_offset_14 / 4][scalar_offset_14 % 4]);
  const float2x3 g = tint_symbol_8(s, ((176u * idx) + 48u));
  const float3x2 h = tint_symbol_10(s, ((176u * idx) + 80u));
  const int4 i[4] = tint_symbol_12(s, ((176u * idx) + 112u));
  return;
}
