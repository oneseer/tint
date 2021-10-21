SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[4];
};

uniform buf0 x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec4 v = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  int i = 0;
  int x_36 = x_6.x_GLF_uniform_int_values[3].el;
  float x_37 = float(x_36);
  v = vec4(x_37, x_37, x_37, x_37);
  int x_40 = x_6.x_GLF_uniform_int_values[0].el;
  i = x_40;
  while (true) {
    int x_45 = i;
    int x_47 = x_6.x_GLF_uniform_int_values[3].el;
    if ((x_45 < x_47)) {
    } else {
      break;
    }
    v[uvec3(0u, 1u, 2u)[i]] = float(i);
    {
      i = (i + 1);
    }
  }
  vec4 x_57 = v;
  int x_59 = x_6.x_GLF_uniform_int_values[0].el;
  int x_62 = x_6.x_GLF_uniform_int_values[1].el;
  int x_65 = x_6.x_GLF_uniform_int_values[2].el;
  int x_68 = x_6.x_GLF_uniform_int_values[3].el;
  if (all((x_57 == vec4(float(x_59), float(x_62), float(x_65), float(x_68))))) {
    int x_77 = x_6.x_GLF_uniform_int_values[1].el;
    int x_80 = x_6.x_GLF_uniform_int_values[0].el;
    int x_83 = x_6.x_GLF_uniform_int_values[0].el;
    int x_86 = x_6.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_77), float(x_80), float(x_83), float(x_86));
  } else {
    int x_90 = x_6.x_GLF_uniform_int_values[0].el;
    float x_91 = float(x_90);
    x_GLF_color = vec4(x_91, x_91, x_91, x_91);
  }
  return;
}

struct main_out {
  vec4 x_GLF_color_1;
};
struct tint_symbol_1 {
  vec4 x_GLF_color_1;
};

main_out tint_symbol_inner() {
  main_1();
  main_out tint_symbol_2 = main_out(x_GLF_color);
  return tint_symbol_2;
}

tint_symbol_1 tint_symbol() {
  main_out inner_result = tint_symbol_inner();
  tint_symbol_1 wrapper_result = tint_symbol_1(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_GLF_color_1 = inner_result.x_GLF_color_1;
  return wrapper_result;
}
out vec4 x_GLF_color_1;
void main() {
  tint_symbol_1 outputs;
  outputs = tint_symbol();
  x_GLF_color_1 = outputs.x_GLF_color_1;
}


Error parsing GLSL shader:
ERROR: 0:39: 'all' : no matching overloaded function found 
ERROR: 0:39: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



