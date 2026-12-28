// ============================================================================
//  THE METRO OF PARIS: DOORS ALONG THE PLATFORMS
//     Lines 1, 4 and 14 run without a driver, so a barrier of glass keeps
//     everybody off their tracks. It stands a hand behind the edge, follows it
//     through every bend, and opens where the doors of a train come to rest.
//     One row of GATE_LOOK for every kind of it. Measures in metres, heights
//     above the platforms.
// ============================================================================
struct GateLook {
  const char *line, *name;            // name: only that station, null: all others of the line
  float glass, post, beam;            // upper edge of the glass, of the cases beside an opening, and of the beam over everything, 0 for none
  float wide;                         // of such a case
  unsigned pale, dark, foot, leaf;    // the cases and every other frame; the frames between those; the closed part at the floor; the frames of the leaves
  unsigned slit;                      // the upright light on every case
  bool strip;                         // a bright line under the beam
};
static const GateLook GATE_LOOK[] = {
    {"1", "Franklin D. Roosevelt", 1.60f, 1.70f, 0, .22f, 0x1d1d20, 0x1d1d20, 0xe6e3da, 0x2a2b2e, 0x3f74ff, false},
    {"1", nullptr, 1.60f, 1.70f, 0, .22f, 0xdcd8cc, 0x494c50, 0x999b9b, 0x5c6064, 0x3f74ff, false},
    {"4", nullptr, 2.10f, 2.10f, 2.60f, .20f, 0xf1f1ee, 0xb9bcbe, 0xc4c6c6, 0xb9bcbe, 0xff8a1c, true},
    {"14", nullptr, 2.10f, 2.10f, 2.62f, .16f, 0xb9b7b0, 0xb9b7b0, 0xa8a7a2, 0x9a9da0, 0xa060d8, true},
};
static constexpr int GATE_LOOKS = (int)(sizeof GATE_LOOK / sizeof *GATE_LOOK);
static int gateLook(int stn) {  // a row of GATE_LOOK, or -1
  const MetroLine &l = gMetro.line[gMetro.stn[stn].line];
  for (int i = 0; i < GATE_LOOKS && !NEW_YORK && l.gates && l.trains; i++)
    if (!strcmp(l.name, GATE_LOOK[i].line) && (!GATE_LOOK[i].name || !strcmp(gMetro.stn[stn].name, GATE_LOOK[i].name))) return i;
  return -1;
}

// Near its ends the cars of a train that comes out of a bend, or goes into one, may swing out further than anywhere else. There the edge of a platform gives way: how far, by 2 m steps
// along it. w: 1 the edge beside the track on the right of the axis, -1 the other one.
static std::vector<float> hallGive(const RailPartRow &q, const MetroStation &s, float w) {
  const MetroLine &l = gMetro.line[s.line];
  const RailPath &t = l.tr;
  const float half = s.half, E = s.edge();
  const int N = (int)ceilf(half);
  std::vector<float> give(N + 1, 0.f);
  if (w < 0 && q.o0 < 0) return give;
  const float o = s.form == 1 ? -w : w, a0 = w > 0 ? q.s0 : std::min(q.o0, q.o1), a1 = w > 0 ? q.s1 : std::max(q.o0, q.o1), b = l.car.L * .33f;
  for (float e : {a0, a1})
    for (float x = -14; x <= 14; x += .7f) {
      const vec3 f = t.at(e + x + b), r = t.at(e + x - b), d = norm(flat(f - r)), n{-d.z, 0, d.x}, c = (f + r) * .5f;
      for (float z = -l.car.nose; z <= l.car.nose; z += .9f)
        for (float h : {-l.car.out, l.car.out}) {
          const vec3 p = c + d * z + n * h;
          const vec2 v = MetroMap::local(s, p.x, p.z);
          if (fabsf(v.x) > half) continue;
          float &g = give[(int)roundf((v.x + half) / (2 * half) * N)];
          g = std::max(g, o * v.y + .04f - o * w * E);
        }
    }
  return give;
}

