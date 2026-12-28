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
      const Finish f = S(0xffa42e, M_GLOW, .4f, .55f);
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
}
