vk-gl-cts/graphicsfuzz/struct-and-unreachable-infinite-loop/0.wgsl:31:5 warning: code is unreachable
    return;
    ^^^^^^

#version 310 es
precision mediump float;

struct BST {
  int data;
  int leftIndex;
  int rightIndex;
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void makeTreeNode_struct_BST_i1_i1_i11_(inout BST tree) {
  tree.rightIndex = 1;
  return;
}

void main_1() {
  BST tree_1[10] = BST[10](BST(0, 0, 0), BST(0, 0, 0), BST(0, 0, 0), BST(0, 0, 0), BST(0, 0, 0), BST(0, 0, 0), BST(0, 0, 0), BST(0, 0, 0), BST(0, 0, 0), BST(0, 0, 0));
  BST param = BST(0, 0, 0);
  param = tree_1[0u];
  makeTreeNode_struct_BST_i1_i1_i11_(param);
  BST x_40 = param;
  BST x_42_1[10] = tree_1;
  x_42_1[0u] = x_40;
  tree_1 = x_42_1;
  if ((tree_1[0u].rightIndex == 0)) {
    while (true) {
    }
    return;
  }
  x_GLF_color = vec4(float(tree_1[0u].rightIndex), 0.0f, 0.0f, 1.0f);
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


