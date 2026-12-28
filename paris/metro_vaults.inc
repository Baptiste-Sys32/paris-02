// ============================================================================
//  THE METRO OF PARIS: PLATFORM HALLS OF LINES 4 AND 11
//     What their halls have that the others lack: coloured panels behind the
//     seats, trays with bare tubes, ribs across the vault. Included by
//     metro_looks.inc, whose codes and tools are used here.
// ============================================================================
void LookArt::deep(const std::function<void(vec4 &, int, int, const std::function<void(Paint &)> &)> &add) {
  add(wing, 256, 184, [](Paint &p) {  // narrow behind the seats, wide above them, with round corners; it takes the colour of the row
    auto shape = [&](float in, unsigned c) {
      std::vector<vec2> r;
      const float X = 128 - in, y0 = in, y1 = 184 - in, R = 26 - in * .6f;
      r.push_back({X * .80f, y0}), r.push_back({X * .80f, 34});
      for (int i = 1; i <= 6; i++) r.push_back({X * lerp(.80f, 1.f, smooth(0.f, 1.f, i / 6.f)), 34 + i * 6.f});
      for (int i = 0; i <= 6; i++) r.push_back({X - R + R * cosf(PI * .5f * i / 6), y1 - R + R * sinf(PI * .5f * i / 6)});
      std::vector<vec2> q;
      for (auto &a : r) q.push_back({128 + a.x, a.y});
      for (size_t i = r.size(); i-- > 0;) q.push_back({128 - r[i].x, r[i].y});
      p.poly(c, q);
    };
    shape(0, 0x8a8a8a), shape(2.5f, 0xffffff);
    p.fill(0xb4b4b4, 40, 4, 176, 3), p.fill(0xe4e4e4, 32, 30, 192, 2);
    for (int i = 0; i < 15; i++) p.disc(0x6a6a6a, 30 + i * 14.f, 175, 1.7f);
    for (int i = 0; i < 7; i++) p.disc(0x6a6a6a, 8, 76 + i * 13.f, 1.7f), p.disc(0x6a6a6a, 248, 76 + i * 13.f, 1.7f);
  });
  add(strips, 560, 58, [](Paint &p) {  // under the name: white for the ways out, thinner and blue for the rest
    p.all(0xf2f2ee), p.fill(0x141f66, 0, 0, 560, 19);
    auto arrow = [&](float x, float y, float r, unsigned c) { p.fill(c, x + r * .7f, y - r * .22f, r * 1.4f, r * .44f), p.poly(c, {{x, y}, {x + r, y + r}, {x + r, y - r}}); };
    arrow(12, 39, 11, 0x141f66), p.text("Exit", F_HELV, 25, 44, 39, 0x141f66, 90, -1);
    for (int i = 0; i < 3; i++) p.fill(0x141f66, 112 + i * 30.f, 28, 24, 23), p.text(i == 0 ? "1" : i == 1 ? "2" : "3", F_HELV, 19, 124 + i * 30.f, 39, 0xffffff);
    p.fill(0x9fa3a6, 278, 21, 3, 36), arrow(294, 39, 11, 0x141f66), p.text("All trains", F_HELV, 25, 328, 39, 0x141f66, 150, -1), p.disc(0x3fa05a, 530, 39, 12), p.text("i", F_HELV, 19, 530, 39, 0xffffff);
    arrow(12, 9, 6, 0xffffff), p.text("Tickets and services", F_HELV, 14, 34, 9, 0xffffff, 200, -1), arrow(294, 9, 6, 0xffffff), p.text("Street map", F_HELV, 14, 316, 9, 0xffffff, 120, -1);
  });
  add(tray, 512, 40, [](Paint &p) {  // its underside: rows of holes, as dark as if nothing shone on them
    p.all(0x4a4b4d), p.fill(0x7a7b7d, 0, 0, 512, 3), p.fill(0x7a7b7d, 0, 37, 512, 3);
    for (int i = 0; i < 128; i++)
      for (int j = 0; j < 6; j++) p.disc(0x161617, i * 4.f + 2, 7 + j * 5.2f, 1.2f);
  });
  add(arm, 96, 160, [](Paint &p) {  // bent like an S: from the vault (right, above) to the head of a door (left, below)
    vec2 last{84, 160};
    for (int i = 1; i <= 22; i++) {
      const float t = i / 22.f;
      const vec2 q{lerp(84.f, 14.f, smooth(.18f, .80f, t)), 160 - 154 * t};
      p.line(0x17171a, last.x, last.y, q.x, q.y, 6), last = q;
    }
    p.disc(0x17171a, 84, 156, 9, 4);
  });
}

// ---- lamp p: a tray of metal with holes, the tubes below it; from the vault an arm comes down to every other door along the platform ----
void HallDress::tray(float g, float v, float y, vec2 r) const {
  const Finish iron = S(k.iron, M_METAL, .5f, 0, .3f);
  w.sweep(along(r.x, r.y), {{v - .25f, UP + y + .17f, 0}, {v - .27f, UP + y + .26f, 0}, {v + .27f, UP + y + .26f, 0}, {v + .25f, UP + y + .17f, 0}}, {v, UP + y + .2f, 0}, true, iron);
  glow(4.2f, {{v - .25f, y + .17f}, {v + .25f, y + .17f}}, LookArt::tray, 0);
  glow(7.2f, {{v - .05f, y + .11f}, {v - .045f, y + .02f}, {v + .045f, y + .02f}, {v + .05f, y + .11f}}, LookArt::gaps, .30f);
  hung(v, y + .26f, 7.6f, .012f, black);
  const GateRow *q = gateRow(stn, (int)g);
  for (size_t i = 0; q && i < q->door.size(); i += 2) {
    Dig d(w.k, q->door[i].p, q->door[i].yaw);  // the platform lies where z grows
    const float z = 1.15f, y0 = 2.62f, y1 = h.flat ? h.CROWN - .58f : h.top(E + GateRow::BACK + z * .87f) + .02f;
    d.m.st = print(0, .8f), d.m.quadUV({0, y0, -.12f}, {0, y0, z}, {0, y1, z}, {0, y1, -.12f}, LookArt::arm);
    d.block({-.20f, y0, -.06f}, {.20f, y0 + .07f, .10f}, black, 4);
  }
}

