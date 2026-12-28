// The fire engine of the Paris brigade: a pump on the chassis of the Renault Midlum of 2000, with a cab for the whole crew. The cab of this file is also that of the delivery lorry
// (car_delivery_lorry.inc). Siren, blue lamps and the places where it stands: see fireEngine() in gridlock.cpp.
#ifdef KIT_CAR
KIT_CAR(VK_FIRE_ENGINE, "Fire Engine", VK_TRUCK, "A FIRE ENGINE", 4, false, 0, 0, fireShape,
        {4.125f, 1.36f, 1.225f}, 1.75f, .505f, .285f, 2.725f, -1.228f, .950f, 10500, 175, 28, .86f, .78f, .60f, 1.08f, 0, 6, {2.99f, 1.70f, -.56f}, {3.66f, 0, -1.95f}, 120000)
#else
// The cab in millimetres behind the bumper. crew: a second row of seats with doors of its own; without it what lies behind the front doors is 1410 shorter.
static CarShape midlumCab(bool crew) {
  typedef CarShape C;
  CarShape c;
  const C::Mm q{8250};
  const float B = crew ? 1400 : 0;  // how much further back the rear wall is
  c.chassis = true;
  c.span = 1.5f;
  c.plan = q.line({{0, 0}, {4, 400}, {14, 680}, {38, 860}, {86, 985}, {165, 1066}, {270, 1102}, {400, 1105}, {900, 1105}, {1300, 1105}, {1560 + B, 1105}, {1650 + B, 1092}, {1698 + B, 1040}, {1712 + B, 930}, {1716 + B, 500}, {1716 + B, 0}});
  // foot, its edge, the bumper, its upper edge, the shadow above it, the foot of the nose, how it bulges, its foremost line, up to the glass
  auto rib = [&](float x, float z, C::Line p) { c.rib.push_back({{q.x(x), z * .001f}, p}); };
  rib(0, 0, {{.530f, .022f}, {.560f, .002f}, {.680f, .004f}, {.940f, .030f}, {1.020f, .050f}, {1.046f, .072f}, {1.190f, .016f}, {1.380f, .005f}, {1.510f, .010f}, {1.740f, .064f}, {1.830f, .088f}});
  rib(14, 680, {{.530f, .022f}, {.560f, .002f}, {.680f, .003f}, {.940f, .026f}, {1.020f, .044f}, {1.046f, .070f}, {1.190f, .018f}, {1.380f, .008f}, {1.510f, .013f}, {1.744f, .066f}, {1.838f, .090f}});
  rib(86, 985, {{.530f, .012f}, {.560f, -.010f}, {.680f, -.008f}, {.940f, .008f}, {1.020f, .024f}, {1.046f, .062f}, {1.190f, .026f}, {1.380f, .016f}, {1.510f, .020f}, {1.755f, .066f}, {1.856f, .094f}});
  rib(165, 1066, {{.525f, -.010f}, {.556f, -.034f}, {.680f, -.034f}, {.940f, -.022f}, {1.020f, -.006f}, {1.046f, .050f}, {1.190f, .020f}, {1.380f, .012f}, {1.510f, .014f}, {1.762f, .046f}, {1.868f, .070f}});
  rib(270, 1102, {{.520f, -.020f}, {.550f, -.044f}, {.680f, -.045f}, {.940f, -.036f}, {1.020f, -.020f}, {1.046f, .034f}, {1.190f, .008f}, {1.380f, .004f}, {1.510f, .004f}, {1.770f, .022f}, {1.880f, .036f}});
  rib(372, 1105, {{.460f, -.014f}, {.500f, -.044f}, {.660f, -.045f}, {.940f, -.040f}, {1.020f, -.026f}, {1.046f, .022f}, {1.190f, .002f}, {1.380f, 0}, {1.510f, 0}, {1.780f, .016f}, {1.900f, .028f}});
  rib(400, 1105, {{.390f, .030f}, {.430f, .012f}, {.660f, .008f}, {.940f, .004f}, {1.020f, .002f}, {1.050f, 0}, {1.190f, 0}, {1.380f, 0}, {1.510f, 0}, {1.780f, .016f}, {1.905f, .028f}});
  for (float x : {900.f, 1300.f, 1560.f + B}) rib(x, 1105, {{.390f, .030f}, {.430f, .012f}, {.660f, .008f}, {.940f, .004f}, {1.020f, .002f}, {1.060f, 0}, {1.190f, 0}, {1.380f, 0}, {1.560f, 0}, {1.780f, .016f}, {1.925f, .030f}});
  rib(1698 + B, 1040, {{.390f, .030f}, {.430f, .012f}, {.660f, .008f}, {.940f, .004f}, {1.020f, .002f}, {1.060f, 0}, {1.190f, 0}, {1.380f, 0}, {1.560f, .004f}, {1.780f, .012f}, {1.925f, .018f}});
  rib(1716 + B, 0, {{.390f, .030f}, {.430f, .012f}, {.660f, .008f}, {.940f, .004f}, {1.020f, .002f}, {1.060f, 0}, {1.190f, 0}, {1.380f, 0}, {1.560f, .006f}, {1.780f, .012f}, {1.925f, .016f}});
  c.fold = {4, 5}, c.foldFar = {5};
  c.arch[0] = {.50f, .49f, 0, .05f}, c.arch[1] = {.1f, -3, 0, .05f};
  auto post = [&](vec3 f, vec3 h, float bow, bool free) { c.post.push_back({{q.x(f.x), f.y * .001f, f.z * .001f}, {q.x(h.x), h.y * .001f, h.z * .001f}, bow, free}); };
  post({98, 1834, 0}, {402, 2772, 0}, 0, true), post({116, 1838, 480}, {410, 2770, 470}, 0, true), post({196, 1854, 830}, {436, 2756, 810}, 0, true), post({352, 1900, 1070}, {500, 2718, 1022}, .4f, false);
  const float R = crew ? 28 : 0;  // the roof climbs a little to the rear
  post({640, 1915, 1077}, {680, 2738, 1044}, 1, false), post({1100, 1925, 1075}, {1120, 2742 + R * .3f, 1048}, 1, false), post({1500 + B * .6f, 1925, 1075}, {1490 + B * .6f, 2744 + R * .7f, 1048}, 1, false), post({1580 + B, 1925, 1075}, {1560 + B, 2742 + R, 1046}, 1, false);
  post({1690 + B, 1925, 1022}, {1644 + B, 2742 + R, 990}, .4f, false), post({1700 + B, 1925, 900}, {1652 + B, 2775 + R, 800}, 0, false), post({1700 + B, 1925, 450}, {1658 + B, 2800 + R, 400}, 0, false), post({1700 + B, 1925, 0}, {1660 + B, 2806 + R, 0}, 0, false);
  c.side0 = 3, c.side1 = 8;
  c.bend = {{0, 0}, {.5f, .003f}, {.93f, .009f}, {1, 0}};
  c.crest = q.line({{402, 2772}, {430, 2812}, {484, 2848}, {556, 2888}, {720, 2922}, {1167, 2950}, {1430 + B * .7f, 2960 + R}, {1540 + B, 2958 + R}, {1606 + B, 2924 + R}, {1642 + B, 2868 + R}, {1660 + B, 2806 + R}});
  c.round = 7;
  c.even = .12f;
  c.bonnet = q.line({{88, 1830}, {93, 1832}, {97, 1833}});
  c.corner = q.x(180);
  c.bonnetRound = 8;
  c.cowl = {{0, q.x(97)}, {.48f, q.x(115)}, {.83f, q.x(194)}, {1.03f, q.x(300)}};
  c.even = .10f;

  const Finish paint = S(0xffffff, M_CARPAINT, .32f), rubber = S(0x101112, M_PLAIN, .6f), black = S(0x0b0c0d, M_PLAIN, .55f), band = S(0x0c0d0f, M_PLAIN, .12f), clear = S(0xd4dcde, M_PANE, .05f, 0, .03f), dark = S(0x10161a, M_METAL, .07f, 0, .30f),
               orange = S(0xd8720c, M_PLAIN, .10f), alu = S(0xb8bcc0, M_METAL, .34f, 0, .7f), bumper = crew ? S(0xe6e7e3, M_PLAIN, .32f) : S(0x35383c, M_PLAIN, .6f);
  const int TUB = CarKit::TUB, UPPER = CarKit::UPPER, COWL = CarKit::COWL;
  auto cut = [&](C::What w, C::From f, C::Outline p, float a, Finish s, int far = 1, int lr = 0, int sheets = 255, int first = 0) { c.cut.push_back({w, f, p, a, s, {}, {}, far, lr, sheets, first}); };
  auto rect = [&](float x0, float h0, float x1, float h1, float r = 0) { return q.side({{x0, h0, r}, {x1, h0, r}, {x1, h1, r}, {x0, h1, r}}); };
  auto flat = [&](float z0, float h0, float z1, float h1, float r = 0) { return q.front({{z0, h0, r}, {z1, h0, r}, {z1, h1, r}, {z0, h1, r}}); };
  // ---- doors and the opening over the wheel, which takes along all that would hang below the cab behind it
  cut(C::DOOR_F, C::SIDE, q.side({{388, 1078, 20}, {863, 1078, 60}, {1039, 1292, -1}, {1214, 1365, -1}, {1339, 1380, 0}, {1348, 2751, 40}, {545, 2751, 40}, {470, 2560, 0}, {392, 1900, 0}}), 0, {}, 1);
  if (crew) cut(C::DOOR_R, C::SIDE, q.side({{1887, 1082, 20}, {2443, 1083, 60}, {2661, 1281, -1}, {2806, 1374, 0}, {2985, 1378, 20}, {2985, 2768, 40}, {2147, 2768, 40}, {2140, 2720, 0}, {1890, 1930, 0}}), 0, {}, 1);
  cut(C::ARCH, C::SIDE, q.side({{846, 100, 0}, {846, 800, 0}, {914, 961, -1}, {958, 1091, -1}, {1050, 1165, -1}, {1162, 1208, -1}, {1290, 1226, -1}, {1423, 1223, -1}, {1560, 1204, -1}, {1700, 1150, 0}, {1740 + B, crew ? 1076.f : 1150.f, 0}, {1800 + B, crew ? 1076.f : 1150.f, 0}, {1800 + B, 100, 0}}), .74f, {}, 2);
  // ---- the bumper and what is in it
  cut(C::LAYER, C::FRONT, q.front({{-50, 100, 0}, {1300, 100, 0}, {1300, 1022, 0}, {-50, 1022, 0}}), 0, bumper, 2, 0, TUB);
  cut(C::LAYER, C::SIDE, rect(-60, 100, 384, 1022), 0, bumper, 2, 0, TUB);
  cut(C::LAYER, C::FRONT, flat(-50, 1022, 1300, 1050), 0, black, 1, 0, TUB), cut(C::LAYER, C::SIDE, rect(-60, 1022, 384, 1050), 0, black, 1, 0, TUB);
  cut(C::LAYER, C::SIDE, rect(396, 389, 826, 1008, 30), -.060f, black, 2, 0, TUB);
  cut(C::LAYER, C::FRONT, flat(-50, 680, 262, 825, 14), -.050f, black, 1, 0, TUB);
  cut(C::LAYER, C::FRONT, flat(-50, 962, 272, 1016), .004f, S(0x2a2c2e, M_PLAIN, .8f), 0, 0, TUB);
  cut(C::LAYER, C::FRONT, flat(650, 590, 885, 690, 16), -.018f, crew ? S(0xb9bbb8, M_PLAIN, .5f) : S(0x3a3d40, M_PLAIN, .7f), 0, 0, TUB);
  cut(C::LAYER, C::FRONT, C::oval({0, .780f, .390f}, .036f, .036f, 0, {0, 0, 1}), -.020f, black, 0, 0, TUB);
  cut(C::LAYER, C::FRONT, q.front({{552, 737, 26}, {1108, 737, 14}, {1108, 924, 14}, {552, 924, 26}}), .003f, crew ? S(0x1a1b1d, M_PLAIN, .5f) : S(0x2b2e31, M_PLAIN, .55f), 1, 0, TUB);
  c.cut.push_back({C::LAMP, C::FRONT, q.front({{652, 785, 12}, {955, 785, 0}, {1076, 785, 12}, {1076, 907, 12}, {955, 907, 0}, {652, 907, 12}}), .055f, clear, S(0x7d8488, M_METAL, .32f, 0, .55f), S(0xb9c2c6, M_METAL, .22f, 0, .40f), 2, 0, TUB});
  c.cut.push_back({C::LAMP, C::FRONT, flat(957, 788, 1073, 904), 0, S(0xe87814, M_PANE, .08f, 0, .45f), {}, S(0xc8620e, M_PLAIN, .12f), 1, 0, TUB});
  c.bulb = {{{q.x(48), .846f, .880f}, {.060f, .054f}, .050f, 0}, {{q.x(22), .846f, .735f}, {.060f, .054f}, .050f, 0}};
  // ---- the nose: panel, the hollow in it like a smile with straight sides, the grille
  cut(C::LAYER, C::FRONT, q.front({{816, 1808, 0}, {824, 1808, 0}, {849, 1067, 0}, {841, 1067, 0}}), -.004f, rubber, 0, 0, TUB);
  cut(C::LAYER, C::FRONT, q.front({{-50, 1505, 0}, {500, 1512, 0}, {826, 1524, 30}, {536, 1347, 20}, {230, 1184, 20}, {-50, 1184, 0}}), -.026f, paint, 1, 0, TUB);
  cut(C::LAYER, C::FRONT, q.front({{-50, 1345, 0}, {588, 1345, 10}, {302, 1192, 10}, {-50, 1192, 0}}), -.010f, black, 2, 0, TUB);
  for (float h : {1236.f, 1290.f}) c.bar.push_back({C::FRONT, {0, h * .001f}, {(h - 1192) / 153 * .27f + .31f, h * .001f}, .008f, -.030f, S(0x3a3d40, M_PLAIN, .5f)});
  if (crew) cut(C::LAYER, C::FRONT, flat(345, 1392, 560, 1502, 12), .024f, S(0x142c9a, M_PLAIN, .08f), 1, 0, TUB);  // two blue lamps in the hollow
  // ---- glass
  cut(C::LAYER, C::TOP, {{-9, 0, -9, 0}, {9, 0, -9, 0}, {9, 0, 9, 0}, {-9, 0, 9, 0}}, 0, rubber, 2, 0, COWL);
  cut(C::LAYER, C::FRONT, q.front({{-50, 1780, 0}, {600, 1790, 0}, {900, 1822, 0}, {1048, 1866, 60}, {1012, 2766, 100}, {-50, 2800, 0}}), 0, band, 2, 0, UPPER);
  cut(C::SCREEN, C::FRONT, q.front({{-50, 1862, 0}, {600, 1868, 0}, {860, 1888, 0}, {1002, 1914, 70}, {964, 2718, 90}, {500, 2736, 0}, {-50, 2738, 0}}), 0, {}, 1, 0, UPPER);
  cut(C::LAYER, C::SIDE, q.side({{430, 1900, 0}, {478, 1772, 0}, {712, 1749, 0}, {946, 1884, 0}, {1160, 2010, 40}, {1262, 2150, 30}, {1286, 2726, 40}, {528, 2726, 40}}), .001f, band, 1);
  cut(C::PANE, C::SIDE, q.side({{684 - 100, 2700, 40}, {1261, 2701, 40}, {1236, 2165, 30}, {1149, 2034, 30}, {944, 1922, 20}, {516, 1934, 20}, {540, 2280, 0}}), -.004f, {}, 1);
  cut(C::LAYER, C::SIDE, q.side({{560, 2700, 0}, {1261, 2700, 0}, {1200, 2060, 0}, {944, 1925, 0}, {506, 1932, 0}}), 0, dark, 2, 0, 255, 2);
  if (crew) {
    cut(C::LAYER, C::SIDE, q.side({{1463, 1752, 20}, {2380, 1752, 20}, {2560, 1905, 0}, {2905, 2140, 40}, {2912, 2738, 40}, {1500, 2662, 40}}), .001f, band, 1);
    cut(C::PANE, C::SIDE, q.side({{1528, 2634, 40}, {2008, 2643, 40}, {1847, 1942, 30}, {1527, 1942, 40}}), -.002f, {}, 1);
    cut(C::PANE, C::SIDE, q.side({{2199, 2701, 40}, {2879, 2710, 40}, {2870, 2168, 30}, {2560, 1940, 30}, {2024, 1946, 40}}), -.004f, {}, 1);
    cut(C::LAYER, C::SIDE, q.side({{1528, 2640, 0}, {2879, 2700, 0}, {2870, 2168, 0}, {2560, 1935, 0}, {1527, 1930, 0}}), 0, dark, 2, 0, 255, 2);
  }
  // ---- handles, the lip of the wheel opening, seams
  for (float x : crew ? std::vector<float>{1256, 2884} : std::vector<float>{1256}) {
    cut(C::LAYER, C::SIDE, rect(x - 65, 1468, x + 65, 1638, 16), -.012f, black, 1, 0, TUB);
    cut(C::LAYER, C::SIDE, rect(x - 48, 1540, x + 48, 1580, 14), .022f, S(0x1f2123, M_PLAIN, .5f), 0, 0, TUB);
  }
  cut(C::LAYER, C::SIDE, q.side({{856, 780, 0}, {922, 958, -1}, {966, 1084, -1}, {1056, 1156, -1}, {1164, 1198, -1}, {1290, 1216, -1}, {1423, 1213, -1}, {1558, 1194, -1}, {1696, 1142, 0}, {1708, 1182, 0}, {1566, 1238, -1}, {1424, 1260, -1}, {1288, 1264, -1}, {1150, 1244, -1}, {1030, 1196, -1}, {928, 1108, -1}, {884, 966, -1}, {820, 790, 0}}), .012f, paint, 0, 0, TUB);
  if (!crew) cut(C::LAYER, C::SIDE, rect(1392, 1240, 1397, 2760), -.003f, rubber, 0, 0, TUB | UPPER);
  // ---- lights
  c.glow.push_back({LT_HEAD_R, C::FRONT, q.front({{660, 792, 0}, {948, 792, 0}, {948, 900, 0}, {660, 900, 0}}), 0xfff3dc, .55f});
  c.glow.push_back({LT_IND_R, C::FRONT, q.front({{962, 792, 0}, {1068, 792, 0}, {1068, 900, 0}, {962, 900, 0}}), 0xff9a1e, .30f});
  // ---- fitted to it
  c.plateF = {.608f, .008f}, c.plateR = {1.2f, .01f}, c.plateOnR = -1;
  c.badgeF = {1.440f, -.018f}, c.badgeR = {0, 0}, c.badge = {.075f, .042f};
  c.aerial = {q.x(700), .55f, -.80f};
  c.wiper = {{C::FRONT, {-.18f, 1.800f}, {-.16f, 1.905f}, {-.88f, 1.925f}}, {C::FRONT, {.62f, 1.810f}, {.62f, 1.915f}, {-.08f, 1.900f}}};
  c.rims = {CarKit::heavy(S(0xb6b9ba, M_METAL, .5f, 0, .35f), .60f), CarKit::heavy(S(0xa2a5a6, M_METAL, .5f, 0, .35f), .60f, 10, true)};
  c.engine = C::NO_ENGINE;
  // ---- inside
  auto &i = c.cabin;
  i.helm = {q.x(700), 1.900f, -.56f}, i.helmR = .225f, i.helmTilt = 1.02f, i.spokes = 2;
  i.floor = 1.31f, i.firewall = q.x(240);
  i.dash = q.line({{250, 1838}, {360, 1866}, {480, 1868}, {548, 1842}, {572, 1770}, {556, 1670}, {520, 1560}, {450, 1450}, {380, 1360}});
  i.brow = 2, i.belt = 1.95f;
  if (crew) i.rear = {q.x(2640), 1.70f, 0};
  i.wall = q.x(1660 + B);
  i.lever = C::Cabin::STICK;
  i.dashF = S(0x4a4e52, M_PLAIN, .8f), i.dashLow = S(0x5a5e62, M_PLAIN, .75f), i.seat = S(0x26282c, M_CLOTH, .9f), i.seatMid = S(crew ? 0x33363b : 0x46505c, M_CLOTH, .9f), i.door = S(0x55595d, M_PLAIN, .8f), i.pillar = S(0x8f9293, M_PLAIN, .85f), i.roof = S(0xa9aba8, M_CLOTH, .95f),
  i.carpet = S(0x1f2022, M_PLAIN, .85f), i.strip = S(0, M_PLAIN, 0);
  return c;
}
// What a lorry has round and behind its cab, in body axes
struct LorryFit {
  MB m;
  Mesh *body;
  const CarShape::Mm q{8250};
  int lod;
  LorryFit(Mesh *o, int l) : m(o), body(o), lod(l) {}
  void block(float x0, float x1, float z0, float z1, float h0, float h1, Finish f, int skip = 0) {
    m.st = f;
    m.bbox({q.x(x1), h0 * .001f, std::min(z0, z1) * .001f}, {q.x(x0), h1 * .001f, std::max(z0, z1) * .001f}, skip);
  }
  // the same on both sides
  void two(float x0, float x1, float z0, float z1, float h0, float h1, Finish f, int skip = 0) {
    for (float e : {-1.f, 1.f}) block(x0, x1, z0 * e, z1 * e, h0, h1, f, skip);
  }
  // a face of the box, in pieces that bend with it. e: 1 the right side, -1 the left one, 0 the back, 2 the front
  void face(int e, float x0, float x1, float h0, float h1, float at, Finish f, float piece = 520, vec4 uv = {0, 0, 0, 0}, Mesh *on = nullptr) {
    MB b(on ? on : body);
    b.st = f;
    const int nx = lod ? 1 : std::max(1, (int)ceilf((x1 - x0) / piece)), nh = lod ? 1 : std::max(1, (int)ceilf((h1 - h0) / (piece * 1.6f)));
    auto P = [&](float u, float v) {  // u from left to right for whoever looks at it
      const float h = lerp(h0, h1, v) * .001f, a = at * .001f;
      if (e == 1 || e == -1) return vec3{q.x(e > 0 ? lerp(x1, x0, u) : lerp(x0, x1, u)), h, a * e};
      return e ? vec3{q.x(at), h, lerp(x1, x0, u) * .001f} : vec3{q.x(at), h, lerp(x0, x1, u) * .001f};
    };
    for (int j = 0; j < nh; j++)
      for (int i = 0; i < nx; i++) {
        const float a = i / (float)nx, c = (i + 1) / (float)nx, d = j / (float)nh, g = (j + 1) / (float)nh;
        if (uv.z != uv.x) b.quadUV(P(a, d), P(c, d), P(c, g), P(a, g), {lerp(uv.x, uv.z, a), lerp(uv.y, uv.w, d), lerp(uv.x, uv.z, c), lerp(uv.y, uv.w, g)});
        else b.quad(P(a, d), P(c, d), P(c, g), P(a, g));
      }
  }
  // chassis and all that hangs on it. axle: x of the rear one; end: the rear end of the rails
  void frame(float axle, float end, bool tank) {
    const Finish dark = S(0x1a1b1d, M_PLAIN, .8f), black = S(0x101112, M_PLAIN, .7f);
    two(1100, end, 350, 425, 700, 960, dark);
    if (lod > 1) return block(1700, axle - 700, -900, 900, 480, 960, dark);
    for (float x : {1800.f, 3000.f, axle - 700, axle + 700}) block(x, x + 90, -350, 350, 740, 920, dark);
    block(300, 1750, -340, 340, 520, 1190, dark);  // engine and gearbox under the cab
    if (!lod) {
      m.st = S(0x2a2826, M_METAL, .6f, 0, .3f);
      m.cyl({q.x(1700), .66f, 0}, {q.x(axle), .52f, 0}, .045f, .045f, 10);
      m.cyl({q.x(1400), .47f, -.86f}, {q.x(1400), .47f, .86f}, .055f, .055f, 8), m.cyl({q.x(axle), .505f, -.80f}, {q.x(axle), .505f, .80f}, .075f, .075f, 10);
      m.ball({q.x(axle), .505f, 0}, {.22f, .20f, .18f}, 12, 8);
      for (float e : {-1.f, 1.f})
        for (float x : {1400.f, axle}) m.bbox({q.x(x + 640), .60f, .36f * e - .04f}, {q.x(x - 640), .66f, .36f * e + .04f});  // springs
    }
    if (!tank) return;
    m.st = black;
    if (lod) block(3600, 4400, -1080, -560, 560, 1000, black), block(3700, 4300, 620, 1060, 560, 960, black);
    else {
      m.roundBox({q.x(4000), .78f, -.82f}, {.40f, .22f, .26f}, .09f), m.roundBox({q.x(4000), .76f, .84f}, {.30f, .20f, .22f}, .03f);
      m.st = S(0x8b8f92, M_METAL, .45f, 0, .5f);
      for (float x : {3800.f, 4200.f}) m.bbox({q.x(x + 20), .555f, -1.085f}, {q.x(x - 20), 1.005f, -.555f});
      m.cyl({q.x(3780), .97f, -.95f}, {q.x(3780), 1.03f, -.95f}, .055f, .050f, 12);
    }
  }
  // a half ring of black plastic over a wheel, and the flap behind it
  void guard(float axle, float r, float w0, float w1, float a0, float a1) {
    const Finish black = S(0x131416, M_PLAIN, .7f);
    const int n = lod ? 4 : 12;
    for (float e : {-1.f, 1.f})
      for (int i = 0; i < n; i++) {
        const float a = lerp(a0, a1, i / (float)n), b = lerp(a0, a1, (i + 1) / (float)n);  // from in front over the top to the rear
        auto P = [&](float t, float k, float z) { return vec3{q.x(axle - cosf(t) * k), .50f + sinf(t) * k * .001f, z * .001f * e}; };
        m.st = black;
        auto quad = [&](vec3 p0, vec3 p1, vec3 p2, vec3 p3) { e > 0 ? m.quad(p0, p1, p2, p3) : m.quad(p3, p2, p1, p0); };
        quad(P(b, r, w1), P(a, r, w1), P(a, r + 55, w1), P(b, r + 55, w1));
        quad(P(b, r + 55, w1), P(a, r + 55, w1), P(a, r + 55, w0), P(b, r + 55, w0));
        quad(P(a, r, w1), P(b, r, w1), P(b, r, w0), P(a, r, w0));
      }
  }
  // mirrors on black arms: two boxes on each side
  void mirrors() {
    const Finish black = S(0x17181a, M_PLAIN, .5f);
    for (float e : {-1.f, 1.f}) {
      m.st = black;
      if (lod) {
        m.box({q.x(520), 2.28f, 1.36f * e}, {.05f, .32f, .13f});
        if (lod < 2) m.box({q.x(500), 2.60f, 1.17f * e}, {.02f, .015f, .13f});
        continue;
      }
      m.roundBox({q.x(520), 2.165f, 1.375f * e}, {.055f, .200f, .145f}, .035f), m.roundBox({q.x(520), 2.500f, 1.375f * e}, {.050f, .110f, .135f}, .035f);
      m.tube({{q.x(480), 2.66f, 1.02f * e}, {q.x(500), 2.68f, 1.24f * e}, {q.x(505), 2.62f, 1.30f * e}, {q.x(505), 1.98f, 1.30f * e}, {q.x(520), 1.92f, 1.22f * e}, {q.x(560), 1.86f, 1.08f * e}}, .014f, 6);
      m.st = S(0x9fb0bc, M_METAL, .03f, 0, 1);
      m.box({q.x(577), 2.165f, 1.375f * e}, {.0015f, .180f, .125f}), m.box({q.x(572), 2.500f, 1.375f * e}, {.0015f, .092f, .115f});
    }
  }
  // what one sees of the cab from inside and from below: its floor, the lining of the rear wall, the black foot of that wall. B: see midlumCab
  void shell(float B) {
    const Finish dark = S(0x1f2022, M_PLAIN, .85f);
    block(1655 + B, 1708 + B, -1060, 1060, 395, 1068, S(0x131416, M_PLAIN, .8f), 1);
    if (lod > 1) return;
    block(230, 1690 + B, -1010, 1010, 1232, 1302, dark);
    if (!lod) block(1684 + B, 1690 + B, -985, 985, 1300, 2775, S(0x8f9293, M_PLAIN, .85f)), block(1672 + B, 1690 + B, -700, 700, 2770, 2880, S(0x8f9293, M_PLAIN, .85f));
  }
  // two ribbed treads in the well before the front door
  void steps() {
    if (lod) return;
    const Finish alu = S(0x9a9ea2, M_METAL, .45f, 0, .6f), dk = S(0x4a4d50, M_METAL, .6f, 0, .3f);
    for (float h : {470.f, 845.f}) {
      two(420, 805, 1035, 1100, h, h + 28, alu);
      for (float x = 450; x < 800; x += 50) two(x, x + 14, 1035, 1101, h + 27, h + 31, dk);
    }
  }
  // tail lamps in a box on each side, their lights and the plate between them
  void tail(CarModel &o, Mesh *all, float x, float z0, float z1, float h0, float h1, Finish box) {
    static const struct { float a, b; unsigned c, lit; int l; } F[] = {{0, .34f, 0xd8720c, 0xff9a1e, LT_IND_R}, {.36f, .74f, 0xa81018, 0xff2214, LT_BRAKE}, {.76f, 1, 0xdfe4e4, 0xf4f8ff, LT_REV}};
    two(x - 40, x, z0, z1, h0, h1, box);
    const float w = z1 - z0 - 24;
    if (all) return two(x, x + 3, z0 + 60, z1 - 100, h0 + 12, h1 - 12, S(0xa81018, M_PLAIN, .10f));
    for (auto &f : F) {
      const float a = z1 - 12 - f.b * w, b = z1 - 12 - f.a * w;  // the orange one is outside
      two(x - 1, x + 8, a, b, h0 + 12, h1 - 12, S(f.c, M_PLAIN, .10f));
      if (lod) continue;
      for (float e : {-1.f, 1.f}) {
        MB g(&o.lit[f.l == LT_IND_R && e < 0 ? LT_IND_L : f.l]);
        g.st = S(f.lit, M_GLOW, .4f, f.l == LT_BRAKE ? .28f : f.l == LT_REV ? .22f : .30f);
        g.bbox({q.x(x + 11), (h0 + 14) * .001f, std::min(a * e, b * e) * .001f}, {q.x(x + 9), (h1 - 14) * .001f, std::max(a * e, b * e) * .001f});
        if (f.l != LT_BRAKE) continue;
        MB t(&o.lit[LT_TAIL]);
        t.st = S(0xa80f12, M_GLOW, .5f, 0);
        t.bbox({q.x(x + 10), (h0 + 14) * .001f, std::min(a * e, b * e) * .001f}, {q.x(x + 9), (h1 - 14) * .001f, std::max(a * e, b * e) * .001f});
      }
    }
  }
};
static CarShape fireShape() {
  typedef CarShape C;
  CarShape c = midlumCab(true);
  const C::Mm q{8250};
  c.paints = {0xb3122a};
  c.tailAt = {q.x(7300), .56f, .98f};
  c.more = [q](CarKit &k, CarModel &o, int lod, Mesh *all) {
    Mesh &body = all ? *all : o.body;
    LorryFit f(&body, lod);
    MB &m = f.m;
    const Finish red = S(0xffffff, M_CARPAINT, .32f), white = S(0xedeeea, M_PLAIN, .35f), silver = S(0xced1d5, M_PLAIN, .34f), yellow = S(0xe9c62b, M_PLAIN, .4f), black = S(0x17181a, M_PLAIN, .6f), dark = S(0x2a2c30, M_PLAIN, .7f), blue = S(0x142c9a, M_PLAIN, .08f),
                 rib = S(0x9fa3a8, M_PLAIN, .45f), tread = S(0xa6a9ac, M_METAL, .5f, 0, .5f);
    f.frame(5353, 7300, false);
    f.mirrors(), f.steps(), f.shell(1400);
    f.guard(1400, 560, 700, 1090, 2.05f, 3.25f);
    // between cab and body: a filler in red on top, tank and box below, steps for the crew
    f.block(3120, 3320, -1050, 1050, 1330, 2990, red, 1);
    f.block(3320, 3440, -1000, 1000, 1000, 2950, black);
    f.two(2190, 3320, 600, 1040, 660, 1010, S(0x16171a, M_PLAIN, .6f)), f.two(3150, 3320, 600, 1120, 1000, 1330, tread);
    f.two(2113, 2690, 900, 1120, 407, 440, tread);
    if (lod < 2) f.two(2113, 2690, 960, 1120, 818, 850, tread), f.two(2140, 2170, 940, 980, 430, 830, black), f.two(2640, 2670, 940, 980, 430, 830, black), f.two(2190, 2270, 1036, 1046, 705, 755, S(0xd8720c, M_PLAIN, .10f));
    // ---- the body: a red frame, three shutters on each side, doors below them
    const float W = 1225;
    f.block(3431, 7024, -W, W, 3030, 3050, S(0xb9bcc0, M_METAL, .5f, 0, .4f), 4);
    for (int e : {-1, 1}) {
      f.face(e, 3431, 7024, 2810, 3050, W, red);
      if (lod < 2) {
        f.face(e, 3445, 7010, 2822, 2850, W + 3, yellow, 900), f.face(e, 3445, 7010, 3008, 3036, W + 3, yellow, 900);
        f.face(e, 3445, 3475, 2850, 3008, W + 3, yellow), f.face(e, 6980, 7010, 2850, 3008, W + 3, yellow);
      } else
        f.face(e, 3445, 7010, 2822, 2866, W + 14, yellow);
      if (lod < 2) f.face(e, e > 0 ? 4030 : 4030, 6425, 2846, 3000, W + 7, S(0xffffff, M_SIGN, .4f), 800, CarSigns::fireLong);
      f.face(e, 3431, 7024, 2656, 2810, W + 2, silver);
      f.face(e, 3431, 3464, 372, 2656, W, red), f.face(e, 6990, 7024, 372, 2656, W, red);
      static const float D[3][3] = {{3473, 4559, 1080}, {4631, 6056, 1385}, {6117, 6984, 1025}};
      for (auto &d : D) {  // slats
        if (lod) f.face(e, d[0], d[1], d[2], 2656, W - 12, S(0xc3c6ca, M_PLAIN, .36f));
        else
          for (float h = d[2]; h < 2650; h += 66) {
            const float g = std::min(2656.f, h + 58);
            f.face(e, d[0], d[1], h, g, W - 12, silver, 720), f.face(e, d[0], d[1], g, std::min(2656.f, h + 66), W - 16, rib, 1500);
          }
        f.face(e, d[0] - 8, d[1] + 8, d[2] - 80, d[2], W + 4, silver);
        if (!lod) f.block((d[0] + d[1]) * .5f - 90, (d[0] + d[1]) * .5f + 90, (W - 12) * e, (W + 12) * e, d[2] + 60, d[2] + 90, dark);
      }
      for (float x : {4560.f, 6057.f}) f.face(e, x, x + 72, 1000, 2656, W, black);
      // doors under the shutters, yellow band, the panel over the wheel
      f.face(e, 3464, 4570, 372, 900, W, red), f.face(e, 6100, 7016, 372, 860, W, red);
      f.face(e, 3464, 4570, 902, 986, W + 1, yellow), f.face(e, 6100, 7016, 862, 946, W + 1, yellow);
      f.face(e, 4570, 4636, 372, 1000, W, white), f.face(e, 5962, 6100, 372, 945, W, white);
      static const float A[][2] = {{4636, 636}, {4664, 800}, {4718, 896}, {4842, 1021}, {5350, 1040}, {5856, 1023}, {5925, 880}, {5962, 640}};
      for (int i = 0; i < 7; i++) {
        const vec3 a{q.x(A[i][0]), A[i][1] * .001f, W * .001f * e}, b{q.x(A[i + 1][0]), A[i + 1][1] * .001f, W * .001f * e}, a1{a.x, 1.305f, a.z}, b1{b.x, 1.305f, b.z}, in{0, 0, -.55f * e};
        m.st = red;
        e > 0 ? m.quad(b, a, a1, b1) : m.quad(a, b, b1, a1);
        m.st = S(0x0d0e0f, M_PLAIN, .9f);
        if (lod < 2) e > 0 ? m.quad(a, b, b + in, a + in) : m.quad(b, a, a + in, b + in);
        if (lod) continue;
        const vec3 c0{q.x(5300), .55f, a.z}, up{0, 0, .006f * e}, a2 = a + norm(a - c0) * .05f, b2 = b + norm(b - c0) * .05f;
        m.st = black;
        e > 0 ? m.quad(b + up, a + up, a2 + up, b2 + up) : m.quad(a + up, b + up, b2 + up, a2 + up);
      }
      if (lod < 2)
        for (float x : {4700.f, 5420.f}) f.face(e, x, x + 560, 1150, 1190, W + 3, yellow);
      f.block(4636, 5962, 560 * e, 600 * e, 400, 1300, S(0x0d0e0f, M_PLAIN, .9f));
      if (lod) continue;
      for (float x : {4010.f, 6555.f}) f.block(x - 4, x + 4, W * e, (W + 1) * e, 380, 896, black), f.block(x + 60, x + 150, W * e, (W + 14) * e, 690, 730, dark);
    }
    f.block(3431, 4640, -W + 2, W - 2, 360, 380, dark, 8), f.block(5960, 7024, -W + 2, W - 2, 360, 380, dark, 8);  // no floor across the wheels
    f.face(2, -W, W, 372, 3050, 3431, red), f.face(0, -W, W, 940, 3050, 7024, red);
    // ---- the open back: a hood over the pump between two white slanted posts, reels of hose
    for (float e : {-1.f, 1.f}) {
      auto P = [&](float x, float h, float z) { return vec3{q.x(x), h * .001f, z * .001f * e}; };
      auto slab = [&](vec2 a, vec2 b, float w, float z0, float z1, Finish s) {  // a beam from a to b, seen from the side
        m.st = s;
        const vec3 p[4] = {P(a.x, a.y, z1), P(a.x + w, a.y, z1), P(b.x + w, b.y, z1), P(b.x, b.y, z1)}, r[4] = {P(a.x, a.y, z0), P(a.x + w, a.y, z0), P(b.x + w, b.y, z0), P(b.x, b.y, z0)};
        auto Q = [&](vec3 u, vec3 v, vec3 x, vec3 y) { e > 0 ? m.quad(u, v, x, y) : m.quad(y, x, v, u); };
        Q(p[1], p[0], p[3], p[2]), Q(r[0], r[1], r[2], r[3]), Q(r[1], p[1], p[2], r[2]), Q(p[0], r[0], r[3], p[3]);
      };
      slab({7024, 372}, {7024, 2880}, 150, 1130, W, white);
      if (lod < 2) slab({7110, 1880}, {7470, 2880}, 110, 1130, W, white), f.block(7024, 7560, 1130 * e, W * e, 2800, 2880, white);
      f.block(7024, 7340, 1120 * e, W * e, 372, 760, white);
    }
    {  // the hood: its lower side slants up from the pump to the rear
      static const float H[][2] = {{7030, 2872}, {7930, 2872}, {8000, 2800}, {8000, 2370}, {7900, 2230}, {7440, 2030}, {7030, 2030}, {7030, 2450}};
      const float w = 1112;
      auto P = [&](int i, float z) { return vec3{q.x(H[i][0]), H[i][1] * .001f, z * .001f}; };
      m.st = red;
      for (int i = 0; i < 6; i++) m.quad(P(i, w), P(i + 1, w), P(i + 1, -w), P(i, -w));
      for (int i = 1; i < 6; i += 2) {
        m.quad(P(0, w), P(i + 2, w), P(i + 1, w), P(i, w)), m.quad(P(i, -w), P(i + 1, -w), P(i + 2, -w), P(0, -w));
      }
    }
    f.block(7024, 7338, -1118, 1118, 376, 520, dark);
    if (lod > 1) f.face(0, -1118, 1118, 520, 2040, 7036, S(0x6d7074, M_PLAIN, .6f));
    if (lod < 2) {
      f.block(7980, 8006, -180, 180, 2600, 2790, S(0x202226, M_PLAIN, .5f)), f.block(8002, 8012, -150, 150, 2625, 2765, blue);
      f.block(7030, 7060, -1118, 1118, 520, 2040, S(0x8d9094, M_METAL, .5f, 0, .4f));  // the wall of the pump with its dials and pipes
      for (float z : {-700.f, -250.f, 250.f, 700.f}) f.block(7060, 7190, z - 70, z + 70, 980, 1120, S(0xc8a02a, M_METAL, .35f, 0, .6f));
      f.block(7060, 7075, -520, 520, 1420, 1900, dark);
      if (!lod)
        for (int i = 0; i < 6; i++) m.st = S(0xe8eae6, M_PLAIN, .3f), m.cyl({q.x(7078), i < 3 ? 1.76f : 1.55f, -.36f + (i % 3) * .36f}, {q.x(7088), i < 3 ? 1.76f : 1.55f, -.36f + (i % 3) * .36f}, .075f, .075f, 16);
      // red and yellow bands up both edges of the frame
      for (float e : {-1.f, 1.f}) {
        const float z0 = e > 0 ? 1135 : -1215;
        const int n = lod ? 1 : 3;
        for (int i = 0; i < n; i++) f.face(0, z0, z0 + 80, 560 + i * 190.f / n, 560 + (i + 1) * 190.f / n, 7344, i & 1 ? yellow : S(0xb3122a, M_PLAIN, .4f));
      }
    }
    if (!lod) {  // the small pump that can be carried, with its engine
      m.st = S(0xb3122a, M_PLAIN, .4f), m.roundBox({q.x(7250), 1.62f, -.62f}, {.17f, .17f, .26f}, .05f);
      m.st = S(0x9a9da0, M_METAL, .45f, 0, .5f), m.cyl({q.x(7250), 1.62f, -.36f}, {q.x(7250), 1.62f, -.14f}, .12f, .10f, 14), m.roundBox({q.x(7240), 1.36f, -.55f}, {.16f, .07f, .36f}, .03f);
    }
    m.st = S(0xd9b52a, M_PLAIN, .5f);
    m.cyl({q.x(7390), 1.00f, -.42f}, {q.x(7390), 1.00f, .42f}, .27f, .27f, lod ? 8 : 18);
    // the reel on wheels that hangs at the very end: black, with three yellow spokes on each wheel
    m.st = S(0x2a2b2d, M_PLAIN, .8f);
    m.cyl({q.x(7930), .86f, -.46f}, {q.x(7930), .86f, .46f}, .24f, .24f, lod ? 8 : 20);
    for (float e : {-1.f, 1.f}) {
      m.st = S(0x131415, M_PLAIN, .6f);
      m.cyl({q.x(7930), .86f, .47f * e}, {q.x(7930), .86f, .52f * e}, .32f, .32f, lod ? 8 : 24);
      if (lod > 1) continue;
      m.st = yellow;
      for (int i = 0; i < 3; i++) {
        const float a = PI * .5f + TAU * i / 3;
        const vec3 u{cosf(a), sinf(a), 0}, v{-u.y, u.x, 0}, c{q.x(7930), .86f, .5235f * e}, p = c + u * .05f, r = c + u * .27f;
        e > 0 ? m.quad(p - v * .035f, r - v * .035f, r + v * .035f, p + v * .035f) : m.quad(p + v * .035f, r + v * .035f, r - v * .035f, p - v * .035f);
      }
    }
    if (lod < 2) f.two(7340, 7900, 540, 580, 660, 720, S(0xd8d9d6, M_PLAIN, .45f));
    f.tail(o, all, 7350, 860, 1130, 452, 548, dark);
    // the ladder on the roof
    const Finish rail = S(0xcdd0d3, M_PLAIN, .34f), rung = S(0x54585c, M_PLAIN, .5f);
    for (float z : {20.f, 620.f}) f.block(1967, 8480, z - 22, z + 22, 3112, 3240, rail);
    if (lod < 2) {
      for (float z : {60.f, 580.f}) f.block(2100, 8300, z - 18, z + 18, 3275, 3400, rail);
      const float step = lod ? 900 : 300;
      for (float x = 2100; x < 8400; x += step) f.block(x, x + 34, -6, 646, 3160, 3194, rung), f.block(x + 40, x + 74, 40, 600, 3320, 3354, rung);
      for (float x : {3300.f, 5200.f, 6950.f}) f.block(x, x + 60, -60, 700, 3046, 3112, dark);
      for (float z : {-330.f, 680.f}) f.block(6900, 7700, z - 30, z + 30, 2900, 3040, black);
      f.block(3700, 6700, -1000, -300, 3050, 3150, S(0x9a9da0, M_METAL, .5f, 0, .4f));  // boxes for hooks and pipes beside it
    }
    // ---- blue lamps on the cab, the horn between them, a searchlight
    vec3 p, n;
    for (float e : {-1.f, 1.f})
      if (k.find(C::TOP, q.x(920), .74f, p, n)) {
        MB g(&body);
        const vec3 at{q.x(920), p.y - .01f, .74f * e};
        g.st = lod ? blue : S(0x1c1e22, M_PLAIN, .4f);
        if (lod) g.box(at + vec3{0, .10f, 0}, {.07f, .10f, .07f});
        else {
          g.cyl(at - vec3{0, .02f, 0}, at + vec3{0, .03f, 0}, .092f, .086f, 14);
          g.st = blue;
          g.cyl(at + vec3{0, .03f, 0}, at + vec3{0, .13f, 0}, .080f, .078f, 14), g.ball(at + vec3{0, .13f, 0}, {.078f, .070f, .078f}, 14, 5);
          MB l(&o.lit[e < 0 ? LT_RED : LT_BLUE]);  // they flash by turns, both blue
          l.st = S(0x2850ff, M_GLOW, .4f, .55f);
          l.cyl(at + vec3{0, .03f, 0}, at + vec3{0, .13f, 0}, .083f, .081f, 12), l.ball(at + vec3{0, .13f, 0}, {.082f, .075f, .082f}, 12, 4);
          l.box({q.x(8013), 2.695f, e * .075f}, {.003f, .065f, .070f});
          if (k.find(C::FRONT, .45f, 1.447f, p, n)) l.box({p.x + .004f, 1.447f, .4525f * e}, {.004f, .048f, .100f});
        }
      }
    if (lod < 2 && k.find(C::TOP, q.x(940), .01f, p, n)) {
      m.st = S(0xd8dadb, M_PLAIN, .4f), lod ? m.box({q.x(940), p.y + .07f, 0}, {.10f, .06f, .20f}) : m.roundBox({q.x(940), p.y + .07f, 0}, {.10f, .06f, .20f}, .04f);
      if (k.find(C::TOP, q.x(720), .90f, p, n)) m.st = black, m.cyl({q.x(720), p.y, .90f}, {q.x(720), p.y + .08f, .90f}, .02f, .02f, 6), m.cyl({q.x(780), p.y + .15f, .90f}, {q.x(660), p.y + .15f, .90f}, .075f, .085f, lod ? 6 : 14);
    }
    // ---- the dress of the cab: a yellow band under the roof and along the side, chevrons on the nose, words
    const float d0 = q.x(394), d1 = q.x(1344), step = lod ? 1.5f : .22f;
    ribbon(k, o, all, C::SIDE, q.line({{660, 2788}, {1344, 2798}, {2960, 2814}}), .024f, yellow, 9, 9, step, .004f + .02f * !!lod);
    ribbon(k, o, all, C::SIDE, q.line({{410, 1258}, {1000, 1258}}), .032f, yellow, d0, d1, step, .004f + .012f * !!lod);
    // it goes on over the rear door and behind it, and climbs along the front edge of the front door
    auto strip = [&](int e, vec2 a, vec2 b, vec2 c, vec2 d, Mesh &to) {  // corners as seen from the right: below, front to rear, then above, rear to front
      vec3 p[4], n;
      const vec2 v[4] = {a, b, c, d};
      for (int j = 0; j < 4; j++) {
        if (!k.find(C::SIDE, q.x(v[j].x), v[j].y * .001f, p[j], n)) return;
        p[j] = p[j] + n * (lod ? .016f : .004f), p[j].z *= e;
      }
      MB b_(&to);
      b_.st = yellow;
      e > 0 ? b_.quad(p[1], p[0], p[3], p[2]) : b_.quad(p[0], p[1], p[2], p[3]);
    };
    if (lod < 2)
      for (int e : {-1, 1}) {
        Mesh &door = all ? *all : o.part[e > 0 ? VP_DOOR_RR : VP_DOOR_RL];
        for (float x : {1900.f, 2140.f, 2380.f}) strip(e, {x, 1226}, {x + 240, 1226}, {x + 240, 1290}, {x, 1290}, door);
        for (float x : {2690.f, 2890.f}) strip(e, {x, 1226}, {x + 200, 1226}, {x + 200, 1290}, {x, 1290}, body);
        static const float F[][2] = {{416, 1290}, {416, 1560}, {416, 1880}, {432, 2060}, {470, 2300}, {510, 2520}, {545, 2690}};
        Mesh &front = all ? *all : o.part[e > 0 ? VP_DOOR_FR : VP_DOOR_FL];
        for (int i = 0; i < 6; i++) strip(e, {F[i][0] - 20, F[i][1]}, {F[i][0] + 20, F[i][1]}, {F[i + 1][0] + 20, F[i + 1][1]}, {F[i + 1][0] - 20, F[i + 1][1]}, front);
      }
    if (lod < 2) {
      const Finish lime = S(0xd3e02b, M_PLAIN, .35f);
      for (int e : {-1, 1})
        for (int i = 0; i < 4; i++) {
          vec3 v[4], no;
          const float z = .10f + i * .19f;
          const vec2 c4[4] = {{z, 1.595f}, {z + .10f, 1.595f}, {z + .02f, 1.725f}, {z - .08f, 1.725f}};
          bool there = true;
          for (int j = 0; j < 4; j++) there &= k.find(C::FRONT, std::max(.002f, c4[j].x), c4[j].y, v[j], no), v[j] = v[j] + no * (lod ? .016f : .005f), v[j].z *= e;
          if (!there) continue;
          m.st = lime;
          e > 0 ? m.quad(v[1], v[0], v[3], v[2]) : m.quad(v[0], v[1], v[2], v[3]);
        }
      for (int e : {-1, 1}) k.print(all ? *all : o.part[e > 0 ? VP_DOOR_FR : VP_DOOR_FL], C::SIDE, {q.x(1180), 1.52f}, {q.x(560), 1.68f}, CarSigns::fire, e, lod ? .014f : .004f, lod ? 1 : 4, 1);
      for (int e : {-1, 1}) k.print(all ? *all : o.part[e > 0 ? VP_DOOR_RR : VP_DOOR_RL], C::SIDE, {q.x(2461), 1.40f}, {q.x(2236), 1.69f}, CarSigns::fireCall, e, lod ? .014f : .004f, lod ? 1 : 3, lod ? 1 : 5);
    }
    if (!all) o.plate[1] = mTrans({q.x(7352), .46f, 0}) * mQuat(qbasis({0, 0, 1}, {0, 1, 0})), o.plateOn[1] = -1;
  };
  return c;
}
#endif
