intrinsics/modf.wgsl:4:22 warning: use of deprecated intrinsic
    let frac : f32 = modf(1.23, &whole);
                     ^^^^

[[stage(compute), workgroup_size(1)]]
fn main() {
  var whole : f32;
  let frac : f32 = modf(1.230000019, &(whole));
}
