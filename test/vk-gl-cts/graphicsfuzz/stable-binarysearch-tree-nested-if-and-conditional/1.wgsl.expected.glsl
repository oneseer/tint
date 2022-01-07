vk-gl-cts/graphicsfuzz/stable-binarysearch-tree-nested-if-and-conditional/1.wgsl:105:7 warning: code is unreachable
      return;
      ^^^^^^

#version 310 es
precision mediump float;

struct BST {
  int data;
  int leftIndex;
  int rightIndex;
};
struct buf0 {
  vec2 injectionSwitch;
};

BST tree_1[10] = BST[10](BST(0, 0, 0), BST(0, 0, 0), BST(0, 0, 0), BST(0, 0, 0), BST(0, 0, 0), BST(0, 0, 0), BST(0, 0, 0), BST(0, 0, 0), BST(0, 0, 0), BST(0, 0, 0));
layout (binding = 0) uniform buf0_1 {
  vec2 injectionSwitch;
} x_16;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void makeTreeNode_struct_BST_i1_i1_i11_i1_(inout BST tree, inout int data) {
  int x_165 = data;
  tree.data = x_165;
  tree.leftIndex = -1;
  tree.rightIndex = -1;
  return;
}

void insert_i1_i1_(inout int treeIndex, inout int data_1) {
  int baseIndex = 0;
  BST param = BST(0, 0, 0);
  int param_1 = 0;
  int x_170 = 0;
  BST param_2 = BST(0, 0, 0);
  int param_3 = 0;
  baseIndex = 0;
  while (true) {
    int x_175 = baseIndex;
    int x_176 = treeIndex;
    if ((x_175 <= x_176)) {
    } else {
      break;
    }
    int x_179 = data_1;
    int x_182 = tree_1[baseIndex].data;
    if ((x_179 <= x_182)) {
      int x_189 = tree_1[baseIndex].leftIndex;
      if ((x_189 == -1)) {
        int x_194 = baseIndex;
        int x_195 = treeIndex;
        tree_1[x_194].leftIndex = x_195;
        float x_198 = x_16.injectionSwitch.x;
        float x_200 = x_16.injectionSwitch.y;
        if ((x_198 < x_200)) {
          int x_204 = treeIndex;
          BST x_206 = tree_1[x_204];
          param = x_206;
          int x_207 = data_1;
          param_1 = x_207;
          makeTreeNode_struct_BST_i1_i1_i11_i1_(param, param_1);
          tree_1[x_204] = param;
        }
        float x_212 = x_16.injectionSwitch.x;
        float x_214 = x_16.injectionSwitch.y;
        if ((x_212 < x_214)) {
          return;
        }
      } else {
        int x_220 = tree_1[baseIndex].leftIndex;
        baseIndex = x_220;
        continue;
      }
    } else {
      float x_222 = x_16.injectionSwitch.x;
      float x_224 = x_16.injectionSwitch.y;
      if ((x_222 < x_224)) {
        int x_231 = tree_1[baseIndex].rightIndex;
        x_170 = x_231;
      } else {
        int x_234 = tree_1[baseIndex].rightIndex;
        x_170 = x_234;
      }
      if ((x_170 == -1)) {
        int x_240 = baseIndex;
        int x_241 = treeIndex;
        tree_1[x_240].rightIndex = x_241;
        int x_243 = treeIndex;
        BST x_245 = tree_1[x_243];
        param_2 = x_245;
        int x_246 = data_1;
        param_3 = x_246;
        makeTreeNode_struct_BST_i1_i1_i11_i1_(param_2, param_3);
        tree_1[x_243] = param_2;
        return;
      } else {
        int x_252 = tree_1[baseIndex].rightIndex;
        baseIndex = x_252;
        continue;
      }
      return;
    }
    float x_254 = x_16.injectionSwitch.x;
    float x_256 = x_16.injectionSwitch.y;
    if ((x_254 > x_256)) {
      return;
    }
  }
  return;
}

