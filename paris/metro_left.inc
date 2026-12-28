// ============================================================================
//  THE METRO OF PARIS: PLATFORM HALLS OF LINES 8 AND 10
//     What their halls have that the others lack: names in glazed tiles of two
//     kinds, frames of honey clay, benches in pieces, steel roofs with posters
//     that lean out, walls with niches between two half halls, a vault with
//     birds of mosaic. Included by metro_looks.inc after
//     metro_nine.inc, whose clay frames, letters and sheets are used here.
// ============================================================================
// ---- the names ----
bool LookArt::named(Paint &p, const HallLook &k, const char *say) {
  if (strcmp(k.line, "8") && strcmp(k.line, "10")) return false;
  const float w = p.w, h = p.h;
  std::string a = k.text ? k.text : say, b;
  bool half = false;
  const bool under = a[0] == '<', apart = a[0] == '_', slim = a[0] == '^';
  if (under || apart) a = a.substr(1);
  if (const size_t i = a.find('|'); i != a.npos) b = a.substr(i + 1), a = a.substr(0, i);
  if (!b.empty() && b[0] == '|') half = true, b = b.substr(1);
  if (k.plate == 't') {  // white letters on navy tiles, each of them baked a little lighter or darker, in a moulding with a string of pearls
    const float e = w * .075f / k.pw, W = w - 2 * e, H = h - 2 * e, c = W / 17, r = H / k.courses;
    const bool square = k.courses < 6;
    const vec3 navy = rgb(k.beam ? k.beam : 0x1a2870);
    Rng rnd((int)(strlen(say) * 131 + say[1]));
    p.all(0xe9e2cf), p.frame(0xb2a98f, 1, 2), p.frame(0xfaf5e6, e * .42f, e * .22f), p.frame(0x9d957d, e - 1, 2);
    for (float x = e * .5f; x < w; x += e * .62f)
      for (float y : {e * .74f, h - e * .74f}) p.disc(0xfffbf0, x, y, e * .17f);
    for (float y = e; y < h - e * .5f; y += e * .62f)
      for (float x : {e * .74f, w - e * .74f}) p.disc(0xfffbf0, x, y, e * .17f);
    p.fill(0x0a1026, e, e, W, H);
    for (int j = 0; j < k.courses; j++)
      for (int i = 0; i < 17 + (square ? 0 : j & 1); i++) {  // the small ones lie in bond
        const float x0 = std::max(e, e + (i - (square || !(j & 1) ? 0 : .5f)) * c), x1 = std::min(w - e, e + (i + (square || !(j & 1) ? 1 : .5f)) * c), y = e + j * r;
        p.fill(Kit::hex(navy * rnd.r(.86f, 1.16f)), x0 + .7f, y + .7f, x1 - x0 - 1.4f, r - 1.4f);
      }
    if (square) CGContextSaveGState(p.g), p.frame(0xe9e2cf, e + r * .16f, 2.2f), CGContextRestoreGState(p.g);
    const unsigned ink = 0xf0ead9;
    const float x0 = e + c * (square ? .8f : .6f), x1 = w - x0;
    const char *font = slim || (int)a.size() > 15 ? F_COND : F_HELV;
    if (slim) a = a.substr(1);
    if (apart) {  // wide letters with air between them
      std::vector<std::string> l;
      for (size_t i = 0; i < a.size(); i++)
        if (i && (a[i] & 0xc0) == 0x80) l.back() += a[i];
        else l.push_back(std::string(1, a[i]));
      const float s = H * .92f;
      float all = 0;
      for (auto &q : l) all += printed(q.c_str(), font, s);
      const float f = std::min(1.f, (x1 - x0) * .86f / all), gap = l.size() > 1 ? (x1 - x0 - all * f) / (l.size() - 1) : 0;
      float x = x0;
      for (auto &q : l) p.text(q.c_str(), font, s * f, x, h * .5f, ink, 1e9f, -1), x += printed(q.c_str(), font, s * f) + gap;
    } else if (b.empty()) {
      clayLetters(p, a, font, H * (slim ? .98f : .90f), x0, x1, h * .5f, ink);
    } else {  // a small line and a large one
      const std::string &big = under ? b : a, &small = under ? a : b;
      clayLetters(p, big, big.size() > 12 ? F_COND : F_HELV, H * .56f, x0, x1, e + H * (under ? .32f : .70f), ink), clayLetters(p, small, F_HELV, H * .30f, x0, x1, e + H * (under ? .77f : .24f), ink);
    }
    if (!square)  // the joints go through the letters too
      for (int j = 1; j < k.courses; j++) p.fill(0x0a1026, e, e + j * r - .6f, W, 1.2f, .45f);
    else
      for (int i = 1; i < 17; i++) p.fill(0x0a1026, e + i * c - .7f, e, 1.4f, H, .45f);
    return true;
  }
  if (k.plate == 'd') {  // as on line 9: every letter stands a little higher or lower than the last one, cut like those over a cinema
    float s = h * .74f, all = 0, x = 0;
    for (char c : a) all += printed(std::string(1, c).c_str(), F_COND, s);
    const float fit = std::min(1.f, w * .84f / all);
    s *= fit, all *= fit;
    p.all(0x0c0c0e);
    static const float up[] = {.02f, -.05f, .06f, -.02f, .05f, 0, -.05f, .05f, -.03f, .06f, -.05f, .03f, -.02f, .05f};
    const float gap = (w * .93f - all) / std::max<size_t>(1, a.size() - 1);
    x = w * .035f;
    for (size_t i = 0; i < a.size(); i++) {
      const std::string c(1, a[i]);
      p.text(c.c_str(), F_COND, s, x, h * (.5f + up[i % 14]), 0xf4f2ea, 1e9f, -1), x += printed(c.c_str(), F_COND, s) + gap;
    }
    return true;
  }
  if (k.plate == 'p') {  // three words on a strip of white enamel, the small one raised
    p.all(0xf1f0ea), p.frame(0xb9b9b2, .8f, 1.6f);
    const char *const say_[] = {"Cluny", "LA", "Sorbonne"};
    const float s[] = {h * .74f, h * .34f, h * .74f}, y[] = {.50f, .70f, .50f};
    float all = 0, x;
    for (int i = 0; i < 3; i++) all += printed(say_[i], F_MARK, s[i]);
    const float f = std::min(1.f, w * .84f / all), gap = w * .035f;
    x = (w - all * f - 2 * gap) * .5f;
    for (int i = 0; i < 3; i++) p.text(say_[i], F_MARK, s[i] * f, x, h * y[i], 0x7a2a30, 1e9f, -1), x += printed(say_[i], F_MARK, s[i] * f) + gap;
    return true;
  }
  if (k.plate != 'e' || (b.empty() && !k.wing)) return false;
  p.all(k.wing && k.vault == 'I' ? k.wing : 0x141f66);
  if (b.empty()) return p.text(a.c_str(), F_HELV, h * .66f, w * .5f, h * .5f, 0xefece4, w * .92f), true;
  p.text(a.c_str(), F_HELV, h * (half ? .50f : .42f), w * .5f, h * (half ? .67f : .73f), 0xefece4, w * .92f), p.text(b.c_str(), F_HELV, h * (half ? .27f : .42f), w * .5f, h * (half ? .22f : .27f), 0xefece4, w * .90f);
  return true;
}

