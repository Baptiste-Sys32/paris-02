// The time machine: the DeLorean of car_delorean.inc with what its inventor bolted on. All fittings are shapes of our own, in the places where the older one has them.
#ifdef KIT_CAR
KIT_CAR(VK_TIMECAR2, "Time Machine", VK_TIMECAR, "A TIME MACHINE", 2, false, 0, 1, timecarShape,
        {2.135f, .505f, .95f}, .645f, .315f, .215f, 1.24f, -1.17f, .80f, 1390, 190, 60, 1.10f, 1.02f, .62f, .42f, 0, 2, {-.30f, .42f, -.37f}, {-.10f, 0, -1.55f}, 88000)
#else
// Two big vents, a reactor, bands of light from the roof to the bumper, and hoses and wires wherever there was room.
static void timecarKit(CarKit &k, CarModel &o, int lod, Mesh *all) {
  typedef CarBuild B;
  typedef std::vector<vec3> Way;
  const bool hi = !lod;
  const Finish steel = S(0xc2c6c9, M_METAL, .28f, 0, .85f), blk = S(0x101113, M_PLAIN, .6f), box = S(0x9a9fa3, M_METAL, .42f, 0, .55f), braid = S(0xa9adb0, M_METAL, .40f, 0, .75f), blued = S(0x59616c, M_METAL, .42f, 0, .55f),
               soot = S(0x474d56, M_METAL, .45f, 0, .50f), frost = S(0xe3ebf0, M_PLAIN, .18f), copper = S(0xb8743a, M_METAL, .30f, 0, .8f), blue = S(0x2456b8, M_METAL, .28f, 0, .55f);
  static const unsigned wire[] = {0xa8551a, 0xa98a22, 0x24468a, 0x86241f, 0x1b1d20, 0x9a9da0};
  Mesh &body = all ? *all : o.body;
  // places on the skin, `off` over it: on the right flank, seen from in front or behind, from above
  const auto at = [&](CarShape::From f, float a, float b, float off) {
    vec3 p{0, 0, 0}, n{0, 0, 1};
    k.find(f, a, b, p, n);
    return p + n * off;
  };
  const auto flank = [&](float x, float y, float off) { return at(CarShape::SIDE, x, y, off); };
  const auto deck = [&](float x, float z, float up) { return at(CarShape::TOP, x, std::max(.002f, fabsf(z)), 0) * vec3{1, 1, z < 0 ? -1.f : 1.f} + vec3{0, up, 0}; };
  // everything stands on both sides: f draws the right one, the left one is its mirror picture
  const auto both = [&](Mesh &d, const std::function<void(MB &)> &f) {
    MB m(&d);
    f(m);
    const size_t v0 = d.v.size(), i0 = d.i.size();
    f(m);
    for (size_t i = v0; i < d.v.size(); i++) d.v[i].p.z = -d.v[i].p.z, d.v[i].n.z = -d.v[i].n.z;
    for (size_t i = i0; i + 2 < d.i.size(); i += 3) std::swap(d.i[i + 1], d.i[i + 2]);
  };
  // ---- the bands: two tubes with a strip of light between them. One comes from the middle of the roof to its corner, goes down behind the door, back along the
  // shoulder and down behind the wheel; one goes round the front bumper. e: -1 and 1 are the tubes, 0 the light
  const auto rear = [&](float e) {
    const float g = e * .031f;
    Way p;
    for (float z : {.17f, .33f, .47f}) p.push_back(deck(-.800f + g, z, .030f));
    for (vec2 q : {vec2{1.035f, .034f}, {.955f, .034f}, {.870f, .036f}}) p.push_back(flank(-.800f + g, q.x, q.y));
    for (float x : {-.905f, -1.10f, -1.35f, -1.58f}) p.push_back(flank(x + g * .6f, .752f - g, .036f));
    p.push_back(flank(-1.725f + g, .700f - g * .6f, .036f)), p.push_back(flank(-1.790f + g, .600f, .040f));
    p.push_back(flank(-1.815f + g, .490f, .042f)), p.push_back(flank(-1.835f + g, .390f, .042f));
    return B::bendy(p, hi ? 2 : 1);
  };
  const auto front = [&](float e) {
    const float y = .432f + e * .031f;
    Way p;
    for (float z : {0.f, .20f, .40f, .56f, .68f}) p.push_back(at(CarShape::FRONT, z, .465f, .030f)), p.back().y = y, p.back().z = z;
    for (float x : {1.965f, 1.88f, 1.77f, 1.68f}) p.push_back(flank(x, .465f, .034f)), p.back().y = y;
    return B::bendy(p, hi ? 2 : 1);
  };
  if (lod < 2)
    for (int fr = 0; fr < 2; fr++) {
      Mesh &d = fr ? o.part[VP_BUMP_F] : o.body;
      const Way lo = fr ? front(-1) : rear(-1), up = fr ? front(1) : rear(1), mid = fr ? front(0) : rear(0);
      if (!hi) {
        both(d, [&](MB &m) { m.st = S(0x9a9fa4, M_METAL, .34f, 0, .75f), B::hose(m, mid, .040f, 3); });  // tubes, light and clamps in one: white it leapt out where the versions change
        continue;
      }
      both(d, [&](MB &m) {
        Pen b(&d);
        m.st = steel;
        B::hose(m, lo, .0195f, 7), B::hose(m, up, .0195f, 7);
        m.st = frost;
        B::hose(m, mid, .0165f, 4);
        b.m.st = m.st = blk;  // clamps that hold the three together
        for (size_t i = 2; i + 1 < mid.size(); i += 4) {
          const vec3 e = norm(mid[i + 1] - mid[i - 1]) * .012f, w = norm(up[i] - lo[i]);
          b.bar(lo[i] - w * .025f, up[i] + w * .025f, .0245f, .012f, e);
        }
        m.st = steel;  // capped ends
        for (auto *v : {&lo, &up}) m.ball(v->back(), {.021f, .021f, .021f}, 6, 4);
      });
      both(o.lit[LT_BLUE], [&](MB &m) { m.st = S(0x9fd4ff, M_GLOW, .5f, .85f), B::hose(m, mid, .0215f, 6); });
    }
  if (lod == 1)
    both(o.body, [&](MB &m) {  // of the small things the street sees the green in the window, the pipe under the sill and the wires over the wheel
      m.st = S(0x4f6a16, M_PLAIN, .30f);
      m.quad(flank(-1.24f, .845f, .012f), flank(-1.40f, .845f, .012f), flank(-1.18f, .990f, .012f), flank(-1.05f, .990f, .012f));
      m.st = steel;
      B::hose(m, {flank(.78f, .262f, .030f), flank(-.70f, .262f, .030f)}, .024f, 3);
      Way c;  // the loom over the front wheel
      for (float a : {.46f, 1.1f, 1.7f, 2.35f, 2.98f}) c.push_back(flank(k.s.axF + cosf(a) * (k.c.arch[0].r + .058f), k.c.arch[0].y + sinf(a) * (k.c.arch[0].r + .058f), .024f));
      m.st = S(0x5a4038, M_PLAIN, .5f);
      B::hose(m, c, .018f, 3);
    });
  // ---- the vents: a grey box in front, then a funnel of blued steel that opens wide and tall towards the back, with a grid of slats deep in its mouth
  const float X0 = -2.085f, X1 = -2.165f, Y0 = .915f, Y1 = 1.270f, Z0 = .185f, Z1 = .655f, wall = .014f;  // x0 at the foot of the mouth, x1 at its top
  const auto ring = [](float x0, float x1, float y0, float y1, float z0, float z1, float in, vec3 *r) {
    const float a = in / (y1 - y0);
    r[0] = {lerp(x0, x1, a), y0 + in, z0 + in}, r[1] = {lerp(x0, x1, a), y0 + in, z1 - in}, r[2] = {lerp(x1, x0, a), y1 - in, z1 - in}, r[3] = {lerp(x1, x0, a), y1 - in, z0 + in};
  };
  both(body, [&](MB &m) {
    Pen b(m.out);
    vec3 a[4], f[4], c[4], d[4], e[4];
    ring(-1.245f, -1.225f, 1.015f, 1.150f, .290f, .530f, 0, a);
    ring(-1.480f, -1.470f, .955f, 1.150f, .285f, .540f, 0, f);
    ring(X0, X1, Y0, Y1, Z0, Z1, 0, c);
    ring(X0, X1, Y0, Y1, Z0, Z1, wall, d);
    m.st = box;
    if (lod < 2) B::taper(m, a, f, false, 2);
    m.st = blued;
    B::taper(m, f, c, false, lod == 2 ? 1 : 3);
    if (lod == 2) return;
    m.st = soot;
    for (int i = 0; i < 4; i++) {  // the thickness of the sheet
      const int j = (i + 1) & 3;
      vec3 q[4] = {c[i], c[j], d[j], d[i]};
      if (cross(q[1] - q[0], q[2] - q[0]).x > 0) std::swap(q[1], q[3]);
      m.quad(q[0], q[1], q[2], q[3]);
    }
    ring(-1.80f, -1.84f, .965f, 1.190f, .262f, .572f, 0, e);
    m.st = S(0x0c0d0f, M_PLAIN, .9f);
    B::taper(m, e, d, true, 2);
    m.st = soot;
    for (int i = 0; i < (hi ? 4 : 2); i++) {  // slats, each tipped down at the back
      const float v = (i + .62f) / 4.f, x = lerp(X0, X1, v), y = lerp(Y0 + wall, Y1 - wall, v);
      if (!hi) {
        m.box({x + .01f, lerp(Y0, Y1, (i + 1) / 3.f), (Z0 + Z1) * .5f}, {.004f, .009f, (Z1 - Z0) * .5f - wall});
        continue;
      }
      vec3 g[4] = {{x + .115f, y + .046f, Z0 + wall}, {x + .115f, y + .046f, Z1 - wall}, {x + .115f, y + .054f, Z1 - wall}, {x + .115f, y + .054f, Z0 + wall}},
           h[4] = {{x - .020f, y - .034f, Z0 + wall}, {x - .020f, y - .034f, Z1 - wall}, {x - .020f, y - .026f, Z1 - wall}, {x - .020f, y - .026f, Z0 + wall}};
      B::taper(m, g, h);
    }
    if (!hi) return;
    for (float z : {lerp(Z0, Z1, 1 / 3.f), lerp(Z0, Z1, 2 / 3.f)}) {  // and two plates between them
      const float w = .004f;
      vec3 g[4] = {{X0 + .13f, Y0 + wall, z - w}, {X0 + .13f, Y0 + wall, z + w}, {X1 + .13f, Y1 - wall, z + w}, {X1 + .13f, Y1 - wall, z - w}},
           h[4] = {{X0 + .012f, Y0 + wall, z - w}, {X0 + .012f, Y0 + wall, z + w}, {X1 + .012f, Y1 - wall, z + w}, {X1 + .012f, Y1 - wall, z - w}};
      B::taper(m, g, h);
    }
    b.m.st = S(0x7d8590, M_METAL, .32f, 0, .75f);  // edges worn bright
    for (int i = 0; i < 4; i++) b.bar(c[i], c[(i + 1) & 3], .0045f, .0045f), b.bar(f[i], c[i], .0035f, .0035f);
    m.st = steel;  // rivets along the seams
    for (int i = 0; i < 4; i++)
      for (int j = 1; j < 6; j++) {
        const vec3 q = lerp(f[i], c[i], j / 6.f), to = lerp((f[0] + f[2]) * .5f, (c[0] + c[2]) * .5f, j / 6.f) - q;
        m.box(q + vec3{0, 0, to.z * .10f}, {.0045f, .0045f, .0030f});
      }
    m.st = blk;  // a strap round the box, feet on the deck
    ring(-1.335f, -1.320f, .986f, 1.158f, .278f, .543f, 0, a), ring(-1.395f, -1.380f, .972f, 1.158f, .276f, .546f, 0, d);
    B::taper(m, a, d);
    for (float x : {-1.62f, -1.86f}) m.bbox({x - .025f, .85f, .30f}, {x + .025f, .955f, .54f});
    m.st = steel;
    for (float z : {.33f, .49f})
      for (float x : {-1.27f, -1.43f}) m.cyl({x, 1.148f, z}, {x, 1.160f, z}, .010f, .008f, 6);
  });
  // ---- the reactor between them: a ribbed black motor, a white collar with fins, and the white jar that eats rubbish
  {
    MB m(&body);
    const float x = -1.56f, y = .885f;
    const int seg = hi ? 24 : 8;
    const Finish white = S(0xecebe6, M_PLAIN, .22f);
    if (lod == 2) {
      m.st = white;
      m.bbox({x - .08f, y, -.08f}, {x + .08f, y + .49f, .08f});
      return;
    }
    if (!hi) {
      m.st = S(0x17191c, M_PLAIN, .45f);
      m.cyl({x, y, 0}, {x, y + .215f, 0}, .108f, .108f, seg);
      m.st = white;
      m.cyl({x, y + .215f, 0}, {x, y + .280f, 0}, .124f, .086f, seg), m.cyl({x, y + .280f, 0}, {x, y + .498f, 0}, .082f, .080f, seg);
    } else {
      m.st = blk;
      m.bbox({x - .24f, y - .02f, -.165f}, {x + .26f, y + .055f, .165f});
      m.st = S(0x17191c, M_PLAIN, .45f);
      m.cyl({x, y + .03f, 0}, {x, y + .215f, 0}, .108f, .108f, seg);
      m.st = white;
      m.cyl({x, y + .215f, 0}, {x, y + .240f, 0}, .124f, .124f, seg);
      m.cyl({x, y + .240f, 0}, {x, y + .280f, 0}, .100f, .086f, seg);
      m.cyl({x, y + .280f, 0}, {x, y + .475f, 0}, .080f, .080f, seg);
      m.cyl({x, y + .475f, 0}, {x, y + .488f, 0}, .086f, .086f, seg);
      m.cyl({x, y + .488f, 0}, {x, y + .498f, 0}, .086f, .068f, seg);
      for (int i = 0; i < 16; i++) {
        m.X = mTrans({x, y, 0}) * mQuat(qaxis({0, 1, 0}, TAU * i / 16));
        m.st = S(0x1d2023, M_PLAIN, .40f);
        m.box({.113f, .122f, 0}, {.010f, .086f, .0065f});
        if (i % 2) continue;
        m.st = white;
        vec3 f[4] = {{.080f, .238f, -.005f}, {.080f, .238f, .005f}, {.121f, .238f, .005f}, {.121f, .238f, -.005f}}, g[4] = {{.078f, .288f, -.005f}, {.078f, .288f, .005f}, {.088f, .280f, .005f}, {.088f, .280f, -.005f}};
        B::taper(m, f, g);
      }
      m.X = mat4();
      Pen b(&body);
      for (float q : {-1.f, 1.f}) {  // smoked windows low on its sides
        b.m.st = S(0x3a4046, M_PLAIN, .06f);
        b.turn({x, y, 0}, {0, 1, 0}, {{.0815f, .298f}, {.0840f, .304f}, {.0840f, .378f}, {.0815f, .386f}}, 8, q > 0 ? 2.0f : -.75f, q > 0 ? 3.9f : 1.15f);
      }
      m.st = steel;  // a button behind, bolts, a red catch, a flange
      m.cyl({x - .080f, y + .440f, 0}, {x - .087f, y + .440f, 0}, .018f, .016f, 12);
      for (float a : {.5f, -.5f, 2.6f, -2.6f}) m.ball({x + cosf(a) * .081f, y + .410f, sinf(a) * .081f}, {.005f, .005f, .005f}, 6, 4);
      m.roundBox({x - .118f, y + .120f, 0}, {.010f, .042f, .042f}, .005f);
      m.st = S(0xb01c1c, M_PLAIN, .25f);
      m.roundBox({x, y + .215f, .132f}, {.030f, .020f, .012f}, .005f);
      m.st = blk;
      m.cyl({x - .125f, y + .120f, 0}, {x - .165f, y + .120f, 0}, .018f, .018f, 10);
    }
  }
  // ---- over the back edge of the roof: boxes full of holes, and a double barrel in the middle
  {
    MB m(&body);
    const vec3 p{-.945f, 1.120f, 0};
    for (float q : {-1.f, 1.f}) {
      const vec3 c = p + vec3{0, .020f, q * .205f};
      m.st = box;
      if (!hi) {
        m.box(c, {.060f, .026f, .135f});
        continue;
      }
      m.roundBox(c, {.060f, .026f, .135f}, .006f);
      m.st = blk;
      for (int i = 0; i < 3; i++)
        for (int j = 0; j < 7; j++) m.box(c + vec3{-.038f + i * .038f, .0262f, -.108f + j * .036f}, {.0070f, .0006f, .0070f});
    }
    if (!hi) return;
    m.st = S(0x7f8488, M_METAL, .4f, 0, .6f);
    m.roundBox(p + vec3{.005f, .044f, 0}, {.085f, .034f, .058f}, .010f);
    for (float z : {-.026f, .026f}) {
      m.st = steel;
      m.cyl(p + vec3{-.070f, .072f, z}, p + vec3{.095f, .072f, z}, .023f, .023f, 12);
      m.st = copper;
      m.cyl(p + vec3{.0955f, .072f, z}, p + vec3{.0965f, .072f, z}, .016f, .016f, 10);
      m.cyl(p + vec3{-.0705f, .072f, z}, p + vec3{-.0715f, .072f, z}, .016f, .016f, 10);
    }
  }
  // ---- the works in the bay behind the roof
  {
    MB m(&body);
    int side = 0;
    both(body, [&](MB &m) {
      m.st = braid;  // thick braided hoses from the roof to the outside of the vents
      B::hose(m, B::bendy({{-.93f, 1.140f, .34f}, {-1.02f, 1.172f, .43f}, {-1.17f, 1.140f, .565f}, {-1.34f, 1.095f, .590f}, {-1.49f, 1.070f, .548f}}, 3), .0165f, 6);
      B::hose(m, B::bendy({{-.95f, 1.130f, .16f}, {-1.06f, 1.145f, .22f}, {-1.16f, 1.115f, .31f}, {-1.235f, 1.095f, .37f}}, 3), .0150f, 6);
      m.st = blue;
      m.cyl({-1.47f, 1.073f, .554f}, {-1.435f, 1.080f, .568f}, .023f, .023f, 8), m.cyl({-1.22f, 1.097f, .365f}, {-1.185f, 1.107f, .333f}, .022f, .022f, 8);
      m.st = S(0xa82420, M_METAL, .3f, 0, .5f);
      m.cyl({-1.435f, 1.080f, .568f}, {-1.415f, 1.083f, .576f}, .021f, .021f, 8);
      m.st = steel;  // ribbed bends from the reactor to the boxes
      B::hose(m, B::bendy({{-1.46f, 1.030f, .070f}, {-1.37f, 1.065f, .105f}, {-1.32f, 1.090f, .170f}, {-1.30f, 1.080f, .235f}, {-1.31f, 1.070f, .295f}}, 6), .034f, 7, .0045f);
      B::hose(m, B::bendy({{-1.24f, 1.010f, .06f}, {-1.20f, 1.080f, .10f}, {-1.14f, 1.098f, .17f}, {-1.10f, 1.075f, .25f}}, 6), .028f, 7, .004f);
      m.st = S(0x8e2b22, M_PLAIN, .35f);
      m.cyl({-1.07f, 1.090f, .47f}, {-1.26f, 1.040f, .50f}, .034f, .034f, 12);
      m.st = steel;
      m.cyl({-1.065f, 1.0915f, .469f}, {-1.05f, 1.096f, .467f}, .036f, .030f, 12);
      Rng r(side++ ? 71 : 29);  // wires in bundles, each its own way
      for (int i = 0; i < 6; i++) {
        m.st = S(wire[i % 6], M_PLAIN, .5f);
        const float z0 = .08f + r.f() * .30f, z1 = .10f + r.f() * .38f, h = .030f + r.f() * .050f;
        B::hose(m, B::bendy({{-.93f, 1.135f, z0}, deck(-1.13f, z0, h), deck(-1.38f, lerp(z0, z1, .6f), h * .9f), deck(-1.70f, z1, -.02f)}, 3), .0062f, 3);
      }
    });
    {
      m.st = blk;  // the bar across, blue at both ends, and coils of copper
      m.cyl({-1.135f, 1.118f, -.20f}, {-1.135f, 1.118f, .20f}, .020f, .020f, 10);
      m.st = blue;
      for (float q : {-1.f, 1.f}) m.cyl({-1.135f, 1.118f, q * .125f}, {-1.135f, 1.118f, q * .205f}, .026f, .026f, 8);
      for (float z : {-.075f, .085f}) {
        Way c;
        for (int i = 0; i <= 40; i++) {
          const float t = i / 40.f, a = t * TAU * 6;
          c.push_back(deck(lerp(-1.03f, -1.30f, t), z, .046f) + vec3{sinf(a) * .010f, cosf(a) * .030f, sinf(a) * .030f});
        }
        m.st = S(0xb85f1a, M_PLAIN, .35f);
        B::hose(m, c, .0080f, 3);
      }
    }
  }
  if (!hi) return;
  both(o.body, [&](MB &m) {  // in the window behind the door: three green cylinders, a grey box, wires
    for (int i = 0; i < 3; i++) {
      const vec3 a = flank(-1.02f - i * .070f, .995f - i * .032f, .006f), b = flank(-1.24f - i * .080f, .850f, .010f), e = norm(b - a);
      m.st = S(0x4f6a16, M_PLAIN, .30f);
      m.cyl(a + e * .03f, b - e * .03f, .025f, .025f, 8, false), m.cyl(a, a + e * .03f, .010f, .025f, 8, false), m.cyl(b - e * .03f, b, .025f, .010f, 8, false);
      m.st = blk;
      m.cyl(b, b + e * .025f, .009f, .009f, 6);
    }
    const vec3 g = flank(-1.50f, .855f, .010f);
    m.st = S(0x8c9093, M_PLAIN, .45f);
    m.roundBox(g, {.055f, .024f, .018f}, .006f);
    for (int i = 0; i < 4; i++) {
      m.st = S(wire[i], M_PLAIN, .5f);
      B::hose(m, B::bendy({flank(-.935f, .97f - i * .022f, .010f), flank(-.985f, .945f - i * .020f, .026f), flank(-1.07f, .885f - i * .008f, .024f), flank(-1.21f, .838f, .014f)}, 3), .0060f, 3);
    }
  });
  both(o.part[VP_BUMP_F], [&](MB &m) {  // where the front band ends: a blue junction box with two grey lids
    const vec3 a = flank(1.80f, .372f, .026f), b = flank(1.64f, .372f, .026f), e = norm(a - b);
    m.X = mTrans((a + b) * .5f) * mQuat(qbasis(e, {0, 1, 0}));
    m.st = S(0x1f3f86, M_PLAIN, .30f);
    m.roundBox({0, 0, 0}, {.095f, .042f, .030f}, .008f);
    for (float x : {-.045f, .045f}) {
      m.st = S(0xa9adb0, M_METAL, .4f, 0, .5f);
      m.roundBox({x, 0, .031f}, {.034f, .029f, .006f}, .003f);
      m.st = blk;
      for (int c = 0; c < 4; c++) m.box({x + (c & 1 ? .027f : -.027f), c & 2 ? .022f : -.022f, .0380f}, {.004f, .004f, .0012f});
    }
    m.X = mat4();
  });
  both(o.body, [&](MB &m) {  // from there a thick loom over the front wheel and down behind it, and the pipe under the sill
    const float R = k.c.arch[0].r + .058f, cy = k.c.arch[0].y;
    Way c = {flank(k.s.axF + R + .10f, .44f, .030f)};
    for (int j = 0; j <= 7; j++) {
      const float a = lerp(.46f, PI - .16f, j / 7.f);
      c.push_back(flank(k.s.axF + cosf(a) * R, cy + sinf(a) * R, .024f));
    }
    c.push_back(flank(.80f, .30f, .030f));
    c = B::bendy(c, 3);
    m.st = S(0x1c1e21, M_PLAIN, .55f);
    B::hose(m, c, .0125f, 5);
    for (int i = 0; i < 3; i++) {  // coloured strands wound round it
      m.st = S(wire[i], M_PLAIN, .45f);
      Way q;
      for (size_t j = 0; j < c.size(); j++) {
        const vec3 d = norm(c[std::min(j + 1, c.size() - 1)] - c[j ? j - 1 : 0]), u = norm(cross(d, {0, 0, 1})), w = cross(u, d);
        const float a = j * .56f + i * TAU / 3;
        q.push_back(c[j] + u * (cosf(a) * .0135f) + w * (sinf(a) * .0135f));
      }
      B::hose(m, q, .0062f, 3);
    }
    m.st = S(0xd8dadb, M_PLAIN, .4f);  // ties
    for (size_t j = 4; j + 1 < c.size(); j += 5) {
      const vec3 d = norm(c[j + 1] - c[j - 1]) * .005f;
      m.cyl(c[j] - d, c[j] + d, .0215f, .0215f, 6);
    }
    Way r;
    for (float x : {.78f, .3f, -.25f, -.70f}) r.push_back(flank(x, .262f, .030f));
    m.st = steel;
    B::hose(m, r, .024f, 8);
    m.st = blk;
    for (float x : {.70f, .35f, 0.f, -.35f, -.64f}) m.cyl(flank(x + .012f, .262f, .030f), flank(x - .012f, .262f, .030f), .030f, .030f, 8);
  });
  both(o.part[VP_BUMP_R], [&](MB &m) {  // a few strands along the rear bumper, from one tail pipe to the other
    for (int i = 0; i < 4; i++) {
      m.st = S(wire[i], M_PLAIN, .5f);
      Way q;
      for (int j = 0; j <= 5; j++) q.push_back(at(CarShape::BACK, std::max(.002f, j * .080f), .425f - .010f * (j & 1) - i * .009f, .012f));
      B::hose(m, B::bendy(q, 2), .0056f, 3);
    }
  });
  deloreanInside(k, o, false);
  deloreanPipes(o);
  {  // inside: three rows of figures on the dashboard, a bench of dials before the other seat, and between the seats the thing that makes it possible
    MB m(&o.body);
    const vec3 c{.405f, .858f, 0};
    m.st = S(0x55595c, M_METAL, .5f, 0, .4f);
    m.roundBox(c, {.036f, .056f, .128f}, .008f);
    for (int i = 0; i < 3; i++) {
      m.st = S(0x0b0c0d, M_PLAIN, .4f);
      m.box(c + vec3{-.0362f, .034f - i * .034f, 0}, {.0008f, .0135f, .118f});
      m.st = S(i == 0 ? 0xff3a1e : i == 1 ? 0x40f060 : 0xffb020, M_PLAIN, .3f, .6f);
      for (int j = 0; j < 9; j++) m.box(c + vec3{-.0372f, .034f - i * .034f, -.100f + j * .025f}, {.0006f, .0085f, j % 3 == 2 ? .004f : .0075f});
    }
    const mat4 K = mTrans({.395f, .838f, .385f}) * mQuat(qaxis({0, 0, 1}, -.20f));
    m.X = K;
    m.st = S(0x6a6e72, M_METAL, .45f, 0, .5f);
    m.roundBox({0, 0, 0}, {.040f, .045f, .205f}, .008f);
    for (int i = 0; i < 4; i++) {  // round dials with a needle each, a switch and a lamp under them
      const float z = -.150f + i * .100f, a = .7f + i * 1.1f;
      m.st = steel;
      m.cyl({-.038f, .010f, z}, {-.046f, .010f, z}, .034f, .032f, 16);
      m.st = S(i & 1 ? 0x15181a : 0xe8e6da, M_PLAIN, .3f, i & 1 ? 0 : .12f);
      m.cyl({-.046f, .010f, z}, {-.0468f, .010f, z}, .028f, .028f, 14);
      m.st = S(0xd02a1a, M_PLAIN, .4f, .15f);
      m.X = K * mTrans({-.0474f, .010f, z}) * mQuat(qaxis({1, 0, 0}, a));
      m.box({0, .010f, 0}, {.0005f, .013f, .0013f});
      m.X = K;
      m.st = blk;
      m.cyl({-.038f, -.031f, z - .014f}, {-.056f, -.027f, z - .014f}, .0035f, .0045f, 6);
      m.st = S(i & 1 ? 0x40f060 : 0xffb020, M_PLAIN, .3f, .7f);
      m.ball({-.041f, -.031f, z + .016f}, {.005f, .005f, .005f}, 6, 4);
    }
    m.X = mat4();
    m.st = S(0x3a3d40, M_METAL, .5f, 0, .4f);
    m.roundBox({-.850f, .705f, 0}, {.030f, .150f, .110f}, .010f);
    m.st = S(0x0c0d0e, M_PLAIN, .3f);
    m.roundBox({-.822f, .715f, 0}, {.006f, .118f, .086f}, .004f);
    m.st = S(0xfff0c8, M_PLAIN, .3f, .9f);
    for (float a : {-PI / 2, PI / 4, PI * 3 / 4}) {  // three tubes that meet in the middle
      const vec3 e{0, sinf(a), cosf(a)};
      m.st = S(0xfff0c8, M_PLAIN, .3f, .9f);
      m.cyl(vec3{-.813f, .715f, 0} + e * .012f, vec3{-.813f, .715f, 0} + e * .074f, .0075f, .0075f, 8);
      m.st = copper;
      m.cyl(vec3{-.813f, .715f, 0} + e * .074f, vec3{-.813f, .715f, 0} + e * .096f, .012f, .010f, 8);
    }
  }
}
static CarShape timecarShape() {
  CarShape c = deloreanBody(true);
  c.more = timecarKit;
  return c;
}
#endif
