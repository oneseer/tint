[[block]]
struct buf0 {
  resolution : vec2<f32>;
};

var<private> gl_FragCoord : vec4<f32>;

[[group(0), binding(0)]] var<uniform> x_17 : buf0;

var<private> x_GLF_color : vec4<f32>;

var<private> x_751 : vec2<i32> = vec2<i32>(0, 0);

fn main_1() {
  var map : array<i32, 256>;
  var x_51 : bool;
  var x_448_phi : i32;
  var x_623_phi : vec2<i32>;
  var x_500_phi : bool;
  var x_449_phi : i32;
  var x_501_phi : bool;
  switch(0u) {
    default: {
      let x_13 : vec4<f32> = gl_FragCoord;
      let x_21 : ptr<uniform, vec2<f32>> = &(x_17.resolution);
      let x_22 : vec2<f32> = *(x_21);
      let x_23 : vec2<f32> = (vec2<f32>(x_13.x, x_13.y) / x_22);
      let x_34 : i32 = i32((x_23.x * 16.0));
      let x_757 : ptr<private, i32> = &(x_751[select(0, 1, (bitcast<u32>(0) <= 1u))]);
      let x_39 : i32 = i32((16.0 * x_23.y));
      x_448_phi = 0;
      loop {
        var x_61 : i32;
        let x_448 : i32 = x_448_phi;
        x_51 = (x_448 < bitcast<i32>(256u));
        if (x_51) {
        } else {
          break;
        }

        continuing {
          map[x_448] = 0;
          let x_762 : ptr<private, f32> = &(x_GLF_color[select(0u, 3u, (bitcast<u32>(0) <= bitcast<u32>(3)))]);
          x_61 = bitcast<i32>((1u + bitcast<u32>(x_448)));
          x_448_phi = x_61;
        }
      }
      let x_767 : ptr<function, i32> = &(map[select(141, 255, (bitcast<u32>(141) <= bitcast<u32>(255)))]);
      x_623_phi = vec2<i32>(0, 0);
      x_500_phi = true;
      x_449_phi = 0;
      var x_623 : vec2<i32>;
      var x_449 : i32;
      var x_91 : bool;
      var x_111 : bool;
      var x_116 : i32;
      var x_132 : bool;
      var x_137 : i32;
      var x_152 : bool;
      var x_157 : i32;
      var x_642 : vec2<i32>;
      var x_479 : bool;
      var x_92_phi : bool;
      var x_112_phi : bool;
      var x_454_phi : i32;
      var x_133_phi : bool;
      var x_456_phi : i32;
      var x_153_phi : bool;
      var x_457_phi : i32;
      var x_642_phi : vec2<i32>;
      var x_479_phi : bool;
      var x_477_phi : i32;
      var x_644_phi : vec2<i32>;
      var x_529_phi : i32;
      var x_478_phi : bool;
      x_623 = x_623_phi;
      let x_500 : bool = x_500_phi;
      x_449 = x_449_phi;
      x_501_phi = false;
      if (true) {
        let x_73 : i32 = (1 + bitcast<i32>(x_449));
        let x_76 : i32 = x_623.x;
        let x_77 : bool = (x_76 > bitcast<i32>(0u));
        x_92_phi = x_77;
        if (x_77) {
          let x_772 : ptr<uniform, buf0> = &(x_17);
          let x_773 : ptr<function, array<i32, 256>> = &(map);
          let x_90 : i32 = map[((x_76 - bitcast<i32>(2u)) + bitcast<i32>((16u * bitcast<u32>(x_623.y))))];
          x_91 = (x_90 == bitcast<i32>(0u));
          x_92_phi = x_91;
        }
        let x_92 : bool = x_92_phi;
        let x_551 : i32 = select(1, 0, x_92);
        let x_98 : i32 = x_623.y;
        let x_99 : bool = (x_98 > bitcast<i32>(0u));
        x_112_phi = x_99;
        if (x_99) {
          let x_775 : ptr<uniform, f32> = &(x_17.resolution[select(0, 1, (0u <= bitcast<u32>(1)))]);
          let x_776 : i32 = *(x_767);
          let x_110 : i32 = map[(x_76 + ((x_98 - bitcast<i32>(2u)) * bitcast<i32>(16u)))];
          x_111 = (x_110 == bitcast<i32>(0u));
          x_112_phi = x_111;
        }
        let x_112 : bool = x_112_phi;
        x_454_phi = x_551;
        if (x_112) {
          x_116 = (x_551 + bitcast<i32>(1u));
          let x_782 : vec2<f32> = *(x_21);
          x_454_phi = x_116;
        }
        let x_454 : i32 = x_454_phi;
        let x_120 : bool = (x_76 < bitcast<i32>(14u));
        x_133_phi = x_120;
        if (x_120) {
          let x_784 : i32 = *(x_757);
          let x_131 : i32 = map[((x_98 * bitcast<i32>(16u)) + (x_76 + 2))];
          x_132 = (0u == bitcast<u32>(x_131));
          let x_787 : ptr<private, i32> = &(x_751[select(0, 1, (bitcast<u32>(0) <= bitcast<u32>(1)))]);
          x_133_phi = x_132;
        }
        let x_133 : bool = x_133_phi;
        x_456_phi = x_454;
        if (x_133) {
          let x_790 : ptr<uniform, f32> = &((*(x_21))[select(1u, 1u, (bitcast<u32>(1) <= 1u))]);
          x_137 = (x_454 + bitcast<i32>(1u));
          let x_791 : ptr<private, f32> = &(gl_FragCoord[select(1u, 3u, (bitcast<u32>(1) <= bitcast<u32>(3)))]);
          x_456_phi = x_137;
        }
        let x_456 : i32 = x_456_phi;
        let x_140 : bool = (x_98 < bitcast<i32>(14u));
        x_153_phi = x_140;
        if (x_140) {
          let x_151 : i32 = map[(x_76 + bitcast<i32>((16u * bitcast<u32>(bitcast<i32>((2u + bitcast<u32>(x_98)))))))];
          x_152 = (0u == bitcast<u32>(x_151));
          let x_792 : i32 = *(x_757);
          x_153_phi = x_152;
        }
        let x_153 : bool = x_153_phi;
        let x_795 : ptr<private, i32> = &(x_751[select(0, 1, (0u <= 1u))]);
        x_457_phi = x_456;
        if (x_153) {
          x_157 = (x_456 + 1);
          x_457_phi = x_157;
        }
        let x_457 : i32 = x_457_phi;
        let x_798 : ptr<uniform, f32> = &(x_17.resolution[select(0, 1, (bitcast<u32>(0) <= 1u))]);
        x_642_phi = x_623;
        x_479_phi = false;
        x_477_phi = 0;
        loop {
          var x_199 : i32;
          var x_643_phi : vec2<i32>;
          var x_526_phi : i32;
          var x_545_phi : bool;
          x_642 = x_642_phi;
          x_479 = x_479_phi;
          let x_477 : i32 = x_477_phi;
          if ((x_477 < bitcast<i32>(8u))) {
          } else {
            break;
          }
          x_643_phi = x_642;
          x_526_phi = 0;
          x_545_phi = x_479;
          var x_643 : vec2<i32>;
          var x_526 : i32;
          var x_545 : bool;
          var x_646_phi : vec2<i32>;
          x_643 = x_643_phi;
          x_526 = x_526_phi;
          x_545 = x_545_phi;
          if ((x_526 < 8)) {
            let x_803 : ptr<uniform, f32> = &((*(x_21))[select(1, 1, (bitcast<u32>(1) <= 1u))]);
            let x_180 : i32 = bitcast<i32>((2u * bitcast<u32>(x_526)));
            let x_807 : ptr<private, f32> = &(x_GLF_color[select(1, 3, (1u <= bitcast<u32>(3)))]);
            let x_811 : ptr<function, i32> = &(map[select(33, 255, (33u <= bitcast<u32>(255)))]);
            let x_812 : i32 = *(x_767);
            let x_186 : i32 = map[(x_180 + (32 * x_477))];
            let x_187 : bool = (x_186 == bitcast<i32>(0u));
            x_646_phi = x_643;
            if (x_187) {
              var x_568_1 : vec2<i32> = x_643;
              x_568_1.x = x_180;
              let x_568 : vec2<i32> = x_568_1;
              let x_815 : ptr<private, f32> = &(x_GLF_color[select(1, 3, (bitcast<u32>(1) <= bitcast<u32>(3)))]);
              var x_570_1 : vec2<i32> = x_568;
              x_570_1.y = (x_477 * bitcast<i32>(2u));
              let x_570 : vec2<i32> = x_570_1;
              x_646_phi = vec2<i32>(0, 0);
            }
            let x_646 : vec2<i32> = x_646_phi;
            let x_552 : bool = select(true, x_545, x_187);
          }

          continuing {
            x_199 = (1 + x_477);
            x_642_phi = x_643;
            x_479_phi = x_545;
            x_477_phi = x_199;
          }
        }
        let x_818 : ptr<private, i32> = &(x_751[select(0u, 1u, (bitcast<u32>(0) <= bitcast<u32>(1)))]);
        let x_820 : i32 = *(x_757);
        map[(x_642.x + (16 * x_642.y))] = 1;
        x_644_phi = x_642;
        x_529_phi = x_73;
        x_478_phi = x_479;
        let x_644 : vec2<i32> = x_644_phi;
        let x_529 : i32 = x_529_phi;
        let x_478 : bool = x_478_phi;
        let x_823 : ptr<private, i32> = &(x_751[select(0u, 1u, (0u <= bitcast<u32>(1)))]);
        let x_430 : i32 = map[((x_39 * 16) + x_34)];
        let x_431 : bool = (x_430 == bitcast<i32>(1u));
        if (x_51) {
          x_GLF_color = vec4<f32>(1.0, 1.0, 1.0, 1.0);
          let x_826 : ptr<private, f32> = &(gl_FragCoord[select(0u, 3u, (bitcast<u32>(0) <= 3u))]);
        }
        x_501_phi = false;
      }
      let x_501 : bool = x_501_phi;
      if (x_501) {
        break;
      }
      x_GLF_color = vec4<f32>(0.0, 0.0, 0.0, 1.0);
    }
  }
  return;
}

struct main_out {
  [[location(0)]]
  x_GLF_color_1 : vec4<f32>;
};

[[stage(fragment)]]
fn main([[builtin(position)]] gl_FragCoord_param : vec4<f32>) -> main_out {
  gl_FragCoord = gl_FragCoord_param;
  main_1();
  return main_out(x_GLF_color);
}
