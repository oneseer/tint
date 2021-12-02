struct InnerS {
  int v;
};
struct S1 {
  InnerS a2[8];
};
struct OuterS {
  S1 a1[8];
};

cbuffer cbuffer_uniforms : register(b4, space1) {
  uint4 uniforms[1];
};

[numthreads(1, 1, 1)]
void main() {
  InnerS v = (InnerS)0;
  OuterS s = (OuterS)0;
  {
    S1 tint_symbol[8] = s.a1;
    InnerS tint_symbol_1[8] = tint_symbol[uniforms[0].x].a2;
    tint_symbol_1[uniforms[0].y] = v;
    tint_symbol[uniforms[0].x].a2 = tint_symbol_1;
    s.a1 = tint_symbol;
  }
  return;
}
