// ============================================================================
//  POSTERS OF PARIS, AUTUMN 2002
//     What hangs in the big frames of the metro (4 x 3 m), in the small upright
//     ones of its corridors and halls, and the notes people pin up themselves.
//     Everything on them is made up: shops, films, painters, brands. The large
//     ones do not go into the atlas of signs, where a page more costs 22 MB:
//     they have an array of their own, packed four bits to the pixel, and so
//     can be sharp enough to stand in front of.
// ============================================================================
struct Lettering {  // how the drawn alphabet below is to look
  float wide = 1, up = .2f, level = .2f, gap = .12f;  // wide: of an O to its height; up, level: weight of upright and level strokes to the height; gap: between the ink of two letters
  bool round = true;                                   // ends of strokes
};
struct Bill : Paint {  // a sheet of paper to draw on, y up like Paint, with the tools a poster needs
  struct P {
    float x, y;
    bool c = false;  // a corner; everywhere else the line runs round
  };
  typedef std::vector<P> Line;
  explicit Bill(const Paint &p) : Paint(p) {}

  static std::vector<vec2> bend(const Line &p, bool closed) {  // a soft line through all of them
    std::vector<vec2> o;
    const int n = (int)p.size();
    auto at = [&](int i) { return p[closed ? (i + n) % n : std::max(0, std::min(n - 1, i))]; };
    auto way = [&](int i, vec2 to) {  // which way it goes there
      const P a = at(i - 1), b = at(i + 1);
      return at(i).c ? norm(to) : norm(vec2{b.x - a.x, b.y - a.y});
    };
    for (int i = 0; i < (closed ? n : n - 1); i++) {
      const P a = at(i), b = at(i + 1);
      const vec2 d{b.x - a.x, b.y - a.y}, s = way(i, d) * (len(d) * 1.12f), e = way(i + 1, d) * (len(d) * 1.12f);
      const int k = a.c && b.c ? 1 : std::max(4, std::min(20, (int)(len(d) / 7)));
      for (int j = 0; j < k; j++) {
        const float t = (float)j / k, u = 1 - t;
        o.push_back(vec2{a.x, a.y} * (u * u * (1 + 2 * t)) + s * (t * u * u) + vec2{b.x, b.y} * (t * t * (3 - 2 * t)) - e * (t * t * u));
      }
    }
    if (!closed) o.push_back({p.back().x, p.back().y});
    return o;
  }
  void blob(unsigned c, const Line &p, float a = 1) { poly(c, bend(p, true), a); }
  void ribbon(unsigned c, const std::vector<vec2> &q, const std::function<float(float, vec2)> &wide) {  // wide: from how far along (0 to 1) and which way
    std::vector<vec2> l, r;
    const int n = (int)q.size();
    for (int i = 0; i < n; i++) {
      const vec2 d = norm(q[std::min(n - 1, i + 1)] - q[std::max(0, i - 1)]), s = vec2{-d.y, d.x} * (wide((float)i / (n - 1), d) * .5f);
      l.push_back(q[i] + s), r.push_back(q[i] - s);
    }
    l.insert(l.end(), r.rbegin(), r.rend());
    poly(c, l);
  }
  void brush(unsigned c, const Line &p, float w0, float w1 = -1, bool round = true) {  // a stroke that may get thinner on the way
    if (w1 < 0) w1 = w0;
    const auto q = bend(p, false);
    ribbon(c, q, [&](float t, vec2) { return lerp(w0, w1, t); });
    if (round) disc(c, q[0].x, q[0].y, w0 * .5f), disc(c, q.back().x, q.back().y, w1 * .5f);
  }
  void put(float x, float y, float s, float rot, const std::function<void()> &f, float mirror = 1) {  // f draws round 0, 0
    CGContextSaveGState(g);
    CGContextTranslateCTM(g, x, y);
    CGContextRotateCTM(g, rot);
    CGContextScaleCTM(g, s * mirror, s);
    f();
    CGContextRestoreGState(g);
  }
  void within(float x, float y, float W, float H, const std::function<void()> &f) {
    CGContextSaveGState(g);
    CGContextClipToRect(g, CGRectMake(x, y, W, H));
    f();
    CGContextRestoreGState(g);
  }
  void slab(unsigned c, float x, float y, float W, float H, float r, float a = 1) {  // with round corners
    std::vector<vec2> q;
    for (int k = 0; k < 4; k++)
      for (int j = 0; j <= 8; j++) {
        const float t = (k + j / 8.f) * PI * .5f;
        q.push_back({(k == 0 || k == 3 ? x + W - r : x + r) + cosf(t) * r, (k < 2 ? y + H - r : y + r) + sinf(t) * r});
      }
    poly(c, q, a);
  }
  static unsigned mix(unsigned a, unsigned b, float t) {
    const vec3 q = lerp(rgb(a), rgb(b), t);
    return (unsigned)(q.x * 255 + .5f) << 16 | (unsigned)(q.y * 255 + .5f) << 8 | (unsigned)(q.z * 255 + .5f);
  }
  void fade(unsigned c0, unsigned c1, float y0, float y1, int n = 48) {  // from c0 at y0 to c1 at y1, over the whole width
    for (int i = 0; i < n; i++) fill(mix(c0, c1, (i + .5f) / n), 0, lerp(y0, y1, (float)i / n), w, (y1 - y0) / n + 1);
  }
  void glow(unsigned c, float x, float y, float r, float a, int n = 40) {
    for (int i = 0; i < n; i++) disc(c, x, y, r * (1 - (float)i / n), -1, a / n * 2.4f);
  }
  void rays(unsigned c, float x, float y, float r, int n, float off = 0, float a = 1, float share = .5f) {
    for (int k = 0; k < n; k++) {
      const float t = off + TAU * k / n, e = TAU / n * share;
      poly(c, {{x, y}, {x + cosf(t) * r, y + sinf(t) * r}, {x + cosf(t + e) * r, y + sinf(t + e) * r}}, a);
    }
  }
  void star(unsigned c, float x, float y, float r, int n = 5, float in = .42f, float rot = PI * .5f) {
    std::vector<vec2> q;
    for (int i = 0; i < n * 2; i++) {
      const float t = rot + PI * i / n, k = i & 1 ? r * in : r;
      q.push_back({x + cosf(t) * k, y + sinf(t) * k});
    }
    poly(c, q);
  }

  // ---- an alphabet of its own ----
  // Few typefaces are the same on every computer. This one is drawn: letters as lines in a square of 16 x 16, to be given any width and any weight, also one for upright
  // strokes and another for level ones. "-" goes straight from pair to pair, "o" is an arc: middle, radii, start and length in eighths of a turn (capitals: clockwise).
  struct Glyph {
    float w;
    const char *s;
  };
  static Glyph glyph(char c) {
    switch (c) {
      case 'A': return {1, "-aaiqqa -dfnf"};
      case 'B': return {.82f, "-aaaq -aqjq -aiki -aaka ojmgege okegege"};
      case 'C': return {.95f, "oiiiibg"};
      case 'D': return {.95f, "-aaaq -aqgq -aaga ogikige"};
      case 'E': return {.72f, "-qqaqaaqa -aini"};
      case 'F': return {.70f, "-qqaqaa -aini"};
      case 'G': return {1, "oiiiibh -qiji"};
      case 'H': return {.90f, "-aaaq -qaqq -aiqi"};
      case 'I': return {.08f, "-iaiq"};
      case 'J': return {.62f, "-qqqf oififaE"};
      case 'K': return {.86f, "-aaaq -pqag -gkqa"};
      case 'L': return {.68f, "-aqaaqa"};
      case 'M': return {1.10f, "-aaaqieqqqa"};
      case 'N': return {.92f, "-aaaqqaqq"};
      case 'O': return {1.06f, "oiiiiai"};
      case 'P': return {.80f, "-aaaq -aqjq -aiji ojmhege"};
      case 'Q': return {1.06f, "oiiiiai -kfqa"};
      case 'R': return {.84f, "-aaaq -aqjq -aiji ojmhege -iiqa"};
      case 'S': return {.78f, "oimhebf oieiecF"};
      case 'T': return {.82f, "-aqqq -iqia"};
      case 'U': return {.88f, "-aqah -qhqq oihihee"};
      case 'V': return {.96f, "-aqiaqq"};
      case 'W': return {1.34f, "-aqeaimmaqq"};
      case 'X': return {.90f, "-aaqq -aqqa"};
      case 'Y': return {.90f, "-aqihqq -ihia"};
      case 'Z': return {.80f, "-aqqqaaqa"};
      case '0': return {.80f, "oiiiiai"};
      case '1': return {.34f, "-anqqqa"};
      case '2': return {.74f, "oilhfeF -nhaaqa"};
      case '3': return {.72f, "oimhedF oieiecF"};
      case '4': return {.84f, "-mamqafqf"};
      case '5': return {.74f, "-oqdqci oifigdG"};
      case '6': return {.78f, "oififai ooiogcc"};
      case '7': return {.72f, "-aqqqfa"};
      case '8': return {.76f, "oimheai oieieai"};
      case '9': return {.78f, "oilifai oaioiaC"};
      case '-': return {.36f, "-aiqi"};
      case '\'': return {.05f, "-iqil"};
      case '.': return {.05f, "."};
      case ',': return {.05f, "."};
      case '!': return {.05f, ". -iqif"};
      case '?': return {.62f, ". oimheeF -ihif"};
    }
    return {.30f, ""};
  }
  static float closer(char a, char b) {  // pairs that would seem to stand too far apart: an open side next to a round one
    auto in = [](char c, const char *s) { return c && strchr(s, c); };
    return (in(a, "FPTVWY") && in(b, "AOCGQSJ")) || (in(a, "AOCGQSDL") && in(b, "TVWY")) ? .09f : 0;
  }
  static float typed(const std::string &s, float h, Lettering f) {
    float W = 0;
    for (size_t i = 0; i < s.size(); i++) W += (glyph(s[i]).w * f.wide + f.gap + f.up - closer(s[i], i + 1 < s.size() ? s[i + 1] : 0)) * h;
    return W - (f.gap + f.up) * h;
  }
  // y: the foot of the letters, h: from there to the top of their strokes' middle lines. most: no wider than this
  float type(const std::string &s, float x, float y, float h, unsigned c, Lettering f = {}, int align = -1, float most = 1e9f) {
    float W = typed(s, h, f);
    if (W > most) {
      const float ink = (s.size() - 1) * f.up * h, k = std::max(.35f, (most - ink) / (W - ink));  // the strokes stay as they are
      f.wide *= k, f.gap *= k;
      W = typed(s, h, f);
    }
    x -= align < 0 ? 0 : align > 0 ? W : W * .5f;
    const float x0 = x;
    for (size_t n = 0; n < s.size(); n++) {
      const char l = s[n];
      const Glyph q = glyph(l);
      const float w_ = q.w * f.wide * h;
      auto at = [&](float a, float b) { return vec2{x + a / 16 * w_, y + b / 16 * h}; };
      auto weight = [&](vec2 d) { return lerp(f.level, f.up, fabsf(d.y)) * h; };
      const float dot_ = std::min(f.up, f.level) * h * .5f, big = std::max(f.up, f.level) * h * .5f;
      for (const char *p = q.s; *p; p++) {
        if (*p == ' ') continue;
        if (*p == '.') {
          disc(c, x + w_ * .5f, y - f.level * h * .5f + big * 1.1f, big * 1.15f);
          if (l == ',') line(c, x + w_ * .5f + big * .5f, y - f.level * h * .5f + big, x + w_ * .5f - big * .5f, y - f.level * h * .5f - big * 1.4f, big * 1.1f);
        } else if (*p == '-') {
          std::vector<vec2> v;
          for (p++; *p && *p != ' '; p += 2) v.push_back(at(p[0] - 'a', p[1] - 'a'));
          p--;
          if (!f.round)  // cut off square: then what ends at the top or the foot goes as far as a level stroke there would
            for (int e = 0; e < 2; e++) {
              vec2 &a = e ? v.back() : v[0];
              const vec2 d = norm(a - (e ? v[v.size() - 2] : v[1]));
              if (fabsf(d.y) > .3f && (a.y < y + .1f || a.y > y + h - .1f)) a = a + d * (f.level * h * .5f / fabsf(d.y));
            }
          for (size_t i = 0; i + 1 < v.size(); i++) {
            const vec2 d = norm(v[i + 1] - v[i]), n = vec2{-d.y, d.x} * (weight(d) * .5f);
            const vec2 o = d * .6f;  // laps a little over what it joins, or a hair of the ground shows there
            poly(c, {v[i] + n - o, v[i + 1] + n + o, v[i + 1] - n + o, v[i] - n - o});
            if (f.round || i) disc(c, v[i].x, v[i].y, f.round && f.up == f.level ? weight(d) * .5f : dot_);
          }
          if (f.round) disc(c, v.back().x, v.back().y, dot_);
        } else {
          const vec2 m = at(p[1] - 'a', p[2] - 'a');
          const float rx = (p[3] - 'a') / 16.f * w_, ry = (p[4] - 'a') / 16.f * h, a0 = (p[5] - 'a') * PI * .25f, n = (p[6] >= 'a' ? p[6] - 'a' : 'A' - p[6]) * PI * .25f;
          std::vector<vec2> v;
          const int k = std::max(8, (int)(fabsf(n) * 9));
          const bool ring_ = fabsf(n) > 6.2f;
          for (int i = 0; i <= k; i++) v.push_back(m + vec2{cosf(a0 + n * i / k) * rx, sinf(a0 + n * i / k) * ry});
          if (ring_) v.push_back(v[1]);
          ribbon(c, v, [&](float, vec2 d) { return weight(d); });
          if (f.round && !ring_) disc(c, v[0].x, v[0].y, dot_), disc(c, v.back().x, v.back().y, dot_);
          p += 6;
        }
      }
      x += w_ + (f.gap + f.up - closer(l, n + 1 < s.size() ? s[n + 1] : 0)) * h;
    }
    return x - x0 - (f.gap + f.up) * h;
  }
};

#define EUR "\xE2\x82\xAC"
struct Posters {
  typedef Bill &B;
  typedef Bill::Line Line_;

