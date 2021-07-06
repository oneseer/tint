float tint_fmod(float lhs, float rhs) {
  return lhs - rhs * floor(lhs / rhs);
}

cbuffer cbuffer_x_30 : register(b3, space0) {
  uint4 x_30[3];
};
RWByteAddressBuffer x_35 : register(u0, space0);
ByteAddressBuffer x_39 : register(t1, space0);
ByteAddressBuffer x_42 : register(t2, space0);
static uint3 gl_GlobalInvocationID = uint3(0u, 0u, 0u);

int2 getCoordsFromFlatIndex_i1_(inout int index) {
  int d0 = 0;
  int d1 = 0;
  const int x_38 = index;
  const uint scalar_offset = (32u) / 4;
  const int x_45 = asint(x_30[scalar_offset / 4][scalar_offset % 4]);
  d0 = (x_38 / x_45);
  const int x_48 = index;
  const int x_49 = d0;
  const uint scalar_offset_1 = (32u) / 4;
  const int x_51 = asint(x_30[scalar_offset_1 / 4][scalar_offset_1 % 4]);
  d1 = (x_48 - (x_49 * x_51));
  return int2(d0, d1);
}

int getOutputFlatIndex_vi2_(inout int2 coords) {
  const int2 x_68 = coords;
  const uint scalar_offset_2 = (32u) / 4;
  const int x_72 = asint(x_30[scalar_offset_2 / 4][scalar_offset_2 % 4]);
  return int(dot(float2(x_68), float2(int2(x_72, 1))));
}

float getAAtOutCoords_vi2_(inout int2 coords_1) {
  int2 param = int2(0, 0);
  const int2 x_85 = coords_1;
  param = x_85;
  const int x_86 = getOutputFlatIndex_vi2_(param);
  const float x_88 = asfloat(x_39.Load((4u * uint(x_86))));
  return x_88;
}

float getBAtOutCoords_vi2_(inout int2 coords_2) {
  int2 param_1 = int2(0, 0);
  const int2 x_96 = coords_2;
  param_1 = x_96;
  const int x_97 = getOutputFlatIndex_vi2_(param_1);
  const int x_99 = asint(x_42.Load((4u * uint(x_97))));
  return float(x_99);
}

float binaryOperation_f1_f1_(inout float a, inout float b) {
  float x_130 = 0.0f;
  bool x_112 = false;
  bool x_113_phi = false;
  const float x_104 = a;
  const bool x_106 = (x_104 < 0.0f);
  x_113_phi = x_106;
  if (x_106) {
    const float x_109 = b;
    const float x_111 = b;
    x_112 = (floor(x_109) < x_111);
    x_113_phi = x_112;
  }
  if (x_113_phi) {
    const uint scalar_offset_3 = (0u) / 4;
    const float x_117 = asfloat(x_30[scalar_offset_3 / 4][scalar_offset_3 % 4]);
    return x_117;
  }
  const float x_119 = b;
  if ((x_119 == 0.0f)) {
    return 1.0f;
  }
  const float x_125 = b;
  if (!((round(tint_fmod(x_125, 2.0f)) == 1.0f))) {
    const float x_133 = a;
    const float x_135 = b;
    x_130 = pow(abs(x_133), x_135);
  } else {
    const float x_138 = a;
    const float x_140 = a;
    const float x_142 = b;
    x_130 = (sign(x_138) * pow(abs(x_140), x_142));
  }
  return x_130;
}

void setOutput_i1_f1_(inout int flatIndex, inout float value) {
  const int x_64 = flatIndex;
  const float x_65 = value;
  x_35.Store((4u * uint(x_64)), asuint(x_65));
  return;
}

void main_1() {
  int index_1 = 0;
  int i = 0;
  int flatIndex_1 = 0;
  int2 coords_3 = int2(0, 0);
  int param_2 = 0;
  float a_1 = 0.0f;
  int2 param_3 = int2(0, 0);
  float b_1 = 0.0f;
  int2 param_4 = int2(0, 0);
  float param_5 = 0.0f;
  float param_6 = 0.0f;
  int param_7 = 0;
  float param_8 = 0.0f;
  const uint x_156 = gl_GlobalInvocationID.x;
  index_1 = asint(x_156);
  i = 0;
  for(; (i < 2); i = (i + 1)) {
    flatIndex_1 = ((index_1 * 2) + i);
    const int x_172 = flatIndex_1;
    const uint scalar_offset_4 = (36u) / 4;
    const int x_175 = asint(x_30[scalar_offset_4 / 4][scalar_offset_4 % 4]);
    if ((x_172 < x_175)) {
      param_2 = flatIndex_1;
      const int2 x_182 = getCoordsFromFlatIndex_i1_(param_2);
      coords_3 = x_182;
      param_3 = coords_3;
      const float x_186 = getAAtOutCoords_vi2_(param_3);
      a_1 = x_186;
      param_4 = coords_3;
      const float x_190 = getBAtOutCoords_vi2_(param_4);
      b_1 = x_190;
      param_5 = a_1;
      param_6 = b_1;
      const float x_195 = binaryOperation_f1_f1_(param_5, param_6);
      param_7 = flatIndex_1;
      param_8 = x_195;
      setOutput_i1_f1_(param_7, param_8);
    }
  }
  return;
}

struct tint_symbol_1 {
  uint3 gl_GlobalInvocationID_param : SV_DispatchThreadID;
};

[numthreads(128, 1, 1)]
void main(tint_symbol_1 tint_symbol) {
  const uint3 gl_GlobalInvocationID_param = tint_symbol.gl_GlobalInvocationID_param;
  gl_GlobalInvocationID = gl_GlobalInvocationID_param;
  main_1();
  return;
}
