// The taxi of Paris: the Peugeot 607 with its first face, and what makes a car a taxi: the white box on the roof with its three small lamps, the meter and the red number on
// the wing. The 406 of car_taxi406.inc wears the same. How such a file is made up: see cars_table.inc.
#ifdef KIT_CAR
KIT_CAR(VK_TAXI607, "Taxi", VK_CAB, "A TAXI", 5, false, 0, .65f, taxi607Shape,
        {2.4355f, .625f, .895f}, .815f, .332f, .215f, 1.4885f, -1.3115f, .765f, 1560, 100, 57, 1.00f, .95f, .60f, .52f, 1, 5, {.195f, .53f, -.38f}, {.49f, 0, -1.50f}, 14000)
#else
// x: where the box stands, from the middle of the car. LT_ROOF is the light in the box: free. The small lamps under it tell the tariff of a ride: LT_RED is the A of the day,
// LT_BLUE the B of the night; both are slots that only cars with a siren use otherwise.
static void taxiFittings(CarKit &k, CarModel &o, int lod, Mesh *all, float x) {
  typedef CarShape C;
  Mesh &body = all ? *all : o.body;
  vec3 p{0, 0, 0}, n;
  if (!k.find(C::TOP, x, .02f, p, n)) return;
  const float y0 = p.y + (lod > 1 ? .040f : .070f);
  const Finish white = S(0xf6f4ea, M_PLAIN, .35f);
  // half width and half depth of the box at some heights: hollow curve at the ends, front and back lean together
  static const vec3 SEC[] = {{0, .180f, .055f}, {.040f, .165f, .046f}, {.065f, .111f, .040f}, {.105f, .075f, .028f}, {.118f, .067f, .022f}};
  auto box = [&](MB &m, float out, int from, int to) {
    auto at = [&](int i, float sx, float sz) { return vec3{x + sx * (SEC[i].z + out), y0 + SEC[i].x, sz * (SEC[i].y + out)}; };
    for (int i = from; i < to; i += lod > 1 ? 2 : 1) {
      const int j = std::min(to, i + (lod > 1 ? 2 : 1));
      for (float s : {1.f, -1.f}) {
        m.quad(at(i, s, s), at(i, s, -s), at(j, s, -s), at(j, s, s));
        m.quad(at(i, -s, s), at(i, s, s), at(j, s, s), at(j, -s, s));
        if (s < 0) continue;
      }
    }
    m.quad(at(to, 1, 1), at(to, 1, -1), at(to, -1, -1), at(to, -1, 1));
  };
  MB m(&body);
  m.st = white;
  box(m, 0, 0, lod == 1 ? 3 : 4);
  m.st = S(0x17181a, M_PLAIN, .5f);
  if (!lod) {
    m.box({x, y0 - .004f, 0}, {.030f, .004f, .205f});
    for (float z : {-.14f, .14f}) m.box({x, p.y + .030f, z}, {.012f, .034f, .008f});
  }
  auto words = [&](MB &m, float out, float glow) {  // on both faces, which lean
    for (int e : {1, -1}) {
      auto on = [&](float h, float z) { return vec3{x + e * (lerp(.055f, .030f, h / .098f) + out), y0 + h, z * -e}; };
      m.st = S(0xffffff, M_SIGN, .4f, glow);
      m.quadUV(on(.004f, -.110f), on(.004f, .110f), on(.066f, .110f), on(.066f, -.110f), CarSigns::cabRoof[0]);
    }
  };
  if (lod < 2) words(m, .003f, 0);
  static const unsigned COL[] = {0xe6e8e4, 0xd2441f, 0x1b2c8c};
  for (int i = 0; i < 3 && lod < 2; i++) {  // seen from in front A stands on the left: that is the right side of the car
    const float z = (1 - i) * .095f;
    m.st = S(COL[i], M_PLAIN, .15f);
    if (lod) {  // in the street two flat faces do
      for (float e : {1.f, -1.f}) m.quad({x + e * .016f, y0 - .050f, z + e * .012f}, {x + e * .016f, y0 - .050f, z - e * .012f}, {x + e * .016f, y0 - .010f, z - e * .021f}, {x + e * .016f, y0 - .010f, z + e * .021f});
      continue;
    }
    m.cyl({x, y0 - .010f, z}, {x, y0 - .050f, z}, .021f, .012f, 10);
    if (i > 1) continue;
    MB l(&o.lit[i ? LT_BLUE : LT_RED]);
    l.st = S(i ? 0xff7a2a : 0xf4f6ff, M_GLOW, .3f, .9f);
    l.cyl({x, y0 - .009f, z}, {x, y0 - .051f, z}, .0225f, .0135f, 10);
  }
  if (!lod) {
    MB l(&o.lit[LT_ROOF]);
    l.st = S(0xfff6dc, M_GLOW, .3f, .42f);
    box(l, .0012f, 0, 4);
    words(l, .0050f, .30f);  // the light shines through the word as well: else it is a dark field in a bright box
    // the red number on the right wing behind the wheel, and the meter on the dashboard
    k.print(body, C::SIDE, {k.s.axF - .430f, .655f}, {k.s.axF - .270f, .710f}, CarSigns::cabMedal, 1, .004f, 2, 1);
    const vec3 t{k.c.cabin.dash[1].x, k.c.cabin.dash[1].y + .034f, .07f};
    m.st = S(0x141517, M_PLAIN, .6f);
    m.roundBox(t, {.030f, .026f, .075f}, .008f);
    m.st = S(0xff2a18, M_GLOW, .4f, .7f);
    for (int i = 0; i < 4; i++)  // its figures, no more than strokes at this size
      for (int j = 0; j < 3; j++) {
        const vec3 a = t + vec3{-.0312f, (j - 1) * .011f, -.042f + i * .024f + (i > 1) * .010f}, u{0, .0016f, 0}, w{0, 0, .0065f};
        m.quad(a - u - w, a - u + w, a + u + w, a + u - w);
      }
  }
}
// Outline, windows, lamps and doors as measured off four photos solved together, sizes from the maker's list; the sections between them after two photos. Mm: from the nose.
static CarShape taxi607Shape() {
  typedef CarShape C;
  CarShape c;
  const C::Mm q{4871};
  c.plan = q.line({{0, 0}, {3, 200}, {14, 340}, {45, 480}, {80, 545}, {125, 600}, {200, 660}, {300, 715}, {435, 780}, {590, 846}, {740, 872}, {947, 880}, {1300, 884}, {1700, 888}, {2100, 890}, {3000, 890}, {3500, 888}, {3747, 885}, {3920, 879},
                   {4100, 862}, {4330, 827}, {4450, 798}, {4570, 760}, {4670, 717}, {4760, 665}, {4802, 625}, {4829, 575}, {4848, 430}, {4861, 230}, {4871, 0}});
  // 11 lines along the car: underside, sill or lip, under the band, the band (three), over it, and four up to the bonnet, the glass or the lid. The nose lies far back over the bumper
  auto rib = [&](float x, float z, C::Line p) { c.rib.push_back({{q.x(x), z * .001f}, p}); };
  rib(0, 0, {{.196f, .150f}, {.262f, .105f}, {.400f, .062f}, {.448f, .014f}, {.490f, 0}, {.530f, .010f}, {.566f, .078f}, {.603f, .140f}, {.645f, .172f}, {.680f, .198f}, {.708f, .218f}});
  rib(14, 340, {{.198f, .140f}, {.264f, .098f}, {.400f, .056f}, {.448f, .013f}, {.490f, 0}, {.531f, .009f}, {.567f, .064f}, {.603f, .122f}, {.643f, .154f}, {.677f, .180f}, {.704f, .200f}});
  rib(45, 480, {{.200f, .128f}, {.266f, .090f}, {.400f, .050f}, {.448f, .012f}, {.490f, 0}, {.532f, .008f}, {.568f, .048f}, {.604f, .094f}, {.642f, .128f}, {.676f, .154f}, {.706f, .176f}});
  rib(125, 600, {{.203f, .112f}, {.268f, .080f}, {.400f, .042f}, {.448f, .011f}, {.490f, 0}, {.534f, .007f}, {.570f, .032f}, {.612f, .062f}, {.658f, .086f}, {.704f, .106f}, {.748f, .126f}});
  rib(200, 660, {{.206f, .104f}, {.270f, .074f}, {.400f, .038f}, {.448f, .010f}, {.490f, 0}, {.535f, .006f}, {.572f, .024f}, {.618f, .046f}, {.668f, .064f}, {.720f, .078f}, {.770f, .096f}});
  rib(300, 715, {{.210f, .098f}, {.272f, .068f}, {.400f, .034f}, {.448f, .010f}, {.490f, 0}, {.536f, .005f}, {.574f, .016f}, {.624f, .032f}, {.680f, .044f}, {.736f, .054f}, {.788f, .070f}});
  rib(435, 780, {{.214f, .094f}, {.275f, .064f}, {.400f, .031f}, {.448f, .010f}, {.490f, .001f}, {.536f, .004f}, {.576f, .010f}, {.632f, .020f}, {.694f, .027f}, {.758f, .037f}, {.809f, .056f}});
  rib(590, 846, {{.216f, .092f}, {.278f, .062f}, {.400f, .029f}, {.448f, .012f}, {.490f, .004f}, {.536f, .004f}, {.578f, .006f}, {.645f, .013f}, {.725f, .026f}, {.795f, .056f}, {.838f, .096f}});
  rib(947, 880, {{.206f, .085f}, {.285f, .055f}, {.400f, .028f}, {.460f, .016f}, {.500f, .009f}, {.540f, .008f}, {.600f, .006f}, {.700f, .009f}, {.805f, .030f}, {.873f, .072f}, {.907f, .132f}});
  rib(1312, 884, {{.190f, .086f}, {.226f, .050f}, {.400f, .022f}, {.470f, .012f}, {.508f, .008f}, {.546f, .007f}, {.610f, .004f}, {.720f, .005f}, {.838f, .026f}, {.912f, .078f}, {.948f, .172f}});
  rib(1500, 886, {{.188f, .082f}, {.225f, .040f}, {.400f, .018f}, {.472f, .011f}, {.512f, .008f}, {.550f, .007f}, {.612f, .003f}, {.720f, .003f}, {.822f, .020f}, {.884f, .058f}, {.918f, .118f}});
  rib(1650, 888, {{.187f, .080f}, {.223f, .036f}, {.400f, .016f}, {.473f, .010f}, {.513f, .008f}, {.552f, .007f}, {.614f, .002f}, {.720f, .002f}, {.812f, .015f}, {.866f, .043f}, {.898f, .082f}});
  rib(2100, 890, {{.187f, .076f}, {.220f, .034f}, {.400f, .014f}, {.478f, .009f}, {.518f, .008f}, {.558f, .007f}, {.620f, .001f}, {.720f, .001f}, {.812f, .013f}, {.874f, .042f}, {.912f, .079f}});
  rib(2530, 890, {{.187f, .076f}, {.216f, .034f}, {.400f, .014f}, {.488f, .009f}, {.528f, .008f}, {.568f, .007f}, {.628f, .001f}, {.728f, .001f}, {.826f, .013f}, {.893f, .042f}, {.934f, .079f}});
  rib(3050, 890, {{.190f, .076f}, {.222f, .034f}, {.402f, .014f}, {.502f, .009f}, {.542f, .008f}, {.582f, .007f}, {.640f, .001f}, {.740f, .001f}, {.846f, .013f}, {.917f, .043f}, {.960f, .081f}});
  rib(3400, 888, {{.196f, .078f}, {.230f, .038f}, {.405f, .016f}, {.505f, .009f}, {.546f, .007f}, {.588f, .006f}, {.645f, .001f}, {.750f, .002f}, {.860f, .016f}, {.935f, .050f}, {.980f, .092f}});
  rib(3700, 885, {{.215f, .085f}, {.262f, .052f}, {.410f, .024f}, {.505f, .011f}, {.548f, .007f}, {.590f, .006f}, {.650f, .004f}, {.760f, .005f}, {.880f, .023f}, {.962f, .068f}, {1.008f, .128f}});
  rib(4020, 872, {{.248f, .098f}, {.300f, .060f}, {.415f, .028f}, {.506f, .008f}, {.550f, 0}, {.593f, .005f}, {.626f, .014f}, {.755f, .012f}, {.895f, .036f}, {1.003f, .106f}, {1.060f, .226f}});
  rib(4200, 848, {{.262f, .100f}, {.314f, .062f}, {.420f, .028f}, {.512f, .008f}, {.556f, 0}, {.600f, .005f}, {.632f, .017f}, {.750f, .018f}, {.880f, .033f}, {.980f, .088f}, {1.046f, .186f}});
  rib(4330, 827, {{.272f, .104f}, {.320f, .066f}, {.424f, .030f}, {.518f, .008f}, {.562f, 0}, {.606f, .005f}, {.637f, .019f}, {.746f, .022f}, {.868f, .031f}, {.955f, .066f}, {1.032f, .144f}});
  rib(4570, 760, {{.288f, .090f}, {.332f, .052f}, {.430f, .024f}, {.528f, .009f}, {.573f, 0}, {.617f, .006f}, {.645f, .023f}, {.738f, .029f}, {.848f, .035f}, {.928f, .050f}, {.992f, .082f}});
  rib(4700, 700, {{.290f, .078f}, {.335f, .048f}, {.432f, .022f}, {.532f, .010f}, {.578f, 0}, {.621f, .007f}, {.648f, .027f}, {.735f, .034f}, {.843f, .042f}, {.915f, .058f}, {.966f, .078f}});
  rib(4829, 575, {{.291f, .072f}, {.337f, .044f}, {.434f, .022f}, {.536f, .010f}, {.581f, 0}, {.624f, .008f}, {.650f, .034f}, {.733f, .046f}, {.838f, .060f}, {.914f, .090f}, {.968f, .134f}});
  rib(4861, 230, {{.292f, .066f}, {.338f, .040f}, {.434f, .021f}, {.538f, .010f}, {.583f, 0}, {.625f, .008f}, {.650f, .040f}, {.731f, .056f}, {.830f, .072f}, {.914f, .118f}, {.975f, .182f}});
  rib(4871, 0, {{.292f, .064f}, {.338f, .039f}, {.434f, .021f}, {.538f, .010f}, {.583f, 0}, {.625f, .008f}, {.650f, .042f}, {.730f, .060f}, {.828f, .078f}, {.914f, .128f}, {.978f, .196f}});
  c.spare = {1, 3, 5, 8}, c.slack = 1.4f;
  c.arch[0] = {.366f, .318f, .008f, .070f};
  c.arch[1] = {.360f, .318f, .008f, .070f};
  auto post = [&](vec3 f, vec3 h, float bow, bool free) { c.post.push_back({{q.x(f.x), f.y * .001f, f.z * .001f}, {q.x(h.x), h.y * .001f, h.z * .001f}, bow, free}); };
  post({1240, 986, 0}, {2088, 1348, 0}, .25f, true), post({1280, 972, 400}, {2098, 1344, 310}, .20f, true), post({1376, 943, 712}, {2118, 1330, 556}, 0, false);
  post({1620, 895, 800}, {2230, 1343, 562}, .5f, false), post({2010, 908, 811}, {2370, 1354, 562}, 1, false), post({2530, 934, 811}, {2620, 1362, 560}, 1, false), post({2950, 955, 809}, {2950, 1360, 556}, 1, false);
  post({3400, 980, 796}, {3250, 1346, 543}, 1, false), post({4015, 1059, 646}, {3490, 1322, 516}, .5f, false), post({4065, 1094, 350}, {3482, 1339, 290}, .5f, true), post({4090, 1102, 0}, {3472, 1346, 0}, .5f, true);
  c.side0 = 2, c.side1 = 8;
  c.bend = {{0, 0}, {.25f, .013f}, {.5f, .024f}, {.72f, .021f}, {.88f, .010f}, {1, 0}};
  c.crest = q.line({{2088, 1348}, {2191, 1375}, {2290, 1395}, {2388, 1410}, {2582, 1428}, {2812, 1435}, {3041, 1427}, {3180, 1412}, {3300, 1391}, {3400, 1366}, {3472, 1346}});
  c.round = 3.2f;
  c.bonnet = q.line({{218, 708}, {282, 737}, {359, 771}, {451, 812}, {598, 864}, {784, 914}, {1008, 960}, {1130, 980}, {1200, 988}});
  c.corner = q.x(435);
  c.bonnetRound = 2.5f;
  c.cowl = {{0, q.x(1200)}, {.35f, q.x(1232)}, {.56f, q.x(1275)}, {.708f, q.x(1330)}};
  c.deck = q.line({{4112, 1100}, {4264, 1086}, {4433, 1049}, {4601, 1002}, {4676, 979}});
  c.cornerR = q.x(4700);
  c.deckRound = 4;
  c.deckFront = {{0, q.x(4112)}, {.35f, q.x(4088)}, {.55f, q.x(4058)}, {.645f, q.x(4032)}};
  c.paints = {0xa4a8ab, 0xa4a8ab, 0xa4a8ab, 0x14161a, 0x14161a, 0x1c2748, 0x1c2748, 0xecedec, 0x565c60};

  // ---- finishes ----
  const Finish paint = S(0xffffff, M_CARPAINT, .30f), rubber = S(0x1a1b1d, M_PLAIN, .55f), strip = S(0x1e1f21, M_PLAIN, .50f), black = S(0x0a0b0c, M_PLAIN, .9f), band = S(0x0b0c0e, M_PLAIN, .10f), bright = S(0xccd0d4, M_METAL, .16f, 0, .9f),
               clear = S(0xc8d2d6, M_PANE, .05f, 0, .02f), red = S(0xc4121f, M_PANE, .08f, 0, .50f);
  const int TUB = CarKit::TUB, UPPER = CarKit::UPPER;
  // ---- moving parts ----
  c.cut.push_back({C::DOOR_F, C::SIDE, q.side({{1476, 906, 0}, {1448, 850, -1}, {1424, 784, -1}, {1407, 673, -1}, {1410, 580, -1}, {1417, 500, -1}, {1426, 430, -1}, {1442, 372, 24}, {1480, 336, 0}, {2483, 346, 0}, {2484, 440, -1}, {2477, 543, -1}, {2480, 670, -1}, {2492, 800, -1}, {2529, 937, -1}, {2570, 1150, -1}, {2614, 1368, 0},
                                               {2415, 1368, -1}, {2250, 1349, -1}, {2127, 1306, -1}, {1991, 1260, -1}, {1808, 1174, -1}, {1615, 1053, -1}})});
  c.cut.push_back({C::DOOR_R, C::SIDE, q.side({{2483, 346, 0}, {3090, 331, 0}, {3160, 348, 24}, {3230, 392, -1}, {3279, 436, -1}, {3323, 489, -1}, {3395, 593, -1}, {3463, 698, -1}, {3551, 836, -1}, {3612, 940, -1}, {3658, 1022, -1}, {3668, 1056, -1}, {3634, 1114, -1}, {3526, 1182, -1}, {3385, 1254, -1}, {3200, 1314, -1}, {3012, 1354, -1},
                                               {2827, 1371, -1}, {2614, 1368, 0}, {2570, 1150, -1}, {2529, 937, -1}, {2492, 800, -1}, {2480, 670, -1}, {2477, 543, -1}, {2484, 440, -1}})});
  c.cut.push_back({C::BONNET, C::TOP, {}});
  // the lid: its top, and its face down to the bumper, with the inner ends of the lamps on it
  c.cut.push_back({C::GATE, C::TOP, {}});
  c.cut.push_back({C::GATE, C::BACK, q.front({{-50, 657, 0}, {556, 659, 24}, {584, 700, 0}, {596, 816, 0}, {607, 946, 0}, {612, 1012, 0}, {612, 1200, 0}, {-50, 1200, 0}}), 0, {}, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::BUMP_F, C::CORNER_F, q.corner({{770, 603, 874, 0}, {680, 602, 860, -1}, {590, 601, 846, -1}, {500, 602, 812, -1}, {420, 603, 765, -1}, {330, 601, 705, -1}, {262, 599, 645, -1}, {200, 596, 575, -1}, {150, 588, 470, -1}, {126, 574, 300, -1}, {118, 566, 0, -1}, {118, 566, -100, 0}, {-60, 100, -100, 0}, {780, 100, 880, 0}}), 0, {}, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::BUMP_R, C::CORNER_B, q.corner({{3930, 613, 879, 0}, {4050, 618, 868, -1}, {4200, 624, 846, -1}, {4330, 630, 824, -1}, {4570, 637, 757, -1}, {4700, 640, 698, -1}, {4829, 642, 573, -1}, {4861, 642, 229, -1}, {4871, 642, 0, -1}, {4871, 642, -100, 0}, {4960, 100, -100, 0}, {3920, 100, 885, 0}}), 0, {}, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{594, 50, 0}, {597, 250, -1}, {607, 367, -1}, {630, 445, -1}, {664, 510, -1}, {720, 580, -1}, {790, 634, -1}, {860, 670, -1}, {932, 685, -1}, {1002, 683, -1}, {1069, 672, -1}, {1140, 643, -1}, {1202, 599, -1}, {1284, 488, -1}, {1316, 377, -1}, {1326, 260, -1}, {1328, 50, 0}}), .50f, {}, {}, {}, 2});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{3346, 50, 0}, {3349, 260, -1}, {3359, 404, -1}, {3390, 468, -1}, {3434, 521, -1}, {3488, 580, -1}, {3550, 629, -1}, {3622, 662, -1}, {3696, 678, -1}, {3776, 678, -1}, {3856, 666, -1}, {3967, 603, -1}, {4061, 512, -1}, {4110, 406, -1}, {4124, 270, -1}, {4126, 50, 0}}), .50f, {}, {}, {}, 2});
  // ---- the windscreen and the rear window, each with a dark edge ----
  c.cut.push_back({C::LAYER, C::FRONT, C::front({{-.05f, .990f, 0}, {.40f, .976f, 0}, {.702f, .950f, 0}, {.690f, 1.010f, -1}, {.655f, 1.115f, -1}, {.605f, 1.235f, -1}, {.560f, 1.324f, .02f}, {.31f, 1.340f, -1}, {.10f, 1.344f, -1}, {-.05f, 1.344f, 0}}), 0, band, {}, {}, 2, 0, UPPER});
  c.cut.push_back({C::SCREEN, C::FRONT, C::front({{-.05f, 1.018f, 0}, {.35f, 1.006f, -1}, {.662f, .984f, .03f}, {.626f, 1.110f, -1}, {.576f, 1.232f, -1}, {.534f, 1.308f, .03f}, {.30f, 1.323f, -1}, {.10f, 1.327f, -1}, {-.05f, 1.327f, 0}}), 0, {}, {}, {}, 1, 0, UPPER});
  c.cut.push_back({C::LAYER, C::BACK, C::front({{-.05f, 1.108f, 0}, {.35f, 1.100f, -1}, {.622f, 1.070f, .03f}, {.608f, 1.130f, -1}, {.576f, 1.230f, -1}, {.532f, 1.322f, .05f}, {.30f, 1.337f, -1}, {.10f, 1.341f, -1}, {-.05f, 1.341f, 0}}), 0, band, {}, {}, 2, 0, UPPER});
  c.cut.push_back({C::SCREEN, C::BACK, C::front({{-.05f, 1.124f, 0}, {.35f, 1.117f, -1}, {.592f, 1.092f, .05f}, {.576f, 1.150f, -1}, {.548f, 1.230f, -1}, {.506f, 1.306f, .05f}, {.30f, 1.321f, -1}, {.10f, 1.325f, -1}, {-.05f, 1.325f, 0}}), 0, {}, {}, {}, 1, 0, UPPER});
  // ---- side windows: one long bow in a thin bright frame, black posts between the doors ----
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1496, 900, 0}, {1645, 893, 0}, {1841, 899, 0}, {2191, 916, 0}, {2526, 933, 0}, {2568, 1150, -1}, {2608, 1352, 0}, {2415, 1350, -1}, {2228, 1327, -1}, {2127, 1287, -1}, {1991, 1241, -1}, {1808, 1154, -1}, {1615, 1033, -1}}), .001f, bright, {}, {}, 1});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{2536, 934, 0}, {2812, 947, 0}, {3267, 971, 0}, {3612, 979, 0}, {3654, 1040, 24}, {3614, 1102, -1}, {3514, 1164, -1}, {3374, 1235, -1}, {3194, 1293, -1}, {3012, 1333, -1}, {2827, 1351, -1}, {2618, 1352, 0}, {2578, 1150, -1}}), .001f, bright, {}, {}, 1});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1520, 915, 0}, {1640, 908, 0}, {1700, 909, 0}, {1700, 1070, 0}, {1600, 1003, -1}}), .001f, rubber, {}, {}, 0});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{2414, 929, 0}, {2525, 934, 0}, {2567, 1150, -1}, {2604, 1334, 0}, {2492, 1334, 0}, {2450, 1130, -1}}), .001f, band, {}, {}, 1});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{2537, 935, 0}, {2574, 937, 0}, {2612, 1150, -1}, {2650, 1334, 0}, {2615, 1334, 0}, {2579, 1150, -1}}), .001f, band, {}, {}, 0});
  c.cut.push_back({C::PANE, C::SIDE, q.side({{1662, 911, 6}, {1841, 916, 0}, {2191, 933, 0}, {2414, 944, 8}, {2446, 1130, -1}, {2486, 1332, 14}, {2415, 1331, -1}, {2228, 1308, -1}, {2127, 1269, -1}, {1991, 1222, -1}, {1808, 1135, -1}, {1670, 1048, 6}}), -.005f, {}, {}, {}, 1});
  c.cut.push_back({C::PANE, C::SIDE, q.side({{2580, 953, 8}, {2812, 964, 0}, {3284, 988, 4}, {3300, 1244, 4}, {3194, 1275, -1}, {3012, 1314, -1}, {2827, 1332, -1}, {2656, 1333, 18}, {2618, 1150, -1}}), -.005f, {}, {}, {}, 1});
  c.cut.push_back({C::PANE, C::SIDE, q.side({{3308, 989, 4}, {3600, 995, 0}, {3634, 1040, 20}, {3600, 1090, -1}, {3500, 1148, -1}, {3372, 1215, -1}, {3322, 1234, 4}}), -.004f, {}, {}, {}, 1});
  {  // from far off the windows of each side are two dark fields
    const Finish dark = S(0x10161a, M_METAL, .07f, 0, .30f);
    c.cut.push_back({C::LAYER, C::SIDE, q.side({{1540, 905, 0}, {2526, 940, 0}, {2606, 1340, 0}, {2228, 1315, 0}, {1900, 1186, 0}}), 0, dark, {}, {}, 2, 0, 255, 2});
    c.cut.push_back({C::LAYER, C::SIDE, q.side({{2536, 942, 0}, {3615, 988, 0}, {3560, 1125, 0}, {3194, 1282, 0}, {2618, 1342, 0}}), 0, dark, {}, {}, 2, 0, 255, 2});
  }
  // ---- the nose ----
  c.cut.push_back({C::LAYER, C::CORNER_F, q.corner({{610, 536, 851, 0}, {590, 536, 846, -1}, {435, 535, 780, -1}, {300, 534, 715, -1}, {200, 532, 660, -1}, {125, 530, 600, -1}, {80, 528, 545, -1}, {45, 526, 480, -1}, {26, 522, 412, -1}, {16, 512, 354, 14}, {18, 456, 344, 14}, {52, 447, 478, -1}, {87, 445, 542, -1}, {132, 443, 596, -1}, {206, 441, 656, -1},
                                                        {305, 440, 711, -1}, {440, 439, 776, -1}, {592, 439, 842, -1}, {610, 439, 847, 0}}), .009f, strip, {}, {}, 2, 0, TUB});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 302, 0}, {505, 306, 16}, {512, 360, -1}, {470, 402, 12}, {-50, 407, 0}}), -.040f, black, {}, {}, 1, 0, TUB});
  for (float h : {.328f, .354f, .380f}) c.bar.push_back({C::FRONT, {0, h}, {.490f, h}, .0042f, -.012f, S(0x1b1c1e, M_PLAIN, .55f)});
  c.cut.push_back({C::LAMP, C::CORNER_F, q.corner({{130, 392, 552, 12}, {150, 389, 588, -1}, {212, 371, 646, 12}, {212, 334, 634, 12}, {150, 319, 575, -1}, {124, 318, 542, 14}}), .034f, clear, S(0x9aa0a4, M_METAL, .30f, 0, .6f), S(0x8d9499, M_METAL, .20f, 0, .45f), 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::CORNER_F, q.corner({{610, 256, 780, 0}, {435, 250, 715, -1}, {300, 246, 655, -1}, {200, 242, 600, -1}, {125, 239, 540, -1}, {90, 236, 330, -1}, {85, 234, 0, -1}, {85, 234, -100, 0}, {60, 50, -100, 0}, {640, 50, 800, 0}}), .002f, S(0x1e1f21, M_PLAIN, .7f), {}, {}, 1, 0, TUB});
  // the grille: a flat bow in two halves, with a bright line round its foot, a painted bar across and a shield in the middle
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 700, 0}, {300, 698, -1}, {516, 690, 0}, {502, 670, -1}, {424, 624, -1}, {338, 590, -1}, {228, 575, -1}, {0, 570, -1}, {-50, 570, 0}}), .003f, bright, {}, {}, 0, 0, TUB});
  const C::Outline mouth = q.front({{-50, 697, 0}, {300, 694, -1}, {504, 687, 0}, {490, 672, -1}, {418, 632, -1}, {334, 599, -1}, {226, 584, -1}, {0, 579, -1}, {-50, 579, 0}});
  c.cut.push_back({C::LAYER, C::FRONT, mouth, -.028f, black, {}, {}, 2, 0, TUB});
  c.grille.push_back({C::FRONT, q.front({{92, 696, 0}, {300, 694, -1}, {504, 687, 0}, {490, 672, -1}, {418, 632, -1}, {334, 599, -1}, {226, 584, -1}, {92, 581, 0}}), C::Grille::SLATS, .0185f, .0032f, -.010f, S(0x26282b, M_PLAIN, .40f), 2});
  for (int i = 0; i < 2; i++) {
    const vec2 a = i ? vec2{.300f, .648f} : vec2{.090f, .642f}, b = i ? vec2{.478f, .660f} : vec2{.300f, .648f};
    c.bar.push_back({C::FRONT, a, b, .0120f, .002f, paint});
    c.bar.push_back({C::FRONT, a + vec2{0, .0135f}, b + vec2{0, .0135f}, .0026f, .005f, bright});
  }
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 713, 0}, {62, 712, 10}, {76, 690, -1}, {74, 650, -1}, {58, 604, -1}, {22, 573, -1}, {0, 570, -1}, {-50, 570, 0}}), .010f, bright, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 705, 0}, {57, 704, 8}, {67, 688, -1}, {65, 652, -1}, {50, 609, -1}, {18, 582, -1}, {0, 580, -1}, {-50, 580, 0}}), .006f, black, {}, {}, 1, 0, TUB});
  // the headlamp: an almond that climbs back over the wing. Its places lie as far behind the bumper as the skin does there
  c.cut.push_back({C::LAMP, C::CORNER_F, q.corner({{152, 597, 461, 0}, {180, 648, 515, -1}, {225, 703, 590, -1}, {312, 762, 660, -1}, {410, 800, 745, -1}, {464, 789, 784, 8}, {454, 758, 780, -1}, {398, 697, 750, -1}, {330, 640, 700, -1}, {262, 607, 640, -1}, {196, 598, 560, -1}}), .060f, clear, S(0xb9c0c4, M_METAL, .26f, 0, .60f), S(0x7c868d, M_METAL, .22f, 0, .40f), 2, 0, TUB});
  const vec3 cf{-.7071f, 0, .7071f}, cb{.7071f, 0, .7071f};
  const vec3 b0{q.x(182), .620f, .520f}, b1{q.x(252), .663f, .612f}, b2{q.x(392), .738f, .728f};
  c.cut.push_back({C::LAMP, C::CORNER_F, C::oval(b1, .056f, .044f, .2f, cf), 0, clear, {}, S(0xe2e8ea, M_METAL, .16f, 0, .45f), 1, 0, TUB, 1});
  c.bulb.push_back({b0, {.040f, .021f}, .034f, 0});
  c.bulb.push_back({b1, {.066f, .047f}, .052f, 0});
  c.bulb.push_back({b2, {.040f, .034f}, .036f, 2});
  c.grille.push_back({C::CORNER_F, q.corner({{244, 710, 604, 0}, {318, 756, 664, 0}, {398, 783, 722, 0}, {345, 722, 702, 0}, {270, 710, 640, 0}}), C::Grille::POSTS, .0120f, .0016f, -.012f, S(0xd6dadd, M_METAL, .2f, 0, .8f)});
  c.cut.push_back({C::SEAM, C::CORNER_F, C::oval({q.x(232), .574f, .640f}, .026f, .011f, .8f, cf, 8), 0, {}, {}, {}, 0, 0, TUB});  // its washer
  // ---- the tail ----
  c.cut.push_back({C::LAYER, C::CORNER_B, q.corner({{4050, 592, 868, 0}, {4200, 599, 848, -1}, {4330, 605, 827, -1}, {4570, 616, 760, -1}, {4700, 621, 700, -1}, {4802, 624, 625, -1}, {4829, 624, 575, -1}, {4848, 625, 430, -1}, {4861, 625, 230, -1}, {4871, 625, 0, -1}, {4871, 625, -100, 0}, {4866, 536, -100, 0}, {4866, 536, 0, -1}, {4856, 536, 229, -1},
                                                        {4843, 535, 428, -1}, {4823, 534, 571, -1}, {4796, 533, 620, -1}, {4694, 530, 695, -1}, {4564, 526, 755, -1}, {4326, 516, 823, -1}, {4200, 510, 845, -1}, {4050, 505, 866, 0}}), .008f, strip, {}, {}, 2, 0, TUB});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{-50, 520, 0}, {375, 520, 10}, {362, 420, 16}, {-50, 420, 0}}), -.016f, paint, {}, {}, 0, 0, TUB});  // the hollow of the plate
  c.cut.push_back({C::LAYER, C::BACK, q.front({{556, 455, 6}, {640, 455, 6}, {650, 416, 6}, {562, 416, 6}}), .003f, S(0xb01620, M_PLAIN, .15f), {}, {}, 0, 0, TUB});
  c.cut.push_back({C::LAYER, C::CORNER_B, q.corner({{4050, 286, 790, 0}, {4330, 308, 765, -1}, {4570, 314, 705, -1}, {4700, 316, 650, -1}, {4800, 318, 520, -1}, {4830, 318, 200, -1}, {4836, 318, 0, -1}, {4836, 318, -100, 0}, {4900, 60, -100, 0}, {4000, 60, 860, 0}}), .001f, S(0x202123, M_PLAIN, .7f), {}, {}, 1, 0, TUB});
  // the lamps: almonds that reach far round the corners, cut by the gap of the lid; fine level ribs behind the red glass
  const C::Outline outer = q.corner({{4322, 846, 802, 0}, {4400, 878, 785, -1}, {4510, 921, 745, -1}, {4590, 948, 702, -1}, {4660, 956, 650, -1}, {4696, 947, 611, 0}, {4752, 817, 600, 0}, {4700, 815, 655, -1}, {4630, 812, 710, -1}, {4480, 812, 762, -1}, {4380, 822, 790, -1}});
  const C::Outline inner = q.corner({{4704, 945, 601, 0}, {4744, 915, 540, -1}, {4762, 890, 480, -1}, {4778, 860, 400, -1}, {4785, 838, 336, 6}, {4787, 817, 346, 6}, {4780, 817, 470, -1}, {4760, 817, 591, 0}});
  c.cut.push_back({C::LAMP, C::CORNER_B, outer, .034f, red, S(0xd02a30, M_METAL, .30f, 0, .30f), S(0x8a0c14, M_PLAIN, .12f), 2, 0, TUB});
  c.cut.push_back({C::LAMP, C::CORNER_B, inner, .026f, S(0xd01824, M_PANE, .08f, 0, .50f), S(0xe03a3c, M_METAL, .30f, 0, .30f), S(0x9a1019, M_PLAIN, .12f), 1, 0, TUB});
  for (auto &p : {outer, inner}) c.grille.push_back({C::CORNER_B, p, C::Grille::SLATS, .0150f, .0022f, -.006f, S(0x7a0a12, M_PLAIN, .3f)});
  c.tailAt = {q.x(4700), .87f, .62f};
  // ---- the sides ----
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1322, 521, 0}, {1700, 528, 0}, {2122, 536, 0}, {2760, 549, 0}, {3334, 559, 14}, {3338, 536, -1}, {3326, 511, 12}, {2760, 501, 0}, {2122, 488, 0}, {1700, 480, 0}, {1330, 473, 0}}), .010f, strip, {}, {}, 1, 0, TUB});
  for (vec2 h : {vec2{2341, 802}, vec2{3373, 829}}) {  // handles: an oval frame in the colour of the car, a dark dip below the grip
    c.cut.push_back({C::SEAM, C::SIDE, C::oval({q.x(h.x), h.y * .001f, 0}, .092f, .027f, .6f), 0, {}, {}, {}, 0, 0, TUB});
    c.cut.push_back({C::LAYER, C::SIDE, C::oval({q.x(h.x), h.y * .001f - .006f, 0}, .066f, .015f, .5f), -.014f, S(0x111214, M_PLAIN, .5f), {}, {}, 1, 0, TUB});
    c.cut.push_back({C::LAYER, C::SIDE, C::oval({q.x(h.x), h.y * .001f + .004f, 0}, .080f, .011f, .5f), .012f, paint, {}, {}, 0, 0, TUB});
  }
  c.cut.push_back({C::LAYER, C::SIDE, C::oval({q.x(2458), .786f, 0}, .011f, .011f, 0, {1, 0, 0}, 6), .002f, S(0xb8bcc0, M_METAL, .25f, 0, .85f), {}, {}, 0, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, C::oval({q.x(1356), .602f, 0}, .028f, .016f, .1f, {1, 0, 0}, 10), .005f, S(0xc9d0d2, M_PLAIN, .10f), {}, {}, 0, 0, TUB});
  c.cut.push_back({C::SEAM, C::SIDE, C::oval({q.x(3860), .900f, 0}, .084f, .078f, .9f), 0, {}, {}, {}, 0, 1, TUB});
  // ---- lights ----
  c.glow.push_back({LT_HEAD_R, C::CORNER_F, C::oval(b0, .036f, .018f, .2f, cf), 0xfff3dc, .45f});
  c.glow.push_back({LT_HEAD_R, C::CORNER_F, C::oval(b1, .056f, .042f, .2f, cf), 0xfff3dc, .55f});
  c.glow.push_back({LT_IND_R, C::CORNER_F, C::oval(b2, .036f, .030f, 0, cf), 0xff9a1e, .35f});
  c.glow.push_back({LT_IND_R, C::SIDE, C::oval({q.x(1356), .602f, 0}, .026f, .014f, .1f), 0xff9a1e, .30f});
  c.glow.push_back({LT_TAIL, C::CORNER_B, q.corner({{4500, 868, 750, 0}, {4700, 868, 640, 0}, {4738, 822, 606, 0}, {4500, 820, 754, 0}}), 0xa80f12, 0});
  c.glow.push_back({LT_BRAKE, C::CORNER_B, q.corner({{4480, 878, 758, 0}, {4700, 876, 640, 0}, {4744, 822, 604, 0}, {4480, 818, 762, 0}}), 0xff2214, .28f});
  c.glow.push_back({LT_IND_R, C::CORNER_B, q.corner({{4420, 880, 778, 0}, {4590, 940, 702, 0}, {4668, 948, 636, 0}, {4690, 886, 630, 0}, {4460, 884, 768, 0}}), 0xff8a1e, .30f});
  c.glow.push_back({LT_REV, C::CORNER_B, q.corner({{4752, 880, 530, 0}, {4766, 868, 440, 0}, {4776, 830, 440, 0}, {4768, 826, 530, 0}}), 0xf4f8ff, .22f});
  // ---- fitted to it ----
  c.mirror = {q.x(1712), .992f, .912f}, c.mirrorHalf = {.066f, .056f, .098f};
  c.mirrorF = paint;
  c.plateF = {.462f, .012f}, c.plateR = {.478f, .010f}, c.plateOnR = VP_BUMP_R;
  c.badgeF = {.645f, .010f}, c.badgeR = {.800f, .006f}, c.badge = {.034f, .042f};
  c.aerial = {q.x(3330), .10f, 0};
  c.wiper = {{C::FRONT, {.42f, .988f}, {.02f, 1.012f}, {-.60f, 1.022f}}, {C::FRONT, {-.12f, .992f}, {.60f, 1.004f}, {.06f, 1.016f}}};
  c.stud = {{{q.x(1010), .004f, .30f}, {.012f, .006f, .009f}, S(0x101112, M_PLAIN, .5f), C::BONNET}};
  C::Rim six;  // six arms as broad outside as inside, a big round cap
  six.n = 6, six.in = .165f, six.out = .175f, six.rim = .640f, six.dome = -.06f, six.capR = .30f, six.cap = S(0xaeb3b8, M_METAL, .26f, 0, .8f), six.nuts = 0;
  C::Rim steel;  // the cheap one: a grey cap with small round holes
  steel.kind = C::Rim::HOLES, steel.n = 12, steel.in = .070f, steel.out = .070f, steel.at = .80f, steel.dome = .16f, steel.rim = .625f, steel.f = S(0x9a9fa4, M_METAL, .38f, 0, .50f), steel.cap = S(0x7c8186, M_METAL, .3f, 0, .5f), steel.capR = .22f;
  c.rims = {six, steel};
  // ---- inside ----
  auto &i = c.cabin;
  i.helm = {.610f, .885f, -.38f}, i.helmR = .192f, i.helmTilt = .42f;
  i.spokes = 4;
  i.floor = .235f, i.firewall = 1.17f;
  i.dash = {{1.050f, .948f}, {.94f, .956f}, {.835f, .950f}, {.790f, .925f}, {.785f, .860f}, {.798f, .785f}, {.823f, .705f}, {.885f, .630f}, {1.02f, .555f}};
  i.brow = 2, i.bench = .64f;
  i.rear = {-.74f, .55f, 0};
  i.shelf = .968f, i.shelfX0 = -1.16f, i.shelfX1 = -1.68f;
  i.dashF = S(0x1f2124, M_PLAIN, .8f), i.dashLow = S(0x2b2e32, M_PLAIN, .75f), i.seat = S(0x55585c, M_CLOTH, .85f), i.seatMid = S(0x6a6d70, M_CLOTH, .9f), i.door = S(0x33363a, M_PLAIN, .8f), i.pillar = S(0xa3a4a2, M_PLAIN, .85f), i.roof = S(0xb2b2ae, M_CLOTH, .95f),
  i.carpet = S(0x1d1e21, M_CLOTH, .95f), i.strip = S(0x8e9296, M_METAL, .3f, 0, .6f);
  c.more = [](CarKit &k, CarModel &o, int lod, Mesh *all) { taxiFittings(k, o, lod, all, .30f); };
  return c;
}
#endif