  // ---- the big ones, 1024 x 768 ----
  static void linen(B p) {  // a skier on a mountain of sheets
    p.all(0xd63026);
    for (int k = 0; k < 13; k++) {  // folded and piled up, each set back a little further
      const float y = -14 + k * 47.f, x = 60 + k * 58.f + 9 * sinf(k * 2.3f);
      const unsigned c = k % 3 == 0 ? 0xffffff : k % 3 == 1 ? 0xf1efe6 : 0xe3ecf0;
      p.slab(c, x, y, 1100, 45, 22);
      for (int j = 1; j < 3; j++) p.brush(0xc3ced4, {{1040, y + j * 15.f}, {x + 26, y + j * 15.f}}, 2.2f);
      p.brush(0xb9c4cb, {{1040, y - 1}, {x + 18, y - 1}}, 3);
    }
    // the uppermost has slipped and lies over the others like snow
    p.blob(0xffffff, {{1060, 640, 1}, {930, 632}, {850, 588}, {770, 505}, {662, 430}, {560, 330}, {430, 262}, {330, 170}, {190, 122}, {60, 40}, {20, -20, 1}, {150, -20, 1}, {250, 60}, {380, 110}, {500, 180}, {600, 268}, {700, 352}, {800, 420}, {900, 500}, {1060, 560, 1}});
    for (float t : {0.f, 1.f, 2.f}) p.brush(0xcfdade, {{930 - t * 20, 606 - t * 26}, {820 - t * 10, 515 - t * 22}, {690, 410 - t * 16}, {560 + t * 10, 296 - t * 6}, {430 + t * 14, 222 - t * 14}}, 5, 1);
    p.brush(0xbccbd2, {{545, 317}, {640, 398}, {760, 482}, {850, 566}, {960, 622}}, 3.5f, 2.5f);  // his track
    p.brush(0xbccbd2, {{552, 306}, {648, 388}, {768, 472}, {858, 555}, {966, 610}}, 3.5f, 2.5f);
    p.put(452, 262, 1.15f, .62f, [&] {
      p.brush(0x16202a, {{-78, -6}, {60, -6}, {84, 4}}, 7);
      p.brush(0x16202a, {{-66, -16}, {72, -16}, {96, -6}}, 7);
      p.brush(0x16202a, {{0, -4, 1}, {24, 26, 1}, {-14, 42, 1}}, 17, 19);
      p.blob(0x1e6fb0, {{-26, 36}, {-12, 58}, {24, 88}, {44, 92}, {48, 76}, {26, 56}, {2, 32}});
      p.disc(0xf2c49a, 56, 100, 12);
      p.blob(0xf5c21c, {{44, 104}, {54, 116}, {68, 108}, {66, 102}});
      p.brush(0xf5c21c, {{46, 90}, {20, 98}, {-6, 92}, {-30, 104}}, 9, 5);
      p.brush(0x1e6fb0, {{34, 80}, {50, 58}, {68, 60}}, 11, 9);
      p.brush(0x16202a, {{68, 62}, {-22, 14}}, 3);
    }, -1);
    p.type("WHITE", 56, 596, 104, 0xffffff, {.92f, .26f, .26f, .14f, false});
    p.type("SALE", 56, 440, 104, 0xffffff, {.92f, .26f, .26f, .14f, false});
    p.text("from 4 November", F_ROCK, 32, 44, 376, 0xffffff, 380, -1);
    p.text("fresh powder, 2nd floor", F_ROCK, 20, 44, 336, 0xffd9c8, 330, -1);
    p.slab(0xd63026, 640, 34, 350, 92, 8);
    p.text("AU BEAU MARRONNIER", F_COPPER, 27, 815, 90, 0xffffff, 318);
    p.text("department store - boulevard Haussmann", F_HELV, 16, 815, 56, 0xffffff, 318);
  }
  static void umbrellas(B p) {  // one of them is no umbrella
    p.all(0x8d9aa3);
    Rng r(5);
    for (int i = 0; i < 150; i++) {
      const float x = r.r(-40, 1060), y = r.r(180, 800), l = r.r(26, 60);
      p.line(0xb3bec5, x, y, x - l * .28f, y - l, 2);
    }
    auto brolly = [&](float x, float y, float s, unsigned c, unsigned rib, bool sun) {
      p.put(x, y, s, sun ? -.10f : sinf(x) * .08f, [&] {
        p.line(sun ? 0xffffff : 0x3a4148, 0, 0, 0, -230, sun ? 8 : 6);
        const int n = 6;
        std::vector<vec2> q;
        for (int i = 0; i <= 40; i++) q.push_back({cosf(PI * i / 40) * 130, sinf(PI * i / 40) * 108});
        for (int k = 0; k < n; k++)  // the lower edge hangs from rib to rib
          for (int j = 1; j <= 8; j++) q.push_back({-130 + (k + j / 8.f) * 260 / n, 13 * sinf(PI * j / 8)});
        p.poly(c, q);
        if (sun)
          for (int k = 0; k < n; k += 2) {
            std::vector<vec2> z;
            const float a = -130 + k * 260.f / n, b = a + 260.f / n;
            for (int j = 0; j <= 12; j++) z.push_back({a * cosf(j / 12.f * PI * .5f), sinf(j / 12.f * PI * .5f) * 108});
            for (int j = 12; j >= 0; j--) z.push_back({b * cosf(j / 12.f * PI * .5f), sinf(j / 12.f * PI * .5f) * 108});
            for (int j = 7; j > 0; j--) z.push_back({a + j / 8.f * 260 / n, 13 * sinf(PI * j / 8)});
            p.poly(rib, z);
          }
        else
          for (int k = 1; k < n; k++) {
            Line_ l;
            const float a = -130 + k * 260.f / n;
            for (int j = 0; j <= 6; j++) l.push_back({a * cosf(j / 6.f * PI * .5f), sinf(j / 6.f * PI * .5f) * 107});
            p.brush(rib, l, 2.5f, 1.5f);
          }
        p.brush(sun ? 0xffffff : 0x3a4148, {{0, 106}, {0, 124}}, 7);
      });
    };
    static const unsigned G[] = {0x2b3137, 0x3a424a, 0x23282d, 0x454f58, 0x30383f};
    for (int k = 0; k < 6; k++) brolly(20 + k * 200.f, 268 + 14 * sinf(k * 2.f), .92f, G[(k + 3) % 5], 0x59646e, false);
    for (int k = 0; k < 5; k++)
      if (k != 3) brolly(90 + k * 212.f, 152 + 12 * sinf(k * 3.f), 1.08f, G[k % 5], 0x59646e, false);
    p.glow(0xffe9a0, 726, 300, 250, .55f);
    brolly(724, 232, 1.42f, 0xf6b414, 0xe8431f, true);
    for (int k = 0; k < 6; k++)
      if (k != 3 && k != 4) brolly(-10 + k * 214.f, 26 + 10 * sinf(k * 5.f), 1.16f, G[(k + 1) % 5], 0x59646e, false);
    brolly(560, -6, 1.1f, G[2], 0x59646e, false), brolly(880, 6, 1.12f, G[4], 0x59646e, false);
    p.text("Somebody here has", F_BRUSH, 62, 52, 706, 0xffffff, 640, -1);
    p.text("already booked.", F_BRUSH, 62, 52, 632, 0xffffff, 640, -1);
    p.disc(0xe8431f, 884, 628, 112);
    p.text("FARO", F_FUTURA, 44, 884, 676, 0xffffff, 170);
    p.text("69 " EUR, F_FUTURA, 86, 884, 616, 0xffffff, 190);
    p.text("one way, taxes in", F_HELV, 17, 884, 562, 0xffffff, 160);
    p.poly(0xffffff, {{52, 562}, {92, 584}, {84, 566}, {126, 578}, {90, 552}, {76, 540}, {80, 558}});  // a swallow
    p.text("HIRONDELLE AIR", F_COND, 34, 140, 564, 0xffffff, 300, -1);
  }
  static void coins(B p) {  // the first Christmas with the new money
    p.fade(0x0a2f28, 0x14523f, 0, 768);
    Rng r(9);
    for (int i = 0; i < 90; i++) p.disc(0xdfeee4, r.r(0, 1024), r.r(0, 768), r.r(1.5f, 4.5f), -1, .75f);
    auto coin = [&](float x, float y, float R, int k) {
      const unsigned rim = k % 3 == 0 ? 0xd9dce0 : 0xe8b53a, in = k % 3 == 0 ? 0xe8b53a : k % 3 == 1 ? 0xd9dce0 : 0xe8b53a, ink = k % 3 == 1 ? 0x8b9097 : 0x9a6a12;
      p.disc(0x07231d, x + 4, y - 6, R + 1, -1, .55f);
      p.disc(rim, x, y, R), p.disc(in, x, y, R * .74f);
      p.ring(ink, x, y, R * .74f, 1.6f), p.ring(Bill::mix(rim, 0x4a3208, .35f), x, y, R - 1.5f, 2.5f);
      static const char *const V[] = {"1", "2", "50", "1", "20", "10"};
      p.text(V[k % 6], F_FUTURA, R * (k % 6 == 2 || k % 6 > 3 ? .84f : 1.15f), x, y, ink, R * 1.2f);
      p.disc(0xffffff, x - R * .5f, y + R * .56f, R * .13f, R * .07f, .8f);
    };
    int k = 0;
    for (int row = 0; row < 7; row++)
      for (int i = 0; i <= row; i++, k++) coin(250 + (i - row * .5f) * 64, 588 - row * 60, 35, k * 5 + row);
    p.slab(0x6b3f22, 226, 96, 48, 100, 4);
    for (int j = 0; j < 4; j++) p.slab(j & 1 ? 0xd59a2a : 0xe8b53a, 184 - j % 2 * 5, 32 + j * 17.f, 132, 16, 6);
    p.glow(0xfff0b0, 250, 664, 100, .5f);
    p.star(0xffe27a, 250, 660, 50), p.star(0xfff6cf, 250, 660, 24);
    p.type("OUR FIRST", 520, 590, 58, 0xf4efe0, {.86f, .17f, .17f, .12f}, -1, 440);
    p.type("CHRISTMAS", 520, 480, 58, 0xf4efe0, {.86f, .17f, .17f, .12f}, -1, 440);
    p.type("IN EUROS", 520, 370, 58, 0xf5c342, {.86f, .17f, .17f, .12f}, -1, 440);
    p.text("Bring small change.", F_BRUSH, 44, 512, 288, 0xf4efe0, 450, -1);
    p.fill(0xe0392b, 512, 78, 460, 146);
    p.text("CHRISTMAS MARKET", F_COND, 45, 742, 188, 0xffffff, 420);
    p.text("120 stalls on the Place de la Nation", F_HELV, 22, 742, 142, 0xffffff, 420);
    p.text("30 November to 24 December - mulled wine 2 " EUR, F_HELV, 18, 742, 108, 0xffffff, 420);
  }
  static void parrot(B p) {  // a telephone with a screen in colour; all the rest of the world is grey
    p.fade(0x8a9093, 0x9ea4a8, 0, 768);
    Rng r(3);
    for (int i = 0; i < 17; i++) {  // a grey town
      const float x = i * 64 - 20.f, h = 120 + r.r(0, 130);
      p.fill(i % 2 ? 0x7d8386 : 0x73797d, x, 0, 66, h);
      for (int a = 0; a < 3; a++)
        for (int b = 0; b < 8; b++)
          if (b * 26 + 40 < h && r.chance(.8f)) p.fill(0x8f9598, x + 9 + a * 18, h - 28 - b * 26, 9, 15);
    }
    p.put(520, 372, 1.12f, -.16f, [&] {
      p.slab(0x34393d, -128, -322, 262, 640, 62, .35f);
      p.slab(0x2a2e31, 74, 270, 34, 110, 12);
      p.slab(0x50565a, -132, -312, 262, 640, 60), p.slab(0xe9ebec, -124, -304, 246, 624, 54), p.slab(0xd3d6d8, -112, -292, 222, 600, 46);
      p.slab(0x2a2e31, -100, 22, 198, 246, 16);
      p.fill(0x35b7e8, -88, 34, 174, 222);
      p.fill(0x8fdcf5, -88, 34, 174, 60);
      p.text("BUZZLINE", F_HELV, 25, 0, 288, 0x50565a, 180);
      for (int y = 0; y < 4; y++)
        for (int x = -1; x < 2; x++) {
          static const char *const K[] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "*", "0", "#"};
          p.slab(0xf6f7f8, x * 66 - 28, -92 - y * 54, 56, 38, 17), p.text(K[y * 3 + x + 1], F_HELV, 24, x * 66, -73 - y * 54, 0x50565a);
        }
      p.slab(0xb9bdc0, -28, -32, 56, 36, 18), p.slab(0x7f8689, -94, -28, 44, 26, 13), p.slab(0x7f8689, 50, -28, 44, 26, 13);
    });
    p.put(536, 520, 1.02f, 0, [&] {  // too big for the screen
      p.blob(0x1d57c9, {{-46, -96}, {-88, -230}, {-120, -330}, {-104, -334}, {-62, -250}, {-14, -120}});
      p.blob(0xf0b41a, {{-34, -96}, {-60, -240}, {-78, -368}, {-60, -368}, {-34, -250}, {6, -110}});
      p.blob(0xd81f2a, {{-10, -90}, {-22, -240}, {-34, -330}, {-18, -330}, {0, -240}, {26, -100}});
      p.blob(0xe0202c, {{-60, -100}, {-84, 0}, {-62, 92}, {0, 142}, {66, 128}, {92, 74}, {76, 0}, {40, -90}, {-10, -130}});
      p.blob(0xf6bd1c, {{-70, 30}, {-98, -40}, {-84, -140}, {-52, -186}, {-32, -120}, {-10, -40}, {-26, 30}});
      p.blob(0x1c9e4b, {{-76, -6}, {-104, -80}, {-92, -176}, {-58, -226}, {-46, -150}, {-28, -76}, {-40, -14}});
      p.blob(0x1d57c9, {{-86, -60}, {-112, -140}, {-98, -228}, {-66, -276}, {-60, -190}, {-52, -110}});
      p.blob(0xfaf6ea, {{34, 116}, {78, 118}, {96, 80}, {78, 48}, {42, 56}, {24, 88}});
      p.blob(0x24282c, {{82, 118, 1}, {128, 106}, {140, 58}, {122, 14, 1}, {112, 48}, {84, 62, 1}});
      p.blob(0x4a5056, {{84, 60, 1}, {106, 52}, {104, 30, 1}, {88, 40}});
      p.disc(0x1a1a1a, 62, 92, 10), p.disc(0xffffff, 65, 96, 3.5f);
      for (int i = 0; i < 3; i++) p.brush(0xd81f2a, {{44.f + i * 9, 70.f - i * 3}, {60.f + i * 8, 66.f - i * 3}}, 2);
      p.brush(0x3a3f43, {{-8, -128}, {-6, -146}, {8, -152}}, 9, 5), p.brush(0x3a3f43, {{22, -112}, {26, -134}, {42, -138}}, 9, 5);
    });
    p.type("NOW", 48, 560, 104, 0xffffff, {1.0f, .15f, .15f, .10f}, -1, 330);
    p.type("IN", 48, 400, 104, 0xffffff, {1.0f, .15f, .15f, .10f});
    static const unsigned C[] = {0xe0202c, 0xf57f17, 0xf6bd1c, 0x1c9e4b, 0x1d57c9, 0x8e2fa8};
    const char *w = "COLOUR";
    float x = 684;
    for (int i = 0; i < 6; i++) {
      const char l[2] = {w[i], 0};
      if (i == 3) x = 684;
      x += p.type(l, x, i < 3 ? 300 : 158, 100, C[i], {.80f, .22f, .22f, 0}) + 38;
    }
    p.fill(0x2a2e31, 0, 0, 1024, 84);
    p.text("The B12.  4,096 colours, 40 ring tones, one parrot.", F_HELV, 27, 40, 42, 0xffffff, 700, -1);
    p.text("149 " EUR, F_FUTURA, 52, 984, 42, 0xf6bd1c, 200, 1);
  }
  static void hare(B p) {  // a cable drawn as one line, and it runs
    p.all(0xf2661a);
    const float w = 13;
    p.brush(0xffffff, {{-20, 232}, {60, 252}, {110, 300}, {92, 352}, {48, 334}, {64, 280}, {150, 262}, {196, 330}, {176, 376}, {204, 404}, {244, 396}, {262, 420},
                       {330, 470}, {440, 492}, {560, 486}, {640, 520}, {700, 566}, {690, 600}, {600, 636}, {520, 672}, {500, 698}, {560, 706}, {650, 676}, {716, 632},
                       {704, 664}, {650, 716}, {680, 736}, {740, 690}, {764, 632}, {812, 612}, {850, 572}, {842, 548}, {796, 540}, {752, 520}, {752, 482}, {800, 440},
                       {880, 420}, {968, 424}, {984, 404}, {952, 390}, {860, 386}, {760, 398}, {690, 414}, {742, 368}, {820, 330}, {822, 308}, {780, 312}, {690, 358},
                       {600, 398}, {480, 392}, {410, 372}, {350, 310}, {250, 262}, {214, 222}, {190, 226}, {206, 268}, {290, 330}, {318, 392}, {352, 420}, {420, 424}}, w);
    p.disc(0xffffff, 796, 584, 9);
    p.put(436, 426, 1, .05f, [&] { p.slab(0xffffff, -6, -17, 46, 34, 7), p.fill(0xffffff, 40, 6, 20, 6), p.fill(0xffffff, 40, -12, 20, 6); });
    p.type("THE INTERNET,", 48, 126, 46, 0x2a1206, {.92f, .19f, .19f, .10f});
    p.type("MINUS THE WAIT.", 48, 48, 46, 0xffffff, {.92f, .19f, .19f, .10f});
    p.slab(0x2a1206, 748, 36, 240, 158, 14);
    p.text("LIEVRE", F_FUTURA, 40, 868, 160, 0xffffff, 206);
    p.text("cable, 512K, day and night", F_HELV, 16, 868, 126, 0xffc7a0, 212);
    p.text("35 " EUR, F_FUTURA, 50, 868, 84, 0xffffff, 200);
    p.text("a month, and the telephone stays free", F_HELV, 12, 868, 52, 0xffc7a0, 218);
  }
  static void painter(B p) {  // an exhibition: the picture, and quiet type beside it
    p.all(0xf4eee0);
    p.within(0, 0, 610, 768, [&] {  // a woman at the window of a cafe, all in flat planes
      p.fill(0xf2b632, 0, 0, 610, 768);
      p.poly(0xf7cf5a, {{0, 768}, {0, 300}, {240, 768}}), p.poly(0xe89a24, {{610, 768}, {430, 768}, {610, 420}});
      p.fill(0x2f7f86, 52, 384, 168, 384), p.fill(0x86c1b0, 66, 398, 66, 370), p.fill(0xa8d4bd, 140, 398, 66, 370);
      p.poly(0xd9542b, {{66, 398}, {132, 398}, {132, 520}, {100, 560}, {66, 516}}), p.poly(0x274a63, {{140, 398}, {206, 398}, {206, 470}, {140, 500}});
      p.blob(0x1f2b45, {{128, 60, 1}, {150, 210}, {214, 290}, {300, 316}, {402, 306}, {490, 262}, {540, 170}, {560, 60, 1}});  // the coat
      p.blob(0x2f4670, {{128, 60, 1}, {150, 210}, {214, 290}, {290, 312}, {262, 180}, {280, 60, 1}});
      p.blob(0xd9a27e, {{286, 344}, {282, 300}, {330, 254}, {384, 300}, {392, 366}});                                          // neck
      p.blob(0xb06f5a, {{338, 356}, {330, 254}, {384, 300}, {392, 366}});
      p.blob(0x3a1f24, {{222, 556}, {204, 440}, {232, 352}, {292, 330}, {404, 340}, {452, 410}, {444, 550}, {330, 630}});    // hair
      p.blob(0xf0c79c, {{250, 540, 1}, {244, 450}, {264, 376}, {316, 326, 1}, {330, 330, 1}, {338, 470, 1}, {330, 560, 1}});  // the lit half of her face
      p.blob(0x6f9a86, {{330, 560, 1}, {338, 470, 1}, {330, 330, 1}, {318, 326, 1}, {376, 366}, {414, 440}, {412, 540, 1}});  // the other, green
      p.poly(0xe5ae83, {{330, 540}, {306, 424}, {338, 414}, {344, 470}});
      p.poly(0x4d7566, {{338, 414}, {356, 426}, {336, 500}});
      p.blob(0xfaf3e2, {{262, 478, 1}, {284, 496}, {312, 482, 1}, {288, 470}}), p.disc(0x1f2b45, 288, 484, 11);
      p.blob(0xdce8d8, {{352, 482, 1}, {376, 498}, {400, 482, 1}, {376, 470}}), p.disc(0x1f2b45, 376, 484, 11);
      p.brush(0x3a1f24, {{252, 502}, {278, 520}, {314, 518}}, 9, 4), p.brush(0x24382f, {{350, 518}, {384, 522}, {410, 502}}, 9, 4);
      p.blob(0xc3262f, {{296, 384, 1}, {318, 396}, {331, 390, 1}, {344, 396}, {364, 384, 1}, {332, 366}});
      p.brush(0x7a1620, {{298, 384}, {330, 382}, {362, 384}}, 3);
      p.blob(0xd9542b, {{168, 560}, {250, 596}, {340, 600}, {440, 582}, {506, 540}, {500, 566}, {436, 612}, {430, 690}, {330, 730}, {246, 706}, {232, 622}});  // the hat
      p.blob(0xf08a4a, {{246, 706}, {232, 622}, {300, 612}, {310, 724}});
      p.blob(0x1f2b45, {{234, 634}, {330, 644}, {430, 626}, {432, 604}, {336, 612}, {238, 606}});
      p.fill(0x7d2b32, 0, 0, 610, 128), p.poly(0x9d3a3a, {{0, 128}, {610, 128}, {610, 104}, {0, 70}});
      p.disc(0xf4eee0, 176, 104, 92, 24), p.disc(0xc9d6cf, 176, 106, 60, 14);  // her cup
      p.blob(0xffffff, {{124, 186, 1}, {228, 186, 1}, {218, 130}, {196, 108, 1}, {156, 108, 1}, {134, 130}}), p.disc(0x5a2f1e, 176, 184, 50, 11);
      p.brush(0xffffff, {{222, 172}, {252, 166}, {244, 138}, {212, 136}}, 9);
      p.blob(0xf0c79c, {{300, 60, 1}, {296, 120}, {254, 158}, {226, 168}, {222, 152}, {246, 128}, {244, 60, 1}});
      p.poly(0x1f2b45, {{232, 92}, {312, 84}, {366, -10}, {252, -10}}), p.poly(0x2f4670, {{232, 92}, {258, 89}, {286, -10}, {252, -10}});  // her sleeve
      p.brush(0xf7e3a8, {{160, 214}, {150, 250}, {172, 286}, {158, 330}}, 7, 2), p.brush(0xf7e3a8, {{190, 214}, {200, 246}, {182, 280}, {196, 312}}, 7, 2);
      p.text("T. Wask 1919", F_BRUSH, 19, 520, 26, 0xf2b632, 200);
    });
    p.type("TEODOR", 654, 636, 54, 0x1f2b45, {.96f, .15f, .035f, .14f, false}, -1, 330);
    p.type("WASK", 654, 546, 54, 0x1f2b45, {.96f, .15f, .035f, .14f, false}, -1, 330);
    p.fill(0xd9542b, 648, 506, 330, 5);
    p.text("The Yellow Hours", F_BRUSH, 35, 648, 466, 0xd9542b, 334, -1);
    p.text("Paintings 1908 - 1931", F_ROCK, 24, 648, 420, 0x1f2b45, 330, -1);
    p.text("9 October 2002", F_ROCK, 30, 648, 306, 0x1f2b45, 330, -1);
    p.text("to 20 January 2003", F_ROCK, 30, 648, 266, 0x1f2b45, 330, -1);
    p.fill(0x1f2b45, 648, 176, 330, 2);
    p.text("MUSEE DES QUAIS", F_COPPER, 30, 648, 146, 0x1f2b45, 330, -1);
    p.text("quai Voltaire", F_ROCK, 20, 648, 112, 0x1f2b45, 330, -1);
    p.text("10 to 18, Thursdays to 21.45, closed on Tuesdays", F_HELV, 15, 648, 62, 0x6b6a62, 330, -1);
    p.text("7 " EUR ", first Sunday of the month free", F_HELV, 15, 648, 40, 0x6b6a62, 330, -1);
  }
  static void wardrobe(B p) {  // a farce on the boulevards
    p.all(0xf3c22b);
    for (int i = 0; i < 16; i += 2) p.fill(0xefb61a, i * 64.f, 0, 64, 768);  // wallpaper
    for (int j = 0; j < 9; j++)
      for (int i = 0; i < 16; i++) p.put(i * 64 + 32.f, j * 92 + (i & 1 ? 46 : 0) + 20.f, .42f, 0, [&] { p.star(0xe2a312, 0, 20, 22, 4, .5f), p.brush(0xe2a312, {{0, 10}, {4, -20}}, 5, 2); });
    p.fill(0x9c3f2a, 0, 0, 1024, 92), p.fill(0x7d2f1f, 0, 86, 1024, 8);
    p.blob(0x000000, {{560, 40}, {760, 24}, {1000, 40}, {1000, 74}, {560, 74}}, .22f);
    p.slab(0x1b4a44, 556, 60, 408, 606, 8);  // the wardrobe
    p.poly(0x256059, {{536, 660}, {984, 660}, {964, 704}, {760, 742}, {556, 704}}), p.fill(0x123530, 536, 650, 448, 12);
    p.disc(0xf3c22b, 760, 694, 15), p.star(0x256059, 760, 694, 11, 6);
    p.fill(0x0b1614, 584, 96, 352, 536);
    p.fill(0x1b4a44, 536, 42, 448, 40);
    for (float x : {566.f, 930.f}) p.fill(0x123530, x, 18, 28, 26);
    p.line(0x6b7f7a, 590, 606, 930, 606, 6);  // clothes on the rail
    static const unsigned C[] = {0xc22f3c, 0x3f6fa8, 0xe8dcc0, 0x7a4a8a};
    for (int k = 0; k < 4; k++) p.blob(k == 1 ? 0x2f5682 : C[k], {{842.f + k * 26, 600, 1}, {866.f + k * 26, 560}, {870.f + k * 26, 300, 1}, {836.f + k * 26, 300, 1}, {824.f + k * 26, 560}});
    p.blob(0xf0c09a, {{690, 480}, {700, 540}, {742, 566}, {788, 546}, {800, 486}, {782, 430}, {744, 410}, {706, 432}});  // him
    p.blob(0x3a2418, {{686, 500}, {694, 562}, {744, 588}, {802, 562}, {806, 500}, {790, 536}, {744, 552}, {702, 536}});
    p.disc(0xffffff, 722, 496, 21, 24), p.disc(0xffffff, 770, 496, 21, 24), p.disc(0x111111, 714, 494, 9), p.disc(0x111111, 762, 494, 9);
    p.brush(0x3a2418, {{700, 530}, {718, 540}, {734, 532}}, 7, 5), p.brush(0x3a2418, {{758, 532}, {774, 540}, {790, 528}}, 7, 5);
    p.blob(0xe39a78, {{744, 492}, {732, 456}, {746, 448}, {758, 458}});
    p.blob(0x3a2418, {{745, 446}, {716, 432}, {700, 444}, {712, 428}, {745, 436}, {778, 428}, {790, 444}, {774, 432}});
    p.disc(0x7a1f1f, 746, 424, 9, 7);
    p.blob(0xf7f3e8, {{690, 412}, {660, 380}, {650, 200, 1}, {846, 200, 1}, {838, 380}, {800, 412}, {746, 398}});  // in his shirt
    for (float y : {350.f, 300.f, 250.f}) p.disc(0xc9c2b0, 746, y, 5);
    p.blob(0xc22f3c, {{746, 404}, {716, 420}, {716, 388}}), p.blob(0xc22f3c, {{746, 404}, {776, 420}, {776, 388}}), p.disc(0x8e1c28, 746, 404, 8);
    for (int i = 0; i < 7; i++) p.fill(i & 1 ? 0xffffff : 0xe2566a, 672 + i * 21.f, 158, 21, 48);
    p.brush(0xf0c09a, {{700, 160}, {698, 112}}, 24, 20), p.brush(0xf0c09a, {{790, 160}, {792, 112}}, 24, 20);
    p.blob(0x14181c, {{686, 120}, {712, 120}, {712, 100}, {660, 94}, {664, 108}}), p.blob(0x14181c, {{780, 120}, {806, 120}, {806, 100}, {754, 94}, {758, 108}});
    p.poly(0x256059, {{584, 632}, {584, 96}, {488, 40}, {488, 668}}), p.poly(0x123530, {{572, 600}, {572, 384}, {504, 366}, {504, 622}}), p.poly(0x123530, {{572, 350}, {572, 128}, {504, 82}, {504, 334}});  // the open door
    p.poly(0x2f756c, {{568, 596}, {568, 390}, {509, 374}, {509, 614}}), p.poly(0x2f756c, {{568, 344}, {568, 134}, {509, 92}, {509, 328}});
    p.disc(0xf3c22b, 500, 350, 9);
    p.text("The Other", F_BRUSH, 98, 36, 664, 0xb3202c, 420, -1);
    p.text("Husband", F_BRUSH, 98, 36, 556, 0xb3202c, 420, -1);
    p.text("a farce in three acts", F_ROCK, 30, 44, 470, 0x3a2418, 420, -1);
    p.text("and one wardrobe", F_ROCK, 30, 44, 430, 0x3a2418, 420, -1);
    p.slab(0xb3202c, 40, 176, 408, 172, 10);
    p.text("THEATRE DE LA PETITE LUNE", F_COND, 32, 244, 314, 0xffffff, 380);
    p.text("boulevard Poissonniere", F_HELV, 21, 244, 276, 0xffe6a0, 380);
    p.text("every night at 8.30, not on Mondays", F_HELV, 19, 244, 240, 0xffffff, 380);
    p.text("from 14 " EUR, F_FUTURA, 28, 244, 204, 0xffe6a0, 380);
    p.text("\"I laughed until my wife looked at me.\"   a spectator", F_BRUSH, 20, 40, 46, 0xffe6a0, 430, -1);
  }
  static void circus(B p) {
    p.fade(0x1b2f8a, 0x0e1748, 0, 768);
    p.poly(0x3553c4, {{120, 768}, {250, 768}, {800, 150}, {230, 150}}, .55f), p.poly(0x3553c4, {{904, 768}, {774, 768}, {224, 150}, {794, 150}}, .55f);
    Rng r(12);
    for (int i = 0; i < 42; i++) p.star(0xf7d25a, r.r(20, 1004), r.r(330, 700), r.r(4, 12));
    p.disc(0xd9a441, 512, 196, 330, 62), p.disc(0xefc265, 512, 204, 312, 52);  // the ring
    p.disc(0x9a6f20, 512, 176, 130, 20, .5f);
    p.put(54, 20, .895f, 0, [&] {
      std::vector<vec2> q;
      p.disc(0xf4f0e4, 512, 268, 92);
      for (int k = 0; k < 4; k++) {  // stripes round the ball
        const float a = -92 + k * 46.f + 0, b = a + 23;
        q.clear();
        for (int j = 0; j <= 16; j++) q.push_back({512 + a * cosf((j / 8.f - 1) * PI * .5f), 268 + 92 * sinf((j / 8.f - 1) * PI * .5f)});
        for (int j = 16; j >= 0; j--) q.push_back({512 + b * cosf((j / 8.f - 1) * PI * .5f), 268 + 92 * sinf((j / 8.f - 1) * PI * .5f)});
        p.poly(0xd9262c, q);
      }
      p.star(0xf7d25a, 512, 268, 34), p.disc(0xffffff, 474, 316, 14, 9, .6f);
      // the elephant, on one foot
      const unsigned e = 0xb9c3d6, d = 0x8c9ab8, l = 0xd6deea;
      p.blob(d, {{590, 440}, {650, 428}, {694, 392}, {712, 408}, {700, 446}, {640, 480}, {590, 494}});  // a hind leg in the air
      p.disc(l, 704, 402, 20, 13);
      p.blob(d, {{430, 470}, {386, 430}, {336, 432}, {320, 454}, {340, 474}, {390, 496}, {420, 520}});  // and a fore leg
      p.disc(l, 330, 450, 13, 19);
      p.blob(e, {{470, 372}, {468, 350, 1}, {560, 350, 1}, {566, 400}, {622, 430}, {660, 500}, {636, 580}, {560, 618}, {470, 612}, {404, 566}, {404, 500}, {440, 440}});
      p.blob(l, {{474, 364, 1}, {556, 364, 1}, {556, 352, 1}, {472, 352, 1}});
      p.brush(d, {{654, 520}, {700, 548}, {722, 600}, {708, 616}}, 9, 5), p.blob(d, {{700, 612}, {724, 606}, {722, 640}, {700, 636}});
      p.blob(0xd9262c, {{470, 612}, {500, 628}, {566, 622}, {606, 600}, {590, 536}, {530, 520}, {480, 540}}), p.brush(0xf7d25a, {{474, 604}, {486, 546}, {530, 526}, {588, 540}, {602, 594}}, 8);  // the cloth on its back
      p.star(0xf7d25a, 538, 576, 26);
      p.blob(e, {{444, 616}, {400, 640}, {340, 628}, {306, 580}, {312, 528}, {350, 504}, {410, 512}, {452, 552}});  // head
      p.brush(e, {{322, 566}, {278, 548}, {248, 580}, {246, 636}, {272, 668}, {300, 662}}, 46, 17);                // trunk
      for (int i = 0; i < 5; i++) p.brush(d, {{268.f - i * 5, 556.f + i * 17}, {238.f - i * 1, 566.f + i * 18}}, 3);
      p.blob(0xffffff, {{330, 540, 1}, {296, 512}, {262, 512, 1}, {290, 496}, {340, 516, 1}});
      p.blob(d, {{420, 618}, {470, 640}, {506, 600}, {496, 540}, {452, 506}, {424, 540}, {410, 580}}), p.blob(0xe9a9b4, {{432, 604}, {468, 620}, {488, 590}, {478, 546}, {452, 526}, {434, 552}});
      p.disc(0x16205a, 356, 584, 8), p.disc(0xffffff, 353, 587, 3), p.brush(0x16205a, {{342, 600}, {356, 606}, {370, 600}}, 4, 2);
      p.poly(0xf7d25a, {{370, 634}, {424, 636}, {402, 704}}), p.disc(0xd9262c, 402, 704, 11), p.brush(0xd9262c, {{376, 652}, {418, 654}}, 6);
      p.disc(0xf7d25a, 312, 690, 30), p.blob(0xd9262c, {{284, 700}, {312, 706}, {340, 700}, {340, 680}, {312, 686}, {284, 680}}), p.disc(0xffffff, 302, 706, 7, 5);
    });
    for (int k = 0; k < 16; k++) {  // the edge of the tent
      const float x = k * 64.f;
      p.fill(k & 1 ? 0xf4f0e4 : 0xd9262c, x, 726, 64, 42), p.disc(k & 1 ? 0xf4f0e4 : 0xd9262c, x + 32, 728, 32, 26);
    }
    p.fill(0xd9262c, 0, 0, 1024, 146), p.fill(0xf7d25a, 0, 142, 1024, 7);
    p.type("GRAND CIRQUE", 40, 72, 38, 0xf7d25a, {.80f, .30f, .07f, .10f, false}, -1, 420);
    p.type("LUTECE", 988, 44, 72, 0xffffff, {.94f, .30f, .07f, .10f, false}, 1, 460);
    p.text("winter quarters, porte de Champerret", F_ROCK, 22, 34, 34, 0xffffff, 440, -1);
    p.put(872, 480, 1, -.12f, [&] {
      p.star(0xf7d25a, 0, 0, 122, 18, .84f);
      p.text("From 25 October", F_COND, 28, 0, 36, 0xb3141b, 170), p.text("EVERY NIGHT", F_COND, 36, 0, 0, 0x16205a, 180), p.text("AT 8", F_COND, 40, 0, -40, 0x16205a, 170);
    });
  }
  static void film(B p) {  // the taxi of the film that also rides along on the buses
    p.fade(0x16243f, 0x070b16, 250, 768);
    p.fade(0x0a0f1c, 0x101a2e, 0, 250);
    Rng r(21);
    for (int s = 0; s < 2; s++)  // house fronts on both sides, running away to the middle
      for (int k = 0; k < 6; k++) {
        const float a = 512 - (s ? -1 : 1) * (560 - k * 82.f), b = a + (s ? -1 : 1) * 80.f, t0 = 1 - k / 6.4f, t1 = 1 - (k + .92f) / 6.4f, y0 = 262 - t0 * 60, y1 = 262 - t1 * 60, h0 = 300 + 420 * t0, h1 = 300 + 420 * t1;
        p.poly(k & 1 ? 0x0c1424 : 0x0f1a2e, {{a, y0}, {b, y1}, {b, h1}, {a, h0}});
        for (int i = 0; i < 3; i++)
          for (int j = 0; j < 7; j++) {
            if (!r.chance(.30f)) continue;
            const float u = .16f + i * .28f, x = lerp(a, b, u), X = lerp(a, b, u + .13f), f0 = (j + .9f) / 8, f1 = f0 + .065f;
            auto Y = [&](float x_, float f) { const float t = (x_ - a) / (b - a); return lerp(lerp(y0, y1, t), lerp(h0, h1, t), f); };
            p.poly(r.chance(.7f) ? 0xe9b04a : 0x8fb7d8, {{x, Y(x, f0)}, {X, Y(X, f0)}, {X, Y(X, f1)}, {x, Y(x, f1)}}, .85f);
          }
      }
    p.poly(0x2b3a57, {{506, 262}, {518, 262}, {514, 420}, {510, 420}}), p.disc(0xffe9b0, 512, 424, 4);  // far away a tower with its lamp
    p.glow(0xf2b33a, 512, 300, 330, .30f);
    for (int k = 0; k < 46; k++) {  // wet street
      const float y = r.r(4, 236), x = 512 + r.r(-1, 1) * (260 + (236 - y) * 1.3f), l = r.r(20, 110);
      p.fill(r.chance(.6f) ? 0xf2b33a : 0x4a6a9a, x - l, y, 2 * l, r.r(1.5f, 4), r.r(.08f, .3f));
    }
    for (float s : {-1.f, 1.f}) {  // light in the puddles
      for (int k = 0; k < 9; k++) p.disc(0xffe9a8, 512 + s * (150 + k), 168 - k * 17.f, 60 - k * 3.f, 5, .30f - k * .02f);
      p.disc(0xd41e2c, 512 + s * 250, 150, 60, 6, .2f);
    }
    p.disc(0x000000, 512, 190, 258, 22, .8f);
    p.blob(0x050608, {{352, 330}, {388, 420}, {430, 442}, {512, 448}, {594, 442}, {636, 420}, {672, 330}});  // the car from the front
    p.blob(0x5b7391, {{380, 340, 1}, {408, 412}, {440, 426}, {512, 430}, {584, 426}, {616, 412}, {644, 340, 1}});
    p.poly(0x7f97b3, {{470, 429}, {520, 430}, {450, 340}, {396, 340}}, .5f);
    p.blob(0x0b1018, {{560, 340, 1}, {556, 372}, {572, 396}, {594, 394}, {606, 372}, {622, 340, 1}});  // the driver
    p.blob(0x050608, {{302, 200}, {296, 280}, {330, 330}, {400, 348}, {512, 352}, {624, 348}, {694, 330}, {728, 280}, {722, 200}});
    p.blob(0x141c2a, {{338, 322}, {410, 340}, {512, 344}, {614, 340}, {686, 322}, {620, 316}, {512, 312}, {404, 316}});
    for (int k = 0; k < 7; k++) p.fill(0x3d4a5e, 440, 234 + k * 8.f, 144, 3);
    p.slab(0xe8e4d8, 462, 196, 100, 24, 3), p.text("751 PRX 75", F_COND, 20, 512, 208, 0x111111, 92);
    for (float s : {-1.f, 1.f}) p.fill(0x050608, 512 + s * 190 - 26, 172, 52, 40);
    p.slab(0xffd34a, 452, 446, 120, 40, 8), p.text("TAXI", F_FUTURA, 34, 512, 466, 0x141414, 110);
    p.glow(0xffd34a, 512, 466, 120, .16f);
    for (float s : {-1.f, 1.f}) p.glow(0xfff2c8, 512 + s * 152, 272, 190, .5f), p.disc(0xfffbe8, 512 + s * 152, 272, 34);
    // she stands in the light
    p.poly(0x04060a, {{470, 24}, {500, 24}, {380, -20}, {260, -20}}, .5f);
    p.blob(0x04060a, {{452, 30, 1}, {448, 130}, {432, 190}, {442, 262}, {470, 292}, {496, 290}, {520, 262}, {528, 190}, {514, 130}, {506, 30, 1}, {488, 30, 1}, {484, 112}, {474, 112}, {470, 30, 1}});
    p.disc(0x04060a, 483, 312, 19, 22), p.disc(0x04060a, 483, 330, 40, 8), p.blob(0x04060a, {{464, 330}, {468, 352}, {498, 352}, {502, 330}});
    p.brush(0x04060a, {{512, 266}, {534, 210}, {540, 150}}, 14, 9), p.slab(0x04060a, 516, 76, 62, 74, 6), p.brush(0x04060a, {{534, 148}, {547, 160}, {560, 148}}, 5);
    for (int k = 0; k < 130; k++) {
      const float x = r.r(0, 1060), y = r.r(60, 768), l = r.r(14, 40);
      p.line(0xb8cbe4, x, y, x - l * .16f, y - l, 1.2f);
    }
    p.type("MIDNIGHT", 512, 618, 74, 0xffd34a, {1.02f, .10f, .10f, .20f, false}, 0, 900);
    p.type("FARE", 512, 506, 74, 0xffd34a, {1.02f, .10f, .10f, .20f, false}, 0, 900);
    p.text("He kept the meter running.", F_HELV, 25, 512, 734, 0xe8eef8, 700);
    p.text("IRENE VASSAL", F_COND, 30, 40, 92, 0xe8eef8, 220, -1), p.text("TOM BRANDEAU", F_COND, 30, 40, 58, 0xe8eef8, 220, -1);
    p.text("a film by ODILE KERMADEC", F_COND, 20, 40, 26, 0xa8b8d0, 300, -1);
    p.text("IN CINEMAS", F_COND, 30, 984, 78, 0xe8eef8, 300, 1), p.text("16 OCTOBER", F_COND, 46, 984, 38, 0xffd34a, 300, 1);
  }
  static void tongue(B p) {  // how one says "the"
    p.all(0x18a79c);
    for (int j = 0; j < 20; j++)
      for (int i = 0; i < 27; i++) {
        const float x = i * 40 + (j & 1 ? 20 : 0) - 10.f, y = j * 40.f + 4, d = len(vec2{x - 330, y - 400}) / 760;
        p.disc(0x138b82, x, y, 4 + 15 * d);
      }
    p.put(320, 372, .94f, .02f, [&] {
      p.blob(0x5a0f1c, {{-270, 12, 1}, {-150, 120}, {0, 134}, {150, 120}, {270, 12, 1}, {180, -118}, {0, -210}, {-180, -118}});  // the dark of the mouth
      p.blob(0xffffff, {{-206, 52, 1}, {-140, 108}, {0, 120}, {140, 108}, {206, 52, 1}, {120, 34}, {0, 26}, {-120, 34}});           // teeth above
      for (float x : {-150.f, -100.f, -50.f, 0.f, 50.f, 100.f, 150.f}) p.line(0xc9d6da, x, 116, x * .97f, 36, 3);
      p.blob(0xffffff, {{-180, -56, 1}, {-90, -40}, {0, -36}, {90, -40}, {180, -56, 1}, {110, -108}, {0, -124}, {-110, -108}});  // and below
      for (float x : {-120.f, -72.f, 72.f, 120.f}) p.line(0xc9d6da, x, -46, x * .95f, -110, 3);
      p.blob(0xf07f92, {{-104, 36}, {0, 48}, {104, 36}, {116, -40}, {96, -130}, {0, -186}, {-96, -130}, {-116, -40}});  // the tongue between them
      p.blob(0xf59dac, {{-74, 20}, {-30, 26}, {-28, -60}, {-44, -130}, {-78, -110}, {-88, -40}});
      p.brush(0xc9506a, {{0, 40}, {4, -40}, {0, -128}}, 7, 3);
      p.blob(0xd8172f, {{-330, 14, 1}, {-250, 90}, {-140, 178}, {-60, 204}, {0, 176, 1}, {60, 204}, {140, 178}, {250, 90}, {330, 14, 1}, {262, 24}, {150, 104}, {0, 112}, {-150, 104}, {-262, 24}});
      p.blob(0xb01024, {{-330, 14, 1}, {-262, 0}, {-190, -70}, {-116, -108, 1}, {-104, -150}, {-60, -178}, {0, -188, 1}, {60, -178}, {104, -150}, {116, -108, 1}, {190, -70}, {262, 0}, {330, 14, 1}, {250, -110}, {130, -232}, {0, -262}, {-130, -232}, {-250, -110}});
      p.brush(0xf36a7c, {{-222, 96}, {-150, 152}, {-84, 178}}, 13, 5), p.brush(0xf36a7c, {{70, 180}, {120, 168}}, 11, 5), p.brush(0xe0485c, {{-120, -212}, {-20, -236}, {70, -230}}, 14, 5);
    });
    p.blob(0xffffff, {{640, 640}, {760, 716}, {900, 706}, {988, 620}, {978, 500}, {880, 428}, {740, 440, 1}, {640, 400, 1}, {676, 474, 1}, {624, 560}});
    p.type("THE", 806, 526, 100, 0x122a3a, {.86f, .26f, .26f, .10f}, 0, 290);
    p.text("Put your tongue between your teeth. Now say:", F_ROCK, 31, 40, 722, 0xffffff, 620, -1);
    p.text("See? You already", F_ROCK, 42, 990, 330, 0xffffff, 340, 1), p.text("speak English.", F_ROCK, 42, 990, 278, 0xffffff, 340, 1);
    p.fill(0x122a3a, 0, 0, 1024, 96);
    p.text("INSTITUT BABILLARD", F_FUTURA, 40, 36, 48, 0xffffff, 420, -1);
    p.text("English in thirty evenings - first one free - 01 99 00 24 30", F_HELV, 22, 988, 48, 0xf5c342, 490, 1);
  }
  static void apple(B p) {
    p.all(0xe5175c);
    p.rays(0xef3a75, 366, 356, 1000, 18, .1f);
    p.put(366, 340, 1.12f, .06f, [&] {
      p.blob(0x4f8f12, {{0, 190}, {-90, 232}, {-206, 206}, {-258, 90}, {-234, -70}, {-150, -220}, {-60, -250}, {0, -234}, {60, -250}, {150, -220}, {234, -70}, {258, 90}, {206, 206}, {90, 232}});
      p.blob(0x8cc926, {{-6, 190}, {-90, 228}, {-196, 200}, {-246, 88}, {-222, -60}, {-140, -196}, {-60, -224}, {10, -206}, {90, -212}, {180, -100}, {216, 60}, {170, 190}, {80, 222}});
      p.blob(0xa9dc45, {{-60, 206}, {-150, 196}, {-216, 96}, {-200, -30}, {-150, -120}, {-120, -40}, {-130, 80}});
      p.blob(0xf4fbd8, {{-176, 140}, {-128, 176}, {-104, 160}, {-140, 120}, {-168, 60}, {-190, 80}});
      p.blob(0x3c7009, {{-70, 196}, {0, 160}, {72, 194}, {30, 176}, {0, 150}, {-34, 176}});
      p.poly(0xffffff, {{-15, 160}, {15, 160}, {47, 306}, {17, 312}});  // the stem is a straw
      for (int k = 0; k < 3; k++) p.poly(0xe5175c, {{-11 + k * 9.f, 180 + k * 40.f}, {19 + k * 9.f, 190 + k * 40.f}, {23 + k * 9.f, 208 + k * 40.f}, {-7 + k * 9.f, 198 + k * 40.f}});
      p.poly(0xffffff, {{17, 310}, {45, 298}, {138, 322}, {130, 350}});
      for (int k = 0; k < 3; k++) p.poly(0xe5175c, {{54 + k * 30.f, 300.5f + k * 7.7f}, {67 + k * 30.f, 304 + k * 7.7f}, {59 + k * 30.f, 332 + k * 7.7f}, {46 + k * 30.f, 328.5f + k * 7.7f}});
      p.blob(0x2f8f3a, {{-8, 214, 1}, {-60, 292}, {-150, 312}, {-214, 280, 1}, {-140, 238}, {-70, 220}}), p.brush(0x1d6a28, {{-16, 220}, {-90, 266}, {-190, 280}}, 5, 2);
      static const float U[][3] = {{60, 120, 17}, {100, 60, 11}, {30, 40, 13}, {130, 130, 9}, {70, -40, 19}, {10, -90, 10}, {120, -60, 12}, {-20, 100, 8}, {-50, -20, 14}, {-10, -160, 13}, {60, -140, 9}, {160, 20, 8}, {-80, -130, 10}, {-90, 60, 7}};
      for (auto &u : U) p.disc(0xe4f7a8, u[0], u[1], u[2]), p.disc(0x9bd236, u[0] + u[2] * .1f, u[1] - u[2] * .1f, u[2] * .78f), p.disc(0xffffff, u[0] - u[2] * .35f, u[1] + u[2] * .35f, u[2] * .24f);
    });
    p.type("POMPILLE", 580, 96, 74, 0xffffff, {.86f, .27f, .27f, .08f}, -1, 402);
    p.put(826, 452, .90f, .10f, [&] {
      p.text("An apple", F_BRUSH, 66, 0, 110, 0xffffff, 380), p.text("with a lot", F_BRUSH, 66, 0, 36, 0xffffff, 380), p.text("to say.", F_BRUSH, 66, 0, -38, 0xffffff, 380);
    });
    for (int k = 0; k < 7; k++) p.disc(0xf36a98, 700 + k * 44.f, 262 + 26 * sinf(k * 2.3f), 7 + k * 2.f), p.disc(0xe5175c, 701 + k * 44.f, 261 + 26 * sinf(k * 2.3f), 4 + k * 1.6f);
    p.text("pressed apples and bubbles, nothing else", F_HELV, 21, 782, 46, 0xffd0e0, 420);
  }
  static void moon(B p) {  // a cheese for late hours
    p.fade(0x24479a, 0x0a1440, 90, 768);
    Rng r(33);
    for (int i = 0; i < 80; i++) p.disc(0xdfe8ff, r.r(0, 1024), r.r(250, 768), r.r(1, 3.6f));
    const float X = 356, Y = 452, R = 262;
    p.glow(0xf7e7a8, X, Y, 380, .32f);
    auto disc_ = [&](float k, unsigned c) {  // a slice has gone
      std::vector<vec2> q{{X + 10, Y + 6}};
      for (int i = 0; i <= 90; i++) q.push_back({X + cosf(.52f + i * (TAU - .86f) / 90) * k, Y + sinf(.52f + i * (TAU - .86f) / 90) * k});
      p.poly(c, q);
    };
    disc_(R, 0xf3dfa0), disc_(R - 13, 0xfbf0c6);
    for (int i = 0; i < 74; i++) {  // blue mould, as it grows: in patches of any shape
      const float a = r.r(0, TAU), l = sqrtf(r.r(.004f, .82f)) * R, x = X + cosf(a) * l, y = Y + sinf(a) * l, k = i < 12 ? r.r(17, 27) : r.r(4, 14), t = r.r(0, PI);
      if (fabsf(wrapPi(a - .09f)) < .43f + k * 1.4f / l || len(vec2{x - X - 10, y - Y - 6}) < 20 + k * 1.5f) continue;
      float e[9];
      for (float &f : e) f = r.r(.45f, 1.25f);
      auto patch = [&](unsigned c, float g) {
        Line_ q;
        for (int j = 0; j < 9; j++) {
          const float b = TAU * j / 9, u = cosf(b) * e[j] * g * 1.5f, v = sinf(b) * e[j] * g * .8f;
          q.push_back({x + u * cosf(t) - v * sinf(t), y + u * sinf(t) + v * cosf(t)});
        }
        p.blob(c, q);
      };
      patch(0xd9dfc0, k * 1.35f), patch(0x7fa3b4, k), patch(0x3f6d92, k * .58f);
    }
    p.poly(0xe2c878, {{X + 10, Y + 6}, {X + cosf(.52f) * R, Y + sinf(.52f) * R}, {X + cosf(.52f) * R - 4, Y + sinf(.52f) * R - 26}, {X + 26, Y - 2}});
    p.blob(0x1b3a63, {{-40, -40, 1}, {-40, 210, 1}, {120, 262}, {260, 196}, {420, 236}, {600, 180}, {800, 250}, {960, 212}, {1070, 270, 1}, {1070, -40, 1}});
    p.blob(0x0c1c33, {{-40, -40, 1}, {-40, 120, 1}, {200, 172}, {470, 116}, {760, 104}, {1070, 160, 1}, {1070, -40, 1}});
    p.put(206, 226, 1.0f, .02f, [&] {  // the cow looks up
      const unsigned k = 0x050c18;
      p.blob(k, {{-86, 34}, {-80, -10}, {-60, -22}, {30, -20}, {58, 0}, {66, 34}, {40, 46}, {-40, 44}});
      for (float x : {-76.f, -56.f, 28.f, 46.f}) p.poly(k, {{x - 7, 0}, {x + 9, 0}, {x + 5, -62}, {x - 5, -62}});
      p.blob(k, {{44, 30}, {80, 62}, {96, 92}, {122, 104}, {134, 94}, {112, 58}, {76, 14}});
      p.brush(k, {{94, 92}, {84, 106}, {90, 118}}, 7, 2), p.brush(k, {{108, 100}, {112, 116}, {124, 122}}, 7, 2), p.brush(k, {{92, 84}, {72, 88}}, 9, 4);
      p.brush(k, {{-84, 32}, {-104, 10}, {-100, -26}}, 5, 3), p.disc(k, -100, -30, 6);
      p.disc(0xf3c84a, 82, 28, 8, 9);
    });
    p.text("Bleu de", F_BRUSH, 92, 984, 626, 0xfbf0c6, 330, 1), p.text("Minuit", F_BRUSH, 126, 988, 520, 0xfbf0c6, 370, 1);
    p.text("the cheese that", F_ROCK, 28, 984, 420, 0xbcd0f0, 300, 1), p.text("rises after dinner", F_ROCK, 28, 984, 382, 0xbcd0f0, 300, 1);
    p.text("from the high pastures of the Cantal, ripened ninety nights", F_HELV, 21, 984, 44, 0xbcd0f0, 640, 1);
  }
  static void coffee(B p) {  // a cup from above is a clock
    p.all(0xf28c1e);
    p.poly(0xe67a10, {{0, 0}, {1024, 0}, {1024, 768}, {700, 768}});
    const float X = 676, Y = 392;
    p.disc(0xb85a08, X + 14, Y - 20, 332), p.disc(0xffffff, X, Y, 332), p.disc(0xece6da, X, Y, 316), p.disc(0xffffff, X, Y, 306);
    p.disc(0xd8d0c0, X + 8, Y - 10, 216);
    p.put(X, Y, 1, -.62f, [&] { p.slab(0xcfc6b4, 190, -40, 118, 58, 28), p.slab(0xffffff, 190, -29, 116, 58, 28), p.slab(0xe9e2d4, 216, -14, 66, 28, 13); });
    p.disc(0xffffff, X, Y, 212), p.disc(0xe4dccc, X, Y, 194), p.disc(0x2f160b, X, Y, 186), p.disc(0x8a4a1c, X, Y, 182), p.disc(0x3f1f10, X, Y, 168);
    for (int k = 0; k < 12; k++) {
      const float a = TAU * k / 12, l = k % 3 ? 20 : 34;
      p.line(0xf0d9ae, X + sinf(a) * 152, Y + cosf(a) * 152, X + sinf(a) * (152 - l), Y + cosf(a) * (152 - l), k % 3 ? 7 : 12);
    }
    const float h = TAU * (7 + 4 / 60.f) / 12, m = TAU * 4 / 60;
    p.line(0xfff3d6, X, Y, X + sinf(h) * 84, Y + cosf(h) * 84, 17), p.line(0xfff3d6, X, Y, X + sinf(m) * 124, Y + cosf(m) * 124, 11), p.disc(0xfff3d6, X, Y, 15);
    p.brush(0x8a4a1c, {{X - 120, Y + 96}, {X - 70, Y + 134}, {X - 10, Y + 146}}, 5, 2);
    p.put(X - 214, Y - 206, 1, .55f, [&] { p.slab(0xb85a08, -104, -13, 214, 14, 7, .5f), p.slab(0xd5dade, -110, -6, 170, 13, 6), p.disc(0xd5dade, 78, 0, 38, 23), p.disc(0xb4bbc1, 80, 0, 29, 16); });
    p.put(X + 236, Y + 128, 1, .4f, [&] { p.slab(0x9a6428, -30, -36, 60, 60, 7), p.slab(0xc98f48, -30, -26, 60, 60, 7), p.disc(0xe0ad6a, -8, 8, 9, 5), p.disc(0xe0ad6a, 14, -8, 6, 4); });
    p.type("NOT", 52, 612, 84, 0x3f1f10, {.90f, .25f, .25f, .14f, false});
    p.type("BEFORE", 52, 486, 64, 0x3f1f10, {.80f, .25f, .25f, .14f, false}, -1, 272);
    p.type("7.04", 52, 292, 116, 0xffffff, {.80f, .22f, .22f, .08f, false}, -1, 250);
    p.text("CAFE MATINAL", F_COPPER, 40, 40, 90, 0x3f1f10, 330, -1);
    p.text("roasted at dawn in Belleville", F_ROCK, 21, 40, 50, 0x3f1f10, 330, -1);
  }
  static void squares(B p) {  // what is left of a bar of chocolate
    p.all(0x5b2a86);
    for (int i = 0; i < 22; i++) p.poly(0x643095, {{i * 96.f - 700, 0}, {i * 96.f - 652, 0}, {i * 96.f + 68, 768}, {i * 96.f + 20, 768}});
    p.put(650, 372, 1.0f, -.13f, [&] {
      p.poly(0x34134f, {{-292, -252}, {296, -262}, {304, 250}, {-280, 258}}, .6f);
      std::vector<vec2> q;  // foil with torn edges
      Rng r(4);
      for (int k = 0; k < 4; k++)
        for (int j = 0; j < 14; j++) {
          const float t = -1 + j / 7.f, e = r.r(0, 16);
          const vec2 a = k == 0 ? vec2{t * 300, -240 - e} : k == 1 ? vec2{300 + e, t * 240} : k == 2 ? vec2{-t * 300, 240 + e} : vec2{-300 - e, -t * 240};
          q.push_back(a);
        }
      p.poly(0xe9edf2, q);
      static const unsigned F[] = {0xf8fafc, 0xd3d9e2, 0xc2cad6, 0xe2e7ee, 0xb4bdca};
      for (int y = 0; y < 4; y++)  // where the others lay
        for (int x = 0; x < 6; x++) {
          const float a = -282 + x * 94.f, b = -226 + y * 113.f, i = 15;
          p.poly(F[(x + y * 2) % 3], {{a, b + 113}, {a + 94, b + 113}, {a + 94 - i, b + 113 - i}, {a + i, b + 113 - i}});
          p.poly(F[(x * 3 + y) % 4 + 1], {{a, b}, {a + 94, b}, {a + 94 - i, b + i}, {a + i, b + i}});
          p.poly(F[4], {{a + 94, b}, {a + 94, b + 113}, {a + 94 - i, b + 113 - i}, {a + 94 - i, b + i}}), p.poly(F[0], {{a, b}, {a, b + 113}, {a + i, b + 113 - i}, {a + i, b + i}});
        }
      const float a = 94, b = 0;
      p.fill(0x7f8996, a - 5, b - 11, 98, 116, .7f);
      p.fill(0x3a1a0c, a, b, 94, 113), p.poly(0x7a4022, {{a, b + 113}, {a + 94, b + 113}, {a + 78, b + 97}, {a + 16, b + 97}}), p.poly(0x5f2e16, {{a, b}, {a, b + 113}, {a + 16, b + 97}, {a + 16, b + 16}});
      p.poly(0x260f06, {{a + 94, b}, {a + 94, b + 113}, {a + 78, b + 97}, {a + 78, b + 16}}), p.fill(0x4a2311, a + 16, b + 16, 62, 81);
      p.type("F", a + 34, b + 38, 34, 0x7a4022, {.9f, .16f, .16f, .1f});
      for (int k = 0; k < 26; k++) p.disc(0x4a2311, r.r(-270, 280), r.r(-220, 220), r.r(1.5f, 5));
      p.poly(0xf4b21c, {{-330, -276}, {-196, -300}, {-206, 296}, {-330, 270}}), p.poly(0xd8930c, {{-196, -300}, {-172, -276}, {-180, 268}, {-206, 296}});  // the paper round it
      p.put(-264, 0, 1, PI * .5f, [&] { p.type("FARANDOLE", 0, -22, 44, 0x5b2a86, {.86f, .27f, .27f, .10f}, 0, 440); });
    });
    p.text("I only", F_BRUSH, 60, 30, 700, 0xffffff, 330, -1), p.text("had one", F_BRUSH, 60, 30, 628, 0xffffff, 330, -1), p.text("square.", F_BRUSH, 60, 30, 556, 0xf4b21c, 330, -1);
    p.text("dark chocolate, 70 percent cocoa,", F_ROCK, 20, 30, 78, 0xe0d0f0, 360, -1), p.text("twenty-four squares. For a while.", F_ROCK, 20, 30, 48, 0xe0d0f0, 360, -1);
  }
  static void neighbours(B p) {  // giraffes over the roofs
    p.fade(0xf9b233, 0xf26b3a, 120, 768);
    p.disc(0xfbd35e, 742, 470, 176);
    auto giraffe = [&](float x, float y, float s, float dir) {  // y: how high it holds its head
      p.put(x, y, s, 0, [&] {
        const unsigned c = 0xf7d488, m = 0x9b4a1c, d = 0xe0b264;
        p.blob(c, {{-60, 26, 1}, {-20, 40}, {44, 26}, {40, -60}, {52, -300}, {84, -700, 1}, {-100, -700, 1}, {-70, -300}});  // neck
        p.blob(d, {{16, 20}, {40, -60}, {52, -300}, {84, -700, 1}, {46, -700, 1}, {26, -300}});
        Rng r((uint32_t)(x + y));
        for (int j = 0; j < 9; j++)
          for (int i = 0; i < 3; i++) {
            const float t = -40 - j * 52.f - (i & 1) * 24, W = 50 + j * 7.f, u = (i - 1) * W * .72f - 4 + r.r(-4, 4), k = 13 + j * 1.6f;
            p.poly(m, {{u - k, t + r.r(-4, 4)}, {u - k * .5f, t + k * 1.2f}, {u + k * .6f, t + k}, {u + k, t - r.r(0, 6)}, {u + k * .4f, t - k * 1.1f}, {u - k * .6f, t - k}});
          }
        p.brush(m, {{-58, 36}, {-66, -60}, {-76, -300}}, 17, 24);  // mane
        p.blob(d, {{-30, 62}, {-92, 92}, {-116, 78}, {-84, 52}, {-40, 42}}), p.blob(0xe58a72, {{-46, 62}, {-86, 82}, {-98, 76}, {-76, 60}});
        p.brush(c, {{-22, 84}, {-26, 126}}, 14, 11), p.disc(m, -27, 132, 13), p.brush(d, {{12, 88}, {14, 128}}, 14, 11), p.disc(m, 14, 134, 13);
        p.blob(c, {{-50, 40}, {-46, 86}, {4, 100}, {54, 78}, {108, 34}, {150, 6}, {158, -26}, {128, -44}, {76, -34}, {24, -26}, {-30, -10}});  // head
        p.blob(0xfbe6b8, {{104, 34}, {150, 6}, {158, -26}, {128, -44}, {92, -34}, {88, 4}});
        p.disc(m, 132, 2, 6, 4), p.brush(m, {{104, -22}, {126, -18}, {150, -14}}, 5, 3);
        p.disc(0xffffff, 40, 58, 15, 13), p.disc(0x2a1408, 45, 57, 9), p.disc(0xffffff, 48, 61, 3.5f);
        p.brush(0x2a1408, {{21, 64}, {37, 76}, {57, 77}}, 6, 4), p.brush(0x2a1408, {{24, 68}, {14, 78}}, 4, 2), p.brush(0x2a1408, {{32, 73}, {26, 84}}, 4, 2);
      }, dir);
    };
    giraffe(700, 560, .92f, 1), giraffe(236, 470, .62f, 1), giraffe(470, 410, .52f, -1);
    auto roof = [&](float x, float W, float y, unsigned zinc, unsigned wall, int seed) {  // the roofs of Paris: zinc, dormers, chimneys in rows
      Rng r(seed);
      p.fill(wall, x, 0, W, y);
      p.poly(zinc, {{x - 6, y}, {x + W + 6, y}, {x + W - 16, y + 76}, {x + 16, y + 76}}), p.fill(Bill::mix(zinc, 0xffffff, .25f), x + 14, y + 74, W - 28, 7), p.fill(Bill::mix(wall, 0x000000, .25f), x - 6, y - 6, W + 12, 8);
      for (float k = x + 30; k < x + W - 46; k += 62) {
        p.fill(Bill::mix(zinc, 0x000000, .3f), k, y + 12, 34, 46), p.fill(r.chance(.5f) ? 0xffe08a : 0x2a3448, k + 5, y + 15, 24, 36), p.poly(Bill::mix(zinc, 0xffffff, .25f), {{k - 4, y + 56}, {k + 38, y + 56}, {k + 17, y + 70}});
      }
      const float c = x + W * r.r(.15f, .6f);
      p.fill(Bill::mix(wall, 0x7a3a22, .35f), c, y + 60, 62, 50);
      for (int k = 0; k < 4; k++) p.fill(0xc65a32, c + 4 + k * 15.f, y + 108, 10, 20), p.fill(0x8f3c1e, c + 3 + k * 15.f, y + 124, 12, 5);
      for (float k = x + 22; k < x + W - 30; k += 46)
        for (float j = y - 78; j > -60; j -= 84) p.fill(Bill::mix(wall, 0x000000, .45f), k, j, 24, 56), p.fill(0xf4ecd8, k - 9, j, 8, 56), p.fill(0xf4ecd8, k + 25, j, 8, 56);
    };
    roof(-20, 250, 214, 0x5d7488, 0xe6d3ae, 3), roof(610, 220, 206, 0x546a7e, 0xe9d8b6, 5), roof(236, 210, 180, 0x6a8296, 0xf0e0c0, 8), roof(450, 190, 160, 0x5d7488, 0xe2cda6, 11), roof(826, 230, 236, 0x6a8296, 0xecdcba, 2);
    p.fill(0x7a2415, 0, 0, 1024, 104);
    p.text("ZOO DU BOIS", F_FUTURA, 48, 36, 54, 0xfbd35e, 380, -1);
    p.text("three giraffes, new in town since September - metro line 8", F_HELV, 21, 988, 54, 0xffffff, 560, 1);
    p.type("MEET THE", 44, 684, 40, 0xffffff, {.84f, .24f, .24f, .10f, false}), p.type("NEW NEIGHBOURS", 44, 606, 40, 0x7a2415, {.84f, .24f, .24f, .10f, false}, -1, 540);
  }
  static void night(B p) {  // a bus that drives over the moon
    p.fade(0x2b1a5e, 0x090a26, 110, 768);
    Rng r(44);
    for (int i = 0; i < 130; i++) p.disc(0xe9e4ff, r.r(0, 1024), r.r(170, 768), r.r(.8f, 3));
    const float X = 616, Y = 836, R = 420;  // the moon lies on its back
    p.glow(0xb7a4ee, X, Y - 180, 520, .26f);
    std::vector<vec2> q;
    for (int i = 0; i <= 60; i++) q.push_back({X + cosf(PI * (1.10f + .80f * i / 60)) * R, Y + sinf(PI * (1.10f + .80f * i / 60)) * R});
    const vec2 a = q.back(), b = q[0], c{(a.x + b.x) * .5f, 1016};
    const float R2 = len(a - c), t0 = atan2f(a.y - c.y, a.x - c.x), t1 = atan2f(b.y - c.y, b.x - c.x);
    for (int i = 1; i < 60; i++) q.push_back({c.x + cosf(lerp(t0, t1, i / 60.f)) * R2, c.y + sinf(lerp(t0, t1, i / 60.f)) * R2});
    p.poly(0xf8e8a6, q);
    for (auto &o : {vec3{470, 440, 16}, vec3{560, 412, 10}, vec3{700, 424, 22}, vec3{640, 440, 8}, vec3{800, 470, 12}, vec3{390, 500, 9}}) p.disc(0xe9d288, o.x + 6, o.y + 36, o.z, o.z * .7f);
    const float bx = 694, dx = bx - c.x, by = c.y - sqrtf(R2 * R2 - dx * dx);
    p.put(bx, by, 1.12f, asinf(dx / R2), [&] {
      p.poly(0xfff3c0, {{164, 34}, {164, 52}, {420, 110}, {420, -46}}, .28f);
      p.slab(0x12866b, -168, 14, 336, 128, 16), p.fill(0xf4f1e6, -168, 34, 336, 24);
      p.fill(0x0d6b55, -168, 28, 336, 6);
      p.slab(0xf4f1e6, -160, 130, 320, 18, 8);
      for (int k = 0; k < 6; k++) p.slab(0xffe27a, -156 + k * 45.f, 72, 38, 48, 5);
      p.slab(0xcfe6f2, 116, 66, 46, 58, 6);
      static const int H[] = {0, 1, 3, 4};
      for (int k : H) p.disc(0x3b2a4e, -138 + k * 45.f, 92, 9, 11), p.slab(0x3b2a4e, -151 + k * 45.f, 72, 27, 14, 6);
      p.disc(0x3b2a4e, 138, 94, 9, 11), p.slab(0x3b2a4e, 126, 66, 25, 18, 6), p.brush(0x3b2a4e, {{144, 82}, {156, 80}}, 5);
      p.fill(0x0d6b55, 64, 20, 4, 104);
      for (float x : {-104.f, 104.f}) p.disc(0x0c0f1f, x, 14, 29), p.disc(0x9aa3b5, x, 14, 14), p.disc(0x0c0f1f, x, 14, 5);
      p.disc(0xfff6d0, 162, 42, 9), p.disc(0xe0392b, -165, 42, 6);
      p.slab(0x0c0f1f, 74, 144, 88, 26, 4), p.text("N 13", F_VCR, 20, 118, 157, 0xffb52e, 80);
    });
    p.blob(0x0a0822, {{-20, -20, 1}, {-20, 150, 1}, {120, 150, 1}, {120, 186, 1}, {196, 186, 1}, {196, 140, 1}, {300, 140, 1}, {330, 176, 1}, {372, 176, 1}, {400, 140, 1}, {520, 140, 1}, {520, 168, 1}, {640, 168, 1}, {640, 130, 1}, {730, 130, 1}, {730, 182, 1}, {830, 182, 1}, {830, 150, 1}, {1040, 150, 1}, {1040, -20, 1}});
    p.poly(0x0a0822, {{872, 140}, {908, 220}, {918, 330}, {922, 372}, {926, 330}, {936, 220}, {972, 140}, {946, 140}, {922, 190}, {898, 140}}), p.fill(0x0a0822, 896, 214, 52, 10);
    for (int i = 0; i < 34; i++) p.fill(0xf2c35a, 10 + r.i(63) * 16.f, 104 + r.i(3) * 14.f, 6, 7, r.r(.4f, 1));
    p.type("MISSED THE", 46, 366, 42, 0xffffff, {.86f, .16f, .16f, .14f});
    p.type("LAST METRO?", 46, 290, 42, 0xffffff, {.86f, .16f, .16f, .14f});
    p.text("So did he, she, they and", F_BRUSH, 27, 42, 246, 0xc9bdf2, 380, -1), p.text("the lady with the cello.", F_BRUSH, 27, 42, 210, 0xc9bdf2, 380, -1);
    p.fill(0x12866b, 0, 0, 1024, 92);
    p.text("NIGHT BUSES", F_FUTURA, 46, 36, 46, 0xffffff, 380, -1);
    p.text("from Chatelet, every hour from 1.00 to 5.30 - 2.40 " EUR, F_HELV, 24, 988, 46, 0xffffff, 580, 1);
  }
  static void bridge(B p) {  // skating under a bridge by the river, printed in three inks
    const unsigned Y = 0xf7e017, K = 0x141414, W = 0xffffff, C = 0x1492d2;
    p.all(Y);
    for (int k = 0; k < 9; k++) p.poly(W, {{512, 300}, {512 + cosf(.12f + k * .34f) * 900, 300 + sinf(.12f + k * .34f) * 900}, {512 + cosf(.27f + k * .34f) * 900, 300 + sinf(.27f + k * .34f) * 900}});
    std::vector<vec2> q{{0, 768}, {0, 214}, {74, 214}};
    for (int i = 0; i <= 40; i++) q.push_back({530 - cosf(PI * i / 40) * 440, 236 + sinf(PI * i / 40) * 338});
    q.push_back({1024, 214}), q.push_back({1024, 768});
    p.poly(K, q);
    for (int i = 1; i < 26; i++) {  // the stones of the arch
      const float a = PI * i / 26;
      p.line(Y, 530 - cosf(a) * 448, 236 + sinf(a) * 346, 530 - cosf(a) * 496, 236 + sinf(a) * 388, 3);
    }
    for (int i = 0; i < 40; i++) p.line(Y, 530 - cosf(PI * i / 40) * 500, 236 + sinf(PI * i / 40) * 392, 530 - cosf(PI * (i + 1) / 40) * 500, 236 + sinf(PI * (i + 1) / 40) * 392, 3);
    p.fill(C, 0, 0, 1024, 150);
    Rng r(6);
    for (int i = 0; i < 40; i++) { const float x = r.r(0, 1024), y = r.r(8, 140), l = r.r(16, 80); p.fill(i % 3 || x > 480 ? 0x0c74ac : W, x, y, l, 4); }
    p.poly(K, {{0, 150}, {0, 226}, {330, 226}, {372, 150}}), p.poly(K, {{1024, 150}, {1024, 226}, {760, 226}, {724, 150}});  // two quays and the gap between them
    p.fill(W, 0, 222, 328, 6), p.fill(W, 762, 222, 262, 6);
    p.put(560, 366, 1.30f, -.20f, [&] {  // in the air
      p.blob(K, {{-96, -78}, {-104, -64}, {-86, -66}, {70, -66}, {92, -58}, {88, -72}, {70, -78}, {-76, -78}});
      for (float x : {-58.f, 46.f}) p.disc(C, x, -86, 11), p.disc(K, x, -86, 4.5f), p.fill(K, x - 4, -80, 8, 6);
      p.brush(K, {{-52, -62, 1}, {-66, -14, 1}, {-6, 12, 1}}, 27, 34, false), p.disc(K, -66, -14, 14);
      p.brush(K, {{52, -62, 1}, {62, -4, 1}, {4, 18, 1}}, 27, 34, false), p.disc(K, 62, -4, 14);
      p.blob(W, {{-74, -66}, {-70, -48}, {-42, -50}, {-26, -66}}), p.blob(W, {{34, -66}, {38, -48}, {64, -50}, {84, -66}});
      p.blob(K, {{-24, 6}, {20, 6}, {30, 50}, {40, 86}, {6, 100}, {-26, 86}, {-30, 40}});
      p.blob(C, {{-26, 22}, {24, 20}, {34, 56}, {42, 86}, {6, 102}, {-28, 88}, {-32, 50}});
      p.brush(C, {{-22, 84}, {-68, 92}, {-104, 128}}, 23, 14), p.disc(K, -108, 132, 9), p.brush(C, {{32, 82}, {76, 68}, {116, 92}}, 23, 14), p.disc(K, 121, 95, 9);
      p.disc(K, 14, 124, 22, 25), p.blob(W, {{-12, 130}, {-8, 150}, {16, 156}, {36, 142}, {36, 130}, {58, 124}, {36, 122}});
    });
    p.put(512, 686, 1, .025f, [&] {
      p.type("UNDER THE BRIDGE", 0, -34, 66, W, {.80f, .27f, .27f, .10f, false}, 0, 960);
    });
    p.slab(W, 40, 34, 446, 92, 0), p.text("SUNDAY 13 OCTOBER, 2 PM", F_COND, 40, 263, 95, K, 420), p.text("best trick, longest jump, wettest skater", F_HELV, 19, 263, 56, K, 420);
    p.text("QUAI D'AUSTERLITZ", F_COND, 40, 984, 96, W, 420, 1), p.text("free, bring a towel", F_HELV, 23, 984, 54, W, 400, 1);
  }
  static void mirrorball(B p) {  // the station that also plays in the cars
    p.fade(0x3a0f52, 0x12061f, 0, 768);
    const float X = 352, Y = 446, R = 208;
    static const unsigned C[] = {0xff3d8b, 0xffc22e, 0x27d3c3, 0x8d5bff, 0xff7a2f};
    for (int k = 0; k < 20; k++) {
      const float a = TAU * k / 20 + .06f, e = .085f;
      p.poly(C[k % 5], {{X, Y}, {X + cosf(a) * 1100, Y + sinf(a) * 1100}, {X + cosf(a + e) * 1100, Y + sinf(a + e) * 1100}}, .55f);
    }
    p.glow(0xffffff, X, Y, 300, .20f);
    p.line(0xd8dbe6, X, Y + R, X, 800, 5), p.slab(0xb9bdcc, X - 20, Y + R - 8, 40, 24, 4);
    p.disc(0x231436, X, Y, R + 3);
    Rng r(8);
    for (int j = 0; j < 15; j++) {  // glass in rings, each facet with a light of its own
      const float a0 = -PI / 2 + PI * j / 15, a1 = -PI / 2 + PI * (j + 1) / 15;
      const int n = std::max(4, (int)(30 * cosf((a0 + a1) * .5f)));
      for (int i = 0; i < n; i++) {
        const float b0 = -PI / 2 + PI * i / n, b1 = -PI / 2 + PI * (i + .90f) / n, am = lerp(a0, a1, .92f);
        auto at = [&](float a, float b) { return vec2{X + sinf(b) * cosf(a) * R, Y + sinf(a) * R}; };
        const float l = sat(.42f + .40f * sinf(a0) - .34f * sinf(b0)) * .8f + r.r(-.18f, .22f);
        unsigned c = Bill::mix(0x3b2a5a, 0xf2f4ff, sat(l));
        if (r.chance(.24f)) c = Bill::mix(C[r.i(5)], 0xffffff, r.r(0, .5f));
        p.poly(c, {at(a0, b0), at(a0, b1), at(am, b1), at(am, b0)});
      }
    }
    for (auto &q : {vec3{X - 96, Y + 104, 46}, vec3{X + 70, Y + 40, 30}, vec3{X - 30, Y - 70, 24}}) p.star(0xffffff, q.x, q.y, q.z, 4, .16f);
    p.blob(0x0a0412, {{-20, -20, 1}, {-20, 132, 1}, {70, 132, 1}, {92, 176, 1}, {210, 176, 1}, {232, 132, 1}, {380, 132, 1}, {380, 160, 1}, {520, 160, 1}, {520, 118, 1}, {660, 118, 1}, {690, 168, 1}, {840, 168, 1}, {866, 124, 1}, {1040, 124, 1}, {1040, -20, 1}});
    for (float x : {112.f, 132.f, 152.f, 420.f, 440.f, 720.f, 740.f, 760.f, 780.f}) p.fill(0x0a0412, x, 150, 13, x < 400 ? 54 : x < 500 ? 34 : 44);
    for (float x : {300.f, 580.f, 940.f}) {  // aerials
      p.line(0x0a0412, x, 110, x, 236, 5);
      for (int k = 0; k < 4; k++) p.line(0x0a0412, x - 34 + k * 5, 232 - k * 20.f, x + 34 - k * 5, 232 - k * 20.f, 4);
    }
    p.type("99.1", 604, 420, 170, 0xffffff, {.84f, .15f, .15f, .06f}, -1, 372);
    p.type("MIRRORBALL", 604, 336, 40, 0xffc22e, {.86f, .20f, .20f, .10f}, -1, 372);
    p.text("Turn it on. The roof can wait.", F_HELV, 25, 594, 284, 0xf0d8ff, 390, -1);
    p.text("disco, soul and strings, day and night on FM", F_HELV, 22, 512, 48, 0xb79ad0, 900);
  }

  // ---- the small upright ones, 512 x 768 ----
  static void flea(B p) {  // all that is for sale, one on top of the other
    const unsigned K = 0x25323c, R = 0xd4452c, O = 0xe9a33b, T = 0x2f8a80, W = 0xf3e8d0;
    p.all(W);
    p.disc(0xead9b4, 256, 420, 236, 300);
    p.fill(K, 0, 130, 512, 8);
    for (float x : {150.f, 346.f}) p.poly(K, {{x, 138}, {x + 14, 138}, {x + (x < 200 ? 26 : 0), 238}, {x + (x < 200 ? 10 : -16), 238}});  // a table
    p.slab(T, 116, 234, 280, 20, 4), p.fill(0x246c64, 140, 222, 232, 13);
    p.slab(R, 150, 254, 212, 92, 12), p.fill(0xa93320, 150, 292, 212, 6), p.slab(O, 236, 286, 40, 20, 4), p.brush(K, {{226, 346}, {232, 362}, {280, 362}, {286, 346}}, 7);  // a suitcase
    for (float x : {174.f, 326.f}) p.fill(0xa93320, x, 254, 12, 92);
    p.slab(O, 176, 368, 160, 84, 16), p.disc(K, 224, 410, 29), p.disc(W, 224, 410, 21), p.disc(K, 224, 410, 5);  // a radio
    for (int i = 0; i < 5; i++) p.fill(K, 270, 386 + i * 12.f, 50, 5);
    p.line(K, 316, 452, 372, 520, 4), p.disc(K, 372, 520, 5);
    p.blob(T, {{206, 452, 1}, {190, 482}, {206, 520}, {250, 530}, {286, 520}, {302, 482}, {286, 452, 1}}), p.brush(T, {{198, 500}, {168, 494}, {160, 524}, {146, 530}}, 13, 7);  // a teapot
    p.brush(T, {{296, 508}, {326, 512}, {326, 474}, {296, 468}}, 9), p.slab(0x246c64, 216, 526, 62, 10, 5), p.disc(R, 247, 542, 9);
    p.star(W, 247, 490, 15, 6, .5f);
    p.put(247, 594, 1, .16f, [&] {  // an alarm clock
      p.brush(K, {{-28, -36}, {-38, -48}}, 8), p.brush(K, {{28, -36}, {38, -48}}, 8), p.disc(R, -30, 38, 17), p.disc(R, 30, 38, 17), p.disc(K, 0, 0, 46), p.disc(W, 0, 0, 37);
      p.line(K, 0, 0, 0, 25, 5), p.line(K, 0, 0, 16, -8, 5), p.brush(K, {{-10, 48}, {0, 58}, {10, 48}}, 5);
      for (int i = 0; i < 12; i++) p.disc(K, sinf(i * TAU / 12) * 31, cosf(i * TAU / 12) * 31, 2);
    });
    p.put(268, 672, .9f, -.10f, [&] {  // and a boot, with a flower
      p.blob(0x7a4526, {{-26, 40, 1}, {22, 40, 1}, {20, -4}, {58, -18}, {66, -36, 1}, {-28, -36, 1}, {-22, 0}}), p.fill(K, -30, -42, 98, 8);
      for (int i = 0; i < 3; i++) p.line(W, 2, 24 - i * 14.f, 22, 20 - i * 14.f, 3);
    });
    auto tag = [&](float x, float y, const char *t, float a) { p.put(x, y, 1, a, [&] { p.poly(0xffffff, {{-34, -15}, {26, -15}, {38, 0}, {26, 15}, {-34, 15}}), p.disc(K, 26, 0, 3), p.text(t, F_MARK, 20, -6, 0, R, 50); }); };
    tag(406, 300, "12 " EUR, .2f), tag(118, 414, "8 " EUR, -.25f), tag(388, 466, "3 " EUR, .15f), tag(150, 590, "5 " EUR, .1f);
    p.fill(R, 0, 0, 512, 131);
    p.type("FLEA MARKET", 256, 74, 33, W, {.80f, .27f, .27f, .10f, false}, 0, 440);
    p.text("porte de Vanves, Saturdays and Sundays", F_ROCK, 20, 256, 44, W, 460), p.text("from 7 in the morning. Bring string.", F_ROCK, 20, 256, 18, 0xffd9a0, 460);
  }
  static void cellar(B p) {  // jazz under the ground
    const unsigned B0 = 0x101c3c, G = 0xf2b233, W = 0xfaf0d8;
    p.all(B0);
    p.poly(0x2a55a4, {{70, 768}, {190, 768}, {470, 96}, {60, 96}}), p.disc(0x2a55a4, 266, 100, 206, 30), p.poly(0x5b8ad8, {{104, 768}, {160, 768}, {390, 110}, {150, 110}}, .35f);  // light down the stairs
    for (int i = 0; i < 7; i++) p.fill(i & 1 ? 0x0b1530 : 0x16264e, 330 + i * 27.f, 560 - i * 66.f, 200, 66);
    p.put(236, 300, 1.12f, -.08f, [&] {  // the bass
      p.blob(0xb3501c, {{0, 112}, {-52, 104}, {-68, 62}, {-44, 18}, {-54, -20}, {-94, -76}, {-78, -148}, {0, -170}, {78, -148}, {94, -76}, {54, -20}, {44, 18}, {68, 62}, {52, 104}});
      p.blob(0xd8702a, {{0, 104}, {-46, 96}, {-58, 62}, {-34, 18}, {-44, -22}, {-82, -78}, {-68, -140}, {0, -160}, {20, -158}, {-20, -100}, {0, -20}, {-10, 60}});
      p.brush(0x3a1508, {{-34, -8}, {-28, -30}, {-40, -52}, {-34, -72}}, 6, 4), p.brush(0x3a1508, {{34, -8}, {28, -30}, {40, -52}, {34, -72}}, 6, 4);
      p.poly(0x2a0f06, {{-13, -10}, {13, -10}, {8, 250}, {-8, 250}}), p.blob(0x2a0f06, {{-9, 246}, {-14, 270}, {4, 296}, {20, 280}, {8, 268}, {10, 246}});
      for (float x : {-20.f, 20.f}) p.disc(G, x, 262, 7, 4);
      p.poly(W, {{-22, -52}, {22, -52}, {17, -40}, {-17, -40}}), p.poly(0x2a0f06, {{-12, -100}, {12, -100}, {8, -148}, {-8, -148}});
      for (int i = 0; i < 4; i++) p.line(W, -9 + i * 6.f, -100, -5 + i * 3.4f, 250, 1.6f);
      p.line(0x9aa3b5, 0, -168, 0, -206, 5);
    });
    p.put(300, 300, 1.12f, 0, [&] {  // the man behind it
      const unsigned c = 0x060b1a;
      p.blob(c, {{20, 180}, {70, 176}, {112, 120}, {120, 20}, {108, -80}, {112, -200, 1}, {66, -200, 1}, {60, -90}, {36, -30}, {30, 40}, {20, 80}});
      p.brush(c, {{36, 160}, {0, 190}, {-36, 214}, {-50, 224}}, 32, 15), p.brush(c, {{98, 130}, {92, 70}, {40, 14}, {-44, -14}}, 34, 15);
      p.disc(0xc98a5a, -54, 228, 11), p.disc(0xc98a5a, -50, -16, 11);
      p.blob(0xc98a5a, {{16, 232}, {8, 214}, {24, 190}, {52, 190}, {62, 220}, {56, 250}, {24, 252}}), p.blob(c, {{6, 240}, {30, 252}, {70, 246}, {66, 284}, {26, 288}, {14, 256}}), p.brush(c, {{-8, 242}, {30, 246}, {82, 240}}, 9, 6);
      p.brush(c, {{14, 224}, {30, 226}}, 9, 9), p.brush(c, {{30, 226}, {56, 230}}, 3), p.brush(0x6a3a1c, {{16, 204}, {28, 202}}, 4, 3);
    });
    p.type("A LA", 40, 704, 34, G, {.90f, .12f, .12f, .12f}), p.type("CAVE", 40, 620, 56, W, {.80f, .24f, .24f, .08f}, -1, 172);
    p.fill(G, 0, 0, 512, 96);
    p.text("JAZZ, 38 STEPS DOWN", F_COND, 40, 256, 64, B0, 470), p.text("rue des Trois Clefs - Thursday to Sunday, from 10 pm - 9 " EUR, F_HELV, 16, 256, 24, B0, 480);
  }
  static void seat(B p) {  // stand up for those who need it
    p.all(0xbfe3e0);
    p.fill(0x8fcac4, 0, 0, 512, 250), p.fill(0xf3f8f6, 0, 244, 512, 10);
    p.fill(0xf3f8f6, 390, 250, 14, 518), p.disc(0xd2e6e4, 401, 250, 3, 250);  // the pole
    p.put(236, 312, 1.12f, 0, [&] {
      p.slab(0x0f5a56, -120, -26, 236, 36, 14), p.slab(0x178a80, -120, -14, 236, 34, 14);   // the seat
      p.slab(0x0f5a56, -116, 30, 228, 190, 28), p.slab(0x178a80, -108, 40, 212, 172, 24);
      for (int i = 0; i < 4; i++)
        for (int j = 0; j < 3; j++) p.star(0x25a598, -76 + i * 50.f, 76 + j * 46.f, 9, 4, .4f);
      p.fill(0x6d8a88, -90, -110, 16, 86), p.fill(0x6d8a88, 72, -110, 16, 86);
      p.fill(0x5a7673, -120, -118, 236, 12);
      p.brush(0x7a3f1c, {{128, -118, 1}, {112, 128, 1}, {112, 162}, {84, 184}, {56, 164}, {54, 146}}, 15, 13);  // a stick hangs there
      p.brush(0xa55c2e, {{124, -108, 1}, {109, 128, 1}, {108, 160}, {84, 178}}, 4, 3), p.fill(0x2a2a2a, 120, -122, 16, 12);
      p.blob(0xd94f3a, {{-86, 24}, {-20, 34}, {40, 24}, {48, 18}, {-4, 14}, {-90, 16}});  // and a folded scarf keeps the place
      p.blob(0xe8705a, {{-80, 30}, {-24, 40}, {30, 30}, {36, 24}, {-20, 22}, {-84, 22}});
      for (int i = 0; i < 5; i++) p.line(0xd94f3a, -84 + i * 5.f, 20, -90 + i * 5.f, 2, 2.5f);
    });
    p.text("She has been", F_ROCK, 50, 36, 716, 0x0f3f3c, 340, -1), p.text("standing", F_ROCK, 50, 36, 660, 0x0f3f3c, 340, -1), p.text("since 1921.", F_ROCK, 50, 36, 604, 0xc23a26, 340, -1);
    p.fill(0x0f5a56, 0, 0, 512, 164);
    p.text("Please give up your seat.", F_ROCK, 34, 256, 116, 0xffffff, 450);
    p.text("To the elderly, to the pregnant, to whoever", F_HELV, 18, 256, 70, 0xbfe3e0, 460), p.text("needs it more. Your legs are younger.", F_HELV, 18, 256, 42, 0xbfe3e0, 460);
  }
  static void harvest(B p) {  // the vineyard on the hill
    p.all(0xf6ead0);
    p.disc(0xf2c14a, 256, 520, 210);
    p.blob(0x8fb04a, {{-20, 150, 1}, {-20, 300, 1}, {120, 360}, {256, 392}, {400, 356}, {532, 290, 1}, {532, 150, 1}});
    for (int k = 0; k < 9; k++) p.brush(0x5f8a2c, {{256.f + (k - 4) * 14, 388.f - fabsf(k - 4.f) * 3}, {256.f + (k - 4) * 46, 270}, {256.f + (k - 4) * 84, 140}}, 5, 17);
    p.put(256, 520, 1.0f, 0, [&] {  // grapes, as big as a balloon
      static const int N[] = {4, 5, 5, 4, 4, 3, 2, 1};
      for (int pass = 0; pass < 2; pass++)
        for (int j = 7; j >= 0; j--)
          for (int i = 0; i < N[j]; i++) {
            const float x = (i - (N[j] - 1) * .5f) * 54 + (j % 3 - 1) * 5, y = 70 - j * 38.f;
            const unsigned c = (i * 3 + j * 5) % 4 == 0 ? 0x8a2f6a : (i + j) % 3 == 0 ? 0x4e1f63 : 0x662a78;
            if (!pass) p.disc(0x2e1140, x + 3, y - 4, 33);
            else p.disc(c, x, y, 30), p.disc(Bill::mix(c, 0xffffff, .25f), x - 6, y + 7, 17), p.disc(0xf0d8f0, x - 11, y + 13, 6, 4);
          }
      p.brush(0x6b4a22, {{0, 100}, {6, 136}, {34, 160}}, 12, 8), p.brush(0x5f8a2c, {{8, 130}, {-40, 150}, {-60, 128}, {-84, 150}}, 5, 2);
      p.blob(0x4f7d24, {{10, 120, 1}, {30, 168}, {66, 158, 1}, {96, 190}, {124, 158, 1}, {164, 150}, {146, 118, 1}, {160, 82}, {116, 80, 1}, {84, 56}, {64, 86, 1}, {30, 82}});
      p.brush(0x8fb04a, {{16, 120}, {80, 122}, {140, 126}}, 5, 2), p.brush(0x8fb04a, {{64, 120}, {92, 158}}, 4, 1), p.brush(0x8fb04a, {{64, 120}, {92, 86}}, 4, 1);
    });
    p.put(446, 362, .78f, 0, [&] {  // a windmill
      p.poly(0x7a3f22, {{-28, -30}, {28, -30}, {19, 62}, {-19, 62}}), p.poly(0x4a2412, {{-24, 60}, {24, 60}, {0, 90}}), p.fill(0xf2c14a, -7, 14, 14, 20);
      for (int k = 0; k < 4; k++) p.put(0, 58, 1, .5f + k * PI / 2, [&] { p.line(0x4a2412, 0, 0, 0, 74, 4), p.fill(0xb8502e, 2, 16, 15, 56); });
    });
    p.fill(0x662a78, 0, 0, 512, 182);
    p.type("GRAPE HARVEST", 256, 126, 32, 0xffffff, {.78f, .26f, .26f, .10f, false}, 0, 460);
    p.text("the last vineyard of Montmartre", F_BRUSH, 25, 256, 92, 0xf2c14a, 460);
    p.text("Saturday 12 October, from noon", F_ROCK, 22, 256, 58, 0xffffff, 460), p.text("rue des Saules - brass band, dancing, feet in the tub", F_HELV, 16, 256, 26, 0xe6cdea, 470);
  }
  static void jelly(B p) {  // the aquarium by night
    p.fade(0x021026, 0x0b4a78, 0, 768);
    Rng r(17);
    for (int i = 0; i < 60; i++) p.disc(0x9fe6f2, r.r(0, 512), r.r(120, 768), r.r(.8f, 3), -1, r.r(.3f, .9f));
    auto one = [&](float x, float y, float s, unsigned c, unsigned l, int seed) {
      p.put(x, y, s, .12f * sinf((float)seed), [&] {
        Rng q(seed);
        p.glow(c, 0, 20, 190, .30f);
        for (int i = 0; i < 11; i++) {
          const float a = -86 + i * 17.f, L = q.r(180, 330), w = q.r(-24, 24);
          p.brush(Bill::mix(c, 0x0b3a60, .25f), {{a, 0}, {a * .9f + w, -L * .33f}, {a * .8f - w, -L * .66f}, {a * .7f + w, -L}}, 4, 1);
        }
        for (int i = 0; i < 4; i++) {
          const float a = -42 + i * 28.f, w = i & 1 ? 20 : -20;
          p.brush(l, {{a, 4}, {a + w, -50}, {a - w, -100}, {a + w * .8f, -150}, {a, -200}}, 19, 3), p.brush(0xffffff, {{a - 3, 0}, {a + w - 3, -50}, {a - w - 3, -100}}, 4, 1);
        }
        p.blob(c, {{-112, 0, 1}, {-104, 70}, {-54, 118}, {0, 128}, {54, 118}, {104, 70}, {112, 0, 1}, {84, -12}, {56, 2}, {28, -12}, {0, 2}, {-28, -12}, {-56, 2}, {-84, -12}});
        p.blob(l, {{-84, 14}, {-78, 66}, {-40, 100}, {0, 108}, {40, 100}, {78, 66}, {84, 14}, {42, 26}, {0, 20}, {-42, 26}}, .55f);
        for (int i = 0; i < 4; i++) p.disc(0xffffff, cosf(i * TAU / 4 + .5f) * 34, 58 + sinf(i * TAU / 4 + .5f) * 20, 13, 9, .75f);
        p.blob(0xffffff, {{-72, 62}, {-46, 94}, {-30, 98}, {-52, 72}}, .8f);
      });
    };
    one(396, 566, .60f, 0x4aa3e0, 0xa8dcff, 3), one(110, 372, .54f, 0x8a6fe0, 0xcabfff, 5), one(268, 480, 1.14f, 0xf05a8c, 0xffb3c9, 2);
    p.type("AFTER DARK", 256, 700, 30, 0xffffff, {1.0f, .07f, .07f, .24f}, 0, 440);
    p.text("THE", F_FUTURA, 20, 34, 132, 0x9fe6f2, 200, -1), p.text("AQUARIUM", F_FUTURA, 60, 32, 88, 0xffffff, 450, -1);
    p.text("open until midnight, every Friday in autumn", F_HELV, 19, 34, 42, 0x9fe6f2, 450, -1), p.text("porte Doree - 5 " EUR " - whisper", F_HELV, 16, 34, 18, 0x9fe6f2, 450, -1);
  }
  static void knight(B p) {  // chess in the garden, whatever the weather
    p.all(0xe9ecdf);
    for (int y = 0; y < 5; y++)
      for (int x = 0; x < 8; x++)
        if ((x + y) & 1) {  // the board runs away towards the trees
          auto at = [&](float u, float v) { const float k = 1 / (1 + v * .32f); return vec2{256 + (u - 4) * 128 * k, 40 + 300 * (1 - k) / (1 - 1 / 2.6f)}; };
          p.poly(0x2f6b4a, {at((float)x, (float)y), at(x + 1.f, (float)y), at(x + 1.f, y + 1.f), at((float)x, y + 1.f)});
        }
    for (float x : {40.f, 128.f, 212.f, 300.f, 390.f, 474.f}) p.fill(0x7d8f80, x - 6, 330, 12, 120), p.disc(x < 200 ? 0xe39a34 : 0xd97a2a, x, 474, 54, 66), p.disc(0xf0b850, x - 12, 494, 28, 34);
    p.disc(0x1a3a2a, 270, 118, 150, 26, .5f);
    p.blob(0x17201c, {{130, 110, 1}, {130, 150, 1}, {166, 176}, {186, 250}, {356, 250}, {376, 176}, {404, 150, 1}, {404, 110, 1}, {268, 92}});
    p.blob(0x17201c, {{184, 246, 1}, {196, 320}, {238, 372}, {262, 404}, {214, 390}, {176, 376}, {140, 396}, {138, 436}, {180, 494}, {204, 544}, {238, 588}, {244, 634, 1}, {282, 596}, {340, 556}, {380, 470}, {382, 360}, {358, 246, 1}});
    p.blob(0x3d4d45, {{282, 584}, {334, 544}, {366, 464}, {366, 360}, {344, 250, 1}, {322, 250, 1}, {342, 360}, {338, 460}, {306, 536}});
    p.disc(0xe9ecdf, 226, 510, 11), p.disc(0x17201c, 224, 510, 5), p.brush(0xe9ecdf, {{152, 424}, {164, 418}}, 6, 3), p.fill(0x3d4d45, 188, 240, 168, 10);
    p.blob(0xc8322a, {{190, 300, 1}, {206, 336}, {290, 330}, {376, 344}, {382, 306, 1}, {290, 286}}), p.blob(0xc8322a, {{336, 316}, {390, 300}, {420, 226}, {396, 214}, {366, 256}});  // a scarf: it is October
    for (int i = 0; i < 4; i++) p.line(0xf2d9c0, 212 + i * 42.f, 330 - (i == 0 ? 6 : 2), 216 + i * 42.f, 294, 7);
    static const float L[][3] = {{60, 250, .3f}, {452, 292, 1.2f}, {438, 90, 2.f}, {84, 96, .9f}, {96, 610, .5f}, {420, 600, 2.6f}};
    for (auto &l : L) p.put(l[0], l[1], 1, l[2], [&] { p.blob(0xd97a2a, {{-18, 0, 1}, {0, 10}, {18, 0, 1}, {0, -10}}), p.line(0x9a4a14, -24, 0, 12, 0, 2); });
    p.type("YOUR MOVE", 256, 688, 42, 0xc8322a, {.86f, .27f, .27f, .10f, false}, 0, 440);
    p.fill(0x17201c, 0, 0, 512, 78);
    p.text("open-air chess, Luxembourg garden", F_ROCK, 24, 256, 52, 0xffffff, 470), p.text("every Sunday from 2 until the light goes - boards provided, coats not", F_HELV, 14, 256, 20, 0xe9ecdf, 480);
  }
  static void tango(B p) {  // only the legs
    p.all(0xc4202a);
    p.poly(0xa8161f, {{0, 0}, {512, 0}, {512, 250}, {0, 190}});
    p.put(262, 372, 1.0f, 0, [&] {
      const unsigned k = 0x140c10, s = 0xf0bd98;
      p.poly(0x7a0c14, {{-190, -238}, {170, -238}, {240, -262}, {-120, -262}}, .8f);
      p.blob(k, {{26, 330, 1}, {150, 330, 1}, {158, 120}, {176, -40}, {196, -210, 1}, {138, -210, 1}, {116, -40}, {92, 90}, {70, -40}, {10, -206, 1}, {-44, -196, 1}, {2, -30}, {20, 120}});  // his trousers
      p.blob(k, {{136, -204, 1}, {198, -204, 1}, {204, -232}, {250, -244}, {246, -256, 1}, {136, -256, 1}}), p.blob(k, {{-46, -192, 1}, {12, -202, 1}, {6, -240}, {-70, -258, 1}, {-102, -250}, {-66, -228}});
      p.brush(0x3a2a30, {{112, 318}, {122, 120}, {146, -30}, {164, -196}}, 4, 2);
      p.blob(s, {{-86, 120, 1}, {-34, 120, 1}, {-40, 20}, {-62, -70}, {-68, -150}, {-84, -204, 1}, {-104, -200, 1}, {-100, -120}, {-108, -50}, {-104, 40}});  // hers
      p.blob(s, {{-50, 130, 1}, {4, 130, 1}, {60, 70}, {92, 38}, {70, 0}, {18, -56}, {8, -90, 1}, {-12, -84, 1}, {-2, -40}, {38, 24}, {4, 56}});
      p.blob(0xf2c230, {{-116, 330, 1}, {40, 330, 1}, {56, 200}, {40, 96}, {92, 34}, {60, 76}, {-10, 78}, {-40, 128}, {-52, 40}, {-116, 30}, {-160, 66, 1}, {-124, 130}, {-120, 230}});  // her dress
      p.blob(0xdba014, {{-40, 330, 1}, {40, 330, 1}, {56, 200}, {40, 96}, {92, 34}, {40, 82}, {4, 120}, {-6, 220}}), p.brush(0xdba014, {{-84, 320}, {-92, 200}, {-126, 74}}, 6, 2), p.brush(0xdba014, {{-54, 320}, {-60, 200}, {-70, 60}}, 6, 2);
      p.blob(k, {{-106, -196, 1}, {-82, -200, 1}, {-70, -226}, {-40, -244}, {-44, -254, 1}, {-76, -250}, {-96, -222}}), p.poly(k, {{-106, -200}, {-98, -202}, {-104, -256}, {-109, -256}});  // heels
      p.blob(k, {{-14, -82, 1}, {10, -90, 1}, {2, -112}, {-22, -138}, {-32, -134, 1}, {-20, -106}}), p.poly(k, {{8, -88}, {12, -92}, {42, -114}, {40, -118}});
    });
    p.fill(0xc4202a, 0, 630, 512, 138), p.fill(0x140c10, 36, 624, 440, 6);
    p.type("TANGO", 256, 668, 58, 0xffffff, {1.06f, .27f, .05f, .16f, false}, 0, 440);
    p.fill(0x140c10, 0, 0, 512, 112);
    p.text("on the quay, Sundays from 7 pm", F_BRUSH, 28, 256, 76, 0xf2c230, 470), p.text("quai Saint-Bernard - free for beginners, slow for everybody", F_HELV, 16, 256, 30, 0xffffff, 480);
  }
  static void glove(B p) {  // the lost property office
    p.all(0x2e4a7d);
    auto hand = [&](float x, float y, float s, float a, float m, unsigned c, unsigned l, unsigned cuff) {
      p.put(x, y, s, a, [&] {
        p.brush(c, {{-30, 20}, {-36, 104}}, 27, 24), p.brush(c, {{-6, 26}, {-6, 128}}, 27, 24), p.brush(c, {{18, 24}, {24, 116}}, 27, 23), p.brush(c, {{40, 10}, {54, 78}}, 24, 20);
        p.brush(c, {{-36, -30}, {-66, 4}, {-80, 36}}, 27, 22);
        p.blob(c, {{-46, 40}, {-50, -30}, {-36, -76, 1}, {38, -76, 1}, {52, -20}, {52, 24}, {4, 44}});
        for (int k = 0; k < 3; k++) p.brush(l, {{-20 + k * 21.f, 26}, {-17 + k * 20.f, -26}}, 4, 2);
        p.slab(cuff, -46, -118, 92, 46, 12);
        for (int k = 0; k < 6; k++) p.line(l, -36 + k * 14.f, -112, -36 + k * 14.f, -80, 3);
      }, m);
    };
    static const unsigned C[] = {0x3b5a92, 0x274070, 0x456aa6, 0x34528a};
    for (int j = 0; j < 5; j++)
      for (int i = 0; i < 5; i++) {
        const int k = i + j * 3;
        if (j == 2 && (i == 2 || i == 1 || i == 3)) continue;
        hand(36 + i * 112.f, 222 + j * 122.f + (i & 1) * 26, .56f, .25f * sinf(k * 1.9f), k & 1 ? 1.f : -1.f, C[k % 4], Bill::mix(C[k % 4], 0x14233f, .4f), Bill::mix(C[k % 4], 0x14233f, .25f));
      }
    p.disc(0x2e4a7d, 256, 470, 150, 160);
    hand(262, 470, 1.22f, -.10f, 1, 0xe8392e, 0xa81f1c, 0xf4b93a);
    p.fill(0xf4ecd8, 0, 0, 512, 206);
    p.text("The other one", F_ROCK, 47, 34, 164, 0x1c2f55, 450, -1), p.text("misses you.", F_ROCK, 47, 34, 112, 0xe8392e, 450, -1);
    p.text("LOST PROPERTY OFFICE", F_COND, 30, 34, 64, 0x1c2f55, 450, -1);
    p.text("rue des Morillons, metro Convention. Weekdays from 8.30.", F_HELV, 15, 34, 34, 0x1c2f55, 450, -1);
  }

  // ---- notes, 180 x 250: what people write at home and pin up ----
  static void note(B p, int i) {
    const unsigned K = 0x1c1c22, R = 0xb8261c, L = 0x1d3f9a;
    auto strips = [&](const char *t) {  // the number again and again, to tear off; some have gone
      for (int k = 0; k < 9; k++) {
        if (k == 2 || k == 6) {
          p.fill(0x6a6660, k * 20.f, 0, 20, 48);
          continue;
        }
        p.line(0x8a867c, k * 20.f, 0, k * 20.f, 48, 1);
        p.text(t, F_COND, 10, k * 20 + 10.f, 24, K, 44, 0, 0, 0, PI * .5f);
      }
    };
    switch (i) {
      case 0:  // the cat
        p.all(0xf6f1e2);
        p.text("LOST", F_IMPACT, 50, 90, 222, R, 150), p.fill(0xc9c2ae, 26, 76, 128, 116);
        p.blob(0x35302c, {{52, 80, 1}, {48, 118}, {58, 142}, {54, 180, 1}, {74, 164}, {104, 164}, {124, 180, 1}, {122, 142}, {134, 112}, {128, 80, 1}});
        p.disc(0xf2c82e, 75, 142, 8, 9), p.disc(0xf2c82e, 105, 142, 8, 9), p.disc(K, 76, 142, 2.5f, 7), p.disc(K, 104, 142, 2.5f, 7), p.poly(0xe58a90, {{85, 130}, {95, 130}, {90, 124}});
        for (float d : {-1.f, 1.f}) p.line(0xf6f1e2, 90 + d * 10, 126, 90 + d * 44, 130, 1.5f), p.line(0xf6f1e2, 90 + d * 10, 122, 90 + d * 42, 118, 1.5f);
        p.text("answers to MINOU, or not", F_MARK, 16, 90, 60, K, 160), p.text("01 99 00 41 17", F_HELV, 21, 90, 32, K, 160), p.text("reward: a cake", F_MARK, 14, 90, 11, L, 150);
        break;
      case 1:  // a room under the roof
        p.all(0xffffff);
        p.text("ROOM TO LET", F_HELV, 27, 90, 230, K, 166);
        p.poly(0x5d7488, {{20, 130}, {160, 130}, {132, 208}, {48, 208}}), p.fill(0xf2c82e, 72, 142, 36, 44), p.line(0x5d7488, 90, 142, 90, 186, 3), p.poly(0x3f5466, {{66, 186}, {114, 186}, {90, 202}}), p.fill(0xa4502c, 124, 196, 14, 24);
        p.text("6th floor, no lift, 9 m2", F_HELV, 15, 90, 114, K, 164), p.text("you can see the Tower", F_MARK, 15, 90, 94, L, 160), p.text("(from the chair)", F_MARK, 13, 90, 77, L, 160), p.text("310 " EUR, F_HELV, 18, 90, 59, R, 100);
        strips("0199002266");
        break;
      case 2:  // guitar
        p.all(0xf2d24a);
        p.text("GUITAR", F_IMPACT, 52, 90, 220, K, 164);
        p.put(88, 126, 1, -.7f, [&] { p.blob(0xb4541e, {{-24, -34}, {24, -34}, {26, -8}, {15, 8}, {20, 28}, {0, 36}, {-20, 28}, {-15, 8}, {-26, -8}}), p.disc(K, 0, 4, 9), p.fill(K, -4, 4, 8, 74), p.fill(0x6a2c10, -7, 74, 14, 18), p.fill(K, -11, -20, 22, 5); });
        p.text("lessons at your place", F_MARK, 17, 90, 74, K, 164), p.text("your neighbours: 0 " EUR, F_MARK, 13, 90, 57, R, 160);
        strips("0199003155");
        break;
      case 3:  // the van
        p.all(0xf08a3c);
        p.text("MOVING?", F_IMPACT, 48, 90, 220, 0xffffff, 164);
        p.slab(0xffffff, 18, 112, 104, 66, 6), p.blob(0xffffff, {{120, 112, 1}, {120, 164, 1}, {144, 162}, {160, 136}, {164, 112, 1}}), p.poly(0x35506e, {{126, 140}, {126, 156}, {142, 154}, {152, 140}});
        p.disc(K, 48, 110, 14), p.disc(K, 136, 110, 14), p.disc(0xd0d0d0, 48, 110, 6), p.disc(0xd0d0d0, 136, 110, 6), p.text("MAN + VAN", F_COND, 22, 70, 146, R, 90);
        p.text("even pianos, even Sundays", F_HELV, 14, 90, 78, K, 164), p.fill(K, 0, 14, 180, 46), p.text("01 99 00 58 03", F_HELV, 22, 90, 37, 0xffffff, 164);
        break;
      case 4:  // English conversation
        p.all(0x9cc6ea);
        p.text("I SPEAK", F_FUTURA, 28, 90, 228, L, 160);
        p.blob(0xffffff, {{20, 190}, {60, 210}, {108, 194}, {106, 156}, {70, 142}, {42, 122, 1}, {42, 146, 1}, {18, 162}}), p.text("OUI", F_FUTURA, 28, 64, 176, R, 70);
        p.blob(L, {{88, 126}, {124, 144}, {164, 128}, {164, 98}, {142, 84, 1}, {142, 62, 1}, {116, 82}, {88, 96}}), p.text("YES", F_FUTURA, 26, 126, 112, 0xffffff, 64);
        p.text("trade an hour of English for", F_HELV, 13, 90, 44, K, 168), p.text("an hour of French - 01 99 00 72 90", F_HELV, 13, 90, 24, K, 168);
        break;
      case 5:  // wheels
        p.all(0xf2f0e8);
        p.fill(0x35302c, 0, 176, 180, 74), p.text("BICYCLE", F_IMPACT, 44, 90, 214, 0xf2f0e8, 160);
        for (float x : {50.f, 130.f}) p.ring(K, x, 116, 27, 4), p.disc(K, x, 116, 4);
        p.line(R, 50, 116, 74, 152, 5), p.line(R, 74, 152, 116, 152, 5), p.line(R, 116, 152, 84, 116, 5), p.line(R, 84, 116, 50, 116, 5), p.line(R, 84, 116, 70, 160, 5), p.line(R, 130, 116, 114, 164, 5), p.brush(K, {{114, 164}, {126, 170}, {132, 162}}, 4), p.slab(K, 58, 158, 26, 7, 3);
        p.text("belonged to a postman", F_MARK, 15, 90, 72, K, 160), p.text("45 " EUR ", knows all the hills", F_MARK, 15, 90, 52, R, 160), p.text("01 99 00 16 84", F_HELV, 20, 90, 24, K, 160);
        break;
      case 6:  // a piano
        p.all(0xe6dcc4);
        p.text("PIANO", F_COPPER, 40, 90, 224, K, 160), p.text("free to a good home", F_BRUSH, 17, 90, 194, R, 160);
        p.slab(K, 24, 88, 132, 88, 4), p.fill(0x3a3a44, 32, 134, 116, 34), p.fill(0xffffff, 24, 112, 132, 18);
        for (int k = 0; k < 15; k++) p.line(K, 24 + k * 8.8f, 112, 24 + k * 8.8f, 130, 1), k % 7 == 2 || k % 7 == 6 ? (void)0 : p.fill(K, 30 + k * 8.8f, 119, 5, 11);
        p.text("4th floor. That is the catch.", F_HELV, 13, 90, 66, K, 164), p.text("01 99 00 90 12", F_HELV, 21, 90, 34, K, 160);
        break;
      case 7:  // a concert, cut out and copied
        p.all(0xf2f2f2);
        for (int k = 0; k < 24; k++) p.poly(0x141414, {{90, 132}, {90 + cosf(k * TAU / 24) * 260, 132 + sinf(k * TAU / 24) * 260}, {90 + cosf(k * TAU / 24 + .13f) * 260, 132 + sinf(k * TAU / 24 + .13f) * 260}});
        p.put(90, 210, 1, .05f, [&] { p.fill(0x141414, -82, -22, 164, 44), p.text("LES RATS", F_IMPACT, 40, 0, 0, 0xf2f2f2, 154); });
        p.disc(0xff3d8b, 90, 128, 46), p.blob(0x141414, {{58, 118}, {66, 144}, {58, 166}, {78, 158}, {102, 158}, {122, 166}, {114, 144}, {122, 118}, {104, 98}, {90, 90}, {76, 98}}), p.disc(0xf2f2f2, 78, 134, 5), p.disc(0xf2f2f2, 102, 134, 5), p.fill(0xf2f2f2, 84, 97, 5, 9), p.fill(0xf2f2f2, 91, 97, 5, 9);
        p.fill(0x141414, 0, 0, 180, 66), p.text("+ 3 bands who can play", F_VCR, 13, 90, 52, 0xf2f2f2, 168), p.text("LE TROU, Friday, 5 " EUR, F_COND, 24, 90, 30, 0xff3d8b, 168), p.text("knock twice", F_VCR, 11, 90, 10, 0xf2f2f2, 160);
        break;
      case 8:  // he sees all
        p.all(0xfbe9a0);
        p.frame(0x7a1f7a, 6, 3);
        p.text("PROFESSOR MIRADOR", F_COPPER, 22, 90, 228, 0x7a1f7a, 158), p.text("great seer and healer", F_BRUSH, 14, 90, 208, K, 156);
        p.blob(0xffffff, {{36, 160, 1}, {90, 194}, {144, 160, 1}, {90, 128}}), p.disc(0x2f8a80, 90, 160, 21), p.disc(K, 90, 160, 10), p.disc(0xffffff, 96, 167, 4), p.brush(0x7a1f7a, {{36, 160}, {90, 196}, {144, 160}, {90, 126}, {36, 160}}, 3);
        p.text("Love, exams, driving test, luck,", F_HELV, 12, 90, 110, K, 154), p.text("lost gloves, return of the cat.", F_HELV, 12, 90, 94, K, 154), p.text("Results in 48 hours", F_HELV, 15, 90, 72, R, 154), p.text("(72 on the RER A)", F_HELV, 11, 90, 57, K, 154), p.text("01 99 00 77 77", F_HELV, 20, 90, 34, 0x7a1f7a, 150), p.text("metro Chateau Rouge", F_HELV, 11, 90, 17, K, 150);
        break;
      case 9:  // boules
        p.all(0x3f8a5a);
        p.text("PETANQUE", F_FUTURA, 34, 90, 226, 0xffffff, 162), p.text("the 11th against the 12th", F_MARK, 15, 90, 200, 0xf2d24a, 160);
        p.disc(0xd9bc84, 90, 120, 80, 56), p.disc(0x8a6a3a, 66, 104, 30, 9), p.disc(0x9aa3ac, 62, 126, 29), p.disc(0xc9d0d6, 56, 134, 15), p.disc(0x9aa3ac, 116, 112, 24), p.disc(0xc9d0d6, 111, 118, 12), p.disc(R, 108, 154, 9);
        for (float y : {118.f, 126.f, 134.f}) p.line(0x6d7680, 40, y, 84, y, 1.5f);
        p.text("Sunday, 3 pm, square Trousseau", F_HELV, 13, 90, 44, 0xffffff, 164), p.text("the losers pay the aperitif", F_MARK, 14, 90, 22, 0xf2d24a, 164);
        break;
      case 10:  // the glove
        p.all(0xf4c6d0);
        p.text("FOUND", F_IMPACT, 50, 90, 220, L, 150), p.text("one glove, red, left", F_MARK, 17, 90, 186, K, 164);
        p.put(94, 116, .56f, -.2f, [&] {
          for (int k = 0; k < 4; k++) p.brush(0xe8392e, {{-30 + k * 24.f, 16}, {-37 + k * 30.f, 84 + 18 * sinf(k * 1.1f)}}, 25, 22);
          p.brush(0xe8392e, {{-36, -30}, {-66, 4}, {-80, 36}}, 26, 22), p.blob(0xe8392e, {{-46, 40}, {-50, -30}, {-36, -72, 1}, {38, -72, 1}, {52, -20}, {54, 24}, {4, 44}}), p.slab(0xf4b93a, -46, -108, 92, 42, 12);
        });
        p.text("on line 5, on a Tuesday", F_MARK, 15, 90, 44, K, 160), p.text("01 99 00 35 61", F_HELV, 20, 90, 20, L, 160);
        break;
      default:  // sums
        p.all(0xffffff);
        for (int k = 0; k < 21; k++) p.line(0xc4d6ee, 0, k * 12.5f, 180, k * 12.5f, 1), p.line(0xc4d6ee, k * 12.5f, 0, k * 12.5f, 250, 1);
        p.line(0xe89a9a, 26, 0, 26, 250, 1.5f);
        p.text("MATHS?", F_CHALK, 40, 98, 222, L, 140), p.text("2 + 2 = 5", F_CHALK, 30, 98, 178, K, 140), p.line(R, 34, 170, 164, 188, 4), p.text("HELP IS NEAR", F_CHALK, 20, 98, 142, R, 140);
        p.text("student, patient,", F_CHALK, 14, 98, 112, L, 140), p.text("12 " EUR " an hour,", F_CHALK, 14, 98, 92, L, 140), p.text("tea included", F_CHALK, 14, 98, 72, L, 140);
        strips("0199006284");
    }
  }

  // ---- onto the walls ----
  static const int W = 1024, H = 768, BIG = 18, UP = 8, LAYERS = BIG + UP / 2, LEVELS = 7;
  static const int PAGE = 64;  // the page of a UV from which on it means one of ours; the atlas stays far below (see "printed signage" in the shader)
  // Each has two pages for itself and lies in the middle of them: at its edges a UV may point a little past it, and must not end up in the next one.
  static vec4 wide(int i) { return {PAGE + 2 * i + .5f + .5f / W, 1 - .5f / H, PAGE + 2 * i + 1.5f - .5f / W, .5f / H}; }
  static vec4 upright(int i) {  // two of them share a layer
    const float a = PAGE + 2 * (BIG + i / 2) + .5f + (i & 1) * .5f;
    return {a + 1.5f / W, 1 - .5f / H, a + .5f - 1.5f / W, .5f / H};
  }
  // Which one hangs there: place is a station or a passage, k counts its frames. Every place has a choice of its own, the same at every visit, and has gone through all of
  // it before one comes again: so neighbours differ, and what hangs here does not hang everywhere.
  static int choose(int place, int k, int n, int few) {
    static const int STEP[] = {5, 7, 11, 13};
    uint32_t h = (uint32_t)place * 2654435761u;
    h ^= h >> 15, h *= 2246822519u, h ^= h >> 13;
    return (int)((h % n + (uint32_t)(k % few) * (n == UP ? 3 + (h >> 8 & 1) * 2 : STEP[h >> 8 & 3])) % n);
  }
  static vec4 wideAt(int place, int k) { return wide(choose(place, k, BIG, 11)); }
  static vec4 uprightAt(int place, int k) { return upright(choose(place + 7777, k, UP, 7)); }

  static void draw(B p, int layer) {
    typedef void (*Fn)(Bill &);
    static const Fn A[BIG] = {linen, umbrellas, coins, parrot, hare, painter, wardrobe, circus, film, tongue, apple, moon, coffee, squares, neighbours, night, bridge, mirrorball};
    static const Fn S_[UP] = {flea, cellar, seat, harvest, jelly, knight, tango, glove};
    if (layer < BIG) return A[layer](p);
    for (int s = 0; s < 2; s++)
      p.put(s * 512.f, 0, 1, 0, [&] {
        CGContextClipToRect(p.g, CGRectMake(0, 0, 512, 768));
        p.w = 512;
        S_[(layer - BIG) * 2 + s](p);
      });
  }
  // 4 x 4 pixels as two colours and, for each of them, how far it lies between the two (S3TC, "DXT1"): drawings of flat colours lose next to nothing.
  static void pack(const uint8_t *px, int stride, uint8_t *out) {
    float c[16][3], m[3] = {}, lo[3], hi[3];
    bool flat_ = true;
    for (int i = 0; i < 16; i++)
      for (int k = 0; k < 3; k++) {
        const uint8_t v = px[(i >> 2) * stride + (i & 3) * 4 + k];
        c[i][k] = v, m[k] += v / 16.f, flat_ &= v == px[k];
      }
    auto word = [](const float *q) { return (int)(clampf(q[0], 0, 255) * 31 / 255 + .5f) << 11 | (int)(clampf(q[1], 0, 255) * 63 / 255 + .5f) << 5 | (int)(clampf(q[2], 0, 255) * 31 / 255 + .5f); };
    auto put = [&](int a, int b, uint32_t bits) {
      if (a < b) std::swap(a, b), bits ^= 0x55555555u;
      if (a == b) bits = 0;
      const uint8_t o[8] = {(uint8_t)a, (uint8_t)(a >> 8), (uint8_t)b, (uint8_t)(b >> 8), (uint8_t)bits, (uint8_t)(bits >> 8), (uint8_t)(bits >> 16), (uint8_t)(bits >> 24)};
      memcpy(out, o, 8);
    };
    if (flat_) {  // 5 or 6 bits alone would tint greys: a third of the way between two of them comes much closer
      struct Two {
        uint8_t a, b;
      };
      static const std::vector<Two> near_ = [] {
        std::vector<Two> o(512);
        for (int six = 0; six < 2; six++)
          for (int v = 0; v < 256; v++) {
            const int n = six ? 63 : 31;
            float best = 1e9f;
            for (int a = 0; a <= n; a++)
              for (int b = std::max(0, a - 6); b <= std::min(n, a + 6); b++) {
                const float d = fabsf((2 * a + b) * 85.f / n - v) + abs(a - b) * .02f;
                if (d < best) best = d, o[six * 256 + v] = {(uint8_t)a, (uint8_t)b};
              }
          }
        return o;
      }();
      const Two x = near_[px[0]], y = near_[256 + px[1]], z = near_[px[2]];
      return put(x.a << 11 | y.a << 5 | z.a, x.b << 11 | y.b << 5 | z.b, 0xAAAAAAAAu);
    }
    float v[3] = {}, far_ = -1;  // the line along which the colours lie: first towards the one furthest from the middle, then turned until it fits
    for (auto &q : c) {
      const float d = (q[0] - m[0]) * (q[0] - m[0]) + (q[1] - m[1]) * (q[1] - m[1]) + (q[2] - m[2]) * (q[2] - m[2]);
      if (d > far_) far_ = d, v[0] = q[0] - m[0], v[1] = q[1] - m[1], v[2] = q[2] - m[2];
    }
    for (int it = 0; it < 4; it++) {
      float n[3] = {};
      for (auto &q : c) {
        const float t = (q[0] - m[0]) * v[0] + (q[1] - m[1]) * v[1] + (q[2] - m[2]) * v[2];
        for (int k = 0; k < 3; k++) n[k] += (q[k] - m[k]) * t;
      }
      const float l = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
      if (l < 1e-6f) break;
      for (int k = 0; k < 3; k++) v[k] = n[k] / l;
    }
    float t0 = 1e9f, t1 = -1e9f;
    for (auto &q : c) {
      const float t = (q[0] - m[0]) * v[0] + (q[1] - m[1]) * v[1] + (q[2] - m[2]) * v[2];
      t0 = std::min(t0, t), t1 = std::max(t1, t);
    }
    for (int k = 0; k < 3; k++) lo[k] = m[k] + v[k] * t0, hi[k] = m[k] + v[k] * t1;
    int a = word(hi), b = word(lo);
    if (a < b) std::swap(a, b);
    float e[4][3];
    auto open = [](int w, float *q) { q[0] = (w >> 11) * 255 / 31.f, q[1] = (w >> 5 & 63) * 255 / 63.f, q[2] = (w & 31) * 255 / 31.f; };
    open(a, e[0]), open(b, e[1]);
    for (int k = 0; k < 3; k++) e[2][k] = (2 * e[0][k] + e[1][k]) / 3, e[3][k] = (e[0][k] + 2 * e[1][k]) / 3;
    uint32_t bits = 0;
    for (int i = 0; i < 16; i++) {
      float best = 1e9f;
      uint32_t at = 0;
      for (uint32_t j = 0; j < 4; j++) {
        const float d = (c[i][0] - e[j][0]) * (c[i][0] - e[j][0]) + (c[i][1] - e[j][1]) * (c[i][1] - e[j][1]) + (c[i][2] - e[j][2]) * (c[i][2] - e[j][2]);
        if (d < best) best = d, at = j;
      }
      bits |= at << (2 * i);
    }
    put(a, b, bits);
  }
  // One layer in all its sizes, packed or, where the driver does not know that, as plain pixels.
  static void render(int layer, bool packed, std::vector<uint8_t> *level) {
    int w = W, h = H;
    std::vector<uint8_t> px((size_t)w * h * 4);
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef g = CGBitmapContextCreate(px.data(), w, h, 8, w * 4, cs, kCGImageAlphaPremultipliedLast);
    CGColorSpaceRelease(cs);
    Bill b(Paint{g, (float)w, (float)h});
    b.all(0xffffff);
    draw(b, layer);
    CGContextRelease(g);
#ifdef __linux__
    for (size_t i = 0; i < px.size(); i += 4) std::swap(px[i], px[i + 2]);
#endif
    for (int l = 0; l < LEVELS; l++, w /= 2, h /= 2) {
      if (l) {
        for (int y = 0; y < h; y++)
          for (int x = 0; x < w * 4; x++) {
            const size_t o = (size_t)(y * 2) * w * 8 + (x >> 2) * 8 + (x & 3), row = (size_t)w * 8;
            px[(size_t)y * w * 4 + x] = (uint8_t)((px[o] + px[o + 4] + px[o + row] + px[o + row + 4] + 2) >> 2);
          }
      }
      const size_t n = packed ? (size_t)w * h / 2 : (size_t)w * h * 4;
      uint8_t *to = level[l].data() + n * layer;
      if (!packed) {
        if (l) memcpy(to, px.data(), n);  // half size is all there is room for then
        continue;
      }
      for (int y = 0; y < h; y += 4)
        for (int x = 0; x < w; x += 4, to += 8) pack(&px[((size_t)y * w + x) * 4], w * 4, to);
    }
  }
  static void paint(const std::function<void(int, const std::function<void(int)> &)> &each) {  // each: does so many things at the same time
    GLint n = 0;
    bool packed = false;
    glGetIntegerv(GL_NUM_EXTENSIONS, &n);
    for (int i = 0; i < n; i++) packed |= !strcmp((const char *)glGetStringi(GL_EXTENSIONS, i), "GL_EXT_texture_compression_s3tc");
    std::vector<uint8_t> level[LEVELS];
    for (int l = packed ? 0 : 1; l < LEVELS; l++) level[l].resize((size_t)(W >> l) * (H >> l) * LAYERS * (packed ? 1 : 8) / 2);
    each(LAYERS, [&](int i) { render(i, packed, level); });
    glGenTextures(1, &R.bills);
    glBindTexture(GL_TEXTURE_2D_ARRAY, R.bills);
    for (int l = packed ? 0 : 1; l < LEVELS; l++) {
      if (packed) glCompressedTexImage3D(GL_TEXTURE_2D_ARRAY, l, 0x8C4C /* sRGB, DXT1 */, W >> l, H >> l, LAYERS, 0, (GLsizei)level[l].size(), level[l].data());
      else glTexImage3D(GL_TEXTURE_2D_ARRAY, l - 1, GL_SRGB8_ALPHA8, W >> l, H >> l, LAYERS, 0, GL_RGBA, GL_UNSIGNED_BYTE, level[l].data());
    }
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAX_LEVEL, packed ? LEVELS - 1 : LEVELS - 2);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameterf(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAX_ANISOTROPY_EXT, 16);
  }
  // A frame of 4 x 3 m that bends with the vault it hangs on, as they do. wall: how far across it stands at a height over the platform; w: which side
  template <class D, class Wall>
  static void onVault(D &d, float w, const Wall &wall, vec4 uv, const Finish &rim) {
    static const int N = 8;
    const float edge = .14f, foot = .70f;
    float y[N + 3], y_ = foot, s = 0;  // heights of its edges, of the paper's and of the bends between them, measured along the wall
    y[0] = foot;
    for (int i = 1; i < N + 3; i++) {
      const float to = i == N + 2 ? 3 + 2 * edge : edge + 3.f * (i - 1) / N;
      while (s < to) {
        const float a = y_ + .01f;
        s += len(vec2{.01f, wall(w, a) - wall(w, y_)}), y_ = a;
      }
      y[i] = y_;
    }
    auto at = [&](float x, int i, float off) { return vec3{x, y[i], wall(w, y[i]) - w * off}; };
    const float X = 2 + edge, back = .055f, front = .08f;
    for (int i = 0; i < N + 2; i++) {
      d.face(at(-X, i, back), at(X, i, back), at(X, i + 1, back), at(-X, i + 1, back), {0, -.3f, -w}, rim);
      for (float e : {-X, X}) d.face(at(e, i, 0), at(e, i, back), at(e, i + 1, back), at(e, i + 1, 0), {e, 0, 0}, rim);
    }
    d.face(at(-X, 0, 0), at(X, 0, 0), at(X, 0, back), at(-X, 0, back), {0, -1, 0}, rim);
    d.m.st = S(0xffffff, M_SIGN, .45f, .15f);
    for (int i = 0; i < N; i++) {
      const vec3 a = at(w * 2, i + 1, front), b = at(-w * 2, i + 1, front), c = at(-w * 2, i + 2, front), e = at(w * 2, i + 2, front);
      d.m.quadUV(a, b, c, e, {uv.x, lerp(uv.y, uv.w, (float)i / N), uv.z, lerp(uv.y, uv.w, (i + 1.f) / N)});
    }
  }
};
#undef EUR
