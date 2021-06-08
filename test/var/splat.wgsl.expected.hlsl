struct tint_symbol {
  float4 value : SV_Target0;
};

void from_immediate_f32() {
  float2 v2 = float(1.0f);
  float3 v3 = float(1.0f);
  float4 v4 = float(1.0f);
}

void from_immediate_i32() {
  int2 v2 = int(1);
  int3 v3 = int(1);
  int4 v4 = int(1);
}

void from_immediate_u32() {
  uint2 v2 = uint(1u);
  uint3 v3 = uint(1u);
  uint4 v4 = uint(1u);
}

void from_expression_f32() {
  float2 v2 = float((1.0f + 2.0f));
  float3 v3 = float((1.0f + 2.0f));
  float4 v4 = float((1.0f + 2.0f));
}

void from_expression_i32() {
  int2 v2 = int((1 + 2));
  int3 v3 = int((1 + 2));
  int4 v4 = int((1 + 2));
}

void from_expression_u32() {
  uint2 v2 = uint((1u + 2u));
  uint3 v3 = uint((1u + 2u));
  uint4 v4 = uint((1u + 2u));
}

float get_f32() {
  return 1.0f;
}

int get_i32() {
  return 1;
}

uint get_u32() {
  return 1u;
}

void from_call_f32() {
  float2 v2 = float(get_f32());
  float3 v3 = float(get_f32());
  float4 v4 = float(get_f32());
}

void from_call_i32() {
  int2 v2 = int(get_i32());
  int3 v3 = int(get_i32());
  int4 v4 = int(get_i32());
}

void from_call_u32() {
  uint2 v2 = uint(get_u32());
  uint3 v3 = uint(get_u32());
  uint4 v4 = uint(get_u32());
}

tint_symbol main() {
  const tint_symbol tint_symbol_1 = {float4(0.0f, 0.0f, 0.0f, 0.0f)};
  return tint_symbol_1;
}

