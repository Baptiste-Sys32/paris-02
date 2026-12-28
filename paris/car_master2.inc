// Renault Master, second series with its first face, 1997 to autumn 2003, short and low: a white van for tradesmen. The same front and cab carry the van of the
// police (car_police_master.inc) and the ambulance (car_ambulance.inc).
#ifdef KIT_CAR
KIT_CAR(VK_MASTER, "Master", VK_VAN, "A MASTER", 2, false, 0, .32f, masterShape,
        {2.445f, .965f, .985f}, 1.265f, .328f, .205f, 1.546f, -1.531f, .832f, 1780, 66, 38, .88f, .82f, .56f, .80f, 1, 3, {.66f, 1.07f, -.52f}, {.80f, 0, -1.65f}, 13000)
#else
// A longer one than the short: what lies behind `at` moves back by `by`, and then all of it forward by `ahead`, so that the middle is in the middle again
static void longerVan(CarShape &c, float at, float by, float ahead) {
  auto f = [&](float &x) { x += x < at ? ahead - by : ahead; };
  for (auto &p : c.plan) f(p.x);
  for (auto &r : c.rib) f(r.at.x);
  for (auto &p : c.post) f(p.foot.x), f(p.head.x);
  for (auto *l : {&c.crest, &c.bonnet, &c.cabin.dash})
    for (auto &p : *l) f(p.x);
  for (auto &p : c.cowl) f(p.y);
  for (auto &k : c.cut)
    for (auto &p : k.p)
      if (fabsf(p.x) < 8) f(p.x);
  for (auto &g : c.glow)
    for (auto &p : g.p) f(p.x);
  for (auto &g : c.grille)
    for (auto &p : g.p) f(p.x);
  for (auto &b : c.bulb) f(b.at.x);
  for (auto &d : c.dish) f(d.at.x);
  for (auto &p : c.press)
    if (p.from == CarShape::SIDE || p.from == CarShape::TOP)
      for (auto &a : p.p) f(a.x);
  for (auto &b : c.bar)
    if (b.from == CarShape::SIDE || b.from == CarShape::TOP) f(b.a.x), f(b.b.x);
  f(c.corner), f(c.mirror.x), f(c.aerial.x), f(c.cabin.helm.x), f(c.cabin.firewall), f(c.cabin.wall);
}
enum MasterBody { MASTER_VAN, MASTER_HIGH, MASTER_CAB };  // short and low; long, high and with windows; only the cab of that one, with something else behind it
// Off three photos solved together, which agree to 6 mm
static CarShape masterBody(MasterBody what) {
  typedef CarShape C;
  CarShape c;
  const C::Mm q{4890};
  const bool high = what != MASTER_VAN;
  c.plan = q.line({{0, 0}, {6, 250}, {30, 450}, {78, 600}, {155, 740}, {255, 860}, {360, 932}, {470, 972}, {560, 985}, {900, 987}, {1250, 980}, {1500, 972}, {2200, 970}, {3500, 970}, {4200, 975}, {4450, 970}, {4600, 955}, 
                  {4690, 928}, {4765, 870}, {4830, 770}, {4865, 640}, {4882, 400}, {4889, 200}, {4890, 0}});
  // 10 lines along the car
  auto rib = [&](float x, float z, C::Line p) { c.rib.push_back({{q.x(x), z * .001f}, p}); };
  rib(0, 0, {{0.300f, 0.070f}, {0.350f, 0.022f}, {0.490f, 0}, {0.610f, 0.003f}, {0.674f, 0.018f}, {0.712f, 0.036f}, {0.800f, 0.038f}, {0.930f, 0.030f}, {0.950f, 0.026f}, {0.955f, 0.026f}});
  rib(6.4, 255.4, {{0.300f, 0.067f}, {0.350f, 0.018f}, {0.490f, 0}, {0.610f, 0.003f}, {0.674f, 0.018f}, {0.712f, 0.036f}, {0.800f, 0.038f}, {0.930f, 0.030f}, {0.950f, 0.028f}, {0.955f, 0.030f}});
  rib(29, 445.6, {{0.300f, 0.053f}, {0.350f, 0.002f}, {0.490f, 0.001f}, {0.610f, 0.005f}, {0.676f, 0.020f}, {0.720f, 0.037f}, {0.801f, 0.041f}, {0.935f, 0.037f}, {0.956f, 0.044f}, {0.963f, 0.050f}});
  rib(77, 597.7, {{0.300f, 0.045f}, {0.350f, -0.003f}, {0.490f, 0}, {0.610f, 0.004f}, {0.679f, 0.016f}, {0.731f, 0.067f}, {0.806f, 0.067f}, {0.942f, 0.072f}, {0.964f, 0.078f}, {0.974f, 0.086f}});
  rib(153.4, 737.6, {{0.300f, 0.049f}, {0.350f, 0.003f}, {0.490f, -0.002f}, {0.610f, 0.001f}, {0.684f, 0.012f}, {0.734f, 0.063f}, {0.810f, 0.083f}, {0.944f, 0.088f}, {0.967f, 0.096f}, {0.987f, 0.097f}});
  rib(255.2, 860.2, {{0.300f, 0.051f}, {0.350f, 0.014f}, {0.490f, 0.002f}, {0.610f, 0.007f}, {0.688f, 0.023f}, {0.738f, 0.033f}, {0.813f, 0.065f}, {0.945f, 0.068f}, {0.972f, 0.077f}, {1.087f, 0.140f}});
  rib(305.5, 899.5, {{0.300f, 0.052f}, {0.350f, 0.016f}, {0.490f, 0.001f}, {0.610f, 0.007f}, {0.690f, 0.024f}, {0.740f, 0.026f}, {0.814f, 0.049f}, {0.945f, 0.052f}, {0.975f, 0.065f}, {1.135f, 0.167f}});
  rib(360.4, 932.2, {{0.300f, 0.057f}, {0.350f, 0.017f}, {0.490f, 0.001f}, {0.610f, 0.006f}, {0.690f, 0.021f}, {0.743f, 0.026f}, {0.817f, 0.035f}, {0.949f, 0.042f}, {0.992f, 0.066f}, {1.173f, 0.187f}});
  rib(465, 970.8, {{0.297f, 0.060f}, {0.350f, 0.010f}, {0.490f, -0.003f}, {0.610f, -0.002f}, {0.690f, -0.001f}, {0.761f, 0.007f}, {0.834f, 0.024f}, {0.975f, 0.032f}, {1.068f, 0.080f}, {1.225f, 0.208f}});
  rib(559.7, 985, {{0.296f, 0.065f}, {0.350f, 0.018f}, {0.490f, 0.009f}, {0.611f, 0.008f}, {0.691f, 0.008f}, {0.774f, 0.009f}, {0.850f, 0.008f}, {0.985f, 0.018f}, {1.121f, 0.085f}, {1.269f, 0.213f}});
  rib(687.3, 991.5, {{0.298f, 0.067f}, {0.353f, 0.029f}, {0.490f, 0.020f}, {0.615f, 0.018f}, {0.697f, 0.017f}, {0.784f, 0.016f}, {0.874f, 0.016f}, {1.011f, 0.024f}, {1.192f, 0.087f}, {1.338f, 0.210f}});
  rib(783.1, 989.8, {{0.299f, 0.063f}, {0.357f, 0.033f}, {0.490f, 0.022f}, {0.618f, 0.019f}, {0.702f, 0.018f}, {0.788f, 0.016f}, {0.891f, 0.017f}, {1.036f, 0.023f}, {1.213f, 0.075f}, {1.388f, 0.180f}});
  rib(847, 987.9, {{0.300f, 0.061f}, {0.359f, 0.033f}, {0.490f, 0.022f}, {0.620f, 0.019f}, {0.704f, 0.017f}, {0.790f, 0.015f}, {0.898f, 0.017f}, {1.051f, 0.021f}, {1.222f, 0.062f}, {1.381f, 0.101f}});
  rib(942.8, 986.6, {{0.300f, 0.060f}, {0.361f, 0.035f}, {0.490f, 0.022f}, {0.620f, 0.018f}, {0.705f, 0.016f}, {0.790f, 0.014f}, {0.900f, 0.016f}, {1.069f, 0.019f}, {1.224f, 0.048f}, {1.323f, 0.059f}});
  rib(1102.5, 983.8, {{0.300f, 0.058f}, {0.365f, 0.035f}, {0.494f, 0.018f}, {0.620f, 0.014f}, {0.705f, 0.012f}, {0.786f, 0.012f}, {0.900f, 0.012f}, {1.098f, 0.014f}, {1.215f, 0.029f}, {1.295f, 0.034f}});
  rib(1294.1, 978.7, {{0.300f, 0.055f}, {0.368f, 0.032f}, {0.499f, 0.012f}, {0.620f, 0.009f}, {0.705f, 0.006f}, {0.781f, 0.008f}, {0.900f, 0.007f}, {1.125f, 0.006f}, {1.212f, 0.012f}, {1.292f, 0.023f}});
  rib(2204.4, 970, {{0.304f, 0.049f}, {0.377f, 0.026f}, {0.500f, 0.004f}, {0.620f, 0.001f}, {0.705f, -0.002f}, {0.780f, 0.001f}, {0.900f, -0.001f}, {1.130f, -0.003f}, {1.212f, 0.002f}, {1.300f, 0.005f}});
  rib(3498.1, 970, {{0.322f, 0.050f}, {0.386f, 0.027f}, {0.501f, 0.006f}, {0.620f, 0.002f}, {0.705f, 0}, {0.781f, 0.001f}, {0.900f, 0}, {1.130f, 0.000f}, {1.212f, 0.005f}, {1.300f, 0.006f}});
  rib(4200.8, 975, {{0.345f, 0.050f}, {0.397f, 0.019f}, {0.505f, 0.005f}, {0.620f, 0.003f}, {0.705f, 0.002f}, {0.795f, 0.000f}, {0.900f, 0.005f}, {1.130f, 0.006f}, {1.212f, 0.011f}, {1.300f, 0.012f}});
  rib(4456.3, 969.6, {{0.354f, 0.050f}, {0.402f, 0.014f}, {0.500f, 0.001f}, {0.622f, -0.001f}, {0.708f, -0.000f}, {0.791f, 0.002f}, {0.900f, 0.003f}, {1.130f, 0.004f}, {1.212f, 0.008f}, {1.300f, 0.009f}});
  rib(4599.2, 955.2, {{0.361f, 0.060f}, {0.412f, 0.025f}, {0.503f, 0.008f}, {0.634f, 0.007f}, {0.727f, 0.008f}, {0.798f, 0.013f}, {0.900f, 0.013f}, {1.130f, 0.015f}, {1.212f, 0.016f}, {1.300f, 0.014f}});
  rib(4690.7, 927.7, {{0.368f, 0.062f}, {0.420f, 0.028f}, {0.505f, 0.006f}, {0.640f, 0.007f}, {0.735f, 0.010f}, {0.800f, 0.017f}, {0.900f, 0.017f}, {1.130f, 0.018f}, {1.212f, 0.016f}, {1.300f, 0.012f}});
  rib(4765.9, 869, {{0.379f, 0.060f}, {0.429f, 0.028f}, {0.507f, 0.001f}, {0.640f, 0.015f}, {0.735f, 0.016f}, {0.800f, 0.020f}, {0.900f, 0.020f}, {1.130f, 0.021f}, {1.212f, 0.021f}, {1.300f, 0.019f}});
  rib(4827.2, 776, {{0.393f, 0.063f}, {0.439f, 0.028f}, {0.508f, 0}, {0.639f, 0.029f}, {0.735f, 0.030f}, {0.800f, 0.032f}, {0.900f, 0.034f}, {1.130f, 0.041f}, {1.212f, 0.044f}, {1.300f, 0.047f}});
  rib(4865.4, 637.9, {{0.407f, 0.055f}, {0.443f, 0.022f}, {0.508f, 0.006f}, {0.619f, 0.041f}, {0.735f, 0.045f}, {0.800f, 0.054f}, {0.900f, 0.060f}, {1.130f, 0.071f}, {1.212f, 0.075f}, {1.300f, 0.079f}});
  rib(4882, 399.2, {{0.420f, 0.032f}, {0.445f, 0.006f}, {0.508f, 0}, {0.600f, 0.046f}, {0.735f, 0.052f}, {0.800f, 0.064f}, {0.900f, 0.071f}, {1.130f, 0.082f}, {1.212f, 0.087f}, {1.300f, 0.092f}});
  rib(4888.8, 207.6, {{0.424f, 0.030f}, {0.445f, 0.006f}, {0.508f, 0.001f}, {0.600f, 0.051f}, {0.735f, 0.057f}, {0.800f, 0.069f}, {0.900f, 0.076f}, {1.130f, 0.087f}, {1.212f, 0.092f}, {1.300f, 0.098f}});
  rib(4890, 0, {{0.425f, 0.028f}, {0.445f, 0.004f}, {0.508f, 0}, {0.600f, 0.052f}, {0.735f, 0.058f}, {0.800f, 0.070f}, {0.900f, 0.077f}, {1.130f, 0.088f}, {1.212f, 0.093f}, {1.300f, 0.098f}});
  c.arch[0] = {.420f, .345f, 0, .05f};
  c.arch[1] = {.420f, .355f, 0, .05f};
  auto post = [&](vec3 f, vec3 h, float bow, bool free) { c.post.push_back({{q.x(f.x), f.y * .001f, f.z * .001f}, {q.x(h.x), h.y * .001f, h.z * .001f}, bow, free}); };
  post({775, 1384, 0}, {1299, 2026, 0}, .30f, true), post({784, 1387, 450}, {1305, 2023, 430}, .25f, true), post({826, 1390, 872}, {1326, 2004, 800}, 0, false);
  if (high) {  // the cap over the screen rises steeply
    post({1000, 1303, 940}, {1392, 2160, 806}, .8f, false), post({1200, 1292, 954}, {1500, 2262, 803}, 1, false), post({1500, 1296, 962}, {1690, 2360, 798}, 1.1f, false), post({2000, 1300, 965}, {2050, 2388, 796}, 1.2f, false);
    post({3000, 1300, 964}, {3000, 2388, 796}, 1.2f, false), post({3990, 1300, 966}, {3960, 2380, 796}, 1.2f, false), post({4420, 1300, 962}, {4300, 2345, 792}, 1.1f, false), post({4696, 1300, 912}, {4566, 2310, 780}, .9f, false);
    post({4784, 1300, 772}, {4600, 2345, 694}, .5f, false), post({4790, 1300, 400}, {4606, 2378, 350}, .4f, false), post({4792, 1300, 0}, {4608, 2388, 0}, .4f, false);
    c.crest = q.line({{1299, 2026}, {1340, 2100}, {1400, 2195}, {1480, 2290}, {1590, 2375}, {1710, 2425}, {1850, 2446}, {2200, 2455}, {3000, 2456}, {3900, 2450}, {4300, 2436}, {4500, 2414}, {4608, 2388}});
  } else {
    post({1000, 1303, 940}, {1440, 2085, 815}, .7f, false), post({1200, 1292, 954}, {1640, 2128, 818}, .9f, false), post({1700, 1298, 963}, {1960, 2140, 822}, 1, false), post({2300, 1300, 965}, {2400, 2145, 824}, 1, false);
    post({3000, 1300, 964}, {3000, 2146, 824}, 1, false), post({3990, 1300, 966}, {3960, 2144, 824}, 1, false), post({4420, 1300, 962}, {4400, 2140, 820}, 1, false), post({4696, 1300, 912}, {4622, 2120, 812}, 1, false);
    post({4784, 1300, 772}, {4654, 2142, 712}, .3f, false), post({4790, 1300, 400}, {4660, 2172, 350}, .2f, false), post({4792, 1300, 0}, {4662, 2184, 0}, .2f, false);
    c.crest = q.line({{1299, 2026}, {1335, 2080}, {1400, 2128}, {1500, 2164}, {1625, 2190}, {1976, 2216}, {2505, 2229}, {3301, 2231}, {4100, 2226}, {4450, 2214}, {4600, 2198}, {4662, 2184}});
  }
  c.side0 = 2, c.side1 = 10;
  c.bend = {{0, 0}, {.25f, .007f}, {.5f, .018f}, {.8f, .032f}, {.93f, .022f}, {1, 0}};
  c.round = high ? 4 : 5;
  c.even = .22f;
  c.bonnet = q.line({{26, 955}, {80, 996}, {146, 1038}, {294, 1121}, {468, 1211}, {647, 1300}, {752, 1362}});
  c.corner = q.x(268);
  c.bonnetRound = 4;
  c.cowl = {{0, q.x(752)}, {.45f, q.x(757)}, {.78f, q.x(772)}, {.82f, q.x(782)}};

  // ---- finishes ----
  const Finish paint = S(0xffffff, M_CARPAINT, .32f), grey = S(0x3f4347, M_PLAIN, .62f), black = S(0x0a0b0c, M_PLAIN, .9f), band = S(0x0b0c0e, M_PLAIN, .10f), rubber = S(0x1a1b1d, M_PLAIN, .55f), dark = S(0x10161a, M_METAL, .07f, 0, .30f),
               clear = S(0xc8d2d6, M_PANE, .05f, 0, .02f), red = S(0xc81c26, M_PANE, .08f, 0, .50f), orange = S(0xe87814, M_PANE, .08f, 0, .50f);
  const int TUB = CarKit::TUB, UPPER = CarKit::UPPER, COWL = CarKit::COWL, ROOF = CarKit::ROOF;
  const vec3 cf{-.7071f, 0, .7071f};
  // ---- moving parts ----
  c.cut.push_back({C::DOOR_F, C::SIDE, q.side({{872, 1414, 0}, {930, 1300, 0}, {958, 1281, 0}, {958, 850, 0}, {1130, 798, -1}, {1262, 716, -1}, {1336, 541, -1}, {1358, 372, 0}, {1938, 376, 0}, {1987, 450, 0}, {1985, 688, 0}, {2077, 710, 0}, {2090, 830, 0}, {2091, 1115, 0}, {2088, 1406, 0},
                                               {2128, 1831, 0}, {2076, 2095, 30}, {1549, 2057, -1}, {1362, 1990, -1}, {1182, 1810, -1}, {1004, 1590, 0}})});
  c.cut.push_back({C::BONNET, C::TOP, {}});
  c.cut.push_back({C::BONNET, C::FRONT, q.front({{-50, 948, 0}, {300, 948, 0}, {541, 953, 0}, {738, 953, 0}, {742, 1100, 0}, {-50, 1100, 0}}), 0, {}, {}, {}, 1, 0, TUB});
  const C::Outline bumpF = q.corner({{-60, 673, -100, 0}, {19, 673, 0, 0}, {25, 673, 250, 0}, {50, 675, 450, 0}, {164, 682, 732, 0}, {364, 686, 910, 0}, {470, 684, 965, 0}, {545, 658, 984, 0}, {560, 100, 985, 0}, {-60, 100, -100, 0}});
  c.cut.push_back({C::BUMP_F, C::CORNER_F, bumpF, 0, {}, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{407, 50, 0}, {407, 296, 0}, {521, 531, 0}, {548, 632, -1}, {600, 700, -1}, {679, 743, -1}, {775, 768, -1}, {859, 772, -1}, {950, 758, -1}, {1036, 725, -1}, {1201, 603, -1}, {1282, 474, -1}, {1285, 313, 0}, {1285, 50, 0}}), .52f, {}, {}, {}, 2});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{3600, 50, 0}, {3600, 400, 0}, {3607, 584, -1}, {3669, 692, -1}, {3760, 748, -1}, {3854, 768, -1}, {3960, 778, -1}, {4071, 768, -1}, {4209, 696, -1}, {4300, 564, -1}, {4304, 440, -1}, {4270, 350, 0}, {4260, 50, 0}}), .52f, {}, {}, {}, 2});
  // ---- grey plastic: both bumpers, the lips of the wheel openings and the strip between them ----
  c.cut.push_back({C::LAYER, C::CORNER_F, bumpF, 0, grey, {}, {}, 2, 0, TUB});
  c.cut.push_back({C::LAYER, C::CORNER_B, q.corner({{4215, 742, 974, 0}, {4310, 738, 973, 0}, {4450, 738, 970, 0}, {4690, 738, 920, 0}, {4797, 750, 777, 0}, {4822, 754, 640, 0}, {4832, 754, 300, 0}, {4834, 754, 0, 0}, {4834, 754, -100, 0}, {5000, 100, -100, 0}, {4215, 100, 974, 0}}), 0, grey, {}, {}, 2, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{480, 640, 0}, {502, 668, -1}, {577, 751, -1}, {722, 813, -1}, {903, 836, -1}, {1125, 801, -1}, {1259, 725, -1}, {1323, 600, -1}, {1342, 480, -1}, {1346, 372, 0}, {1250, 360, 0}, {1000, 600, 0}}), .014f, grey, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{3546, 400, 0}, {3556, 592, 0}, {3589, 708, -1}, {3735, 821, -1}, {3926, 852, -1}, {4125, 816, -1}, {4240, 741, -1}, {4320, 690, 0}, {4320, 400, 0}, {4000, 500, 0}}), .012f, grey, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1318, 662, 0}, {1950, 684, 0}, {2084, 688, 0}, {3321, 706, 0}, {3585, 708, 0}, {3556, 592, 0}, {3332, 587, 0}, {1960, 565, 0}, {1332, 553, 0}}), .016f, grey, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1978, 760, 14}, {2020, 760, 14}, {2030, 560, 0}, {1972, 560, 0}}), -.020f, black, {}, {}, 0, 0, TUB});  // the hollow in which the front door is caught
  // ---- windscreen and side windows ----
  c.cut.push_back({C::LAYER, C::TOP, {{-9, 0, -9, 0}, {9, 0, -9, 0}, {9, 0, 9, 0}, {-9, 0, 9, 0}}, 0, S(0x1c1d1f, M_PLAIN, .6f), {}, {}, 2, 0, COWL});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 1370, 0}, {500, 1376, 0}, {870, 1380, 0}, {864, 1420, 0}, {836, 1700, -1}, {799, 2000, 40}, {500, 2014, 0}, {-50, 2018, 0}}), 0, band, {}, {}, 2, 0, UPPER});
  c.cut.push_back({C::SCREEN, C::FRONT, q.front({{-50, 1424, 0}, {500, 1428, 0}, {832, 1436, 40}, {806, 1700, -1}, {770, 1966, 50}, {500, 1982, 0}, {-50, 1986, 0}}), 0, {}, {}, {}, 1, 0, UPPER});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{878, 1396, 0}, {948, 1275, 20}, {1155, 1262, -1}, {1409, 1278, -1}, {1553, 1346, -1}, {1739, 1389, -1}, {1945, 1406, -1}, {2032, 1456, -1}, {2044, 1700, -1}, {1988, 2002, -1}, {1890, 2052, -1}, {1528, 2038, -1}, {1368, 1972, -1}, {1162, 1770, -1}, {1012, 1584, 0}}), .001f, rubber, {}, {}, 1});
  c.cut.push_back({C::PANE, C::SIDE, q.side({{1172, 1292, 14}, {1366, 1304, 8}, {1343, 1908, 8}, {1290, 1866, -1}, {1172, 1752, 10}}), -.003f, {}, {}, {}, 1});
  c.cut.push_back({C::PANE, C::SIDE, q.side({{1420, 1310, 10}, {1553, 1370, -1}, {1739, 1411, -1}, {1932, 1428, -1}, {2013, 1478, -1}, {2019, 1710, -1}, {1966, 1980, -1}, {1884, 2026, -1}, {1528, 2010, -1}, {1400, 1955, 8}}), -.004f, {}, {}, {}, 1});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1160, 1290, 0}, {2010, 1440, 0}, {2020, 1720, 0}, {1960, 2020, 0}, {1540, 2010, 0}, {1160, 1740, 0}}), 0, dark, {}, {}, 2, 0, 255, 2});
  // ---- the sides ----
  if (high) {  // dark glass, from the inside not to be looked through either
    for (int i = 0; i < 2; i++) {
      const C::Outline w = i ? q.side({{3000, 1988, 80}, {4356, 1973, 80}, {4368, 1402, 80}, {2990, 1378, 80}}) : q.side({{2224, 1994, 80}, {2822, 1994, 80}, {2822, 1376, 80}, {2228, 1370, 80}});
      const C::Outline g = i ? q.side({{3040, 1948, 60}, {4316, 1934, 60}, {4328, 1442, 60}, {3030, 1418, 60}}) : q.side({{2262, 1954, 60}, {2784, 1954, 60}, {2784, 1416, 60}, {2266, 1410, 60}});
      c.cut.push_back({C::LAYER, C::SIDE, w, .002f, rubber, {}, {}, 0});  // from afar: see highParts()
      c.cut.push_back({C::LAYER, C::SIDE, g, -.002f, dark, {}, {}, 0});
    }
  } else {
    c.cut.push_back({C::LAYER, C::SIDE, q.side({{2136, 2057, 80}, {3180, 2063, 90}, {3322, 1400, 80}, {2240, 1397, 80}}), -.010f, paint, {}, {}, 0});
    c.cut.push_back({C::LAYER, C::SIDE, q.side({{3376, 2067, 80}, {4308, 2075, 90}, {4472, 1417, 80}, {3492, 1410, 80}}), -.010f, paint, {}, {}, 0});
  }
  // the longer body is stretched at 2720: what is given for it here behind that lies half a metre further back in the end
  c.cut.push_back({C::SEAM, C::SIDE, high ? q.side({{2020, 397, 0}, {2818, 397, 0}, {2864, 483, 0}, {2865, 660, 0}, {2845, 2100, 0}, {2085, 2095, 0}, {2128, 1831, 0}, {2088, 1406, 0}, {2090, 830, 0}, {2060, 700, 0}, {1994, 688, 0}, {1994, 450, 0}})
                                          : q.side({{2020, 376, 0}, {3280, 388, 0}, {3318, 397, 0}, {3364, 483, 0}, {3365, 660, 0}, {3345, 2106, 0}, {2085, 2100, 0}, {2128, 1831, 0}, {2088, 1406, 0}, {2090, 830, 0}, {2060, 700, 0}, {1994, 688, 0}, {1994, 450, 0}}),
                   0, {}, {}, {}, 0, 1, TUB | UPPER});
  c.press.push_back({C::SIDE, high ? q.line({{2160, 1235}, {3200, 1240}, {4440, 1245}}) : q.line({{2160, 1232}, {3200, 1238}, {4440, 1245}}), .020f, .006f, .8f});
  c.cut.push_back({C::LAYER, C::SIDE, high ? q.side({{2852, 1180, 6}, {3700, 1180, 24}, {3700, 1100, 24}, {2852, 1100, 6}}) : q.side({{3292, 1199, 10}, {4492, 1210, 24}, {4492, 1131, 24}, {3292, 1110, 10}}), .006f, S(0x17181a, M_PLAIN, .5f), {}, {}, 1, 1, TUB});  // the rail of the sliding door
  c.dish = {{{q.x(1960), 1.128f}, {.10f, .07f}, .012f}};
  for (int i = 0; i < 2; i++) {
    const float x = i ? 2222 : 1998;
    c.cut.push_back({C::LAYER, C::SIDE, q.side({{x - 78, 1202, 26}, {x + 78, 1202, 26}, {x + 78, 1070, 26}, {x - 78, 1070, 26}}), .014f, S(0x1c1d1f, M_PLAIN, .5f), {}, {}, 1, i ? 1 : 0, TUB});
    c.cut.push_back({C::LAYER, C::SIDE, q.side({{x - 48, 1176, 14}, {x + 48, 1176, 14}, {x + 48, 1096, 14}, {x - 48, 1096, 14}}), -.004f, black, {}, {}, 0, i ? 1 : 0, TUB});
    c.cut.push_back({C::LAYER, C::SIDE, C::oval({q.x(x - 10), 1.020f, 0}, .013f, .015f, 0, {1, 0, 0}, 6), .003f, S(0x9a9ea2, M_METAL, .3f, 0, .7f), {}, {}, 0, i ? 1 : 0, TUB});
  }
  c.cut.push_back({C::LAYER, C::SIDE, C::oval({q.x(765), 1.108f, 0}, .035f, .023f, .4f), .007f, S(0xc05a10, M_PLAIN, .12f), {}, {}, 1, 0, TUB});
  // the black rails along the roof
  if (high) c.cut.push_back({C::LAYER, C::SIDE, q.side({{1322, 2030, 0}, {1380, 2142, -1}, {1492, 2242, -1}, {1690, 2342, -1}, {2050, 2372, 0}, {4240, 2358, 0}, {4240, 2344, 0}, {2050, 2356, 0}, {1700, 2326, -1}, {1508, 2228, -1}, {1396, 2126, -1}, {1336, 2020, 0}}), .008f, rubber, {}, {}, 0, 0, UPPER});
  else c.cut.push_back({C::LAYER, C::TOP, {{q.x(1420), 0, .782f, 0}, {q.x(1700), 0, .784f, 0}, {q.x(4450), 0, .784f, 0}, {q.x(4450), 0, .802f, 0}, {q.x(1700), 0, .802f, 0}, {q.x(1420), 0, .800f, 0}}, .010f, rubber, {}, {}, 1, 0, ROOF});
  // ---- the nose ----
  const C::Outline lamp = q.corner({{108, 944, 516, 0}, {232, 946, 696, 0}, {345, 950, 868, 0}, {372, 928, 890, -1}, {384, 880, 901, 0}, {374, 818, 898, 0}, {225, 811, 696, 0}, {104, 805, 512, 0}});
  c.cut.push_back({C::LAMP, C::CORNER_F, lamp, .070f, clear, S(0x9aa1a6, M_METAL, .30f, 0, .65f), S(0xa3adb2, M_METAL, .24f, 0, .40f), 2, 0, TUB});
  c.cut.push_back({C::LAMP, C::CORNER_F, C::oval({q.x(180), .877f, .620f}, .078f, .058f, .8f, cf), 0, clear, {}, S(0xe2e8ea, M_METAL, .16f, 0, .45f), 1, 0, TUB, 1});
  c.bulb.push_back({{q.x(180), .877f, .620f}, {.088f, .064f}, .055f, 0});
  c.grille.push_back({C::CORNER_F, q.corner({{236, 938, 700, 0}, {345, 940, 860, 0}, {374, 880, 892, 0}, {366, 826, 888, 0}, {236, 818, 700, 0}}), C::Grille::POSTS, .0125f, .0013f, -.004f, S(0xc6cdd0, M_METAL, .3f, 0, .5f)});
  c.cut.push_back({C::LAMP, C::CORNER_F, q.corner({{102, 797, 511, 0}, {225, 803, 696, 0}, {373, 810, 898, 0}, {345, 762, 882, 0}, {296, 741, 858, 0}, {200, 736, 690, 0}, {100, 732, 505, 0}}), .030f, orange, S(0xf0a040, M_METAL, .3f, 0, .3f), S(0xc8620e, M_PLAIN, .12f), 2, 0, TUB});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 712, 0}, {440, 718, 0}, {470, 684, 0}, {-50, 677, 0}}), -.020f, black, {}, {}, 0, 0, TUB});  // the shadow over the bumper
  for (int i = 0; i < 2; i++) {
    const float h = i ? 748 : 783;
    c.cut.push_back({C::LAYER, C::FRONT, q.front({{108, h + 17, 0}, {430, h + 19, 0}, {427, h - 15, 0}, {107, h - 17, 0}}), -.032f, black, {}, {}, 1, 0, TUB});
  }
  c.bar.push_back({C::FRONT, {.270f, .799f}, {.270f, .733f}, .006f, .001f, paint});
  for (int i = 0; i < 2; i++) c.cut.push_back({C::LAYER, C::FRONT, i ? q.front({{-50, 445, 0}, {484, 445, 6}, {440, 366, 10}, {-50, 366, 0}}) : q.front({{-50, 500, 0}, {262, 500, 0}, {480, 500, 6}, {486, 452, 6}, {-50, 452, 0}}), -.036f, black, {}, {}, 1, 0, TUB});
  for (float z : {.10f, .30f}) c.bar.push_back({C::FRONT, {z, .446f}, {z, .366f}, .007f, -.004f, grey});
  c.bar.push_back({C::FRONT, {.004f, .406f}, {.455f, .406f}, .006f, -.004f, grey});
  c.cut.push_back({C::SEAM, C::FRONT, C::oval({0, .442f, .680f}, .080f, .068f, .3f, {0, 0, 1}), 0, {}, {}, {}, 0, 0, TUB});  // blind caps where others have fog lamps
  // ---- the tail ----
  // two doors, the left one wider, with dark glass across both
  c.cut.push_back({C::SEAM, C::CORNER_B, high ? q.corner({{4795, 506, 775, 0}, {4795, 1180, 775, 0}, {4771, 1216, 835, 0}, {4693, 1236, 905, 0}, {4684, 1600, 893, 0}, {4640, 2000, 860, 0}, {4582, 2290, 770, 0}, {4602, 2325, 690, 0}, {4614, 2356, 350, 0}, {4618, 2364, 0, 0}, {4618, 2364, -100, 0}, {4892, 506, -100, 0}})
                                                : q.corner({{4795, 506, 775, 0}, {4795, 1180, 775, 0}, {4771, 1216, 835, 0}, {4693, 1236, 905, 0}, {4684, 1600, 893, 0}, {4662, 1950, 860, 0}, {4630, 2098, 800, 0}, {4656, 2126, 690, 0}, {4664, 2152, 350, 0}, {4667, 2164, 0, 0}, {4667, 2164, -100, 0}, {4892, 506, -100, 0}}),
                   0, {}, {}, {}, high ? 0 : 1, 0, TUB | UPPER});
  c.cut.push_back({C::SEAM, C::BACK, q.front({{-50, 400, 0}, {58, 400, 0}, {60, 760, 0}, {108, 1000, 0}, {110, 1800, 0}, {112, 2500, 0}, {-50, 2500, 0}}), 0, {}, {}, {}, 0, 1, TUB | UPPER});
  const float top = high ? 2040 : 2112, side_ = high ? 2030 : 2072;
  // from far off one plain field: the fine outline caught a piece of the side there
  if (!high) c.cut.push_back({C::LAYER, C::BACK, q.front({{-50, 1400, 0}, {740, 1400, 0}, {690, 2060, 0}, {-50, 2090, 0}}), .002f, dark, {}, {}, 2, 0, TUB | UPPER, 2});
  for (int s : {1, -1})
      c.cut.push_back({C::LAYER, C::BACK, high ? s > 0 ? q.front({{-50, 1424, 0}, {174, 1424, 0}, {403, 1364, 60}, {782, 1332, 80}, {748, 2030, 80}, {-50, 2040, 0}}) : q.front({{-50, 1424, 0}, {680, 1420, 80}, {682, 2030, 80}, {-50, 2040, 0}}) : s > 0 ? q.front({{-50, 1428, 0}, {119, 1428, 0}, {200, 1424, -1}, {352, 1412, -1}, {500, 1375, -1}, {640, 1366, 0}, {798, 1367, 0}, {846, 1390, -1}, {854, 1442, -1}, {848, 1700, -1}, {820, top - 60, -1}, {780, top - 10, -1}, {600, top, 0}, {-50, top, 0}})
                                                : q.front({{-50, 1428, 0}, {618, 1428, 0}, {678, 1444, -1}, {700, 1484, -1}, {718, 1560, -1}, {706, 1760, -1}, {689, side_ - 110, -1}, {660, side_ - 40, -1}, {600, side_, -1}, {300, top - 14, 0}, {-50, top, 0}}),
                       .002f, dark, {}, {}, 1, s, TUB | UPPER});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{52, 1384, 0}, {-50, 1384, 0}, {-50, 1322, 0}, {52, 1322, 0}}), .010f, S(0xa01218, M_PLAIN, .12f), {}, {}, 0, 1, TUB | UPPER});  // the third brake lamp
  c.cut.push_back({C::LAYER, C::BACK, q.front({{82, 1384, 14}, {-50, 1384, 0}, {-50, 1322, 0}, {82, 1322, 14}}), .010f, S(0xa01218, M_PLAIN, .12f), {}, {}, 0, -1, TUB | UPPER});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{641, 1186, 24}, {-50, 1188, 0}, {-50, 1106, 0}, {687, 1120, 24}}), .024f, S(0x2a2d30, M_PLAIN, .6f), {}, {}, 1, -1, TUB});  // the grip over the plate
  c.cut.push_back({C::LAYER, C::BACK, q.front({{36, 1184, 14}, {-50, 1188, 0}, {-50, 1106, 0}, {42, 1108, 14}}), .024f, S(0x2a2d30, M_PLAIN, .6f), {}, {}, 1, 1, TUB});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{125, 1235, 14}, {300, 1235, 26}, {300, 1112, 26}, {125, 1112, 14}}), .012f, S(0x17181a, M_PLAIN, .5f), {}, {}, 0, 1, TUB});  // the latch
  const C::Outline tail = q.corner({{4674, 822, 916, 0}, {4672, 1043, 916, 0}, {4675, 1149, 915, -1}, {4696, 1200, 900, -1}, {4742, 1220, 862, -1}, {4778, 1205, 812, -1}, {4792, 1155, 786, -1}, {4794, 1075, 778, 0}, {4794, 820, 777, 0}});
  c.cut.push_back({C::LAMP, C::CORNER_B, tail, .034f, red, S(0xe43c3c, M_METAL, .30f, 0, .30f), S(0x8e0d14, M_PLAIN, .12f), 2, 0, TUB});
  c.cut.push_back({C::LAYER, C::CORNER_B, q.corner({{4676, 1102, 915, 0}, {4792, 1102, 780, 0}, {4794, 1007, 778, 0}, {4674, 1007, 916, 0}}), 0, S(0xb0505a, M_PANE, .08f, 0, .50f), {}, {}, 0, 0, TUB});
  c.cut.push_back({C::LAYER, C::CORNER_B, q.corner({{4676, 812, 916, 0}, {4795, 812, 777, 0}, {4796, 738, 777, 0}, {4686, 738, 918, 0}}), .006f, S(0x1c1d1f, M_PLAIN, .5f), {}, {}, 1, 0, TUB});
  // ---- lights ----
  c.glow.push_back({LT_HEAD_R, C::CORNER_F, C::oval({q.x(180), .877f, .620f}, .080f, .056f, .6f, cf), 0xfff3dc, .55f});
  c.glow.push_back({LT_IND_R, C::CORNER_F, q.corner({{106, 791, 518, 0}, {225, 797, 696, 0}, {364, 804, 888, 0}, {296, 747, 852, 0}, {200, 742, 690, 0}, {106, 738, 514, 0}}), 0xff9a1e, .30f});
  c.glow.push_back({LT_IND_R, C::SIDE, C::oval({q.x(765), 1.108f, 0}, .031f, .020f, .4f), 0xff9a1e, .30f});
  c.glow.push_back({LT_TAIL, C::CORNER_B, q.corner({{4680, 832, 910, 0}, {4678, 1000, 911, 0}, {4788, 1000, 784, 0}, {4788, 830, 784, 0}}), 0xa80f12, 0});
  c.glow.push_back({LT_BRAKE, C::CORNER_B, q.corner({{4680, 1108, 910, 0}, {4690, 1180, 902, 0}, {4742, 1210, 862, 0}, {4782, 1180, 800, 0}, {4788, 1108, 784, 0}}), 0xff2214, .28f});
  c.glow.push_back({LT_IND_R, C::CORNER_B, q.corner({{4678, 1096, 912, 0}, {4730, 1096, 862, 0}, {4730, 1012, 862, 0}, {4678, 1012, 912, 0}}), 0xff9a1e, .30f});
  c.glow.push_back({LT_REV, C::CORNER_B, q.corner({{4742, 1096, 850, 0}, {4788, 1096, 784, 0}, {4788, 1012, 784, 0}, {4742, 1012, 850, 0}}), 0xf4f8ff, .22f});
  if (what == MASTER_CAB) {  // away with all that belongs to the body behind it, but for the wheel openings
    const float cut = q.x(2120);
    c.cut.erase(std::remove_if(c.cut.begin(), c.cut.end(), [&](const C::Cut &k) {
      if (k.from == C::BACK || k.from == C::CORNER_B) return true;
      float x = -9;
      for (auto &p : k.p) x = std::max(x, p.x);
      return k.from == C::SIDE && k.what != C::ARCH && x < cut;
    }), c.cut.end());
    c.glow.erase(std::remove_if(c.glow.begin(), c.glow.end(), [](const auto &g) { return g.from == C::CORNER_B; }), c.glow.end());
    c.press.clear();
  }
  // ---- fitted to it ----
  c.mirror = {q.x(1100), 1.468f, 1.065f}, c.mirrorHalf = {.075f, .145f, .110f};
  c.mirrorF = S(0x1f2224, M_PLAIN, .6f);
  c.plateF = {.546f, .012f}, c.plateR = {1.040f, .006f}, c.plateOnR = -1, c.plateRz = -.370f;
  c.badgeF = {.803f, .005f}, c.badgeR = {0, 0}, c.badge = {.040f, .048f};
  c.aerial = high ? vec3{q.x(1500), .30f, -.45f} : vec3{q.x(1364), .45f, -.621f};
  c.wiper = {{C::FRONT, {-.70f, 1.386f}, {-.72f, 1.424f}, {-.04f, 1.448f}}, {C::FRONT, {.10f, 1.384f}, {.02f, 1.424f}, {.70f, 1.440f}}};
  C::Rim steel;  // steel with twelve small holes and a big dark lid over the hub
  steel.kind = C::Rim::HOLES, steel.n = 12, steel.in = .060f, steel.out = .060f, steel.at = .83f, steel.dome = .05f, steel.rim = .620f, steel.nuts = 0, steel.f = S(0x9a9fa3, M_METAL, .42f, 0, .5f), steel.cap = S(0x3a3d41, M_PLAIN, .5f), steel.capR = .60f;
  C::Rim dull = steel;
  dull.f = S(0x232527, M_PLAIN, .5f);
  c.rims = {steel, steel, dull};
  // ---- inside ----
  auto &i = c.cabin;
  i.helm = {q.x(1315), 1.440f, -.52f}, i.helmR = .205f, i.helmTilt = .78f;
  i.spokes = 4;
  i.floor = .64f, i.firewall = q.x(830);
  i.dash = q.line({{900, 1385}, {1000, 1412}, {1100, 1410}, {1160, 1380}, {1180, 1300}, {1170, 1200}, {1140, 1100}, {1080, 1000}, {980, 920}});
  i.brow = 2;
  i.belt = 1.35f;
  i.wall = q.x(2240);
  i.dashF = S(0x3a3e43, M_PLAIN, .8f), i.dashLow = S(0x55595e, M_PLAIN, .75f), i.seat = S(0x2c2f34, M_CLOTH, .9f), i.seatMid = S(0x474d57, M_CLOTH, .9f), i.door = S(0x55595e, M_PLAIN, .8f), i.pillar = S(0x9b9c9a, M_PLAIN, .85f), i.roof = S(0xb0b0ac, M_CLOTH, .95f),
  i.carpet = S(0x232427, M_PLAIN, .85f), i.strip = S(0, M_PLAIN, 0);
  return c;
}
// The big hinges of the rear doors with their white caps, and what closes the cab behind the seats. dx: how much further back the tail is than on the short one
static void masterParts(CarKit &k, CarModel &o, float x0, float top) {
  MB m(&o.body);
  m.st = S(0x3f4347, M_PLAIN, .62f);
  m.bbox({k.c.plan.back().x, .432f, -.700f}, {k.c.plan.back().x + .070f, .505f, .700f});  // the step under the doors
  for (float s : {-1.f, 1.f}) {
    vec3 p{0, 0, 0}, n;
    if (!k.find(CarShape::BACK, .800f, 1.662f, p, n)) continue;
    m.st = S(0x17181a, M_PLAIN, .5f);
    m.roundBox({p.x + .008f, 1.660f, .790f * s}, {.024f, .062f, .092f}, .012f);
    m.st = S(0xffffff, M_CARPAINT, .35f);
    m.roundBox({p.x - .022f, 1.662f, .812f * s}, {.026f, .032f, .084f}, .014f);
  }
  vanWall(k, o, top, x0);
  boxMirrors(k, o);
}
// A band on the paint along a line {x, height}, half as wide as w, on both sides, in pieces no longer than step. What lies between door0 and door1 goes with the front doors.
// off: how far it stands off the skin, more where a coarse skin bulges between its corners.
static void ribbon(CarKit &k, CarModel &o, Mesh *all, CarShape::From f, const CarShape::Line &l, float w, Finish s, float door0 = 9, float door1 = 9, float step = 9, float off = 0) {
  for (size_t i = 0; i + 1 < l.size(); i++)
    for (int j = 0, n = std::max(1, (int)ceilf(fabsf(l[i + 1].x - l[i].x) / step - .01f)); j < n; j++) {
      const vec2 d = l[i + 1] - l[i], a = l[i] + d * (j / (float)n), b = l[i] + d * ((j + 1) / (float)n);
      const float mid = (a.x + b.x) * .5f;
      vec3 p[4], no;
      bool there = true;
      for (int c = 0; c < 4; c++) {
        const vec2 at = c == 1 || c == 2 ? b : a;
        there &= k.find(f, at.x, at.y + (c > 1 ? w : -w), p[c], no);
        p[c] = p[c] + no * (off > 0 ? off : all ? .014f : .004f);
      }
      if (!there) continue;
      for (int e = 0; e < 2; e++) {
        MB m(all ? all : f == CarShape::SIDE && mid < door0 && mid > door1 ? &o.part[e ? VP_DOOR_FL : VP_DOOR_FR] : &o.body);
        m.st = s;
        if (e) for (auto &q : {&p[0], &p[1], &p[2], &p[3], &no}) q->z = -q->z;
        dot(cross(p[1] - p[0], p[3] - p[0]), no) > 0 ? m.quad(p[0], p[1], p[2], p[3]) : m.quad(p[3], p[2], p[1], p[0]);
      }
    }
}
// What the high one has from afar in place of its finer windows and rails; by: how much longer it is than the short one, in millimetres
static void highParts(CarKit &k, CarModel &o, int lod, Mesh *all, CarShape::Mm q, float by) {
  if (!lod) return;
  typedef CarShape C;
  const Finish dark = S(0x10161a, M_METAL, .07f, 0, .30f), rubber = S(0x1a1b1d, M_PLAIN, .55f);
  ribbon(k, o, all, C::SIDE, q.line({{2230, 1682}, {3315, 1684}}), .300f, dark, 9, 9, lod > 1 ? 9 : .7f, .030f);
  ribbon(k, o, all, C::SIDE, q.line({{3000 + by, 1684}, {4350 + by, 1684}}), .290f, dark, 9, 9, lod > 1 ? 9 : .7f, .030f);
  if (lod > 1) ribbon(k, o, all, C::BACK, {{.01f, 1.705f}, {.73f, 1.705f}}, .325f, dark, 9, 9, .80f, .045f);
  if (lod < 2) ribbon(k, o, all, C::SIDE, q.line({{1340, 2042}, {1470, 2220}, {1695, 2336}, {2050, 2364}, {4240 + by, 2351}}), .010f, rubber);
}
// A round blue lamp on a roof, and its light
static void dome(Mesh &d, Mesh *lit, vec3 p, float r, float h, int lod, unsigned col = 0x1a3cc0) {
  MB m(&d);
  if (lod) {
    m.st = S(col, M_PLAIN, .08f);
    m.box(p + vec3{0, h * .5f, 0}, {r * .8f, h * .5f, r * .8f});
    return;
  }
  m.st = S(0x1c1e22, M_PLAIN, .4f);
  m.cyl(p - vec3{0, .02f, 0}, p + vec3{0, .02f, 0}, r * 1.08f, r * 1.02f, 14);
  m.st = S(col, M_PLAIN, .06f);
  m.cyl(p + vec3{0, .02f, 0}, p + vec3{0, h * .6f, 0}, r, r * .96f, 14), m.ball(p + vec3{0, h * .6f, 0}, {r * .96f, h * .4f, r * .96f}, 14, 5);
  if (!lit) return;
  MB l(lit);
  l.st = S(0x2850ff, M_GLOW, .4f, .55f);
  l.cyl(p + vec3{0, .02f, 0}, p + vec3{0, h * .6f, 0}, r * 1.03f, r, 12), l.ball(p + vec3{0, h * .6f, 0}, {r, h * .43f, r}, 12, 4);
}
static CarShape masterShape() {
  CarShape c = masterBody(MASTER_VAN);
  c.paints = {0xecedeb, 0xecedeb, 0xecedeb, 0xecedeb, 0x2b3f9c};
  c.more = [](CarKit &k, CarModel &o, int lod, Mesh *) {
    if (lod) return;
    masterParts(k, o, 1.50f, 2.08f);
    vanSigns(k, o, {-.74f, 1.45f}, {.26f, 1.84f}, -.006f, nullptr);  // inside the pressed field on both sides: over its edge the first letter was cut
  };
  return c;
}
#endif
