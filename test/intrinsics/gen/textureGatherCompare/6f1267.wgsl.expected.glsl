SKIP: FAILED


[[internal(disable_validation__binding_point_collision), group(1), binding(0)]] var arg_0 : texture_depth_2d_array;

[[internal(disable_validation__binding_point_collision), group(1), binding(1)]] var arg_1 : sampler_comparison;

[[group(0), binding(1), internal(disable_validation__binding_point_collision)]] var arg_0_arg_1 : texture_depth_2d_array;

[[group(0), binding(0)]] var placeholder_sampler : sampler;

fn textureGatherCompare_6f1267() {
  var res : vec4<f32> = textureGatherCompare(arg_0_arg_1, placeholder_sampler, vec2<f32>(), 1, 1.0, vec2<i32>());
}

[[stage(vertex)]]
fn vertex_main() -> [[builtin(position)]] vec4<f32> {
  textureGatherCompare_6f1267();
  return vec4<f32>();
}

[[stage(fragment)]]
fn fragment_main() {
  textureGatherCompare_6f1267();
}

[[stage(compute), workgroup_size(1)]]
fn compute_main() {
  textureGatherCompare_6f1267();
}

error: no matching call to textureGatherCompare(texture_depth_2d_array, sampler, vec2<f32>, i32, f32, vec2<i32>)

6 candidate functions:
  textureGatherCompare(texture: texture_depth_2d_array, sampler: sampler_comparison, coords: vec2<f32>, array_index: i32, depth_ref: f32, offset: vec2<i32>) -> vec4<f32>
  textureGatherCompare(texture: texture_depth_2d_array, sampler: sampler_comparison, coords: vec2<f32>, array_index: i32, depth_ref: f32) -> vec4<f32>
  textureGatherCompare(texture: texture_depth_cube_array, sampler: sampler_comparison, coords: vec3<f32>, array_index: i32, depth_ref: f32) -> vec4<f32>
  textureGatherCompare(texture: texture_depth_2d, sampler: sampler_comparison, coords: vec2<f32>, depth_ref: f32, offset: vec2<i32>) -> vec4<f32>
  textureGatherCompare(texture: texture_depth_2d, sampler: sampler_comparison, coords: vec2<f32>, depth_ref: f32) -> vec4<f32>
  textureGatherCompare(texture: texture_depth_cube, sampler: sampler_comparison, coords: vec3<f32>, depth_ref: f32) -> vec4<f32>

