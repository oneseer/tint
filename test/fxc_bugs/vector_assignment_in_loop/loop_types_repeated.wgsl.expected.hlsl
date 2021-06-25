void __tint_Set_bool2(inout bool2 vec, int idx, bool val) {
  switch(idx) {
    case 0: vec[0] = val; break;
    case 1: vec[1] = val; break;
  }
}

void __tint_Set_float2(inout float2 vec, int idx, float val) {
  switch(idx) {
    case 0: vec[0] = val; break;
    case 1: vec[1] = val; break;
  }
}

void __tint_Set_int3(inout int3 vec, int idx, int val) {
  switch(idx) {
    case 0: vec[0] = val; break;
    case 1: vec[1] = val; break;
    case 2: vec[2] = val; break;
  }
}

void __tint_Set_uint4(inout uint4 vec, int idx, uint val) {
  switch(idx) {
    case 0: vec[0] = val; break;
    case 1: vec[1] = val; break;
    case 2: vec[2] = val; break;
    case 3: vec[3] = val; break;
  }
}

[numthreads(1, 1, 1)]
void main() {
  float2 v2f = float2(0.0f, 0.0f);
  float2 v2f_2 = float2(0.0f, 0.0f);
  int3 v3i = int3(0, 0, 0);
  int3 v3i_2 = int3(0, 0, 0);
  uint4 v4u = uint4(0u, 0u, 0u, 0u);
  uint4 v4u_2 = uint4(0u, 0u, 0u, 0u);
  bool2 v2b = bool2(false, false);
  bool2 v2b_2 = bool2(false, false);
  {
    int i = 0;
    while (true) {
      if (!((i < 2))) {
        break;
      }
      __tint_Set_float2(v2f, i, 1.0f);
      __tint_Set_int3(v3i, i, 1);
      __tint_Set_uint4(v4u, i, 1u);
      __tint_Set_bool2(v2b, i, true);
      __tint_Set_float2(v2f_2, i, 1.0f);
      __tint_Set_int3(v3i_2, i, 1);
      __tint_Set_uint4(v4u_2, i, 1u);
      __tint_Set_bool2(v2b_2, i, true);
      {
        i = (i + 1);
      }
    }
  }
  return;
}
