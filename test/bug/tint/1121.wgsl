[[block]]
struct Buffer {
    matrix : mat4x4<f32>;
    vector : vec4<f32>;
};

struct NotBuffer {
    matrix : mat4x4<f32>;
    vector : vec4<f32>;
};

[[group(0), binding(0)]]
var<uniform> uniform_buffer: Buffer;

var<private> private_buffer: Buffer;

var<private> private_not_buffer: NotBuffer;

let matrix = mat4x4<f32>();

fn cast_required() {
  // Cast required for arithmetic with vector derived from a uniform buffer.
  var ua = matrix * uniform_buffer.vector;
  var ub = uniform_buffer.vector * matrix;
  var uc = matrix * (uniform_buffer.vector + vec4<f32>());
  var ud = matrix * (vec4<f32>() * uniform_buffer.vector);
  var ue = matrix * -uniform_buffer.vector;

  // Cast still required for private buffer using the same struct.
  var pa = matrix * private_buffer.vector;
  var pb = private_buffer.vector * matrix;
  var pc = matrix * (private_buffer.vector + vec4<f32>());
  var pd = matrix * (vec4<f32>() * private_buffer.vector);
  var pe = matrix * -private_buffer.vector;
}

fn cast_not_required() {
  // Cast not required for private buffer using a different struct.
  var a = matrix * private_not_buffer.vector;
  var b = private_not_buffer.vector *matrix;
  var c = matrix * (private_not_buffer.vector + vec4<f32>());
  var d = matrix * (vec4<f32>() * private_not_buffer.vector);
  var e = matrix * -private_not_buffer.vector;

  // Cast not required when the vector is swizzled.
  var swizzled = matrix * uniform_buffer.vector.xyzw;
}

[[stage(compute), workgroup_size(1)]]
fn main() {
  cast_required();
  cast_not_required();
}
