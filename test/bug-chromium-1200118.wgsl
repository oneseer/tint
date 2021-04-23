let pos : array<vec2<f32>, 3> = array<vec2<f32>, 3>(
    vec2<f32>(0.0, 0.9),
    vec2<f32>(-0.9, -0.9),
    vec2<f32>(0.9, -0.9));

[[stage(vertex)]]
fn main([[builtin(vertex_index)]] VertexIndex : u32)
     -> [[builtin(position)]] vec4<f32> {
  return vec4<f32>(pos[VertexIndex], 0.0, 1.0);
}

[[block]]
struct Test1 {
	[[offset(0)]] foo : u32;
	[[offset(4)]] arrayTest1 : [[stride(4)]] array<u32, 10>;
};

[[block]]
struct Test2 {
	[[offset(0)]] arrayTest2 : [[stride(44)]] array<Test1, 10>;
};

[[group(0), binding(0)]] var<storage> test : Test2;

[[stage(fragment)]]
fn main() -> [[location(0)]] vec4<f32> {

	var gValue : u32 = 1u;

  //this works:
	gValue = test.arrayTest2[0].arrayTest1[0];

  //this also still works
  const testStruct : Test1 = test.arrayTest2[0];

  //but this causes an error
  gValue = testStruct.arrayTest1[0];

  return vec4<f32>(1.0, f32(gValue), 0.0, 1.0);
}
