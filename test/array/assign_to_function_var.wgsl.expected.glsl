#version 310 es
precision mediump float;

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void unused_entry_point() {
  return;
}
void main() {
  unused_entry_point();
}



struct tint_padded_array_element {
  int el;
};
struct S {
  tint_padded_array_element arr[4];
};

tint_padded_array_element src_private[4] = tint_padded_array_element[4](tint_padded_array_element(0), tint_padded_array_element(0), tint_padded_array_element(0), tint_padded_array_element(0));
shared tint_padded_array_element src_workgroup[4];
layout (binding = 0) uniform S_1 {
  tint_padded_array_element arr[4];
} src_uniform;
layout (binding = 1) buffer S_2 {
  tint_padded_array_element arr[4];
} src_storage;

tint_padded_array_element[4] ret_arr() {
  tint_padded_array_element tint_symbol[4] = tint_padded_array_element[4](tint_padded_array_element(0), tint_padded_array_element(0), tint_padded_array_element(0), tint_padded_array_element(0));
  return tint_symbol;
}

S ret_struct_arr() {
  S tint_symbol_1 = S(tint_padded_array_element[4](tint_padded_array_element(0), tint_padded_array_element(0), tint_padded_array_element(0), tint_padded_array_element(0)));
  return tint_symbol_1;
}

void foo(tint_padded_array_element src_param[4]) {
  tint_padded_array_element src_function[4] = tint_padded_array_element[4](tint_padded_array_element(0), tint_padded_array_element(0), tint_padded_array_element(0), tint_padded_array_element(0));
  tint_padded_array_element dst[4] = tint_padded_array_element[4](tint_padded_array_element(0), tint_padded_array_element(0), tint_padded_array_element(0), tint_padded_array_element(0));
  tint_padded_array_element tint_symbol_2[4] = tint_padded_array_element[4](tint_padded_array_element(1), tint_padded_array_element(2), tint_padded_array_element(3), tint_padded_array_element(3));
  dst = tint_symbol_2;
  dst = src_param;
  dst = ret_arr();
  tint_padded_array_element src_let[4] = tint_padded_array_element[4](tint_padded_array_element(0), tint_padded_array_element(0), tint_padded_array_element(0), tint_padded_array_element(0));
  dst = src_let;
  dst = src_function;
  dst = src_private;
  dst = src_workgroup;
  dst = ret_struct_arr().arr;
  dst = src_uniform.arr;
  dst = src_storage.arr;
  int dst_nested[4][3][2] = int[4][3][2](int[3][2](int[2](0, 0), int[2](0, 0), int[2](0, 0)), int[3][2](int[2](0, 0), int[2](0, 0), int[2](0, 0)), int[3][2](int[2](0, 0), int[2](0, 0), int[2](0, 0)), int[3][2](int[2](0, 0), int[2](0, 0), int[2](0, 0)));
  int src_nested[4][3][2] = int[4][3][2](int[3][2](int[2](0, 0), int[2](0, 0), int[2](0, 0)), int[3][2](int[2](0, 0), int[2](0, 0), int[2](0, 0)), int[3][2](int[2](0, 0), int[2](0, 0), int[2](0, 0)), int[3][2](int[2](0, 0), int[2](0, 0), int[2](0, 0)));
  dst_nested = src_nested;
}
