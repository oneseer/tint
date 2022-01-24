SKIP: FAILED

#version 310 es
precision mediump float;

struct RenderParams {
  mat4 modelViewProjectionMatrix;
  vec3 right;
  vec3 up;
};

layout (binding = 0) uniform RenderParams_1 {
  mat4 modelViewProjectionMatrix;
  vec3 right;
  vec3 up;
} render_params;

struct VertexInput {
  vec3 position;
  vec4 color;
  vec2 quad_pos;
};
struct VertexOutput {
  vec4 position;
  vec4 color;
  vec2 quad_pos;
};
struct tint_symbol_4 {
  vec3 position;
  vec4 color;
  vec2 quad_pos;
};
struct tint_symbol_5 {
  vec4 color;
  vec2 quad_pos;
  vec4 position;
};

VertexOutput vs_main_inner(VertexInput tint_symbol) {
  vec3 quad_pos = (mat2x3(render_params.right, render_params.up) * tint_symbol.quad_pos);
  vec3 position = (tint_symbol.position + (quad_pos * 0.01f));
  VertexOutput tint_symbol_1 = VertexOutput(vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec2(0.0f, 0.0f));
  tint_symbol_1.position = (render_params.modelViewProjectionMatrix * vec4(position, 1.0f));
  tint_symbol_1.color = tint_symbol.color;
  tint_symbol_1.quad_pos = tint_symbol.quad_pos;
  return tint_symbol_1;
}

struct tint_symbol_7 {
  vec4 color;
  vec2 quad_pos;
  vec4 position;
};
struct tint_symbol_8 {
  vec4 value;
};
struct SimulationParams {
  float deltaTime;
  vec4 seed;
};
struct Particle {
  vec3 position;
  float lifetime;
  vec4 color;
  vec3 velocity;
};
struct tint_symbol_10 {
  uvec3 GlobalInvocationID;
};
struct UBO {
  uint width;
};
struct tint_symbol_12 {
  uvec3 coord;
};
struct tint_symbol_14 {
  uvec3 coord;
};

