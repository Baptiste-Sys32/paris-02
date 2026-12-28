// Renault Kangoo with its first face, 1997 to early 2003, as the car with windows all round. The van without them has the same body, see car_post_kangoo.inc.
#ifdef KIT_CAR
KIT_CAR(VK_KANGOO, "Kangoo", VK_COMPACT, "A KANGOO", 5, true, 3, 0, kangooShape,
        {1.9975f, .765f, .825f}, 1.015f, .290f, .170f, 1.289f, -1.319f, .7025f, 1070, 55, 41, .93f, .88f, .62f, .60f, 1, 5, {-.06f, .66f, -.37f}, {.22f, 0, -1.42f}, 8500)
#else
// The mirrors of big vans are upright boxes with round corners, the kit makes eggs. This squares the housing and the glass that it has made; near version only.
static void boxMirrors(CarKit &k, CarModel &o) {
  const vec3 c = k.c.mirror, h = k.c.mirrorHalf;
  auto size = [](float a, float b, float e) { return powf(powf(fabsf(a), e) + powf(fabsf(b), e), 1 / e); };
  for (int w : {1, -1})
    for (auto &v : o.part[w > 0 ? VP_DOOR_FR : VP_DOOR_FL].v) {
      const vec3 d{(v.p.x - c.x) / h.x, (v.p.y - c.y) / h.y, (v.p.z * w - c.z) / h.z};
      const float g = size(d.y, d.z, 2.8f);
      if (fabsf(d.x) > 1.03f || g > 1.02f || g < .01f) continue;
      const float e = (1 - powf(1 - std::min(1.f, g), 1.7f)) / size(d.y, d.z, 7);
      v.p.y = c.y + d.y * e * h.y, v.p.z = (c.z + d.z * e * h.z) * w;
      if (v.n.x > -.5f && d.x > -.98f) v.n = norm(vec3{v.n.x * .8f, sgn(d.y) * powf(fabsf(d.y) / g, 4) * .9f, sgn(d.z) * powf(fabsf(d.z) / g, 4) * .9f * w});
    }
}
// The wall behind the seats of a van is a plain box in the kit. This fills what is left open between it and sides that lean inwards, up to `top` under the roof, and
// closes the inside of the sills, where the paint of the outside would show beside the carpet from x0 back to the wall.
static void vanWall(CarKit &k, CarModel &o, float top, float x0) {
  const auto &i = k.c.cabin;
  MB m(&o.body);
  vec3 p, n;
  auto wide = [&](float x, float y) { return k.find(CarShape::SIDE, x, y, p, n) ? p.z - .030f : .5f; };
  const float x = i.wall + .002f;
  m.st = i.pillar;
  for (int a = 0; a < 7; a++) {
    const float y0 = lerp(i.floor - .05f, top, a / 7.f), y1 = lerp(i.floor - .05f, top, (a + 1) / 7.f), z0 = wide(x, y0), z1 = wide(x, y1);
    m.quad({x, y0, z0}, {x, y0, .30f}, {x, y1, .30f}, {x, y1, z1}), m.quad({x, y0, -.30f}, {x, y0, -z0}, {x, y1, -z1}, {x, y1, -.30f});
  }
  m.st = i.carpet;
  const float y0 = i.floor - .06f, y1 = i.floor + .07f, z0 = wide(x0, y0) - .03f, z1 = wide(x, y0) - .03f;
  m.quad({x, y0, z1}, {x0, y0, z0}, {x0, y1, z0 + .01f}, {x, y1, z1 + .01f}), m.quad({x0, y0, -z0}, {x, y0, -z1}, {x, y1, -z1 - .01f}, {x0, y1, -z0 - .01f});
  for (float s : {-1.f, 1.f}) m.box({(x + x0) * .5f, i.floor - .012f, (z0 - .045f) * s}, {(x0 - x) * .5f, .008f, .060f});
}
// What stands on the sides of a van: one of the four firms of the game, all of it lettering, so that the paint shows through; and for a van with an owner of its own his sign
static void vanSigns(CarKit &k, CarModel &o, vec2 lo, vec2 hi, float off, const vec4 *own) {
  for (int i = 0; i < (own ? 5 : 4); i++)
    for (int lr : {1, -1}) k.print(o.livery[i], CarShape::SIDE, lo, hi, i == 4 ? *own : CarSigns::van[i], lr, off);
}
// Off three photos solved together, which agree to 4 mm. They show the roof 1780 high; the maker's list says 1827, for an empty car.
static CarShape kangooBody(bool van) {
  typedef CarShape C;
  CarShape c;
  const C::Mm q{3995};
  c.plan = q.line({{0, 0}, {4, 200}, {14, 360}, {42, 505}, {80, 600}, {134, 680}, {205, 745}, {293, 795}, {385, 822}, {480, 827}, {700, 827}, {1000, 825}, {2000, 825}, {3000, 825}, {3400, 827}, {3700, 827}, {3810, 824}, 
                  {3880, 803}, {3926, 745}, {3956, 640}, {3978, 480}, {3992, 250}, {3995, 0}});
  // 10 lines along the car
  auto rib = [&](float x, float z, C::Line p) { c.rib.push_back({{q.x(x), z * .001f}, p}); };
  rib(0, 0, {{0.265f, 0.075f}, {0.322f, 0.032f}, {0.414f, 0.008f}, {0.500f, 0}, {0.606f, 0.036f}, {0.690f, 0.078f}, {0.785f, 0.101f}, {0.793f, 0.104f}, {0.797f, 0.106f}, {0.800f, 0.107f}});
  rib(4, 199.7, {{0.264f, 0.072f}, {0.321f, 0.030f}, {0.414f, 0.007f}, {0.500f, 0.001f}, {0.607f, 0.036f}, {0.688f, 0.076f}, {0.785f, 0.099f}, {0.794f, 0.102f}, {0.798f, 0.104f}, {0.801f, 0.106f}});
  rib(13.9, 359.2, {{0.263f, 0.066f}, {0.320f, 0.025f}, {0.414f, 0.006f}, {0.503f, 0.003f}, {0.611f, 0.036f}, {0.688f, 0.072f}, {0.785f, 0.094f}, {0.795f, 0.098f}, {0.800f, 0.101f}, {0.804f, 0.104f}});
  rib(41.3, 502.9, {{0.261f, 0.046f}, {0.319f, 0.014f}, {0.414f, 0.003f}, {0.508f, -0.004f}, {0.616f, 0.031f}, {0.690f, 0.075f}, {0.788f, 0.108f}, {0.817f, 0.114f}, {0.830f, 0.114f}, {0.836f, 0.117f}});
  rib(80.9, 601.6, {{0.259f, 0.033f}, {0.317f, 0.007f}, {0.414f, 0}, {0.512f, -0.009f}, {0.617f, 0.023f}, {0.696f, 0.069f}, {0.791f, 0.100f}, {0.844f, 0.110f}, {0.858f, 0.116f}, {0.864f, 0.119f}});
  rib(132.9, 678.7, {{0.257f, 0.025f}, {0.313f, 0.007f}, {0.414f, -0.002f}, {0.516f, -0.012f}, {0.618f, 0.015f}, {0.700f, 0.056f}, {0.792f, 0.079f}, {0.862f, 0.098f}, {0.879f, 0.109f}, {0.885f, 0.114f}});
  rib(201.1, 742.1, {{0.256f, 0.035f}, {0.307f, 0.011f}, {0.416f, -0.001f}, {0.523f, -0.007f}, {0.610f, 0.011f}, {0.706f, 0.035f}, {0.793f, 0.047f}, {0.870f, 0.074f}, {0.886f, 0.090f}, {0.897f, 0.097f}});
  rib(293.2, 795.1, {{0.255f, 0.051f}, {0.300f, 0.018f}, {0.420f, -0.001f}, {0.531f, -0.005f}, {0.595f, 0.008f}, {0.716f, 0.020f}, {0.795f, 0.023f}, {0.875f, 0.053f}, {0.898f, 0.082f}, {0.915f, 0.102f}});
  rib(382.4, 821.5, {{0.255f, 0.061f}, {0.300f, 0.020f}, {0.420f, 0.005f}, {0.531f, 0.002f}, {0.591f, 0.008f}, {0.721f, 0.020f}, {0.799f, 0.024f}, {0.886f, 0.052f}, {0.922f, 0.085f}, {0.937f, 0.113f}});
  rib(475.3, 826.8, {{0.255f, 0.060f}, {0.300f, 0.014f}, {0.420f, 0.002f}, {0.530f, 0}, {0.590f, 0.002f}, {0.725f, 0.016f}, {0.805f, 0.017f}, {0.899f, 0.042f}, {0.940f, 0.077f}, {0.957f, 0.111f}});
  rib(701.7, 827, {{0.255f, 0.061f}, {0.300f, 0.024f}, {0.420f, 0.012f}, {0.530f, 0.008f}, {0.610f, 0.009f}, {0.730f, 0.006f}, {0.820f, 0.003f}, {0.925f, 0.020f}, {0.977f, 0.066f}, {1.005f, 0.108f}});
  rib(901.5, 825.7, {{0.255f, 0.062f}, {0.300f, 0.024f}, {0.420f, 0.013f}, {0.530f, 0.009f}, {0.610f, 0.010f}, {0.730f, 0.006f}, {0.820f, 0.002f}, {0.911f, 0.011f}, {1.004f, 0.063f}, {1.044f, 0.116f}});
  rib(1034.7, 824.8, {{0.255f, 0.062f}, {0.300f, 0.024f}, {0.420f, 0.013f}, {0.530f, 0.010f}, {0.610f, 0.010f}, {0.730f, 0.007f}, {0.820f, 0.002f}, {0.904f, 0.007f}, {1.010f, 0.057f}, {1.065f, 0.124f}});
  rib(1127.9, 824.5, {{0.255f, 0.062f}, {0.300f, 0.024f}, {0.420f, 0.013f}, {0.530f, 0.010f}, {0.610f, 0.010f}, {0.730f, 0.008f}, {0.820f, 0.002f}, {0.901f, 0.005f}, {0.997f, 0.050f}, {1.080f, 0.133f}});
  rib(1221.1, 824.3, {{0.255f, 0.062f}, {0.300f, 0.024f}, {0.420f, 0.013f}, {0.530f, 0.010f}, {0.610f, 0.010f}, {0.730f, 0.008f}, {0.820f, 0.002f}, {0.900f, 0.004f}, {0.974f, 0.036f}, {1.053f, 0.102f}});
  rib(1314.3, 824.2, {{0.255f, 0.062f}, {0.300f, 0.024f}, {0.420f, 0.013f}, {0.530f, 0.010f}, {0.610f, 0.010f}, {0.730f, 0.008f}, {0.820f, 0.002f}, {0.900f, 0.003f}, {0.947f, 0.014f}, {1.004f, 0.047f}});
  rib(1420.9, 824.3, {{0.255f, 0.062f}, {0.300f, 0.024f}, {0.420f, 0.013f}, {0.530f, 0.010f}, {0.610f, 0.010f}, {0.730f, 0.008f}, {0.820f, 0.002f}, {0.900f, 0.003f}, {0.945f, 0.012f}, {0.983f, 0.018f}});
  rib(2206.6, 824.9, {{0.262f, 0.062f}, {0.306f, 0.024f}, {0.420f, 0.013f}, {0.530f, 0.010f}, {0.610f, 0.010f}, {0.730f, 0.006f}, {0.820f, 0}, {0.900f, 0.002f}, {0.945f, 0.010f}, {0.982f, 0.017f}});
  rib(3005.6, 825, {{0.285f, 0.062f}, {0.330f, 0.024f}, {0.432f, 0.012f}, {0.540f, 0.009f}, {0.615f, 0.008f}, {0.732f, 0.004f}, {0.820f, 0}, {0.900f, 0.002f}, {0.945f, 0.010f}, {0.982f, 0.017f}});
  rib(3405.2, 827, {{0.292f, 0.060f}, {0.338f, 0.022f}, {0.440f, 0.006f}, {0.548f, 0.003f}, {0.625f, 0.003f}, {0.735f, 0.002f}, {0.820f, 0.002f}, {0.900f, 0.004f}, {0.945f, 0.012f}, {0.982f, 0.025f}});
  rib(3604.9, 827.9, {{0.323f, 0.058f}, {0.368f, 0.017f}, {0.455f, 0.002f}, {0.558f, 0.001f}, {0.641f, 0.001f}, {0.735f, 0.005f}, {0.820f, 0.011f}, {0.900f, 0.016f}, {0.945f, 0.024f}, {0.982f, 0.037f}});
  rib(3724.8, 827.1, {{0.343f, 0.058f}, {0.389f, 0.015f}, {0.468f, 0.001f}, {0.560f, 0.001f}, {0.652f, 0.001f}, {0.726f, 0.037f}, {0.820f, 0.043f}, {0.900f, 0.047f}, {0.945f, 0.052f}, {0.981f, 0.060f}});
  rib(3804.5, 824.9, {{0.352f, 0.075f}, {0.399f, 0.029f}, {0.477f, 0.007f}, {0.560f, 0.006f}, {0.660f, 0.010f}, {0.718f, 0.085f}, {0.820f, 0.089f}, {0.900f, 0.092f}, {0.945f, 0.094f}, {0.979f, 0.099f}});
  rib(3880.6, 802.6, {{0.357f, 0.087f}, {0.407f, 0.038f}, {0.486f, 0.007f}, {0.560f, 0.003f}, {0.664f, 0.016f}, {0.715f, 0.115f}, {0.820f, 0.119f}, {0.900f, 0.121f}, {0.945f, 0.123f}, {0.978f, 0.127f}});
  rib(3928.8, 739.7, {{0.362f, 0.071f}, {0.411f, 0.037f}, {0.490f, 0.012f}, {0.559f, 0.009f}, {0.664f, 0.020f}, {0.713f, 0.112f}, {0.820f, 0.113f}, {0.900f, 0.114f}, {0.945f, 0.115f}, {0.977f, 0.118f}});
  rib(3956.6, 637.2, {{0.366f, 0.059f}, {0.414f, 0.032f}, {0.493f, 0.007f}, {0.557f, 0.005f}, {0.662f, 0.015f}, {0.711f, 0.097f}, {0.820f, 0.098f}, {0.900f, 0.099f}, {0.945f, 0.101f}, {0.976f, 0.103f}});
  rib(3978.1, 478.9, {{0.370f, 0.055f}, {0.415f, 0.025f}, {0.495f, 0}, {0.555f, -0.002f}, {0.651f, 0.010f}, {0.710f, 0.087f}, {0.820f, 0.093f}, {0.900f, 0.097f}, {0.945f, 0.101f}, {0.976f, 0.104f}});
  rib(3991.9, 253, {{0.370f, 0.057f}, {0.415f, 0.020f}, {0.495f, 0.003f}, {0.555f, 0.001f}, {0.647f, 0.015f}, {0.712f, 0.076f}, {0.820f, 0.086f}, {0.900f, 0.092f}, {0.945f, 0.096f}, {0.976f, 0.100f}});
  rib(3995, 0, {{0.370f, 0.055f}, {0.415f, 0.017f}, {0.495f, 0.002f}, {0.555f, 0}, {0.645f, 0.015f}, {0.712f, 0.075f}, {0.820f, 0.085f}, {0.900f, 0.092f}, {0.945f, 0.096f}, {0.976f, 0.100f}});
  c.arch[0] = {.300f, .290f, .012f, .11f};
  c.arch[1] = {.300f, .290f, .012f, .11f};
  auto post = [&](vec3 f, vec3 h, float bow, bool free) { c.post.push_back({{q.x(f.x), f.y * .001f, f.z * .001f}, {q.x(h.x), h.y * .001f, h.z * .001f}, bow, free}); };
  post({1000, 1042, 0}, {1590, 1562, 0}, .8f, true), post({1030, 1050, 400}, {1604, 1558, 350}, .7f, true), post({1126, 1080, 691}, {1652, 1540, 607}, .2f, false);
  post({1400, 983, 806}, {1850, 1620, 672}, .2f, false), post({1800, 982, 808}, {2050, 1645, 684}, .2f, false), post({2250, 982, 808}, {2290, 1662, 688}, .2f, false), post({2800, 982, 808}, {2800, 1672, 689}, .2f, false);
  post({3300, 982, 804}, {3270, 1672, 688}, .3f, false), post({3600, 982, 789}, {3550, 1668, 686}, .5f, false), post({3752, 980, 753}, {3692, 1662, 660}, .9f, false), post({3848, 976, 647}, {3760, 1664, 580}, 1.3f, false);
  post({3880, 976, 400}, {3768, 1684, 340}, 1.7f, false), post({3895, 976, 0}, {3772, 1698, 0}, 1.8f, false);
  c.side0 = 2, c.side1 = 9;
  c.bend = {{0, 0}, {.25f, .009f}, {.5f, .016f}, {.75f, .017f}, {1, 0}};
  c.crest = q.line({{1590, 1562}, {1640, 1597}, {1756, 1660}, {1881, 1705}, {2005, 1738}, {2199, 1762}, {2599, 1782}, {2994, 1786}, {3327, 1780}, {3581, 1762}, {3690, 1741}, {3742, 1720}, {3772, 1698}});
  c.round = 6;
  c.even = .20f;
  c.bonnet = q.line({{107, 800}, {177, 850}, {243, 890}, {352, 936}, {483, 977}, {626, 1015}, {742, 1038}, {834, 1052}});
  c.corner = q.x(262);
  c.bonnetRound = 2.6f;
  c.cowl = {{0, q.x(834)}, {.35f, q.x(858)}, {.58f, q.x(930)}, {.700f, q.x(1040)}};

  // ---- finishes ----
  const Finish paint = S(0xffffff, M_CARPAINT, .32f), grey = S(0x3a3e42, M_PLAIN, .62f), black = S(0x0a0b0c, M_PLAIN, .9f), band = S(0x0b0c0e, M_PLAIN, .10f), rubber = S(0x1a1b1d, M_PLAIN, .55f),
               clear = S(0xc8d2d6, M_PANE, .05f, 0, .02f), red = S(0xc81c26, M_PANE, .08f, 0, .50f), orange = S(0xe87814, M_PANE, .08f, 0, .50f);
  const int TUB = CarKit::TUB, UPPER = CarKit::UPPER, ROOF = CarKit::ROOF, COWL = CarKit::COWL;
  const vec3 cf{-.7071f, 0, .7071f};
  // ---- moving parts ----
  c.cut.push_back({C::DOOR_F, C::SIDE, q.side({{1185, 1153, 0}, {1115, 1067, -1}, {1077, 967, -1}, {1062, 825, -1}, {1055, 686, -1}, {1065, 541, -1}, {1118, 415, -1}, {1238, 335, -1}, {1330, 326, 0}, {2222, 342, 0}, {2228, 549, 0}, {2224, 1053, 0}, {2257, 1452, 0}, {2275, 1640, 0},
                                               {2120, 1634, -1}, {1964, 1613, -1}, {1840, 1580, -1}, {1727, 1532, -1}, {1600, 1455, -1}, {1390, 1303, -1}})});
  const C::Outline slider = q.side({{2222, 342, 0}, {2790, 350, 0}, {2902, 366, -1}, {3000, 431, -1}, {3051, 550, -1}, {3068, 669, -1}, {3076, 904, 0}, {3069, 1333, -1}, {3045, 1547, -1}, {3008, 1620, -1}, {2951, 1643, -1}, {2275, 1640, 0}, {2257, 1452, 0}, {2224, 1053, 0}, {2228, 549, 0}});
  if (!van) c.cut.push_back({C::DOOR_R, C::SIDE, slider});
  c.cut.push_back({C::BONNET, C::TOP, {}});
  c.cut.push_back({C::BONNET, C::FRONT, q.front({{-50, 691, 0}, {300, 693, 0}, {378, 697, 0}, {420, 745, -1}, {466, 786, -1}, {516, 852, -1}, {560, 886, 0}, {560, 1000, 0}, {-50, 1000, 0}}), 0, {}, {}, {}, 1, 0, TUB});
  if (!van) c.cut.push_back({C::GATE, C::BACK, q.front({{-50, 506, 0}, {600, 506, 30}, {668, 560, 30}, {668, 716, 0}, {656, 1000, 0}, {668, 1150, -1}, {672, 1356, -1}, {644, 1509, -1}, {616, 1626, 0}, {600, 1900, 0}, {-50, 1900, 0}}), 0, {}, {}, {}, 1, 0, TUB | UPPER});
  const C::Outline bumpF = q.corner({{-60, 611, -100, 0}, {38, 611, 0, 0}, {44, 612, 260, 0}, {74, 620, 500, 0}, {137, 622, 655, 0}, {222, 612, 742, 0}, {337, 594, 802, 0}, {460, 575, 826, 0}, {560, 560, 826, 0}, {560, 100, 826, 0}, {-60, 100, -100, 0}});
  const C::Outline bumpR = q.corner({{3500, 560, 826, 0}, {3545, 570, 826, 0}, {3585, 628, 826, 20}, {3640, 700, 818, 24}, {3700, 712, 800, 0}, {3752, 712, 770, 0}, {3808, 712, 716, 0}, {3850, 712, 650, 0}, {3890, 712, 480, 0}, {3916, 712, 250, 0}, {3920, 712, 0, 0}, {3920, 712, -100, 0}, {4100, 100, -100, 0}, {3500, 100, 826, 0}});
  c.cut.push_back({C::BUMP_F, C::CORNER_F, bumpF, 0, {}, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{410, 50, 0}, {406, 270, -1}, {408, 442, -1}, {461, 575, -1}, {559, 635, -1}, {669, 658, -1}, {775, 644, -1}, {877, 584, -1}, {955, 500, -1}, {999, 395, -1}, {1053, 268, 0}, {1060, 50, 0}}), .46f, {}, {}, {}, 2});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{3003, 50, 0}, {3006, 290, 0}, {3009, 370, -1}, {3050, 470, -1}, {3119, 549, -1}, {3216, 610, -1}, {3332, 638, -1}, {3448, 621, -1}, {3534, 570, -1}, {3583, 480, -1}, {3612, 353, -1}, {3616, 50, 0}}), .46f, {}, {}, {}, 2});
  // ---- the bumpers, never painted; behind they go up to the lamps, and the feet of the doors are of the same stuff ----
  c.cut.push_back({C::LAYER, C::CORNER_F, bumpF, 0, grey, {}, {}, 2, 0, TUB});
  c.cut.push_back({C::LAYER, C::CORNER_B, bumpR, 0, grey, {}, {}, 2, 0, TUB});
  // ---- the windscreen in its black frame, and the dark strip before it on which the wipers lie ----
  c.cut.push_back({C::LAYER, C::TOP, {{-9, 0, -9, 0}, {9, 0, -9, 0}, {9, 0, 9, 0}, {-9, 0, 9, 0}}, 0, S(0x1c1d1f, M_PLAIN, .6f), {}, {}, 2, 0, COWL});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 1000, 0}, {400, 1010, 0}, {680, 1050, 0}, {686, 1092, 0}, {650, 1300, -1}, {608, 1530, 26}, {350, 1552, -1}, {-50, 1557, 0}}), 0, band, {}, {}, 2, 0, UPPER});
  c.cut.push_back({C::SCREEN, C::FRONT, q.front({{-50, 1082, 0}, {350, 1088, -1}, {646, 1112, 36}, {620, 1290, -1}, {580, 1508, 36}, {330, 1532, -1}, {-50, 1538, 0}}), 0, {}, {}, {}, 1, 0, UPPER});
  // ---- side windows ----
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1212, 1012, 12}, {1330, 976, -1}, {1500, 984, 0}, {1794, 1000, 0}, {2076, 1006, -1}, {2140, 1044, -1}, {2170, 1126, -1}, {2210, 1480, -1}, {2199, 1552, -1}, {2141, 1572, -1}, {2022, 1558, -1}, {1881, 1528, -1}, {1772, 1482, -1}, {1604, 1389, -1}, {1396, 1246, -1}, {1253, 1100, -1}}), .002f, rubber, {}, {}, 1});
  c.cut.push_back({C::PANE, C::SIDE, q.side({{1412, 1000, 14}, {1794, 1013, 0}, {2070, 1021, -1}, {2120, 1054, -1}, {2151, 1126, -1}, {2190, 1480, -1}, {2180, 1540, -1}, {2141, 1554, -1}, {2022, 1541, -1}, {1881, 1511, -1}, {1782, 1466, -1}, {1615, 1374, -1}, {1412, 1230, 10}}), -.004f, {}, {}, {}, 1});
  {  // from far off a dark field
    const Finish dark = S(0x10161a, M_METAL, .07f, 0, .30f);
    c.cut.push_back({C::LAYER, C::SIDE, q.side({{1330, 990, 0}, {2140, 1014, 0}, {2196, 1546, 0}, {2000, 1546, 0}, {1410, 1240, 0}}), 0, dark, {}, {}, 2, 0, 255, 2});
    if (!van) {
      c.cut.push_back({C::LAYER, C::SIDE, q.side({{2320, 1020, 0}, {2985, 1040, 0}, {2970, 1550, 0}, {2350, 1550, 0}}), 0, dark, {}, {}, 2, 0, 255, 2});
      c.cut.push_back({C::LAYER, C::SIDE, q.side({{3140, 1050, 0}, {3690, 1070, 0}, {3600, 1550, 0}, {3130, 1560, 0}}), 0, dark, {}, {}, 2, 0, 255, 2});
    }
  }
  if (van) {  // a pressed field in the sheet where the car has windows
    c.cut.push_back({C::LAYER, C::SIDE, q.side({{2290, 1590, 90}, {2479, 1597, 0}, {3468, 1590, 0}, {3570, 1590, 100}, {3622, 1340, -1}, {3664, 1088, 80}, {2368, 1066, 70}}), -.008f, paint, {}, {}, 0});
  } else {
    // glued in, with a broad black edge
    c.cut.push_back({C::LAYER, C::SIDE, q.side({{3010, 1026, 90}, {2982, 1576, 90}, {2340, 1570, 90}, {2302, 1000, 90}}), .001f, band, {}, {}, 1});
    c.cut.push_back({C::PANE, C::SIDE, q.side({{2972, 1062, 60}, {2948, 1540, 60}, {2374, 1534, 60}, {2340, 1036, 60}}), -.002f, {}, {}, {}, 1});
    c.cut.push_back({C::LAYER, C::SIDE, q.side({{3716, 1046, 90}, {3673, 1339, -1}, {3604, 1574, 90}, {3106, 1582, 80}, {3144, 1034, 90}}), .001f, band, {}, {}, 1});
    c.cut.push_back({C::PANE, C::SIDE, q.side({{3672, 1082, 60}, {3636, 1330, -1}, {3574, 1538, 60}, {3146, 1545, 50}, {3180, 1070, 60}}), -.002f, {}, {}, {}, 1});
  }
  // the black strips over the roof, which rise from the corners of the windscreen
  c.cut.push_back({C::LAYER, C::TOP, {{q.x(1650), 0, .588f, 0}, {q.x(2400), 0, .600f, 0}, {q.x(3680), 0, .594f, 0}, {q.x(3680), 0, .606f, 0}, {q.x(2400), 0, .616f, 0}, {q.x(1650), 0, .614f, 0}}, .004f, rubber, {}, {}, 1, 0, ROOF});
  // ---- the nose ----
  const C::Outline slot = q.front({{-50, 684, 0}, {360, 684, 0}, {380, 626, 0}, {340, 621, 0}, {-50, 619, 0}});
  c.cut.push_back({C::LAYER, C::FRONT, slot, -.030f, black, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::FRONT, slot, 0, black, {}, {}, 2, 0, TUB, 2});
  c.bar.push_back({C::FRONT, {.004f, .655f}, {.366f, .655f}, .0085f, -.006f, S(0x232527, M_PLAIN, .6f)});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 431, 0}, {262, 431, 0}, {300, 426, 0}, {445, 408, 12}, {390, 392, 0}, {-50, 392, 0}}), -.036f, black, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 380, 0}, {400, 380, 8}, {372, 343, 14}, {-50, 340, 0}}), -.036f, black, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::FRONT, C::oval({0, .375f, .430f}, .024f, .024f, 0, {0, 0, 1}), .004f, S(0x25282b, M_PLAIN, .6f), {}, {}, 0, 0, TUB});  // the cap over the towing ring
  const C::Outline lamp = q.corner({{92, 690, 378, 0}, {118, 742, 420, -1}, {144, 786, 466, -1}, {174, 850, 516, -1}, {219, 881, 590, -1}, {258, 888, 683, -1}, {268, 868, 726, -1}, {268, 820, 756, -1}, {267, 771, 762, -1}, {266, 714, 764, 0}, {170, 697, 620, 0}, {112, 688, 480, 0}});
  c.cut.push_back({C::LAMP, C::CORNER_F, lamp, .075f, clear, S(0x9aa1a6, M_METAL, .30f, 0, .65f), S(0xa3adb2, M_METAL, .24f, 0, .40f), 2, 0, TUB});
  c.cut.push_back({C::LAMP, C::CORNER_F, C::oval({q.x(165), .780f, .600f}, .080f, .066f, .5f, cf), 0, clear, {}, S(0xe2e8ea, M_METAL, .16f, 0, .45f), 1, 0, TUB, 1});
  c.bulb.push_back({{q.x(178), .782f, .600f}, {.086f, .078f}, .060f, 0});
  c.grille.push_back({C::CORNER_F, q.corner({{120, 705, 470, 0}, {165, 790, 520, 0}, {200, 850, 570, 0}, {248, 860, 670, 0}, {258, 800, 730, 0}, {256, 724, 740, 0}, {170, 710, 620, 0}}), C::Grille::POSTS, .0115f, .0012f, -.004f, S(0xc6cdd0, M_METAL, .3f, 0, .5f)});
  c.cut.push_back({C::LAMP, C::CORNER_F, q.corner({{91, 628, 377, 0}, {92, 681, 376, 0}, {112, 680, 480, 0}, {170, 689, 620, 0}, {266, 706, 764, 0}, {266, 628, 764, 0}, {190, 626, 690, 0}, {130, 626, 560, 0}}), .030f, orange, S(0xf0a040, M_METAL, .3f, 0, .3f), S(0xc8620e, M_PLAIN, .12f), 2, 0, TUB});
  // ---- the tail: a dark strip at each corner with three lamps in it ----
  c.cut.push_back({C::LAYER, C::CORNER_B, q.corner({{3856, 1361, 664, -1}, {3830, 1352, 690, -1}, {3796, 1311, 724, -1}, {3768, 1240, 745, -1}, {3756, 1100, 756, -1}, {3752, 943, 764, -1}, {3756, 718, 764, 0}, {3846, 716, 652, 0}, {3846, 943, 652, 0}, {3848, 1100, 654, 0}, {3850, 1240, 658, 0}}), 0, grey, {}, {}, 1, 0, TUB | UPPER});
  const C::Outline lampR[3] = {q.corner({{3848, 1244, 660, 0}, {3836, 1240, 676, -1}, {3808, 1205, 706, -1}, {3790, 1140, 724, -1}, {3780, 1069, 734, 0}, {3846, 1069, 656, 0}}), q.corner({{3846, 1062, 656, 0}, {3800, 1056, 712, -1}, {3782, 1010, 734, -1}, {3782, 940, 734, -1}, {3800, 892, 714, -1}, {3846, 880, 656, 0}}),
                              q.corner({{3780, 940, 734, 0}, {3790, 890, 726, -1}, {3812, 868, 700, -1}, {3846, 862, 656, 0}, {3846, 738, 656, 0}, {3780, 738, 734, 10}})};
  const Finish ember = S(0xe43c3c, M_METAL, .30f, 0, .30f), dull = S(0x8e0d14, M_PLAIN, .12f);
  c.cut.push_back({C::LAMP, C::CORNER_B, lampR[0], .030f, red, ember, dull, 1, 0, TUB | UPPER});
  c.cut.push_back({C::LAMP, C::CORNER_B, lampR[2], .030f, red, ember, dull, 2, 0, TUB | UPPER});
  c.cut.push_back({C::LAMP, C::CORNER_B, lampR[1], .030f, S(0x7a2416, M_PANE, .08f, 0, .62f), S(0xc87a50, M_METAL, .3f, 0, .3f), S(0x5a1a12, M_PLAIN, .12f), 1, 0, TUB | UPPER});
  c.cut.push_back({C::LAYER, C::CORNER_B, q.corner({{3936, 624, 710, 0}, {3890, 624, 790, 0}, {3890, 553, 790, 0}, {3936, 553, 710, 0}}), .002f, S(0xa81219, M_PLAIN, .12f), {}, {}, 0, 0, TUB});  // reflectors
  c.cut.push_back({C::LAYER, C::BACK, q.front({{-50, 706, 0}, {660, 706, 0}, {660, 560, 24}, {600, 506, 24}, {-50, 506, 0}}), -.030f, S(0x36393d, M_PLAIN, .62f), {}, {}, 0, 0, TUB});  // the feet of the doors lie back between the horns of the bumper
  if (van) {
    // two doors, the left one wider: closed on the left, a window on the right
    c.cut.push_back({C::SEAM, C::BACK, q.front({{-50, 506, 0}, {600, 506, 30}, {668, 560, 30}, {668, 716, 0}, {656, 1000, 0}, {668, 1150, -1}, {672, 1356, -1}, {644, 1509, -1}, {616, 1626, -1}, {560, 1662, -1}, {300, 1690, -1}, {-50, 1696, 0}}), 0, {}, {}, {}, 1, 0, TUB | UPPER});
    c.cut.push_back({C::SEAM, C::BACK, q.front({{-50, 400, 0}, {150, 400, 0}, {150, 712, 0}, {152, 1130, -1}, {168, 1300, -1}, {200, 1480, -1}, {212, 1900, 0}, {-50, 1900, 0}}), 0, {}, {}, {}, 0, 1, TUB | UPPER});
    for (int s : {1, -1}) c.cut.push_back({C::LAYER, C::BACK, s > 0 ? q.front({{-50, 1640, 0}, {124, 1640, 70}, {106, 1360, -1}, {92, 1075, 70}, {-50, 1075, 0}}) : q.front({{-50, 1640, 0}, {300, 1636, 0}, {548, 1622, 90}, {600, 1320, -1}, {626, 1077, 60}, {300, 1075, 0}, {-50, 1075, 0}}), -.008f, paint, {}, {}, 0, s, TUB | UPPER});
    c.cut.push_back({C::LAYER, C::BACK, q.front({{236, 1640, 60}, {576, 1632, 80}, {604, 1380, -1}, {608, 1092, 80}, {200, 1088, 50}, {214, 1380, -1}}), .002f, band, {}, {}, 1, 1, TUB | UPPER});
    c.cut.push_back({C::SCREEN, C::BACK, q.front({{260, 1614, 44}, {554, 1606, 60}, {580, 1380, -1}, {584, 1118, 60}, {226, 1114, 36}, {238, 1380, -1}}), 0, {}, {}, {}, 1, 1, UPPER});
  } else {
    c.cut.push_back({C::LAYER, C::BACK, q.front({{-50, 1072, 0}, {300, 1072, 0}, {630, 1080, 90}, {610, 1420, -1}, {578, 1626, 90}, {300, 1640, 0}, {-50, 1642, 0}}), .001f, band, {}, {}, 1, 0, UPPER});
    c.cut.push_back({C::LAYER, C::BACK, q.front({{-50, 1090, 0}, {600, 1090, 0}, {560, 1610, 0}, {-50, 1620, 0}}), 0, S(0x10161a, M_METAL, .07f, 0, .30f), {}, {}, 2, 0, UPPER, 2});
    c.cut.push_back({C::SCREEN, C::BACK, q.front({{-50, 1108, 0}, {300, 1108, 0}, {590, 1114, 64}, {572, 1410, -1}, {544, 1590, 64}, {300, 1602, 0}, {-50, 1604, 0}}), 0, {}, {}, {}, 1, 0, UPPER});
  }
  c.cut.push_back({C::LAYER, C::BACK, q.front({{-50, 1688, 0}, {60, 1688, -1}, {85, 1670, -1}, {60, 1652, -1}, {-50, 1652, 0}}), .012f, S(0xa01218, M_PLAIN, .12f), {}, {}, 0});  // the third brake lamp
  // ---- the sides ----
  const float end = 2920;
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1165, 531, -1}, {1172, 556, -1}, {1200, 563, 0}, {2228, 577, 0}, {end - 34, 597, 0}, {end - 8, 588, -1}, {end, 565, -1}, {end - 8, 540, -1}, {end - 34, 533, 0}, {2228, 513, 0}, {1200, 499, 0}, {1172, 506, -1}}), .014f, grey, {}, {}, 1, 0, TUB});
  c.dish = {{{q.x(2057), .892f}, {.105f, .058f}, .022f}};
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1960, 912, 10}, {1985, 938, -1}, {2057, 942, -1}, {2130, 938, -1}, {2154, 912, -1}, {2140, 884, -1}, {2057, 876, -1}, {1975, 884, -1}}), .014f, S(0x1c1d1f, M_PLAIN, .5f), {}, {}, 1, 0, TUB});
  if (!van) {
    c.dish.push_back({{q.x(2420), .874f}, {.075f, .070f}, .020f});
    c.cut.push_back({C::LAYER, C::SIDE, q.side({{2346, 953, 10}, {2436, 953, 10}, {2436, 795, 10}, {2346, 795, 10}}), .014f, S(0x1c1d1f, M_PLAIN, .5f), {}, {}, 1, 0, TUB});
    c.cut.push_back({C::LAYER, C::SIDE, q.side({{3084, 966, 0}, {3712, 985, 0}, {3738, 952, -1}, {3712, 919, 0}, {3084, 906, 0}}), -.012f, S(0x101112, M_PLAIN, .6f), {}, {}, 1, 0, TUB});  // the rail of the sliding door
  }
  c.cut.push_back({C::LAYER, C::SIDE, C::oval({q.x(972), .875f, 0}, .035f, .020f, .2f), .007f, S(0xc05a10, M_PLAIN, .12f), {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, C::oval({q.x(3664), .820f, 0}, .067f, .082f, 0, {1, 0, 0}, 9), .003f, S(0x1c1d1f, M_PLAIN, .55f), {}, {}, 1, -1, TUB});  // the cap of the tank
  // ---- lights ----
  c.glow.push_back({LT_HEAD_R, C::CORNER_F, C::oval({q.x(178), .782f, .600f}, .078f, .070f, .3f, cf), 0xfff3dc, .55f});
  c.glow.push_back({LT_IND_R, C::CORNER_F, q.corner({{94, 634, 382, 0}, {95, 675, 384, 0}, {170, 683, 620, 0}, {262, 698, 756, 0}, {262, 634, 756, 0}}), 0xff9a1e, .30f});
  c.glow.push_back({LT_IND_R, C::SIDE, C::oval({q.x(972), .875f, 0}, .031f, .017f, .2f), 0xff9a1e, .30f});
  c.glow.push_back({LT_TAIL, C::CORNER_B, lampR[2], 0xa80f12, 0});
  c.glow.push_back({LT_BRAKE, C::CORNER_B, lampR[0], 0xff2214, .28f});
  c.glow.push_back({LT_IND_R, C::CORNER_B, q.corner({{3842, 1040, 662, 0}, {3806, 1036, 706, 0}, {3796, 975, 718, 0}, {3842, 975, 662, 0}}), 0xff9a1e, .30f});
  c.glow.push_back({LT_REV, C::CORNER_B, q.corner({{3842, 965, 662, 0}, {3796, 965, 718, 0}, {3806, 905, 706, 0}, {3842, 900, 662, 0}}), 0xf4f8ff, .22f});
  // ---- fitted to it ----
  c.mirror = {q.x(1385), 1.115f, .915f}, c.mirrorHalf = {.076f, .088f, .088f};
  c.mirrorF = S(0x24272a, M_PLAIN, .6f);
  c.plateF = {.472f, .010f}, c.plateR = {.866f, .004f}, c.plateOnR = van ? -1 : VP_TRUNK;
  if (van) c.plateRz = -.2565f;  // on the left door
  c.badgeF = {.772f, .004f}, c.badgeR = {0, 0}, c.badge = {.036f, .040f};
  c.aerial = {q.x(1600), .36f, 0};
  c.wiper = {{C::FRONT, {-.06f, 1.050f}, {-.02f, 1.082f}, {.52f, 1.094f}}, {C::FRONT, {-.60f, 1.070f}, {-.56f, 1.096f}, {-.02f, 1.086f}}};
  if (!van) c.wiper.push_back({C::BACK, {0, 1.082f}, {.02f, 1.110f}, {.46f, 1.118f}});
  C::Rim steel;  // the bare steel disc with small holes at its edge
  steel.kind = C::Rim::HOLES, steel.n = 8, steel.in = .080f, steel.out = .100f, steel.at = .74f, steel.dome = -.10f, steel.rim = .640f, steel.f = S(0x1d1f21, M_PLAIN, .5f), steel.cap = S(0x151617, M_PLAIN, .5f), steel.capR = .17f;
  C::Rim silver = steel;
  silver.f = S(0x8f9498, M_METAL, .45f, 0, .5f), silver.cap = S(0x6e7377, M_METAL, .4f, 0, .5f);
  C::Rim eight;  // a silver cap with eight short wide spokes, and one with a ring of leaves
  eight.kind = C::Rim::HOLES, eight.n = 8, eight.in = .175f, eight.out = .150f, eight.at = .760f, eight.egg = .35f, eight.dome = .12f, eight.rim = .660f, eight.nuts = 0, eight.f = S(0xa4a9ae, M_METAL, .36f, 0, .50f), eight.cap = S(0x8a8f94, M_METAL, .3f, 0, .5f), eight.capR = .20f;
  C::Rim leaves = eight;
  leaves.n = 12, leaves.in = .160f, leaves.out = .070f, leaves.at = .760f, leaves.egg = .2f, leaves.nuts = 4, leaves.capR = .12f;
  if (van) c.rims = {steel, steel, silver};
  else c.rims = {eight, eight, leaves};
  // ---- inside ----
  auto &i = c.cabin;
  i.helm = {q.x(1560), 1.030f, -.37f}, i.helmR = .190f, i.helmTilt = .62f;
  i.spokes = 4;
  i.floor = .36f, i.firewall = q.x(1010);
  i.dash = q.line({{1130, 1050}, {1280, 1078}, {1390, 1070}, {1440, 1040}, {1452, 970}, {1440, 890}, {1410, 800}, {1350, 700}, {1230, 620}});
  i.brow = 2;
  i.belt = 1.0f;
  i.rear = {-.92f, .66f, 0};
  i.shelf = 1.0f, i.shelfX0 = q.x(3340), i.shelfX1 = q.x(3820);
  i.dashF = S(0x2a2d31, M_PLAIN, .8f), i.dashLow = S(0x6d7073, M_PLAIN, .75f), i.seat = S(0x2c2f34, M_CLOTH, .9f), i.seatMid = S(0x44506a, M_CLOTH, .9f), i.door = S(0x55585c, M_PLAIN, .8f), i.pillar = S(0x9b9c9a, M_PLAIN, .85f), i.roof = S(0xb0b0ac, M_CLOTH, .95f),
  i.carpet = S(0x1b1c1e, M_CLOTH, .95f), i.strip = S(0, M_PLAIN, 0);
  if (van) i.rear = {0, 0, 0}, i.shelf = 0, i.wall = q.x(2430);
  c.more = [q, van](CarKit &k, CarModel &o, int lod, Mesh *) {
    if (lod) return;
    MB m(&o.body);
    // the open shelf above the windscreen, over the whole width
    m.st = S(0x8d8f8c, M_PLAIN, .8f);
    m.box({q.x(1830), 1.545f, 0}, {.135f, .008f, .55f}), m.box({q.x(1962), 1.560f, 0}, {.006f, .022f, .55f});
    if (!van) {
      for (Mesh *d : {&o.body, &o.part[VP_TRUNK]})  // the pale lining came out through the foot of the tailgate, which lies back in the bumper: further in, and dark
        for (auto &v : d->v)
          if (v.p.x < q.x(3650) && v.p.y < .76f && v.c[0] == 0x6d && v.c[1] == 0x70) {
            if (v.n.x > 0 && v.p.y < .74f) v.p.x += .045f;
            v.c[0] = 0x1b, v.c[1] = 0x1c, v.c[2] = 0x1e;
          }
      m.st = S(0x1b1c1e, M_CLOTH, .95f);
      for (float s : {-1.f, 1.f}) m.box({q.x(2100), .350f, .762f * s}, {1.0f, .060f, .004f}), m.box({q.x(2050), .345f, .720f * s}, {1.05f, .008f, .060f});  // the inside of the sills beside the carpet
      return;
    }
    vanWall(k, o, 1.700f, q.x(1130));
    vanSigns(k, o, {q.x(3560), 1.115f}, {q.x(2440), 1.550f}, -.004f, &CarSigns::post);
    k.print(o.livery[4], CarShape::BACK, {-.50f, 1.180f}, {-.03f, 1.364f}, CarSigns::post, 1, -.004f);
    vec3 p, n;
    // the black grip over the plate and the latch at the edge of the left door
    m.st = S(0x17181a, M_PLAIN, .5f);
    if (k.find(CarShape::BACK, .27f, .955f, p, n)) m.roundBox({p.x - .010f, .955f, -.268f}, {.016f, .014f, .168f}, .010f);
    if (k.find(CarShape::BACK, .084f, .878f, p, n)) m.roundBox({p.x - .006f, .878f, .084f}, {.014f, .093f, .054f}, .010f);
    for (float h : {1.290f, .740f})  // steel hinges
      for (float s : {-1.f, 1.f})
        if (k.find(CarShape::BACK, .690f, h, p, n)) m.st = S(0x9a9ea2, M_METAL, .4f, 0, .6f), m.box({p.x - .006f, p.y, p.z * s}, {.016f, .026f, .016f});
  };
  return c;
}
static CarShape kangooShape() {
  CarShape c = kangooBody(false);
  c.paints = {0x1f4f8f, 0x1f4f8f, 0xc9c2b7, 0xc9c2b7, 0x9fa4a7, 0x9fa4a7, 0x7a1b22, 0x1f4a3c, 0xedeeec, 0xebc61a};
  return c;
}
#endif
