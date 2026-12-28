// BYD Seal of 2023, the electric saloon, beside the older shape of the game (VK_SEAL), whose driving, sound and places it has. How such a file is made up: see cars_table.inc.
#ifdef KIT_CAR
KIT_CAR(VK_SEALN, "BYD Seal (new)", VK_SEAL, "A SEAL", 5, false, 0, .5f, sealShape,
        {2.40f, .60f, .9375f}, .80f, .347f, .235f, 1.515f, -1.405f, .8113f, 2080, 230, 50, 1.10f, 1.05f, .60f, .42f, 0, 5, {-.02f, .50f, -.39f}, {.15f, 0, -1.6f}, 45000)
#else
// Length, width, height, axles and tyres from the maker's list; the rest off four photos whose cameras were solved together. Mm: from the nose, as measured.
static void sealInside(CarKit &k, CarModel &o, int lod, Mesh *) {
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
  // the instruments: a slim curved screen that stands on the dashboard behind the steering wheel
  {
    const float x = .700f, y = 1.000f, z = C.helm.z;
    p.m.st = black;
    p.m.roundBox({x + .022f, y - .010f, z}, {.022f, .058f, .150f}, .012f);
    p.m.st = gloss;
    p.m.box({x - .001f, y, z}, {.001f, .044f, .136f});
    p.m.st = S(0x9fb4c8, M_PLAIN, .3f, .25f);
    p.m.box({x - .0025f, y + .006f, z}, {.0006f, .014f, .016f});
    p.m.box({x - .0025f, y - .022f, z - .080f}, {.0006f, .002f, .036f});
    p.m.box({x - .0025f, y - .022f, z + .080f}, {.0006f, .002f, .036f});
    p.m.st = blue;
    p.m.box({x - .0025f, y + .016f, z - .084f}, {.0006f, .002f, .028f});
  }
  // one wave of dark trim across the whole front with the vents in it, a thread of light and a thread of metal along it
  patch(.19f, z1, b + 1.10f, b + 1.55f, .006f, dark, 4);
  patch(-z1, C.helm.z - .13f, b + 1.10f, b + 1.55f, .006f, dark, 3);
  patch(-.175f, .175f, b + 1.10f, b + 1.55f, .006f, dark, 3);
  patch(.19f, z1, b + 1.02f, b + 1.07f, .008f, blue, 4);
  patch(-z1, C.helm.z - .13f, b + 1.02f, b + 1.07f, .008f, blue, 3);
  patch(-z1, z1, b + 1.62f, b + 1.72f, .010f, silver, 7);
  for (float z : {-z1 + .10f, -.085f, .085f, z1 - .10f})
    for (int i = 0; i < 2; i++) patch(z - .075f, z + .075f, b + 1.22f + i * .15f, b + 1.25f + i * .15f, .012f, S(0x4a4e52, M_PLAIN, .4f), 1);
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
static CarShape sealShape() {
  typedef CarShape C;
  CarShape c;
  const C::Mm q{4800};
  // 10 lines along the car: underside, lip, five up the door, the shoulder, over it, and the edge of glass, bonnet and boot lid
  auto rib = [&](float x, float z, C::Line p) { c.rib.push_back({{q.x(x), z * .001f}, p}); };
  c.plan = q.line({{0, 0}, {14, 200}, {58, 360}, {135, 515}, {220, 660}, {300, 775}, {385, 855}, {490, 902}, {640, 928}, {885, 937}, {1300, 937}, {2000, 935}, {2600, 935}, {3300, 937}, {3800, 937}, {4000, 932}, {4160, 914}, {4310, 884}, {4440, 834}, {4545, 755}, {4612, 655}, {4660, 535}, {4715, 400}, {4762, 250}, {4785, 120}, {4792, 0}});
  rib(0, 0, {{0.165f, 0.070f}, {0.212f, 0.022f}, {0.300f, 0.006f}, {0.430f, 0}, {0.548f, 0.028f}, {0.606f, 0.072f}, {0.631f, 0.090f}, {0.645f, 0.103f}, {0.651f, 0.110f}, {0.657f, 0.116f}});
  rib(58, 360, {{0.165f, 0.045f}, {0.212f, 0.013f}, {0.300f, 0.002f}, {0.430f, 0.001f}, {0.545f, 0.016f}, {0.601f, 0.047f}, {0.630f, 0.054f}, {0.646f, 0.060f}, {0.654f, 0.063f}, {0.660f, 0.067f}});
  rib(135, 515, {{0.165f, 0.048f}, {0.212f, 0.013f}, {0.300f, 0.002f}, {0.430f, 0.002f}, {0.545f, 0.002f}, {0.604f, 0.018f}, {0.638f, 0.030f}, {0.658f, 0.051f}, {0.672f, 0.063f}, {0.680f, 0.071f}});
  rib(220, 660, {{0.165f, 0.052f}, {0.212f, 0.014f}, {0.300f, 0.002f}, {0.430f, 0.002f}, {0.545f, -0.006f}, {0.615f, 0.001f}, {0.662f, 0.020f}, {0.695f, 0.055f}, {0.719f, 0.098f}, {0.728f, 0.123f}});
  rib(300, 775, {{0.165f, 0.058f}, {0.212f, 0.014f}, {0.300f, 0.002f}, {0.430f, 0.002f}, {0.554f, 0.011f}, {0.634f, 0.034f}, {0.690f, 0.065f}, {0.729f, 0.092f}, {0.754f, 0.147f}, {0.765f, 0.183f}});
  rib(385, 855, {{0.164f, 0.069f}, {0.213f, 0.016f}, {0.300f, 0.004f}, {0.430f, 0.002f}, {0.558f, 0.012f}, {0.647f, 0.036f}, {0.713f, 0.070f}, {0.755f, 0.105f}, {0.777f, 0.160f}, {0.787f, 0.190f}});
  rib(489, 902, {{0.161f, 0.088f}, {0.214f, 0.019f}, {0.300f, 0.007f}, {0.430f, 0.002f}, {0.560f, 0.012f}, {0.657f, 0.031f}, {0.734f, 0.055f}, {0.774f, 0.074f}, {0.791f, 0.121f}, {0.805f, 0.176f}});
  rib(565, 919, {{0.159f, 0.092f}, {0.214f, 0.022f}, {0.300f, 0.009f}, {0.430f, 0.002f}, {0.560f, 0.011f}, {0.658f, 0.027f}, {0.745f, 0.046f}, {0.786f, 0.062f}, {0.802f, 0.108f}, {0.818f, 0.175f}});
  rib(639, 928, {{0.157f, 0.094f}, {0.212f, 0.027f}, {0.300f, 0.011f}, {0.430f, 0.002f}, {0.560f, 0.009f}, {0.659f, 0.021f}, {0.752f, 0.037f}, {0.799f, 0.058f}, {0.815f, 0.104f}, {0.831f, 0.173f}});
  rib(724, 934, {{0.155f, 0.097f}, {0.210f, 0.032f}, {0.300f, 0.013f}, {0.430f, 0.002f}, {0.560f, 0.006f}, {0.660f, 0.014f}, {0.759f, 0.028f}, {0.813f, 0.056f}, {0.831f, 0.101f}, {0.846f, 0.156f}});
  rib(885, 937, {{0.151f, 0.099f}, {0.206f, 0.042f}, {0.300f, 0.016f}, {0.430f, 0.003f}, {0.560f, 0.002f}, {0.660f, 0.006f}, {0.770f, 0.016f}, {0.836f, 0.052f}, {0.859f, 0.096f}, {0.869f, 0.135f}});
  rib(1055, 938, {{0.150f, 0.100f}, {0.206f, 0.045f}, {0.300f, 0.019f}, {0.430f, 0.005f}, {0.560f, 0.007f}, {0.660f, 0.008f}, {0.779f, 0.011f}, {0.855f, 0.046f}, {0.883f, 0.090f}, {0.893f, 0.124f}});
  rib(1250, 937, {{0.150f, 0.100f}, {0.219f, 0.039f}, {0.300f, 0.022f}, {0.430f, 0.017f}, {0.560f, 0.017f}, {0.660f, 0.012f}, {0.786f, 0.007f}, {0.869f, 0.037f}, {0.905f, 0.081f}, {0.917f, 0.121f}});
  rib(1375, 937, {{0.150f, 0.100f}, {0.228f, 0.035f}, {0.300f, 0.024f}, {0.430f, 0.024f}, {0.560f, 0.023f}, {0.660f, 0.014f}, {0.789f, 0.005f}, {0.874f, 0.030f}, {0.917f, 0.071f}, {0.966f, 0.147f}});
  rib(1482, 937, {{0.151f, 0.100f}, {0.233f, 0.034f}, {0.300f, 0.024f}, {0.430f, 0.026f}, {0.560f, 0.024f}, {0.660f, 0.014f}, {0.790f, 0.004f}, {0.878f, 0.025f}, {0.924f, 0.065f}, {0.957f, 0.105f}});
  rib(1933, 935, {{0.152f, 0.100f}, {0.243f, 0.034f}, {0.308f, 0.023f}, {0.434f, 0.026f}, {0.564f, 0.024f}, {0.666f, 0.013f}, {0.798f, 0.001f}, {0.888f, 0.016f}, {0.939f, 0.058f}, {0.981f, 0.090f}});
  rib(2583, 935, {{0.155f, 0.100f}, {0.250f, 0.034f}, {0.320f, 0.020f}, {0.440f, 0.026f}, {0.570f, 0.022f}, {0.680f, 0.010f}, {0.811f, 0}, {0.901f, 0.010f}, {0.962f, 0.052f}, {1.011f, 0.094f}});
  rib(3000, 936, {{0.157f, 0.100f}, {0.242f, 0.037f}, {0.315f, 0.018f}, {0.440f, 0.021f}, {0.570f, 0.014f}, {0.688f, 0.005f}, {0.831f, 0}, {0.915f, 0.008f}, {0.976f, 0.049f}, {1.036f, 0.098f}});
  rib(3380, 937, {{0.159f, 0.100f}, {0.235f, 0.040f}, {0.310f, 0.016f}, {0.440f, 0.014f}, {0.570f, 0.007f}, {0.690f, 0.003f}, {0.838f, 0.001f}, {0.919f, 0.009f}, {0.988f, 0.050f}, {1.056f, 0.105f}});
  rib(3600, 938, {{0.162f, 0.099f}, {0.237f, 0.033f}, {0.314f, 0.013f}, {0.440f, 0.007f}, {0.570f, 0.004f}, {0.690f, 0.006f}, {0.822f, 0.008f}, {0.912f, 0.018f}, {0.994f, 0.071f}, {1.078f, 0.132f}});
  rib(3780, 937, {{0.172f, 0.093f}, {0.240f, 0.025f}, {0.320f, 0.010f}, {0.440f, 0.004f}, {0.570f, 0.002f}, {0.690f, 0.008f}, {0.812f, 0.015f}, {0.911f, 0.031f}, {1.006f, 0.100f}, {1.104f, 0.172f}});
  rib(3944, 935, {{0.184f, 0.085f}, {0.242f, 0.021f}, {0.322f, 0.010f}, {0.444f, 0.004f}, {0.573f, 0.001f}, {0.691f, 0.008f}, {0.812f, 0.022f}, {0.914f, 0.046f}, {1.022f, 0.130f}, {1.119f, 0.217f}});
  rib(4090, 923, {{0.194f, 0.078f}, {0.244f, 0.019f}, {0.323f, 0.011f}, {0.452f, 0.004f}, {0.580f, 0.000f}, {0.694f, 0.007f}, {0.814f, 0.028f}, {0.919f, 0.048f}, {1.022f, 0.126f}, {1.114f, 0.249f}});
  rib(4256, 897, {{0.203f, 0.071f}, {0.247f, 0.018f}, {0.324f, 0.012f}, {0.460f, 0.004f}, {0.588f, 0}, {0.696f, 0.006f}, {0.833f, 0.033f}, {0.929f, 0.048f}, {1.022f, 0.117f}, {1.102f, 0.264f}});
  rib(4439, 834, {{0.209f, 0.067f}, {0.253f, 0.019f}, {0.329f, 0.016f}, {0.460f, 0.007f}, {0.595f, 0}, {0.696f, 0.007f}, {0.868f, 0.041f}, {0.953f, 0.060f}, {1.007f, 0.100f}, {1.083f, 0.254f}});
  rib(4545, 755, {{0.213f, 0.064f}, {0.259f, 0.020f}, {0.333f, 0.021f}, {0.460f, 0.012f}, {0.599f, 0}, {0.696f, 0.008f}, {0.867f, 0.032f}, {0.964f, 0.047f}, {1.003f, 0.078f}, {1.069f, 0.209f}});
  rib(4612, 655, {{0.216f, 0.061f}, {0.262f, 0.020f}, {0.335f, 0.022f}, {0.460f, 0.014f}, {0.600f, 0}, {0.696f, 0.008f}, {0.869f, 0.033f}, {0.965f, 0.047f}, {1.002f, 0.062f}, {1.045f, 0.122f}});
  rib(4660, 535, {{0.219f, 0.059f}, {0.265f, 0.020f}, {0.337f, 0.022f}, {0.460f, 0.014f}, {0.600f, -0.000f}, {0.696f, 0.008f}, {0.874f, 0.035f}, {0.965f, 0.050f}, {1.005f, 0.057f}, {1.032f, 0.063f}});
  rib(4715, 400, {{0.221f, 0.056f}, {0.267f, 0.019f}, {0.338f, 0.021f}, {0.460f, 0.013f}, {0.600f, -0.002f}, {0.696f, 0.008f}, {0.883f, 0.036f}, {0.966f, 0.050f}, {1.010f, 0.056f}, {1.033f, 0.059f}});
  rib(4762, 250, {{0.224f, 0.054f}, {0.269f, 0.018f}, {0.339f, 0.018f}, {0.460f, 0.010f}, {0.600f, -0.004f}, {0.696f, 0.008f}, {0.893f, 0.036f}, {0.968f, 0.049f}, {1.019f, 0.055f}, {1.044f, 0.064f}});
  rib(4792, 0, {{0.225f, 0.052f}, {0.270f, 0.014f}, {0.340f, 0.010f}, {0.460f, 0.002f}, {0.600f, -0.008f}, {0.696f, 0.007f}, {0.897f, 0.042f}, {0.970f, 0.054f}, {1.024f, 0.060f}, {1.050f, 0.072f}});
  c.arch[0] = {.385f, .345f, .004f, .05f};
  c.arch[1] = {.385f, .345f, .004f, .05f};
  auto post = [&](float x0, float h0, float z0, float x1, float h1, float z1, float bow, bool free) { c.post.push_back({{q.x(x0), h0 * .001f, z0 * .001f}, {q.x(x1), h1 * .001f, z1 * .001f}, bow, free}); };
  post(1250, 995, 0, 2110, 1366, 0, .5f, true);
  post(1285, 985, 380, 2118, 1363, 330, .5f, true);
  post(1376, 966, 790, 2126, 1352, 636, .2f, false);
  post(1650, 965, 838, 2300, 1370, 630, .8f, false);
  post(2050, 987, 845, 2480, 1390, 622, 1, false);
  post(2583, 1011, 841, 2700, 1400, 614, 1, false);
  post(3050, 1039, 838, 2980, 1394, 604, 1, false);
  post(3500, 1070, 820, 3230, 1370, 582, .9f, false);
  post(3850, 1112, 744, 3400, 1346, 548, .6f, false);
  post(4255, 1094, 622, 3514, 1330, 502, .3f, false);
  post(4350, 1093, 350, 3478, 1380, 290, .2f, true);
  post(4395, 1092, 0, 3462, 1391, 0, .2f, true);
  c.side0 = 2, c.side1 = 9;
  c.bend = {{0, 0}, {.25f, .010f}, {.5f, .017f}, {.75f, .014f}, {1, 0}};
  c.crest = q.line({{2110, 1366}, {2300, 1405}, {2527, 1433}, {2729, 1443}, {2950, 1442}, {3134, 1434}, {3330, 1412}, {3462, 1391}});
  c.round = 4;
  c.bonnet = q.line({{116, 657}, {160, 700}, {222, 752}, {317, 806}, {500, 870}, {700, 917}, {885, 948}, {1100, 975}, {1225, 988}});
  c.corner = q.x(548);
  c.bonnetRound = 2.4f;
  c.cowl = {{0, q.x(1225)}, {.35f, q.x(1255)}, {.60f, q.x(1310)}, {.78f, q.x(1372)}};
  c.deck = q.line({{4410, 1090}, {4500, 1080}, {4600, 1067}, {4720, 1050}});
  c.cornerR = q.x(4560);
  c.deckRound = 4;
  c.deckFront = {{0, q.x(4410)}, {.35f, q.x(4362)}, {.55f, q.x(4292)}, {.622f, q.x(4262)}};

  // ---- finishes ----
  const Finish paint = S(0xffffff, M_CARPAINT, .32f), black = S(0x0a0b0c, M_PLAIN, .9f), band = S(0x0b0c0e, M_PLAIN, .10f), satin = S(0x1b1c1f, M_PLAIN, .50f), gloss = S(0x0c0d0f, M_PLAIN, .12f), clear = S(0x9aa3a8, M_PANE, .05f, 0, .06f), shade = S(0x1a2022, M_PANE, .06f, 0, .62f);
  const int TUB = CarKit::TUB, UPPER = CarKit::UPPER;
  auto cut = [&](C::What w, C::From f, C::Outline p, float a = 0, Finish top = {}, int far = 1, int sheets = 255) { c.cut.push_back({w, f, p, a, top, {}, {}, far, 0, sheets}); };
  auto coarse = [&](C::From f, C::Outline p, Finish top, int sheets) { c.cut.push_back({C::LAYER, f, p, 0, top, {}, {}, 1, 0, sheets, 1}); };  // only from farther off, with few corners
  auto plain = [&](C::From f, C::Outline p, Finish top, int sheets) { c.cut.push_back({C::LAYER, f, p, 0, top, {}, {}, 2, 0, sheets, 1}); };  // the same down to the far version
  // ---- moving parts ----
  const C::Outline railF = q.side({{1484, 957, 0}, {1622, 1064, -1}, {1786, 1165, -1}, {2020, 1262, -1}, {2267, 1337, -1}, {2502, 1366, -1}, {2700, 1373, 0}}), railR = q.side({{2700, 1373, 0}, {3033, 1366, -1}, {3296, 1341, -1}, {3580, 1290, 0}}),
                   split = q.side({{2583, 1011, 0}, {2562, 850, -1}, {2550, 600, -1}, {2553, 292, 0}});
  auto join = [](std::initializer_list<C::Outline> l) {
    C::Outline o;
    for (auto &a : l)
      for (auto &p : a)
        if (o.empty() || len(vec2{p.x - o.back().x, p.y - o.back().y}) > 1e-5f) o.push_back(p);
    return o;
  };
  cut(C::DOOR_F, C::SIDE, join({railF, split, q.side({{1897, 268, 0}, {1455, 252, 12}, {1446, 500, -1}, {1446, 800, -1}})}));
  cut(C::DOOR_R, C::SIDE, join({railR, q.side({{3590, 1064, 0}, {3664, 959, 25}, {3561, 808, -1}, {3412, 589, -1}, {3271, 411, -1}, {3170, 310, -1}, {3085, 262, 0}, {2891, 279, -1}, {2724, 292, 0}}), C::Outline(split.rbegin(), split.rend())}));
  cut(C::BONNET, C::TOP, {});
  cut(C::GATE, C::TOP, {});
  cut(C::GATE, C::BACK, q.front({{-50, 675, 0}, {124, 673, 0}, {317, 661, 0}, {483, 660, 20}, {546, 670, 20}, {621, 860, 0}, {621, 965, 0}, {609, 1013, 0}, {609, 1200, 0}, {-50, 1200, 0}}), 0, {}, 1, TUB);
  cut(C::BUMP_F, C::CORNER_F, q.corner({{703, 651, 925, 0}, {610, 641, 908, 0}, {434, 637, 848, 0}, {447, 690, 834, 0}, {365, 684, 757, 0}, {283, 678, 685, 0}, {165, 655, 447, 0}, {134, 656, 384, 0}, {130, 1000, 380, 0}, {-50, 1000, -100, 0}, {-50, 100, -100, 0}, {620, 100, 910, 0}, {640, 610, 910, 0}}), 0, {}, 1, TUB);
  cut(C::BUMP_R, C::CORNER_B, q.corner({{4060, 580, 922, 0}, {4122, 687, 914, 0}, {4274, 901, 851, 0}, {4386, 864, 815, 0}, {4593, 860, 621, 0}, {4650, 670, 546, 0}, {4677, 660, 483, 0}, {4740, 661, 317, 0}, {4782, 675, 100, 0}, {4785, 675, -100, 0}, {4900, 100, -100, 0}, {4040, 100, 922, 0}}), 0, {}, 1, TUB);
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{498, 50, 0}, {495, 240, -1}, {506, 421, -1}, {549, 545, -1}, {630, 638, -1}, {767, 706, -1}, {907, 724, -1}, {1049, 694, -1}, {1168, 613, -1}, {1240, 494, -1}, {1275, 336, -1}, {1276, 50, 0}}), .50f, {}, {}, {}, 2});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{3398, 50, 0}, {3394, 240, -1}, {3410, 400, -1}, {3460, 526, -1}, {3572, 640, -1}, {3699, 706, -1}, {3803, 724, -1}, {3936, 697, -1}, {4058, 605, -1}, {4135, 473, -1}, {4172, 330, -1}, {4168, 50, 0}}), .50f, {}, {}, {}, 2});
  // ---- the glass ----
  // the whole roof between its two painted rails is dark glass
  cut(C::LAYER, C::TOP, C::Outline{{q.x(2100), 0, -.05f, 0}, {q.x(2100), 0, .598f, 0}, {q.x(2700), 0, .570f, 0}, {q.x(3100), 0, .548f, 0}, {q.x(3535), 0, .500f, 0}, {q.x(3510), 0, .300f, 0}, {q.x(3490), 0, -.05f, 0}}, 0, S(0x0b0d10, M_PLAIN, .07f), 2, UPPER | CarKit::ROOF);
  cut(C::LAYER, C::FRONT, q.front({{-50, 960, 0}, {500, 960, 0}, {776, 978, 0}, {708, 1160, -1}, {624, 1345, 10}, {300, 1364, -1}, {-50, 1368, 0}}), 0, band, 2, UPPER);
  cut(C::SCREEN, C::FRONT, q.front({{-50, 1010, 0}, {400, 1010, 0}, {724, 1012, 15}, {672, 1160, -1}, {600, 1318, 12}, {300, 1338, -1}, {-50, 1342, 0}}), 0, {}, 1, UPPER);
  const C::Outline belt = q.side({{3944, 1122, 14}, {3850, 1099, 0}, {3590, 1070, 0}, {3378, 1050, 0}, {2958, 1029, 0}, {2583, 1011, 0}, {2155, 993, 0}, {1720, 968, 0}, {1484, 957, 0}});
  cut(C::LAYER, C::SIDE, join({railF, railR, q.side({{3777, 1230, -1}, {3900, 1168, -1}}), belt}), 0, band, 0);
  coarse(C::SIDE, q.side({{1484, 957, 0}, {1786, 1165, 0}, {2267, 1337, 0}, {2700, 1373, 0}, {3296, 1341, 0}, {3700, 1258, 0}, {3946, 1124, 0}, {3378, 1050, 0}, {2583, 1011, 0}}), band, 255);
  cut(C::PANE, C::SIDE, q.side({{1660, 984, 10}, {1740, 1108, 0}, {1900, 1190, 0}, {2060, 1252, 0}, {2280, 1315, 0}, {2440, 1338, 0}, {2597, 1347, 12}, {2488, 1026, 10}, {2100, 1006, 0}}), -.003f);
  cut(C::PANE, C::SIDE, q.side({{2716, 1349, 12}, {3000, 1343, 0}, {3250, 1321, 0}, {3478, 1283, 12}, {3372, 1068, 10}, {2958, 1044, 0}, {2606, 1027, 10}}), -.003f, shade);
  cut(C::PANE, C::SIDE, q.side({{3600, 1258, 8}, {3706, 1228, 8}, {3672, 1096, 8}, {3500, 1078, 8}}), -.003f, shade, 0);
  cut(C::PANE, C::SIDE, q.side({{3730, 1220, 8}, {3840, 1170, 0}, {3905, 1130, 10}, {3840, 1112, 0}, {3694, 1098, 8}}), -.003f, shade, 0);
  {  // from far off the windows of each side are one dark field
    const Finish dark = S(0x10161a, M_METAL, .07f, 0, .30f);
    c.cut.push_back({C::LAYER, C::SIDE, q.side({{1484, 957, 0}, {2020, 1256, 0}, {2502, 1366, 0}, {3033, 1366, 0}, {3509, 1300, 0}, {3946, 1124, 0}, {2583, 1011, 0}}), 0, dark, {}, {}, 2, 0, 255, 2});
  }
  cut(C::LAYER, C::BACK, q.front({{-50, 1080, 0}, {400, 1080, 0}, {612, 1084, 0}, {619, 1100, 0}, {560, 1210, 0}, {512, 1352, 0}, {300, 1392, 0}, {-50, 1402, 0}}), 0, band, 2, UPPER);
  cut(C::SCREEN, C::BACK, q.front({{-50, 1108, 0}, {400, 1108, 0}, {572, 1112, 15}, {528, 1200, 0}, {472, 1302, 20}, {300, 1338, -1}, {-50, 1350, 0}}), 0, shade, 1, UPPER);
  // ---- the nose ----
  // each lamp: a dark pointed eye, and a dark band that runs down its outer end and turns inwards under it as a blade
  {
    c.cut.push_back({C::LAMP, C::CORNER_F, q.corner({{565, 786, 855, 0}, {552, 794, 842, 0}, {517, 794, 797, 0}, {419, 771, 632, 0}, {319, 754, 541, 0}, {229, 714, 475, 0}, {134, 656, 382, 0}, {165, 656, 445, 0}, {283, 679, 684, 0}, {429, 692, 817, 0}, {445, 688, 831, 0}, {408, 655, 821, 0}, {375, 637, 804, 0}, {333, 622, 768, 0}, {205, 612, 630, 0}, {206, 598, 642, 0}, {290, 603, 733, 0}, {390, 620, 824, 0}, {423, 645, 837, 0}, {498, 713, 854, 0}}), .045f, clear, S(0x1d2023, M_METAL, .30f, 0, .30f), S(0x23272a, M_METAL, .16f, 0, .25f), 0, 0, TUB});
    plain(C::CORNER_F, q.corner({{560, 794, 850, 0}, {419, 771, 632, 0}, {229, 714, 475, 0}, {134, 656, 382, 0}, {283, 679, 684, 0}, {445, 688, 831, 0}, {333, 622, 768, 0}, {205, 606, 634, 0}, {390, 616, 824, 0}}), S(0x1b1e21, M_METAL, .16f, 0, .25f), TUB);
    const Finish guide = S(0xe9eef2, M_PLAIN, .12f, .12f);
    cut(C::LAYER, C::CORNER_F, q.corner({{440, 706, 815, 0}, {365, 696, 752, 0}, {283, 690, 680, 0}, {165, 665, 446, 0}, {166, 659, 448, 0}, {284, 682, 684, 0}, {366, 688, 756, 0}, {442, 697, 822, 0}}), .0005f, guide, 0, TUB);
    coarse(C::CORNER_F, q.corner({{440, 708, 815, 0}, {283, 692, 680, 0}, {165, 666, 446, 0}, {166, 657, 448, 0}, {442, 695, 822, 0}}), guide, TUB);
    cut(C::LAYER, C::CORNER_F, q.corner({{330, 614, 768, 0}, {214, 606, 640, 0}, {216, 602, 648, 0}, {334, 609, 776, 0}}), .0005f, S(0x9aa0a5, M_METAL, .3f, 0, .5f), 0, TUB);
    c.glow.push_back({LT_HEAD_R, C::CORNER_F, q.corner({{190, 680, 470, 0}, {293, 732, 547, 0}, {389, 751, 628, 0}, {490, 760, 800, 0}, {450, 712, 815, 0}, {321, 696, 700, 0}, {200, 672, 530, 0}}), 0xf4f7ff, .50f});
    c.glow.push_back({LT_IND_R, C::CORNER_F, q.corner({{375, 634, 806, 0}, {333, 620, 770, 0}, {210, 610, 634, 0}, {210, 600, 644, 0}, {290, 605, 735, 0}, {385, 618, 822, 0}, {415, 645, 835, 0}}), 0xff9a1e, .32f});
  }
  c.bulb.push_back({{q.x(440), .738f, .760f}, {.034f, .020f}, .045f, 0});
  c.bulb.push_back({{q.x(335), .718f, .630f}, {.030f, .018f}, .045f, 0});
  // the ribbed pocket in each corner of the bumper
  cut(C::LAYER, C::CORNER_F, q.corner({{376, 305, 844, 0}, {336, 376, 813, 0}, {284, 451, 752, 0}, {235, 513, 689, 0}, {163, 529, 571, 0}, {130, 437, 502, 0}, {137, 401, 515, 0}, {183, 354, 598, 0}, {266, 293, 726, 0}, {316, 302, 789, 0}}), -.010f, black, 0, TUB);
  c.grille.push_back({C::CORNER_F, q.corner({{376, 305, 844, 0}, {336, 376, 813, 0}, {284, 451, 752, 0}, {235, 513, 689, 0}, {163, 529, 571, 0}, {130, 437, 502, 0}, {137, 401, 515, 0}, {183, 354, 598, 0}, {266, 293, 726, 0}, {316, 302, 789, 0}}), C::Grille::SLATS, .030f, .0040f, -.004f, S(0x35383b, M_PLAIN, .30f)});
  coarse(C::CORNER_F, q.corner({{376, 305, 844, 0}, {235, 513, 689, 0}, {163, 529, 571, 0}, {130, 420, 505, 0}, {266, 293, 726, 0}}), black, TUB);
  // the black mouth right across under the plate, and the lip it stands on
  cut(C::LAYER, C::CORNER_F, q.corner({{-20, 384, -60, 0}, {6, 384, 153, 0}, {28, 382, 265, 0}, {72, 376, 385, 0}, {101, 345, 450, 0}, {145, 285, 530, 0}, {211, 218, 619, 0}, {340, 208, 790, 0}, {500, 224, 905, 0}, {520, 100, 905, 0}, {-20, 100, -60, 0}}), 0, gloss, 1, TUB);
  cut(C::LAYER, C::FRONT, q.front({{-50, 368, 0}, {260, 366, 10}, {372, 350, 10}, {478, 268, 10}, {500, 238, 10}, {-50, 240, 0}}), -.040f, black, 0, TUB);
  c.grille.push_back({C::FRONT, q.front({{-50, 368, 0}, {260, 366, 0}, {372, 350, 0}, {478, 268, 0}, {500, 238, 0}, {-50, 240, 0}}), C::Grille::SLATS, .032f, .0040f, -.010f, S(0x232527, M_PLAIN, .35f)});
  // two soft folds in the bonnet run from the windscreen to the ends of the front edge
  cut(C::LAYER, C::TOP, C::Outline{{q.x(1190), 0, -.05f, 0}, {q.x(1200), 0, .470f, 0}, {q.x(900), 0, .425f, 0}, {q.x(560), 0, .345f, 0}, {q.x(180), 0, .215f, 0}, {q.x(170), 0, -.05f, 0}}, .004f, paint, 0, CarKit::HOOD);
  // ---- the tail ----
  cut(C::LAYER, C::CORNER_B, q.corner({{4247, 921, 853, 0}, {4276, 941, 838, 0}, {4400, 957, 784, 0}, {4574, 965, 624, 0}, {4633, 957, 476, 0}, {4700, 960, 250, 0}, {4745, 966, -60, 0}, {4744, 932, -60, 0}, {4718, 927, 251, 0}, {4664, 899, 424, 0}, {4615, 867, 560, 0}, {4559, 857, 685, 0}, {4485, 856, 765, 0}, {4386, 864, 815, 0}, {4289, 895, 847, 0}}), .003f, S(0x2c060a, M_PLAIN, .10f), 0, TUB);  // the dark red bar across it that ends in a point on each side
  cut(C::LAYER, C::CORNER_B, q.corner({{4352, 924, 819, 0}, {4477, 930, 760, 0}, {4583, 934, 623, 0}, {4641, 934, 467, 0}, {4705, 945, 289, 0}, {4745, 957, -60, 0}, {4745, 950, -60, 0}, {4705, 938, 289, 0}, {4641, 926, 467, 0}, {4583, 925, 623, 0}, {4477, 921, 760, 0}, {4352, 918, 819, 0}}), .0035f, S(0xb8161c, M_PLAIN, .10f), 0, TUB);
  plain(C::CORNER_B, q.corner({{4247, 921, 853, 0}, {4400, 957, 784, 0}, {4574, 965, 624, 0}, {4745, 966, -60, 0}, {4744, 932, -60, 0}, {4718, 927, 251, 0}, {4593, 860, 621, 0}, {4386, 864, 815, 0}}), S(0x2c060a, M_PLAIN, .10f), TUB);
  coarse(C::CORNER_B, q.corner({{4352, 926, 819, 0}, {4600, 936, 600, 0}, {4745, 959, -60, 0}, {4745, 948, -60, 0}, {4600, 923, 600, 0}}), S(0xb8161c, M_PLAIN, .10f), TUB);
  c.glow.push_back({LT_TAIL, C::CORNER_B, q.corner({{4352, 925, 819, 0}, {4477, 931, 760, 0}, {4583, 935, 623, 0}, {4641, 935, 467, 0}, {4705, 946, 289, 0}, {4745, 958, -60, 0}, {4745, 949, -60, 0}, {4705, 937, 289, 0}, {4641, 925, 467, 0}, {4583, 924, 623, 0}, {4477, 920, 760, 0}, {4352, 917, 819, 0}}), 0xd81418, .42f});
  c.glow.push_back({LT_BRAKE, C::CORNER_B, q.corner({{4386, 914, 805, 0}, {4477, 917, 760, 0}, {4583, 919, 623, 0}, {4600, 875, 600, 0}, {4559, 866, 685, 0}, {4485, 866, 765, 0}, {4400, 874, 806, 0}}), 0xff2214, .30f});
  c.glow.push_back({LT_BRAKE, C::BACK, q.front({{-50, 1346, 0}, {130, 1342, 0}, {132, 1332, 0}, {-50, 1335, 0}}), 0xff2214, .30f});
  c.glow.push_back({LT_IND_R, C::CORNER_B, q.corner({{4300, 932, 830, 0}, {4400, 949, 784, 0}, {4500, 955, 710, 0}, {4500, 937, 735, 0}, {4400, 932, 795, 0}, {4310, 922, 836, 0}}), 0xff9a1e, .34f});
  c.glow.push_back({LT_REV, C::CORNER_B, q.corner({{4640, 918, 470, 0}, {4664, 922, 400, 0}, {4664, 906, 410, 0}, {4648, 896, 460, 0}}), 0xf4f8ff, .30f});
  c.tailAt = {q.x(4520), .92f, .66f};
  // the black apron, highest in the middle, with the plate in it and upright fins below
  cut(C::LAYER, C::CORNER_B, q.corner({{4795, 588, -60, 0}, {4785, 586, 126, 0}, {4777, 565, 197, 0}, {4710, 552, 409, 0}, {4646, 527, 554, 0}, {4605, 464, 638, 0}, {4530, 350, 741, 0}, {4474, 313, 793, 0}, {4271, 275, 885, 0}, {4150, 262, 917, 0}, {4150, 100, 917, 0}, {4900, 100, -60, 0}}), 0, gloss, 1, TUB);
  for (float z : {90.f, 270.f, 440.f}) cut(C::LAYER, C::BACK, q.front({{z - 9, 372, 0}, {z + 9, 372, 0}, {z + 9, 262, 0}, {z - 9, 262, 0}}), .022f, satin, 0, TUB);
  // a curved slot stands in each rear corner
  cut(C::LAYER, C::CORNER_B, q.corner({{4451, 669, 823, 0}, {4415, 640, 843, 0}, {4372, 576, 864, 0}, {4350, 519, 872, 0}, {4386, 436, 851, 0}, {4400, 441, 845, 0}, {4397, 534, 853, 0}, {4427, 638, 838, 0}}), -.010f, black, 1, TUB);
  // ---- the sides ----
  cut(C::LAYER, C::SIDE, q.side({{1276, 236, 0}, {1455, 250, 0}, {1897, 264, 0}, {2553, 290, 0}, {2724, 291, 0}, {2891, 278, 0}, {3103, 216, 0}, {3394, 204, 0}, {3394, 100, 0}, {1276, 100, 0}}), 0, gloss, 1, TUB);
  cut(C::LAYER, C::SIDE, q.side({{1342, 787, 0}, {1224, 763, 0}, {1194, 736, 0}, {1279, 642, 0}, {1403, 648, 0}, {1305, 728, 0}}), .004f, gloss, 1, TUB);  // the vent behind the front wheel, a hook that points forward
  for (float x : {0.f, 1036.f}) {  // handles that lie flush: no more than a thin round line
    const float up = x > 0 ? 47.f : 0;
    cut(C::LAYER, C::SIDE, q.side({{2268 + x, 855 + up, 0}, {2272 + x, 868 + up, 0}, {2288 + x, 876 + up, 0}, {2456 + x, 885 + up, 0}, {2471 + x, 879 + up, 0}, {2475 + x, 866 + up, 0}, {2470 + x, 852 + up, 0}, {2454 + x, 844 + up, 0}, {2286 + x, 834 + up, 0}, {2273 + x, 841 + up, 0}}), .0008f, S(0x2a2c2e, M_PLAIN, .6f), 0, TUB);
    cut(C::LAYER, C::SIDE, q.side({{2272 + x, 855 + up, 0}, {2276 + x, 866 + up, 0}, {2289 + x, 872 + up, 0}, {2456 + x, 881 + up, 0}, {2468 + x, 876 + up, 0}, {2471 + x, 866 + up, 0}, {2467 + x, 855 + up, 0}, {2453 + x, 848 + up, 0}, {2287 + x, 838 + up, 0}, {2276 + x, 844 + up, 0}}), .0016f, paint, 0, TUB);
  }
  c.cut.push_back({C::SEAM, C::SIDE, q.side({{4012, 958, 40}, {4115, 954, 40}, {4155, 890, 40}, {4115, 800, 40}, {4012, 798, 40}, {3966, 870, 40}}), 0, {}, {}, {}, 0, 1, TUB});
  // ---- fitted to it ----
  c.mirror = {q.x(1660), 1.000f, .838f}, c.mirrorHalf = {.082f, .060f, .100f}, c.mirrorF = paint;
  c.plateF = {.455f, .020f}, c.plateR = {.462f, .010f}, c.plateOnR = VP_BUMP_R;
  c.badgeF = {.620f, .006f}, c.badgeR = {1.010f, .004f}, c.badge = {.050f, .020f};
  c.aerial = {0, 0, 9};
  c.wiper = {{C::FRONT, {-.64f, .985f}, {-.62f, 1.002f}, {.06f, 1.004f}}, {C::FRONT, {.10f, .985f}, {.12f, 1.002f}, {.62f, 1.004f}}};
  {
    C::Rim w;  // five bright lines, each out from the hub, bent back at an elbow and on to the edge, with a dark ribbed field between it and the next one
    w.rim = .755f, w.n = 10, w.nuts = 5, w.in = .055f, w.out = .075f, w.f = S(0xb6bbbf, M_METAL, .20f, 0, .9f), w.cap = S(0x17181a, M_PLAIN, .3f);
    w.face = [w](Mesh &o, float rr, float h) {
      Pen k(&o);
      k.hy = 0;
      const Finish side = S(0x101113, M_PLAIN, .30f), field = S(0x1c1e20, M_PLAIN, .45f);
      auto pt = [&](float deg, float r, float z) { return vec3{cosf(deg * PI / 180) * rr * r, sinf(deg * PI / 180) * rr * r, h * z}; };
      auto strip = [&](vec3 a, vec3 b, float w0, float w1, Finish f, float deep) {
        const vec3 d = norm(b - a), t{-d.y, d.x, 0};
        k.m.st = f;
        if (deep > 0)
          k.grid({0, 1}, {-1, -.75f, .75f, 1}, [&](float u, float v) { return lerp(a, b, u) + t * (v * rr * lerp(w0, w1, u)) - vec3{0, 0, fabsf(v) > .8f ? h * deep : 0}; });
        else
          k.grid({0, 1}, {-1, 1}, [&](float u, float v) { return lerp(a, b, u) + t * (v * rr * lerp(w0, w1, u)); });
      };
      const float up = .0015f / h;
      for (int i = 0; i < 5; i++) {
        const float a = 128 - 72 * i;
        const vec3 E = pt(a, .62f, .80f), P = pt(a - 38, .965f, .88f), Q = pt(a - 64, .965f, .88f), N = pt(a - 72, .62f, .80f), H = pt(a, .16f, .74f);
        strip(H, E, .10f, .085f, side, .40f);
        k.m.st = field;
        k.m.quad(E, N, Q, P);
        for (int j = 1; j < 5; j++) {  // its ribs
          const float u = j / 5.f;
          strip(lerp(E, N, u) + vec3{0, 0, .002f}, lerp(P, Q, u) + vec3{0, 0, .002f}, .006f, .010f, side, 0);
        }
        const vec3 l{0, 0, up * h};
        strip(H + l, E + l, .022f, .030f, w.f, 0);
        strip(E + l, P + l, .030f, .026f, w.f, 0);
        strip(P + l, Q + l, .022f, .022f, w.f, 0);
        strip(Q + l, N + l, .026f, .030f, w.f, 0);
        strip(pt(a - 4, .975f, .86f), pt(a - 22, .985f, .86f), .010f, .010f, w.f, 0);
      }
      for (int i = 0; i < 5; i++) {
        const vec3 p = pt(92 - 72 * i, .20f, .72f);
        k.m.st = S(0x8a8e92, M_METAL, .25f, 0, .9f);
        k.m.cyl(p, p + vec3{0, 0, .008f}, .010f, .008f, 6);
      }
      k.m.st = side;
      k.turn({0, 0, 0}, {0, 0, 1}, {{rr * .30f, h * .46f}, {rr * .27f, h * .70f}, {rr * .20f, h * .74f}, {rr * .15f, h * .72f}, {.001f, h * .72f}}, 20);
      k.m.st = w.cap;
      k.turn({0, 0, 0}, {0, 0, 1}, {{rr * .13f, h * .70f}, {rr * .13f, h * .84f}, {rr * .11f, h * .87f}, {.001f, h * .88f}}, 14);
    };
    c.rims = {w};
  }
  // ---- inside ----
  auto &i = c.cabin;
  i.helm = {.395f, .840f, -.39f}, i.helmR = .183f, i.helmTilt = .42f;
  i.floor = .225f, i.firewall = .93f;
  i.dash = {{1.06f, .905f}, {.86f, .915f}, {.66f, .905f}, {.585f, .880f}, {.560f, .825f}, {.575f, .760f}, {.620f, .690f}, {.68f, .610f}, {.78f, .530f}};
  i.brow = 2;
  i.belt = .93f;
  i.rear = {-.88f, .53f, 0};
  i.shelf = 1.00f, i.shelfX0 = -1.24f, i.shelfX1 = -1.98f;
  i.dashF = S(0x191a1e, M_PLAIN, .8f), i.dashLow = S(0x7f8a99, M_PLAIN, .75f), i.seat = S(0x8b96a5, M_PLAIN, .65f), i.seatMid = S(0xa3adba, M_CLOTH, .8f), i.door = S(0x6d7785, M_PLAIN, .8f), i.pillar = S(0x2a2c30, M_PLAIN, .85f), i.roof = S(0x25272b, M_CLOTH, .95f),
  i.carpet = S(0x141517, M_CLOTH, .95f);
  i.strip = {}, i.strip.col = {0, 0, 0};
  i.lever = C::Cabin::NO_LEVER, i.vents = i.radio = i.dials = false;
  i.screen = {.548f, .925f, .176f, .105f};
  c.engine = C::NO_ENGINE;
  c.more = sealInside;
  c.paints = {0xe9ebec, 0x16181b, 0x6f7a82, 0x24466e, 0x3f4a52, 0x8f979c, 0x5a2430};
  c.aerial = {0, 0, 9};
  return c;
}
#endif
