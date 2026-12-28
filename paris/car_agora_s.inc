// The town bus of Paris in 2002: Renault Agora S, 12 m, with a front and a middle door, white and jade. It takes the places of the American city bus: stops, passengers, how it drives and
// sounds are common to both, see busLike() in gridlock.cpp.
#ifdef KIT_CAR
KIT_CAR(VK_AGORA, "City Bus", VK_BUS, "A CITY BUS", 2, false, 0, 1, agoraShape,
        {5.995f, 1.30f, 1.25f}, 1.59f, .475f, .275f, 3.294f, -2.826f, 1.085f, 11200, 180, 25, .84f, .72f, .72f, 1.05f, 0, 40, {4.62f, 1.22f, -.66f}, {5.27f, 0, 2.0f}, 90000)
#else
// Things in a bus and on it that no car has. x ahead of the middle, h up, z to the right.
struct BusFit {
  static constexpr float FLOOR = .350f, DECK = .780f;  // the low floor, and that over the engine
  struct Seat {
    float x, z, h;  // the hip of who sits on it
    bool back;      // faces the rear
  };
  // Every seat, the five of the last row last. Pairs on both sides of the way through, facing pairs over the wheels, none at the middle door and across from it.
  static const std::vector<Seat> &seats() {
    static const std::vector<Seat> s = [] {
      const CarShape::Mm q{11990};
      std::vector<Seat> o;
      auto pair = [&](float x, int side, float h, bool back) {
        for (float z : {.53f, .985f}) o.push_back({q.x(x), z * side, h, back});
      };
      for (int e : {-1, 1}) o.push_back({q.x(2330), .985f * e, 1.17f, true}), o.push_back({q.x(3010), .985f * e, 1.17f, false});
      pair(4010, -1, .80f, false), pair(4780, -1, .80f, false), pair(5520, -1, .80f, false);
      pair(4010, 1, .80f, false), pair(4780, 1, .80f, false);
      for (int e : {-1, 1}) pair(7900, e, .80f, true);
      for (int e : {-1, 1}) o.push_back({q.x(8450), .985f * e, 1.24f, true}), o.push_back({q.x(9190), .985f * e, 1.24f, false});
      for (int e : {-1, 1}) pair(10060, e, DECK + .45f, false), pair(10820, e, DECK + .45f, false);
      for (int i = -2; i <= 2; i++) o.push_back({q.x(11440), i * .455f, DECK + .45f, false});
      return o;
    }();
    return s;
  }
  // A bent rod without caps or joints: there are many of them, and nobody looks at them from close by
  static void rod(MB &m, const std::vector<vec3> &p, float r, int seg) {
    for (size_t i = 0; i + 1 < p.size(); i++) m.cyl(p[i], p[i + 1], r, r, seg, false);
  }
  // A leaf of a door, its hinge at the origin and the rest of it along x by w (behind the hinge if that is below 0), its outer face at z = 0
  static void leaf(CarKit &k, Mesh &d, Mesh *glass, vec3 h, float w, float y0, float y1, float g0, bool sheet, int lod) {
    const Finish frame = S(0x17191b, M_PLAIN, .42f), paint = S(0xffffff, M_CARPAINT, .32f), grey = S(0x63676b, M_PLAIN, .55f);
    const float s = sgn(w), a = .012f * s, b = w - .006f * s, f = .066f * s;
    MB m(&d);
    // the side of the bus leans in a little towards the roof, and the leaf with it
    auto Z = [&](float y) { vec3 p{0, 0, 1.25f}, n; k.find(CarShape::SIDE, h.x + w * .5f, clampf(y, .45f, 2.40f), p, n); return p.z - .012f; };
    auto slab = [&](float x0, float x1, float h0, float h1, float in, float out, Finish t) {
      if (x0 > x1) std::swap(x0, x1);
      m.st = t;
      const float z0 = Z(h0), z1 = Z(h1);
      vec3 p[8];
      for (int i = 0; i < 8; i++) p[i] = {h.x + (i & 1 ? x1 : x0), i & 2 ? h1 : h0, (i & 2 ? z1 : z0) + (i & 4 ? out : in)};
      m.quad(p[4], p[5], p[7], p[6]), m.quad(p[1], p[0], p[2], p[3]);
      m.quad(p[0], p[4], p[6], p[2]), m.quad(p[5], p[1], p[3], p[7]);
      if (lod < 1) m.quad(p[6], p[7], p[3], p[2]), m.quad(p[0], p[1], p[5], p[4]);
    };
    slab(a, a + f, y0, y1, -.040f, 0, frame), slab(b - f, b, y0, y1, -.040f, 0, frame);
    slab(a + f, b - f, y1 - .070f, y1, -.040f, 0, frame), slab(a + f, b - f, y0, y0 + .070f, -.040f, 0, sheet ? grey : frame);
    if (sheet) {  // the stripes of the body go on through it
      slab(a + f, b - f, y0 + .070f, .802f, -.034f, -.002f, grey), slab(a + f, b - f, .802f, g0 - .045f, -.034f, -.002f, paint);
      slab(a + f, b - f, g0 - .045f, g0, -.040f, 0, frame);
    }
    const float g = sheet ? g0 : y0 + .070f;
    MB w_(glass ? glass : &d);
    w_.st = S(0x35423f, M_PANE, .08f, 0, .24f);
    float x0 = h.x + a + f, x1 = h.x + b - f;
    if (x0 > x1) std::swap(x0, x1);
    w_.quad({x0, g, Z(g) - .016f}, {x1, g, Z(g) - .016f}, {x1, y1 - .070f, Z(y1) - .016f}, {x0, y1 - .070f, Z(y1) - .016f});
    if (lod) return;
    m.st = S(0xc9b02a, M_PLAIN, .4f);  // the yellow bar to hold on to, and rubber along the edge that closes
    const float xb = h.x + b - f * 1.7f;
    m.tube({{xb, .82f, Z(.82f) - .035f}, {xb, .86f, Z(.9f) - .085f}, {xb, 1.62f, Z(1.6f) - .085f}, {xb, 1.66f, Z(1.7f) - .035f}}, .013f, 6);
    m.st = S(0x0c0d0e, M_PLAIN, .9f);
    m.bbox({h.x + std::min(b, b + .006f * s), y0 + .01f, Z(1.2f) - .034f}, {h.x + std::max(b, b + .006f * s), y1 - .01f, Z(1.2f) - .006f});
  }
  // A plastic shell with a pad on seat and back. The front of it is towards +x
  static void shell(Mesh &d, const Seat &s, float foot, int lod) {
    Pen k(&d);
    k.m.X = mTrans({s.x, s.h, s.z}) * mQuat(s.back ? qaxis({0, 1, 0}, PI) : quat());
    const Finish grey = S(0x8b9296, M_PLAIN, .55f), cloth = S(0x3f7a58, M_CLOTH, .9f), rail = S(0x2f8a5c, M_PLAIN, .4f);
    if (lod) {
      k.m.st = S(0x55806a, M_CLOTH, .9f);
      k.m.bbox({-.16f, -.16f, -.21f}, {.30f, -.06f, .21f}, 4), k.m.bbox({-.24f, -.10f, -.21f}, {-.15f, .46f, .21f}, 4);
      return;
    }
    static const vec2 sec[] = {{.33f, -.125f}, {.30f, -.090f}, {.10f, -.105f}, {-.06f, -.110f}, {-.13f, -.075f}, {-.165f, .04f}, {-.205f, .26f}, {-.225f, .44f}, {-.235f, .475f}};  // from the knees up the back
    auto at = [&](float u, float v, float up) {
      const int i = std::min(7, (int)v);
      const vec2 a = sec[i] * (1 - (v - i)) + sec[i + 1] * (v - i), t = norm(sec[i + 1] - sec[i]), n{t.y, -t.x};  // n: away from who sits there
      const float lift = .030f * powf(fabsf(u), 3);
      return vec3{a.x - n.x * (up + lift), a.y - n.y * (up + lift), u * (.212f - .020f * smooth(6, 8, v))};
    };
    k.hy = .1f;
    k.m.st = grey;
    k.grid({-1, -.6f, .6f, 1}, {0, 1, 3, 4, 5, 7, 8}, [&](float u, float v) { return at(u, v, 0); });
    k.grid({-1, -.6f, .6f, 1}, {0, 1, 3, 4, 5, 7, 8}, [&](float u, float v) { return at(u, v, -.014f); });
    k.m.st = cloth;
    k.grid({-.80f, -.72f, .72f, .80f}, {1.02f, 1.2f, 3, 3.6f}, [&](float u, float v) { return at(u, v, fabsf(u) > .75f || v < 1.1f || v > 3.5f ? .004f : .024f); });
    k.grid({-.80f, -.72f, .72f, .80f}, {4.6f, 4.8f, 6, 7.2f, 7.4f}, [&](float u, float v) { return at(u, v, fabsf(u) > .75f || v < 4.7f || v > 7.3f ? .004f : .022f); });
    k.m.st = rail;
    rod(k.m, {{-.215f, .30f, -.205f}, {-.245f, .52f, -.19f}, {-.248f, .545f, -.12f}, {-.248f, .545f, .12f}, {-.245f, .52f, .19f}, {-.215f, .30f, .205f}}, .014f, 5);
    k.m.st = S(0x4a4e52, M_METAL, .5f, 0, .4f);
    if (s.h - foot > .3f) k.m.bbox({-.05f, foot - s.h, -.02f}, {.03f, -.12f, .02f}), k.m.bbox({-.14f, foot - s.h, -.10f}, {.12f, foot - s.h + .02f, .10f});
  }
  // The room of the passengers and the place of the driver. y1: how high the poles go
  static void room(CarKit &k, CarModel &o, int lod) {
    const CarShape::Mm q{11990};
    MB m(&o.body);
    const Finish floor_ = S(0x59645f, M_PLAIN, .8f), wall = S(0xc9cbc6, M_PLAIN, .75f), dark = S(0x2a2d30, M_PLAIN, .65f), chrome = S(0xc4c9cc, M_METAL, .22f, 0, .85f), desk = S(0x3b4045, M_PLAIN, .7f);
    auto block = [&](float x0, float x1, float z0, float z1, float h0, float h1, Finish f, int skip = 0) {
      m.st = f;
      m.bbox({q.x(x1), h0, std::min(z0, z1)}, {q.x(x0), h1, std::max(z0, z1)}, skip);
    };
    // floors, in pieces that bend with a dented side
    const int cut = lod ? 1 : 0;
    auto deckOf = [&](float x0, float x1, float w, float h, float step) {
      const int n = cut ? 1 : std::max(1, (int)ceilf((x1 - x0) / step));
      for (int i = 0; i < n; i++) block(lerp(x0, x1, i / (float)n), lerp(x0, x1, (i + 1) / (float)n), -w, w, h - .012f, h, floor_, 3);
    };
    deckOf(120, 300, .98f, FLOOR, 500), deckOf(300, 2080, 1.19f, FLOOR, 500), deckOf(2080, 3130, .79f, FLOOR, 600), deckOf(3130, 8180, 1.19f, FLOOR, 640), deckOf(8180, 9560, .55f, FLOOR, 700);
    deckOf(9860, 11700, 1.19f, DECK, 520), deckOf(11700, 11880, 1.0f, DECK, 520);
    block(9560, 9860, -1.19f, 1.19f, FLOOR, FLOOR + .215f, S(0xb9a63a, M_PLAIN, .7f), 1), block(9575, 9860, -1.19f, 1.19f, FLOOR + .21f, FLOOR + .218f, floor_), block(9856, 9880, -1.19f, 1.19f, FLOOR + .2f, DECK - .001f, S(0xb9a63a, M_PLAIN, .7f), 1);
    for (int e : {-1, 1}) {  // over the wheels
      block(2090, 3120, .78f * e, 1.19f * e, FLOOR, .905f, wall, e > 0 ? 36 : 20), block(8195, 9560, .54f * e, 1.19f * e, FLOOR, .975f, wall, e > 0 ? 36 : 20);  // open below and towards the wheel
      if (!lod) block(2090, 3120, .775f * e, 1.19f * e, .905f, .915f, floor_), block(8195, 9560, .535f * e, 1.19f * e, .975f, .985f, floor_);
    }
    const auto &S_ = seats();
    for (size_t i = 0; i < S_.size(); i++) {
      if (lod && i + 5 < S_.size() && fabsf(S_[i].z) < .6f) {  // from farther off a pair is one block
        Seat s = S_[i];
        s.z = s.z * 1.43f;
        shell(o.body, s, 0, 1);
        continue;
      }
      if (lod && i + 5 < S_.size() && fabsf(fabsf(S_[i].z) - .985f) < .01f && i && S_[i - 1].x == S_[i].x && fabsf(S_[i - 1].z) < .6f) continue;
      const float foot = S_[i].h > 1.1f && S_[i].h < 1.18f ? .915f : S_[i].x < q.x(9860) ? DECK : S_[i].h > 1.2f ? .985f : FLOOR;
      shell(o.body, S_[i], foot, lod);
    }
    // the driver: a floor of his own, a desk, a half door at his right and a wall behind him
    block(300, 1790, -1.19f, -.20f, FLOOR, .70f, dark), block(110, 300, -.98f, -.20f, FLOOR, .70f, dark);
    block(1770, 1800, -1.19f, -.20f, .70f, 2.52f, S(0x3f454a, M_PLAIN, .6f));
    block(1010, 1770, -.225f, -.195f, .70f, 1.32f, S(0x33383c, M_PLAIN, .6f));
    if (lod) {
      block(120, 520, -1.12f, -.16f, .70f, 1.20f, desk);
      return;
    }
    {
      Pen d(&o.body);
      d.hy = .9f;
      d.m.st = desk;
      static const vec2 sec[] = {{70, 1175}, {200, 1205}, {420, 1215}, {500, 1195}, {520, 1150}, {470, 1080}, {330, 700}};
      d.grid({-1.13f, -1.05f, -.60f, -.25f, -.17f}, {0, 1, 2, 3, 4, 5, 6}, [&](float z, float v) {
        const vec2 a = sec[(int)(v + .5f)];
        const float e = z < -1.1f || z > -.2f ? .02f : 0;
        return vec3{q.x(a.x + 230 * smooth(-.75f, -1.13f, z) * (v < 5.5f)), a.y * .001f - e, z};
      });
      m.st = desk;
      block(150, 330, -.17f, .98f, .70f, 1.165f, S(0x6d7276, M_PLAIN, .7f)), block(130, 320, -.17f, .98f, FLOOR, .70f, dark);
      CarBuild::flag(m, mTrans({q.x(492), 1.222f, -.66f}) * mQuat(qbasis({0, 0, 1}, norm(vec3{.62f, .78f, 0}))), .34f, .10f, CarSigns::dials, .05f);
      m.st = dark;
      m.bbox({q.x(505), 1.205f, -.86f}, {q.x(400), 1.216f, -.46f});
      for (int i = 0; i < 7; i++) {  // switches at both ends of the desk
        static const unsigned c[] = {0xb8302a, 0x9aa0a4, 0x9aa0a4, 0x3f8f4a, 0x9aa0a4, 0xd8a52a, 0x9aa0a4};
        m.st = S(c[i], M_PLAIN, .4f);
        m.bbox({q.x(470), 1.214f, -.40f + i * .028f}, {q.x(450), 1.224f, -.38f + i * .028f});
      }
      // the column, the seat on its spring, pedals
      const vec3 h = o.helm, ax = norm(vec3{cosf(o.helmTilt), -sinf(o.helmTilt), 0});
      m.st = dark;
      m.cyl(h + ax * .03f, h + ax * .55f, .038f, .055f, 12);
      const vec3 s = k.s.seat;
      CarKit::chair(o.body, s, .25f, .20f, S(0x2c3036, M_CLOTH, .9f), S(0x3d5f56, M_CLOTH, .9f), true, .48f, .62f);
      m.st = dark;
      m.cyl({s.x + .05f, .70f, s.z}, {s.x + .05f, s.y - .22f, s.z}, .10f, .07f, 12), m.roundBox({s.x + .05f, s.y - .24f, s.z}, {.20f, .035f, .20f}, .02f);
      for (int i = 0; i < 2; i++) m.box({q.x(560), .78f, s.z + .12f + i * .16f}, {.05f, .010f, .05f});
      // the cash desk with its rolls of tickets, and the grey box on a pole that stamps them
      block(980, 1260, -.36f, -.14f, 1.10f, 1.30f, S(0x6d7276, M_PLAIN, .6f));
      m.st = S(0xd98a1e, M_PLAIN, .45f);
      m.roundBox({q.x(1990), 1.28f, .52f}, {.055f, .11f, .075f}, .02f);
      m.st = S(0x22262a, M_PLAIN, .4f), m.box({q.x(1930), 1.32f, .52f}, {.004f, .030f, .050f});
    }
    // poles and rails
    const float top = 2.655f;
    m.st = chrome;
    auto pole = [&](float x, float z, float y0) { m.cyl({q.x(x), y0, z}, {q.x(x), top + .03f, z}, .0165f, .0165f, 8, false); };
    pole(1990, .52f, FLOOR), pole(1990, -.24f, FLOOR), pole(3260, .62f, FLOOR), pole(3260, -.62f, FLOOR), pole(4420, .34f, FLOOR), pole(5150, -.34f, FLOOR), pole(5560, .64f, FLOOR), pole(5900, -.34f, FLOOR), pole(7420, .64f, FLOOR), pole(7420, -.64f, FLOOR), pole(6490, .05f, FLOOR),
        pole(8100, .34f, FLOOR), pole(8100, -.34f, FLOOR), pole(9620, .42f, FLOOR), pole(9620, -.42f, FLOOR), pole(10440, .32f, DECK), pole(10440, -.32f, DECK), pole(420, .34f, FLOOR);
    for (float z : {-.50f, .50f}) m.tube({{q.x(1990), 2.16f, z}, {q.x(5600), 2.18f, z}, {q.x(9620), 2.21f, z}, {q.x(11100), 2.23f, z}}, .0165f, 7);
    for (float z : {-.50f, .50f})
      for (float x = 3500; x < 9400; x += 1180) {
        m.st = chrome, m.cyl({q.x(x), 2.18f, z}, {q.x(x), top + .03f, z}, .010f, .010f, 6, false);
        for (float d : {300.f, 700.f}) {  // loops to hold on to
          m.st = S(0xe07a1e, M_PLAIN, .5f);
          m.bbox({q.x(x + d) - .012f, 2.09f, z - .004f}, {q.x(x + d) + .012f, 2.19f, z + .004f});
          rod(m, {{q.x(x + d), 2.09f, z}, {q.x(x + d) - .050f, 2.02f, z}, {q.x(x + d) - .040f, 1.98f, z}, {q.x(x + d) + .040f, 1.98f, z}, {q.x(x + d) + .050f, 2.02f, z}, {q.x(x + d), 2.09f, z}}, .008f, 4);
        }
      }
    m.st = chrome;
    m.tube({{q.x(5790), 1.05f, -1.15f}, {q.x(5790), 1.05f, -1.10f}, {q.x(7330), 1.05f, -1.10f}, {q.x(7330), 1.05f, -1.15f}}, .0165f, 7);  // where prams and wheelchairs stand
    m.st = S(0x3f7a58, M_CLOTH, .9f);
    m.bbox({q.x(7280), .92f, -1.17f}, {q.x(5840), 1.00f, -1.13f});
    for (float x : {1920.f, 5600.f, 7380.f}) {  // glass beside the doors
      const float z0 = x < 2000 ? .60f : .68f;
      block(x - 8, x + 8, z0, 1.17f, FLOOR + .08f, .78f, S(0x8f979a, M_PLAIN, .5f));
      MB g(&o.pane[VP_GLASS_RT]);
      g.st = S(0x5c6a66, M_PANE, .08f, 0, .10f);
      g.quad({q.x(x), .80f, z0}, {q.x(x), .80f, 1.17f}, {q.x(x), 1.55f, 1.17f}, {q.x(x), 1.55f, z0});
    }
    // the roof: two rows of lamps with a duct for the air beside them, the sign that names the next stop, maps of the line over the windows
    for (float z : {-.52f, .52f}) {
      for (float x = 2100; x < 9800; x += 1480) {
        const float h = 2.72f + .06f * smooth(2000, 11000, x);
        m.st = S(0xf4f6f2, M_PLAIN, .4f, .10f), m.roundBox({q.x(x + 660), h, z}, {.62f, .022f, .085f}, .02f);
        MB l(&o.lit[LT_ROOF]);
        l.st = S(0xf6fbff, M_GLOW, .4f, .45f), l.box({q.x(x + 660), h - .024f, z}, {.60f, .002f, .070f}, 8);
      }
    }
    block(1960, 1990, -.42f, .42f, 2.42f, 2.62f, S(0x101214, M_PLAIN, .3f));
    m.st = S(0xc4781a, M_PLAIN, .3f, .16f);
    for (int i = 0; i < 9; i++) m.bbox({q.x(1995), 2.49f, -.32f + i * .068f}, {q.x(1991), 2.555f, -.275f + i * .068f});
    for (int e : {-1, 1})
      for (float x : e < 0 ? std::vector<float>{2300, 3600, 5100, 6700, 9900} : std::vector<float>{2150, 3600, 9800}) {
        m.st = S(0xe9ece6, M_PLAIN, .5f);
        m.bbox({q.x(x + 1000), 2.47f, 1.155f * e - .004f}, {q.x(x), 2.57f, 1.155f * e + .004f});
        m.st = S(0x3aa79f, M_PLAIN, .5f);
        m.bbox({q.x(x + 960), 2.512f, 1.150f * e - .004f}, {q.x(x + 40), 2.520f, 1.150f * e + .004f});
      }
  }
};
static CarShape agoraShape() {
  typedef CarShape C;
  CarShape c;
  const C::Mm q{11990};
  c.plan = q.line({{0, 0}, {3, 300}, {13, 600}, {35, 850}, {75, 1000}, {135, 1110}, {205, 1185}, {285, 1230}, {400, 1246}, {600, 1250}, {2000, 1250}, {6000, 1250}, {10000, 1250}, {11350, 1250}, {11600, 1243}, {11740, 1210}, {11845, 1142}, {11918, 1045}, {11958, 940}, {11978, 700}, {11988, 350}, {11990, 0}});
  // Lines along the bus: foot, its rounding, the skirt, the fold in it, grey to white, the middle of the white, what lies over the lamps at the back, the foot of the glass
  auto rib = [&](float x, float z, C::Line p) { c.rib.push_back({{q.x(x), z * .001f}, p}); };
  rib(0, 0, {{.340f, .034f}, {.372f, .010f}, {.470f, 0}, {.580f, .005f}, {.822f, .020f}, {1.000f, .027f}, {1.100f, .031f}, {1.190f, .045f}});
  rib(13, 600, {{.340f, .034f}, {.372f, .010f}, {.470f, 0}, {.580f, .005f}, {.822f, .020f}, {1.000f, .027f}, {1.100f, .031f}, {1.193f, .045f}});
  rib(75, 1000, {{.336f, .038f}, {.370f, .012f}, {.465f, 0}, {.575f, .004f}, {.816f, .016f}, {1.000f, .022f}, {1.105f, .026f}, {1.205f, .040f}});
  rib(285, 1230, {{.318f, .043f}, {.352f, .014f}, {.440f, 0}, {.560f, 0}, {.804f, .003f}, {1.000f, .004f}, {1.115f, .004f}, {1.226f, .006f}});
  rib(600, 1250, {{.308f, .045f}, {.340f, .015f}, {.430f, 0}, {.556f, 0}, {.800f, 0}, {1.000f, 0}, {1.120f, 0}, {1.232f, 0}});
  rib(3500, 1250, {{.285f, .045f}, {.317f, .015f}, {.420f, 0}, {.560f, 0}, {.800f, 0}, {1.000f, 0}, {1.125f, 0}, {1.250f, 0}});
  rib(6500, 1250, {{.285f, .045f}, {.317f, .015f}, {.420f, 0}, {.565f, 0}, {.800f, 0}, {1.000f, 0}, {1.140f, 0}, {1.290f, 0}});
  rib(9500, 1250, {{.340f, .045f}, {.372f, .015f}, {.460f, 0}, {.570f, 0}, {.805f, 0}, {1.000f, 0}, {1.150f, 0}, {1.310f, 0}});
  rib(11100, 1250, {{.390f, .045f}, {.420f, .015f}, {.500f, 0}, {.578f, 0}, {.810f, 0}, {.960f, 0}, {1.150f, 0}, {1.325f, 0}});
  rib(11845, 1142, {{.460f, .048f}, {.492f, .016f}, {.545f, .002f}, {.600f, 0}, {.812f, .003f}, {.945f, .008f}, {1.010f, .028f}, {1.325f, .030f}});
  rib(11978, 700, {{.475f, .050f}, {.505f, .016f}, {.555f, .003f}, {.600f, 0}, {.812f, .002f}, {.945f, .005f}, {1.005f, .034f}, {1.325f, .036f}});
  rib(11990, 0, {{.475f, .050f}, {.505f, .016f}, {.555f, .003f}, {.600f, 0}, {.812f, .002f}, {.945f, .005f}, {1.005f, .035f}, {1.325f, .037f}});
  c.foldFar = {4};
  c.arch[0] = {.52f, .36f, 0, .05f}, c.arch[1] = {.60f, .36f, 0, .05f};
  auto post = [&](vec3 f, vec3 h, float bow, bool free) { c.post.push_back({{q.x(f.x), f.y * .001f, f.z * .001f}, {q.x(h.x), h.y * .001f, h.z * .001f}, bow, free}); };
  post({53, 1194, 0}, {166, 2752, 0}, 0, true), post({64, 1197, 520}, {177, 2750, 490}, 0, true), post({104, 1209, 920}, {216, 2738, 880}, 0, true);
  post({290, 1226, 1215}, {345, 2695, 1160}, 0, false), post({600, 1232, 1250}, {600, 2693, 1200}, 0, false), post({2600, 1245, 1250}, {2600, 2722, 1200}, 0, false), post({6000, 1280, 1250}, {6000, 2740, 1200}, 0, false), post({9500, 1310, 1250}, {9500, 2765, 1200}, 0, false);
  post({11100, 1325, 1250}, {11080, 2775, 1200}, 0, false), post({11600, 1325, 1243}, {11400, 2768, 1180}, .3f, false), post({11845, 1325, 1142}, {11570, 2752, 1090}, .85f, false), post({11930, 1325, 960}, {11650, 2772, 880}, 1, false), post({11978, 1325, 480}, {11690, 2802, 440}, 1, false),
      post({11990, 1325, 0}, {11700, 2812, 0}, 1, false);
  c.side0 = 3, c.side1 = 10;
  c.bend = {{0, 0}, {.30f, .076f}, {.62f, .150f}, {.76f, .138f}, {.87f, .098f}, {.95f, .044f}, {1, 0}};
  c.crest = q.line({{166, 2752}, {184, 2788}, {222, 2822}, {300, 2838}, {450, 2844}, {1000, 2850}, {4000, 2872}, {8000, 2888}, {11100, 2900}, {11400, 2893}, {11570, 2868}, {11660, 2838}, {11700, 2812}});
  c.round = 10;
  c.span = 2;
  c.even = .14f;
  c.bonnet = q.line({{45, 1190}, {49, 1192}, {52, 1193}});
  c.corner = q.x(99);
  c.bonnetRound = 8;
  c.cowl = {{0, q.x(52)}, {.52f, q.x(63)}, {.90f, q.x(98)}, {1.10f, q.x(176)}};

  const Finish paint = S(0xffffff, M_CARPAINT, .32f), jade = S(0x4fbdb8, M_PLAIN, .28f), grey = S(0x63676b, M_PLAIN, .6f), band = S(0x15191b, M_PLAIN, .10f), rubber = S(0x101112, M_PLAIN, .6f), black = S(0x0b0c0d, M_PLAIN, .55f), dark = S(0x10161a, M_METAL, .07f, 0, .30f),
               clear = S(0xd4dcde, M_PANE, .05f, 0, .03f), smoked = S(0x35423f, M_PANE, .08f, 0, .34f), bar = S(0x6a7071, M_METAL, .4f, 0, .35f), orange = S(0xd8720c, M_PLAIN, .10f), red = S(0xa81018, M_PLAIN, .10f), white = S(0xdfe4e4, M_PLAIN, .10f), hole = S(0x1c1f21, M_PLAIN, .6f);
  const int TUB = CarKit::TUB, UPPER = CarKit::UPPER, COWL = CarKit::COWL;
  auto cut = [&](C::What w, C::From f, C::Outline p, float a, Finish s, int far = 1, int lr = 0, int sheets = 255, int first = 0) { c.cut.push_back({w, f, p, a, s, {}, {}, far, lr, sheets, first}); };
  auto rect = [&](float x0, float h0, float x1, float h1, float r = 0) { return q.side({{x0, h0, r}, {x1, h0, r}, {x1, h1, r}, {x0, h1, r}}); };
  auto flat = [&](float z0, float h0, float z1, float h1, float r = 0) { return q.front({{z0, h0, r}, {z1, h0, r}, {z1, h1, r}, {z0, h1, r}}); };
  // ---- wheel openings and doors
  cut(C::ARCH, C::SIDE, q.side({{2110, 100, 0}, {2110, 330, 0}, {2130, 520, -1}, {2220, 715, -1}, {2410, 830, -1}, {2620, 855, -1}, {2830, 818, -1}, {3000, 705, -1}, {3085, 520, -1}, {3100, 330, 0}, {3100, 100, 0}}), .795f, {}, 2);
  cut(C::ARCH, C::SIDE, q.side({{8215, 100, 0}, {8215, 340, 0}, {8250, 580, -1}, {8380, 790, -1}, {8580, 895, -1}, {8800, 925, -1}, {9030, 895, -1}, {9240, 790, -1}, {9370, 580, -1}, {9400, 370, 0}, {9400, 100, 0}}), .555f, {}, 2);
  // ---- colours
  cut(C::LAYER, C::SIDE, q.side({{-100, 100, 0}, {12100, 100, 0}, {12100, 811, 0}, {11100, 810, 0}, {9500, 805, 0}, {3500, 800, 0}, {600, 800, 0}, {290, 806, 0}, {-100, 822, 0}}), 0, grey, 2);
  cut(C::LAYER, C::FRONT, q.front({{-50, 100, 0}, {1400, 100, 0}, {1400, 804, 0}, {1230, 804, 0}, {1000, 816, 0}, {600, 822, 0}, {-50, 822, 0}}), 0, grey, 2);
  cut(C::LAYER, C::BACK, flat(-50, 100, 1400, 811), 0, grey, 2);
  cut(C::LAYER, C::SIDE, q.side({{-100, 1200, 0}, {290, 1227, 0}, {600, 1232, 0}, {3500, 1250, 0}, {6500, 1290, 0}, {9500, 1310, 0}, {11100, 1325, 0}, {12100, 1300, 0}, {12100, 2600, 0}, {11400, 2650, 0}, {11100, 2650, 0}, {9500, 2625, 0}, {6500, 2600, 0}, {3500, 2603, 0}, {400, 2586, 0}, {-100, 2586, 0}}), 0, jade, 2);
  cut(C::LAYER, C::FRONT, q.front({{-50, 1100, 0}, {500, 1185, 0}, {900, 1200, 0}, {1200, 1226, 0}, {1400, 1226, 0}, {1400, 2590, 0}, {-50, 2590, 0}}), 0, jade, 2, 0, UPPER);
  cut(C::LAYER, C::BACK, flat(-50, 1300, 1400, 2590), 0, jade, 2);
  cut(C::LAYER, C::SIDE, q.side({{330, 1230, 0}, {600, 1232, 0}, {3500, 1250, 0}, {6500, 1290, 0}, {9500, 1310, 0}, {11060, 1325, 0}, {11060, 2505, 0}, {9500, 2485, 0}, {6500, 2460, 0}, {3500, 2430, 0}, {330, 2420, 0}}), 0, band, 1);
  cut(C::LAYER, C::SIDE, q.side({{330, 1236, 0}, {11060, 1330, 0}, {11060, 2500, 0}, {330, 2424, 0}}), 0, dark, 2, 0, 255, 2);
  // ---- windows, black sheets below them
  auto pane = [&](float a, float b, int lr) {
    auto low = [](float x) { return 1260 + 75 * smooth(400, 11100, x); };
    auto up = [](float x) { return 2392 + 84 * smooth(400, 11100, x); };
    cut(C::PANE, C::SIDE, q.side({{a, low(a), 40}, {b, low(b), 40}, {b, up(b), 40}, {a, up(a), 40}}), 0, smoked, 1, lr);
  };
  auto tilt = [&](float a, float b, float h, int lr) { cut(C::LAYER, C::SIDE, rect(a - 5, h - 13, b + 5, h + 13), .004f, bar, 0, lr); };
  cut(C::PANE, C::SIDE, rect(360, 1545, 1675, 2390, 40), 0, smoked, 1, -1);
  cut(C::LAYER, C::SIDE, rect(985, 1540, 1012, 2395), .004f, bar, 0, -1);
  static const float L[6][3] = {{1880, 3330, 2175}, {3440, 4820, 2200}, {4930, 6400, 0}, {6530, 7900, 2235}, {8080, 9310, 2255}, {9640, 11000, 2255}}, Rt[6][3] = {{2030, 3240, 2215}, {3400, 4820, 2215}, {4930, 5470, 2210}, {7430, 7910, 2213}, {8000, 9400, 2215}, {9580, 10920, 2245}};
  for (auto &w : L) {
    pane(w[0], w[1], -1);
    if (w[2] > 0) tilt(w[0], w[1], w[2], -1);
  }
  for (auto &w : Rt) pane(w[0], w[1], 1), tilt(w[0], w[1], w[2], 1);
  cut(C::HOLE, C::SIDE, rect(440, 350, 1840, 2345), .055f, hole, 1, 1);
  cut(C::HOLE, C::SIDE, rect(5680, 340, 7300, 2415), .055f, hole, 1, 1);
  cut(C::LAYER, C::SIDE, rect(440, 350, 1840, 2345), 0, dark, 2, 1, 255, 2);
  // ---- on the sides: the fold in the skirt, flaps, lamps, black boxes
  for (float x : {1860.f, 3660.f, 6480.f, 7780.f, 9560.f}) cut(C::LAYER, C::SIDE, rect(x - 4, 300, x + 4, 1222), -.003f, rubber, 0, -1, TUB);
  for (float x : {3420.f, 4960.f, 7980.f, 9560.f, 10900.f}) cut(C::LAYER, C::SIDE, rect(x - 4, 300, x + 4, 1222), -.003f, rubber, 0, 1, TUB);
  cut(C::LAYER, C::SIDE, q.side({{3110, 553, 0}, {6500, 558, 0}, {8205, 561, 0}, {8205, 571, 0}, {6500, 568, 0}, {3110, 563, 0}}), .003f, S(0x8d9195, M_PLAIN, .5f), 0, 0, TUB);
  cut(C::LAYER, C::SIDE, q.side({{9410, 564, 0}, {11500, 572, 0}, {11500, 582, 0}, {9410, 574, 0}}), .003f, S(0x8d9195, M_PLAIN, .5f), 0, 0, TUB);
  for (float x : {3400.f, 7950.f, 11450.f}) cut(C::LAYER, C::SIDE, rect(x - 32, 674, x + 32, 726, 8), .010f, orange, 1, 0, TUB);
  cut(C::LAYER, C::SIDE, rect(1918, 674, 1982, 726, 8), .010f, orange, 1, 0, TUB);
  for (float x : {1920.f, 5600.f, 7380.f}) {
    cut(C::LAYER, C::SIDE, rect(x - 32, 1735, x + 32, 1825, 10), .012f, orange, 0, 1, UPPER);
    cut(C::LAYER, C::SIDE, C::oval({q.x(x), 1.660f, 0}, .030f, .030f), .010f, rubber, 0, 1, UPPER);
  }
  for (float h : {1050.f, 850.f}) cut(C::LAYER, C::SIDE, rect(330, h - 60, 410, h + 60, 8), .010f, rubber, 0, 1, TUB);
  for (int e = 0; e < 2; e++) {  // black rubber round the wheel openings, seen as a thin line
    C::Outline a = e ? q.side({{8205, 340, 0}, {8240, 585, -1}, {8370, 798, -1}, {8576, 906, -1}, {8800, 936, -1}, {9034, 906, -1}, {9250, 798, -1}, {9380, 585, -1}, {9410, 370, 0}, {9445, 370, 0}, {9412, 605, -1}, {9276, 830, -1}, {9048, 946, -1}, {8800, 978, -1}, {8560, 946, -1}, {8344, 830, -1}, {8206, 600, -1}, {8168, 340, 0}})
                           : q.side({{2100, 330, 0}, {2120, 524, -1}, {2212, 723, -1}, {2406, 841, -1}, {2620, 866, -1}, {2834, 829, -1}, {3009, 713, -1}, {3095, 524, -1}, {3110, 330, 0}, {3146, 330, 0}, {3130, 540, -1}, {3038, 746, -1}, {2850, 870, -1}, {2620, 908, -1}, {2392, 882, -1}, {2184, 756, -1}, {2084, 540, -1}, {2064, 330, 0}});
    const float mx = q.x(e ? 8808 : 2605);
    for (size_t j = 0; j < a.size() / 2; j++) a[j].x = mx + (a[j].x - mx) * .955f, a[j].y = .30f + (a[j].y - .30f) * .955f;  // its inner edge lies in the opening
    cut(C::LAYER, C::SIDE, a, .008f, rubber, 0, 0, TUB);
  }
  // ---- the front
  cut(C::LAYER, C::TOP, {{-9, 0, -9, 0}, {9, 0, -9, 0}, {9, 0, 9, 0}, {-9, 0, 9, 0}}, 0, rubber, 2, 0, COWL);
  cut(C::LAYER, C::FRONT, q.front({{-50, 1150, 0}, {500, 1160, 0}, {900, 1206, 60}, {1168, 1226, 60}, {1172, 1700, 0}, {1150, 2340, 90}, {-50, 2340, 0}}), 0, S(0x17191b, M_PLAIN, .5f), 1, 0, UPPER);
  cut(C::SCREEN, C::FRONT, q.front({{-50, 1226, 0}, {500, 1230, 0}, {900, 1240, 0}, {1128, 1256, 70}, {1132, 1700, 0}, {1112, 2302, 80}, {-50, 2304, 0}}), 0, {}, 1, 0, UPPER);
  cut(C::SCREEN, C::FRONT, q.front({{-50, 1200, 0}, {900, 1220, 0}, {1168, 1240, 0}, {1150, 2330, 0}, {-50, 2330, 0}}), 0, {}, 2, 0, UPPER, 2);
  cut(C::LAYER, C::FRONT, q.front({{-50, 2370, 0}, {1040, 2370, 60}, {1010, 2745, 60}, {-50, 2747, 0}}), .003f, S(0x0b0c0e, M_PLAIN, .12f), 2, 0, UPPER);
  cut(C::LAYER, C::FRONT, flat(-50, 1095, 890, 1175, 20), .004f, rubber, 1, 0, TUB);
  cut(C::LAYER, C::FRONT, flat(-50, 818, 1300, 826), -.004f, rubber, 0, 0, TUB);
  const C::Outline lamp = q.front({{790, 625, 14}, {1100, 625, 0}, {1200, 625, 14}, {1200, 746, 14}, {1100, 746, 0}, {790, 746, 14}});
  c.cut.push_back({C::LAMP, C::FRONT, lamp, .060f, clear, S(0x7d8488, M_METAL, .32f, 0, .55f), S(0xb9c2c6, M_METAL, .22f, 0, .40f), 2, 0, TUB});
  c.cut.push_back({C::LAMP, C::FRONT, flat(1096, 628, 1198, 743), 0, clear, {}, S(0xc87a2a, M_PLAIN, .12f), 1, 0, TUB, 1});
  c.bulb = {{{q.x(62), .686f, .980f}, {.056f, .050f}, .050f, 0}, {{q.x(38), .686f, .862f}, {.056f, .050f}, .050f, 0}, {{q.x(152), .686f, 1.145f}, {.034f, .046f}, .040f, 1}};
  cut(C::LAYER, C::FRONT, q.front({{700, 460, 10}, {1400, 452, 0}, {1400, 562, 0}, {700, 565, 10}}), .010f, rubber, 1, 0, TUB);
  cut(C::LAYER, C::SIDE, q.side({{-100, 452, 0}, {700, 460, 10}, {700, 565, 10}, {-100, 562, 0}}), .010f, rubber, 1, 0, TUB);
  cut(C::LAYER, C::FRONT, flat(830, 390, 1080, 448, 12), -.040f, black, 0, 0, TUB);
  cut(C::LAYER, C::FRONT, flat(-50, 350, 330, 510, 30), -.016f, S(0x585c60, M_PLAIN, .6f), 0, 0, TUB);
  // ---- the back
  cut(C::LAYER, C::BACK, q.front({{-50, 2222, 0}, {910, 2222, 60}, {940, 2800, 60}, {-50, 2850, 0}}), .003f, rubber, 1, 0, UPPER);
  cut(C::SCREEN, C::BACK, q.front({{-50, 2264, 0}, {868, 2264, 50}, {898, 2768, 50}, {-50, 2800, 0}}), 0, S(0x2b3634, M_PANE, .08f, 0, .30f), 1, 0, UPPER);
  cut(C::LAYER, C::BACK, q.front({{-50, 2232, 0}, {900, 2232, 0}, {930, 2790, 0}, {-50, 2790, 0}}), 0, dark, 2, 0, UPPER, 2);
  cut(C::LAYER, C::BACK, flat(-50, 1217, 910, 2100, 16), .018f, black, 2, -1);  // the frame of the poster, a little across the middle
  cut(C::LAYER, C::BACK, flat(-50, 1217, 140, 2100, 16), .018f, black, 2, 1);
  for (int g = 0; g < 3; g++) {  // the engine breathes through these
    static const float h0[] = {1825, 1562, 1400}, h1[] = {2100, 1750, 1445};
    const int n = g == 0 ? 6 : g == 1 ? 4 : 2;
    if (g < 2) cut(C::LAYER, C::BACK, flat(185, h0[g], 880, h1[g]), .002f, S(0x20302f, M_PLAIN, .6f), 1, 1, 255, 1);
    for (int i = 0; i < n; i++) {
      const float h = lerp(h0[g] + 13, h1[g] - 13, i / (n - 1.f));
      cut(C::LAYER, C::BACK, flat(180, h - 13, 880, h + 13), -.012f, black, 0, 1);
    }
  }
  cut(C::LAYER, C::BACK, flat(175, 1200, 885, 1380), .010f, rubber, 1, 1);
  for (int s = 0; s < 3; s++) {  // and through slits round both corners
    static const float h0[] = {2130, 1850, 1470}, h1[] = {2600, 2000, 1750};
    const int n = s ? 7 : 9;
    for (int lr : {1, -1}) {
      if (s && lr < 0) continue;
      cut(C::LAYER, C::CORNER_B, q.corner({{11400, h0[s], 1250, 0}, {11900, h0[s], 1090, 0}, {11900, h1[s], 1090, 0}, {11400, h1[s], 1250, 0}}), .002f, S(0x2a6d69, M_PLAIN, .5f), 1, lr, 255, 1);
      for (int i = 0; i < n; i++) {
        const float h = lerp(h0[s] + 10, h1[s] - 10, i / (n - 1.f));
        cut(C::LAYER, C::CORNER_B, q.corner({{11400, h - 10, 1250, 0}, {11900, h - 10, 1090, 0}, {11900, h + 10, 1090, 0}, {11400, h + 10, 1250, 0}}), -.010f, black, 0, lr);
      }
    }
  }
  for (int i = 0; i < 2; i++) cut(C::LAYER, C::BACK, flat(270, 1110, 470, 1180, 14), i ? -.014f : 0, black, 0);
  cut(C::LAYER, C::BACK, flat(-50, 808, 1010, 997, 20), .003f, black, 1, 0, TUB);
  cut(C::LAYER, C::BACK, flat(488, 813, 942, 940, 10), .010f, S(0x1a0c0e, M_PLAIN, .3f), 0, 0, TUB);
  cut(C::LAYER, C::BACK, flat(492, 817, 545, 936), .003f, white, 1, 0, TUB), cut(C::LAYER, C::BACK, flat(549, 817, 798, 936), .003f, red, 1, 0, TUB), cut(C::LAYER, C::BACK, flat(802, 817, 938, 936), .003f, orange, 1, 0, TUB);
  for (float z : {632.f, 716.f}) cut(C::LAYER, C::BACK, flat(z - 2, 817, z + 2, 936), .003f, S(0x4a0a0e, M_PLAIN, .3f), 0, 0, TUB);
  cut(C::LAYER, C::BACK, flat(838, 605, 942, 655, 6), .008f, red, 0, 0, TUB);
  cut(C::LAYER, C::BACK, flat(-50, 584, 1400, 596), -.004f, rubber, 0, 0, TUB);
  cut(C::LAYER, C::CORNER_B, C::oval({q.x(11790), 1.120f, 1.185f}, .115f, .115f, 0, {.7071f, 0, .7071f}), .003f, S(0xf4f4f0, M_PLAIN, .4f), 0, -1);  // the disc with the speed it may drive
  // ---- lights
  c.glow.push_back({LT_HEAD_R, C::FRONT, q.front({{798, 632, 0}, {1080, 632, 0}, {1080, 740, 0}, {798, 740, 0}}), 0xfff3dc, .55f});
  c.glow.push_back({LT_IND_R, C::FRONT, q.front({{1106, 632, 0}, {1192, 632, 0}, {1192, 740, 0}, {1106, 740, 0}}), 0xff9a1e, .30f});
  c.glow.push_back({LT_IND_R, C::BACK, q.front({{806, 822, 0}, {934, 822, 0}, {934, 932, 0}, {806, 932, 0}}), 0xff9a1e, .30f});
  c.glow.push_back({LT_REV, C::BACK, q.front({{496, 822, 0}, {541, 822, 0}, {541, 932, 0}, {496, 932, 0}}), 0xf4f8ff, .22f});
  c.glow.push_back({LT_TAIL, C::BACK, q.front({{718, 822, 0}, {794, 822, 0}, {794, 932, 0}, {718, 932, 0}}), 0xa80f12, 0});
  c.glow.push_back({LT_BRAKE, C::BACK, q.front({{553, 822, 0}, {714, 822, 0}, {714, 932, 0}, {553, 932, 0}}), 0xff2214, .28f});
  c.tailAt = {q.x(11985), .88f, .67f};
  // ---- fitted to it
  c.paints = {0xf2f2ee};
  c.plateF = {.431f, .006f}, c.plateR = {.895f, .010f}, c.plateOnR = -1;
  c.badgeF = {0, 0}, c.badgeR = {0, 0};
  c.aerial = {0, 0, 9};
  c.wiper = {{C::FRONT, {-.88f, 1.150f}, {-.86f, 1.330f}, {-.02f, 1.300f}}, {C::FRONT, {.88f, 1.150f}, {.86f, 1.330f}, {.03f, 1.360f}}};
  c.rims = {CarKit::heavy(S(0x8f918f, M_METAL, .55f, 0, .25f), .628f), CarKit::heavy(S(0x8f918f, M_METAL, .55f, 0, .25f), .628f, 10, true)};
  auto &i = c.cabin;
  i.own = true;
  i.helm = {q.x(850), 1.330f, -.66f}, i.helmR = .245f, i.helmTilt = 1.12f, i.spokes = 2;
  i.floor = .35f, i.firewall = q.x(40), i.wall = 0;
  i.dash = q.line({{70, 1175}, {200, 1205}, {420, 1215}, {500, 1195}, {520, 1150}, {470, 1080}});
  i.brow = 2, i.belt = 1.3f;
  i.dashLow = S(0xc4c7c2, M_PLAIN, .75f), i.pillar = S(0xb9bdb8, M_PLAIN, .75f), i.roof = S(0xd2d4cf, M_PLAIN, .7f), i.door = i.dashLow, i.dashF = i.dashLow, i.carpet = i.dashLow;
  for (auto &s : BusFit::seats()) c.places.push_back({s.x, s.h, s.z, s.back ? PI : 0});
  c.more = [q](CarKit &k, CarModel &o, int lod, Mesh *all) {
    Mesh &body = all ? *all : o.body;
    MB m(&body);
    const Finish white = S(0xffffff, M_CARPAINT, .35f), black = S(0x17181a, M_PLAIN, .5f);
    // the white rail along both edges of the roof with a lamp at each end
    for (int e : {-1, 1}) {
      static const float X[][2] = {{420, 2618}, {2600, 2634}, {6000, 2648}, {9500, 2672}, {11200, 2692}};
      for (int j = 0; j < 4; j++)
        for (int n = lod ? 1 : 4, i = 0; i < n; i++) {
          const vec2 a{lerp(X[j][0], X[j + 1][0], i / (float)n), lerp(X[j][1], X[j + 1][1], i / (float)n)}, b{lerp(X[j][0], X[j + 1][0], (i + 1) / (float)n), lerp(X[j][1], X[j + 1][1], (i + 1) / (float)n)};
          auto P = [&](vec2 p, float h, float z) { return vec3{q.x(p.x), p.y * .001f + h, z * e}; };
          m.st = white;
          auto quad = [&](vec3 p0, vec3 p1, vec3 p2, vec3 p3) { e > 0 ? m.quad(p1, p0, p3, p2) : m.quad(p0, p1, p2, p3); };
          quad(P(a, 0, 1.232f), P(b, 0, 1.232f), P(b, .062f, 1.224f), P(a, .062f, 1.224f)), quad(P(a, .062f, 1.224f), P(b, .062f, 1.224f), P(b, .074f, 1.190f), P(a, .074f, 1.190f));
          if (!lod) m.st = S(0x9aa0a0, M_PLAIN, .6f), quad(P(a, 0, 1.200f), P(b, 0, 1.200f), P(b, 0, 1.232f), P(a, 0, 1.232f));
        }
      if (lod < 2) {
        m.st = S(0xd8902a, M_PLAIN, .12f), m.bbox({q.x(420), 2.63f, 1.20f * e - .035f}, {q.x(355), 2.70f, 1.20f * e + .035f});
        m.st = S(0xdfe4e4, M_PLAIN, .12f), m.bbox({q.x(355), 2.63f, 1.18f * e - .035f}, {q.x(300), 2.70f, 1.18f * e + .035f});
        m.st = S(0xa81018, M_PLAIN, .12f), m.bbox({q.x(11330), 2.70f, 1.19f * e - .035f}, {q.x(11200), 2.77f, 1.19f * e + .035f});
      }
    }
    // hatches in the roof
    for (float x : {1500.f, 3600.f, 5700.f, 7800.f, 9500.f}) {
      if (lod > 1) break;
      const float h = 2.848f + .046f * smooth(1000, 10000, x);
      m.st = S(0xe9ebe6, M_PLAIN, .4f);
      lod ? m.bbox({q.x(x) - .33f, h, -.28f}, {q.x(x) + .33f, h + .075f, .28f}, 4) : m.roundBox({q.x(x), h + .035f, 0}, {.35f, .055f, .30f}, .045f);
    }
    // mirrors that hang from the upper corners
    for (int e : {-1, 1}) {
      const vec3 p{q.x(150), 2.04f, 1.33f * e};
      m.st = black;
      if (lod > 1) {
        m.box(p, {.045f, .195f, .08f});
        continue;
      }
      if (lod) {
        m.box(p, {.045f, .195f, .08f}), m.bbox({q.x(190), 2.24f, 1.20f * std::min(0, e) + 1.33f * std::min(0, e) * .1f + (e > 0 ? 1.12f : 0)}, {q.x(160), 2.27f, e > 0 ? 1.34f : -1.12f});
        continue;
      }
      m.roundBox(p, {.045f, .195f, .08f}, .03f);
      m.tube({{q.x(250), 2.42f, 1.10f * e}, {q.x(170), 2.44f, 1.20f * e}, {q.x(130), 2.40f, 1.31f * e}, {q.x(140), 2.20f, 1.33f * e}}, .016f, 7);
      m.st = S(0x9fb0bc, M_METAL, .03f, 0, 1);
      m.box(p + vec3{-.0455f, e > 0 ? .055f : 0, 0}, {.001f, e > 0 ? .115f : .170f, .066f});
      if (e > 0) m.ball(p + vec3{-.040f, -.125f, 0}, {.012f, .055f, .060f}, 12, 6);
    }
    // frames of the plates and posters on the sides
    auto frame = [&](int e, float x0, float x1, float h0, float h1, Finish f, float up) {
      vec3 p{0, 0, 1.25f}, n;
      m.st = f;
      m.bbox({q.x(x1), h0 * .001f, e > 0 ? 1.245f : -1.25f - up}, {q.x(x0), h1 * .001f, e > 0 ? 1.25f + up : -1.245f}, e > 0 ? 16 : 32);
    };
    if (lod < 2) {
      frame(-1, 3665, 6490, 570, 1262, S(0x9ea3a6, M_METAL, .4f, 0, .5f), .012f), frame(1, 3400, 5250, 570, 1262, S(0x9ea3a6, M_METAL, .4f, 0, .5f), .012f);
    } else
      frame(-1, 3665, 6490, 570, 1262, S(0x6a6f8a, M_PLAIN, .5f), .018f), frame(1, 3400, 5250, 570, 1262, S(0x6a6f8a, M_PLAIN, .5f), .018f);
    struct Plate { int e; float x0, x1, h; };
    static const Plate plates[] = {{-1, 1890, 3390, 1060}, {-1, 6550, 8080, 1100}, {-1, 8110, 9640, 1110}, {1, 2030, 3240, 1060}, {1, 7950, 9310, 1100}, {1, 9340, 10700, 1120}};
    if (lod < 2)
      for (auto &p : plates) {
        frame(p.e, p.x0, p.x1, p.h, p.h + 165, S(0x24272a, M_PLAIN, .5f), .010f);
        if (!lod)
          for (float x : {p.x0 + 20, p.x1 - 20}) frame(p.e, x - 20, x + 20, p.h - 30, p.h + 195, black, .020f);
      }
    // what is printed on them: one set for each of the four lines
    if (!lod)
      for (int l = 0; l < 4; l++) {
        MB d(&o.livery[l]);
        d.st = S(0xffffff, M_SIGN, .45f);
        auto side = [&](int e, float x0, float x1, float h0, float h1, vec4 uv, float up) {
          const float z = (1.25f + up) * e, a = q.x(e > 0 ? x1 : x0), b = q.x(e > 0 ? x0 : x1);
          const int n = 4;
          for (int i = 0; i < n; i++) {
            const float t0 = i / (float)n, t1 = (i + 1) / (float)n;
            d.quadUV({lerp(a, b, t0), h0 * .001f, z}, {lerp(a, b, t1), h0 * .001f, z}, {lerp(a, b, t1), h1 * .001f, z}, {lerp(a, b, t0), h1 * .001f, z}, {lerp(uv.x, uv.z, t0), uv.y, lerp(uv.x, uv.z, t1), uv.w});
          }
        };
        for (auto &p : plates) side(p.e, p.x0 + 42, p.x1 - 42, p.h + 8, p.h + 157, CarSigns::busPlate[l], .022f);
        side(-1, 3685, 6470, 590, 1242, CarSigns::busAd[l], .022f), side(1, 3420, 5230, 640, 1200, CarSigns::busAd[(l + 1) % 4], .022f);
        k.print(o.livery[l], CarShape::BACK, {.182f, 1.210f}, {.878f, 1.370f}, CarSigns::busTail[l], 1, .022f, 4, 1);
        k.print(o.livery[l], CarShape::BACK, {-.885f, 1.500f}, {.115f, 1.720f}, CarSigns::busAd[(l + 2) % 4], 1, .034f, 6, 2);
        k.print(o.livery[l], CarShape::FRONT, {-.70f, .835f}, {.70f, 1.085f}, CarSigns::busAd[(l + 3) % 4], 1, .012f, 8, 1);
        auto field = [&](Mesh &t, Finish f, float up) {
          MB b(&t);
          b.st = f;
          vec3 v[2][9], n;
          for (int j = 0; j < 9; j++)
            for (int i = 0; i < 2; i++) {
              const float z = lerp(.98f, -.98f, j / 8.f);
              k.find(CarShape::FRONT, fabsf(z) + 1e-3f, i ? 2.685f : 2.430f, v[i][j], n);
              v[i][j].z = z, v[i][j].x += up;
            }
          const vec4 u = CarSigns::busFront[l];
          for (int j = 0; j < 8; j++) b.quadUV(v[0][j], v[0][j + 1], v[1][j + 1], v[1][j], {lerp(u.x, u.z, j / 8.f), u.y, lerp(u.x, u.z, (j + 1) / 8.f), u.w});
        };
        field(o.livery[l], S(0xffffff, M_SIGN, .3f, .16f), .016f);
      }
    // the doors: two leaves each, hung at the outer edges of the opening
    struct Leaf { int part; float at, w, y0, y1, g0; bool sheet; };
    static const Leaf leaves[] = {{VP_DOOR_FL, 440, -.664f, .358f, 2.338f, 0, false}, {VP_DOOR_FR, 1840, .734f, .358f, 2.338f, 0, false}, {VP_DOOR_RL, 5680, -.799f, .462f, 2.408f, 1.262f, true}, {VP_DOOR_RR, 7300, .819f, .462f, 2.408f, 1.262f, true}};
    if (lod < 2)
      for (auto &l : leaves) {
        const vec3 h{q.x(l.at), 0, 0};
        BusFit::leaf(k, o.part[l.part], &o.dpane[l.part - VP_DOOR_FL], h, l.w, l.y0, l.y1, l.g0, l.sheet, lod);
        o.pivot[l.part] = {h.x - .03f * sgn(-l.w), 1.4f, 1.17f};
        o.pivot[l.part].x = h.x + (l.w > 0 ? .045f : -.045f);
        if (!lod) {
          m.st = S(0xc4c9cc, M_METAL, .22f, 0, .85f);
          m.cyl({o.pivot[l.part].x, .36f, 1.165f}, {o.pivot[l.part].x, 2.40f, 1.165f}, .020f, .020f, 8, false);
        }
      }
    if (lod < 2) BusFit::room(k, o, lod);
    if (!all) o.floorY = BusFit::FLOOR, o.roofY = 2.72f;
  };
  return c;
}
#endif
