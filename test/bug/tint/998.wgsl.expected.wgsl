SKIP: FAILED

bug/tint/998.wgsl:18:9 error: FXC does not support assigning to a dynamically indexed array member of a private or function storage class structure.
As a workaround consider moving the array out the structure and into a module-scope or function-scope array.
See crbug.com/tint/998 for more information
  s.data[constants.zero] = 0u;
        ^