// ---- pictures ----
void LookArt::left(const std::function<void(vec4 &, int, int, const std::function<void(Paint &)> &)> &add) {
  add(oval, 200, 150, [](Paint &p) {  // what is told of the frames of 1913
    p.disc(0x3c2350, 100, 75, 99, 74), p.disc(0x5d3a7a, 100, 75, 95, 70), p.fill(0xa8803a, 62, 86, 76, 34), p.fill(0xe8dcc0, 67, 91, 66, 24), p.disc(0xc9a050, 100, 122, 7);
    p.text("THE GOLDEN FRAMES", F_HELV, 13, 100, 72, 0xf4ecd8, 160);
    for (int i = 0; i < 4; i++) p.fill(0xd6c8e4, 44 + i * 5.f, 56 - i * 9.f, 112 - i * 10.f, 3.4f);
  });
  add(slatted, 168, 300, [](Paint &p) {  // two leaves with slats, their heads cut round
    auto top = [](float x) { return 232 + 62 * sqrtf(std::max(0.f, 1 - (x - 84) * (x - 84) / (84.f * 84))); };
    for (int x = 0; x < 168; x++) p.fill(0x8f918f, x, 0, 1.2f, top(x + .5f)), p.fill(0xf0efe9, x, 0, 1.2f, x > 4 && x < 163 ? top(x + .5f) - 5 : 0);
    p.fill(0x1a1a1b, 0, 0, 168, 9), p.fill(0x8f918f, 83, 0, 2.4f, 290);
    for (float x : {18.f, 98.f})
      for (float y0 : {30.f, 128.f}) {
        p.fill(0xbdbcb4, x, y0, 52, 78);
        for (float y = y0 + 3; y < y0 + 74; y += 6) p.fill(0x6c6c66, x + 2, y, 48, 2.6f);
      }
    p.fill(0x3a3c3d, 74, 112, 5, 18), p.fill(0x3a3c3d, 90, 112, 5, 18);
  });
  for (int i = 0; i < 2; i++)
    add(wheels[i], 1024, 146, [i](Paint &p) {  // fourteen panels about cars, on a foot of drilled steel: no make, only years and shapes
      static const char *const year[2][7] = {{"1919", "1922", "1928", "1934", "1939", "1948", "1955"}, {"1978", "1982", "1989", "1993", "1998", "2006", "2014"}};
      static const unsigned field[] = {0xf2f0ea, 0xe8782a, 0x2f6fb0, 0xf2f0ea, 0x8d9396, 0xf2f0ea, 0x2f6fb0};
      p.all(0xf2f0ea), p.fill(0x7f8487, 0, 0, 1024, 26);
      for (int x = 0; x < 128; x++) p.disc(0x4a4e51, 4 + x * 8.f, 9 + (x & 1) * 8.f, 2);
      for (int j = 0; j < 14; j++) {
        const float x = j * 73.14f;
        const unsigned c = field[(j * 3 + i) % 7];
        p.fill(c, x + 1.5f, 28, 70, 116);
        if (j & 1) {  // a large number, and three lines about it
          p.text(year[i][j / 2], F_COND, 29, x + 36, 100, c == 0xf2f0ea ? 0xe8782a : 0xffffff, 64);
          for (int k = 0; k < 4; k++) p.fill(c == 0xf2f0ea ? 0x9a9c9c : 0xe9e8e2, x + 8, 70 - k * 7.f, 50 - (k == 3 ? 20 : 0), 2.4f);
        } else {  // an old photograph: a car from the side, or a wheel, or the two lamps
          p.fill(0xdad9d4, x + 6, 48, 61, 74), p.fill(0x6b6c6c, x + 6, 48, 61, 20);
          const int what = (j / 2 + i) % 3;
          if (what == 0) {
            const float r = i ? 0 : 5;
            p.poly(0x2a2b2c, {{x + 9, 68}, {x + 9, 82 + r}, {x + 22, 85 + r}, {x + 30, 100 + r}, {x + 50, 100 + r}, {x + 56, 85 + r}, {x + 65, 82}, {x + 65, 68}});
            p.poly(0xb9bcbd, {{x + 26, 87 + r}, {x + 32, 97 + r}, {x + 39, 97 + r}, {x + 39, 87 + r}}), p.poly(0xb9bcbd, {{x + 41, 87 + r}, {x + 41, 97 + r}, {x + 48, 97 + r}, {x + 53, 87 + r}});
            for (float w : {20.f, 54.f}) p.disc(0x111213, x + w, 68, 8), p.disc(0x9a9c9c, x + w, 68, 3.6f);
          } else if (what == 1) {
            p.disc(0x1c1d1e, x + 36, 85, 31), p.disc(0xc9cbcb, x + 36, 85, 21), p.disc(0x55585a, x + 36, 85, 6);
            for (int k = 0; k < 10; k++) p.line(0x55585a, x + 36, 85, x + 36 + 20 * cosf(TAU * k / 10), 85 + 20 * sinf(TAU * k / 10), 2);
          } else
            for (float w : {21.f, 51.f}) p.disc(0x3a3c3d, x + w, 86, 13), p.disc(0xf4f4ee, x + w, 86, 10), p.disc(0xb9bcbd, x + w - 2, 88, 4);
        }
      }
      p.fill(0x2f6fb0, 0, 133, 1024, 2.4f);  // a line like that of a metro map joins them
      for (int j = 0; j < 14; j++) p.disc(0xffffff, j * 73.14f + 36, 134, 4.4f), p.ring(0x2f6fb0, j * 73.14f + 36, 134, 4.4f, 2);
    });
  add(mesh, 160, 240, [](Paint &p) {  // grey metal full of holes, in three fields one above the other
    p.all(0x707476);
    for (int j = 0; j < 3; j++) {
      p.fill(0x9da1a3, 0, j * 80.f, 160, 3), p.fill(0x54585a, 0, j * 80.f + 77, 160, 3);
      for (int y = 0; y < 11; y++)
        for (int x = 0; x < 23; x++) p.disc(0x34383a, 5 + x * 6.8f + (y & 1) * 3.4f, j * 80.f + 9 + y * 6.3f, 1.7f);
    }
    p.fill(0x9da1a3, 0, 0, 3, 240), p.fill(0x54585a, 157, 0, 3, 240);
  });
  add(patchwork, 512, 512, [](Paint &p) {  // tiles in orange and yellow as they came to hand
    static const unsigned c[] = {0xe78419, 0xd9720f, 0xf0982c, 0xe9b51e, 0xf4c62c, 0xcf6410};
    Rng r(815);
    p.all(0x6a3208);
    for (int y = 0; y < 16; y++)
      for (int x = 0; x < 16; x++) p.fill(c[r.chance(.62f) ? r.i(2) : 3 + r.i(2)], x * 32.f + 1, y * 32.f + 1, 30, 30);
    for (int y = 0; y < 16; y++)
      for (int x = 0; x < 16; x++) p.fill(0xffffff, x * 32.f + 3, y * 32.f + 26, 26, 2.4f, .25f);
  });
  // birds laid of finger long pieces of glass, feather by feather, and no two of a colour side by side
  auto plume = [](Paint &p, Rng &r, vec2 o, float a, float L, float wide, unsigned c0, unsigned c1) {  // from o on, bent a little, as pieces in two rows, widest before its middle and pointed
    const int n = std::max(3, (int)(L / 15));
    auto half = [&](float t) { return wide * (1 - t * t * t) * (.55f + 1.8f * t * (1 - t) + .25f * t); };
    vec2 q = o;
    for (int i = 0; i < n; i++) {
      const float t = (i + .5f) / n, b = a + .16f * t, h0 = half((float)i / n), h1 = half((i + 1.f) / n);
      const vec2 d{cosf(b), sinf(b)}, e{-d.y, d.x}, to = q + d * (L / n);
      for (float s : {-.7f, .7f}) p.poly(Kit::hex(lerp(rgb(c0), rgb(c1), t) * r.r(.78f, 1.22f)), {q + d + e * s, to - d * .6f + e * s, to - d * .6f + e * (s / .7f * h1), q + d + e * (s / .7f * h0)});
      q = to;
    }
  };
  static const struct {
    unsigned rim, body, dark, wing, tip;
  } COAT[] = {{0xa59a4c, 0x3c4a8c, 0x2c3560, 0x4f56a8, 0x5c3548}, {0xa59a4c, 0x6a3f58, 0x4a2c40, 0x8a5a72, 0xc05a2c}, {0xb0a660, 0x8a3a4a, 0x55283a, 0xa0566a, 0x9a6a78}};
  for (int i = 0; i < 3; i++)
    add(bird[i], 640, 360, [=](Paint &p) {  // it flies to the right, its feathers all swept the other way
      Rng r(1987 + i);
      const auto &c = COAT[i];
      for (int pass = 0; pass < 2; pass++)  // a rim of yellow pieces behind the wings, and then their feathers
        for (float s : {-1.f, 1.f})
          for (int k = 11; k >= 0; k--) {
            const float t = k / 11.f, a = PI - s * (.06f + .42f * t) - .08f, L = (150 + 95 * sinf(PI * (.12f + .70f * t))) * (s > 0 ? 1 : .92f);
            const vec2 o{372 + 66 * t, 180 + s * (14 + 88 * powf(t, .9f))};
            pass ? plume(p, r, o, a, L, 15, k & 1 ? c.wing : c.dark, k % 3 ? c.body : c.tip) : plume(p, r, o, a, L + 12, 21, c.rim, c.rim);
          }
      for (int k = 0; k < 5; k++) plume(p, r, {250, 180 + (k - 2) * 7.f}, PI + (k - 2) * .10f - .05f, 215 - 22 * abs(k - 2), 13, c.dark, c.tip);  // its tail, its body and its neck
      for (int k = 0; k < 4; k++) plume(p, r, {462 - k * 42.f, 180}, PI - .06f, 120, 21 - 2 * abs(k - 1), c.body, c.dark);
      for (int k = 0; k < 3; k++) plume(p, r, {440, 180 + (k - 1) * 9.f}, (k - 1) * -.09f, 112 - 16 * abs(k - 1), 12, c.body, c.dark);
    });
  for (int i = 0; i < 4; i++)
    add(signed_[i], 330, 120, [i](Paint &p) {  // a hand of nobody: loops in a double line of small pieces
      static const unsigned c[] = {0x54402c, 0x6f7274, 0x3f4448, 0x8a7a5c};
      Rng r(41 + i * 7);
      const float slant = .25f + .1f * i, step = 23.f + 3 * i;
      for (float side : {-2.1f, 2.1f}) {
        Rng q(41 + i * 7);
        vec2 last;
        for (int k = 0; k <= 150; k++) {
          const float t = k / 150.f, a = t * TAU * (240 / step), high = 15 + 13 * sinf(t * 9 + i * 2) + (k < 26 || (i == 2 && k > 116) ? 26 : 0);
          const float x = 26 + 262 * t - 11 * cosf(a), y = 46 + high * sinf(a);
          const vec2 e{x + slant * y - 14 + side * .7f, y + side};
          if (k && (k * 7 + i) % 9) p.line(Kit::hex(rgb(c[(i + (k > 90)) % 4]) * q.r(.8f, 1.2f)), last.x, last.y, e.x, e.y, 2.8f);
          last = e;
        }
        for (int k = 0; k <= 40; k++) {  // a flourish under it, or a ring round it
          const float t = k / 40.f;
          const vec2 e = i & 1 ? vec2{165 + 152 * cosf(TAU * t), 60 + (52 + side) * sinf(TAU * t)} : vec2{40 + 250 * t, 17 + side + 9 * sinf(t * 7)};
          if (k && k % 6) p.line(c[i], last.x, last.y, e.x, e.y, 2.2f);
          last = e;
        }
      }
    });
  add(teal, 230, 170, [](Paint &p) {  // two framed bills in one case
    p.all(0x1f9a94), p.frame(0x0f5e5a, 1, 3), p.fill(0xe8e6da, 10, 10, 210, 150);
    for (int i = 0; i < 2; i++) {
      const float x = 20 + i * 102.f;
      p.fill(0x2a2c2e, x, 20, 88, 130), p.fill(i ? 0xd8c9a0 : 0xf4f1e6, x + 5, 25, 78, 120), p.fill(i ? 0x7a2a30 : 0x2f5f8a, x + 13, 74, 62, 60);
      p.disc(i ? 0xe0b050 : 0xc8d8e4, x + 44, 104, 18), p.text(i ? "THE OLD SCHOOLS" : "HILL OF BOOKS", F_HELV, 9, x + 44, 60, 0x2a2420, 70);
      for (int j = 0; j < 4; j++) p.fill(0x8f8a7c, x + 15, 32 + j * 5.5f, 58, 2);
    }
  });
  add(railing, 512, 128, [](Paint &p) {  // 4 m of an iron railing: long loops between two bars
    const unsigned c = 0x1c1d1f;
    p.fill(c, 0, 116, 512, 9), p.fill(c, 0, 8, 512, 6);
    for (int i = 0; i < 16; i++) {
      const float x = i * 32.f + 16;
      std::vector<vec2> q;
      for (int k = 0; k <= 20; k++) q.push_back({x + 12.5f * cosf(TAU * k / 20), 64 + 50 * sinf(TAU * k / 20)});
      for (int k = 0; k < 20; k++) p.line(c, q[k].x, q[k].y, q[k + 1].x, q[k + 1].y, 4);
    }
    for (int i = 0; i < 2; i++) p.fill(c, i * 256.f, 0, 9, 128);
  });
  add(gate_, 160, 200, [](Paint &p) {  // the front of a turnstile: steel, a hand on a dark plate, a green arrow, and the number of the line
    p.all(0xb4b8ba), p.fill(0x8d9193, 0, 0, 160, 8), p.fill(0xd6dadc, 0, 192, 160, 8), p.fill(0x2a2d30, 18, 96, 124, 78);
    p.fill(0x3fae52, 36, 126, 28, 9), p.poly(0x3fae52, {{62, 116}, {62, 145}, {80, 130}}), p.disc(0xe3b32a, 112, 131, 16), p.text("10", F_HELV, 19, 112, 131, 0x101010);
    for (int i = 0; i < 5; i++) p.fill(0x84888a, 24, 22 + i * 12.f, 112, 4);
  });
  add(ladder, 512, 44, [](Paint &p) {  // 4.8 m of an edge where nobody gets in
    p.all(0x17171a);
    for (int i = 0; i < 16; i++) p.fill(0xecd32a, i * 32.f + 4, 3, 15, 38);
    for (int i = 0; i < 2; i++) p.disc(0xc9281e, 126 + i * 256.f, 22, 18), p.fill(0xf6f4ee, 114 + i * 256.f, 18, 24, 8);
  });
}

