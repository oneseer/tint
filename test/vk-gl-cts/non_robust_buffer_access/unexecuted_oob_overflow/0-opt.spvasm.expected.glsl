SKIP: FAILED

#version 310 es
precision mediump float;

struct In2 {
  int data_in2[8];
};
struct Out0 {
  int data_out0[1024];
};
struct In1 {
  int data_in1[512];
};
struct In0 {
  int data_in0[512];
};

uvec3 tint_symbol = uvec3(0u, 0u, 0u);
In2 x_13;
Out0 x_15;
In1 x_17;
In0 x_19;

void main_1() {
  uint base_index_in = 0u;
  uint base_index_out = 0u;
  int index_in0 = 0;
  int index_in1 = 0;
  int index_out0 = 0;
  int index_out1 = 0;
  int condition_index = 0;
  int i = 0;
  int temp0 = 0;
  int temp1 = 0;
  uint x_58 = tint_symbol.x;
  base_index_in = (128u * x_58);
  uint x_61 = tint_symbol.x;
  base_index_out = (256u * x_61);
  index_in0 = 127;
  index_in1 = 383;
  index_out0 = 255;
  index_out1 = 383;
  condition_index = 0;
  i = 0;
  {
    for(; (i < 256); i = (i + 1)) {
      int x_72 = x_13.data_in2[condition_index];
      if ((x_72 == 0)) {
        uint x_77 = base_index_out;
        int x_78 = index_out0;
        int x_86 = x_17.data_in1[(base_index_in + asuint(index_in0))];
        x_15.data_out0[(x_77 + asuint(x_78))] = x_86;
        index_out0 = (index_out0 - 1);
        index_in1 = (index_in1 - 1);
      } else {
        uint x_92 = base_index_out;
        int x_93 = index_out1;
        int x_101 = x_19.data_in0[(base_index_in + asuint(index_in1))];
        x_15.data_out0[(x_92 + asuint(x_93))] = x_101;
        index_out1 = (index_out1 - 1);
        index_in1 = (index_in1 - 1);
      }
      int x_110 = x_13.data_in2[(condition_index + 1)];
      condition_index = (condition_index + x_110);
      temp0 = index_in0;
      index_in0 = index_in1;
      index_in1 = temp0;
      temp1 = index_out0;
      index_out0 = index_out1;
      index_out1 = temp1;
    }
  }
  return;
}

struct tint_symbol_3 {
  uvec3 gl_WorkGroupID_param;
};

void tint_symbol_1_inner(uvec3 gl_WorkGroupID_param) {
  tint_symbol = gl_WorkGroupID_param;
  main_1();
}

layout(local_size_x = 4, local_size_y = 1, local_size_z = 1) in;
void tint_symbol_1(tint_symbol_3 tint_symbol_2) {
  tint_symbol_1_inner(tint_symbol_2.gl_WorkGroupID_param);
  return;
}
void main() {
  tint_symbol_3 inputs;
  inputs.gl_WorkGroupID_param = gl_WorkGroupID;
  tint_symbol_1(inputs);
}


Error parsing GLSL shader:
ERROR: 0:50: 'asuint' : no matching overloaded function found 
ERROR: 0:50: '+' :  wrong operand types: no operation '+' exists that takes a left-hand operand of type ' temp highp uint' and a right operand of type ' const float' (or there is no acceptable conversion)
ERROR: 0:50: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



