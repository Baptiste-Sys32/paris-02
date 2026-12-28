// BYD Dolphin of 2023, the small electric car, beside the older shape of the game (VK_DOLPHIN), whose driving, sound and places it has. How such a file is made up: see cars_table.inc.
#ifdef KIT_CAR
KIT_CAR(VK_DOLPHINN, "BYD Dolphin (new)", VK_DOLPHIN, "A DOLPHIN", 5, true, 0, .5f, dolphinShape,
        {2.145f, .67f, .885f}, .87f, .318f, .205f, 1.315f, -1.385f, .765f, 1660, 150, 44.5f, 1.00f, .98f, .62f, .48f, 1, 5, {.10f, .60f, -.37f}, {.20f, 0, -1.55f}, 29000)
#else
// Length, width, height, axles and tyres from the maker's list; the rest off four photos whose cameras were solved together. Mm: from the nose, as measured.
// What the kit has no words for: the spoiler that carries the roof on over the rear window, the fin on the roof, and the front of the inside
static void dolphinInside(CarKit &k, CarModel &o, int lod, Mesh *) {
  if (lod < 2) {
    Pen r(&o.body);
    r.hy = .5f;
    const float X = k.s.half.x;
    const Finish grey = S(0x666a72, M_METAL, .34f, 0, .35f);
    auto edge = [&](float t, float u) {  // t: -1 to 1 across, u: 0 on the roof, 1 at its rear edge
      const float a = fabsf(t);
      const vec3 f{X - 3.545f + a * a * .040f, 1.4815f - .062f * powf(a, 3.4f), t * .596f}, e{X - 3.795f + a * a * .070f, 1.4560f - .036f * powf(a, 3.4f), t * .570f};
      return lerp(f, e, u) + vec3{0, .008f * sinf(u * PI), 0};
    };
    const int n = lod ? 4 : 10;
    r.m.st = grey;
    r.grid(lin(-1, 1, n), lod ? std::vector<float>{0, 1} : std::vector<float>{0, .5f, 1}, [&](float t, float u) { return edge(t, u); });
    r.grid(lin(-1, 1, n), {0, 1}, [&](float t, float u) { return edge(t, 1) - vec3{-.010f * u, .022f * u, 0}; });
    r.m.st = S(0x101113, M_PLAIN, .40f);
    r.grid(lin(-1, 1, n), {0, 1}, [&](float t, float u) { return lerp(edge(t, 1) + vec3{.010f, -.022f, 0}, edge(t, .25f) - vec3{0, .050f, 0}, u); });
    if (!lod) {
      r.m.st = grey;
      for (float s : {-1.f, 1.f}) r.m.quad(edge(s, 0), edge(s, 1), edge(s, 1) + vec3{.010f, -.022f, 0}, edge(s, .25f) - vec3{0, .050f, 0});
      r.m.st = S(0x7a1418, M_PLAIN, .15f);
      r.m.box({X - 3.7925f, 1.4430f, 0}, {.006f, .007f, .140f});  // the third brake lamp
      r.m.st = grey;
      const vec3 a{X - 3.264f, 1.512f, 0}, b{X - 3.451f, 1.492f, 0}, top{X - 3.396f, 1.565f, 0}, top2{X - 3.420f, 1.562f, 0};
      for (float s : {-1.f, 1.f}) {
        const vec3 w{0, 0, s * .026f};
        r.m.quad(a, b + w, top2, top), r.m.quad(a, a - vec3{.09f, 0, 0} + w * 1.4f, b + w, top2);
      }
    }
  }
  if (lod) return;
  const auto &C = k.c.cabin;
  Pen p(&o.body);
  p.hy = .5f;
  auto wide = [&](float x, float y) {
    vec3 a, n;
    return k.find(CarShape::SIDE, x, y, a, n) ? a.z - .055f : .6f;
  };
  auto at = [&](float z, float v, float up) {  // a place on the front of the dashboard, `up` before it
    auto on = [&](float w) {
      const vec2 q = CarKit::curve(C.dash, w);
      const float a = z / wide(q.x, std::max(.45f, q.y));
      return vec3{q.x + .05f * a * a, q.y, z};
    };
    const vec3 a = on(v), d = on(v + .1f) - a, n = norm(vec3{d.y, -d.x, 0});
    return a + (n.x < 0 ? n : -n) * up;
  };
  auto patch = [&](float z0, float z1, float v0, float v1, float up, Finish f, int n = 8) {
    p.m.st = f;
    p.grid(lin(z0, z1, n), {v0, v1}, [&](float z, float v) { return at(z, v, up); });
  };
  const float b = C.brow, z1 = wide(.64f, .82f) - .02f;
  const Finish gloss = S(0x0a0b0c, M_PLAIN, .12f), silver = S(0x9da1a4, M_METAL, .35f, 0, .6f), dark = S(0x0d0e10, M_PLAIN, .8f), black = S(0x17181a, M_PLAIN, .7f), white = S(0xc8ccd0, M_PLAIN, .3f, .05f), blue = S(0x3a6fd0, M_PLAIN, .3f, .35f);
  // the instruments: a small upright screen on the column, seen through the steering wheel
  {
    const float x = .640f, y = 1.030f, z = C.helm.z;
    p.m.st = black;
    p.m.roundBox({x + .020f, y, z}, {.018f, .040f, .070f}, .012f);
    p.m.st = gloss;
    p.m.box({x + .001f, y, z}, {.001f, .032f, .060f});
    p.m.st = S(0x9fb4c8, M_PLAIN, .3f, .25f);
    p.m.box({x - .0005f, y + .006f, z}, {.0006f, .010f, .012f});
    p.m.st = blue;
    p.m.box({x - .0005f, y - .016f, z}, {.0006f, .002f, .040f});
  }
  // the front is one long wave: a pale band across it, round vents at both ends like the eyes of a fish, two flat ones below the big screen
  patch(-z1, z1, b + 1.35f, b + 1.62f, .008f, silver, 8);
  patch(-.170f, .170f, b + 1.02f, b + 1.30f, .008f, dark, 3);
  for (float z : {-.085f, .085f})
    for (int i = 0; i < 2; i++) patch(z - .070f, z + .070f, b + 1.10f + i * .10f, b + 1.13f + i * .10f, .012f, S(0x4a4e52, M_PLAIN, .4f), 1);
  for (float z : {-z1 + .075f, z1 - .075f}) {
    const vec3 a = at(z, b + 1.05f, .002f), d = norm(at(z, b + 1.05f, 1) - at(z, b + 1.05f, 0));
    p.m.st = silver;
    p.m.cyl(a, a + d * .016f, .060f, .056f, 12);
    p.m.st = dark;
    p.m.cyl(a + d * .010f, a + d * .0175f, .047f, .047f, 12);
    p.m.st = silver;
    p.m.box(a + d * .019f, {.002f, .004f, .044f});
  }
  // the row of round knobs under the vents
  p.m.st = gloss;
  p.m.roundBox(at(0, b + 1.92f, .022f), {.020f, .015f, .130f}, .010f);
  p.m.st = silver;
  for (int i = 0; i < 5; i++) {
    const vec3 a = at(-.096f + i * .048f, b + 1.92f, .040f);
    p.m.cyl(a, a + vec3{-.012f, .002f, 0}, .013f, .012f, 9);
  }
  // the console: an open tray under the dashboard, two cups, the short lever on a sloping block with keys behind it, the lid that is the arm rest
  const float y = C.floor + .275f, x0 = -.02f, x1 = C.helm.x + .02f, x2 = C.dash.back().x - .02f;
  p.m.st = black;
  p.m.bbox({x0 - .28f, C.floor, -.110f}, {x1, y, .110f});
  p.m.bbox({x1, C.floor, -.110f}, {x2 + .12f, y - .055f, .110f});
  for (float s : {-1.f, 1.f}) {
    p.m.st = black;
    p.m.box({(x1 + x2) * .5f, y - .035f, s * .104f}, {(x2 - x1) * .5f + .02f, .028f, .006f});
    p.m.st = silver;
    p.m.box({(x0 + x1) * .5f + .08f, y + .001f, s * .107f}, {(x1 - x0) * .5f - .08f, .002f, .0025f});
  }
  p.m.st = dark;
  p.m.quad({x1, y - .053f, .096f}, {x2, y - .053f, .096f}, {x2, y - .053f, -.096f}, {x1, y - .053f, -.096f});
  for (float z : {-.047f, .047f}) {
    p.m.st = silver;
    p.m.cyl({x1 - .055f, y - .004f, z}, {x1 - .055f, y + .0035f, z}, .042f, .041f, 9);
    p.m.st = dark;
    p.m.cyl({x1 - .055f, y, z}, {x1 - .055f, y + .0045f, z}, .037f, .037f, 9);
  }
  p.m.st = gloss;
  p.m.box({x0 + .205f, y + .001f, .062f}, {.115f, .002f, .030f});  // the slot beside the lever, for the telephone
  p.m.st = S(0x202225, M_PLAIN, .5f);
  p.m.roundBox({x0 + .205f, y + .012f, -.030f}, {.120f, .016f, .056f}, .008f);
  p.m.st = gloss;
  p.m.box({x0 + .235f, y + .029f, -.030f}, {.058f, .0012f, .018f});
  p.m.st = black;
  p.m.cyl({x0 + .275f, y + .02f, -.030f}, {x0 + .270f, y + .075f, -.030f}, .015f, .018f, 10);
  p.m.ball({x0 + .270f, y + .082f, -.030f}, {.024f, .022f, .023f}, 8, 4);
  p.m.st = white;
  for (int i = 0; i < 2; i++) p.m.box({x0 + .125f + i * .030f, y + .0288f, -.030f}, {.004f, .0006f, .010f});
  p.m.st = S(0x1a1b1d, M_PLAIN, .6f);
  p.m.roundBox({x0 - .10f, y + .035f, 0}, {.175f, .040f, .108f}, .030f);
  // the floor before the wheel houses, up to the wall behind the pedals
  p.m.st = C.carpet;
  for (float s : {-1.f, 1.f}) p.m.bbox({k.s.axF - k.c.arch[0].r - .06f, C.floor - .025f, s > 0 ? .44f : -.66f}, {C.firewall, C.floor - .004f, s > 0 ? .66f : -.44f});
}
static CarShape dolphinShape() {
  typedef CarShape C;
  CarShape c;
  const C::Mm q{4290};
  // 9 lines along the car: underside, lip, four up the door, the shoulder, over it, and the edge of glass and bonnet
  auto rib = [&](float x, float z, C::Line p) { c.rib.push_back({{q.x(x), z * .001f}, p}); };
  c.plan = q.line({{0, 0}, {15, 250}, {60, 440}, {135, 600}, {210, 680}, {300, 745}, {390, 790}, {470, 826}, {560, 860}, {660, 878}, {830, 885}, {1330, 883}, {2400, 885}, {3300, 885}, {3530, 886}, {3700, 888}, {3805, 888}, {3862, 877}, {3900, 868}, {3990, 838}, {4080, 790}, {4150, 725}, {4205, 640}, {4245, 500}, {4270, 330}, {4285, 150}, {4290, 0}});
  rib(0, 0, {{0.195f, 0.065f}, {0.231f, 0.046f}, {0.285f, 0.048f}, {0.430f, 0.062f}, {0.562f, 0.022f}, {0.629f, 0.004f}, {0.712f, 0.160f}, {0.780f, 0.172f}, {0.862f, 0.196f}});
  rib(15, 250, {{0.195f, 0.056f}, {0.231f, 0.040f}, {0.285f, 0.042f}, {0.430f, 0.055f}, {0.562f, 0.017f}, {0.629f, 0}, {0.712f, 0.145f}, {0.783f, 0.160f}, {0.864f, 0.186f}});
  rib(60, 441, {{0.194f, 0.056f}, {0.228f, 0.048f}, {0.288f, 0.041f}, {0.430f, 0.041f}, {0.565f, 0.022f}, {0.632f, 0.009f}, {0.713f, 0.111f}, {0.797f, 0.131f}, {0.871f, 0.135f}});
  rib(135, 600, {{0.189f, 0.057f}, {0.216f, 0.039f}, {0.286f, 0.025f}, {0.433f, 0.022f}, {0.566f, 0.023f}, {0.640f, 0.024f}, {0.745f, 0.119f}, {0.815f, 0.109f}, {0.878f, 0.126f}});
  rib(210, 680, {{0.187f, 0.058f}, {0.208f, 0.029f}, {0.285f, 0.011f}, {0.438f, 0.010f}, {0.567f, 0.037f}, {0.645f, 0.034f}, {0.764f, 0.092f}, {0.829f, 0.098f}, {0.883f, 0.131f}});
  rib(299, 745, {{0.185f, 0.059f}, {0.203f, 0.022f}, {0.283f, 0.006f}, {0.440f, 0.004f}, {0.570f, 0.045f}, {0.652f, 0.038f}, {0.792f, 0.072f}, {0.843f, 0.091f}, {0.884f, 0.128f}});
  rib(389, 790, {{0.185f, 0.063f}, {0.200f, 0.016f}, {0.281f, 0.003f}, {0.440f, 0.005f}, {0.572f, 0.026f}, {0.668f, 0.026f}, {0.824f, 0.061f}, {0.858f, 0.087f}, {0.883f, 0.117f}});
  rib(470, 826, {{0.185f, 0.071f}, {0.199f, 0.014f}, {0.280f, 0.002f}, {0.440f, 0.006f}, {0.575f, 0.014f}, {0.682f, 0.015f}, {0.836f, 0.050f}, {0.864f, 0.077f}, {0.885f, 0.107f}});
  rib(560, 860, {{0.183f, 0.082f}, {0.200f, 0.017f}, {0.280f, 0.003f}, {0.440f, 0.006f}, {0.592f, 0.009f}, {0.697f, 0.006f}, {0.836f, 0.030f}, {0.866f, 0.049f}, {0.900f, 0.096f}});
  rib(661, 878, {{0.179f, 0.096f}, {0.201f, 0.022f}, {0.281f, 0.004f}, {0.440f, 0.005f}, {0.606f, 0.006f}, {0.708f, 0.003f}, {0.835f, 0.017f}, {0.872f, 0.044f}, {0.915f, 0.088f}});
  rib(830, 885, {{0.175f, 0.110f}, {0.205f, 0.028f}, {0.282f, 0.006f}, {0.440f, 0.004f}, {0.620f, 0.002f}, {0.720f, 0.002f}, {0.835f, 0.010f}, {0.893f, 0.050f}, {0.935f, 0.080f}});
  rib(1012, 887, {{0.175f, 0.110f}, {0.213f, 0.025f}, {0.282f, 0.009f}, {0.440f, 0.004f}, {0.629f, 0.003f}, {0.743f, 0.001f}, {0.843f, 0.006f}, {0.912f, 0.043f}, {0.960f, 0.077f}});
  rib(1200, 884, {{0.175f, 0.110f}, {0.224f, 0.020f}, {0.283f, 0.011f}, {0.440f, 0.005f}, {0.636f, 0.005f}, {0.770f, 0}, {0.860f, 0.004f}, {0.929f, 0.035f}, {0.974f, 0.065f}});
  rib(1332, 883, {{0.175f, 0.110f}, {0.227f, 0.020f}, {0.283f, 0.012f}, {0.440f, 0.006f}, {0.640f, 0.006f}, {0.780f, 0}, {0.870f, 0.003f}, {0.940f, 0.032f}, {0.984f, 0.060f}});
  rib(1559, 883, {{0.175f, 0.110f}, {0.232f, 0.020f}, {0.287f, 0.012f}, {0.443f, 0.007f}, {0.645f, 0.006f}, {0.787f, 0}, {0.881f, 0.002f}, {0.956f, 0.031f}, {1.018f, 0.068f}});
  rib(1999, 884, {{0.175f, 0.110f}, {0.238f, 0.020f}, {0.304f, 0.012f}, {0.458f, 0.008f}, {0.652f, 0.006f}, {0.794f, 0}, {0.900f, 0.000f}, {0.985f, 0.030f}, {1.055f, 0.076f}});
  rib(2410, 885, {{0.175f, 0.110f}, {0.243f, 0.020f}, {0.320f, 0.012f}, {0.470f, 0.008f}, {0.660f, 0.005f}, {0.800f, 0}, {0.916f, 0}, {1.010f, 0.032f}, {1.085f, 0.086f}});
  rib(2950, 885, {{0.177f, 0.110f}, {0.251f, 0.020f}, {0.335f, 0.011f}, {0.477f, 0.005f}, {0.695f, 0.003f}, {0.811f, 0}, {0.945f, 0}, {1.035f, 0.036f}, {1.117f, 0.100f}});
  rib(3250, 885, {{0.181f, 0.110f}, {0.258f, 0.023f}, {0.346f, 0.008f}, {0.483f, 0.003f}, {0.700f, 0.001f}, {0.811f, 0}, {0.950f, 0.001f}, {1.043f, 0.052f}, {1.130f, 0.109f}});
  rib(3456, 886, {{0.184f, 0.110f}, {0.263f, 0.024f}, {0.356f, 0.005f}, {0.489f, 0}, {0.700f, 0}, {0.804f, 0}, {0.950f, 0.010f}, {1.045f, 0.062f}, {1.138f, 0.120f}});
  rib(3700, 888, {{0.197f, 0.092f}, {0.271f, 0.022f}, {0.368f, 0.003f}, {0.490f, 0.001f}, {0.694f, 0}, {0.760f, 0}, {0.941f, 0.030f}, {1.032f, 0.065f}, {1.146f, 0.176f}});
  rib(3805, 888, {{0.210f, 0.074f}, {0.275f, 0.019f}, {0.373f, 0.002f}, {0.490f, 0.001f}, {0.690f, 0}, {0.742f, 0}, {0.941f, 0.044f}, {1.033f, 0.075f}, {1.147f, 0.196f}});
  rib(3861, 877, {{0.216f, 0.066f}, {0.277f, 0.018f}, {0.375f, 0.002f}, {0.490f, 0.002f}, {0.689f, 0.002f}, {0.743f, 0.007f}, {0.944f, 0.055f}, {1.038f, 0.093f}, {1.148f, 0.206f}});
  rib(3900, 868, {{0.221f, 0.062f}, {0.279f, 0.017f}, {0.377f, 0.002f}, {0.490f, 0.002f}, {0.688f, 0.005f}, {0.744f, 0.017f}, {0.945f, 0.063f}, {1.042f, 0.106f}, {1.148f, 0.213f}});
  rib(3991, 838, {{0.228f, 0.063f}, {0.284f, 0.016f}, {0.380f, 0.002f}, {0.491f, 0.002f}, {0.688f, 0.016f}, {0.745f, 0.042f}, {0.934f, 0.080f}, {1.049f, 0.122f}, {1.148f, 0.236f}});
  rib(4080, 790, {{0.235f, 0.080f}, {0.293f, 0.028f}, {0.383f, 0.004f}, {0.494f, 0.002f}, {0.690f, 0.032f}, {0.743f, 0.073f}, {0.932f, 0.099f}, {1.055f, 0.133f}, {1.148f, 0.267f}});
  rib(4150, 725, {{0.240f, 0.090f}, {0.300f, 0.040f}, {0.385f, 0.006f}, {0.496f, 0.002f}, {0.690f, 0.037f}, {0.741f, 0.090f}, {0.941f, 0.115f}, {1.058f, 0.144f}, {1.148f, 0.299f}});
  rib(4205, 640, {{0.244f, 0.090f}, {0.304f, 0.040f}, {0.385f, 0.007f}, {0.497f, 0.002f}, {0.690f, 0.040f}, {0.740f, 0.102f}, {0.951f, 0.123f}, {1.061f, 0.156f}, {1.148f, 0.330f}});
  rib(4245, 499, {{0.250f, 0.089f}, {0.309f, 0.039f}, {0.385f, 0.007f}, {0.498f, 0.003f}, {0.690f, 0.029f}, {0.740f, 0.103f}, {0.969f, 0.129f}, {1.065f, 0.171f}, {1.148f, 0.362f}});
  rib(4270, 330, {{0.256f, 0.083f}, {0.314f, 0.037f}, {0.385f, 0.008f}, {0.499f, 0.004f}, {0.690f, 0.016f}, {0.740f, 0.080f}, {0.978f, 0.131f}, {1.067f, 0.179f}, {1.148f, 0.375f}});
  rib(4290, 0, {{0.262f, 0.050f}, {0.318f, 0.025f}, {0.385f, 0.008f}, {0.500f, 0.006f}, {0.692f, 0.028f}, {0.740f, 0.078f}, {0.985f, 0.132f}, {1.070f, 0.185f}, {1.148f, 0.387f}});
  c.arch[0] = {.383f, .318f, .004f, .05f};
  c.arch[1] = {.383f, .318f, .004f, .05f};
  auto post = [&](float x0, float h0, float z0, float x1, float h1, float z1, float bow, bool free) { c.post.push_back({{q.x(x0), h0 * .001f, z0 * .001f}, {q.x(x1), h1 * .001f, z1 * .001f}, bow, free}); };
  post(985, 1048, 0, 1820, 1480, 0, .4f, true);
  post(1036, 1040, 540, 1860, 1460, 400, .4f, true);
  post(1012, 960, 810, 1900, 1436, 585, .3f, false);
  post(1560, 1018, 815, 2080, 1476, 582, .8f, false);
  post(2000, 1055, 808, 2280, 1502, 580, 1, false);
  post(2410, 1085, 799, 2510, 1514, 580, 1, false);
  post(2950, 1117, 785, 2950, 1505, 580, 1, false);
  post(3456, 1138, 766, 3320, 1466, 588, .8f, false);
  post(3862, 1148, 652, 3602, 1398, 600, .3f, false);
  post(3892, 1148, 400, 3640, 1438, 360, .3f, false);
  post(3903, 1148, 0, 3655, 1452, 0, .3f, false);
  c.side0 = 2, c.side1 = 8;
  c.bend = {{0, 0}, {.25f, .010f}, {.5f, .017f}, {.75f, .013f}, {1, 0}};
  c.crest = q.line({{1820, 1480}, {2000, 1513}, {2200, 1539}, {2450, 1555}, {2700, 1560}, {2950, 1554}, {3250, 1528}, {3480, 1490}, {3655, 1452}});
  c.round = 4;
  c.bonnet = q.line({{196, 862}, {230, 878}, {300, 900}, {420, 930}, {600, 970}, {800, 1012}, {985, 1048}});
  c.corner = q.x(483);
  c.bonnetRound = 3.8f;
  c.cowl = {{0, q.x(985)}, {.35f, q.x(1012)}, {.54f, q.x(1034)}, {.70f, q.x(1034)}, {.810f, q.x(1012)}};

  // ---- finishes ----
  const Finish paint = S(0xffffff, M_CARPAINT, .32f), black = S(0x0a0b0c, M_PLAIN, .9f), band = S(0x0b0c0e, M_PLAIN, .10f), satin = S(0x1b1c1f, M_PLAIN, .50f), gloss = S(0x0c0d0f, M_PLAIN, .12f), clear = S(0x9aa3a8, M_PANE, .05f, 0, .06f), shade = S(0x1a2022, M_PANE, .06f, 0, .62f),
               grey = S(0x666a72, M_METAL, .34f, 0, .35f), trim = S(0x2a2c2f, M_PLAIN, .60f), silver = S(0xb4b8bc, M_METAL, .30f, 0, .7f);
  const int TUB = CarKit::TUB, UPPER = CarKit::UPPER;
  auto cut = [&](C::What w, C::From f, C::Outline p, float a = 0, Finish top = {}, int far = 1, int sheets = 255) { c.cut.push_back({w, f, p, a, top, {}, {}, far, 0, sheets}); };
  auto coarse = [&](C::From f, C::Outline p, Finish top, int sheets) { c.cut.push_back({C::LAYER, f, p, 0, top, {}, {}, 1, 0, sheets, 1}); };  // only from farther off, with few corners
  auto plain = [&](C::From f, C::Outline p, Finish top, int sheets) { c.cut.push_back({C::LAYER, f, p, 0, top, {}, {}, 2, 0, sheets, 1}); };  // the same down to the far version
  // ---- moving parts ----
  const C::Outline railF = q.side({{1325, 996, 0}, {1476, 1200, 0}, {1640, 1285, -1}, {1800, 1348, -1}, {2000, 1422, -1}, {2176, 1455, -1}, {2430, 1468, 0}}), railR = q.side({{2430, 1468, 0}, {2829, 1457, -1}, {3200, 1437, 0}}),
                   split = q.side({{2433, 1082, 0}, {2402, 960, -1}, {2364, 740, -1}, {2362, 512, -1}, {2412, 380, -1}, {2440, 246, 0}}), ringF = q.side({{468, 50, 0}, {464, 265, 0}, {440, 425, -1}, {470, 561, -1}, {545, 655, -1}, {620, 708, -1}, {720, 740, -1}, {820, 746, -1}, {988, 707, -1}, {1136, 605, -1}, {1249, 461, -1}, {1318, 282, -1}, {1330, 50, 0}}), ringR = q.side({{3112, 50, 0}, {3116, 300, -1}, {3126, 438, -1}, {3151, 541, -1}, {3239, 648, -1}, {3380, 736, -1}, {3516, 769, -1}, {3690, 761, -1}, {3815, 702, -1}, {3889, 602, -1}, {3930, 519, -1}, {3970, 380, -1}, {3990, 284, 0}, {3995, 50, 0}});
  auto join = [](std::initializer_list<C::Outline> l) {
    C::Outline o;
    for (auto &a : l)
      for (auto &p : a)
        if (o.empty() || len(vec2{p.x - o.back().x, p.y - o.back().y}) > 1e-5f) o.push_back(p);
    return o;
  };
  cut(C::DOOR_F, C::SIDE, join({railF, split, q.side({{1326, 226, 0}, {1316, 480, 0}, {1316, 680, -1}, {1326, 870, -1}})}));
  cut(C::DOOR_R, C::SIDE, join({railR, q.side({{3464, 1137, 0}, {3486, 1000, 25}, {3411, 873, -1}, {3240, 648, 0}, {3126, 438, 0}, {3118, 255, 0}}), C::Outline(split.rbegin(), split.rend())}));
  cut(C::BONNET, C::TOP, {});
  cut(C::GATE, C::BACK, q.front({{-50, 733, 0}, {90, 733, 0}, {285, 731, 0}, {480, 728, 0}, {534, 737, 10}, {579, 820, 0}, {640, 936, 0}, {672, 1045, 0}, {655, 1145, 0}, {607, 1378, 0}, {-50, 1500, 0}}), 0, {}, 1, TUB | UPPER);
  cut(C::BUMP_F, C::CORNER_F, q.corner({{615, 706, 870, 0}, {511, 785, 818, 0}, {452, 859, 730, 0}, {420, 846, 730, 0}, {345, 795, 694, 0}, {290, 754, 649, 0}, {240, 726, 587, 0}, {196, 713, 497, 0}, {161, 707, 398, 0}, {155, 700, 286, 0}, {153, 700, -100, 0}, {-50, 700, -100, 0}, {-50, 100, -100, 0}, {480, 100, 830, 0}, {600, 100, 870, 0}}), 0, {}, 1, TUB);
  cut(C::BUMP_R, C::CORNER_B, q.corner({{3798, 716, 889, 0}, {3848, 851, 851, 0}, {3897, 947, 798, 0}, {3944, 920, 779, 0}, {3990, 908, 747, 0}, {4032, 915, 706, 0}, {4070, 933, 641, 0}, {4098, 818, 578, 0}, {4135, 735, 534, 0}, {4157, 726, 480, 0}, {4203, 729, 285, 0}, {4216, 731, 90, 0}, {4216, 731, -100, 0}, {4400, 731, -100, 0}, {4400, 100, -100, 0}, {3930, 100, 880, 0}}), 0, {}, 1, TUB);
  // black trim round the arches
  cut(C::LAYER, C::SIDE, ringF, 0, trim, 0, TUB);
  cut(C::LAYER, C::SIDE, ringR, 0, trim, 0, TUB);
  coarse(C::SIDE, q.side({{468, 50, 0}, {440, 425, 0}, {600, 700, 0}, {820, 746, 0}, {1100, 640, 0}, {1300, 340, 0}, {1330, 50, 0}}), trim, TUB);
  coarse(C::SIDE, q.side({{3112, 50, 0}, {3126, 438, 0}, {3280, 685, 0}, {3516, 769, 0}, {3790, 720, 0}, {3940, 490, 0}, {3995, 50, 0}}), trim, TUB);
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{440, 50, 0}, {452, 330, -1}, {500, 470, -1}, {579, 562, -1}, {704, 663, -1}, {830, 692, -1}, {960, 676, -1}, {1080, 600, -1}, {1180, 480, -1}, {1222, 330, -1}, {1240, 50, 0}}), .50f, {}, {}, {}, 2});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{3125, 50, 0}, {3160, 330, -1}, {3213, 460, -1}, {3280, 580, -1}, {3390, 670, -1}, {3530, 702, -1}, {3666, 684, -1}, {3770, 600, -1}, {3850, 480, -1}, {3895, 330, -1}, {3905, 50, 0}}), .50f, {}, {}, {}, 2});
  // ---- the second colour ----
  // bonnet, posts of the windscreen and rails of the roof are grey on every car
  cut(C::LAYER, C::TOP, C::Outline{{q.x(100), 0, -.05f, 0}, {q.x(100), 0, .95f, 0}, {q.x(1500), 0, .95f, 0}, {q.x(1500), 0, -.05f, 0}}, 0, grey, 2, CarKit::HOOD | CarKit::COWL);
  cut(C::LAYER, C::TOP, C::Outline{{q.x(900), 0, -.05f, 0}, {q.x(900), 0, .95f, 0}, {q.x(4000), 0, .95f, 0}, {q.x(4000), 0, -.05f, 0}}, 0, grey, 2, UPPER | CarKit::ROOF);
  // ---- the glass ----
  cut(C::LAYER, C::TOP, C::Outline{{q.x(1780), 0, -.05f, 0}, {q.x(1840), 0, .520f, 0}, {q.x(2500), 0, .500f, 0}, {q.x(3230), 0, .500f, 0}, {q.x(3270), 0, -.05f, 0}}, 0, S(0x0b0d10, M_PLAIN, .07f), 2, UPPER | CarKit::ROOF);
  cut(C::LAYER, C::FRONT, q.front({{-50, 1000, 0}, {500, 1000, 0}, {730, 1046, 30}, {700, 1150, -1}, {592, 1434, 14}, {300, 1470, -1}, {-50, 1486, 0}}), 0, band, 2, UPPER);
  cut(C::SCREEN, C::FRONT, q.front({{-50, 1085, 0}, {400, 1083, 0}, {690, 1078, 25}, {656, 1170, -1}, {568, 1408, 14}, {300, 1440, -1}, {-50, 1450, 0}}), 0, {}, 1, UPPER);
  const C::Outline top = q.side({{1049, 968, 0}, {1250, 1085, -1}, {1476, 1200, -1}, {1640, 1285, -1}, {1800, 1348, -1}, {2000, 1422, -1}, {2176, 1455, -1}, {2430, 1468, 0}, {2829, 1457, -1}, {3200, 1437, -1}, {3430, 1412, -1}, {3626, 1386, 0}}),
                   belt = q.side({{3864, 1146, 0}, {3464, 1138, 0}, {2950, 1112, 0}, {2433, 1083, 0}, {2000, 1053, 0}, {1560, 1016, 0}, {1330, 990, 0}, {1080, 966, 0}});
  cut(C::LAYER, C::SIDE, join({top, belt}), 0, band, 0, UPPER | TUB);
  coarse(C::SIDE, q.side({{1049, 968, 0}, {1476, 1200, 0}, {2000, 1422, 0}, {2430, 1468, 0}, {3200, 1437, 0}, {3626, 1386, 0}, {3864, 1146, 0}, {2433, 1083, 0}, {1560, 1016, 0}}), band, 255);
  cut(C::PANE, C::SIDE, q.side({{1130, 1002, 6}, {1395, 1024, 6}, {1480, 1070, 0}, {1722, 1290, 8}, {1476, 1172, 0}, {1300, 1088, 0}}), -.003f, {}, 0);
  cut(C::PANE, C::SIDE, q.side({{1690, 1046, 10}, {1815, 1235, 0}, {1945, 1366, 12}, {2170, 1412, 0}, {2352, 1428, 10}, {2352, 1096, 8}}), -.003f);
  cut(C::PANE, C::SIDE, q.side({{2560, 1112, 10}, {2549, 1430, 12}, {2850, 1424, 0}, {3150, 1408, 12}, {3290, 1250, 6}, {3300, 1146, 10}}), -.003f, shade);
  cut(C::LAYER, C::SIDE, q.side({{1080, 976, 0}, {1560, 1026, 0}, {2433, 1093, 0}, {3464, 1148, 0}, {3858, 1156, 0}, {3864, 1146, 0}, {3464, 1138, 0}, {2433, 1083, 0}, {1560, 1016, 0}, {1080, 966, 0}}), 0, S(0x55585b, M_METAL, .35f, 0, .5f), 0);
  // fine raised lines on the blind panel behind the rear doors
  for (int j = 0; j < 4; j++) cut(C::LAYER, C::SIDE, q.side({{3500.f + j * 26, 1170.f + j * 44, 0}, {3806.f - j * 42, 1190.f + j * 46, 0}, {3802.f - j * 42, 1196.f + j * 46, 0}, {3500.f + j * 26, 1176.f + j * 44, 0}}), 0, S(0x3a3d40, M_PLAIN, .30f), 0, UPPER);
  {  // from far off the windows of each side are one dark field
    const Finish dark = S(0x10161a, M_METAL, .07f, 0, .30f);
    c.cut.push_back({C::LAYER, C::SIDE, q.side({{1049, 968, 0}, {2000, 1422, 0}, {2430, 1468, 0}, {3200, 1437, 0}, {3626, 1386, 0}, {3864, 1146, 0}, {2433, 1083, 0}}), 0, dark, {}, {}, 2, 0, 255, 2});
  }
  cut(C::LAYER, C::BACK, q.front({{-50, 1146, 0}, {656, 1146, 0}, {608, 1378, 0}, {300, 1450, 0}, {-50, 1470, 0}}), 0, band, 2, UPPER);
  cut(C::SCREEN, C::BACK, q.front({{-50, 1180, 0}, {606, 1178, 15}, {568, 1360, 15}, {300, 1400, 0}, {-50, 1412, 0}}), 0, shade, 1, UPPER);
  // ---- the nose ----
  // a black panel with a fine pattern from lamp to lamp, framed below and at its ends by a line of light
  cut(C::LAYER, C::CORNER_F, q.corner({{224,871,508, 0}, {205,868,462, 0}, {195,862,268, 0}, {194,861,-60, 0}, {155,703,-60, 0}, {155,709,286, 0}, {161,710,396, 0}, {186,755,426, 0}, {202,823,470, 0}}), 0, gloss, 2, TUB);
  c.grille.push_back({C::FRONT, q.front({{-60, 852, 0}, {440, 852, 0}, {386, 755, 0}, {-60, 755, 0}}), C::Grille::SLATS, .015f, .0016f, .0050f, S(0x74787c, M_METAL, .30f, 0, .4f)});
  {
    c.cut.push_back({C::LAMP, C::CORNER_F, q.corner({{482,882,713, 0}, {444,881,693, 0}, {320,877,607, 0}, {247,874,546, 0}, {224,871,508, 0}, {202,823,470, 0}, {186,755,426, 0}, {161,710,396, 0}, {196,715,495, 0}, {240,728,585, 0}, {290,756,647, 0}, {345,797,692, 0}, {420,848,728, 0}}), .045f, clear, S(0x1d2023, M_METAL, .30f, 0, .30f), S(0x23272a, M_METAL, .16f, 0, .25f), 0, 0, TUB});
    plain(C::CORNER_F, q.corner({{482, 882, 713, 0}, {320, 877, 607, 0}, {224, 871, 508, 0}, {161, 710, 396, 0}, {240, 728, 585, 0}, {345, 797, 692, 0}}), S(0x1b1e21, M_METAL, .16f, 0, .25f), TUB);
    const Finish guide = S(0xe9eef2, M_PLAIN, .12f, .12f);
    cut(C::LAYER, C::CORNER_F, q.corner({{466,874,716, 0}, {370,818,703, 0}, {315,771,670, 0}, {272,744,627, 0}, {235,730,556, 0}, {177,720,431, 0}, {180,730,430, 0}, {235,742,543, 0}, {270,757,615, 0}, {311,784,660, 0}, {366,832,692, 0}, {458,880,704, 0}}), 0, guide, 0, TUB);
    cut(C::LAYER, C::CORNER_F, q.corner({{215, 862, 493, 0}, {189, 801, 427, 0}, {171, 744, 384, 0}, {160, 725, 324, 0}, {157, 718, -60, 0}, {162, 730, -60, 0}, {165, 737, 320, 0}, {177, 757, 372, 0}, {194, 812, 412, 0}, {210, 864, 476, 0}}), 0, guide, 0, TUB);
    coarse(C::CORNER_F, q.corner({{466, 876, 716, 0}, {315, 768, 668, 0}, {177, 718, 431, 0}, {180, 730, 430, 0}, {311, 786, 660, 0}, {456, 880, 704, 0}}), guide, TUB);
    coarse(C::CORNER_F, q.corner({{212, 862, 493, 0}, {165, 728, 350, 0}, {157, 717, -60, 0}, {162, 731, -60, 0}, {171, 744, 340, 0}, {206, 864, 474, 0}}), guide, TUB);
    c.glow.push_back({LT_HEAD_R, C::CORNER_F, q.corner({{444, 874, 693, 0}, {320, 868, 607, 0}, {235, 860, 520, 0}, {200, 760, 440, 0}, {270, 762, 612, 0}, {345, 812, 676, 0}}), 0xf4f7ff, .50f});
    c.glow.push_back({LT_IND_R, C::CORNER_F, q.corner({{466, 874, 716, 0}, {370, 818, 703, 0}, {272, 744, 627, 0}, {235, 730, 556, 0}, {235, 742, 543, 0}, {270, 758, 612, 0}, {366, 833, 690, 0}, {458, 880, 702, 0}}), 0xff9a1e, .32f});
  }
  c.bulb.push_back({{q.x(330), .832f, .620f}, {.040f, .030f}, .045f, 0});
  c.bulb.push_back({{q.x(262), .800f, .520f}, {.026f, .034f}, .045f, 0});
  cut(C::LAYER, C::CORNER_F, q.corner({{383,281,784, 0}, {335,389,764, 0}, {320,497,730, 0}, {300,567,693, 0}, {239,611,658, 0}, {187,617,620, 0}, {119,612,539, 0}, {66,594,415, 0}, {61,588,394, 0}, {71,575,412, 0}, {116,586,528, 0}, {216,589,640, 0}, {256,561,667, 0}, {274,461,716, 0}, {317,349,754, 0}, {339,289,762, 0}}), 0, gloss, 1, TUB);  // a black hook round each corner of the bumper
  cut(C::LAYER, C::CORNER_F, q.corner({{466, 256, 822, 0}, {242, 263, 692, 0}, {162, 262, 592, 0}, {146, 268, 563, 0}, {45, 250, -60, 0}, {45, 100, -60, 0}, {470, 100, 830, 0}}), 0, trim, 1, TUB);
  cut(C::LAYER, C::CORNER_F, q.corner({{468,266,823, 0}, {327,277,754, 0}, {235,287,689, 0}, {169,366,616, 0}, {134,414,547, 0}, {110,425,471, 0}, {93,424,400, 0}, {110,356,469, 0}, {135,294,543, 0}, {162,265,592, 0}, {242,263,692, 0}, {466,249,822, 0}}), 0, silver, 1, TUB);
  cut(C::LAYER, C::FRONT, q.front({{-50, 428, 0}, {234, 427, 0}, {400, 422, 0}, {469, 350, 0}, {505, 322, 0}, {468, 308, 0}, {273, 298, 0}, {-50, 290, 0}}), -.040f, black, 0, TUB);
  coarse(C::FRONT, q.front({{-50, 428, 0}, {400, 422, 0}, {490, 316, 0}, {-50, 290, 0}}), black, TUB);
  c.grille.push_back({C::FRONT, q.front({{-50, 428, 0}, {234, 427, 0}, {400, 422, 0}, {469, 350, 0}, {505, 322, 0}, {468, 308, 0}, {273, 298, 0}, {-50, 290, 0}}), C::Grille::BRICKS, .044f, .0045f, -.012f, S(0x232527, M_PLAIN, .35f), 3.2f});
  // ---- the tail ----
  cut(C::LAYER, C::CORNER_B, q.corner({{3755,1022,826, 0}, {3834,1023,800, 0}, {4019,1046,672, 0}, {4081,1062,464, 0}, {4104,1066,160, 0}, {4108,1067,-60, 0}, {4150,1001,-60, 0}, {4149,999,100, 0}, {4138,983,330, 0}, {4122,962,462, 0}, {4098,940,588, 0}, {4070,936,640, 0}, {4032,917,705, 0}, {3990,910,746, 0}, {3944,922,778, 0}, {3897,949,797, 0}}), 0, S(0x1c1715, M_PLAIN, .08f), 0, TUB);  // the smoked bar across it, with a point on each side
  plain(C::CORNER_B, q.corner({{3755, 1022, 826, 0}, {4019, 1046, 672, 0}, {4108, 1067, -60, 0}, {4150, 1000, -60, 0}, {4070, 936, 640, 0}, {3970, 912, 762, 0}}), S(0x1c1715, M_PLAIN, .08f), TUB);
  {
    const Finish red = S(0xb8161c, M_PLAIN, .10f);
    // two red threads that cross like a knot on each side
    cut(C::LAYER, C::CORNER_B, q.corner({{3880, 1000, 795, 0}, {4040, 1012, 655, 0}, {4100, 980, 520, 0}, {4128, 1032, 330, 0}, {4138, 1038, -60, 0}, {4139, 1030, -60, 0}, {4130, 1024, 330, 0}, {4102, 971, 520, 0}, {4042, 1003, 655, 0}, {3882, 991, 795, 0}}), 0, red, 0, TUB);
    cut(C::LAYER, C::CORNER_B, q.corner({{3930, 950, 778, 0}, {4055, 962, 645, 0}, {4096, 1022, 520, 0}, {4126, 1006, 330, 0}, {4136, 1016, 200, 0}, {4137, 1008, 200, 0}, {4128, 997, 330, 0}, {4098, 1013, 520, 0}, {4057, 953, 645, 0}, {3932, 941, 778, 0}}), 0, red, 0, TUB);
    coarse(C::CORNER_B, q.corner({{3880, 1002, 795, 0}, {4040, 1014, 655, 0}, {4138, 1040, -60, 0}, {4139, 1028, -60, 0}, {4042, 1001, 655, 0}, {3882, 989, 795, 0}}), red, TUB);
  }
  c.glow.push_back({LT_TAIL, C::CORNER_B, q.corner({{3880, 1002, 795, 0}, {4040, 1014, 655, 0}, {4100, 982, 520, 0}, {4128, 1034, 330, 0}, {4138, 1040, -60, 0}, {4139, 1028, -60, 0}, {4130, 1022, 330, 0}, {4102, 969, 520, 0}, {4042, 1001, 655, 0}, {3882, 989, 795, 0}}), 0xd81418, .22f});
  c.glow.push_back({LT_BRAKE, C::CORNER_B, q.corner({{3930, 990, 778, 0}, {4050, 990, 645, 0}, {4055, 950, 640, 0}, {3950, 935, 770, 0}}), 0xff2214, .32f});
  c.glow.push_back({LT_IND_R, C::CORNER_B, q.corner({{3850, 1018, 805, 0}, {3990, 1034, 690, 0}, {4015, 1036, 672, 0}, {4018, 1022, 672, 0}, {3870, 1004, 800, 0}}), 0xff9a1e, .34f});
  c.glow.push_back({LT_REV, C::CORNER_B, q.corner({{4078, 1040, 600, 0}, {4096, 1044, 500, 0}, {4100, 1024, 500, 0}, {4082, 1020, 600, 0}}), 0xf4f8ff, .30f});
  c.tailAt = {q.x(4080), .98f, .60f};
  cut(C::LAYER, C::CORNER_B, q.corner({{4239,684,430, 0}, {4240,671,455, 0}, {4204,660,585, 0}, {4172,649,662, 0}, {4145,579,722, 0}, {4096,468,776, 0}, {4083,380,782, 0}, {4061,381,798, 0}, {4085,485,783, 0}, {4114,589,754, 0}, {4145,647,705, 0}, {4170,666,654, 0}, {4210,678,543, 0}}), 0, gloss, 1, TUB);
  cut(C::LAYER, C::CORNER_B, q.corner({{4171,644,668, 0}, {4165,568,698, 0}, {4110,469,765, 0}, {4118,521,754, 0}, {4138,602,728, 0}, {4154,636,698, 0}}), 0, S(0xa81a1c, M_PLAIN, .12f), 0, TUB);
  cut(C::LAYER, C::CORNER_B, q.corner({{4265, 593, 388, 0}, {4284, 602, 185, 0}, {4288, 602, -60, 0}, {4284, 404, -60, 0}, {4280, 403, 200, 0}, {4243, 390, 480, 0}, {4228, 382, 541, 0}, {4244, 424, 496, 0}, {4252, 503, 446, 0}}), 0, trim, 1, TUB);
  cut(C::LAYER, C::CORNER_B, q.corner({{3990, 350, 834, 0}, {4194, 377, 642, 0}, {4228, 382, 541, 0}, {4240, 392, 498, 0}, {4222, 332, 498, 0}, {4260, 326, 231, 0}, {4284, 325, -60, 0}, {4400, 100, -60, 0}, {3990, 100, 840, 0}}), 0, trim, 1, TUB);
  cut(C::LAYER, C::CORNER_B, q.corner({{3988,365,836, 0}, {4087,379,778, 0}, {4188,399,663, 0}, {4222,475,592, 0}, {4241,558,508, 0}, {4253,584,454, 0}, {4265,593,388, 0}, {4252,503,446, 0}, {4244,424,496, 0}, {4228,382,541, 0}, {4194,377,642, 0}, {3992,346,833, 0}}), 0, silver, 1, TUB);
  // ---- the sides ----
  cut(C::LAYER, C::SIDE, q.side({{1322, 224, 0}, {2440, 244, 0}, {3114, 255, 0}, {3114, 100, 0}, {1322, 100, 0}}), 0, trim, 1, TUB);
  cut(C::LAYER, C::SIDE, q.side({{1322, 290, 0}, {2425, 404, 0}, {2684, 406, 0}, {2881, 371, 0}, {3115, 312, 0}, {3115, 299, 0}, {2881, 358, 0}, {2684, 393, 0}, {2425, 391, 0}, {1322, 277, 0}}), 0, silver, 0, TUB);  // a bright line that climbs along the doors and falls again
  // handles: a hollow under a lid of the car's colour
  cut(C::LAYER, C::SIDE, q.side({{2119, 914, 0}, {2140, 934, 0}, {2333, 932, 0}, {2330, 887, 0}, {2169, 883, 0}}), -.010f, gloss, 0, TUB);
  cut(C::LAYER, C::SIDE, q.side({{3172, 1002, 0}, {3194, 1020, 0}, {3384, 1016, 0}, {3393, 976, 0}, {3234, 971, 0}}), -.010f, gloss, 0, TUB);
  cut(C::LAYER, C::SIDE, q.side({{2140, 936, 0}, {2174, 963, 0}, {2336, 974, 0}, {2334, 934, 0}}), .0015f, paint, 0, TUB);
  cut(C::LAYER, C::SIDE, q.side({{3194, 1022, 0}, {3232, 1046, 0}, {3375, 1054, 0}, {3384, 1018, 0}}), .0015f, paint, 0, TUB);
  c.cut.push_back({C::SEAM, C::SIDE, q.side({{950, 813, 20}, {959, 903, 40}, {1152, 927, 30}, {1252, 899, 20}, {1282, 860, 20}, {1221, 798, 30}, {1078, 778, 40}}), 0, {}, {}, {}, 0, 1, TUB});
  // ---- fitted to it ----
  c.mirror = {q.x(1600), 1.060f, .812f}, c.mirrorHalf = {.092f, .070f, .108f}, c.mirrorF = paint;
  c.plateF = {.540f, .020f}, c.plateR = {.500f, .012f}, c.plateOnR = VP_BUMP_R;
  c.badgeF = {.795f, .008f}, c.badgeR = {1.008f, .004f}, c.badge = {.050f, .022f};
  c.aerial = {0, 0, 9};
  c.wiper = {{C::FRONT, {-.42f, 1.040f}, {-.40f, 1.056f}, {.24f, 1.062f}}, {C::FRONT, {.30f, 1.040f}, {.32f, 1.056f}, {.66f, 1.060f}}, {C::BACK, {0, 1.185f}, {.02f, 1.200f}, {.30f, 1.206f}}};
  {
    C::Rim w;  // five broad bright blades that lean, a dark arm beside each, and a bright insert at the edge in every gap
    w.rim = .775f, w.n = 10, w.nuts = 5, w.in = .055f, w.out = .075f, w.f = S(0xb6bbbf, M_METAL, .20f, 0, .9f), w.cap = S(0x17181a, M_PLAIN, .3f);
    w.face = [w](Mesh &o, float rr, float h) {
      Pen k(&o);
      k.hy = 0;
      const Finish side = S(0x101113, M_PLAIN, .30f);
      auto pt = [&](float deg, float r, float z) { return vec3{cosf(deg * PI / 180) * rr * r, sinf(deg * PI / 180) * rr * r, h * z}; };
      auto blade = [&](float a0, float a1, float r0, float r1, float w0, float w1, float z0, float z1, Finish f, float deep) {  // from angle a0 near the middle to a1 at the edge
        k.m.st = f;
        const std::vector<float> at = deep > 0 ? std::vector<float>{-1, -.8f, .8f, 1} : std::vector<float>{-1, 1};
        k.grid({0, .5f, 1}, at, [&](float u, float v) { return pt(lerp(a0, a1, u) + v * lerp(w0, w1, u), lerp(r0, r1, u), lerp(z0, z1, u) - (fabsf(v) > .9f ? deep : 0)); });
      };
      for (int i = 0; i < 5; i++) {
        const float a = 90 - 72 * i;
        blade(a + 8, a, .18f, .97f, 22, 15, .74f, .84f, side, .40f);
        blade(a + 2, a - 6, .30f, .955f, 10, 8, .80f, .88f, w.f, 0);
        blade(a - 32, a - 38, .18f, .97f, 14, 8, .70f, .80f, side, .40f);
        blade(a + 20, a + 17, .62f, .955f, 3, 7, .78f, .84f, w.f, 0);
      }
      for (int i = 0; i < 5; i++) {
        const vec3 p = pt(54 - 72 * i, .20f, .76f);
        k.m.st = S(0x8a8e92, M_METAL, .25f, 0, .9f);
        k.m.cyl(p, p + vec3{0, 0, .008f}, .010f, .008f, 6);
      }
      k.m.st = side;
      k.turn({0, 0, 0}, {0, 0, 1}, {{rr * .30f, h * .46f}, {rr * .27f, h * .72f}, {rr * .20f, h * .78f}, {rr * .15f, h * .74f}, {.001f, h * .74f}}, 20);
      k.m.st = w.cap;
      k.turn({0, 0, 0}, {0, 0, 1}, {{rr * .13f, h * .72f}, {rr * .13f, h * .86f}, {rr * .11f, h * .89f}, {.001f, h * .90f}}, 14);
    };
    c.rims = {w};
  }
  // ---- inside ----
  auto &i = c.cabin;
  i.helm = {.500f, .905f, -.37f}, i.helmR = .183f, i.helmTilt = .42f;
  i.floor = .245f, i.firewall = .96f;
  i.dash = {{1.03f, .998f}, {.88f, 1.016f}, {.72f, 1.005f}, {.660f, .970f}, {.640f, .910f}, {.655f, .840f}, {.700f, .765f}, {.76f, .680f}, {.86f, .590f}};
  i.brow = 2;
  i.belt = 1.02f;
  i.rear = {-.74f, .60f, 0};
  i.shelf = 1.02f, i.shelfX0 = -1.12f, i.shelfX1 = -1.70f;
  i.dashF = S(0x1a1c20, M_PLAIN, .8f), i.dashLow = S(0x3b5870, M_PLAIN, .75f), i.seat = S(0x22262b, M_PLAIN, .7f), i.seatMid = S(0x46647c, M_CLOTH, .9f), i.door = S(0x2c3a46, M_PLAIN, .8f), i.pillar = S(0x33363a, M_PLAIN, .85f), i.roof = S(0x2b2d31, M_CLOTH, .95f),
  i.carpet = S(0x141517, M_CLOTH, .95f), i.strip = S(0x3a3d41, M_METAL, .42f, 0, .45f);
  i.strip = {}, i.strip.col = {0, 0, 0};
  i.lever = C::Cabin::NO_LEVER, i.vents = i.radio = false;
  i.screen = {.600f, 1.010f, .146f, .088f};
  i.dials = false;
  c.more = dolphinInside;
  c.paints = {0x2f7f9e, 0xc79aa4, 0xe6e7e6, 0x345d85, 0x9d7a92, 0x5e666c, 0x2f7f9e};
  return c;
}
#endif
