@group(0) @binding(0) var x_10 : sampler_comparison;

@group(0) @binding(1) var x_20 : texture_depth_2d;

fn main_1() {
  let x_131 : f32 = textureSampleCompareLevel(x_20, x_10, (vec3<f32>().xy / vec3<f32>().z), 0.200000003);
  return;
}

@stage(fragment)
fn main() {
  main_1();
}