// ---- things along the walls ----
void HallDress::itemLeft(Dig &d, float u, char what, float g, float out, int &ad) const {
  switch (what) {
    case '6': {
      slab(u, 0, g, k.pw, k.low, k.low + k.ph, out, name, .05f, LookArt::rim(k));
      slab(u, 0, g, 1.30f, .84f, 1.82f, out, LookArt::oval, .04f, S(0x3c2350, M_PLAIN, .3f));
      break;
    }
    case '3': {  // the niche: a low arch cut into the wall, tiled inside, and the two leaves at its back
      const float X = .84f, y1 = 2.42f, v = V(g, 0) - g * .10f;
      d.m.st = print(.02f);
      pane(d.m, {g * X, 0, v}, {-g * X, 0, v}, {-g * X, y1, v}, {g * X, y1, v}, {0, 0, -g}, LookArt::slatted);
      const HallSkin t = hallSkin(k.tile, k.wall);
      laid(d.m, t.k, [&] {  // round it an arch that stands out a little, so that the doors lie in its shade
        const float R = .16f, f = v - g * .06f;
        auto P = [&](float a, float r) { return a < 0 ? vec2{-(X + r), 0} : a > 1 ? vec2{X + r, 0} : vec2{-(X + r) * cosf(PI * a), 1.87f + (y1 - 1.87f + r) * sinf(PI * a)}; };
        static const float A[] = {-1, 0, .2f, .4f, .6f, .8f, 1, 2};
        for (int i = 0; i < 7; i++) {
          const vec2 a = P(A[i], 0), b = P(A[i + 1], 0), c = P(A[i + 1], R), e = P(A[i], R);
          d.face({a.x, a.y, f}, {b.x, b.y, f}, {c.x, c.y, f}, {e.x, e.y, f}, {0, 0, -g}, t.f);
          const vec2 n = norm(e - a);
          d.face({e.x, e.y, f}, {c.x, c.y, f}, {c.x, c.y, V(g, c.y) + g * .02f}, {e.x, e.y, V(g, e.y) + g * .02f}, {n.x, n.y, 0}, t.f);
          d.face({a.x, a.y, f}, {b.x, b.y, f}, {b.x, b.y, v}, {a.x, a.y, v}, {-n.x, -n.y, 0}, t.f);
        }
      });
      d.hard({-X - .16f, 0, v - g * .06f}, {X + .16f, 2.5f, V(g, 1.4f) + g * .2f}, SF_BRICK);
      break;
    }
    case '2': {
      const float v = V(g, .75f);
      d.m.st = S(0xf0efe9, M_PLAIN, .3f);
      for (float o : {-.66f, .66f}) {
        const vec3 p[] = {{o - .52f, .42f, v}, {o - .52f, .66f, v - g * .20f}, {o - .36f, .80f, v - g * .26f}, {o + .36f, .80f, v - g * .26f}, {o + .52f, .66f, v - g * .20f}, {o + .52f, .42f, v}};
        for (int i = 0; i < 5; i++) Kit::strut(d.m, p[i], p[i + 1], .06f, .06f);
        d.face({o - .36f, .735f, v - g * .285f}, {o + .36f, .735f, v - g * .285f}, {o + .36f, .772f, v - g * .291f}, {o - .36f, .772f, v - g * .291f}, {0, -.3f, -g}, S(0x8e8b84, M_PLAIN, .4f));  // its underside in the shade, or white on white it is not seen
      }
      d.hard({-1.2f, .5f, v - g * .28f}, {1.2f, .84f, v}, SF_METAL, true);
      break;
    }
    case '8': {
      const float X = 3.5f, y = 1.12f, v = V(g, 0) - g * .78f;
      const HallSkin t = hallSkin(k.tile, k.wall);
      laid(d.m, t.k, [&] {
        d.along(-X, X, v, 0, y, -g, t.f);
        for (float e : {-X, X}) d.face({e, 0, v}, {e, 0, V(g, 0)}, {e, y, V(g, y)}, {e, y, v}, {e, 0, 0}, t.f);
      });
      d.deck(-X, X, std::min(v, V(g, y)), std::max(v, V(g, y)), y, S(0xd9d6cc, M_PLAIN, .4f));
      poster(u, 0, g, Posters::wideAt(stn, ad++), 3.4f, 1.7f, 1.35f, k.frame);
      d.hard({-X, 0, v}, {X, y, V(g, 0) + g * .2f}, SF_BRICK);
      break;
    }
    case '4': chest(d, 0, g, 14.0f, 2.02f, .55f, LookArt::wheels[g < 0], S(0xc9ccce, M_METAL, .4f, 0, .4f), .04f); break;
    case '1': {  // black cases as tall as a man, a row of upright screens in them
      const float X = 1.95f, v = V(g, 0) - g * .20f;
      const int back = g > 0 ? 32 : 16;
      d.block({-X, .10f, v}, {X, 2.62f, V(g, 0)}, S(0x17181a, M_PLAIN, .28f), 4 | back), d.block({-X + .06f, 0, v + g * .05f}, {X - .06f, .10f, V(g, 0)}, black, 4 | 8 | back);
      for (int i = 0; i < 4; i++) {
        const float x = -1.44f + i * .96f;
        const vec4 uv = Posters::wideAt(stn, ad + i);
        d.sign({x, 1.32f, v - g * .008f}, .80f, 1.42f, {0, 0, -g}, {lerp(uv.x, uv.z, .30f), uv.y, lerp(uv.x, uv.z, .72f), uv.w}, .26f);
      }
      ad += 4;
      d.hard({-X, 0, v}, {X, 2.62f, V(g, 0)}, SF_METAL);
      break;
    }
    case '5': slab(u, 0, g, 2.3f, .92f, 2.62f, .06f, LookArt::teal, .10f, S(0x1f9a94, M_PLAIN, .3f)); break;
  }
}