// Where the doors of one barrier are. in: towards the platform it guards, 1 is to the right of the axis; w as above.
struct GateRow {
  static constexpr float BACK = .23f, HALF = .97f, DEEP = .10f;  // from the edge to its middle; half an opening; half as thick as its cases
  struct Door {
    float u, v, yaw;  // along the platform, across; the way the barrier runs there, with the platform on its right
    vec3 p;
  };
  std::vector<Door> door;
  std::vector<float> give;
  float in = 0, w = 0, half = 0, E = 0;
  bool isle = false;
  float across(float u) const {
    const int N = (int)give.size() - 1;
    const float x = clampf((u / half + 1) * .5f, 0, 1) * N;
    const int i = std::min(N - 1, (int)x);
    return w * (E + (isle ? -1 : 1) * lerp(give[i], give[i + 1], x - i)) + in * BACK;
  }
  static vec3 place(const MetroStation &s, float u, float v) {
    const vec2 a = MetroMap::place(s, u, v);
    return {a.x, s.y, a.y};
  }
};
static const GateRow *gateRow(int stn, int w) {  // null: that track has none
  static const std::vector<GateRow> all = [] {
    std::vector<GateRow> o(gMetro.stn.size() * 2);
    for (auto &l : gMetro.line)
      for (int j = 0; j < (int)l.stop.size(); j++) {
        const MetroStop &q = l.stop[j];
        const MetroStation &s = gMetro.stn[q.station];
        if (gateLook(q.station) < 0) continue;
        GateRow &g = o[q.station * 2 + (q.v < 0)];
        if (g.in != 0) continue;
        g.w = q.v < 0 ? -1.f : 1.f, g.in = q.way * q.side, g.half = s.half, g.E = s.edge(), g.isle = s.form == 1;
        for (int i = l.car.kind == CK_N ? RAIL_PARTS : 0; i < RAIL_PARTS; i++)
          if (RAIL_PART[i].kind == 0 && RAIL_PART[i].flags == q.station) g.give = hallGive(RAIL_PART[i], s, g.w);
        if (g.give.empty()) g.give.assign(2, 0.f);
        for (int c = 0; c < l.car.cars; c++) {
          const CarPose P = l.pose(q.s, c);
          const int cab = (c == 0) - (c == l.car.cars - 1);
          for (int i = 0; i < l.car.doors; i++) {
            const vec3 p = P.at({l.car.door(i, cab), l.car.floor, q.side * l.car.out});
            const float u = MetroMap::local(s, p.x, p.z).x;
            if (fabsf(u) > s.half - GateRow::HALF - .3f) continue;
            const vec3 a = GateRow::place(s, u - g.in * GateRow::HALF, g.across(u - g.in * GateRow::HALF)), b = GateRow::place(s, u + g.in * GateRow::HALF, g.across(u + g.in * GateRow::HALF));
            g.door.push_back({u, g.across(u), atan2f(b.z - a.z, b.x - a.x), (a + b) * .5f});
          }
        }
        std::sort(g.door.begin(), g.door.end(), [](const GateRow::Door &a, const GateRow::Door &b) { return a.u < b.u; });
      }
    return o;
  }();
  const GateRow &g = all[stn * 2 + (w < 0)];
  return g.in != 0 ? &g : nullptr;
}

