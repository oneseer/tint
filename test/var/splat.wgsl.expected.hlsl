struct tint_symbol {
  float4 value : SV_Target0;
};

void from_immediate_f32() {
  const float tint_symbol_1 = 1.0f;
  float2 v2 = float2(tint_symbol_1, tint_symbol_1);
  const float tint_symbol_3 = 1.0f;
  float3 v3 = float3(tint_symbol_3, tint_symbol_3, tint_symbol_3);
  const float tint_symbol_5 = 1.0f;
  float4 v4 = float4(tint_symbol_5, tint_symbol_5, tint_symbol_5, tint_symbol_5);
}

void from_immediate_i32() {
  const int tint_symbol_7 = 1;
  int2 v2 = int2(tint_symbol_7, tint_symbol_7);
  const int tint_symbol_9 = 1;
  int3 v3 = int3(tint_symbol_9, tint_symbol_9, tint_symbol_9);
  const int tint_symbol_11 = 1;
  int4 v4 = int4(tint_symbol_11, tint_symbol_11, tint_symbol_11, tint_symbol_11);
}

void from_immediate_u32() {
  const uint tint_symbol_13 = 1u;
  uint2 v2 = uint2(tint_symbol_13, tint_symbol_13);
  const uint tint_symbol_15 = 1u;
  uint3 v3 = uint3(tint_symbol_15, tint_symbol_15, tint_symbol_15);
  const uint tint_symbol_17 = 1u;
  uint4 v4 = uint4(tint_symbol_17, tint_symbol_17, tint_symbol_17, tint_symbol_17);
}

void from_expression_f32() {
  const float tint_symbol_19 = (1.0f + 2.0f);
  float2 v2 = float2(tint_symbol_19, tint_symbol_19);
  const float tint_symbol_21 = (1.0f + 2.0f);
  float3 v3 = float3(tint_symbol_21, tint_symbol_21, tint_symbol_21);
  const float tint_symbol_23 = (1.0f + 2.0f);
  float4 v4 = float4(tint_symbol_23, tint_symbol_23, tint_symbol_23, tint_symbol_23);
}

void from_expression_i32() {
  const int tint_symbol_25 = (1 + 2);
  int2 v2 = int2(tint_symbol_25, tint_symbol_25);
  const int tint_symbol_27 = (1 + 2);
  int3 v3 = int3(tint_symbol_27, tint_symbol_27, tint_symbol_27);
  const int tint_symbol_29 = (1 + 2);
  int4 v4 = int4(tint_symbol_29, tint_symbol_29, tint_symbol_29, tint_symbol_29);
}

void from_expression_u32() {
  const uint tint_symbol_31 = (1u + 2u);
  uint2 v2 = uint2(tint_symbol_31, tint_symbol_31);
  const uint tint_symbol_33 = (1u + 2u);
  uint3 v3 = uint3(tint_symbol_33, tint_symbol_33, tint_symbol_33);
  const uint tint_symbol_35 = (1u + 2u);
  uint4 v4 = uint4(tint_symbol_35, tint_symbol_35, tint_symbol_35, tint_symbol_35);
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
  const float tint_symbol_37 = get_f32();
  float2 v2 = float2(tint_symbol_37, tint_symbol_37);
  const float tint_symbol_39 = get_f32();
  float3 v3 = float3(tint_symbol_39, tint_symbol_39, tint_symbol_39);
  const float tint_symbol_41 = get_f32();
  float4 v4 = float4(tint_symbol_41, tint_symbol_41, tint_symbol_41, tint_symbol_41);
}

void from_call_i32() {
  const int tint_symbol_43 = get_i32();
  int2 v2 = int2(tint_symbol_43, tint_symbol_43);
  const int tint_symbol_45 = get_i32();
  int3 v3 = int3(tint_symbol_45, tint_symbol_45, tint_symbol_45);
  const int tint_symbol_47 = get_i32();
  int4 v4 = int4(tint_symbol_47, tint_symbol_47, tint_symbol_47, tint_symbol_47);
}

void from_call_u32() {
  const uint tint_symbol_49 = get_u32();
  uint2 v2 = uint2(tint_symbol_49, tint_symbol_49);
  const uint tint_symbol_51 = get_u32();
  uint3 v3 = uint3(tint_symbol_51, tint_symbol_51, tint_symbol_51);
  const uint tint_symbol_53 = get_u32();
  uint4 v4 = uint4(tint_symbol_53, tint_symbol_53, tint_symbol_53, tint_symbol_53);
}

tint_symbol main() {
  const tint_symbol tint_symbol_55 = {float4(0.0f, 0.0f, 0.0f, 0.0f)};
  return tint_symbol_55;
}

