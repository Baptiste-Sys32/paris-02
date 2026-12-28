// Toyota Prius of the fifth series (2023), plug-in, beside the older shape of the game (VK_PRIUS), whose driving, sound and places it has. How such a file is made up: see cars_table.inc.
#ifdef KIT_CAR
KIT_CAR(VK_PRIUSN, "Toyota Prius (new)", VK_PRIUS, "A PRIUS", 5, true, 0, .5f, priusShape,
        {2.2995f, .62f, .891f}, .80f, .339f, .195f, 1.3255f, -1.4245f, .780f, 1310, 82, 47, .96f, .92f, .62f, .50f, 1, 5, {.04f, .53f, -.37f}, {.25f, 0, -1.5f}, 9000)
#else
// Length, width, height, axles and tyres from the maker's list; everything else off seven photos all round one car, whose cameras were solved together. Mm: from the nose, as measured.
static void priusInside(CarKit &k, CarModel &o, int lod, Mesh *) {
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
  // the instruments: one small screen far off and high up, seen over the steering wheel
  {
    const float x = .80f, y = 1.030f, z = C.helm.z;
    p.m.st = black;
    p.m.roundBox({x + .03f, y - .004f, z}, {.030f, .050f, .118f}, .012f);
    p.m.roundBox({x + .06f, y - .065f, z}, {.080f, .026f, .130f}, .012f);
    p.m.st = gloss;
    p.m.box({x - .001f, y, z}, {.001f, .040f, .105f});
    p.m.st = S(0x9fb4c8, M_PLAIN, .3f, .25f);
    p.m.box({x - .0025f, y + .004f, z}, {.0006f, .011f, .012f});
    p.m.box({x - .0025f, y - .018f, z - .055f}, {.0006f, .002f, .030f});
    p.m.box({x - .0025f, y - .018f, z + .055f}, {.0006f, .002f, .030f});
    p.m.st = blue;
    p.m.box({x - .0025f, y + .014f, z - .062f}, {.0006f, .002f, .022f});
  }
  // a slim band of metal round the whole front, a dark vent over it on both sides and a line of light between them
  patch(.19f, z1, b + 1.55f, b + 1.85f, .010f, silver, 4);
  patch(-z1, C.helm.z - .13f, b + 1.55f, b + 1.85f, .010f, silver, 3);
  patch(.19f, z1, b + 1.44f, b + 1.50f, .006f, blue, 4);
  patch(z1 - .21f, z1 - .02f, b + 1.02f, b + 1.36f, .003f, dark, 3);
  patch(-z1 + .02f, C.helm.z - .15f, b + 1.02f, b + 1.36f, .003f, dark, 2);
  // below the big screen: a ledge, the two middle vents and the button that starts it
  patch(-.170f, .170f, b + .98f, b + 1.10f, .022f, silver, 3);
  patch(-.170f, .170f, b + 1.12f, b + 1.55f, .008f, dark, 3);
  for (float z : {-.055f, .070f})
    for (int i = 0; i < 2; i++) patch(z - .055f, z + .055f, b + 1.22f + i * .14f, b + 1.25f + i * .14f, .012f, S(0x34373a, M_PLAIN, .4f), 1);
  {
    const vec3 a = at(-.145f, b + 1.33f, .008f), d = norm(at(-.145f, b + 1.33f, 1) - at(-.145f, b + 1.33f, 0));
    p.m.st = silver;
    p.m.cyl(a, a + d * .010f, .021f, .020f, 9);
    p.m.st = gloss;
    p.m.cyl(a + d * .009f, a + d * .0115f, .016f, .016f, 9);
  }
  // the keys of the heating stand out as a row of their own
  {
    const vec3 a = at(0, b + 1.86f, .020f);
    p.m.st = gloss;
    p.m.roundBox(a, {.026f, .013f, .150f}, .006f);
    p.m.st = white;
    for (int i = 0; i < 7; i++) p.m.box({a.x - .0265f, a.y, -.123f + i * .041f}, {.0006f, .0022f, .0085f});
    p.m.st = silver;
    p.m.box({a.x - .012f, a.y - .0135f, 0}, {.012f, .001f, .148f});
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
static CarShape priusShape() {
  typedef CarShape C;
  CarShape c;
  const C::Mm q{4599};
  // 11 lines along the car: underside, lip, foot of the doors, three up the door, the widest place, two over the shoulder, and the edge of glass, bonnet and tailgate.
  auto rib = [&](float x, float z, C::Line p) { c.rib.push_back({{q.x(x), z * .001f}, p}); };
  c.plan = q.line({{24, 0}, {30, 200}, {48, 350}, {92, 500}, {170, 620}, {280, 720}, {400, 795}, {560, 855}, {700, 882}, {880, 891}, {1000, 891}, {1200, 884}, {1500, 872}, {2000, 866}, {2600, 866}, {3000, 870}, {3400, 885}, {3600, 891}, {3800, 891}, {4000, 884}, {4150, 868}, {4300, 830}, {4400, 782}, {4470, 715}, {4530, 600}, {4565, 480}, {4588, 330}, {4597, 180}, {4599, 0}});
  rib(24, 0, {{0.190f, 0.031f}, {0.205f, 0.016f}, {0.260f, 0.006f}, {0.400f, 0.002f}, {0.540f, 0.010f}, {0.570f, 0.036f}, {0.640f, 0.006f}, {0.690f, 0.012f}, {0.722f, 0.031f}, {0.731f, 0.039f}, {0.737f, 0.040f}});
  rib(48, 350, {{0.190f, 0.021f}, {0.205f, 0.006f}, {0.260f, -0.004f}, {0.400f, -0.003f}, {0.540f, 0.004f}, {0.586f, 0.059f}, {0.646f, 0.039f}, {0.694f, 0.048f}, {0.728f, 0.062f}, {0.736f, 0.070f}, {0.743f, 0.074f}});
  rib(92, 500, {{0.189f, 0.032f}, {0.205f, 0.009f}, {0.262f, -0.002f}, {0.398f, -0.001f}, {0.540f, 0.002f}, {0.602f, 0.062f}, {0.664f, 0.073f}, {0.708f, 0.089f}, {0.738f, 0.099f}, {0.744f, 0.107f}, {0.750f, 0.115f}});
  rib(170, 620, {{0.187f, 0.049f}, {0.205f, 0.013f}, {0.264f, 0.001f}, {0.396f, 0.002f}, {0.540f, 0.002f}, {0.616f, 0.058f}, {0.682f, 0.070f}, {0.725f, 0.091f}, {0.751f, 0.108f}, {0.757f, 0.120f}, {0.762f, 0.130f}});
  rib(280, 720, {{0.186f, 0.063f}, {0.204f, 0.016f}, {0.267f, 0.003f}, {0.393f, 0.002f}, {0.540f, 0.002f}, {0.635f, 0.032f}, {0.710f, 0.055f}, {0.748f, 0.087f}, {0.768f, 0.110f}, {0.775f, 0.124f}, {0.781f, 0.135f}});
  rib(400, 795, {{0.183f, 0.078f}, {0.200f, 0.020f}, {0.270f, 0.006f}, {0.390f, 0.002f}, {0.540f, 0.002f}, {0.655f, 0.015f}, {0.759f, 0.049f}, {0.780f, 0.080f}, {0.792f, 0.112f}, {0.796f, 0.125f}, {0.801f, 0.135f}});
  rib(499, 836, {{0.181f, 0.087f}, {0.197f, 0.030f}, {0.265f, 0.012f}, {0.390f, 0.003f}, {0.542f, 0.002f}, {0.679f, 0.013f}, {0.778f, 0.061f}, {0.799f, 0.086f}, {0.806f, 0.122f}, {0.811f, 0.132f}, {0.816f, 0.142f}});
  rib(700, 882, {{0.175f, 0.093f}, {0.191f, 0.041f}, {0.259f, 0.019f}, {0.390f, 0.004f}, {0.550f, 0.002f}, {0.700f, 0.010f}, {0.796f, 0.087f}, {0.819f, 0.104f}, {0.828f, 0.122f}, {0.839f, 0.144f}, {0.846f, 0.167f}});
  rib(849, 890, {{0.168f, 0.094f}, {0.187f, 0.046f}, {0.257f, 0.023f}, {0.395f, 0.004f}, {0.556f, 0.001f}, {0.695f, 0.009f}, {0.777f, 0.039f}, {0.824f, 0.085f}, {0.847f, 0.108f}, {0.864f, 0.154f}, {0.872f, 0.172f}});
  rib(1000, 891, {{0.165f, 0.095f}, {0.185f, 0.048f}, {0.255f, 0.026f}, {0.400f, 0.004f}, {0.560f, 0}, {0.690f, 0.008f}, {0.790f, 0.038f}, {0.830f, 0.072f}, {0.870f, 0.098f}, {0.896f, 0.163f}, {0.905f, 0.179f}});
  rib(1070, 889, {{0.165f, 0.095f}, {0.185f, 0.048f}, {0.254f, 0.027f}, {0.400f, 0.005f}, {0.560f, 0.000f}, {0.690f, 0.007f}, {0.790f, 0.036f}, {0.837f, 0.073f}, {0.887f, 0.115f}, {0.917f, 0.167f}, {0.929f, 0.186f}});
  rib(1138, 887, {{0.165f, 0.095f}, {0.184f, 0.047f}, {0.252f, 0.029f}, {0.400f, 0.006f}, {0.560f, 0.002f}, {0.690f, 0.006f}, {0.790f, 0.032f}, {0.846f, 0.076f}, {0.901f, 0.128f}, {0.934f, 0.169f}, {0.958f, 0.196f}});
  rib(1199, 884, {{0.165f, 0.095f}, {0.184f, 0.047f}, {0.251f, 0.030f}, {0.400f, 0.009f}, {0.560f, 0.003f}, {0.690f, 0.005f}, {0.790f, 0.027f}, {0.854f, 0.078f}, {0.909f, 0.126f}, {0.942f, 0.158f}, {0.966f, 0.175f}});
  rib(1292, 880, {{0.165f, 0.095f}, {0.183f, 0.046f}, {0.250f, 0.031f}, {0.400f, 0.013f}, {0.560f, 0.006f}, {0.690f, 0.004f}, {0.790f, 0.020f}, {0.860f, 0.080f}, {0.915f, 0.118f}, {0.948f, 0.129f}, {0.964f, 0.140f}});
  rib(1500, 872, {{0.165f, 0.095f}, {0.183f, 0.045f}, {0.248f, 0.035f}, {0.400f, 0.020f}, {0.560f, 0.010f}, {0.690f, 0.002f}, {0.790f, 0.010f}, {0.850f, 0.030f}, {0.894f, 0.085f}, {0.914f, 0.092f}, {0.922f, 0.103f}});
  rib(1893, 867, {{0.165f, 0.094f}, {0.183f, 0.044f}, {0.250f, 0.044f}, {0.400f, 0.028f}, {0.563f, 0.011f}, {0.690f, 0.002f}, {0.790f, 0.007f}, {0.841f, 0.024f}, {0.890f, 0.045f}, {0.912f, 0.055f}, {0.922f, 0.061f}});
  rib(2539, 866, {{0.165f, 0.093f}, {0.184f, 0.044f}, {0.256f, 0.054f}, {0.400f, 0.034f}, {0.570f, 0.012f}, {0.690f, 0.002f}, {0.790f, 0.006f}, {0.848f, 0.022f}, {0.920f, 0.044f}, {0.956f, 0.054f}, {0.966f, 0.062f}});
  rib(3001, 870, {{0.165f, 0.092f}, {0.184f, 0.043f}, {0.258f, 0.053f}, {0.400f, 0.027f}, {0.563f, 0.008f}, {0.697f, 0.002f}, {0.797f, 0.008f}, {0.870f, 0.024f}, {0.950f, 0.058f}, {0.996f, 0.082f}, {1.007f, 0.086f}});
  rib(3525, 889, {{0.165f, 0.090f}, {0.191f, 0.035f}, {0.280f, 0.029f}, {0.416f, 0.009f}, {0.560f, 0.001f}, {0.700f, 0.008f}, {0.796f, 0.022f}, {0.870f, 0.042f}, {0.980f, 0.110f}, {1.052f, 0.165f}, {1.065f, 0.177f}});
  rib(3724, 892, {{0.175f, 0.086f}, {0.200f, 0.030f}, {0.300f, 0.012f}, {0.430f, 0.002f}, {0.560f, 0}, {0.700f, 0.012f}, {0.790f, 0.035f}, {0.880f, 0.082f}, {0.980f, 0.165f}, {1.102f, 0.227f}, {1.104f, 0.227f}});
  rib(3811, 891, {{0.183f, 0.084f}, {0.203f, 0.030f}, {0.305f, 0.011f}, {0.430f, 0.002f}, {0.560f, 0}, {0.695f, 0.013f}, {0.788f, 0.039f}, {0.880f, 0.087f}, {0.984f, 0.168f}, {1.113f, 0.240f}, {1.124f, 0.252f}});
  rib(3951, 887, {{0.198f, 0.080f}, {0.207f, 0.030f}, {0.312f, 0.010f}, {0.430f, 0.002f}, {0.560f, 0}, {0.677f, 0.013f}, {0.783f, 0.043f}, {0.880f, 0.092f}, {0.990f, 0.170f}, {1.104f, 0.242f}, {1.121f, 0.259f}});
  rib(4130, 871, {{0.217f, 0.074f}, {0.218f, 0.030f}, {0.320f, 0.008f}, {0.430f, 0.002f}, {0.560f, 0}, {0.660f, 0.014f}, {0.780f, 0.050f}, {0.880f, 0.095f}, {0.985f, 0.160f}, {1.080f, 0.245f}, {1.105f, 0.257f}});
  rib(4280, 837, {{0.229f, 0.070f}, {0.251f, 0.019f}, {0.328f, 0.005f}, {0.427f, 0.001f}, {0.560f, 0}, {0.692f, 0.034f}, {0.796f, 0.060f}, {0.884f, 0.091f}, {0.972f, 0.135f}, {1.045f, 0.239f}, {1.090f, 0.249f}});
  rib(4366, 802, {{0.233f, 0.069f}, {0.263f, 0.016f}, {0.330f, 0.004f}, {0.425f, 0}, {0.560f, 0}, {0.705f, 0.043f}, {0.800f, 0.061f}, {0.883f, 0.085f}, {0.971f, 0.115f}, {1.040f, 0.229f}, {1.081f, 0.237f}});
  rib(4436, 753, {{0.237f, 0.068f}, {0.268f, 0.014f}, {0.330f, 0.004f}, {0.425f, 0}, {0.560f, 0}, {0.694f, 0.045f}, {0.800f, 0.064f}, {0.878f, 0.079f}, {0.974f, 0.094f}, {1.042f, 0.203f}, {1.073f, 0.220f}});
  rib(4492, 681, {{0.242f, 0.066f}, {0.273f, 0.013f}, {0.330f, 0.003f}, {0.425f, 0}, {0.560f, 0}, {0.690f, 0.052f}, {0.800f, 0.073f}, {0.880f, 0.088f}, {0.973f, 0.083f}, {1.044f, 0.163f}, {1.067f, 0.196f}});
  rib(4530, 600, {{0.245f, 0.065f}, {0.278f, 0.012f}, {0.330f, 0.003f}, {0.425f, 0}, {0.560f, 0}, {0.690f, 0.070f}, {0.791f, 0.076f}, {0.875f, 0.079f}, {0.964f, 0.074f}, {1.047f, 0.121f}, {1.063f, 0.132f}});
  rib(4565, 480, {{0.250f, 0.063f}, {0.283f, 0.011f}, {0.330f, 0.003f}, {0.425f, 0}, {0.559f, 0.000f}, {0.690f, 0.086f}, {0.778f, 0.080f}, {0.871f, 0.075f}, {0.960f, 0.071f}, {1.052f, 0.073f}, {1.064f, 0.094f}});
  rib(4588, 329, {{0.255f, 0.062f}, {0.288f, 0.010f}, {0.330f, 0.002f}, {0.426f, 0}, {0.558f, 0.001f}, {0.688f, 0.092f}, {0.772f, 0.090f}, {0.870f, 0.089f}, {0.960f, 0.085f}, {1.055f, 0.085f}, {1.068f, 0.090f}});
  rib(4599, 0, {{0.262f, 0.059f}, {0.292f, 0.009f}, {0.330f, 0.002f}, {0.430f, 0.001f}, {0.555f, 0.002f}, {0.685f, 0.093f}, {0.765f, 0.091f}, {0.870f, 0.091f}, {0.960f, 0.087f}, {1.060f, 0.088f}, {1.078f, 0.095f}});
  c.arch[0] = {.384f, .334f, .004f, .05f};
  c.arch[1] = {.388f, .334f, .004f, .05f};
  auto post = [&](float x0, float h0, float z0, float x1, float h1, float z1, float bow, bool free) { c.post.push_back({{q.x(x0), h0 * .001f, z0 * .001f}, {q.x(x1), h1 * .001f, z1 * .001f}, bow, free}); };
  post(1085, 960, 0, 2050, 1338, 0, .25f, true);
  post(1097, 960, 380, 2062, 1330, 320, .25f, true);
  post(1138, 964, 676, 2105, 1306, 566, .15f, false);
  post(1300, 962, 742, 2230, 1322, 594, .25f, false);
  post(1893, 922, 806, 2400, 1340, 598, .4f, false);
  post(2539, 966, 804, 2640, 1350, 595, .4f, false);
  post(3001, 1007, 784, 2950, 1345, 590, .4f, false);
  post(3525, 1064, 714, 3300, 1300, 575, .4f, false);
  post(3950, 1120, 628, 3500, 1262, 520, .2f, false);
  post(4432, 1062, 535, 3560, 1290, 330, .1f, false);
  post(4504, 1078, 0, 3540, 1322, 0, .05f, false);
  c.side0 = 2, c.side1 = 8;
  c.bend = {{0, 0}, {.25f, .033f}, {.48f, .053f}, {.70f, .056f}, {.81f, .046f}, {.92f, .028f}, {1, 0}};
  c.crest = q.line({{2050, 1338}, {2250, 1370}, {2480, 1399}, {2700, 1416}, {2950, 1423}, {3200, 1412}, {3380, 1371}, {3540, 1322}});
  c.round = 4.5f;
  c.bonnet = q.line({{64, 737}, {130, 762}, {220, 795}, {350, 840}, {500, 883}, {700, 921}, {900, 946}, {1070, 958}});
  c.corner = q.x(500);
  c.bonnetRound = 2.4f;
  c.cowl = {{0, q.x(1070)}, {.35f, q.x(1075)}, {.58f, q.x(1090)}, {.70f, q.x(1118)}};

  // ---- finishes ----
  const Finish paint = S(0xffffff, M_CARPAINT, .32f), black = S(0x0a0b0c, M_PLAIN, .9f), band = S(0x0b0c0e, M_PLAIN, .10f), satin = S(0x1b1c1f, M_PLAIN, .50f), gloss = S(0x0c0d0f, M_PLAIN, .12f), rubber = S(0x141517, M_PLAIN, .45f),
               bright = S(0xc3c8cc, M_METAL, .20f, 0, .9f), clear = S(0x9aa3a8, M_PANE, .05f, 0, .06f), smoke = S(0x30363a, M_PANE, .06f, 0, .30f), shade = S(0x1a2022, M_PANE, .06f, 0, .62f);
  const int TUB = CarKit::TUB, UPPER = CarKit::UPPER;
  auto cut = [&](C::What w, C::From f, C::Outline p, float a = 0, Finish top = {}, int far = 1, int sheets = 255) { c.cut.push_back({w, f, p, a, top, {}, {}, far, 0, sheets}); };
  auto coarse = [&](C::From f, C::Outline p, Finish top, int sheets) { c.cut.push_back({C::LAYER, f, p, 0, top, {}, {}, 1, 0, sheets, 1}); };  // only from farther off, with few corners
  auto plain = [&](C::From f, C::Outline p, Finish top, int sheets) { c.cut.push_back({C::LAYER, f, p, 0, top, {}, {}, 2, 0, sheets, 1}); };  // the same down to the far version
  // ---- moving parts ----
  // the edge of the roof over the doors, the joint between the doors and the outer edge of the black trim of the arches: shared by several cuts
  const C::Outline railF = q.side({{1452, 922, 0}, {1467, 1042, 0}, {1698, 1138, -1}, {1965, 1206, -1}, {2268, 1287, -1}, {2460, 1316, -1}, {2640, 1327, 0}}), railR = q.side({{2640, 1327, 0}, {2911, 1326, -1}, {3251, 1281, -1}, {3510, 1225, 0}}),
                   split = q.side({{2547, 965, 0}, {2551, 899, 0}, {2544, 700, 0}, {2533, 250, 0}}),
                   ringF = q.side({{584, 50, 0}, {560, 193, 0}, {524, 368, -1}, {565, 511, -1}, {655, 640, -1}, {778, 719, -1}, {920, 755, -1}, {1064, 740, -1}, {1196, 672, -1}, {1296, 557, -1}, {1356, 419, -1}, {1373, 296, -1}, {1352, 186, -1}, {1348, 50, 0}}),
                   ringR = q.side({{3288, 50, 0}, {3285, 190, -1}, {3256, 337, -1}, {3293, 508, -1}, {3412, 661, -1}, {3588, 751, -1}, {3790, 761, -1}, {3950, 693, -1}, {4066, 566, -1}, {4136, 421, -1}, {4140, 277, -1}, {4111, 202, -1}, {4107, 50, 0}});
  auto join = [](std::initializer_list<C::Outline> l) {
    C::Outline o;
    for (auto &a : l)
      for (auto &p : a)
        if (o.empty() || len(vec2{p.x - o.back().x, p.y - o.back().y}) > 1e-5f) o.push_back(p);
    return o;
  };
  cut(C::DOOR_F, C::SIDE, join({railF, split, q.side({{1478, 240, 14}, {1437, 475, 0}, {1423, 707, 0}, {1424, 850, 0}})}));
  cut(C::DOOR_R, C::SIDE, join({railR, q.side({{3652, 1071, 0}, {3682, 985, 0}, {3692, 906, 0}, {3667, 835, 0}, {3629, 757, 0}, {3400, 640, 0}, {3290, 460, 0}, {3275, 260, 0}}), C::Outline(split.rbegin(), split.rend())}));
  cut(C::BONNET, C::TOP, {});
  cut(C::BUMP_R, C::CORNER_B, q.corner({{4060, 610, 884, 0}, {3921, 736, 890, 0}, {4360, 838, 730, 0}, {4396, 850, 676, 0}, {4424, 871, 630, 0}, {4478, 870, 524, 0}, {4500, 870, -100, 0}, {4700, 100, -100, 0}, {4020, 100, 884, 0}}), 0, {}, 1, TUB);
  cut(C::GATE, C::BACK, q.front({{-50, 678, 0}, {250, 682, 0}, {436, 692, 0}, {490, 706, 0}, {513, 732, 0}, {521, 780, 0}, {523, 1040, 0}, {524, 1100, 0}, {-50, 1100, 0}}), 0, {}, 1, TUB);
  cut(C::GATE, C::TOP, C::Outline{{q.x(3490), 0, -.05f, 0}, {q.x(3490), 0, 0, 0}, {q.x(3500), 0, .300f, 0}, {q.x(3525), 0, .500f, 0}, {q.x(4140), 0, .512f, 0}, {q.x(4430), 0, .523f, 0}, {q.x(4700), 0, .524f, 0}, {q.x(4700), 0, -.05f, 0}}, 0, {}, 1, UPPER | CarKit::ROOF);
  cut(C::BUMP_F, C::CORNER_F, q.corner({{722, 694, 884, 0}, {530, 748, 840, 0}, {440, 700, 805, 0}, {400, 1000, 740, 0}, {-50, 1000, -100, 0}, {-50, 100, -100, 0}, {620, 100, 870, 0}, {640, 610, 870, 0}}), 0, {}, 1, TUB);
  cut(C::LAYER, C::SIDE, ringF, 0, gloss, 0, TUB);  // black trim round the arches
  cut(C::LAYER, C::SIDE, ringR, 0, gloss, 0, TUB);
  coarse(C::SIDE, q.side({{584, 50, 0}, {535, 420, 0}, {760, 735, 0}, {1140, 725, 0}, {1345, 440, 0}, {1348, 50, 0}}), gloss, TUB);
  coarse(C::SIDE, q.side({{3288, 50, 0}, {3270, 420, 0}, {3490, 730, 0}, {3880, 740, 0}, {4125, 440, 0}, {4107, 50, 0}}), gloss, TUB);
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{604, 50, 0}, {602, 207, -1}, {592, 351, -1}, {632, 480, -1}, {715, 601, -1}, {830, 673, -1}, {938, 701, -1}, {1051, 690, -1}, {1163, 625, -1}, {1250, 510, -1}, {1300, 350, 0}, {1314, 50, 0}}), .50f, {}, {}, {}, 2});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{3324, 50, 0}, {3324, 183, 0}, {3336, 334, -1}, {3385, 488, -1}, {3505, 624, -1}, {3637, 684, -1}, {3794, 695, -1}, {3906, 646, -1}, {3998, 530, -1}, {4056, 386, -1}, {4067, 260, -1}, {4050, 50, 0}}), .50f, {}, {}, {}, 2});
  // ---- the glass ----
  // the roof between its two painted rails is dark glass from the windscreen to the tailgate
  cut(C::LAYER, C::TOP, C::Outline{{q.x(1960), 0, -.05f, 0}, {q.x(1960), 0, .560f, 0}, {q.x(2450), 0, .548f, 0}, {q.x(3510), 0, .497f, 0}, {q.x(3482), 0, -.05f, 0}}, 0, S(0x0b0d10, M_PLAIN, .07f), 2, UPPER | CarKit::ROOF);
  cut(C::LAYER, C::FRONT, q.front({{-50, 930, 0}, {400, 930, 0}, {690, 940, 0}, {672, 975, 0}, {622, 1130, -1}, {577, 1270, -1}, {562, 1308, 10}, {300, 1328, -1}, {-50, 1338, 0}}), 0, band, 2, UPPER);
  cut(C::SCREEN, C::FRONT, q.front({{-50, 972, 0}, {380, 972, 0}, {648, 978, 15}, {602, 1120, -1}, {557, 1262, -1}, {545, 1286, 12}, {300, 1306, -1}, {-50, 1315, 0}}), 0, {}, 1, UPPER);
  // the black field of the side windows from its tip on the wing to the tip behind
  const C::Outline belt = q.side({{3652, 1071, 0}, {3525, 1062, 0}, {3299, 1031, 0}, {3001, 1005, 0}, {2547, 965, 0}, {1893, 919, 0}, {1650, 912, 0}, {1452, 922, 0}, {1348, 940, 0}, {1290, 968, 0}});
  cut(C::LAYER, C::SIDE, join({q.side({{1290, 968, 0}, {1467, 1042, 0}}), C::Outline(railF.begin() + 2, railF.end()), railR, q.side({{3618, 1196, -1}, {3754, 1149, -1}, {3806, 1124, 12}, {3780, 1105, 0}}), belt}), 0, band, 0);
  coarse(C::SIDE, q.side({{1290, 968, 0}, {2000, 1222, 0}, {2640, 1327, 0}, {3812, 1122, 0}, {3525, 1060, 0}, {2547, 965, 0}, {1452, 920, 0}}), band, 255);
  cut(C::PANE, C::SIDE, q.side({{1610, 938, 10}, {1660, 1040, 0}, {1720, 1126, 10}, {1954, 1189, 0}, {2142, 1246, 0}, {2330, 1281, 0}, {2509, 1295, 12}, {2500, 972, 10}, {1893, 932, 0}}), -.003f);
  cut(C::PANE, C::SIDE, q.side({{2670, 1305, 12}, {2897, 1305, 0}, {3080, 1286, 0}, {3240, 1257, 10}, {3302, 1040, 10}, {3001, 1016, 0}, {2704, 988, 10}}), -.003f, shade);
  cut(C::PANE, C::SIDE, q.side({{3540, 1204, 0}, {3640, 1168, 0}, {3770, 1122, 10}, {3672, 1090, 0}}), -.003f, shade, 0);
  // the handle of the rear door stands in the black post behind its window
  cut(C::LAYER, C::SIDE, q.side({{3322, 1240, 0}, {3500, 1206, 0}, {3622, 1080, 0}, {3352, 1050, 0}}), 0, satin, 0);
  cut(C::LAYER, C::SIDE, q.side({{3392, 1190, 0}, {3480, 1172, 0}, {3590, 1086, 0}, {3452, 1078, 0}}), .012f, gloss, 0);
  {  // from far off the windows of each side are one dark field
    const Finish dark = S(0x10161a, M_METAL, .07f, 0, .30f);
    c.cut.push_back({C::LAYER, C::SIDE, q.side({{1290, 968, 0}, {1965, 1206, 0}, {2460, 1316, 0}, {2911, 1326, 0}, {3251, 1281, 0}, {3806, 1122, 0}, {2547, 965, 0}, {1893, 919, 0}}), 0, dark, {}, {}, 2, 0, 255, 2});
  }
  cut(C::LAYER, C::BACK, q.front({{-50, 1076, 0}, {300, 1072, 0}, {522, 1060, 0}, {530, 1100, 0}, {506, 1186, 0}, {502, 1300, 0}, {300, 1322, -1}, {-50, 1330, 0}}), 0, band, 2, UPPER);
  cut(C::SCREEN, C::BACK, q.front({{-50, 1100, 0}, {300, 1096, 0}, {478, 1086, 15}, {472, 1180, 0}, {462, 1258, 20}, {300, 1280, -1}, {-50, 1288, 0}}), 0, shade, 1, UPPER);
  // ---- the nose ----
  cut(C::LAYER, C::CORNER_F, q.corner({{20, 641, -60, 0}, {42, 641, 200, 0}, {82, 645, 330, 0}, {116, 594, 366, 0}, {92, 584, 300, 0}, {60, 570, 190, 0}, {40, 567, -60, 0}}), -.020f, gloss, 0, TUB);  // the black gap between the lamps
  c.grille.push_back({C::FRONT, q.front({{100, 630, 0}, {318, 632, 0}, {350, 594, 0}, {288, 588, 0}, {100, 578, 0}}), C::Grille::SLATS, .018f, .0026f, -.008f, S(0x26282b, M_PLAIN, .35f)});
  // the lamps: a dark hook round a tongue of painted metal, with a white line of light along the tongue
  {
    const C::Outline o = q.corner({{668, 816, 770, 0}, {505, 804, 705, 0}, {340, 773, 595, 0}, {205, 744, 485, 0}, {230, 740, 503, 0}, {345, 757, 620, 0}, {420, 779, 726, 0}, {385, 749, 724, 0}, {350, 726, 711, 0}, {285, 696, 647, 0}, {170, 664, 491, 0}, {84, 641, 330, 0}, {116, 592, 366, 0}, {190, 604, 537, 0}, {300, 627, 673, 0}, {395, 654, 773, 0}, {430, 674, 780, 0}, {500, 744, 782, 0}, {600, 799, 768, 0}});
    c.cut.push_back({C::LAMP, C::CORNER_F, o, .045f, clear, S(0x1d2023, M_METAL, .30f, 0, .30f), S(0x23272a, M_METAL, .16f, 0, .25f), 0, 0, TUB});
    plain(C::CORNER_F, q.corner({{668, 816, 770, 0}, {505, 804, 705, 0}, {330, 762, 612, 0}, {420, 779, 726, 0}, {350, 726, 711, 0}, {170, 664, 491, 0}, {20, 641, -60, 0}, {40, 567, -60, 0}, {116, 592, 366, 0}, {395, 654, 773, 0}}), S(0x1b1e21, M_METAL, .16f, 0, .25f), TUB);
    const Finish guide = S(0xe9eef2, M_PLAIN, .12f, .12f);
    cut(C::LAYER, C::CORNER_F, q.corner({{250, 750, 520, 0}, {436, 793, 727, 0}, {442, 784, 740, 0}, {402, 745, 737, 0}, {362, 718, 722, 0}, {298, 688, 658, 0}, {190, 662, 512, 0}, {192, 670, 512, 0}, {287, 698, 647, 0}, {351, 728, 711, 0}, {386, 751, 724, 0}, {422, 782, 725, 0}, {250, 744, 520, 0}}), .0005f, guide, 0, TUB);
    coarse(C::CORNER_F, q.corner({{440, 793, 735, 0}, {362, 712, 724, 0}, {188, 663, 510, 0}, {350, 732, 711, 0}}), guide, TUB);
    cut(C::LAYER, C::CORNER_F, q.corner({{150, 640, 450, 0}, {230, 660, 560, 0}, {236, 646, 566, 0}, {154, 622, 455, 0}}), 0, S(0x6a7075, M_METAL, .3f, 0, .5f), 0, TUB);
    c.glow.push_back({LT_HEAD_R, C::CORNER_F, q.corner({{190, 655, 512, 0}, {290, 684, 650, 0}, {362, 712, 722, 0}, {402, 740, 737, 0}, {400, 690, 760, 0}, {330, 645, 700, 0}, {200, 616, 545, 0}}), 0xf4f7ff, .50f});
    c.glow.push_back({LT_IND_R, C::CORNER_F, q.corner({{446, 784, 742, 0}, {560, 800, 755, 0}, {505, 752, 775, 0}, {420, 690, 770, 0}, {402, 740, 737, 0}}), 0xff9a1e, .32f});
  }
  c.bulb.push_back({{q.x(352), .668f, .690f}, {.032f, .026f}, .045f, 0});
  c.bulb.push_back({{q.x(272), .645f, .612f}, {.026f, .020f}, .045f, 0});
  // the lower mouth: a black frame that ends in a blade on each side, a silver ring in it and slats behind
  cut(C::LAYER, C::CORNER_F, q.corner({{20, 412, -60, 0}, {26, 412, 100, 0}, {78, 386, 443, 0}, {110, 362, 535, 0}, {155, 325, 605, 0}, {205, 296, 665, 0}, {414, 289, 814, 0}, {405, 254, 808, 0}, {225, 188, 683, 0}, {60, 196, 300, 0}, {30, 200, -60, 0}}), 0, gloss, 0, TUB);
  cut(C::LAYER, C::FRONT, q.front({{-50, 375, 0}, {455, 373, 0}, {533, 352, 0}, {566, 322, 0}, {628, 243, 0}, {600, 203, 0}, {390, 184, 0}, {-50, 200, 0}}), .003f, S(0x9a9ea2, M_METAL, .35f, 0, .5f), 0, TUB);
  coarse(C::CORNER_F, q.corner({{20, 412, -60, 0}, {78, 386, 443, 0}, {205, 296, 665, 0}, {414, 289, 814, 0}, {405, 254, 808, 0}, {30, 225, -60, 0}}), gloss, TUB);
  cut(C::LAYER, C::FRONT, q.front({{-50, 366, 0}, {446, 362, 10}, {515, 345, 10}, {535, 305, 10}, {466, 250, 10}, {-50, 257, 0}}), -.040f, black, 0, TUB);
  c.grille.push_back({C::FRONT, q.front({{-50, 366, 0}, {446, 362, 0}, {515, 345, 0}, {535, 305, 0}, {466, 250, 0}, {-50, 257, 0}}), C::Grille::SLATS, .024f, .0034f, -.010f, S(0x232527, M_PLAIN, .35f)});
  // ---- the tail ----
  cut(C::LAYER, C::CORNER_B, q.corner({{4504, 1090, -60, 0}, {4418, 1092, 526, 0}, {4430, 1040, 536, 0}, {4413, 999, 655, 10}, {4396, 955, 684, -1}, {4371, 916, 706, -1}, {4360, 838, 730, -1}, {4336, 704, 784, 0}, {4352, 742, 742, 0}, {4376, 800, 702, -1}, {4396, 850, 676, -1}, {4424, 871, 630, 0}, {4478, 870, 540, 0}, {4502, 872, -60, 0}}), 0, gloss, 0, TUB | UPPER);  // the black panel across it that ends in a claw at each corner
  plain(C::CORNER_B, q.corner({{4504, 1090, -60, 0}, {4448, 1072, 530, 0}, {4413, 999, 655, 0}, {4371, 916, 706, 0}, {4336, 704, 784, 0}, {4410, 862, 660, 0}, {4502, 872, -60, 0}}), gloss, TUB | UPPER);
  cut(C::LAYER, C::BACK, q.front({{-50, 965, 0}, {654, 961, 0}, {679, 924, 0}, {528, 932, 0}, {432, 932, 0}, {358, 947, 0}, {-50, 948, 0}}), .0005f, S(0xb8161c, M_PLAIN, .10f), 1, TUB);
  cut(C::LAYER, C::BACK, q.front({{-50, 1064, 0}, {165, 1062, 0}, {172, 1050, 0}, {-50, 1052, 0}}), 0, S(0x6a1014, M_PLAIN, .12f), 0, TUB);
  c.cut.push_back({C::LAMP, C::BACK, q.front({{543, 914, 0}, {688, 903, 0}, {698, 877, 0}, {543, 884, 0}}), .008f, S(0xc2ccd2, M_PANE, .06f, 0, .10f), S(0x9da5ab, M_METAL, .30f, 0, .6f), S(0x8d9498, M_METAL, .2f, 0, .3f), 0, 0, TUB});
  cut(C::LAYER, C::BACK, q.front({{-50, 890, 0}, {500, 888, 0}, {500, 882, 0}, {-50, 884, 0}}), .003f, bright, 0);
  c.glow.push_back({LT_TAIL, C::BACK, q.front({{-50, 964, 0}, {653, 960, 0}, {677, 925, 0}, {528, 933, 0}, {432, 933, 0}, {358, 948, 0}, {-50, 949, 0}}), 0xd81418, .12f});
  c.glow.push_back({LT_BRAKE, C::BACK, q.front({{430, 961, 0}, {653, 959, 0}, {677, 926, 0}, {432, 934, 0}}), 0xff2214, .34f});
  c.glow.push_back({LT_BRAKE, C::BACK, q.front({{-50, 1064, 0}, {165, 1062, 0}, {172, 1050, 0}, {-50, 1052, 0}}), 0xff2214, .30f});
  c.glow.push_back({LT_IND_R, C::BACK, q.front({{543, 913, 0}, {687, 902, 0}, {697, 878, 0}, {543, 885, 0}}), 0xff9a1e, .34f});
  c.tailAt = {q.x(4440), .94f, .62f};
  // the black apron with the plate in it and the slim reflectors at its ends; in their inner ends the reversing lamp
  cut(C::LAYER, C::CORNER_B, q.corner({{4599, 541, -60, 0}, {4576, 540, 395, 0}, {4555, 505, 448, 0}, {4540, 424, 536, 0}, {4490, 430, 690, 0}, {4395, 390, 765, 0}, {4331, 332, 800, 0}, {4440, 341, 740, 0}, {4530, 343, 600, 0}, {4599, 326, -60, 0}}), 0, gloss, 1, TUB);
  cut(C::LAYER, C::BACK, q.front({{-50, 486, 0}, {249, 485, 0}, {300, 465, 0}, {337, 419, 0}, {390, 358, 0}, {380, 342, 0}, {-50, 336, 0}}), -.012f, satin, 0, TUB);
  cut(C::LAYER, C::CORNER_B, q.corner({{4540, 424, 536, 0}, {4485, 433, 700, 0}, {4420, 430, 752, 0}, {4400, 414, 763, 0}, {4480, 404, 700, 0}, {4530, 389, 570, 0}}), .001f, S(0xa81a1c, M_PLAIN, .12f), 0, TUB);
  cut(C::LAYER, C::CORNER_B, q.corner({{4538, 421, 545, 0}, {4505, 425, 640, 0}, {4508, 402, 640, 0}, {4530, 395, 575, 0}}), .001f, S(0x8d9498, M_METAL, .2f, 0, .4f), 0, TUB);
  c.glow.push_back({LT_REV, C::CORNER_B, q.corner({{4538, 420, 548, 0}, {4506, 424, 636, 0}, {4508, 403, 636, 0}, {4530, 396, 578, 0}}), 0xf4f8ff, .25f});
  // ---- the sides ----
  c.dish = {{{q.x(2385), .838f}, {.085f, .046f}, .018f}};
  cut(C::LAYER, C::SIDE, q.side({{2250, 834, 0}, {2264, 848, 0}, {2496, 860, 0}, {2514, 846, 0}, {2500, 830, 0}, {2264, 818, 0}}), .014f, paint, 0, TUB);
  c.cut.push_back({C::SEAM, C::SIDE, q.side({{3800, 1010, 15}, {3980, 1003, 20}, {4030, 888, 20}, {3920, 870, 20}, {3842, 912, -1}}), 0, {}, {}, {}, 0, -1, TUB});
  // ---- fitted to it ----
  c.mirror = {q.x(1690), .985f, .752f}, c.mirrorHalf = {.080f, .062f, .098f}, c.mirrorF = gloss;
  c.plateF = {.470f, .020f}, c.plateR = {.407f, .010f}, c.plateOnR = VP_BUMP_R;
  c.badgeF = {.690f, .006f}, c.badgeR = {1.008f, .004f}, c.badge = {.050f, .032f};
  c.aerial = {0, 0, 9};
  c.wiper = {{C::FRONT, {-.60f, .966f}, {-.58f, .982f}, {.02f, .984f}}, {C::FRONT, {.06f, .966f}, {.08f, .982f}, {.56f, .984f}}};
  c.stud = {{{q.x(3440), .018f, 0}, {.085f, .030f, .012f}, gloss, C::SEAM}};
  {
    C::Rim w;  // the European wheel: five bright arms that grow wider to the rim, beside each a bent one, all on black
    w.rim = .755f, w.n = 10, w.nuts = 5, w.in = .045f, w.out = .070f, w.f = S(0xaab0b4, M_METAL, .20f, 0, .9f), w.cap = S(0x17181a, M_PLAIN, .3f);
    w.face = [w](Mesh &o, float rr, float h) {
      Pen k(&o);
      k.hy = 0;
      const Finish side = S(0x101113, M_PLAIN, .35f);
      k.m.st = side;
      k.turn({0, 0, 0}, {0, 0, 1}, {{rr * .30f, h * .46f}, {rr * .27f, h * .74f}, {rr * .20f, h * .80f}, {rr * .15f, h * .72f}, {.001f, h * .72f}}, 20);
      auto strip = [&](float a0, float r0, float a1, float r1, float w0, float w1, float z0, float z1, float deep, Finish f, float up) {
        const vec3 p0 = vec3{cosf(a0), sinf(a0), 0} * (rr * r0), p1 = vec3{cosf(a1), sinf(a1), 0} * (rr * r1), d = norm(p1 - p0), t{-d.y, d.x, 0};
        k.m.st = f;
        if (deep > 0)
          k.grid({0, 1}, {-1, -.7f, .7f, 1}, [&](float u, float v) { return lerp(p0, p1, u) + t * (v * rr * lerp(w0, w1, u)) + vec3{0, 0, h * lerp(z0, z1, u) - (fabsf(v) > .8f ? h * deep : 0)}; });
        else
          k.grid({0, 1}, {-1, 1}, [&](float u, float v) { return lerp(p0, p1, u) + t * (v * rr * lerp(w0, w1, u)) + vec3{0, 0, h * lerp(z0, z1, u) + up}; });
      };
      for (int i = 0; i < 5; i++) {
        const float mid = TAU * i / 5 + PI / 2, g = .50f, e = .585f;  // the arm; the bend and the end of the one beside it, which grows out of its foot
        strip(mid, .14f, mid, .66f, .075f, .060f, .77f, .82f, .40f, side, 0);
        strip(mid, .62f, mid, .98f, .058f, .105f, .81f, .87f, .40f, side, 0);
        strip(mid + .10f, .30f, mid + g, .79f, .070f, .050f, .74f, .83f, .40f, side, 0);
        strip(mid + g, .77f, mid + e, .98f, .050f, .060f, .82f, .87f, .40f, side, 0);
        strip(mid, .15f, mid, .62f, .016f, .034f, .79f, .84f, 0, w.f, .001f);
        strip(mid, .62f, mid, .975f, .034f, .082f, .84f, .90f, 0, w.f, .001f);
        strip(mid + .16f, .44f, mid + g, .79f, .018f, .024f, .79f, .85f, 0, w.f, .001f);
        strip(mid + g, .78f, mid + e, .975f, .024f, .040f, .85f, .90f, 0, w.f, .001f);
        for (int j = 0; j < 3; j++)  // both run on along the rim, thinner and thinner
          for (float s : {mid - .05f, mid + e - .03f}) strip(s - j * .12f, .952f, s - (j + 1) * .12f, .952f, .024f - j * .007f, .017f - j * .007f, .90f, .90f, 0, w.f, .001f);
      }
      for (int i = 0; i < 5; i++) {
        const float a = TAU * i / 5 - PI / 2;
        const vec3 p{cosf(a) * rr * .20f, sinf(a) * rr * .20f, h * .76f};
        k.m.st = S(0x8a8e92, M_METAL, .25f, 0, .9f);
        k.m.cyl(p, p + vec3{0, 0, .010f}, .010f, .008f, 6);
      }
      k.m.st = w.cap;
      k.turn({0, 0, 0}, {0, 0, 1}, {{rr * .115f, h * .70f}, {rr * .115f, h * .84f}, {rr * .10f, h * .87f}, {.001f, h * .88f}}, 14);
    };
    c.rims = {w};
  }
  // ---- inside ----
  auto &i = c.cabin;
  i.helm = {.470f, .885f, -.37f}, i.helmR = .183f, i.helmTilt = .42f;
  i.floor = .215f, i.firewall = .98f;
  i.dash = {{1.13f, .945f}, {.90f, .950f}, {.71f, .935f}, {.655f, .905f}, {.640f, .845f}, {.655f, .775f}, {.690f, .700f}, {.75f, .620f}, {.85f, .540f}};
  i.brow = 2;
  i.belt = .95f;
  i.rear = {-.80f, .54f, 0};
  i.shelf = .925f, i.shelfX0 = -1.16f, i.shelfX1 = -2.02f;
  i.dashF = S(0x1c1d20, M_PLAIN, .8f), i.dashLow = S(0x25272a, M_PLAIN, .75f), i.seat = S(0x17181a, M_PLAIN, .7f), i.seatMid = S(0x232528, M_CLOTH, .9f), i.door = S(0x1e2023, M_PLAIN, .8f), i.pillar = S(0xb4b3ad, M_PLAIN, .85f), i.roof = S(0xc2c1ba, M_CLOTH, .95f),
  i.carpet = S(0x141517, M_CLOTH, .95f), i.strip = S(0x3a3d41, M_METAL, .42f, 0, .45f);
  i.strip = {}, i.strip.col = {0, 0, 0};
  i.lever = C::Cabin::NO_LEVER, i.vents = i.radio = false;
  i.screen = {.630f, .955f, .152f, .088f};
  i.dials = false;
  c.more = priusInside;
  c.paints = {0xb9c4bd, 0xa9b9c4, 0xc9cbc9, 0xe8e9e6, 0x7a1f24, 0x3c4a5e, 0xc7a53a, 0x14161a};
  return c;
}
#endif
