struct Out {
  float4 pos;
  float none;
  float flat;
  float perspective_center;
  float perspective_centroid;
  float perspective_sample;
  float linear_center;
  float linear_centroid;
  float linear_sample;
};
struct tint_symbol {
  float none_1 : TEXCOORD0;
  nointerpolation float flat_1 : TEXCOORD1;
  linear float perspective_center_1 : TEXCOORD2;
  linear centroid float perspective_centroid_1 : TEXCOORD3;
  linear sample float perspective_sample_1 : TEXCOORD4;
  noperspective float linear_center_1 : TEXCOORD5;
  noperspective centroid float linear_centroid_1 : TEXCOORD6;
  noperspective sample float linear_sample_1 : TEXCOORD7;
  float4 pos_1 : SV_Position;
};

Out main_inner() {
  const Out tint_symbol_1 = (Out)0;
  return tint_symbol_1;
}

tint_symbol main() {
  const Out inner_result = main_inner();
  tint_symbol wrapper_result = (tint_symbol)0;
  wrapper_result.pos_1 = inner_result.pos;
  wrapper_result.none_1 = inner_result.none;
  wrapper_result.flat_1 = inner_result.flat;
  wrapper_result.perspective_center_1 = inner_result.perspective_center;
  wrapper_result.perspective_centroid_1 = inner_result.perspective_centroid;
  wrapper_result.perspective_sample_1 = inner_result.perspective_sample;
  wrapper_result.linear_center_1 = inner_result.linear_center;
  wrapper_result.linear_centroid_1 = inner_result.linear_centroid;
  wrapper_result.linear_sample_1 = inner_result.linear_sample;
  return wrapper_result;
}