int search_i1_(inout int target) {
  int index = 0;
  BST currentNode = BST(0, 0, 0);
  int x_261 = 0;
  index = 0;
  while (true) {
    if ((index != -1)) {
    } else {
      break;
    }
    BST x_271 = tree_1[index];
    currentNode = x_271;
    int x_273 = currentNode.data;
    int x_274 = target;
    if ((x_273 == x_274)) {
      int x_278 = target;
      return x_278;
    }
    int x_279 = target;
    int x_281 = currentNode.data;
    if ((x_279 > x_281)) {
      int x_287 = currentNode.rightIndex;
      x_261 = x_287;
    } else {
      int x_289 = currentNode.leftIndex;
      x_261 = x_289;
    }
    index = x_261;
  }
  return -1;
}

void main_1() {
  int treeIndex_1 = 0;
  BST param_4 = BST(0, 0, 0);
  int param_5 = 0;
  int param_6 = 0;
  int param_7 = 0;
  int param_8 = 0;
  int param_9 = 0;
  int param_10 = 0;
  int param_11 = 0;
  int param_12 = 0;
  int param_13 = 0;
  int param_14 = 0;
  int param_15 = 0;
  int param_16 = 0;
  int param_17 = 0;
  int param_18 = 0;
  int param_19 = 0;
  int param_20 = 0;
  int param_21 = 0;
  int param_22 = 0;
  int param_23 = 0;
  int count = 0;
  int i = 0;
  int result = 0;
  int param_24 = 0;
  treeIndex_1 = 0;
  BST x_91 = tree_1[0];
  param_4 = x_91;
  param_5 = 9;
  makeTreeNode_struct_BST_i1_i1_i11_i1_(param_4, param_5);
  tree_1[0] = param_4;
  treeIndex_1 = (treeIndex_1 + 1);
  param_6 = treeIndex_1;
  param_7 = 5;
  insert_i1_i1_(param_6, param_7);
  treeIndex_1 = (treeIndex_1 + 1);
  param_8 = treeIndex_1;
  param_9 = 12;
  insert_i1_i1_(param_8, param_9);
  treeIndex_1 = (treeIndex_1 + 1);
  param_10 = treeIndex_1;
  param_11 = 15;
  insert_i1_i1_(param_10, param_11);
  treeIndex_1 = (treeIndex_1 + 1);
  param_12 = treeIndex_1;
  param_13 = 7;
  insert_i1_i1_(param_12, param_13);
  treeIndex_1 = (treeIndex_1 + 1);
  param_14 = treeIndex_1;
  param_15 = 8;
  insert_i1_i1_(param_14, param_15);
  treeIndex_1 = (treeIndex_1 + 1);
  param_16 = treeIndex_1;
  param_17 = 2;
  insert_i1_i1_(param_16, param_17);
  treeIndex_1 = (treeIndex_1 + 1);
  param_18 = treeIndex_1;
  param_19 = 6;
  insert_i1_i1_(param_18, param_19);
  treeIndex_1 = (treeIndex_1 + 1);
  param_20 = treeIndex_1;
  param_21 = 17;
  insert_i1_i1_(param_20, param_21);
  treeIndex_1 = (treeIndex_1 + 1);
  param_22 = treeIndex_1;
  param_23 = 13;
  insert_i1_i1_(param_22, param_23);
  count = 0;
  i = 0;
  {
    for(; (i < 20); i = (i + 1)) {
      param_24 = i;
      int x_139 = search_i1_(param_24);
      result = x_139;
      switch(i) {
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 12:
        case 13:
        case 15:
        case 17: {
          if ((result == i)) {
            count = (count + 1);
          }
          break;
        }
        default: {
          if ((result == -1)) {
            count = (count + 1);
          }
          break;
        }
      }
    }
  }
  if ((count == 20)) {
    x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  } else {
    x_GLF_color = vec4(0.0f, 0.0f, 1.0f, 1.0f);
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