// A patch on the vault: its middle v across, measured along the hall and round the vault; `up` is which way it is read.
void HallDress::spots() const {
  Rng r(stn * 31 + 5);
  const bool pale = !strcmp(k.name, "Javel - Andre Citroen");  // there a cloud of paler tiles; elsewhere the glaze is gone and one sees the clay
  const HallSkin t = hallSkin('b', 0xfdfcf8);
  const int n = pale ? 26 : 18;
  for (int i = 0; i < n; i++) {
    Dig d = here(lerp(-half + 2, half - 2, (i + r.r(.1f, .9f)) / n));
    const float v = r.r(-1, 1) * (pale ? 2.6f : 1.1f), a = acosf(clampf((v - h.C) / h.W, -1, 1)), W_ = pale ? .15f * (1 + r.i(3)) : r.r(.35f, .95f), H_ = pale ? .075f * (2 + r.i(5)) : r.r(.18f, .5f), da = H_ / h.W, k_ = .022f + .003f * (i % 4);  // the vault is cut into flat faces, whose middles lie .018 inside its curve
    auto P = [&](float x, float b) { return vec3{x, h.SP + (h.RISE - k_) * sinf(a + b * da), h.C + (h.W - k_) * cosf(a + b * da)}; };
    if (pale) laid(d.m, t.k, [&] { d.face(P(-W_, -1), P(W_, -1), P(W_, 1), P(-W_, 1), {0, -1, 0}, t.f); });
    else {  // seven corners round a middle
      d.m.st = S(i & 1 ? 0xa79c88 : 0xb9b0a0, M_PLAIN, .9f);
      const uint32_t c = d.m.vert(P(0, 0), {0, -1, 0}, {0, 0});
      for (int j = 0; j < 7; j++) {
        const float q = r.r(.65f, 1.1f);
        d.m.vert(P(W_ * q * cosf(TAU * j / 7), q * sinf(TAU * j / 7)), {0, -1, 0}, {0, 0});
      }
      for (uint32_t j = 0; j < 7; j++) d.m.tri(c, c + 1 + j, c + 1 + (j + 1) % 7);
    }
  }
}

