type Arr = [[stride(4100)]] array<i32, 656896>;

struct sspp9255_5720buildInformationS {
  foot_rint : vec4<f32>;
  offset : vec4<f32>;
  essence : i32;
  orientation : Arr;
};

[[block]]
struct x_B1__uildIn________n {
  passthru : sspp9255_5720buildInformationS;
};

[[group(7995392), binding(2)]] var<storage, read> sspp962809899buildInformation : x_B1__uildIn________n;

fn main_1() {
  var orientation : array<i32, 656896>;
  let x_28 : Arr = sspp962809899buildInformation.passthru.orientation;
  orientation[0] = x_28[0u];
  orientation[1] = x_28[1u];
  let x_33 : i32 = x_28[2u];
  orientation[2] = x_33;
  orientation[3] = x_28[3u];
  let x_37 : i32 = x_28[4u];
  orientation[36] = x_33;
  orientation[5] = x_28[5u];
  return;
}

[[stage(fragment)]]
fn main() {
  main_1();
}
