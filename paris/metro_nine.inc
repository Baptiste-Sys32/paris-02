// ============================================================================
//  THE METRO OF PARIS: PLATFORM HALLS OF LINE 9
//     What its halls have that the others lack: frames of honey clay with rows
//     of leaves and a palm over each poster, names in old letters, white tiled
//     boxes and long cabinets along the walls, and the few that are like no
//     other. Included by metro_looks.inc, whose codes and tools are used here.
// ============================================================================
// How long a line of print is, without drawing it.
static float printed(const char *say, const char *font, float size) {
  CFStringRef fs = CFStringCreateWithCString(nullptr, font, kCFStringEncodingUTF8), str = CFStringCreateWithCString(nullptr, say, kCFStringEncodingUTF8);
  CTFontRef f = CTFontCreateWithName(fs, size, nullptr);
  const void *k[] = {kCTFontAttributeName, kCTForegroundColorFromContextAttributeName}, *v[] = {f, kCFBooleanTrue};
  CFDictionaryRef d = CFDictionaryCreate(nullptr, k, v, 2, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
  CFAttributedStringRef a = CFAttributedStringCreate(nullptr, str, d);
  CTLineRef ln = CTLineCreateWithAttributedString(a);
  const float w = (float)CTLineGetTypographicBounds(ln, nullptr, nullptr, nullptr);
  CFRelease(ln), CFRelease(a), CFRelease(d), CFRelease(f), CFRelease(fs), CFRelease(str);
  return w;
}
// Letters of clay in one line, h high, in the middle of what is x0 to x1: what stands between two ~ is half as high and sits on the same line.
static void clayLetters(Paint &p, const std::string &say, const char *font, float size, float x0, float x1, float mid, unsigned c) {
  std::vector<std::string> part(1);
  for (char a : say)
    if (a == '~') part.push_back("");
    else part.back() += a;
  auto high = [&](size_t i) { return i & 1 ? size * .56f : size; };
  float all = 0;
  for (size_t i = 0; i < part.size(); i++) all += printed(part[i].c_str(), font, high(i));
  const float k = std::min(1.f, (x1 - x0) / all);
  float x = (x0 + x1 - all * k) * .5f;
  for (size_t i = 0; i < part.size(); i++) {
    const float s = high(i) * k, w = printed(part[i].c_str(), font, s);
    p.text(part[i].c_str(), font, s, x, mid - (size * k - s) * .36f, c, 1e9f, -1), x += w;
  }
}

void LookArt::nine(const std::function<void(vec4 &, int, int, const std::function<void(Paint &)> &)> &add) {
  auto grey = [](float g) { return Kit::hex(vec3{g, g, g}); };
  // clay: painted in greys, it takes the colour of what it lies on
  add(clay, 1024, 40, [=](Paint &p) {  // 4.6 m of a round moulding with two rows of leaves and a string of pearls between them
    for (int y = 0; y < 40; y++) p.fill(grey(.58f + .28f * sinf(PI * (y + .5f) / 40)), 0, y, 1024, 1.2f);
    p.fill(0x5a5a5a, 0, 0, 1024, 2), p.fill(0x6a6a6a, 0, 38, 1024, 2), p.fill(0xffffff, 0, 35, 1024, 1.6f);
    for (int i = 0; i < 32; i++) {
      const float x = i * 32.f + 16;
      for (float e : {-1.f, 1.f}) {
        p.poly(0x606060, {{x - 15, 20 + e}, {x - 5, 20 + e * 12.5f}, {x + 15, 20 + e * 15}, {x + 7, 20 + e * 4}});
        p.poly(0xf4f4f4, {{x - 13, 20 + e * 2}, {x - 4, 20 + e * 10.5f}, {x + 11, 20 + e * 12.6f}, {x + 5, 20 + e * 5}});
        p.line(0x8a8a8a, x - 11, 20 + e * 2.6f, x + 8, 20 + e * 10.8f, 1.3f);
      }
      p.disc(0x5c5c5c, x + 16, 20, 4), p.disc(0xffffff, x + 15.4f, 20.8f, 2.8f);
    }
  });
  add(crest, 384, 112, [=](Paint &p) {  // a palm between two flowers, and a long scroll that runs out to either side, on a double bar with pearls
    auto stroke = [&](const std::vector<vec3> &q) {  // x, y, how thick
      for (int pass = 0; pass < 3; pass++)
        for (size_t i = 0; i + 1 < q.size(); i++) p.line(pass == 0 ? 0x565656 : pass == 1 ? 0xc2c2c2 : 0xffffff, q[i].x, q[i].y + (pass == 2 ? q[i].z * .18f : 0), q[i + 1].x, q[i + 1].y + (pass == 2 ? q[i + 1].z * .18f : 0), q[i].z * (pass == 0 ? 1.36f : pass == 1 ? 1 : .34f));
    };
    for (float s : {-1.f, 1.f}) {
      std::vector<vec3> q;
      for (int i = 0; i <= 12; i++) {
        const float t = i / 12.f, r = 1 - t;
        const vec2 b = vec2{24, 22} * (r * r * r) + vec2{76, 18} * (3 * r * r * t) + vec2{112, 62} * (3 * r * t * t) + vec2{156, 60} * (t * t * t);
        q.push_back({192 + s * b.x, b.y, lerp(12.f, 8.f, t)});
      }
      for (int i = 1; i <= 16; i++) {  // and rolls itself up
        const float t = i / 16.f, a = PI * .5f - t * TAU * 1.30f, r = lerp(23.f, 4.f, t);
        q.push_back({192 + s * (156 + r * cosf(a)), 37 + r * sinf(a), lerp(8.f, 5.f, t)});
      }
      stroke(q), stroke({{192 + s * 84, 38, 7}, {192 + s * 100, 24, 6}, {192 + s * 118, 22, 4}});  // a leaf that hangs from it
      for (int pass = 0; pass < 2; pass++)
        for (int k = 0; k < 6; k++) p.disc(pass ? 0xe8e8e8 : 0x565656, 192 + s * 60 + 10.5f * cosf(k * TAU / 6 + .5f), 66 + 10.5f * sinf(k * TAU / 6 + .5f), pass ? 6.6f : 8.6f);
      p.disc(0x707070, 192 + s * 60, 66, 5.4f), p.disc(0xffffff, 192 + s * 60 - .6f, 67, 3.6f);
    }
    for (int k = 4; k >= 0; k--)  // the leaves of the palm, the outer ones first
      for (float s : {-1.f, 1.f}) {
        const float a = PI * .5f + s * k * .30f, L = 82 - k * 9.f;
        const vec2 o{192, 26}, d{cosf(a), sinf(a)}, n{-d.y, d.x};
        for (int pass = 0; pass < 2; pass++) {
          const float w = pass ? 6.4f : 8.8f, l = pass ? L - 3 : L;
          p.poly(pass ? 0xd8d8d8 : 0x565656, {o, o + d * (l * .55f) + n * w, o + d * l, o + d * (l * .55f) - n * w});
        }
        p.line(0xffffff, o.x + d.x * 10, o.y + d.y * 10, o.x + d.x * (L - 12), o.y + d.y * (L - 12), 1.6f);
      }
    p.disc(0x565656, 192, 24, 15, 11), p.disc(0xe4e4e4, 192, 25, 12, 8.6f);
    p.fill(0x565656, 96, 0, 192, 19), p.fill(0xcccccc, 98, 1, 188, 7), p.fill(0xffffff, 98, 5.5f, 188, 1.6f);
    for (float x = 103; x < 286; x += 8) p.disc(0xdedede, x, 13, 3.4f), p.disc(0xffffff, x - .6f, 14, 1.6f);
  });
  add(cabin[0], 720, 228, [](Paint &p) {  // the front of a long cabinet: white doors over grey ones, and a wave of dark grey that breaks at either end
    p.all(0xecebe5), p.fill(0x1a1a1b, 0, 0, 720, 12), p.fill(0x9ea1a2, 0, 12, 720, 70), p.fill(0xb9bbba, 0, 82, 720, 3);
    for (int i = 0; i < 4; i++) p.fill(i & 1 ? 0xf6f5f0 : 0xdcdad3, 0, 216 + i * 3.f, 720, 3);
    for (int i = 1; i < 6; i++) p.fill(0x7f8180, i * 120.f - 1, 12, 2, 204);
    for (int i = 0; i < 6; i++) {
      p.fill(0x3a3c3d, i * 120.f + 106, 128, 5, 18);
      for (int k = 0; k < 5; k++) p.fill(0x77797a, i * 120.f + 34, 30 + k * 7.f, 52, 3);
    }
    for (float s : {0.f, 1.f}) {
      auto X = [&](float x) { return s > 0 ? 720 - x : x; };
      std::vector<vec2> q{{X(0), 12}, {X(0), 150}};
      for (int i = 0; i <= 12; i++) q.push_back({X(110 * i / 12.f), 12 + 138 * powf(1 - i / 12.f, 2.2f)});
      p.poly(0x4a4d50, q);
    }
  });
  add(cabin[1], 72, 228, [](Paint &p) {  // its end: the crest of that wave, and two drops
    p.all(0xecebe5), p.fill(0x1a1a1b, 0, 0, 72, 12);
    std::vector<vec2> q{{0, 12}};
    for (int i = 0; i <= 14; i++) q.push_back({44 * sinf(PI * .5f * i / 14), 60 + 108 * (1 - cosf(PI * .5f * i / 14))});
    for (int i = 0; i <= 10; i++) q.push_back({44 + 12 * sinf(PI * i / 10), 168 - 44 * i / 10.f});
    q.push_back({72, 92}), q.push_back({72, 12});
    p.poly(0x4a4d50, q), p.disc(0xf8f8f4, 30, 60, 6), p.disc(0xf8f8f4, 46, 76, 4);
  });
  for (int i = 0; i < 2; i++)
    add(pairs[i], 512, 40, [=](Paint &p) {  // short tubes, two and two between white holders; 0: nothing round them, 1: each pair in a bay of a pale tray
      if (i) p.all(0xa9aba8), p.fill(0xd4d5d1, 0, 0, 512, 2), p.fill(0xd4d5d1, 0, 38, 512, 2);
      for (int k = 0; k < 4; k++) {
        const float x = k * 128.f;
        if (i) p.fill(0x6e706e, x + 9, 4, 110, 32);
        for (float y : {8.f, 26.f}) p.fill(0xfffdf4, x + 17, y, 94, 6);
        for (float e : {13.f, 108.f}) p.fill(0xe6e6e0, x + e, 3, 7, 34);
      }
    });
  add(pane_, 200, 146, [](Paint &p) {  // the brass rim of a show case, nothing in its middle
    p.frame(0x6a4c1c, 5.5f, 11), p.frame(0xd8ac4a, 5.5f, 8), p.frame(0xf4d88c, 4, 2);
  });
  add(lockers, 260, 170, [](Paint &p) {  // small square doors of steel, two and two over one another
    p.all(0x9a9c9e);
    for (int i = 0; i < 5; i++)
      for (int k = 0; k < 3; k++) {
        const float x = i * 52.f + 3, y = k * 56.f + 3;
        p.fill(0x55575a, x - 1.5f, y - 1.5f, 49, 53), p.fill((i + k) & 1 ? 0xa6a8aa : 0xb0b2b4, x, y, 46, 50), p.fill(0xd0d2d4, x, y + 48, 46, 2), p.disc(0x3a3c3e, x + 39, y + 25, 2.6f);
      }
  });
}

// ---- frame l: a moulding of clay with leaves ----
void HallDress::leafy(MB &m, const std::vector<Knot> &e, float r) const {  // the closed line runs along its middle; every side of the frame begins with a whole leaf
  const vec4 uv = Dig::inner(LookArt::clay);
  m.st = S(k.rim, M_SIGN, .24f, .02f);
  for (size_t i = 0; i < e.size(); i++) {
    const Knot &a = e[i], &b = e[(i + 1) % e.size()];
    const float u1 = lerp(uv.x, uv.z, std::min(1.f, len(b.p - a.p) / 4.6f));
    const uint32_t v = (uint32_t)m.out->v.size();
    for (const Knot *q : {&a, &b}) {
      const float u = q == &a ? uv.x : u1;
      m.vert(q->p - q->o * r, norm(q->n * .7f - q->o), {u, uv.y}), m.vert(q->p + q->n * (r * .62f), q->n, {u, (uv.y + uv.w) * .5f}), m.vert(q->p + q->o * r - q->n * .03f, norm(q->n * .7f + q->o), {u, uv.w});
    }
    for (uint32_t j = 0; j < 2; j++) m.tri(v + j, v + 3 + j, v + 4 + j), m.tri(v + j, v + 4 + j, v + 1 + j);
  }
}
// What stands on it: p the middle of its upper edge, a to the right, up along the wall, n into the hall; flat: beside a track, where a train passes close by.
void HallDress::palm(MB &m, vec3 p, vec3 a, vec3 up, vec3 n, float X, bool flat) const {
  const vec3 o = p + n * (flat ? .012f : .055f) - up * .03f, h = up * .43f + n * (flat ? .02f : .17f);  // it leans away from the wall
  m.st = S(k.rim, M_SIGN, .22f, .03f);
  pane(m, o - a * .77f, o + a * .77f, o + a * .77f + h, o - a * .77f + h, n, Dig::inner(LookArt::crest));
  m.st = S(rgb(k.rim) * .92f, M_PLAIN, .2f);
  for (float e : {-1.f, 1.f}) {  // a knob on either corner
    if (flat) break;
    const vec3 c = p + a * (e * X) + n * .03f;
    const uint32_t v = m.vert(c + n * .10f, n, {0, 0});
    for (int i = 0; i <= 6; i++) {
      const vec3 d = a * cosf(TAU * i / 6) + up * sinf(TAU * i / 6);
      m.vert(c + d * .13f, norm(d + n * .5f), {0, 0});
    }
    for (int i = 0; i < 6; i++) m.tri(v, v + 1 + i, v + 2 + i);
  }
}

// The stretches of a line of lamps between low slabs that cross the hall, see HALL_RIB: under those hang simple tubes.
std::vector<vec2> HallDress::between(float a, float b) const {
  std::vector<vec2> o{{a, b}};
  for (auto &r : HALL_RIB)
    if (r.plaster && !strcmp(r.line, k.line) && !strcmp(r.name, k.name)) {
      const float x = r.u - r.wide * .5f - .05f, y = r.u + r.wide * .5f + .05f;
      std::vector<vec2> n;
      for (vec2 q : o) {
        if (std::min(q.y, x) - q.x > .5f) n.push_back({q.x, std::min(q.y, x)});
        if (q.y - std::max(q.x, y) > .5f) n.push_back({std::max(q.x, y), q.y});
      }
      o = n;
    }
  return o;
}

// ---- things along the walls ----
void HallDress::item9(Dig &d, float u, char what, float g, int &ad) const {
  const float bent = s.bend == 0 ? 0 : fabsf(s.bend) * .6f;
  switch (what) {
    case 'x': {  // a frame whose paper was taken down: plain blue on the right, plain green on the left
      poster(u, 0, g, Posters::wideAt(stn, 0), 4, 3, .50f, k.frame);
      Hung(w, g, u, -2, 2, .50f, w.face[g < 0].up(.50f, 3)).sheet(.052f, S(g > 0 ? 0x2c5f9e : 0x2f7a48, M_PLAIN, .5f));
      break;
    }
    case 'Z': {  // a box of white tiles with a door of steel, its lowest rows in the colour of the skirting or of the bench
      const float X = 1.05f, H = 2.32f, in = g * (.03f + X * X * bent), v = V(g, 0) - g * .50f, V0 = V(g, 1.4f) + in, V1 = V(g, H) + in;
      const HallSkin t = hallSkin('b', TILE_WHITE), f = hallSkin('b', k.on == 't' ? k.base : k.skirt ? k.skirt : TILE_WHITE);
      laid(d.m, t.k, [&] {
        d.along(-X, X, v, 0, .15f, -g, f.f), d.along(-X, X, v, .15f, H, -g, t.f);
        for (float e : {-X, X}) d.face({e, 0, v}, {e, 0, V0}, {e, .15f, V0}, {e, .15f, v}, {e, 0, 0}, f.f), d.face({e, .15f, v}, {e, .15f, V0}, {e, H, V0}, {e, H, v}, {e, 0, 0}, t.f);
      });
      d.face({-X, H, v}, {X, H, v}, {X, H, V1}, {-X, H, V1}, {0, 1, 0}, white);
      const vec4 b = LookArt::box;
      d.sign({g * .18f, 1.13f, v - g * .008f}, .92f, 1.92f, {0, 0, -g}, {b.x, lerp(b.y, b.w, .06f), lerp(b.x, b.z, .5f), b.w}, .02f);
      d.hard({-X, 0, v}, {X, H, V0 + g * .3f}, SF_BRICK);
      break;
    }
    case 'E': {  // a long cabinet with rounded edges
      const float X = 3.0f, H = 1.95f, in = s.bend == 0 ? 0 : g * (.03f + X * X * bent), v = V(g, 0) - g * .56f, V1 = V(g, H) + in, c = .13f;
      const vec4 f = LookArt::cabin[0], e_ = LookArt::cabin[1];
      const float y0 = lerp(f.y, f.w, .93f);
      const vec3 to{0, 0, -g};
      d.m.st = print(.02f, .35f);
      pane(d.m, {g * (X - c), 0, v}, {-g * (X - c), 0, v}, {-g * (X - c), H - c, v}, {g * (X - c), H - c, v}, to, {f.x, f.y, f.z, y0});
      pane(d.m, {g * (X - c), H - c, v}, {-g * (X - c), H - c, v}, {-g * (X - c), H, v + g * c}, {g * (X - c), H, v + g * c}, {0, 1, -g}, {f.x, y0, f.z, f.w});
      for (float e : {-1.f, 1.f}) {
        pane(d.m, {e * (X - c), 0, v}, {e * X, 0, v + g * c}, {e * X, H - c, v + g * c}, {e * (X - c), H - c, v}, {e, 0, -g}, {f.x, f.y, lerp(f.x, f.z, .02f), y0});
        pane(d.m, {e * X, 0, v + g * c}, {e * X, 0, v + g * .80f}, {e * X, H, v + g * .80f}, {e * X, H, v + g * c}, {e, 0, 0}, e * g > 0 ? vec4{e_.z, e_.y, e_.x, e_.w} : e_);
        d.face({e * (X - c), H - c, v}, {e * X, H - c, v + g * c}, {e * (X - c), H, v + g * c}, {e * (X - c), H - c, v}, {e, 1, -g}, white);
        d.face({e * (X - c), H, v + g * c}, {e * X, H - c, v + g * c}, {e * X, H, v + g * c}, {e * (X - c), H, v + g * c}, {0, 0, -g}, white);
      }
      d.face({-X, H, v + g * c}, {X, H, v + g * c}, {X, H, V1}, {-X, H, V1}, {0, 1, 0}, white);
      d.hard({-X, 0, v}, {X, H, V(g, 1.4f) + g * .3f}, SF_METAL);
      break;
    }
    case 'q': {  // seats under a poster, and beside them a shelf of bright steel to lean on
      poster(u, 0, g, Posters::wideAt(stn, ad++), 4, 3, .50f, k.frame);
      seats(d, -SHELF9, g);
      const float v = V(g, .75f), X = .86f;
      const Finish f = S(0xc4c8ca, M_METAL, .26f, 0, .85f);
      d.face({SHELF9 - X, .75f, v - g * .24f}, {SHELF9 + X, .75f, v - g * .24f}, {SHELF9 + X, .79f, v - g * .03f}, {SHELF9 - X, .79f, v - g * .03f}, {0, 1, -g * .2f}, f);
      d.face({SHELF9 - X, .69f, v - g * .25f}, {SHELF9 + X, .69f, v - g * .25f}, {SHELF9 + X, .75f, v - g * .24f}, {SHELF9 - X, .75f, v - g * .24f}, {0, 0, -g}, f);
      for (float e : {-.6f, .6f}) d.face({SHELF9 + e, .48f, v}, {SHELF9 + e, .48f, v}, {SHELF9 + e, .70f, v - g * .23f}, {SHELF9 + e, .72f, v}, {1, 0, 0}, steel), d.face({SHELF9 + e, .48f, v}, {SHELF9 + e, .48f, v}, {SHELF9 + e, .70f, v - g * .23f}, {SHELF9 + e, .72f, v}, {-1, 0, 0}, steel);
      d.hard({SHELF9 - X, .60f, v - g * .25f}, {SHELF9 + X, .79f, v}, SF_METAL, true);
      break;
    }
    case 'H': case 'J': {  // a poster in a frame of steel that leans out over the platform, with two short tubes over it
      const float X = 1.95f, y0 = .62f, y1 = 3.02f, V_ = V(g, 1), v0 = V_ - g * .06f, v1 = V_ - g * .42f, b = .055f, slope = (v1 - v0) / (y1 - y0);
      const Finish f = S(k.rim, M_METAL, .30f, 0, .8f), dark = S(0x9b9ea0, M_PLAIN, .5f);
      auto at = [&](float x, float y, float out) { return vec3{x, y, v0 + slope * (y - y0) - g * out}; };
      d.face(at(-X - b, y0 - b, 0), at(X + b, y0 - b, 0), at(X + b, y1 + b, 0), at(-X - b, y1 + b, 0), {0, -.1f, -g}, f);
      d.m.st = print(.20f), pane(d.m, at(g * X, y0, .014f), at(-g * X, y0, .014f), at(-g * X, y1, .014f), at(g * X, y1, .014f), {0, -.1f, -g}, Dig::inner(Posters::wideAt(stn, ad++)));
      for (float e : {-X - b, X + b}) d.face(at(e, y0 - b, 0), at(e, y1 + b, 0), {e, y1 + b, V_}, {e, y0 - b, V_}, {e, 0, 0}, dark);
      for (float e : {-1.f, 1.f}) {
        const float x = e * .92f, y = y1 + .15f, z = v1 - g * .20f;
        d.m.st = S(0xfffdf4, M_GLOW, .4f, .20f), d.m.box({x, y, z}, {.56f, .024f, .024f}, 1 | 2);
        for (float o : {-.60f, .60f}) d.m.st = steel, Kit::strut(d.m, {x + o, y1 + .03f, v1}, {x + o, y + .02f, z}, .05f, .05f);
      }
      d.hard({-X, .60f, V_ - g * .22f}, {X, 3.0f, V_}, SF_METAL, true);
      if (what == 'J') seats(d, 0, g);
      break;
    }
    case 'w': case 'z': {  // three show cases in rims of brass: a bill in each but the last, which stands empty
      const float v = g * STEEL9, y0 = .80f, y1 = 2.06f, X = .90f;
      for (int i = 0; i < 3; i++) {
        const float x = g * (1 - i) * 1.90f;
        d.along(x - X, x + X, v - g * .012f, y0, y1, -g, S(0x2a2b2d, M_PLAIN, .5f));
        const bool bare = i == 2 && what == 'w';
        bare ? d.along(x - .80f, x + .80f, v - g * .020f, .88f, 1.98f, -g, S(0xc9cac4, M_PLAIN, .35f, .05f)) : d.sign({x, 1.43f, v - g * .020f}, 1.50f, 1.12f, {0, 0, -g}, Posters::wideAt(stn, ad++), .16f);
        d.sign({x, (y0 + y1) * .5f, v - g * .055f}, 2 * X, y1 - y0, {0, 0, -g}, LookArt::pane_, .04f);
        for (float e : {-X, X}) d.across(std::min(v, v - g * .055f), std::max(v, v - g * .055f), x + e, y0, y1, e, S(0xb98a34, M_METAL, .3f, 0, .7f));
        d.deck(x - X, x + X, v - g * .055f, v, y1, S(0xb98a34, M_METAL, .3f, 0, .7f)), d.deck(x - X, x + X, v - g * .055f, v, y0, S(0x8a6420, M_METAL, .4f, 0, .6f), -1);
      }
      if (what == 'z') seats(d, 0, g);
      break;
    }
    case 'k': {  // lockers of steel, and a map let into them
      const float v = g * STEEL9, X = 1.02f;
      d.block({-X, .76f, v - g * .14f}, {X, 2.09f, v}, S(0x8d8f92, M_METAL, .4f, 0, .5f), g > 0 ? 32 : 16);
      d.sign({0, 1.425f, v - g * .146f}, 2 * X, 1.33f, {0, 0, -g}, LookArt::lockers, .02f), d.sign({0, 1.44f, v - g * .152f}, 1.18f, .99f, {0, 0, -g}, LookArt::map[(ad + stn) & 1], .06f);
      break;
    }
  }
}

// ---- z: a hall of steel and brass of the fifties. A liner stands upright before the walls: a dark recess, a plinth of ochre, show cases, a brushed band with the name in single letters, a
// round moulding, and a lip with bare tubes under it; over the platforms sheets of steel lie level and then climb to the crown, where the old tiles show ----
void HallDress::steel9(float g) const {
  const Cuts all = along(-half + .27f, half - .27f);
  const Finish sheet = S(0x8d8f92, M_METAL, .50f, 0, .35f), dull = S(0x808386, M_METAL, .62f, 0, .25f), dark = S(0x151517, M_PLAIN, .6f), ochre = S(0xd9a02e, M_PLAIN, .22f), seam = S(0x3a3c3f, M_PLAIN, .6f);
  auto P = [&](float in, float y) { return vec3{g * (STEEL9 - in), UP + y, 0}; };  // in: how far it stands into the hall
  const vec3 eye{0, UP + 1.5f, 0};
  w.sweep(all, {P(-.12f, 0), P(-.12f, .11f), P(.06f, .11f)}, eye, false, dark);
  w.sweep(all, {P(.06f, .11f), P(.06f, .70f), P(0, .74f)}, eye, false, ochre);
  w.sweep(all, {P(0, .74f), P(0, 2.12f)}, eye, false, sheet);
  w.sweep(all, {P(.02f, 2.12f), P(.03f, 2.72f)}, eye, false, S(0xa2a4a6, M_METAL, .34f, 0, .6f));
  w.sweep(all, {P(.03f, 2.72f), P(.09f, 2.74f), P(.12f, 2.79f), P(.09f, 2.84f), P(.03f, 2.86f)}, {g * STEEL9, UP + 2.79f, 0}, true, S(0xb4b6b8, M_METAL, .25f, 0, .8f), true);
  w.sweep(all, {P(.03f, 2.90f), P(.36f, 2.92f)}, eye, false, S(0xc9c9c2, M_PLAIN, .5f)), w.sweep(all, {P(.36f, 2.92f), P(.40f, 3.18f)}, eye, false, sheet);
  const float in = 3.40f, up = 2.45f, top_ = h.top(up) + .02f;
  w.sweep(all, {P(.40f, 3.20f), {g * in, UP + 3.20f, 0}}, eye, false, dull), w.sweep(all, {{g * in, UP + 3.20f, 0}, {g * up, UP + top_, 0}}, eye, false, sheet);
  glow(7.2f, {{g * (STEEL9 - .30f), 2.905f}, {g * (STEEL9 - .12f), 2.895f}}, LookArt::gaps, .32f);
  for (int i = 1, n = (int)roundf(2 * half / 2.1f); i < n; i++) {  // the joints of the sheets
    Dig d = here(-half + i * 2 * half / n);
    d.face({-.008f, 3.194f, g * in}, {.008f, 3.194f, g * in}, {.008f, 3.194f, g * (STEEL9 - .42f)}, {-.008f, 3.194f, g * (STEEL9 - .42f)}, {0, -1, 0}, seam);
    const vec3 n_ = norm(vec3{0, -(in - up), -g * (top_ - 3.20f)}) * .006f;
    d.face(vec3{-.008f, 3.20f, g * in} + n_, vec3{.008f, 3.20f, g * in} + n_, vec3{.008f, top_, g * up} + n_, vec3{-.008f, top_, g * up} + n_, n_, seam);
  }
  const int n = (int)roundf(2 * half / 13);
  for (int i = 0; i < n; i++) here(-half + (i + .5f) * 2 * half / n).sign({0, 2.42f, g * (STEEL9 - .035f)}, k.pw, k.ph, {0, 0, -g}, name, .05f);
  w.wall(all, {g * STEEL9, 0}, g, .32f, -.2f + UP, UP + 3.2f, SF_METAL);
  HallWall &f = w.face[g < 0];  // from now on things hang on the steel
  f.u.clear(), f.cut.clear(), f.corner = {{g * STEEL9, 0}, {g * STEEL9, 3.1f}}, f.add(all, -half + .27f, half - .27f);
}

// ---- under the deck of steel at La Muette: a net that sags from beam to beam, stones that carry the beams, short tubes across every other one ----
void HallDress::netting() const {
  const float a = -half + .27f, L = 2 * half - .54f, y0 = h.CROWN - .62f, X = 5.6f;
  const int n = (int)roundf(L / 4.4f);  // as girders() has it
  const Finish net = S(0x7d8083, M_FENCE, .8f), stone = S(0xb9b2a2, M_STONE, .85f, 0, .5f);
  laid(w.m, {1, 1}, [&] {
    for (int i = 0; i < n; i++) {
      Dig d = here(a + L * (i + .5f) / n);
      const float b = L / n * .5f, sag = .13f + .05f * (i % 3);
      for (int j = 0; j < 4; j++) {
        const float x0 = -b + b * .5f * j, x1 = x0 + b * .5f, f0 = 1 - (x0 / b) * (x0 / b), f1 = 1 - (x1 / b) * (x1 / b);
        d.face({x0, y0 - sag * f0, -X}, {x1, y0 - sag * f1, -X}, {x1, y0 - sag * f1, X}, {x0, y0 - sag * f0, X}, {0, -1, 0}, net);
      }
    }
  });
  for (int i = 0; i <= n; i++) {
    Dig d = here(a + L * i / n);
    for (float g : {-1.f, 1.f}) {
      const float v = V(g, 1);
      d.block({-.24f, 3.46f, v - g * .30f}, {.24f, y0 + .02f, v}, stone, 8 | (g > 0 ? 32 : 16)), d.block({-.17f, 3.22f, v - g * .17f}, {.17f, 3.46f, v}, stone, 8 | (g > 0 ? 32 : 16));
      if (i & 1 && i < n) d.m.st = S(0xfffdf4, M_GLOW, .4f, .20f), d.m.box({0, y0 - .07f, g * 1.75f}, {.026f, .026f, .60f}, 16 | 32), d.block({-.05f, y0 - .045f, g * 1.75f - .66f}, {.05f, y0, g * 1.75f + .66f}, S(0x77797b, M_PLAIN, .5f), 8);
    }
    if (i < n) {  // a bundle of cables lies on the net
      Dig e = here(a + L * (i + .5f) / n);
      const float b = L / n * .5f, sag = .13f + .05f * (i % 3);
      for (int j = 0; j < 4; j++) {
        const float x0 = -b + b * .5f * j, x1 = x0 + b * .5f, y1 = y0 - .014f - sag * (1 - (x0 / b) * (x0 / b)), y2 = y0 - .014f - sag * (1 - (x1 / b) * (x1 / b));
        for (float v : {-3.1f, 2.7f}) e.face({x0, y1, v}, {x1, y2, v}, {x1, y2, v + .11f}, {x0, y1, v + .11f}, {0, -1, 0}, black);
      }
    }
  }
}

// ---- v: large sheets screwed over what crumbles in a vault ----
static const struct {
  const char *name;
  float u, v, wide, high, turn;  // its middle along and across; along the hall and round the vault; how far its upper edge is pushed aside
} HALL_SHEET[] = {
    {"Havre - Caumartin", -27, 3.4f, 2.6f, 1.5f, .10f}, {"Havre - Caumartin", -16, -2.2f, 1.9f, 2.0f, -.12f}, {"Havre - Caumartin", -13.4f, -2.0f, 1.9f, 1.4f, 0}, {"Havre - Caumartin", -3, 1.0f, 3.2f, 1.6f, .06f},
    {"Havre - Caumartin", 8, 3.8f, 1.7f, 1.4f, 0},     {"Havre - Caumartin", 12, -3.4f, 2.8f, 1.5f, -.08f}, {"Havre - Caumartin", 21, .2f, 2.0f, 2.2f, .05f},   {"Havre - Caumartin", 30, -2.8f, 2.4f, 1.3f, 0},
    {"Alma - Marceau", -43, 1.2f, 2.4f, 1.3f, 0},      {"Alma - Marceau", -39.6f, .4f, 2.4f, 1.3f, 0},
};
void HallDress::sheets9() const {
  const Finish f = S(!strcmp(k.name, "Alma - Marceau") ? 0xc9ccca : 0xe0d8c4, M_PLAIN, .6f);
  for (auto &q : HALL_SHEET) {
    if (strcmp(q.name, k.name)) continue;
    Dig d = here(q.u);
    const float a = acosf(clampf((q.v - h.C) / h.W, -1, 1)), r = lerp(h.RISE, h.W, fabsf(sinf(a))), da = q.high / r * .5f;
    auto P = [&](float x, float t) { return vec3{x, h.SP + (h.RISE - .035f) * sinf(a + t * da), h.C + (h.W - .035f) * cosf(a + t * da)}; };
    const int n = std::max(2, (int)ceilf(2 * da / .11f));
    for (int i = 0; i < n; i++) {
      const float t0 = -1 + 2.f * i / n, t1 = -1 + 2.f * (i + 1) / n, x0 = q.turn * t0, x1 = q.turn * t1, X = q.wide * .5f;
      d.face(P(x0 - X, t0), P(x0 + X, t0), P(x1 + X, t1), P(x1 - X, t1), {0, -1, -(h.C + h.W * cosf(a)) * .2f}, f);
    }
  }
}
// ---- m: single upright bands of paler tiles in a wall of coloured ones ----
void HallDress::paler(float g) const {
  const HallSkin t = hallSkin(k.tile, 0xf0a03a);
  for (int i = 0, n = (int)roundf(2 * half / 9.4f); i < n; i++) {
    const float u = -half + (i + .5f) * 2 * half / n + g * 1.3f;
    laid(w.m, t.k, [&] { Hung(w, g, u, -.30f, .30f, .02f, k.paint - .12f, .02f).sheet(.008f, t.f); });
  }
}

// ---- j: the vault stops short, and the rest of the hall lies under a low level deck on pillars, with dark blue walls behind them ----
std::vector<float> HallDress::pillars9(float half) {  // where they stand along it, clear of the boards that hang there
  std::vector<float> o;
  for (float u = LOW9 + 3.4f; u < half - 5; u += 6.4f) o.push_back(u);
  return o;
}
void HallDress::lowHall() const {
  static constexpr float Y = 3.40f;
  const Cuts c = along(LOW9, half - .26f);
  const float X = h.out(Y) + .04f;
  w.sheet(c, {-X, UP + Y, 0}, {X, UP + Y, 0}, false, S(0xc2c3bf, M_CORRUGATE, .6f));
  Dig d = here(LOW9), e = here(half - .27f);
  d.block({-.16f, Y - .10f, -X}, {.16f, Y + .34f, X}, S(0x6c7176, M_METAL, .55f, 0, .3f), 16 | 32), e.block({-.10f, Y - .10f, -X}, {0, Y + .10f, X}, S(0x6c7176, M_METAL, .55f, 0, .3f), 16 | 32);
  w.curtain(w.cut(part(LOW9 - .02f)), 0, -X, X, {}, [&](float, float v) { return vec2{UP + Y + .30f, std::max(UP + Y + .30f, UP + h.top(v) + .01f)}; }, -1, tiles(TI_PLASTER, 0xb9b6ac, .8f));
  const HallSkin blue = hallSkin('s', 0x2f4292);
  for (float g : {-1.f, 1.f}) {
    for (float u = LOW9 + 3.6f; u < half - 4; u += 8.2f) laid(w.m, blue.k, [&] { Hung(w, g, u, -2.7f, 2.7f, .16f, Y, .02f).sheet(.010f, blue.f); });
    const float v = g * (E + PILLAR9);
    for (float u : pillars9(half)) {
      Dig q = here(u);
      q.block({-.15f, .96f, v - .15f}, {.15f, Y, v + .15f}, S(0xb4b6b6, M_METAL, .42f, 0, .35f), 4 | 8), q.block({-.18f, 0, v - .18f}, {.18f, .98f, v + .18f}, S(0x1b1b1d, M_PLAIN, .45f), 4);
      for (float y : {.10f, .36f, .62f, .88f}) q.block({-.21f, y, v - .21f}, {.21f, y + .09f, v + .21f}, S(0x2c2c2f, M_PLAIN, .3f), 4);
      q.hard({-.18f, 0, v - .18f}, {.18f, Y, v + .18f}, SF_METAL);
    }
  }
}



// What a hall has besides, by the letters of HallLook::has that only this file knows.
void HallDress::extras9() {
  const auto has = [&](char c) { return strchr(k.has, c) != nullptr; };
  for (float g : {1.f, -1.f}) {
    if (has('p')) {  // a pale strip of ribs across the platform, for those who feel their way with a stick
      const HallSkin t = hallSkin('s', 0xcfc9ba);
      Dig d = here(1.6f);
      laid(d.m, t.k, [&] { d.deck(-.22f, .22f, g * (E + (k.floor == '-' ? .90f : 1.10f)), V(g, 0) - g * (k.on == 't' ? .46f : .02f), .006f, t.f); });
    }
    if (has('m')) {
      paler(g);
      w.sweep(along(-half + .27f, half - .27f), {{V(g, k.paint - .03f) - g * .008f, UP + k.paint - .03f, 0}, {V(g, k.paint + .02f) - g * .008f, UP + k.paint + .02f, 0}}, {0, UP + 1.5f, 0}, false, S(0xe9e5da, M_PLAIN, .4f));  // a white strip ends the tiles
    }
  }
  if (has('g'))  // thin yellow lines across the platform on the right
    for (float u : {-13.f, -4.5f, 4.5f, 13.f}) here(u).deck(-.03f, .03f, E + .42f, V(1, 0) - .03f, .007f, S(0xd8b43c, M_PLAIN, .6f));
  if (has('i')) {  // a broad beam before the wall at the near end, and arms from the walls that carry it
    Dig d = here(-half + 1.5f);
    const Finish f = S(0x9db0a6, M_PLAIN, .35f);
    d.block({-.20f, 3.42f, -5.75f}, {.20f, 3.92f, 5.75f}, f);
    for (float g : {-1.f, 1.f}) {
      d.block({-.14f, 3.10f, g * 4.55f}, {.14f, 3.44f, g * 5.70f}, f, 8), d.m.st = f;
      Kit::strut(d.m, {0, 2.86f, V(g, 2.86f)}, {0, 3.30f, g * 5.55f}, .24f, .30f);
    }
  }
  if (has('n') && h.flat) netting();
  if (has('v')) sheets9();
  if (has('j')) lowHall();
}