// ---- V: near its ends the vault runs under level slabs of smooth concrete, each lower than the last one, with tiles on the steps between them ----
void HallDress::slabs() const {
  const HallSkin t = hallSkin(k.tile, k.wall);
  static const vec2 STEP[] = {{12.6f, 4.45f}, {8.3f, 4.12f}, {4.2f, 3.80f}};  // so far from the end does it begin, so high does it lie
  for (float e : {1.f, -1.f})
    for (int i = e > 0 ? 0 : 1; i < 3; i++) {
      const float a = e * (half - STEP[i].x), b = e * (half - (i < 2 ? STEP[i + 1].x : .20f)), y = STEP[i].y, X = h.out(y) + .03f;
      w.sheet(along(std::min(a, b), std::max(a, b)), {h.C - X, UP + y, 0}, {h.C + X, UP + y, 0}, false, S(0xd8d2c3, M_PLAIN, .7f));
      Dig d = here(a);
      static constexpr int N = 12;
      auto V_ = [&](int j) { return h.C - X * cosf(PI * j / N); };
      auto up = [&](float v) { return .02f + (i == (e > 0 ? 0 : 1) ? h.top(v) : std::min(h.top(v), STEP[i - 1].y)); };  // the first one comes down from the vault itself
      laid(d.m, t.k, [&] {
        for (int j = 0; j < N; j++)
          if (up(V_(j)) > y + .02f || up(V_(j + 1)) > y + .02f) d.face({0, y, V_(j)}, {0, y, V_(j + 1)}, {0, std::max(y, up(V_(j + 1))), V_(j + 1)}, {0, std::max(y, up(V_(j))), V_(j)}, {-e, 0, 0}, t.f);
      });
    }
}
// ---- lamps that hang otherwise. v, y: where those of the other halls would; r: from where to where along the hall ----
void HallDress::lampLeft(float g, float v, float y, vec2 r) const {
  const Finish iron = S(k.iron, M_PLAIN, .35f);
  if (k.lamp == 'j') {  // a housing before the wall, over the posters that lean out
    const float v0 = V(g, 3.4f);
    w.bar(along(r.x, r.y), v0 - g * .26f, 0, UP + 3.38f, UP + 3.60f, .26f, iron, true);
    glow(7.2f, {{v0 - g * .46f, 3.365f}, {v0 - g * .30f, 3.365f}}, LookArt::gaps, .30f);
  } else if (k.lamp == 'i') {  // tubes in the little arches: the heavy beams cut them into pieces
    const float bay = (h.R - h.L) / roundf((h.R - h.L) / 2);  // as wide as girders() makes them
    for (int i = 0; i < 2; i++) {
      const float c = (g > 0 ? h.R : h.L) - g * bay * (i + .5f);
      glow(7.2f, {{c - .07f, 4.06f}, {c, 4.0f}, {c + .07f, 4.06f}}, LookArt::gaps, .34f);
    }
  }
  if (k.lamp == 'k') {
    const float v0 = V(g, 2.7f);
    w.bar(along(r.x, r.y), v0 - g * .19f, 0, UP + 2.86f, UP + 2.97f, .19f, iron, true);
    glow(7.2f, {{v0 - g * .30f, 2.845f}, {v0 - g * .16f, 2.845f}}, LookArt::gaps, .32f);
    w.bar(along(r.x, r.y), v0 - g * .31f, 0, UP + 2.97f, UP + 2.995f, .014f, S(0xd8611a, M_PLAIN, .5f));  // the cable of the small lamps on top
    for (int i = 0, n = (int)roundf((r.y - r.x) / 2.6f); i < n; i++) {
      Dig d = here(lerp(r.x, r.y, (i + .5f) / n));
      d.block({-.07f, 2.97f, v0 - g * .26f}, {.07f, 3.12f, v0 - g * .12f}, white, 4 | 8);
      d.deck(-.06f, .06f, std::min(v0 - g * .25f, v0 - g * .13f), std::max(v0 - g * .25f, v0 - g * .13f), 3.122f, S(0xfffaf0, M_GLOW, .4f, .4f));
    }
  }
  if (k.lamp == 'z') {
    w.bar(along(r.x, r.y), v, 0, UP + y + .10f, UP + y + .15f, .03f, iron, true);
    hung(v, y + .15f, 9.5f, .014f, black);
    const Finish spot = S(0x18191b, M_PLAIN, .35f), shine = S(0xfffaf0, M_GLOW, .4f, .5f);
    for (int i = 0, n = (int)roundf((r.y - r.x) / 3.5f); i < n; i++) {
      Dig d = here(lerp(r.x, r.y, (i + .5f) / n));
      d.block({-.07f, y + .05f, v - .80f}, {.07f, y + .10f, v + .80f}, iron);
      for (vec2 q : {vec2{-.13f, 1}, vec2{.13f, 1}, vec2{0, -1}}) {  // two that look at the wall, one that looks up at the vault
        const vec3 a{q.x, y - .03f, v + g * q.y * .70f}, to = q.y > 0 ? vec3{0, -.05f, g * .16f} : vec3{0, .10f, -g * .13f};
        d.m.st = spot, d.m.cyl(a, a + to, .055f, .070f, 6, true);
        const vec3 n_ = norm(to), e1{1, 0, 0}, e2 = cross(n_, e1), c = a + to * 1.03f;
        d.face(c - e1 * .05f - e2 * .05f, c + e1 * .05f - e2 * .05f, c + e1 * .05f + e2 * .05f, c - e1 * .05f + e2 * .05f, n_, shine);
      }
    }
  }
}
// ---- O: blocks of stone on top of the walls carry the beams, and under every third of those lies a tray of blue metal for what drips ----
void HallDress::stones() const {
  const float a = -half + .27f, L = 2 * half - .54f, y0 = h.CROWN - .60f;
  const Finish stone = S(0xb9b4a6, M_STONE, .85f), tray_ = S(0x2a4a9c, M_METAL, .25f, 0, .5f);
  for (int i = 0, n = (int)roundf(L / 4.4f); i <= n; i++) {
    Dig d = here(a + L * i / n);
    for (float g : {1.f, -1.f}) {
      if (i && i < n) d.block({-.27f, y0 - .26f, V(g, 3) - g * .24f}, {.27f, y0, V(g, 3)}, stone, 8 | (g > 0 ? 32 : 16));
      if (i % 3 != (g > 0 ? 1 : 2)) continue;
      d.block({-.42f, y0 - .05f, g * 3.3f}, {.42f, y0 - .03f, g * 6.2f}, tray_);
    }
  }
}
// ---- the openings of a wall between two halls that lead nowhere ----
void HallDress::blind(Dig &d, float at, float hw, float sill, float top, float, char back) const {
  if (back == 'b') {
    for (float g : {-1.f, 1.f}) d.along(at - hw, at + hw, g * .004f, sill, top, g, S(0x0a0a0b, M_PLAIN, .9f));
  } else
    for (float g : {-1.f, 1.f}) d.sign({at, (sill + top) * .5f, g * .012f}, 2 * hw, top - sill, {0, 0, g}, LookArt::mesh, .02f);
  if (w.fine) d.hard({at - hw, sill, -.03f}, {at + hw, top, .03f}, SF_METAL);
}
// ---- two rooms of their own, each with one track: the wall that parts them, as one sees it from the side g ----
void HallDress::partition(float g, bool fine) const {
  static constexpr float T = .09f;
  const float foot = RAIL_BED - RAIL_UP, roof = h.split ? 2 * h.SP : h.CROWN;
  const bool patch = strchr(k.has, 'o') != nullptr;
  const HallSkin t = hallSkin(k.tile, k.wall, k.worn);
  const Cuts all = along(-half + .02f, half - .02f);
  const float low = 3.80f;  // the ceiling over the platform on that side
  auto strip = [&](float y0, float y1, const Finish &f, float out = 0) { w.sweep(all, {{g * (T + out), UP + y0, 0}, {g * (T + out), UP + y1, 0}}, {g * 9, UP + (y0 + y1) * .5f, 0}, false, f); };
  if (patch) {
    laid(w.m, t.k, [&] { strip(foot, -.02f, t.f), strip(.15f, .33f, t.f), strip(3.53f, low + .02f, t.f); });
    strip(-.02f, .15f, S(0xb5281f, M_TILE, .12f, 0, TI_FLAT / 8.f));
    const int n = (int)roundf(2 * half / 3.2f);
    const vec4 uv = Dig::inner(LookArt::patchwork);
    for (int i = 0; i < n; i++) {
      Dig d = here(-half + (i + .5f) * 2 * half / n);
      const float X = half / n;
      d.m.st = S(0xffffff, M_SIGN, .14f, .02f);
      for (int j = 0; j < 2; j++) pane(d.m, {-g * X, .33f + j * 1.6f, g * T}, {g * X, .33f + j * 1.6f, g * T}, {g * X, 1.93f + j * 1.6f, g * T}, {-g * X, 1.93f + j * 1.6f, g * T}, {0, 0, g}, uv);
    }
    w.sheet(along(-half + .24f, half - .24f), {T, UP + low, 0}, {V(1, low) + .02f, UP + low, 0}, false, S(0xe4e0d5, M_PLAIN, .6f));
  } else
    laid(w.m, t.k, [&] { strip(foot, roof, t.f); });
  if (!fine) return;
  const bool gold = k.frame == 'l';
  const float step = gold ? 7.2f : 12.4f, r = .10f;
  const int n = (int)((2 * half - 3) / step);
  for (int i = 0; i < n; i++) {
    Dig d = here((i - (n - 1) * .5f) * step);
    d.sign({0, 1.48f + k.ph * .5f, g * (T + .012f)}, k.pw, k.ph, {0, 0, g}, name, .05f);
    if (i == n - 1 || patch) continue;
    const float x = step * .5f, y0 = -.10f, y1 = gold ? 2.35f : 2.30f, z = g * (T + .006f);
    if (gold) {  // the same frames as over the platform
      static constexpr float X = 1.92f;
      std::vector<Knot> e;
      for (vec2 c : {vec2{1, -1}, vec2{1, 1}, vec2{-1, 1}, vec2{-1, -1}}) e.push_back({{x + c.x * (X + r), c.y > 0 ? y1 + r : y0 - r, z}, {c.x, c.y, 0}, {0, 0, g}});
      leafy(d.m, e, r), palm(d.m, {x, y1 + 2 * r, z}, {1, 0, 0}, {0, 1, 0}, {0, 0, g}, X + r, true);
      d.sign({x, (y0 + y1) * .5f, z + g * .008f}, 2 * X, y1 - y0, {0, 0, g}, Posters::wideAt(stn, 40 + i), .12f);
    } else  // two sheets side by side
      for (int j = 0; j < 2; j++) d.sign({x + (j - .5f) * 3.5f, (y0 + y1) * .5f, z}, 3.40f, y1 - y0, {0, 0, g}, Posters::wideAt(stn, 40 + 2 * i + j), .12f);
  }
  if (g < 0) return;
  if (h.split)  // what a driver would see over the two vaults out of the tunnel, as in divide()
    for (float e : {-1.f, 1.f}) w.curtain(w.cut(part(e * (half - .02f))), 0, -2.6f, 2.6f, {0}, [&](float, float v) { return vec2{UP + h.top(v) - .02f, std::max(UP + h.top(v) - .02f, w.tube.crown + .1f)}; }, e, tiles(TI_BORE, BORE_COL, .92f));
  const int q = (int)ceilf(2 * half / 12);
  for (int i = 0; i < q; i++) here(-half + (i + .5f) * 2 * half / q).hard({-half / q, foot - .3f, -T}, {half / q, roof, T}, SF_BRICK);
}
// ---- g: a long slab of speckled stone on a hidden foot, and a narrower one behind it as a back ----
void HallDress::granite(Dig &d, float x, float g) const {
  static constexpr float X = 1.85f;
  const float v = V(g, .5f);
  const Finish stone = S(k.shell, M_STONE, .28f);
  d.block({x - X, .37f, v - g * .50f}, {x + X, .46f, v - g * .03f}, stone, g > 0 ? 32 : 16);
  d.block({x - X, .60f, v - g * .09f}, {x + X, .86f, v}, stone, g > 0 ? 32 : 16);
  d.block({x - X + .30f, 0, v - g * .34f}, {x + X - .30f, .37f, v - g * .02f}, black, 4 | 8 | (g > 0 ? 32 : 16));
  d.hard({x - X, 0, v - g * .50f}, {x + X, .46f, v}, SF_CONCRETE);
}
// ---- M: birds of glass on the vault, between them the names of people who wrote, as scribbles nobody can read ----
void HallDress::mosaics() const {
  auto lay = [&](float u, float a, float L, float H, vec4 uv, bool turn = false) {  // its middle: along, and as an angle round the vault; how long and how high. Its foot points to the nearer wall
    Dig d = here(u);
    const float g = (a < PI * .5f) != turn ? 1.f : -1.f, da = H * .5f / lerp(h.RISE, h.W, fabsf(sinf(a))), X = L * .5f;
    auto P = [&](float x, float t) { return vec3{x, h.SP + (h.RISE - .035f) * sinf(a + g * t * da), h.C + (h.W - .035f) * cosf(a + g * t * da)}; };
    d.m.st = print(.035f, .5f);
    uv = Dig::inner(uv);
    for (int i = 0, n = std::max(2, (int)ceilf(2 * da / .13f)); i < n; i++) {
      const float t0 = -1 + 2.f * i / n, t1 = -1 + 2.f * (i + 1) / n;
      pane(d.m, P(g * X, t0), P(-g * X, t0), P(-g * X, t1), P(g * X, t1), {0, -1, 0}, {uv.x, lerp(uv.y, uv.w, (t0 + 1) * .5f), uv.z, lerp(uv.y, uv.w, (t1 + 1) * .5f)});
    }
  };
  static const vec4 BIRD[] = {{-19, 1.25f, 9.4f, 0}, {4, 1.66f, 11.0f, 1}, {28.5f, .92f, 5.6f, 2}, {28.5f, 2.22f, 5.6f, 0}};  // along, round the vault, how long, which
  for (vec4 b : BIRD) lay(b.x, b.y, b.z, b.z * .5625f, LookArt::bird[(int)b.w], b.w == 1);
  Rng r(1986);
  for (int i = 0; i < 38; i++) {  // the signatures, where no bird is
    const float u = lerp(-half + 2, half - 2, (i + r.r(.2f, .8f)) / 38), L = r.r(1.9f, 3.6f), a = (i % 3 == 0 ? r.r(.35f, .62f) : i % 3 == 1 ? PI - r.r(.35f, .62f) : r.r(.8f, PI - .8f));
    bool free = fabsf(u - 21) > 1.6f + L * .5f;
    for (vec4 b : BIRD) free &= fabsf(u - b.x) > b.z * .5f + L * .4f || fabsf(a - b.y) > b.z * .045f + .12f;
    if (free) lay(u, a, L, L * .36f, LookArt::signed_[i % 4]);
  }
  Dig d = here(21);  // a flat rib where the vault comes lower
  const Finish f = S(0xe9e6dd, M_PLAIN, .7f);
  static constexpr int N = 16;
  auto X = [&](int i) { return h.C - h.W * .985f * cosf(PI * i / N); };
  auto low = [&](float v) { return h.top(v) - .26f; };
  for (int i = 0; i < N; i++) {
    const float a = X(i), b = X(i + 1), A = std::max(3.0f, low(a)), B = std::max(3.0f, low(b));
    for (float e : {-.75f, .75f}) d.face({e, A, a}, {e, B, b}, {e, h.top(b) + .02f, b}, {e, h.top(a) + .02f, a}, {e, 0, 0}, f);
    d.face({-.75f, A, a}, {-.75f, B, b}, {.75f, B, b}, {.75f, A, a}, {0, -1, 0}, f);
  }
}
// ---- N: the last platform before the loop. Trains the other way do not stop: their track lies behind a wall that rises along the hall, with a railing on it ----
void HallDress::ramp() const {
  static constexpr float T = .08f;
  const float foot = RAIL_BED - RAIL_UP;
  const HallSkin t = hallSkin(k.tile, k.wall);
  const Finish red = S(0x8a2f2a, M_TILE, .14f, 0, TI_FLAT / 8.f), green = S(0x2f6046, M_TILE, .14f, 0, TI_FLAT / 8.f), pale = S(0xb9bbb6, M_PLAIN, .5f), cap = S(0xd3cfc4, M_PLAIN, .5f);
  auto top = [&](float u) { return lerp(.86f, -.78f, sat((u + half) / (2 * half))); };  // of the wall: high at the near end, at the height of the rails before the way out
  const int n = (int)roundf(2 * half / 4);
  for (int i = 0; i < n; i++) {
    const float x = -half + (i + .5f) * 2 * half / n, X = half / n, a = top(x - X), b = top(x + X);
    Dig d = here(x);
    laid(d.m, t.k, [&] {
      for (float g : {-1.f, 1.f}) d.face({-X, foot, g * T}, {X, foot, g * T}, {X, b, g * T}, {-X, a, g * T}, {0, 0, g}, t.f);
    });
    d.face({-X, a, -T}, {X, b, -T}, {X, b, T}, {-X, a, T}, {0, 1, 0}, cap);
    auto band = [&](float a0, float b0, float high, const Finish &f, float out) { d.face({-X, a0, T + out}, {X, b0, T + out}, {X, b0 + high, T + out}, {-X, a0 + high, T + out}, {0, 0, 1}, f); };
    if (std::min(a, b) > -.70f) band(-.86f, -.86f, .15f, red, .004f);
    band(a - .24f, b - .24f, .15f, green, .008f);
    if (const float y = std::min(a, b) - .34f, r = .42f; y - r > -.62f) {  // a blind arch, as high as the wall leaves room for
      const float spring = y - r;
      for (float s : {-1.f, 1.f}) {
        const float c = s * X * .5f;
        d.along(c - r, c + r, T + .006f, -.62f, spring, 1, pale);
        d.m.st = pale;
        const uint32_t m = d.m.vert({c, spring, T + .006f}, {0, 0, 1}, {0, 0});
        for (int j = 0; j <= 6; j++) d.m.vert({c + r * cosf(PI * j / 6), spring + r * sinf(PI * j / 6), T + .006f}, {0, 0, 1}, {0, 0});
        for (uint32_t j = 0; j < 6; j++) d.m.tri(m, m + 1 + j, m + 2 + j);
      }
    }
    const vec4 uv = LookArt::railing;
    d.m.st = print(.02f, .8f), d.m.quadUV({-X, a - .01f, 0}, {X, b - .01f, 0}, {X, b + .97f, 0}, {-X, a + .97f, 0}, uv);
    d.hard({-X, foot - .3f, -T}, {X, std::max(a, b), T}, SF_BRICK), d.hard({-X, std::min(a, b), -.03f}, {X, std::max(a, b) + .95f, .03f}, SF_METAL);
  }
}
// ---- 7: one track, and posters on the wall behind it. The gates of the ticket line stand on the platform itself ----
void HallDress::across() const {
  int ad = 24;
  for (float u : {-31.f, -20.2f, -16.0f, -4.6f, 6.4f, 10.6f, 21.5f, 32.f}) poster(u, 0, -1, Posters::wideAt(stn, ad++), 4, 3, .50f, k.frame);
  Dig d = here(QUAY_GATE);
  const Finish case_ = S(0xb9bdc0, M_METAL, .3f, 0, .75f), dark = S(0x2a2d30, M_PLAIN, .3f);
  for (vec2 q : {vec2{GATES[0].x, GATES[0].y}, vec2{GATES[1].x, GATES[1].x + .30f}}) {  // a case on either side of the way through
    d.block({-.75f, .06f, q.x}, {.75f, .98f, q.y}, case_, 4), d.block({-.70f, 0, q.x + .04f}, {.70f, .06f, q.y - .04f}, black, 4 | 8);
    for (float e : {-1.f, 1.f}) d.sign({e * .758f, .56f, (q.x + q.y) * .5f}, q.y - q.x, .80f, {e, 0, 0}, LookArt::gate_, .10f);
    d.deck(-.55f, .55f, q.x + .05f, q.y - .05f, .985f, dark);
    d.hard({-.75f, 0, q.x}, {.75f, .98f, q.y}, SF_METAL);
  }
  const float a = GATES[1].x + .30f, b = V(1, 1) - .02f;  // and from there to the wall glass in a frame
  d.g.st = S(0xcfe4e0, M_PANE, .08f, 0, .04f), d.g.bbox({-.02f, .10f, a}, {.02f, 1.75f, b});
  d.m.st = case_;
  for (float v : {a + .03f, (a + b) * .5f, b - .05f}) Kit::strut(d.m, {0, 0, v}, {0, 1.80f, v}, .06f, .06f);
  for (float y : {.10f, 1.78f}) Kit::strut(d.m, {0, y, a}, {0, y, b}, .06f, .06f);
  d.hard({-.05f, 0, a}, {.05f, 1.80f, b + .2f}, SF_METAL);
  for (float v : {GATES[0].y, GATES[1].x})  // its two wings, which stand open
    d.g.bbox({-.03f, .25f, std::min(v, v + (v < 4.5f ? .16f : -.16f))}, {.03f, 1.25f, std::max(v, v + (v < 4.5f ? .16f : -.16f))});
}
// ---- J: neither platform is as long as the hall. Where the one across has not begun yet, or has ended, the wall stands at the edge ----
void HallDress::shifted() const {
  static constexpr float T = .07f;
  const float a = half - QUAY_SHIFT;
  const HallSkin t = hallSkin(k.tile, k.wall);
  for (float g : {1.f, -1.f}) {
    const float u0 = g > 0 ? a : -half + .24f, u1 = g > 0 ? half - .24f : -a, v = g * (E + .12f), top = h.top(v) + .02f;
    const Cuts c = along(u0, u1);
    laid(w.m, t.k, [&] {
      for (float s : {-1.f, 1.f})
        if (g < 0 || s < 0) w.sweep(c, {{v + g * s * T, UP, 0}, {v + g * s * T, UP + top, 0}}, {v + g * s * 5, UP + 1, 0}, false, t.f);
    });
    for (int i = 0; i < 3; i++) here(lerp(u0, u1, (i + .5f) / 3)).hard({-(u1 - u0) / 6, 0, v - T}, {(u1 - u0) / 6, top, v + T}, SF_BRICK);
    Dig d = here((u0 + u1) * .5f), end = here(g > 0 ? u0 : u1);
    const float z = v - g * (T + .012f);
    d.sign({0, 1.62f, z}, k.pw, k.ph, {0, 0, -g}, name, .05f);
    for (float x : {-3.9f, 3.9f}) d.sign({x, 1.55f, z}, 3.9f, 2.6f, {0, 0, -g}, Posters::wideAt(stn, 50 + (int)(x + g)), .13f);
    if (g < 0) {  // one walks on behind it to the stairs
      laid(end.m, t.k, [&] { end.across(v - T, v + T, 0, 0, top, 1, t.f); });
      continue;
    }
    laid(w.m, t.k, [&] {  // on the other side everything behind it is shut off
      w.curtain(w.cut(part(a)), 0, v - T, h.C + h.W, {}, [&](float, float q) { return vec2{UP + (fabsf(q - h.C) > h.W0 ? h.SP - h.RISE * sqrtf(std::max(0.f, 1 - (q - h.C) * (q - h.C) / (h.W * h.W))) : 0.f), UP + h.top(q)}; }, -1, t.f);
    });
    end.sign({-.012f, 1.04f, 5.0f}, .92f, 2.08f, {-1, 0, 0}, LookArt::door, .02f);
    end.hard({0, 0, v - T}, {.3f, 3.2f, 7.3f}, SF_BRICK);
  }
}

