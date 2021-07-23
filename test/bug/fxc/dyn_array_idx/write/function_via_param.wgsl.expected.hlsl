SKIP: FAILED

bug/fxc/dyn_array_idx/write/function_via_param.wgsl:16:12 error: FXC does not support assigning to a dynamically indexed array member of a private or function storage class structure.
As a workaround consider moving the array out the structure and into a module-scope or function-scope array.
See crbug.com/tint/998 for more information
  (*p).data[ubo.dynamic_idx] = 1;
           ^