struct GateArt {
  inline static vec4 face[GATE_LOOKS], hatch;
  static void paint() {
    for (int i = 0; i < GATE_LOOKS; i++) {
      const GateLook &k = GATE_LOOK[i];
      if (NEW_YORK) continue;
      face[i] = gAtlas.add(40, 256, [&k](Paint &p) {  // the front of a case: a lid with a keyhole, and what one had better know
        const float y = 256 / k.post;
        p.all(k.pale), p.fill(k.dark, 0, 0, 40, y * .06f), p.fill(k.dark, 0, 252, 40, 4), p.fill(k.dark, 3, y * .10f, 1, y * .80f, .5f), p.fill(k.dark, 36, y * .10f, 1, y * .80f, .5f), p.fill(k.dark, 3, y * .90f, 34, 1, .5f), p.disc(0x18181a, 30, y * .82f, 2.2f);
        p.fill(0xf2c21a, 7, y * 1.42f, 26, 24), p.fill(0x17171a, 9, y * 1.42f + 3, 22, 7), p.poly(0x17171a, {{13, y * 1.42f + 12}, {27, y * 1.42f + 12}, {20, y * 1.42f + 22}});
      });
    }
    if (NEW_YORK) return;
    hatch = gAtlas.add(110, 256, [](Paint &p) {  // a narrow door for the staff, between two panes
      p.all(0xd3d0c6), p.frame(0x8b8d8e, 3, 3), p.fill(0x8b8d8e, 4, 40, 102, 2), p.disc(0x18181a, 96, 130, 4), p.fill(0xf2c21a, 34, 186, 42, 36), p.fill(0x17171a, 38, 190, 34, 9), p.poly(0x17171a, {{42, 202}, {68, 202}, {55, 218}});
    });
  }
};
static const Finish GATE_GLASS = S(0x9fb4b0, M_PANE, .05f, 0, .015f);  // almost nothing: the trains behind it are what one looks at
// One leaf, seen from the platform: x from 0, where the two meet, to d * its width. It slides behind the panes beside it.
static void gateWing(MB &m, MB &g, const GateLook &k, float d) {
  const float w = GateRow::HALF, x0 = std::min(0.f, d * w), x1 = std::max(0.f, d * w), z0 = -.075f, z1 = -.03f, e = d > 0 ? x0 : x1;
  const Finish f = S(k.leaf, M_METAL, .4f, 0, .35f);
  m.st = f;
  m.bbox({x0, .02f, z0}, {x1, .30f, z1}, 1 | 2 | 4);
  m.bbox({x0, .93f, z0}, {x1, .975f, z1}, 1 | 2 | 4);
  for (float x : {x0, x1 - .045f}) m.bbox({x, .30f, z0}, {x + .045f, k.glass, z1}, 1 | 2 | 4);
  if (k.beam > 0) m.bbox({x0, k.glass - .05f, z0}, {x1, k.glass, z1}, 1 | 2 | 8);
  m.st = S(0x121314, M_RUBBER, .8f);
  m.bbox({e - .014f, .02f, z0 - .004f}, {e + .014f, k.glass, z1 + .004f}, 4 | (d > 0 ? 1 : 2));
  g.st = GATE_GLASS;
  g.quad({x0 + .045f, .30f, -.052f}, {x1 - .045f, .30f, -.052f}, {x1 - .045f, k.glass, -.052f}, {x0 + .045f, k.glass, -.052f});
}
// All of one barrier that does not move.
static void gateLine(Kit &kit, int stn, int w, bool fine) {
  const GateRow *r = gateRow(stn, w);
  if (!r) return;
  const GateLook &k = GATE_LOOK[gateLook(stn)];
  const int look = (int)(&k - GATE_LOOK);
  const MetroStation &s = gMetro.stn[stn];
  const Finish pale = S(k.pale, M_PLAIN, .30f), dark = S(k.dark, M_PLAIN, .35f), foot = S(k.foot, M_PLAIN, .35f), rail = S(0xb4b8ba, M_METAL, .3f, 0, .8f);
  const float D = GateRow::DEEP, C = k.wide;
  auto at = [&](float u) { return GateRow::place(s, u, r->across(u)); };
  auto frame = [&](float a, float b, float &L) {  // from one place to another, the platform on the right: the origin lies in the middle
    if (r->in < 0) std::swap(a, b);
    const vec3 p = at(a), q = at(b);
    L = len(q - p);
    return Dig(kit, (p + q) * .5f, atan2f(q.z - p.z, q.x - p.x));
  };
  int n = 0;
  auto panes = [&](float a, float b) {  // between two openings: the cases at either end stand by themselves
    if (b - a < .04f) return;
    const int m = std::max(1, (int)ceilf((b - a) / 2.8f));
    for (int i = 0; i < m; i++, n++) {
      float L;
      Dig d = frame(lerp(a, b, (float)i / m), lerp(a, b, (i + 1.f) / m), L);
      const float X = L * .5f, z0 = -.005f, z1 = .045f, top = k.glass + .02f;
      d.m.st = n % 3 == 1 ? S(rgb(k.foot) * .55f, M_PLAIN, .4f) : foot;
      d.m.bbox({-X, 0, z0}, {X, .32f, z1}, 1 | 2 | 4 | 16);  // so thin that from the track one may as well see its front
      if (!fine) continue;
      d.m.st = rail;
      d.m.bbox({-X, .93f, z0}, {X, .975f, z1}, 1 | 2 | 4 | 16);
      d.m.st = n & 1 ? dark : pale;
      if (n % 4 == 2 && L > 2 && k.pale != k.dark) {  // here a narrow door for the staff stands between two panes
        d.m.bbox({-.30f, .32f, z0 - .01f}, {.30f, top, z1 + .01f}, 4 | 32);
        d.sign({0, (.32f + top) * .5f, z1 + .012f}, .60f, top - .32f, {0, 0, 1}, GateArt::hatch, .01f);
      } else if (L > 1.2f)
        d.m.bbox({-.028f, .32f, z0}, {.028f, top, z1}, 4 | 8 | 16);
      if (k.beam > 0) d.m.st = n & 1 ? dark : pale;  // not the picture of that door. The low barriers of line 1 have the same fault still
      if (i) d.m.bbox({-X - .028f, .32f, z0}, {-X + .028f, top, z1}, 4 | 8 | 16);
      if (k.beam <= 0) d.m.st = S(0xd4e6e0, M_PLAIN, .1f, .04f), d.m.quad({-X, k.glass - .010f, .024f}, {X, k.glass - .010f, .024f}, {X, k.glass, .024f}, {-X, k.glass, .024f});  // its bare upper edge catches the light
      d.g.st = GATE_GLASS;
      d.g.quad({-X, .32f, .02f}, {X, .32f, .02f}, {X, k.glass, .02f}, {-X, k.glass, .02f});
    }
  };
  auto solid = [&](float a, float b) {  // up to the vault: nobody climbs over it
    const int m = std::max(1, (int)ceilf((b - a) / (s.bend == 0 ? 99.f : 3.f)));
    for (int i = 0; i < m && b - a > .02f; i++) {
      float L;
      Dig d = frame(lerp(a, b, (float)i / m), lerp(a, b, (i + 1.f) / m), L);
      d.hard({-L * .5f - .01f, -.2f, -.11f}, {L * .5f + .01f, 4.2f, .11f}, SF_METAL, true);
    }
  };
  float from = -s.half + (s.air ? 0 : .25f);
  for (size_t i = 0; i <= r->door.size(); i++) {
    const bool last = i == r->door.size();
    const float to = last ? s.half - (s.air ? 0 : .25f) : r->door[i].u - GateRow::HALF;
    panes(from + (i ? C : 0), to - (last ? 0 : C));
    if (fine) solid(from, to);
    if (last) break;
    const GateRow::Door &q = r->door[i];
    Dig d(kit, q.p, q.yaw);
    for (float e : {-1.f, 1.f}) {
      const float x0 = e < 0 ? -GateRow::HALF - C : GateRow::HALF, x1 = x0 + C, x = (x0 + x1) * .5f;
      d.m.st = pale;
      d.m.bbox({x0, 0, -D}, {x1, k.post, D}, 4 | 32);
      d.sign({x, k.post * .5f, D}, C, k.post, {0, 0, 1}, GateArt::face[look], .01f);
      if (!fine) continue;
      d.m.st = S(k.slit, M_GLOW, .4f, .10f);
      const float g = x - e * (C * .5f - .035f);
      d.m.quad({g - .012f, 1.0f, D + .003f}, {g + .012f, 1.0f, D + .003f}, {g + .012f, 1.36f, D + .003f}, {g - .012f, 1.36f, D + .003f});
    }
    if (fine) d.deck(-GateRow::HALF, GateRow::HALF, -D - .02f, D + .02f, .008f, S(0xe8e5da, M_PLAIN, .4f));  // the sill, where nothing stands
    from = q.u + GateRow::HALF;
  }
  if (fine)  // between their ends and the mouth of the tunnel, which is a little wider than the track, nobody squeezes past
    for (float g : {-1.f, 1.f}) {
      const float u = g * (s.half - .20f), v = r->across(u), side = Tube::of(gMetro.line[s.line]).side + .06f, to = r->isle ? r->w * (s.gap * .5f - side) : r->w * (s.gap * .5f + side);
      const vec3 p = GateRow::place(s, u, (v + to) * .5f), a = GateRow::place(s, u, v), b = GateRow::place(s, u, to), d = b - a;
      if (len(d) > .02f) kit.solid(SOL_BOX, p, {len(d) * .5f + .05f, 0, .08f}, atan2f(d.z, d.x), s.y - .2f, s.y + 4.2f, s.y + 4.2f, SF_METAL, true);
    }
  if (k.beam > 0) {  // the taller ones carry a beam with their light and the way the trains go
    const Finish f = S(k.pale, M_PLAIN, .3f);
    const float a = -s.half + (s.air ? 0 : .25f), b = -a;
    bool bent = s.bend != 0;
    for (float e : r->give) bent |= fabsf(e - r->give[0]) > .001f;  // where the edge gives way to the cars, the barrier goes along with it
    std::vector<float> cut{a};
    if (bent && fine)  // a piece of its own over every door, or the plates there would sink into it
      for (auto &q : r->door) cut.push_back(q.u - GateRow::HALF), cut.push_back(q.u + GateRow::HALF);
    else
      for (int i = 1, m = (int)ceilf((b - a) / (s.bend == 0 ? 25.f : 5.f)); i < m; i++) cut.push_back(lerp(a, b, (float)i / m));
    cut.push_back(b);
    for (size_t i = 0; i + 1 < cut.size(); i++) {
      float L;
      Dig d = frame(cut[i], cut[i + 1], L);
      const float X = L * .5f;
      d.m.st = f;
      d.m.bbox({-X, k.glass, -.10f}, {X, k.beam, .12f}, 1 | 2);
      d.m.st = S(gMetro.line[s.line].col, M_PLAIN, .4f);
      d.m.quad({-X, k.beam - .06f, .123f}, {X, k.beam - .06f, .123f}, {X, k.beam - .03f, .123f}, {-X, k.beam - .03f, .123f});
      if (k.strip) d.m.st = S(0xf6f8ff, M_GLOW, .4f, .16f), d.m.bbox({-X, k.glass - .02f, .125f}, {X, k.glass + .04f, .16f}, 1 | 2);
    }
    if (fine)
      for (auto &q : r->door) Dig(kit, q.p, q.yaw).sign({0, (k.glass + k.beam) * .5f + .02f, .124f}, 1.36f, .32f, {0, 0, 1}, whither(stn, r->w > 0 ? 0 : 1), .06f);
  }
}