// What a hall has besides, by the letters of HallLook::has that only this file knows.
void HallDress::extrasLeft() {
  const auto has = [&](char c) { return strchr(k.has, c) != nullptr; };
  const std::vector<float> sides = s.form >= 2 ? std::vector<float>{1} : std::vector<float>{1, -1};
  if (has('F')) {  // the studs lie a slab further in
    const HallSkin t = hallSkin('h', 0xd3c8ae), b = hallSkin('s', k.floor == 'c' ? 0xcbb9a8 : 0x4c4b4e);
    const Cuts c = along(-half + .3f, half - .3f);
    for (float g : sides) {
      laid(w.m, t.k, [&] { w.sheet(c, {g * (E + .43f), UP + .007f, 0}, {g * (E + .90f), UP + .007f, 0}, true, t.f); });
      laid(w.m, b.k, [&] { w.sheet(c, {g * (E + .94f), UP + .007f, 0}, {g * (E + 1.36f), UP + .007f, 0}, true, b.f); });
    }
  }
  if (has('A'))  // small lamps like embers along the upper edge of the ribs
    for (auto &r : HALL_RIB) {
      if (strcmp(r.line, k.line) || strcmp(r.name, k.name)) continue;
      Dig d = here(r.u);
      const Finish f = S(0xff7a12, M_GLOW, .4f, .07f);
      static constexpr int N = 17;
      for (int i = 0; i < N; i++) {
        const float v = h.C - h.out(3.6f) * .96f * cosf(PI * (i + .5f) / N), y = h.top(v) - .10f;
        for (float e : {-1.f, 1.f}) d.block({e * (r.wide * .5f + .005f), y - .05f, v - .05f}, {e * (r.wide * .5f + .085f), y + .04f, v + .05f}, f);
      }
      for (float e : {-1.f, 1.f}) d.lamp({e * (r.wide * .5f + .7f), h.CROWN - .9f, h.C + e * 1.2f}, vec3{1.25f, .62f, .20f} * .8f, 5);
    }
  if (has('Y'))  // rails that wait between the tracks to be laid
    for (int i = 0; i < 4; i++) w.bar(along(-half * .55f + i * .4f, half * .30f + i * .5f), (i - 1.5f) * .15f, 0, RAIL_BED + .02f, RAIL_BED + .16f, .035f, S(0x6b4a36, M_METAL, .7f, 0, .3f));
  if (has('v')) sheets9();
  if (has('B')) spots();
  if (has('V')) slabs();
  if (has('O')) stones();
  if (has('M')) mosaics();
  if (has('N')) ramp();
  if (has('7')) across();
  if (has('J')) shifted();
  if (has('L'))
    for (float g : {1.f, -1.f})
      for (int i = 0, n = (int)roundf(2 * half / 4.8f); i < n; i++) {
        Dig d = here(-half + (i + .5f) * 2 * half / n);
        const float X = half / n;
        d.m.st = print(.05f), d.m.quadUV({g * X, .007f, g * (h.E2 - .44f)}, {-g * X, .007f, g * (h.E2 - .44f)}, {-g * X, .007f, g * (h.E2 - .03f)}, {g * X, .007f, g * (h.E2 - .03f)}, Dig::inner(LookArt::ladder));
      }
}
