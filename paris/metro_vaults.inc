// ============================================================================
//  THE METRO OF PARIS: PLATFORM HALLS OF LINES 4 AND 11
//     What their halls have that the others lack: coloured panels behind the
//     seats, trays with bare tubes, ribs across the vault, a hall all of
//     copper. Included by metro_looks.inc, whose codes and tools are used here.
// ============================================================================
// A line of joined handwriting, white of nothing round it. S: how high a small letter without a stem is; x, y: where its line begins.
static void write(Paint &p, const char *say, float S, float x, float y) {
  struct Letter {
    char c;
    float next;           // where the following one begins, in heights of a small letter as all of this
    std::vector<vec2> p;  // the pen goes through these; {9, 0}: it is lifted
  };
  static const std::vector<Letter> all{
      {'a', 1.12f, {{0, .02f}, {.2f, .35f}, {.62f, .92f}, {.86f, .92f}, {.5f, 1}, {.16f, .55f}, {.26f, .06f}, {.56f, .14f}, {.86f, .95f}, {.8f, .3f}, {.92f, .02f}, {1.12f, .12f}}},
      {'d', 1.12f, {{0, .02f}, {.2f, .35f}, {.62f, .92f}, {.84f, .9f}, {.5f, 1}, {.16f, .55f}, {.26f, .06f}, {.56f, .14f}, {.95f, 2.2f}, {.8f, .3f}, {.92f, .02f}, {1.12f, .12f}}},
      {'e', .86f, {{0, .12f}, {.42f, .48f}, {.62f, .82f}, {.42f, 1}, {.14f, .6f}, {.24f, .08f}, {.55f, .02f}, {.86f, .12f}}},
      {'f', .7f, {{0, .12f}, {.4f, 1.3f}, {.56f, 2.2f}, {.4f, 2.35f}, {.24f, 1.2f}, {.1f, -1.1f}, {.28f, -1.05f}, {.26f, -.05f}, {.7f, .12f}}},
      {'g', 1.12f, {{0, .02f}, {.2f, .35f}, {.62f, .92f}, {.86f, .92f}, {.5f, 1}, {.16f, .55f}, {.26f, .06f}, {.56f, .14f}, {.88f, .95f}, {.78f, -.4f}, {.45f, -1.15f}, {.18f, -.9f}, {.6f, -.25f}, {1.12f, .12f}}},
      {'h', 1.05f, {{0, .12f}, {.42f, 1.3f}, {.55f, 2.2f}, {.38f, 2.35f}, {.24f, 1.2f}, {.18f, 0}, {9, 0}, {.2f, .35f}, {.5f, .95f}, {.74f, .85f}, {.7f, .25f}, {.82f, .02f}, {1.05f, .12f}}},
      {'i', .62f, {{0, .12f}, {.28f, .95f}, {.24f, .25f}, {.38f, .02f}, {.62f, .12f}, {9, 0}, {.36f, 1.42f}, {.4f, 1.5f}}},
      {'l', .66f, {{0, .12f}, {.42f, 1.3f}, {.55f, 2.2f}, {.38f, 2.35f}, {.24f, 1.2f}, {.24f, .25f}, {.4f, .02f}, {.66f, .12f}}},
      {'m', 1.5f, {{0, .12f}, {.24f, .95f}, {.18f, 0}, {9, 0}, {.2f, .35f}, {.46f, .95f}, {.66f, .85f}, {.58f, 0}, {9, 0}, {.62f, .35f}, {.9f, .95f}, {1.14f, .85f}, {1.1f, .25f}, {1.24f, .02f}, {1.5f, .12f}}},
      {'n', 1.05f, {{0, .12f}, {.24f, .95f}, {.18f, 0}, {9, 0}, {.2f, .35f}, {.5f, .95f}, {.74f, .85f}, {.7f, .25f}, {.82f, .02f}, {1.05f, .12f}}},
      {'o', .96f, {{0, .12f}, {.25f, .7f}, {.45f, 1}, {.14f, .55f}, {.3f, .03f}, {.68f, .35f}, {.62f, .92f}, {.42f, 1}, {.62f, .78f}, {.96f, .86f}}},
      {'p', 1, {{0, .12f}, {.26f, .95f}, {.1f, -1.15f}, {9, 0}, {.18f, .45f}, {.5f, 1}, {.76f, .7f}, {.58f, .08f}, {.22f, .1f}, {.6f, -.02f}, {1, .12f}}},
      {'r', .8f, {{0, .12f}, {.26f, 1.08f}, {.32f, .86f}, {.58f, .88f}, {.48f, .25f}, {.6f, .02f}, {.8f, .12f}}},
      {'s', .8f, {{0, .12f}, {.4f, 1.05f}, {.44f, .82f}, {.6f, .35f}, {.4f, 0}, {.12f, .12f}, {.5f, .02f}, {.8f, .12f}}},
      {'t', .76f, {{0, .12f}, {.36f, 1}, {.48f, 1.75f}, {.3f, .6f}, {.36f, .05f}, {.55f, .03f}, {.76f, .12f}, {9, 0}, {.05f, 1.18f}, {.82f, 1.3f}}},
      {'w', 1.3f, {{0, .12f}, {.2f, .95f}, {.18f, .2f}, {.34f, .02f}, {.58f, .4f}, {.62f, .95f}, {.6f, .2f}, {.76f, .02f}, {1.02f, .45f}, {1, .98f}, {1.12f, .78f}, {1.3f, .86f}}},
      {'y', 1.1f, {{0, .12f}, {.22f, .95f}, {.2f, .25f}, {.4f, .06f}, {.68f, .4f}, {.84f, .95f}, {.74f, -.4f}, {.42f, -1.15f}, {.16f, -.9f}, {.6f, -.25f}, {1.1f, .12f}}},
  };
  for (; *say; say++) {
    const Letter *l = nullptr;
    for (auto &q : all)
      if (q.c == *say) l = &q;
    if (!l) {
      x += S * .55f;
      continue;
    }
    for (size_t a = 0; a < l->p.size();) {
      size_t b = a;
      while (b < l->p.size() && l->p[b].x < 8) b++;
      vec2 last{};
      float was = S * .08f;
      for (size_t j = 0; j <= (b - a - 1) * 8; j++) {
        const size_t i = std::min(a + j / 8, b - 2);
        const float f = j / 8.f - (i - a);
        const vec2 A = l->p[i > a ? i - 1 : a], B = l->p[i], C = l->p[i + 1], D = l->p[std::min(i + 2, b - 1)];
        const vec2 q = (B * 2.f + (C - A) * f + (A * 2.f - B * 5.f + C * 4.f - D) * (f * f) + (B * 3.f - A - C * 3.f + D) * (f * f * f)) * .5f, e{x + (q.x + .30f * q.y) * S, y + q.y * S};
        if (j) {  // down the pen presses, up it hardly touches
          const vec2 d = norm(e - last);
          const float w = S * (.055f + .20f * powf(std::max(0.f, -d.y), 1.2f) + .05f * fabsf(d.x));
          p.line(0x18161a, last.x, last.y, e.x, e.y, (w + was) * .5f), was = w;
        }
        last = e;
      }
      a = b + 1;
    }
    x += S * l->next;
  }
}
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
  add(points, 512, 12, [](Paint &p) {
    for (int i = 0; i < 16; i++) p.disc(0xfff6e0, i * 32 + 16, 6, 5);
  });
  // ---- handwriting, a bust and a printed cloth ----
  for (int i = 0; i < 3; i++) add(script[i], 800, 345, [i](Paint &p) { write(p, i == 0 ? "words fly" : i == 1 ? "all night" : "the poem", i == 0 ? 92 : 95, 26, 116); });
  add(LookArt::bust, 176, 224, [](Paint &p) {  // the back of the niche: an old theatre, painted dark, and four small drawings
    for (int y = 0; y < 56; y++) p.fill(Kit::hex(lerp(vec3{.20f, .06f, .06f}, vec3{.52f, .24f, .17f}, y / 55.f)), 0, y * 4.f, 176, 4.4f);
    for (int k = 0; k < 9; k++) p.poly(k & 1 ? 0x6a2620 : 0x4a1614, {{k * 20.f - 2, 224}, {k * 20.f + 18, 224}, {k * 20.f + 15, 96}, {k * 20.f + 2, 96}});
    for (int k = 0; k < 7; k++) p.disc(0xc9a050, 14 + k * 25.f, 92, 3);
    for (int k = 0; k < 4; k++) {
      const float x = 118 + (k & 1) * 28.f, y = 24 + (k >> 1) * 32.f;
      p.fill(0xe6d8b8, x, y, 23, 27), p.disc(0x6a5844, x + 11, y + 17, 5), p.fill(0x6a5844, x + 4, y + 4, 14, 8);
    }
  });
  add(cloth, 920, 236, [](Paint &p) {  // night blue, and on it loose flowers and sparks in orange and red
    p.all(0x141d3c);
    Rng r(2024);
    for (int k = 0; k < 26; k++) p.poly(k & 1 ? 0x1c2a55 : 0x101730, {{r.r(-40, 900), r.r(-20, 236)}, {r.r(0, 960), r.r(0, 236)}, {r.r(0, 960), r.r(0, 256)}}, .8f);
    static const unsigned c[] = {0xe2702a, 0xc8362c, 0xf0a040, 0x8a2440, 0xf4d8a0};
    for (int k = 0; k < 30; k++) {
      const float x = 14 + k * 30.4f + r.r(-10, 10), y = r.r(16, 220), s = r.r(8, 27);
      const unsigned q = c[r.i(4)];
      if (k % 3) {
        const int n = 5 + r.i(3);
        for (int j = 0; j < n; j++) {
          const float a = TAU * j / n + k, b = .32f;
          p.poly(q, {{x, y}, {x + s * cosf(a - b), y + s * sinf(a - b)}, {x + s * 1.35f * cosf(a), y + s * 1.35f * sinf(a)}, {x + s * cosf(a + b), y + s * sinf(a + b)}});
        }
        p.disc(c[(k + 2) % 5], x, y, s * .26f);
      } else
        for (int j = 0; j < 9; j++) p.disc(q, x + r.r(-22, 22), y + r.r(-26, 26), r.r(1.2f, 3.4f));
    }
  });
  // ---- the hall of copper ----
  add(studs, 1024, 20, [](Paint &p) {  // a strap with one row of rivets, in the colour of what it lies on
    p.all(0xe6e6e6), p.fill(0x6a6a6a, 0, 0, 1024, 1.5f), p.fill(0x7a7a7a, 0, 18.5f, 1024, 1.5f), p.fill(0xffffff, 0, 16.5f, 1024, 2);
    for (int i = 0; i < 64; i++) p.disc(0x707070, i * 16 + 8, 9, 5.2f), p.disc(0xf2f2f2, i * 16 + 8, 10, 4.4f), p.disc(0xffffff, i * 16 + 7, 11.4f, 2);
  });
  add(port, 200, 200, [](Paint &p) {  // the ring of a window: brass, a black seal with its screws, a hinge above; nothing in its middle
    const struct { unsigned c; float r, w; } q[] = {{0x6e522a, 89, 21}, {0xb18f56, 90, 17}, {0xdcc083, 92, 9}, {0xf4e2b4, 94, 3}, {0x15120f, 74, 10}};
    for (auto &a : q) p.ring(a.c, 100, 100, a.r, a.w);
    for (int i = 0; i < 12; i++) p.disc(0x8a6c3a, 100 + 84 * cosf(TAU * (i + .5f) / 12), 100 + 84 * sinf(TAU * (i + .5f) / 12), 4.4f), p.disc(0xf0dcaa, 99 + 84 * cosf(TAU * (i + .5f) / 12), 101 + 84 * sinf(TAU * (i + .5f) / 12), 2);
    p.fill(0xa98650, 80, 183, 40, 13), p.fill(0x5c4526, 80, 183, 40, 2), p.fill(0x5c4526, 93, 183, 1.5f, 13), p.fill(0x5c4526, 106, 183, 1.5f, 13);
  });
  for (int i = 0; i < 6; i++) {  // six little scenes of things people have built: what lies behind, and what stands before it
    add(scene[i], 150, 150, [i](Paint &p) {
      static const unsigned low[] = {0x2c2f36, 0xe0b060, 0x20382c, 0xe8c878, 0xf0c070, 0xd8d2c0}, high[] = {0x6a6f7c, 0x7fa6b8, 0x5f9a6a, 0x3f78c0, 0x8a5a34, 0xf2eee0};
      for (int y = 0; y < 75; y++) {
        const float v = (y + .5f) / 37.5f - 1, w = 74 * sqrtf(std::max(0.f, 1 - v * v));
        p.fill(Kit::hex(lerp(rgb(low[i]), rgb(high[i]), y / 74.f)), 75 - w, y * 2.f, 2 * w, 2.2f);
      }
      if (i == 0) {  // a church window over an aisle
        p.poly(0xf2c860, {{58, 74}, {92, 74}, {92, 108}, {75, 128}, {58, 108}});
        for (int k = 0; k < 9; k++) p.disc(k & 1 ? 0xc8382c : k % 3 ? 0x2f62b8 : 0x3f9a58, 64 + k % 3 * 11.f, 82 + k / 3 * 13.f, 4.6f);
        for (float x : {44.f, 106.f}) p.poly(0xd8b468, {{x - 5, 66}, {x + 5, 66}, {x + 5, 100}, {x, 108}, {x - 5, 100}});
      }
      if (i == 3) p.disc(0xfff2c4, 108, 58, 9), p.disc(0xf4f0e4, 42, 96, 20, 5, .7f), p.disc(0xf4f0e4, 58, 90, 16, 4, .7f);
      if (i == 5) p.poly(0xb4ac98, {{10, 40}, {140, 66}, {140, 40}});
    });
    add(scene[6 + i], 150, 150, [i](Paint &p) {
      auto wheel = [&](float x, float y, float r, unsigned c, float w) {
        p.ring(c, x, y, r, w);
        for (int k = 0; k < 6; k++) p.line(c, x, y, x + r * cosf(k * TAU / 6 + .3f), y + r * sinf(k * TAU / 6 + .3f), w * .6f);
      };
      switch (i) {
        case 0:
          p.poly(0x4c505a, {{8, 40}, {52, 40}, {52, 66}, {60, 80}, {75, 87}, {75, 146}, {30, 130}, {8, 90}}), p.poly(0x5c616c, {{142, 40}, {98, 40}, {98, 66}, {90, 80}, {75, 87}, {75, 100}, {112, 74}, {112, 120}, {142, 90}});
          p.poly(0x8a8f9a, {{52, 6}, {98, 6}, {84, 40}, {66, 40}}), p.fill(0x3a3d46, 8, 28, 40, 12), p.fill(0x3a3d46, 102, 28, 40, 12);
          break;
        case 1:  // a bridge: red arches behind one white one that is still being built
          for (int k = 0; k < 5; k++) p.fill(0x9c2f24, 12 + k * 28.f, 44, 7, 56);
          p.fill(0x9c2f24, 4, 98, 142, 10), p.fill(0x7a2018, 4, 94, 142, 4);
          for (int k = 0; k < 24; k++) {
            const float a = PI * k / 24, b = PI * (k + 1) / 24;
            p.line(0xf6f0e2, 75 - 62 * cosf(a), 30 + 52 * sinf(a), 75 - 62 * cosf(b), 30 + 52 * sinf(b), 6);
          }
          for (int k = 0; k < 8; k++) p.line(0xc88a34, 28 + k * 12.f, 26, 34 + k * 12.f, 30 + 44 * sinf(PI * (k + 1.8f) / 10.6f), 2), p.line(0xc88a34, 40 + k * 12.f, 26, 34 + k * 12.f, 30 + 44 * sinf(PI * (k + 1.8f) / 10.6f), 2);
          p.poly(0x2c4038, {{10, 26}, {140, 26}, {120, 12}, {30, 12}});
          break;
        case 2:  // a vessel for steel, tipped over between two posts
          p.fill(0x23262a, 26, 14, 9, 62), p.fill(0x23262a, 115, 14, 9, 62), p.poly(0x3c4046, {{46, 44}, {70, 26}, {104, 38}, {112, 72}, {92, 104}, {72, 122}, {52, 114}, {56, 90}, {40, 70}});
          for (int k = 0; k < 9; k++) p.disc(0x8a9098, 56 + k * 5.6f, 46 + k * 6.2f, 1.7f), p.disc(0x8a9098, 74 + k * 4.f, 34 + k * 5.f, 1.7f);
          p.disc(0xffc060, 62, 118, 11, 5), p.disc(0xfff0b0, 62, 118, 6, 3), p.line(0xffa040, 56, 116, 40, 60, 3);
          break;
        case 3:  // a balloon with a long red spar
          p.disc(0xb9b2a2, 75, 100, 38, 17), p.disc(0xe6dfcc, 73, 104, 34, 11), p.line(0xc0342a, 24, 74, 126, 74, 3);
          for (int k = 0; k < 9; k++) p.line(0x4a3a2a, 41 + k * 8.5f, 90, 66 + k * 2.3f, 52, .8f);
          p.fill(0x5a3a22, 65, 44, 21, 9), p.disc(0x2a1c14, 71, 56, 3), p.disc(0x2a1c14, 80, 56, 3), p.poly(0xc0342a, {{122, 66}, {138, 62}, {138, 86}, {122, 82}});
          break;
        case 4:  // a dome and wings of glass round a yard, over dark roofs
          p.fill(0xb98a4c, 14, 52, 122, 24), p.poly(0x7f96a0, {{14, 76}, {136, 76}, {126, 90}, {24, 90}}), p.fill(0xcfa060, 58, 52, 34, 40), p.disc(0x54707c, 75, 92, 17), p.fill(0xe8d090, 73, 106, 4, 16), p.fill(0x3a2a1c, 69, 52, 12, 24);
          for (int k = 0; k < 13; k++) p.fill(0x50646c, 20 + k * 9.f, 77, 1.4f, 11), p.fill(0x6a4a28, 20 + k * 9.f, 56, 4, 12);
          p.poly(0x2a2422, {{4, 8}, {146, 8}, {146, 34}, {120, 52}, {96, 36}, {70, 50}, {44, 34}, {22, 50}, {4, 38}});
          break;
        case 5:  // wheels in a tall frame
          p.line(0x6a6e74, 40, 22, 75, 132, 7), p.line(0x6a6e74, 110, 22, 75, 132, 7), p.line(0x6a6e74, 52, 60, 98, 60, 5), p.line(0x6a6e74, 61, 92, 89, 92, 4);
          wheel(56, 46, 24, 0x3c4046, 5), wheel(98, 44, 17, 0xa07838, 4), wheel(75, 94, 13, 0x54585e, 4), p.fill(0x2c2e32, 20, 14, 110, 9);
          break;
      }
    });
  }
  add(gear[0], 256, 134, [](Paint &p) {  // the lower half of a wheel with teeth; its hub lies in the middle of the upper edge
    for (int k = 0; k < 40; k++) {
      const float a = TAU * k / 40, b = .055f;
      auto P = [&](float t, float r) { return vec2{128 + r * cosf(t), 132 + r * sinf(t)}; };
      p.poly(0x2a2018, {P(a - b, 112), P(a + b, 112), P(a + b * .62f, 127), P(a - b * .62f, 127)});
    }
    p.ring(0x7a4e28, 128, 132, 102, 26), p.ring(0xc08a4c, 128, 132, 104, 18), p.ring(0xe0b070, 128, 132, 110, 3);
    for (int k = 0; k < 8; k++) p.line(0x6a4424, 128, 132, 128 + 92 * cosf(k * TAU / 8 + .39f), 132 + 92 * sinf(k * TAU / 8 + .39f), 15);
    p.disc(0x8a5a2e, 128, 132, 34), p.disc(0x2a2018, 128, 132, 12);
  });
  add(gear[1], 256, 134, [](Paint &p) {  // a smooth one with wide openings and a fine edge of gold
    p.ring(0x74777a, 128, 132, 106, 32), p.ring(0x9a9da0, 128, 132, 108, 22), p.ring(0xdcae5a, 128, 132, 124, 4);
    for (int k = 0; k < 6; k++) p.line(0x85888b, 128, 132, 128 + 94 * cosf(k * TAU / 6 + .52f), 132 + 94 * sinf(k * TAU / 6 + .52f), 24);
    p.disc(0x85888b, 128, 132, 44), p.disc(0xdcae5a, 128, 132, 16), p.disc(0x2a2018, 128, 132, 8);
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
    {"4", "Gare de l'Est", -7.7f, .40f, 0, 3.74f},
    {"4", "Gare de l'Est", 7.7f, .40f, 0, 3.74f},
    {"11", "Chatelet", -13, 1.10f, .60f, 0},
    {"11", "Republique", 29, 1.50f, 0, 3.75f},
    {"11", "Jourdain", 26, 1.30f, 0, 3.80f},
};

// ---- the hall that is a ship of copper: straps with rivets on its sheets, round windows with a small scene behind each, a light along the foot of the walls, and wheels that hang out of a slit in its crown ----
void HallDress::porthole(float u, float g, int nth) const {
  static constexpr float Y = 1.52f, R = .40f, OUT = .13f;  // its middle, its outer edge, how far its ring stands before the sheets
  static constexpr int N = 14;
  Dig d = here(u);
  const float v = V(g, Y) - g * .02f, f = v - g * OUT;
  const Finish brass = S(0xa07c44, M_METAL, .35f, 0, .5f), dark = S(0x1c140e, M_PLAIN, .6f);
  for (int i = 0; i < N; i++) {
    const float a = TAU * i / N, b = TAU * (i + 1) / N;
    const vec3 A{cosf(a), sinf(a), 0}, B{cosf(b), sinf(b), 0}, m{0, Y, 0}, z0{0, 0, v + g * .03f}, z1{0, 0, f};
    if (A.y + B.y < 1.2f) d.face(m + A * (R - .01f) + z0, m + B * (R - .01f) + z0, m + B * (R - .01f) + z1, m + A * (R - .01f) + z1, A + B, brass);  // nobody looks down on it
    d.face(m + A * (R * .72f) + z0, m + B * (R * .72f) + z0, m + B * (R * .72f) + z1, m + A * (R * .72f) + z1, (A + B) * -1.f, dark);
  }
  const vec3 to{0, 0, -g};
  auto disc = [&](float z, float r, vec4 uv, float em) { d.m.st = print(em), pane(d.m, {g * r, Y - r, z}, {-g * r, Y - r, z}, {-g * r, Y + r, z}, {g * r, Y + r, z}, to, uv); };
  const int i = (nth * 5 + (g < 0)) % 6;
  disc(v, .30f, LookArt::scene[i], .42f), disc(lerp(v, f, .55f), .29f, LookArt::scene[6 + i], .10f), disc(f, R, LookArt::port, .05f);
  d.sign({0, Y - R - .10f, V(g, Y - R - .1f) - g * .025f}, .16f, .07f, to, LookArt::tray, .02f);
}
void HallDress::copper() const {
  const Finish strap = S(0xcf8a60, M_SIGN, .5f, .02f), seam = S(0x4a2416, M_METAL, .5f, 0, .3f);
  MB &m = w.m;
  const vec4 st = LookArt::studs;
  auto bit = [&](int n) { return vec4{st.x, st.y, lerp(st.x, st.z, std::min(1.f, n / 64.f)), st.w}; };  // so many rivets
  for (float g : {1.f, -1.f}) {
    const HallWall &f = w.face[g < 0];
    std::vector<vec2> q = f.corner;
    q.push_back({h.C, h.CROWN - .004f});
    auto in = [&](size_t j, float o) { return norm(vec2{-(q[j].x - h.C) / (h.W * h.W), -(q[j].y - h.SP) / (h.RISE * h.RISE)}) * o + q[j]; };
    const int n = (int)roundf(2 * half / 2.55f);
    for (int i = 0; i <= n; i++) {  // round the vault
      const float u = lerp(-half + .36f, half - .36f, (float)i / n);
      bool shut = false;
      for (auto &d : hallDoors(stn)) shut |= d.kind == (g > 0 ? HallDoor::RIGHT : HallDoor::LEFT) && u > d.u0 - .2f && u < d.u1 + .2f;
      if (shut) continue;
      const WayCut a = f.at(u - .075f), b = f.at(u + .075f);
      m.st = strap;
      for (size_t j = 0; j + 1 < q.size(); j++) {
        const vec2 p0 = in(j, .014f), p1 = in(j + 1, .014f);
        const vec2 d_ = p1 - p0;
        pane(m, w.at(a, p0.x, UP + p0.y), w.at(a, p1.x, UP + p1.y), w.at(b, p1.x, UP + p1.y), w.at(b, p0.x, UP + p0.y), a.r * -d_.y * (float)(g > 0 ? 1 : -1) + vec3{0, -fabsf(d_.x), 0}, bit(std::max(1, (int)roundf(len(d_) / .115f))));
      }
    }
    for (float y : {.52f, 2.55f, 4.15f}) {  // and along it: in the middle of a sheet, where that is flat
      size_t j = 0;
      while (j + 2 < q.size() && (q[j].y + q[j + 1].y) * .5f < y) j++;
      const vec2 p = (in(j, .012f) + in(j + 1, .012f)) * .5f, t = norm(q[j + 1] - q[j]) * .075f;
      for (size_t i = 0; i + 1 < f.cut.size(); i++) {
        const float L = f.u[i + 1] - f.u[i];
        const int k_ = std::max(1, (int)ceilf(L / 7.3f));
        for (int e = 0; e < k_; e++) {
          const WayCut a = f.at(lerp(f.u[i], f.u[i + 1], (float)e / k_) + .0001f), b = f.at(lerp(f.u[i], f.u[i + 1], (e + 1.f) / k_) - .0001f);
          m.st = strap;
          pane(m, w.at(a, p.x - t.x, UP + p.y - t.y), w.at(b, p.x - t.x, UP + p.y - t.y), w.at(b, p.x + t.x, UP + p.y + t.y), w.at(a, p.x + t.x, UP + p.y + t.y), a.r * (-g * t.y) + vec3{0, -fabsf(t.x), 0}, bit((int)roundf(L / k_ / .115f)));
        }
      }
    }
    const float v = V(g, .10f) - g * .07f;  // the light at its foot
    w.sweep(along(-half + .4f, half - .4f), {{v, UP + .03f, 0}, {v, UP + .12f, 0}, {v + g * .07f, UP + .14f, 0}}, {v - g * 5, UP + 3, 0}, false, S(0xffa860, M_GLOW, .4f, .20f));
  }
  // the slit along the crown
  const float y0 = h.CROWN - .34f;
  for (float g : {1.f, -1.f}) w.bar(along(-half + .27f, half - .27f), g * .50f, 0, UP + y0, UP + h.CROWN + .02f, .09f, S(0x8a4a2e, M_METAL, .35f, 0, .5f), true);
  w.sheet(along(-half + .27f, half - .27f), {-.42f, UP + h.CROWN - .12f, 0}, {.42f, UP + h.CROWN - .12f, 0}, false, S(0xffc88a, M_GLOW, .4f, .16f));
  const int n = (int)roundf(2 * half / 4.4f);
  for (int i = 0; i < n; i++) {  // two and two: one with teeth, and beside it a smooth one that reaches lower
    Dig d = here(-half + (i + .5f) * 2 * half / n);
    const bool even = i & 1;
    const float R = even ? 1.30f : 1.02f, c = h.CROWN - .10f, z = even ? .13f : -.12f;
    for (float e : {-1.f, 1.f}) d.m.st = print(.03f, .8f), pane(d.m, {-R, c - R, z + e * .05f}, {R, c - R, z + e * .05f}, {R, c, z + e * .05f}, {-R, c, z + e * .05f}, {0, 0, e}, LookArt::gear[even]);
    for (int j = 0; j < 10; j++) {
      const float a = PI + PI * j / 10, b = PI + PI * (j + 1) / 10, r = R * .985f;
      d.face({r * cosf(a), c + r * sinf(a), z - .05f}, {r * cosf(b), c + r * sinf(b), z - .05f}, {r * cosf(b), c + r * sinf(b), z + .05f}, {r * cosf(a), c + r * sinf(a), z + .05f}, {cosf((a + b) * .5f), sinf((a + b) * .5f), 0}, even ? S(0xb08a48, M_METAL, .4f, 0, .5f) : S(0x3a2a1c, M_METAL, .5f, 0, .3f));
    }
  }
}

// ---- W and the vault D: a wall between the two tracks, with openings through which one sees the other platform ----
struct HallMid {
  const char *line, *name;
  int bays, n;                          // so many equal stretches, and openings in each of them
  float at[2], hw, sill, top, round;    // where they lie, half their width, from where to where, how round their upper corners are: as much as hw makes an arch of it
  bool ads;                             // posters where the stretches meet
};
static const HallMid HALL_MID[] = {
    {"4", "Les Halles", 13, 1, {0, 0}, 2.60f, -.62f, 2.62f, .55f, false},
    {"11", "Telegraphe", 11, 2, {-.95f, .95f}, .62f, -.62f, 1.78f, .62f, true},
};
void HallDress::divide(bool fine) {
  static constexpr float T = .09f;  // half as thick as that: trains pass close by on either side
  const HallMid *q = nullptr;
  for (auto &r : HALL_MID)
    if (!strcmp(r.line, k.line) && !strcmp(r.name, k.name)) q = &r;
  if (!q) return;
  const float roof = h.split ? 2 * h.SP : h.CROWN, foot = RAIL_BED - RAIL_UP, step = 2 * half / q->bays, a = -step * .5f, b = step * .5f;
  const HallSkin t = h.split ? hallSkin(k.tile, k.wall, k.worn) : HallSkin{S(0xe6e4dc, M_PLAIN, .32f), {1, 1}};
  std::vector<vec2> o;  // the upper outline of an opening, from its left side to the right one
  for (int e = 0, N = fine ? 4 : 1; e < 2; e++)
    for (int i = 0; i <= N; i++) {
      const float w_ = PI * .5f * (e + (float)i / N), x = (e ? 1 : -1) * (q->hw - q->round) - q->round * cosf(w_);
      if (o.empty() || x > o.back().x + .001f) o.push_back({x, q->top - q->round + q->round * sinf(w_)});
    }
  for (int j = 0; j < q->bays; j++) {
    Dig d = here(-half + (j + .5f) * step);
    laid(d.m, t.k, [&] {
      for (float g : {-1.f, 1.f}) {
        const float z = g * T;
        d.along(a, b, z, foot, q->sill, g, t.f), d.along(a, b, z, q->top - .006f, roof, g, t.f);
        float x = a;
        for (int i = 0; i < q->n; i++) {
          d.along(x, q->at[i] - q->hw, z, q->sill, q->top, g, t.f), x = q->at[i] + q->hw;
          for (size_t p = 0; p + 1 < o.size(); p++)
            if (o[p].y < q->top - .01f || o[p + 1].y < q->top - .01f) d.face({q->at[i] + o[p].x, o[p].y, z}, {q->at[i] + o[p + 1].x, o[p + 1].y, z}, {q->at[i] + o[p + 1].x, q->top, z}, {q->at[i] + o[p].x, q->top, z}, {0, 0, g}, t.f);
        }
        d.along(x, b, z, q->sill, q->top, g, t.f);
      }
      if (!fine) return;
      for (int i = 0; i < q->n; i++) {  // the returns
        const float c = q->at[i];
        for (size_t p = 0; p + 1 < o.size(); p++) d.face({c + o[p].x, o[p].y, -T}, {c + o[p + 1].x, o[p + 1].y, -T}, {c + o[p + 1].x, o[p + 1].y, T}, {c + o[p].x, o[p].y, T}, {-(o[p].x + o[p + 1].x), -1, 0}, t.f);
        for (float e : {-1.f, 1.f}) d.across(-T, T, c + e * q->hw, q->sill, q->top - q->round, -e, t.f);
        d.deck(c - q->hw, c + q->hw, -T, T, q->sill, t.f);
      }
    });
    if (!fine) continue;
    if (!h.split)
      for (float g : {-1.f, 1.f}) d.along(-q->hw, q->hw, g * (T + .004f), -.98f, -.80f, g, S(0x17181a, M_PLAIN, .6f));  // a slit for the air
    d.hard({a, foot - .3f, -T}, {b, q->sill, T}, SF_BRICK), d.hard({a, q->top, -T}, {b, roof, T}, SF_BRICK);
    float x = a;
    for (int i = 0; i <= q->n; i++) {
      const float to = i < q->n ? q->at[i] - q->hw : b;
      d.hard({x, q->sill, -T}, {to, q->top, T}, SF_BRICK), x = i < q->n ? q->at[i] + q->hw : b;
    }
  }
  if (!fine) return;
  for (int j = 1; j < q->bays && q->ads; j++) {
    Dig d = here(-half + j * step);
    static constexpr float X = 1.42f, y0 = -.02f, y1 = 2.11f, r = .055f;
    for (float g : {-1.f, 1.f}) {
      const float z = g * (T + .004f);
      std::vector<Knot> e;
      for (vec2 c : {vec2{1, -1}, vec2{1, 1}, vec2{-1, 1}, vec2{-1, -1}}) e.push_back({{c.x * (X + r), c.y > 0 ? y1 + r : y0 - r, z}, {c.x, c.y, 0}, {0, 0, g}});
      bead(d.m, e, r, S(k.rim, M_PLAIN, .2f)), d.sign({0, (y0 + y1) * .5f, z + g * .006f}, 2 * X, y1 - y0, {0, 0, g}, Posters::wideAt(stn, 40 + j * 2 + (g > 0)), .15f);
    }
  }
  if (h.split)  // what a driver would see over the two vaults out of the tunnel
    for (float e : {-1.f, 1.f}) w.curtain(w.cut(part(e * (half - .02f))), 0, -2.6f, 2.6f, {0}, [&](float, float v) { return vec2{UP + h.top(v) - .02f, std::max(UP + h.top(v) - .02f, w.tube.crown + .1f)}; }, e, tiles(TI_BORE, BORE_COL, .92f));
  else  // a white beam along the heads of the doors
    for (float g : {-1.f, 1.f}) w.bar(along(-half + .3f, half - .3f), g * (E + .52f), 0, UP + 3.22f, UP + 3.60f, .20f, S(0xe9e7e0, M_PLAIN, .35f), true);
}

// ---- h: the bust of a speaker of 1792 behind glass, in a niche lit from above ----
void HallDress::bust(Dig &d, float g) const {
  const float b = V(g, .5f) - g * .04f, f = b - g * .46f, X = .98f;
  const Finish frame = S(0xa9adb0, M_METAL, .35f, 0, .7f), step = S(0x19191b, M_PLAIN, .3f), stone = S(0x8b8f92, M_METAL, .5f, 0, .25f), shirt = S(0xa9adb0, M_METAL, .45f, 0, .25f);
  d.m.st = print(.20f);
  pane(d.m, {g * X, .34f, b}, {-g * X, .34f, b}, {-g * X, 2.42f, b}, {g * X, 2.42f, b}, {0, 0, -g}, LookArt::bust);
  d.block({-X - .10f, 0, f}, {X + .10f, .34f, b}, step, 4);
  for (float e : {-X - .05f, X + .05f}) d.block({e - .05f, .34f, f}, {e + .05f, 2.46f, b}, frame, 4 | 8);
  d.block({-X - .10f, 2.42f, f}, {X + .10f, 2.72f, b}, frame);
  for (int i = 0; i < 9; i++) d.along(-.80f + i * .19f, -.68f + i * .19f, f - g * .003f, 2.52f, 2.62f, -g, step);  // slits for the air
  d.block({-.55f, .34f, f + g * .10f}, {.05f, 1.02f, b - g * .06f}, S(0x9a3526, M_PLAIN, .4f), 4);
  const vec3 c{-.25f, 1.02f, f + g * .23f};
  auto P = [&](float x, float y, float z) { return c + vec3{x, y, -g * z}; };
  static const float R[][4] = {{0, .11f, .08f, 0}, {.05f, .20f, .11f, 0}, {.15f, .245f, .125f, 0}, {.22f, .15f, .10f, .01f}, {.27f, .085f, .085f, .02f}, {.33f, .075f, .08f, .03f}};
  Ring q[6];
  for (int i = 0; i < 6; i++) q[i] = {P(0, R[i][0], R[i][3]), vec3{R[i][1], 0, 0}, vec3{0, 0, R[i][2]}, stone.col, M_METAL, .5f};
  d.m.st = stone, d.m.loft(q, 6, 9);
  orb(d.m, P(0, .43f, .035f), {.095f, .125f, .105f}, 8, 3), orb(d.m, P(0, .47f, -.02f), {.125f, .115f, .12f}, 8, 3);
  for (float e : {-1.f, 1.f}) orb(d.m, P(e * .115f, .41f, -.02f), {.04f, .055f, .05f}, 5, 2);
  d.m.st = shirt, orb(d.m, P(0, .27f, .075f), {.075f, .06f, .05f}, 6, 2);
  Kit::strut(d.m, P(-.04f, .25f, .11f), P(-.06f, .12f, .135f), .05f, .02f), Kit::strut(d.m, P(.04f, .25f, .11f), P(.05f, .10f, .135f), .05f, .02f);
  d.g.st = S(0xcfe4e0, M_PANE, .08f, 0, .04f), d.g.quad({-X, .34f, f + g * .02f}, {X, .34f, f + g * .02f}, {X, 2.42f, f + g * .02f}, {-X, 2.42f, f + g * .02f});
  d.m.st = S(0xffe6b8, M_GLOW, .4f, .22f), d.m.quad({-.7f, 2.41f, f + g * .10f}, {.7f, 2.41f, f + g * .10f}, {.7f, 2.41f, f + g * .16f}, {-.7f, 2.41f, f + g * .16f});
  d.hard({-X - .1f, 0, f}, {X + .1f, 2.72f, V(g, 1)}, SF_METAL);
}

// ---- G: beside every row of seats two pale frames that rise from the floor along the wall and bend out over the platform ----
void HallDress::frames(float g) const {
  const Finish f = S(0xe6dfcc, M_PLAIN, .3f);
  for (auto &q : set.side[g < 0]) {
    if (!strchr("AVN", q.what)) continue;
    const float X = q.len * .5f - .12f;
    for (float e : {-X, X}) {
      Dig d = here(q.u + e);
      const vec3 p[] = {{0, 0, V(g, 0) - g * .14f}, {0, 2.30f, V(g, 2.3f) - g * .26f}, {0, 2.86f, V(g, 2.3f) - g * .62f}, {0, 3.0f, g * (E + 1.0f)}};
      d.m.st = f;
      for (int i = 0; i < 3; i++) Kit::strut(d.m, p[i], p[i + 1], .10f, .14f, i == 2);
      d.hard({-.05f, 0, V(g, 0) - g * .30f}, {.05f, 2.2f, V(g, 0)}, SF_METAL, true);
    }
  }
}

void HallDress::vaults() {
  const auto has = [&](char c) { return strchr(k.has, c) != nullptr; };
  const std::vector<float> sides = s.form >= 2 ? std::vector<float>{1} : std::vector<float>{1, -1};
  if (k.vault == 'C') copper();
  if (k.floor == 'p') {  // before every door along the edge the flags are paler
    const HallSkin t = hallSkin('h', 0x7f7c75);
    laid(w.m, t.k, [&] {
      for (float g : sides)
        if (const GateRow *q = gateRow(stn, (int)g))
          for (auto &e : q->door) Dig(w.k, e.p, e.yaw).deck(-1.2f, 1.2f, .78f, 2.58f, .004f, t.f);
    });
  }
  if (has('P'))
    for (float g : sides) glow(7.2f, {{g * E - g * .012f, -.22f}, {g * E - g * .012f, -.13f}}, LookArt::points, .45f);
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
