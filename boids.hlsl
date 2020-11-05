struct Particle {
  vector<float, 2> pos;
  vector<float, 2> vel;
};
struct SimParams {
  float deltaT;
  float rule1Distance;
  float rule2Distance;
  float rule3Distance;
  float rule1Scale;
  float rule2Scale;
  float rule3Scale;
};
struct Particles {
  Particle particles[5];
};

struct vert_main_in {
  vector<float, 2> a_particleVel : TEXCOORD1;
  vector<float, 2> a_pos : TEXCOORD2;
  vector<float, 2> a_particlePos : TEXCOORD0;
};

struct vert_main_out {
  vector<float, 4> gl_Position : SV_Position;
};

struct frag_main_out {
  vector<float, 4> fragColor : SV_Target0;
};

ConstantBuffer<SimParams> params : register(b0);

RWByteAddressBuffer particlesA : register(u1);
RWByteAddressBuffer particlesB : register(u2);

struct comp_main_in {
  vector<uint, 3> gl_GlobalInvocationID : SV_DispatchThreadID;
};

vert_main_out vert_main(vert_main_in tint_in) {
  vert_main_out tint_out;
  float angle = -(  atan2(tint_in.a_particleVel.x, tint_in.a_particleVel.y));
  vector<float, 2> pos = vector<float, 2>(((tint_in.a_pos.x *   cos(angle)) - (tint_in.a_pos.y *   sin(angle))), ((tint_in.a_pos.x *   sin(angle)) + (tint_in.a_pos.y *   cos(angle))));
  tint_out.gl_Position = vector<float, 4>((pos + tint_in.a_particlePos), 0.00000000f, 1.00000000f);
  return tint_out;
}

frag_main_out frag_main() {
  frag_main_out tint_out_0;
  tint_out_0.fragColor = vector<float, 4>(1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f);
  return tint_out_0;
}

[numthreads(1, 1, 1)]
void comp_main(comp_main_in tint_in_0) {
  uint index = tint_in_0.gl_GlobalInvocationID.x;
  if ((index >= 5u)) {
    return;
  }
  vector<float, 2> vPos = asfloat(particlesA.Load2(0 + (16 * index) + 0));
  vector<float, 2> vVel = asfloat(particlesA.Load2(8 + (16 * index) + 0));
  vector<float, 2> cMass = vector<float, 2>(0.00000000f, 0.00000000f);
  vector<float, 2> cVel = vector<float, 2>(0.00000000f, 0.00000000f);
  vector<float, 2> colVel = vector<float, 2>(0.00000000f, 0.00000000f);
  int cMassCount = 0;
  int cVelCount = 0;
  vector<float, 2> pos;
  vector<float, 2> vel;
  {
    uint i = 0u;
    {
      bool tint_hlsl_is_first_1 = true;
      for(;;) {
        if (!tint_hlsl_is_first_1) {
          i = (i + 1);
        }
        tint_hlsl_is_first_1 = false;

        if (!((i < 5u))) {
          break;
        }
        if ((i == index)) {
          continue;
        }
        pos = asfloat(particlesA.Load2(0 + (16 * i) + 0)).xy;
        vel = asfloat(particlesA.Load2(8 + (16 * i) + 0)).xy;
        if ((        distance(pos, vPos) < params.rule1Distance)) {
          cMass = (cMass + pos);
          cMassCount = (cMassCount + 1);
        }
        if ((        distance(pos, vPos) < params.rule2Distance)) {
          colVel = (colVel - (pos - vPos));
        }
        if ((        distance(pos, vPos) < params.rule3Distance)) {
          cVel = (cVel + vel);
          cVelCount = (cVelCount + 1);
        }
      }
    }
  }
  if ((cMassCount > 0)) {
    cMass = ((cMass / vector<float, 2>(float(cMassCount), float(cMassCount))) - vPos);
  }
  if ((cVelCount > 0)) {
    cVel = (cVel / vector<float, 2>(float(cVelCount), float(cVelCount)));
  }
  vVel = (((vVel + (cMass * params.rule1Scale)) + (colVel * params.rule2Scale)) + (cVel * params.rule3Scale));
  vVel = (  normalize(vVel) *   clamp(  length(vVel), 0.00000000f, 0.100000001f));
  vPos = (vPos + (vVel * params.deltaT));
  if ((vPos.x < -1.00000000f)) {
    vPos.x = 1.00000000f;
  }
  if ((vPos.x > 1.00000000f)) {
    vPos.x = -1.00000000f;
  }
  if ((vPos.y < -1.00000000f)) {
    vPos.y = 1.00000000f;
  }
  if ((vPos.y > 1.00000000f)) {
    vPos.y = -1.00000000f;
  }
  particlesB.Store2(0 + (16 * index) + 0, asuint(vPos));
  particlesB.Store2(8 + (16 * index) + 0, asuint(vVel));
  return;
}