// ---- V: four seats before a coloured panel that is narrow behind them and opens above them like a pair of wings, with the name on it ----
void HallDress::wing(Dig &d, float u, float g, float out) const {
  const float X = wingWide(k) * .5f;
  Hung(w, g, u, -X, X, .10f, 2.66f, .02f).picture(.055f, LookArt::wing, S(k.wing, M_SIGN, .45f, .02f));
  slab(u, 0, g, k.pw, k.low, k.low + k.ph, out + .05f, name, .05f, LookArt::rim(k));
  const float sw = std::min(k.pw, 2.3f), sh = sw * 58 / 560;
  paper(u, 0, g, sw, k.low - .04f - sh, k.low - .04f, .075f, LookArt::strips, print(.05f));
  seats(d, 0, g);
}

// ---- X: a deep case before the wall, a poster in it that shines ----
void HallDress::deepCase(Dig &d, float u, float g, vec4 uv) const {
  static constexpr float DEEP = .27f;
  const float X = 1.62f, foot = .56f, top = w.face[g < 0].up(foot, 2.42f);
  const Hung box(w, g, u, -X, X, foot, top, .02f);
  box.edge(DEEP, S(0xe9e8e2, M_PLAIN, .3f)), box.sheet(DEEP, S(0x2b2c2f, M_PLAIN, .3f));
  paper(u, 0, g, 3.06f, foot + .08f, w.face[g < 0].up(foot, 2.34f), DEEP + .012f, uv, print(.30f));
  d.hard({-X, foot, V(g, 1.4f) - g * (DEEP + .03f)}, {X, 2.3f, V(g, 1.4f)}, SF_METAL);
}

// ---- T: a rib of tiles, or a level slab, across the vault above the heads ----
struct HallRib {
  const char *line, *name;
  float u, wide, deep, flat;  // its middle; along the hall; how far it hangs below the vault; or its level underside, 0 for none
};
static const HallRib HALL_RIB[] = {
    {"4", "Montparnasse - Bienvenue", 9.5f, 1.30f, .62f, 0},
    {"4", "Barbes - Rochechouart", -17, 1.60f, 0, 3.95f},
};

void HallDress::vaults() {
  const auto has = [&](char c) { return strchr(k.has, c) != nullptr; };
  const std::vector<float> sides = s.form >= 2 ? std::vector<float>{1} : std::vector<float>{1, -1};
  if (k.floor == 'p') {  // before every door along the edge the flags are paler
    const HallSkin t = hallSkin('h', 0x7f7c75);
    laid(w.m, t.k, [&] {
      for (float g : sides)
        if (const GateRow *q = gateRow(stn, (int)g))
          for (auto &e : q->door) Dig(w.k, e.p, e.yaw).deck(-1.2f, 1.2f, .78f, 2.58f, .004f, t.f);
    });
  }
  if (has('K'))
    for (float g : sides) {
      static const unsigned col[] = {0xd8611a, 0x17171a, 0x8f9294};
      for (int i = 0; i < 3; i++) w.bar(along(-half + .3f, half - .3f), V(g, 2.90f + i * .055f) - g * .045f, 0, UP + 2.88f + i * .055f, UP + 2.925f + i * .055f, .024f, S(col[i], M_PLAIN, .5f), true);
    }
  if (has('T')) {
    const HallSkin t = hallSkin(k.tile, k.wall, k.worn);
    for (auto &r : HALL_RIB) {
      if (strcmp(r.line, k.line) || strcmp(r.name, k.name)) continue;
      Dig d = here(r.u);
      static constexpr int N = 20;
      auto X = [&](int i) { return h.C - h.W * .985f * cosf(PI * i / N); };
      auto low = [&](float v) { return r.flat > 0 ? std::min(h.top(v), r.flat) : h.top(v) - r.deep * smooth(2.7f, 3.5f, h.top(v)); };
      laid(d.m, t.k, [&] {
        for (int i = 0; i < N; i++) {
          const float a = X(i), b = X(i + 1), A = low(a), B = low(b), a1 = h.top(a) + .02f, b1 = h.top(b) + .02f;
          if (std::max(a1 - A, b1 - B) < .05f) continue;
          for (float e : {-1.f, 1.f}) d.face({e * r.wide * .5f, A, a}, {e * r.wide * .5f, B, b}, {e * r.wide * .5f, b1, b}, {e * r.wide * .5f, a1, a}, {e, 0, 0}, t.f);
          d.face({-r.wide * .5f, A, a}, {-r.wide * .5f, B, b}, {r.wide * .5f, B, b}, {r.wide * .5f, A, a}, {0, -1, 0}, t.f);
        }
      });
    }
  }
}