tint_symbol_5 vs_main(tint_symbol_4 tint_symbol_3) {
  VertexInput tint_symbol_15 = VertexInput(tint_symbol_3.position, tint_symbol_3.color, tint_symbol_3.quad_pos);
  VertexOutput inner_result = vs_main_inner(tint_symbol_15);
  tint_symbol_5 wrapper_result = tint_symbol_5(vec4(0.0f, 0.0f, 0.0f, 0.0f), vec2(0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.position = inner_result.position;
  wrapper_result.color = inner_result.color;
  wrapper_result.quad_pos = inner_result.quad_pos;
  return wrapper_result;
}
in vec3 position;
in vec4 color;
in vec2 quad_pos;
out vec4 color;
out vec2 quad_pos;
void main() {
  tint_symbol_4 inputs;
  inputs.position = position;
  inputs.color = color;
  inputs.quad_pos = quad_pos;
  tint_symbol_5 outputs;
  outputs = vs_main(inputs);
  color = outputs.color;
  quad_pos = outputs.quad_pos;
  gl_Position = outputs.position;
  gl_Position.y = -gl_Position.y;
}


Error parsing GLSL shader:
ERROR: 0:90: 'color' : redefinition 
ERROR: 1 compilation errors.  No code generated.



#version 310 es
precision mediump float;

struct RenderParams {
  mat4 modelViewProjectionMatrix;
  vec3 right;
  vec3 up;
};
struct VertexInput {
  vec3 position;
  vec4 color;
  vec2 quad_pos;
};
struct VertexOutput {
  vec4 position;
  vec4 color;
  vec2 quad_pos;
};
struct tint_symbol_4 {
  vec3 position;
  vec4 color;
  vec2 quad_pos;
};
struct tint_symbol_5 {
  vec4 color;
  vec2 quad_pos;
  vec4 position;
};
struct tint_symbol_7 {
  vec4 color;
  vec2 quad_pos;
  vec4 position;
};
struct tint_symbol_8 {
  vec4 value;
};

vec4 fs_main_inner(VertexOutput tint_symbol) {
  vec4 color = tint_symbol.color;
  color.a = (color.a * max((1.0f - length(tint_symbol.quad_pos)), 0.0f));
  return color;
}

struct SimulationParams {
  float deltaTime;
  vec4 seed;
};
struct Particle {
  vec3 position;
  float lifetime;
  vec4 color;
  vec3 velocity;
};
struct tint_symbol_10 {
  uvec3 GlobalInvocationID;
};
struct UBO {
  uint width;
};
struct tint_symbol_12 {
  uvec3 coord;
};
struct tint_symbol_14 {
  uvec3 coord;
};

tint_symbol_8 fs_main(tint_symbol_7 tint_symbol_6) {
  VertexOutput tint_symbol_15 = VertexOutput(tint_symbol_6.position, tint_symbol_6.color, tint_symbol_6.quad_pos);
  vec4 inner_result_1 = fs_main_inner(tint_symbol_15);
  tint_symbol_8 wrapper_result_1 = tint_symbol_8(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result_1.value = inner_result_1;
  return wrapper_result_1;
}
in vec4 color;
in vec2 quad_pos;
out vec4 value;
void main() {
  tint_symbol_7 inputs;
  inputs.color = color;
  inputs.quad_pos = quad_pos;
  inputs.position = gl_FragCoord;
  tint_symbol_8 outputs;
  outputs = fs_main(inputs);
  value = outputs.value;
}



var<private> rand_seed : vec2<f32>;

fn rand() -> f32 {
  rand_seed.x = fract((cos(dot(rand_seed, vec2<f32>(23.140779495, 232.616897583))) * 136.816802979));
  rand_seed.y = fract((cos(dot(rand_seed, vec2<f32>(54.478565216, 345.841522217))) * 534.764526367));
  return rand_seed.y;
}

struct RenderParams {
  modelViewProjectionMatrix : mat4x4<f32>;
  right : vec3<f32>;
  up : vec3<f32>;
}

@binding(0) @group(0) var<uniform> render_params : RenderParams;

struct VertexInput {
  @location(0)
  position : vec3<f32>;
  @location(1)
  color : vec4<f32>;
  @location(2)
  quad_pos : vec2<f32>;
}

struct VertexOutput {
  @builtin(position)
  position : vec4<f32>;
  @location(0)
  color : vec4<f32>;
  @location(1)
  quad_pos : vec2<f32>;
}

@stage(vertex)
fn vs_main(tint_symbol : VertexInput) -> VertexOutput {
  var quad_pos = (mat2x3<f32>(render_params.right, render_params.up) * tint_symbol.quad_pos);
  var position = (tint_symbol.position + (quad_pos * 0.01));
  var tint_symbol_1 : VertexOutput;
  tint_symbol_1.position = (render_params.modelViewProjectionMatrix * vec4<f32>(position, 1.0));
  tint_symbol_1.color = tint_symbol.color;
  tint_symbol_1.quad_pos = tint_symbol.quad_pos;
  return tint_symbol_1;
}

@stage(fragment)
fn fs_main(tint_symbol : VertexOutput) -> @location(0) vec4<f32> {
  var color = tint_symbol.color;
  color.a = (color.a * max((1.0 - length(tint_symbol.quad_pos)), 0.0));
  return color;
}

struct SimulationParams {
  deltaTime : f32;
  seed : vec4<f32>;
}

struct Particle {
  position : vec3<f32>;
  lifetime : f32;
  color : vec4<f32>;
  velocity : vec3<f32>;
}

struct Particles {
  particles : array<Particle>;
}

@binding(0) @group(0) var<uniform> sim_params : SimulationParams;

@binding(1) @group(0) var<storage, read_write> data : Particles;

@binding(2) @group(0) var tint_symbol_2 : texture_2d<f32>;

@stage(compute) @workgroup_size(64)
fn simulate(@builtin(global_invocation_id) GlobalInvocationID : vec3<u32>) {
  rand_seed = ((sim_params.seed.xy + vec2<f32>(GlobalInvocationID.xy)) * sim_params.seed.zw);
  let idx = GlobalInvocationID.x;
  var particle = data.particles[idx];
  particle.velocity.z = (particle.velocity.z - (sim_params.deltaTime * 0.5));
  particle.position = (particle.position + (sim_params.deltaTime * particle.velocity));
  particle.lifetime = (particle.lifetime - sim_params.deltaTime);
  particle.color.a = smoothStep(0.0, 0.5, particle.lifetime);
  if ((particle.lifetime < 0.0)) {
    var coord = vec2<i32>(0, 0);
    for(var level = (textureNumLevels(tint_symbol_2) - 1); (level > 0); level = (level - 1)) {
      let probabilites = textureLoad(tint_symbol_2, coord, level);
      let value = vec4<f32>(rand());
      let mask = ((value >= vec4<f32>(0.0, probabilites.xyz)) & (value < probabilites));
      coord = (coord * 2);
      coord.x = (coord.x + select(0, 1, any(mask.yw)));
      coord.y = (coord.y + select(0, 1, any(mask.zw)));
    }
    let uv = (vec2<f32>(coord) / vec2<f32>(textureDimensions(tint_symbol_2)));
    particle.position = vec3<f32>((((uv - 0.5) * 3.0) * vec2<f32>(1.0, -1.0)), 0.0);
    particle.color = textureLoad(tint_symbol_2, coord, 0);
    particle.velocity.x = ((rand() - 0.5) * 0.100000001);
    particle.velocity.y = ((rand() - 0.5) * 0.100000001);
    particle.velocity.z = (rand() * 0.300000012);
    particle.lifetime = (0.5 + (rand() * 2.0));
  }
  data.particles[idx] = particle;
}

struct UBO {
  width : u32;
}

struct Buffer {
  weights : array<f32>;
}

@binding(3) @group(0) var<uniform> ubo : UBO;

@binding(4) @group(0) var<storage, read> buf_in : Buffer;

@binding(5) @group(0) var<storage, read_write> buf_out : Buffer;

@binding(6) @group(0) var tex_in : texture_2d<f32>;

@binding(7) @group(0) var tex_out : texture_storage_2d<rgba8unorm, write>;

@stage(compute) @workgroup_size(64)
fn import_level(@builtin(global_invocation_id) coord : vec3<u32>) {
  _ = &(buf_in);
  let offset = (coord.x + (coord.y * ubo.width));
  buf_out.weights[offset] = textureLoad(tex_in, vec2<i32>(coord.xy), 0).w;
}

@stage(compute) @workgroup_size(64)
fn export_level(@builtin(global_invocation_id) coord : vec3<u32>) {
  if (all((coord.xy < vec2<u32>(textureDimensions(tex_out))))) {
    let dst_offset = (coord.x + (coord.y * ubo.width));
    let src_offset = ((coord.x * 2u) + ((coord.y * 2u) * ubo.width));
    let a_1 = buf_in.weights[(src_offset + 0u)];
    let b = buf_in.weights[(src_offset + 1u)];
    let c = buf_in.weights[((src_offset + 0u) + ubo.width)];
    let d = buf_in.weights[((src_offset + 1u) + ubo.width)];
    let sum = dot(vec4<f32>(a_1, b, c, d), vec4<f32>(1.0));
    buf_out.weights[dst_offset] = (sum / 4.0);
    let probabilities = (vec4<f32>(a_1, (a_1 + b), ((a_1 + b) + c), sum) / max(sum, 0.0001));
    textureStore(tex_out, vec2<i32>(coord.xy), probabilities);
  }
}

Failed to generate: error: entry point 'simulate' references multiple variables that use the same resource binding @group(0), @binding(0)
benchmark/particles.wgsl:75:36 note: first resource binding usage declared here
@binding(0) @group(0) var<uniform> sim_params : SimulationParams;
                                   ^^^^^^^^^^

#version 310 es
precision mediump float;

struct RenderParams {
  mat4 modelViewProjectionMatrix;
  vec3 right;
  vec3 up;
};
struct VertexInput {
  vec3 position;
  vec4 color;
  vec2 quad_pos;
};
struct VertexOutput {
  vec4 position;
  vec4 color;
  vec2 quad_pos;
};
struct tint_symbol_4 {
  vec3 position;
  vec4 color;
  vec2 quad_pos;
};
struct tint_symbol_5 {
  vec4 color;
  vec2 quad_pos;
  vec4 position;
};
struct tint_symbol_7 {
  vec4 color;
  vec2 quad_pos;
  vec4 position;
};
struct tint_symbol_8 {
  vec4 value;
};
struct SimulationParams {
  float deltaTime;
  vec4 seed;
};
struct Particle {
  vec3 position;
  float lifetime;
  vec4 color;
  vec3 velocity;
};
struct tint_symbol_10 {
  uvec3 GlobalInvocationID;
};
struct UBO {
  uint width;
};

layout (binding = 3) uniform UBO_1 {
  uint width;
} ubo;
layout (binding = 4) buffer Buffer_1 {
  float weights[];
} buf_in;
layout (binding = 5) buffer Buffer_2 {
  float weights[];
} buf_out;

struct tint_symbol_12 {
  uvec3 coord;
};

uniform highp sampler2D tex_in_1;

void import_level_inner(uvec3 coord) {
  uint offset = (coord.x + (coord.y * ubo.width));
  buf_out.weights[offset] = texelFetch(tex_in_1, ivec2(coord.xy), 0).w;
}

struct tint_symbol_14 {
  uvec3 coord;
};

layout(local_size_x = 64, local_size_y = 1, local_size_z = 1) in;
void import_level(tint_symbol_12 tint_symbol_11) {
  import_level_inner(tint_symbol_11.coord);
  return;
}
void main() {
  tint_symbol_12 inputs;
  inputs.coord = gl_GlobalInvocationID;
  import_level(inputs);
}


#version 310 es
precision mediump float;

struct RenderParams {
  mat4 modelViewProjectionMatrix;
  vec3 right;
  vec3 up;
};
struct VertexInput {
  vec3 position;
  vec4 color;
  vec2 quad_pos;
};
struct VertexOutput {
  vec4 position;
  vec4 color;
  vec2 quad_pos;
};
struct tint_symbol_4 {
  vec3 position;
  vec4 color;
  vec2 quad_pos;
};
struct tint_symbol_5 {
  vec4 color;
  vec2 quad_pos;
  vec4 position;
};
struct tint_symbol_7 {
  vec4 color;
  vec2 quad_pos;
  vec4 position;
};
struct tint_symbol_8 {
  vec4 value;
};
struct SimulationParams {
  float deltaTime;
  vec4 seed;
};
struct Particle {
  vec3 position;
  float lifetime;
  vec4 color;
  vec3 velocity;
};
struct tint_symbol_10 {
  uvec3 GlobalInvocationID;
};
struct UBO {
  uint width;
};

layout (binding = 3) uniform UBO_1 {
  uint width;
} ubo;
layout (binding = 4) buffer Buffer_1 {
  float weights[];
} buf_in;
layout (binding = 5) buffer Buffer_2 {
  float weights[];
} buf_out;

struct tint_symbol_12 {
  uvec3 coord;
};
struct tint_symbol_14 {
  uvec3 coord;
};

uniform highp writeonly image2D tex_out_1;

void export_level_inner(uvec3 coord) {
  if (all(lessThan(coord.xy, uvec2(imageSize(tex_out_1))))) {
    uint dst_offset = (coord.x + (coord.y * ubo.width));
    uint src_offset = ((coord.x * 2u) + ((coord.y * 2u) * ubo.width));
    float a_1 = buf_in.weights[(src_offset + 0u)];
    float b = buf_in.weights[(src_offset + 1u)];
    float c = buf_in.weights[((src_offset + 0u) + ubo.width)];
    float d = buf_in.weights[((src_offset + 1u) + ubo.width)];
    float sum = dot(vec4(a_1, b, c, d), vec4(1.0f));
    buf_out.weights[dst_offset] = (sum / 4.0f);
    vec4 probabilities = (vec4(a_1, (a_1 + b), ((a_1 + b) + c), sum) / max(sum, 0.0001f));
    imageStore(tex_out_1, ivec2(coord.xy), probabilities);
  }
}

layout(local_size_x = 64, local_size_y = 1, local_size_z = 1) in;
void export_level(tint_symbol_14 tint_symbol_13) {
  export_level_inner(tint_symbol_13.coord);
  return;
}
void main() {
  tint_symbol_14 inputs;
  inputs.coord = gl_GlobalInvocationID;
  export_level(inputs);
}


