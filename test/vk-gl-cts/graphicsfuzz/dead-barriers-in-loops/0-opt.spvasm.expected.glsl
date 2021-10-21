SKIP: FAILED

#version 310 es
precision mediump float;

struct theSSBO {
  int out_data;
};
struct buf1 {
  vec2 injectionSwitch;
};

theSSBO x_4;
uniform buf1 x_6;

void main_1() {
  int i = 0;
  float GLF_live3s = 0.0f;
  int i_1 = 0;
  int z = 0;
  x_4.out_data = 42;
  float x_37 = x_6.injectionSwitch.x;
  float x_39 = x_6.injectionSwitch.y;
  if ((x_37 > x_39)) {
    GroupMemoryBarrierWithGroupSync();
  }
  float x_44 = x_6.injectionSwitch.x;
  float x_46 = x_6.injectionSwitch.y;
  if ((x_44 > x_46)) {
    GroupMemoryBarrierWithGroupSync();
  }
  float x_51 = x_6.injectionSwitch.y;
  i = int(x_51);
  {
    for(; (i > 0); i = (i - 1)) {
      GroupMemoryBarrierWithGroupSync();
    }
  }
  GLF_live3s = 0.0f;
  while (true) {
    i_1 = 1;
    {
      for(; (i_1 < 2); i_1 = (i_1 + 1)) {
        float x_74 = x_6.injectionSwitch.x;
        if ((x_74 > 1.0f)) {
          GroupMemoryBarrierWithGroupSync();
        }
        float x_79 = x_6.injectionSwitch.x;
        float x_81 = x_6.injectionSwitch.y;
        if ((x_79 > x_81)) {
          GroupMemoryBarrierWithGroupSync();
        }
        float x_86 = x_6.injectionSwitch.y;
        z = int(x_86);
        {
          for(; (z > 0); z = (z - 1)) {
            GLF_live3s = (GLF_live3s + 1.0f);
          }
        }
        if ((i_1 >= 1)) {
          float x_104 = x_6.injectionSwitch.x;
          if ((x_104 > 1.0f)) {
            GroupMemoryBarrierWithGroupSync();
          }
        }
      }
    }
    {
      float x_111 = x_6.injectionSwitch.x;
      float x_113 = x_6.injectionSwitch.y;
      if ((x_111 > x_113)) {
      } else {
        break;
      }
    }
  }
  return;
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


Error parsing GLSL shader:
ERROR: 0:23: 'GroupMemoryBarrierWithGroupSync' : no matching overloaded function found 
ERROR: 0:23: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



