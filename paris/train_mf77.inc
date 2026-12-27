// The MF 77: the white train with curved sides, on lines 7, 8 and 13. Included by gridlock.cpp right after train_mf67.inc; built with the tools of trains.inc.
//
// Five separate cars on steel wheels, no way through. The leaves of the doors slide along the outside. Towards every end that is not the front the body draws
// in behind an upright joint, and the first car gets narrower from its first door on to the face, which is a bow. All heights are those measured on photos.

struct Mf77 : TrainArt::Paints {
  typedef TrainKit K;
  typedef K::Cut Cut;
  typedef K::Band Band;
  // Rolling::look. L8, L7: the refit of today, white and blue. L8_JADE: the trains of line 8 that wait for it, white and jade, dark blue inside. L13: that line's own refit.
  enum Look { L8, L7, L8_JADE, L13 };
  static constexpr float F = 1.05f, HEAD = 2.88f, EDGE = 3.21f, FOOT = 1.03f, CEIL = 3.185f;  // floor, top of the doors, where the roof begins, lower edge of the sides, ceiling
  static constexpr float BACK = .06f;                                                       // the first and the last car are so much shorter at their closed end
  static constexpr float DX0 = 6.42f, DX1 = 7.06f;                                          // the driver's door
  int look;
  bool jade, own;  // own: the refit of line 13
  Finish white = S(0xd6d6d2, M_PLAIN, .24f), grey = S(0x66676b, M_PLAIN, .30f), blue = S(0x6d98cc, M_PLAIN, .22f), green = S(0x2e7d76, M_PLAIN, .22f), roof = S(0x36383c, M_PLAIN, .70f), line = S(0x16181a, M_PLAIN, .55f), alu = S(0x9a9d9e, M_METAL, .38f, 0, .6f),
         tube = S(0xb4b6b6, M_METAL, .18f, 0, .9f), bumper = S(0x2c2e31, M_RUBBER, .75f), navy = S(0x1b2440, M_PLAIN, .35f), wine = S(0x511019, M_PLAIN, .28f);
  Finish mask, dado, pillar, lining, floor, shell, head, latch, door_, pad, over;  // pad: what the seats of the old trains are covered with, over: between the windows and the band
  explicit Mf77(int l) : look(l), jade(l >= L8_JADE), own(l == L13) {
    mask = jade ? green : blue;
    dado = own ? S(0xcfcfca, M_PLAIN, .22f) : jade ? S(0x7d97c6, M_PLAIN, .26f) : wine;
    lining = S(own ? 0xd0d0cb : jade ? 0x7d97c6 : 0xd8d6cf, M_PLAIN, .20f);
    pillar = S(own ? 0x8c8f90 : jade ? 0xaaa89d : 0xa9a9a3, M_PLAIN, .30f);
    pad = S(0x1c1f55, M_PLAIN, .30f);
    over = S(own ? 0x8a8d8f : 0x8b8981, M_PLAIN, .30f);
    floor = S(own ? 0x46474a : jade ? 0x868b90 : 0x8d8b85, M_RUBBER, .42f);
    shell = S(own ? 0xd4d4d0 : jade ? 0x7d97c6 : 0xd3ccbf, M_PLAIN, .20f);
    head = own ? S(0x30318c, M_PLAIN, .14f) : jade ? pad : S(0xc9beb0, M_PLAIN, .16f);
    latch = own ? S(0xb9bbba, M_PLAIN, .3f) : jade ? S(0x1c2a5c, M_PLAIN, .30f) : S(0x6c1321, M_PLAIN, .26f);
    door_ = own || jade ? S(own ? 0x808385 : 0x77797b, M_PLAIN, .30f) : S(0xd9d9d4, M_PLAIN, .24f);
  }
  std::vector<Band> side() const {
    if (jade) return {{0, white}, {1.77f, green}, {HEAD, line}, {2.91f, white}, {EDGE, roof}};
    return {{0, grey}, {1.45f, white}, {HEAD, line}, {2.91f, white}, {3.10f, blue}, {EDGE, roof}};
  }
  std::vector<Band> pale() const {  // round the driver's door
    if (jade) return side();
    return {{0, white}, {EDGE, roof}};
  }

  // ---- where people sit ----
  static float bay(int i, bool cab) { return (i ? -.5f : .5f) * MF77.pitch + (cab ? MF77.shift : 0); }
  // back 2: no seat but a panel, behind which nobody looks at the doors. On line 13 two seats on one side and one on the other, in the next bay the other way round.
  static std::vector<MetroNow::Seat> bench(int look, bool cab) {
    std::vector<MetroNow::Seat> o;
    const bool own = look == L13;
    for (int i = 0; i < 2; i++)
      for (float s : {-1.f, 1.f}) {
        const bool two = own && s == (i ? -1.f : 1.f);
        const float b = bay(i, cab), a = !own ? .21f : two ? .09f : .60f, e = own ? 1.09f : 1.11f;
        for (int k : {1, -1}) o.push_back({std::min(b + k * .25f, b + k * .80f), std::max(b + k * .25f, b + k * .80f), s > 0 ? a : -e, s > 0 ? e : -a, k});
      }
    for (float w : {-1.f, 1.f}) {
      if (cab && w > 0) continue;
      const float d = cab ? BACK : 0, x0 = 6.13f - d, x1 = 7.31f - d;
      for (float s : {-1.f, 1.f}) {
        const float a = own ? .38f : .21f;
        o.push_back({std::min(w * (x0 - .06f), w * x0), std::max(w * (x0 - .06f), w * x0), s > 0 ? a : -1.09f, s > 0 ? 1.09f : -a, 2});
        if (!own || s == w) o.push_back({std::min(w * x0, w * x1), std::max(w * x0, w * x1), s > 0 ? .50f : -.96f, s > 0 ? .96f : -.50f, 0});  // on line 13 those on the other wall fold up
      }
    }
    return o;
  }

  // ---- what is printed for it ----
  struct Words {       // of one line
    vec4 sign[2]{};    // each way: the display over the glass
    vec4 no[2]{};      // the number of the train
    vec4 old[2]{};     // and of one that waits for its refit
  };
  inline static std::vector<Words> words;
  inline static vec4 cloth, mesh, specks[3], says, square[4], tram, units[4], notes, tiny;
  static void like(int a, int b) { words.resize(std::max(words.size(), (size_t)a + 1)), words[a] = words[b]; }
  static void paint(Atlas &A, const std::vector<TrainSigns::Line> &line) {
    words.assign(line.size(), Words());
    for (size_t l = 0; l < line.size(); l++) {
      const std::string n = line[l].name;
      if (n != "7" && n != "8" && n != "13") continue;
      for (int e = 0; e < 2; e++) {
        const bool led = n == "13";
        std::string s = line[l].end[e], r;
        for (char &q : s) q = (char)toupper(q);
        const size_t k = s.find_first_of(" -", s.size() / 3);
        if (k != std::string::npos) r = s.substr(k + 1), s = s.substr(0, k);
        words[l].sign[e] = A.add(320, 52, [&](Paint &p) {
          p.all(0x0a0b0c);
          if (led) {
            p.text(e ? "56" : "21", F_HELV, 46, 56, 26, 0xffa21c, 46);
            p.text(s.c_str(), F_HELV, 25, 102, r.empty() ? 26 : 39, 0xffa21c, 184, -1);
            p.text(r.c_str(), F_HELV, 25, 102, 13, 0xffa21c, 184, -1);
            for (int x = 0; x < 320; x += 3) p.fill(0x0a0b0c, x, 0, .8f, 52, .55f);
            for (int y = 0; y < 52; y += 3) p.fill(0x0a0b0c, 0, y, 320, .8f, .55f);
            for (float x : {6.f, 296.f}) p.fill(0x7d8082, x, 14, 18, 24);
            return;
          }
          const int run = e ? 37 : 12;
          const std::string d = n + fmt("%02d", run);
          for (int i = 0; i < 3; i++) {
            p.fill(0x1b1d20, 48 + i * 35.f, 1, 32, 50);
            p.text(d.substr(i, 1).c_str(), F_HELV, 44, 64 + i * 35.f, 26, 0xeeeeea, 30);
          }
          p.fill(0xe8c83a, 156, 3, 130, 46);
          p.text(s.c_str(), F_HELV, 21, 221, r.empty() ? 26 : 38, 0x14130c, 122);
          p.text(r.c_str(), F_HELV, 21, 221, 14, 0x14130c, 122);
        });
        words[l].no[e] = A.add(96, 46, [&](Paint &p) {
          static const int unit[3][2] = {{95, 162}, {44, 145}, {8, 79}};
          p.all(0x0d0e10);
          p.text(fmt("%03d", unit[n == "7" ? 0 : n == "8" ? 1 : 2][e]).c_str(), F_HELV, 46, 48, 23, 0xf0f0ec, 90);
        });
        if (n == "8") words[l].old[e] = A.add(96, 46, [&](Paint &p) {
          p.all(0x0d0e10);
          p.text(e ? "133" : "100", F_HELV, 46, 48, 23, 0xf0f0ec, 90);
        });
      }
    }
    auto mix_ = [](int x, int y, int s) { return (uint32_t)((x * 73856093) ^ (y * 19349663) ^ (s * 83492791)) * 2654435761u >> 16 & 1023; };
    cloth = A.add(64, 256, [&](Paint &p) {  // fine stripes across the seat, never two alike
      const unsigned c[] = {0x33174f, 0x8a2350, 0x2c2f7e, 0x171326, 0x5a1c58, 0x9c2c5c, 0x3b3f92, 0x211634};
      float y = 0;
      for (int i = 0; y < 256; i++) {
        const float a = 1.4f + mix_(i, 1, 3) / 1023.f * 3.4f;
        p.fill(c[mix_(i, 2, 5) % 8], 0, y, 64, a);
        y += a;
      }
      for (int x = 0; x < 64; x += 2) p.fill(0x0c0a14, x, 0, .8f, 256, .30f);
    });
    mesh = A.add(128, 176, [&](Paint &p) {  // one pane of the ceiling: pierced metal before a tube of light that runs along the car (upwards in the picture)
      p.all(0x86878a);
      for (int x = 0; x < 128; x++) {
        const float d = fabsf(x - 78.f), g = expf(-d * d / 60), f = expf(-d / 30);
        p.col(vec3{.40f, .40f, .41f} + vec3{.55f, .54f, .50f} * std::min(1.f, g + f * .36f));
        CGContextFillRect(p.g, CGRectMake(x, 0, 1, 176));
      }
      for (int y = 0; y < 176; y += 4)
        for (int x = (y / 4 & 1) * 2; x < 128; x += 4) p.fill(0x1c1d20, x, y, 1.7f, 1.8f, .42f);
      p.fill(0x9b9c9c, 0, 0, 128, 4), p.fill(0x3a3b3d, 0, 4, 128, 2), p.fill(0x3a3b3d, 0, 172, 128, 4);
      p.fill(0xa9aaa9, 0, 0, 3, 176), p.fill(0xa9aaa9, 125, 0, 3, 176);
    });
    for (int k = 0; k < 3; k++)  // the floor: grey; pale with round studs in the old trains; on line 13 dark
      specks[k] = A.add(256, 192, [&](Paint &p) {
        p.all(k == 2 ? 0x46474a : k ? 0x92969a : 0x8d8b85);
        if (k == 1) {
          for (int y = 4; y < 192; y += 8)
            for (int x = 4; x < 256; x += 8) p.disc(0x7b7f83, x + .6f, y - .8f, 2.5f), p.disc(0xa3a7aa, x, y, 2.2f);
          return;
        }
        for (int i = 0; i < (k ? 1500 : 2300); i++) {
          const float x = mix_(i, 1, 9) / 1023.f * 256, y = mix_(i, 2, 9) / 1023.f * 192, r = .7f + mix_(i, 3, 9) / 1023.f * .9f;
          p.fill(k ? i % 3 ? 0x56575a : i % 2 ? 0x77787b : 0x36373a : i % 3 ? 0xa3a19b : i % 2 ? 0xc6c4bd : 0x6b6a66, x, y, r, r);
        }
      });
    says = A.add(344, 56, [](Paint &p) {  // on the doors, half of it on either leaf
      p.text("Paris", F_HELV, 46, 116, 31, 0x4a86c6, 114, 1);
      p.text("by metro", F_HELV, 46, 124, 31, 0x2f6cb0, 216, -1);
    });
    static const char *no[] = {"8", "7", "8", "13"};
    for (int i = 0; i < 4; i++)
      square[i] = A.add(56, 56, [&](Paint &p) {
        const float r = 9;
        const unsigned c = 0x3f86c8;
        p.fill(c, r, 0, 56 - 2 * r, 56), p.fill(c, 0, r, 56, 56 - 2 * r);
        for (int k = 0; k < 4; k++) p.disc(c, k & 1 ? 56 - r : r, k & 2 ? 56 - r : r, r);
        p.text(no[i], F_HELV, 40, 28, 28, 0xf4f6f8, 46);
      });
    tram = A.add(64, 64, [](Paint &p) {  // a small train on blue
      const float r = 10;
      const unsigned c = 0x3f86c8, w = 0xf4f6f8;
      p.fill(c, r, 0, 64 - 2 * r, 64), p.fill(c, 0, r, 64, 64 - 2 * r);
      for (int k = 0; k < 4; k++) p.disc(c, k & 1 ? 64 - r : r, k & 2 ? 64 - r : r, r);
      p.fill(w, 18, 18, 28, 36), p.fill(c, 22, 34, 20, 13), p.disc(c, 24, 25, 2.6f), p.disc(c, 40, 25, 2.6f);
      p.line(w, 20, 17, 14, 9, 3), p.line(w, 44, 17, 50, 9, 3);
    });
    const char *id[] = {"M.30124", "B.32124", "N.33124", "M.30266"};
    for (int i = 0; i < 4; i++) units[i] = A.add(96, 24, [&](Paint &p) { p.text(id[i], F_HELV, 22, 48, 12, 0x2b2d33, 92); });
    notes = A.add(72, 128, [](Paint &p) {  // beside a door
      p.all(0xf2f1ea);
      p.fill(0xeec41e, 0, 92, 72, 36);
      p.text("ALARM", F_HELV, 17, 36, 116, 0x141414, 64);
      p.text("only in danger", F_HELV, 9, 36, 101, 0x141414, 66);
      p.fill(0x24439a, 0, 60, 72, 32);
      p.text("Please keep", F_HELV, 10, 36, 82, 0xf4f6fa, 66);
      p.text("clear of the doors", F_HELV, 9, 36, 69, 0xf4f6fa, 66);
      for (int i = 0; i < 6; i++) p.fill(0x85888c, 7, 50 - i * 8.f, 34 + (i * 19) % 24, 3);
    });
    tiny = A.add(64, 40, [](Paint &p) {  // a small display on the side
      p.all(0x0c0d0e);
      p.text("IN", F_HELV, 17, 32, 28, 0xffa21c, 56);
      p.text("SERVICE", F_HELV, 12, 32, 11, 0xffa21c, 58);
      for (int x = 0; x < 64; x += 3) p.fill(0x0c0d0e, x, 0, .8f, 40, .5f);
    });
  }

  // ---- how the body is closed at an end ----
  // The face as one sees it from ahead: its outline below the height mid and above it; how far ahead its middle is at each height; it falls back by bow * z * z.
  // Behind it the sides, which draw in to it from the place `from` on. A place on them: u along the car, x itself up to `flat`, then on to A, where the round
  // edge begins, and to B, where it ends in the face; and v, the height at the face, which is also the height on the side up to the roof.
  struct Cap {
    Cut low, up;
    float mid;
    std::vector<vec2> x;
    float bow, from, flat, drop, r, w;  // drop: from here on the roof sinks; w: 1 ahead, -1 behind
    float A() const { return flat + .2f; }
    float B() const { return flat + .3f; }
    vec3 face(float z, float y) const { return {Kit::tab(x, y) - bow * z * z, y, z}; }
    vec2 sec(float v) const {  // the straight body: {half width, height}
      if (v <= EDGE) return {TrainMf77::skin().at(v), v};
      const float t = (v - EDGE) / (up.y1 - EDGE);
      return t < .55f ? vec2{lerp(1.07f, .95f, t / .55f), lerp(EDGE, 3.30f, t / .55f)} : vec2{lerp(.95f, .80f, (t - .55f) / .45f), lerp(3.30f, 3.36f, (t - .55f) / .45f)};
    }
    static float arch(float z) { return z > .45f ? lerp(3.42f, 3.36f, (z - .45f) / .35f) : lerp(3.46f, 3.42f, z / .45f); }
    vec3 along(float u, vec2 k, vec3 c, vec3 in, float s) const {  // k: on the straight body, c: on the outline, in: on the face beside it
      const float x1 = c.x - r, X = u <= flat ? u : lerp(flat, x1, std::min(1.f, (u - flat) / .2f)), h = powf(sat((X - drop) / (c.x - drop)), 1.3f), t = sat((X - from) / (c.x - from));
      vec3 p{X, lerp(k.y, c.y, h), lerp(k.x, c.z, t)};
      if (u > A()) {
        const float f = std::min(1.f, (u - A()) / .1f);
        p = lerp(lerp(p, c, f), lerp(c, in, f), f);
      }
      return {p.x * w, p.y, p.z * s};
    }
    vec3 side(float u, float v, float s) const {
      const Cut &o = v < mid ? low : up;
      const float R = v < mid ? o.low < 0 ? o.r : o.low : o.r;
      float y = v;
      if (R > 0 && v < mid && v < o.y0 + R) y = o.y0 + r + (R - r) * (v - o.y0) / R;
      if (R > 0 && v >= mid && v > o.y1 - R) y = o.y1 - r - (R - r) * (o.y1 - v) / R;
      const Cut in = o.grow(-r);
      return along(u, sec(v), face(o.rt(v), v), face(in.rt(y), y), s);
    }
    vec3 top(float u, float q) const {  // the roof between the two sides, q from -1 to 1
      const float W = up.x1 + up.lean1 - up.r, z = q * W;
      const vec3 p = along(u, {fabsf(q) * .80f, arch(fabsf(q) * .80f)}, face(fabsf(z), up.y1), face(fabsf(z), up.y1 - r), 1);
      return {p.x, p.y, p.z * (q < 0 ? -1.f : 1.f)};
    }
    Cut plate(bool top_) const {  // what is left of the outline inside of the round edge
      Cut c = (top_ ? up : low).grow(-r);
      const float a = top_ ? mid : low.low > 0 ? c.y0 : low.y0, b = top_ ? c.y1 : mid, k0 = c.lean0 / (c.y1 - c.y0), k1 = c.lean1 / (c.y1 - c.y0);
      c.x0 += k0 * (a - c.y0), c.x1 += k1 * (a - c.y0), c.lean0 = k0 * (b - a), c.lean1 = k1 * (b - a), c.y0 = a, c.y1 = b;
      return c;
    }
  };
  static const Cap &nose() {
    static const Cap c{{-1.09f, 1.09f, .71f, 1.54f, 0, 0, 0, .32f}, {-1.09f, 1.09f, 1.54f, 3.31f, .20f, .157f, -.157f, 0}, 1.54f,
                       {{.71f, 7.675f}, {.94f, 7.690f}, {1.25f, 7.715f}, {1.54f, 7.735f}, {1.89f, 7.725f}, {2.38f, 7.665f}, {2.95f, 7.575f}, {3.12f, 7.545f}, {3.21f, 7.515f}, {3.31f, 7.495f}}, .245f, 5.515f, 7.10f, 6.70f, .035f, 1};
    return c;
  }
  static Cap tail(bool front, float w) {  // front: of the first car
    const float d = front ? BACK : 0;
    return {{-.99f, .99f, FOOT, 1.60f, 0, -.05f, .05f, 0}, {-1.04f, 1.04f, 1.60f, 3.38f, .26f, .135f, -.135f, 0}, 1.60f, {{1, 7.58f - d}, {3.4f, 7.58f - d}}, .12f, 6.31f - (front ? .10f : 0), 7.28f - d, 6.75f, .10f, w};
  }

  // ---- the body ----
  static float half(float y) { return TrainMf77::skin().at(y); }
  static void window(K &t, const K::Surf &o, float to, const Cut &c, const Mf77 &p, float wall) {  // the pane in a broad metal frame with bolts
    t.rim(t.m, o, to, c, {{.060f, 0}, {.056f, .011f}, {0, .011f}}, p.alu);
    if (t.fine != K::FAR) t.rim(t.m, o, to, c, {{0, .011f}, {0, -wall}}, p.look == L13 ? p.alu : p.lining);
    t.glass(o, to, c, -.016f, p.pane);
    if (t.fine == K::FAR) return;
    const Cut b{c.x0, c.x1, 2.455f, 2.505f};  // the bar under the pane that tilts
    t.sheet(t.m, o, to, b, {{0, p.alu}}, {}, -.004f);
    t.sheet(t.m, o, to, b, {{0, p.alu}}, {}, -.050f, -to);
  }
  static void car(K &t, const Rolling &q, bool front) {
    const Mf77 p(q.look);
    const TrainSkin &k = TrainMf77::skin();
    const float D = q.dw, SE = 6.31f, s0 = front ? .10f - SE : -SE, xr = front ? nose().from : SE, xi = front ? q.cab : SE;  // from s0 to xr the body is straight
    const std::vector<float> bend = t.fine == K::FAR ? std::vector<float>{1.60f} : t.fine == K::MID ? std::vector<float>{1.60f, 2.35f} : std::vector<float>{1.45f, 1.60f, 1.77f, 2.35f};
    const auto bands = p.side();
    for (float s : {-1.f, 1.f}) {
      const K::Surf out = [&, s](float x, float y) { return vec3{x, y, s * k.at(y)}; };
      t.round_ = 3;
      for (int i = 0; i < (front ? 3 : 4); i++) {  // the walls between the doors
        const bool wide = i == 1 || i == 2;
        const float x0 = i ? q.door(i - 1, front) + D : s0, x1 = i < 3 ? q.door(i, front) - D : SE, c = (x0 + x1) * .5f;
        const Cut win{c - .975f, c + .975f, 1.92f, 2.755f, .08f};
        const std::vector<Cut> hole = wide ? std::vector<Cut>{win} : std::vector<Cut>{};
        if (t.big()) {
          t.ys = bend;
          t.sheet(t.m, out, s, {x0, x1, FOOT, HEAD}, bands, hole);
          t.ys = t.fine == K::BODY ? std::vector<float>{1.60f, 2.35f} : std::vector<float>{1.60f};
          std::vector<Cut> post = hole;
          if (t.fine != K::FAR)
            for (int e = 0; e < 2; e++)
              if (e ? i < 3 : i > 0) post.push_back(Cut{e ? x1 - .20f : x0, e ? x1 : x0 + .20f, F, HEAD}.paint(p.pillar));
          t.sheet(t.m, out, s, {x0, x1, F, HEAD}, {{0, p.dado}, {1.86f, p.lining}}, post, -k.wall, -s);
          t.ys = bend;
          if (wide) window(t, out, s, win, p, k.wall);
          if (wide && t.fine == K::BODY) {  // its upper part hangs open into the car, not far: it is as high as the eyes of who stands beside it. Held by a plate at either end; below, along the floor, the grille of the heating
            auto in = [&](float x, float y, float d) { return vec3{x, y, s * (k.at(y) - k.wall - d)}; };
            const float a = win.x0 + .01f, b = win.x1 - .01f;
            t.bar({in(a, 2.50f, .01f), in(a + .01f, 2.68f, .050f), in(a + .07f, 2.735f, .064f), in(b - .07f, 2.735f, .064f), in(b - .01f, 2.68f, .050f), in(b, 2.50f, .01f)}, .013f, p.alu, 4);
            for (float x : {a, b})
              for (float to : {-1.f, 1.f}) Dig::face(t.m, in(x, 2.47f, -.03f), in(x, 2.50f, .03f), in(x, 2.64f, .042f), in(x, 2.70f, -.03f), {to, 0, 0}, p.over);
            Dig::face(t.m, in(c - .80f, F + .05f, .004f), in(c + .80f, F + .05f, .004f), in(c + .80f, F + .20f, .004f), in(c - .80f, F + .20f, .004f), {0, 0, -s}, S(0x4b4b48, M_METAL, .5f, 0, .4f));
          }
          for (float x : {x0, x1})
            if (fabsf(x) < 6) TrainArt::jamb(t, k, x, FOOT, HEAD, s, x == x0 ? 1.f : -1.f, p.rubber);
        } else if (wide) {
          t.ys = bend;
          for (int j = 0; j < 14; j++) {  // bolts
            const float x = j < 5 ? c - .72f + j * .36f : j < 10 ? c - .72f + (j - 5) * .36f : j < 12 ? win.x0 - .034f : win.x1 + .034f, y = j < 5 ? win.y0 - .034f : j < 10 ? win.y1 + .034f : j & 1 ? 2.12f : 2.62f;
            t.spot(out, s, x, y, .013f, .009f, p.dark, 5);
          }
          for (float e : {x0, x1}) {  // beside the doors: notices, below them the map
            const float x = e + (e == x0 ? .10f : -.10f), h = .070f;
            const K::Surf in = [&](float x, float y) { return TrainArt::inside(k, x, y, s); };
            const vec3 a = in(x, 2.02f), b = in(x, 2.26f), u = in(x, 2.52f), n{0, 0, -s * .010f};
            K::pic(t.m, (b + u) * .5f + n, {-s * h, 0, 0}, (u - b) * .5f, notes, .35f);
            K::pic(t.m, (a + b) * .5f + n, {-s * h, 0, 0}, (b - a) * .5f, TrainSigns::map, .35f);
          }
        }
      }
      for (int i = 0; i < 3; i++) {  // the doorways
        const float c = q.door(i, front);
        if (!t.big()) continue;
        Dig::face(t.m, {c - D, F + .003f, s * .98f}, {c + D, F + .003f, s * .98f}, {c + D, F + .003f, s * k.at(F)}, {c - D, F + .003f, s * k.at(F)}, {0, 1, 0}, p.steel);
        Dig::face(t.m, {c - D, FOOT, s * k.at(FOOT)}, {c + D, FOOT, s * k.at(FOOT)}, {c + D, F, s * k.at(F)}, {c - D, F, s * k.at(F)}, {0, 0, s}, p.steel);
        Dig::face(t.m, {c - D, HEAD, s * k.at(HEAD)}, {c + D, HEAD, s * k.at(HEAD)}, {c + D, HEAD, s * (k.at(HEAD) - k.wall)}, {c - D, HEAD, s * (k.at(HEAD) - k.wall)}, {0, -1, 0}, p.dark);
        if (t.fine == K::BODY)
          for (float w : {-1.f, 1.f}) {  // upright rails at both sides
            const float x = c + w * (D - .02f), z = half(2.0f) - k.wall;
            t.bar({{x, 1.93f, s * (z + .01f)}, {x, 1.98f, s * (z - .05f)}, {x, 2.72f, s * (z - .09f)}, {x, 2.77f, s * (z - .05f)}}, .016f, p.tube, 5);
          }
      }
      if (t.big()) {
        // over the doors, and the roof with a seam along each side
        const float x1 = xr;
        t.run(s0, x1, {{1.09f, HEAD}, {1.115f, 2.91f}, {1.12f, 3.10f}, {1.07f, EDGE}, {.95f, 3.30f}, {.80f, 3.36f}, {.45f, 3.42f}, {0, 3.46f}}, s, -1, {p.line, p.white, p.jade ? p.white : p.blue, p.roof});
        inner(t, p, s, s0, xi);
      }
      else
        for (float z : {0.f, .62f})  // seams in the roof
          if (z > 0 || s > 0) t.m.st = p.line, t.m.bbox({s0, Cap::arch(z) - .02f, s * z - .012f}, {xr, Cap::arch(z) + .008f, s * z + .012f}, 1 | 2 | 4);
      for (float w : {-1.f, 1.f})
        if (w < 0 || !front) closing(t, p, tail(front, w), s, k.wall);
    }
    for (float w : {-1.f, 1.f})
      if (w < 0 || !front) end(t, p, tail(front, w), k.wall);
    seats(t, p, q, front);
    if (t.big()) {
      const float a = s0, b = xi;
      if (t.fine == K::BODY) {
        const int n = 8;
        const float l = (b - a) / n;
        for (int i = 0; i < n; i++)
          for (float s : {-1.f, 1.f}) K::pic(t.m, {a + l * (i + .5f), F, s * .565f}, {(i & 1 ? 1 : -1) * l * .5f, 0, 0}, {0, 0, (i & 1 ? -1 : 1) * .565f}, specks[p.own ? 2 : p.jade], .5f);
      } else
        Dig::face(t.m, {a, F, -1.13f}, {b, F, -1.13f}, {b, F, 1.13f}, {a, F, 1.13f}, {0, 1, 0}, p.floor);
      t.m.st = p.line;  // the black sill all along
      t.m.bbox({s0, .90f, -1.13f}, {front ? 7.05f : SE, FOOT + .004f, 1.13f}, 8 | 1 | 2);
      for (float w : {-1.f, 1.f}) {
        if (w > 0 && front) continue;
        const float x = w > 0 ? b : a, e = x + w * 1.06f, z = .945f;  // floor and sill draw in with the body
        Dig::face(t.m, {x, F, -1.13f}, {x, F, 1.13f}, {e, F, z}, {e, F, -z}, {0, 1, 0}, p.floor);
        for (float s : {-1.f, 1.f}) Dig::face(t.m, {x, .90f, s * 1.13f}, {e, .90f, s * z}, {e, FOOT, s * z}, {x, FOOT, s * 1.13f}, {0, 0, s}, p.line);
        Dig::face(t.m, {e, .90f, -z}, {e, .90f, z}, {e, FOOT, z}, {e, FOOT, -z}, {w, 0, 0}, p.line);
        Dig::face(t.m, {x, .90f, -1.13f}, {x, .90f, 1.13f}, {e, .90f, z}, {e, .90f, -z}, {0, -1, 0}, p.line);
      }
    }
    below(t, front);
    if (front) head_(t, q, p);
  }
  // One side of the narrow part behind the joint, with its window and the round edge to the end wall.
  static void closing(K &t, const Mf77 &p, const Cap &c, float s, float wall) {
    const K::Surf o = [&, s](float u, float v) { return c.side(u, v, s); };
    const float to = s * c.w, m = c.flat - .44f;
    const Cut win{m - .36f, m + .36f, 1.92f, 2.755f, .08f};
    if (t.big()) {
      t.round_ = 3;
      t.ub = t.fine == K::FAR ? std::vector<float>{c.A()} : t.fine == K::MID ? std::vector<float>{c.A(), c.A() + .05f} : std::vector<float>{c.A(), c.A() + .033f, c.A() + .066f};
      t.ys = t.fine == K::FAR ? std::vector<float>{1.60f} : std::vector<float>{1.60f, 2.35f};
      if (t.fine == K::BODY) t.ys.push_back(1.45f);
      t.ys = t.with(c.up);
      t.sheet(t.m, o, to, {c.from, c.A() - .06f, FOOT, c.up.y1}, p.side(), {win});
      t.sheet(t.m, o, to, {c.A() - .06f, c.B(), FOOT, c.up.y1}, {{0, p.white}});
      t.ub.clear();
      t.ys = {1.60f, 2.35f};
      window(t, o, to, win, p, wall);
      if (t.fine == K::FAR) t.ys = {1.60f};
      t.ub.clear();
      t.sheet(t.m, o, to, {c.from, c.A() - .004f, F, 3.0f}, {{0, p.dado}, {1.86f, p.lining}}, {win}, -wall, -to);  // up to the end wall
      t.ub = {c.A()};
      if (s > 0) {  // the roof over it, at its end the white arch
        const K::Surf r = [&](float u, float q) { return c.top(u, q); };
        t.ys = t.fine == K::FAR ? std::vector<float>{0} : std::vector<float>{-.56f, 0, .56f};
        t.sheet(t.m, r, -c.w, {c.from, c.A() - .06f, -1, 1}, {{-9, p.roof}});
        t.sheet(t.m, r, -c.w, {c.A() - .06f, c.B(), -1, 1}, {{-9, p.white}});
      }
      t.ub.clear();
      return;
    }
    t.ys = {1.45f, 1.60f, 1.77f, 2.35f, HEAD, 2.91f};
    t.fill(o, to, {c.from - .008f, c.from + .008f, FOOT, EDGE}, .003f, p.line);  // the joint
    const float b = c.from;  // two lamps on a white box over it
    t.plate(o, to, {b - .05f, b + .07f, 2.90f, 3.20f}, -.01f, .045f, p.white, .012f);
    t.spot(o, to, b + .01f, 3.12f, .047f, .030f, S(0xc9822a, M_PLAIN, .25f, .02f), 9);
    t.spot(o, to, b + .01f, 3.00f, .047f, .030f, p.dark, 9);
    if (s > 0) {  // the rib across the roof over it
      std::vector<vec3> r;
      for (int i = 0; i <= 6; i++) r.push_back(c.top(b, -1 + i / 3.f) + vec3{0, .004f, 0});
      t.bar(r, .020f, p.roof, 4);
    }
    if (s * c.w > 0) {  // a small display before it, on the side the number of the car
      const vec3 a = o(b - .22f, 2.52f), u = o(b - .22f, 2.70f);
      K::pic(t.m, (a + u) * .5f + K::normal(o, b - .22f, 2.6f, to) * .004f, {s * .125f, 0, 0}, (u - a) * .5f, tiny, .3f, .25f);
    }
    const vec3 a = o(m - .1f, 1.10f), u = o(m - .1f, 1.18f), f = norm(o(m, 1.14f) - o(m - .2f, 1.14f));
    K::pic(t.m, (a + u) * .5f + K::normal(o, m - .1f, 1.14f, to) * .004f, f * (to * .16f), (u - a) * .5f, units[c.w < 0 ? 1 : 2], .4f);
    for (int j = 0; j < 8; j++) t.spot(o, to, j < 6 ? m - .24f + (j % 3) * .24f : j & 1 ? win.x0 - .034f : win.x1 + .034f, j < 3 ? win.y0 - .034f : j < 6 ? win.y1 + .034f : 2.30f, .013f, .009f, p.dark, 5);
  }
  // The wall between two cars: a door for the staff in the middle, a large window at each side, below it a niche.
  static void end(K &t, const Mf77 &p, const Cap &c, float wall) {
    const K::Surf o = [&](float z, float y) { const vec3 a = c.face(z, y); return vec3{a.x * c.w, a.y, a.z}; };
    const float xi = c.flat + .056f, to = -c.w;  // where the lining of the sides ends
    const K::Surf in = [&](float z, float y) { return vec3{c.w * xi, y, z}; };
    const Cut mid{-.285f, .285f, 1.93f, 2.79f, .10f};
    Cut w1{.44f, .84f, 1.90f, 2.80f, .06f};
    w1.lean1 = -.055f;
    const Cut w0 = w1.mirror(), n1{.44f, .86f, 1.12f, 1.78f, .05f}, n0 = n1.mirror();
    if (t.big()) {
      t.round_ = 2;
      t.ys.clear();
      t.ub = t.fine == K::FAR ? std::vector<float>{0} : std::vector<float>{-.5f, 0, .5f};
      const std::vector<Cut> glass{mid, w0, w1};
      std::vector<Cut> hole = glass;
      if (t.fine == K::BODY) hole.push_back(n0), hole.push_back(n1);
      t.ys = t.with(c.plate(true));
      t.sheet(t.m, o, to, c.plate(false), {{0, p.white}}, t.fine == K::BODY ? std::vector<Cut>{n0, n1} : std::vector<Cut>{});
      t.sheet(t.m, o, to, c.plate(true), {{0, p.white}}, hole);
      t.ys.clear();
      t.ub.clear();
      const float T = 3.17f;
      t.sheet(t.m, in, -to, {-.955f, .955f, F, T, 0, .08f, -.08f}, {{0, p.dado}, {2.86f, p.lining}}, glass);
      for (auto &g : glass) {
        t.rim(t.m, o, to, g, t.fine == K::BODY ? std::vector<vec2>{{.05f, 0}, {.046f, .012f}, {0, .012f}} : std::vector<vec2>{{.05f, .004f}, {0, .008f}}, p.alu);
        if (t.fine != K::FAR) t.rim(t.m, in, -to, g, {{.022f, .004f}, {0, .008f}, {0, -.17f}}, p.alu);
        t.glass(o, to, g, -.02f, p.pane);
      }
      if (t.fine == K::BODY) {
        const Finish deep = S(0xa7a69f, M_PLAIN, .5f);
        for (const Cut &n : {n0, n1}) {
          t.rim(t.m, o, to, n, {{0, 0}, {0, -.13f}}, deep);
          t.fill(o, to, n, -.13f, S(0x8d8c86, M_PLAIN, .6f));
          t.plate(o, to, {n.x0 - .02f, n.x1 + .02f, 1.80f, 1.835f}, 0, .05f, deep);
        }
        t.rim(t.m, o, to, {-.37f, .37f, 1.12f, 2.94f, .03f}, {{.012f, .002f}, {0, .002f}}, p.rubber);
        t.rim(t.m, in, -to, {-.345f, .345f, F + .02f, 2.84f, .02f}, {{.010f, .003f}, {0, .003f}}, p.rubber);
      }
      if (t.fine != K::FAR) {
        t.m.st = p.under;  // the bar that couples the cars: each has its half
        const float a = c.w * 7.0f, b = c.w * (c.x[0].y + .17f);
        t.m.bbox({std::min(a, b), .52f, -.10f}, {std::max(a, b), .68f, .10f}, 1 | 2);
      }
      return;
    }
    for (float s : {-1.f, 1.f})
      for (float z : {.36f, .50f, .72f}) t.bar({{c.w * (c.x[0].y - .15f), 1.0f, s * z}, {c.w * (c.x[0].y + .04f), z > .6f ? .70f : .62f, s * z}, {c.w * (c.x[0].y + .17f), z > .6f ? .60f : .50f, s * z}}, z > .6f ? .018f : .028f, p.rubber, 5);
    const vec3 a = in(-.55f * to, 2.93f) - vec3{c.w * .006f, 0, 0};  // over the wall: how to behave
    K::pic(t.m, a, {0, 0, c.w * .16f}, {0, .035f, 0}, TrainSigns::push, .4f);
  }
  // Under the floor: bogies whose beams lie outside of the wheels, on bellows full of air, and long boxes between them.
  static void below(K &t, bool front) {
    const Finish cast = S(0x2b2a29, M_PLAIN, .75f), box = S(0x34332f, M_PLAIN, .7f), rust = S(0x46413b, M_PLAIN, .8f), tread = S(0x6a655e, M_METAL, .4f, 0, .7f), wood = S(0x2b2621, M_PLAIN, .9f);
    for (float c : {-5.f, 5.f}) {
      if (t.big()) {
        t.m.st = cast;
        t.m.bbox({c - .36f, .30f, -.74f}, {c + .36f, .74f, .74f}, 8);
        for (float s : {-1.f, 1.f}) {
          for (float x : {-1.1f, 1.1f}) TrainArt::wheel(t, {c + x, .42f, s * .79f}, .42f, .13f, s, tread, cast, rust);
          t.m.st = cast;
          if (t.fine == K::FAR) {
            t.m.bbox({c - 1.50f, .36f, s * .99f - .07f}, {c + 1.50f, .60f, s * .99f + .07f}, s > 0 ? 16 : 32);
            continue;
          }
          const vec3 a{0, 0, s * 1.05f}, d{0, 0, -s * .15f};  // the long beam, lower in the middle
          const vec2 up[] = {{-1.48f, .56f}, {-.86f, .60f}, {-.55f, .54f}, {.55f, .54f}, {.86f, .60f}, {1.48f, .56f}}, lo[] = {{-1.48f, .44f}, {-.86f, .42f}, {-.55f, .32f}, {.55f, .32f}, {.86f, .42f}, {1.48f, .44f}};
          for (int i = 0; i < 5; i++) {
            const vec3 u0{c + up[i].x, up[i].y, 0}, u1{c + up[i + 1].x, up[i + 1].y, 0}, l0{c + lo[i].x, lo[i].y, 0}, l1{c + lo[i + 1].x, lo[i + 1].y, 0};
            Dig::face(t.m, l0 + a, l1 + a, u1 + a, u0 + a, {0, 0, s}, cast);
            Dig::face(t.m, u0 + a, u1 + a, u1 + a + d, u0 + a + d, {0, 1, 0}, rust);
          }
          for (float x : {-1.1f, 1.1f}) {  // round boxes at the ends of the axles, between two cones of rubber
            t.m.st = rust;
            t.m.cyl({c + x, .42f, s * .96f}, {c + x, .42f, s * 1.13f}, .165f, .150f, t.fine == K::BODY ? 12 : 8, false);
            t.disc({c + x, .42f, s * 1.13f}, {0, 0, s}, .150f, box, t.fine == K::BODY ? 12 : 8);
          }
          for (int j = 0; j < (t.fine == K::BODY ? 3 : 1); j++) {  // the bellows
            t.m.st = S(0x1d1e1f, M_RUBBER, .8f);
            const float h = t.fine == K::BODY ? .095f : .285f;
            t.m.cyl({c, .60f + j * h, s * .96f}, {c, .60f + (j + 1) * h, s * .96f}, j & 1 ? .22f : .245f, j & 1 ? .22f : .245f, t.fine == K::BODY ? 12 : 8, false);
          }
          t.m.st = wood;  // carries the shoe that slides on the third rail
          t.m.bbox({c - .80f, .33f, s * 1.10f - .045f}, {c + .80f, .43f, s * 1.10f + .045f}, s > 0 ? 16 : 32);
        }
      } else
        for (float s : {-1.f, 1.f}) {
          t.m.st = S(0x7d7a73, M_METAL, .5f, 0, .6f);
          t.m.bbox({c - .16f, .285f, s * 1.20f - .06f}, {c + .16f, .315f, s * 1.20f + .06f});
          for (float x : {-1.1f, 1.1f}) t.disc({c + x, .42f, s * 1.134f}, {0, 0, s}, .075f, rust, 8);
          for (float e : {-1.f, 1.f}) {
            t.m.st = rust;
            t.m.cyl({c + e * .62f, .70f, s * 1.0f}, {c + e * .92f, .70f, s * 1.0f}, .075f, .075f, 8, false);  // brakes
            t.disc({c + e * .92f, .70f, s * 1.0f}, {e, 0, 0}, .075f, box, 8);
          }
          t.bar({{c - 1.45f, .80f, s * 1.02f}, {c - .5f, .80f, s * 1.02f}, {c - .40f, .72f, s * 1.10f}}, .014f, cast, 4);
          t.bar({{c + .5f, .86f, s * 1.02f}, {c + 1.45f, .86f, s * 1.02f}, {c + 1.52f, .60f, s * 1.02f}}, .020f, cast, 4);
        }
    }
    const float f = front ? -.1f : 0;
    for (float x : {f - 1.55f, f + 1.55f}) {
      if (t.big()) {
        t.m.st = box;
        t.m.bbox({x - 1.45f, .45f, -1.04f}, {x + 1.45f, .91f, 1.04f}, 8);
      } else
        for (float s : {-1.f, 1.f})
          for (int j = 0; j < 3; j++) {  // lids
            t.m.st = S(0x403f3a, M_PLAIN, .6f);
            t.m.bbox({x - 1.40f + j * .94f, .50f, s * 1.045f - .006f}, {x - .50f + j * .94f, .86f, s * 1.045f + .006f}, 4 | 8 | (s > 0 ? 16 : 32));
          }
    }
  }

  // ---- inside ----
  // From the top of the doors over the band with the maps to the middle of the ceiling, on one side.
  static void inner(K &t, const Mf77 &p, float s, float x0, float x1) {
    const Finish glow = S(0xfff6e6, M_GLOW, .5f, .20f), rail_ = S(0x8f9193, M_METAL, .4f, 0, .5f), slope_ = S(0x9a9d9f, M_PLAIN, .22f), cream = S(0xcfc6b2, M_PLAIN, .10f), pale = p.jade ? S(0xd2d1ca, M_PLAIN, .22f) : p.lining;
    const vec2 foot{half(HEAD) - .098f, HEAD - .006f};
    // on line 13 a slope of grey with a row of bright boxes along either edge, then a closed ceiling; else a white band and a ceiling of mesh
    const std::vector<vec2> pts = p.own ? t.fine == K::FAR ? std::vector<vec2>{foot, {.955f, 2.945f}, {.92f, 2.985f}, {.74f, 3.155f}, {.68f, 3.175f}, {0, 3.215f}}
                                                           : std::vector<vec2>{foot, {.975f, 2.925f}, {.955f, 2.940f}, {.905f, 2.990f}, {.745f, 3.140f}, {.715f, 3.150f}, {.690f, 3.165f}, {.64f, 3.180f}, {.33f, 3.205f}, {0, 3.215f}}
                                  : t.fine == K::FAR ? std::vector<vec2>{foot, {.962f, 2.972f}, {.905f, CEIL}, {.62f, CEIL}, {.48f, CEIL}, {0, CEIL}}
                                                     : std::vector<vec2>{foot, {.972f, 2.948f}, {.962f, 2.972f}, {.905f, CEIL}, {.885f, CEIL + .004f}};
    const std::vector<Finish> f = p.own ? t.fine == K::FAR ? std::vector<Finish>{p.over, glow, slope_, glow, cream} : std::vector<Finish>{p.over, rail_, slope_, slope_, rail_, slope_, rail_, cream, cream}
                                  : t.fine == K::FAR ? std::vector<Finish>{p.over, pale, rail_, glow, rail_} : std::vector<Finish>{p.over, p.tube, pale, rail_};
    t.run(x0, x1, pts, s, 1, f);
    for (float w : {-1.f, 1.f}) {  // under the narrow ends it draws in like them
      const float a = w > 0 ? x1 : x0, b = a + w * 1.03f;
      if (fabsf(a) < 6.1f) continue;
      auto in = [&](vec2 q) { return vec3{b, q.y, s * q.x * .875f}; };
      for (size_t i = 0; i + 1 < pts.size(); i++) {
        const vec2 q = pts[i], r = pts[i + 1], d = r - q;
        Dig::face(t.m, {a, q.y, s * q.x}, in(q), in(r), {a, r.y, s * r.x}, {0, d.x, -s * d.y}, f[std::min(i, f.size() - 1)]);
      }
      if (!p.own && t.fine != K::FAR)
        for (int i = 0; i < 2; i++) K::pic(t.m, {a + w * (.26f + i * .51f), CEIL + .004f, s * (.425f - i * .025f)}, {0, 0, s * (.41f - i * .025f)}, {-s * .255f, 0, 0}, mesh, .4f, .16f);
    }
    if (t.fine == K::FAR) return;
    if (p.own) {
      const int n = std::max(1, (int)roundf((x1 - x0) / .92f));
      const float l = (x1 - x0) / n;
      for (int i = 0; i < n; i++) {
        const float u = x0 + i * l + .02f, v = x0 + (i + 1) * l - .02f;
        Dig::face(t.m, {u, 2.936f, s * .950f}, {v, 2.936f, s * .950f}, {v, 2.982f, s * .903f}, {u, 2.982f, s * .903f}, {0, -1, -s * 1.f}, glow);
        Dig::face(t.m, {u, 3.144f, s * .713f}, {v, 3.144f, s * .713f}, {v, 3.159f, s * .688f}, {u, 3.159f, s * .688f}, {0, -1, -s * 1.f}, glow);
      }
      return;
    }
    const int n = std::max(1, (int)roundf((x1 - x0) / .62f));  // the panes of mesh in their frames; with light behind them they shine by themselves
    const float l = (x1 - x0) / n;
    for (int i = 0; i < n; i++) K::pic(t.m, {x0 + (i + .5f) * l, CEIL + .004f, s * .46f}, {0, 0, s * .43f}, {-s * l * .5f, 0, 0}, mesh, .4f, .16f);
    if (s > 0) t.run(x0 < -6 ? x0 - 1.02f : x0, x1 > 6.2f ? x1 + 1.02f : x1, {{.035f, CEIL + .004f}, {.035f, CEIL - .012f}, {-.035f, CEIL - .012f}, {-.035f, CEIL + .004f}}, 1, 1, {rail_});
  }
  static const std::vector<vec2> &fold() {  // what a seat that folds up looks like from the doors: {out, above the floor}
    static const std::vector<vec2> o{{.002f, .25f}, {.028f, .28f}, {.044f, .46f}, {.044f, .76f}, {.012f, .82f}, {.004f, .99f}};
    return o;
  }
  // A bench. in, rear: sections of its shell, {ahead, above the floor} from the foot of the back.
  static void bench_(K &t, const Mf77 &p, const MetroNow::Seat &q) {
    const bool wall_ = q.back == 0;
    const float w = wall_ ? sgn(q.z0 + q.z1) : 0;
    const vec3 A = wall_ ? vec3{0, 0, -w} : vec3{-(float)q.back, 0, 0}, L = wall_ ? vec3{1, 0, 0} : vec3{0, 0, 1};
    const float a = wall_ ? q.x0 : q.z0, b = wall_ ? q.x1 : q.z1, D = wall_ ? q.z1 - q.z0 : q.x1 - q.x0, W = (b - a) * .5f;
    const vec3 mid = wall_ ? vec3{(a + b) * .5f, F, w > 0 ? q.z1 : q.z0} : vec3{q.back > 0 ? q.x1 : q.x0, F, (a + b) * .5f};
    const float s = mid.z < 0 ? 1.f : -1.f;  // to the aisle
    const Finish cloth_ = p.look == L8_JADE ? p.pad : S(0xffffff, M_SIGN, .8f);
    const vec4 *uv = p.look == L8_JADE ? nullptr : &cloth;
    if (t.fine == K::FAR) {
      const Finish dull = p.look == L8_JADE ? cloth_ : S(0x3e2048, M_PLAIN, .8f);
      t.bend(mid, A, L, W, {{D, .41f}, {.10f, .41f}, {.06f, .81f}}, 1, dull);
      t.bend(mid, A, L, W, {{.06f, .81f}, {.04f, .99f}}, 1, p.head);
      if (!wall_) t.bend(mid, A, L, W, {{0, .25f}, {0, .48f}}, -1, p.shell), t.bend(mid, A, L, W, {{0, .48f}, {0, .74f}}, -1, dull), t.bend(mid, A, L, W, {{0, .74f}, {0, .99f}}, -1, p.head);
      return;
    }
    const bool fine = t.fine == K::BODY;
    const int n = wall_ ? 3 : 2 * W > .6f ? 2 : 1;
    const float ww = 2 * W / n;
    std::vector<vec2> in{{D, .350f}, {D - .003f, .395f}, {D - .05f, .412f}, {.175f, .398f}, {.115f, .455f}, {.072f, .81f}, {.050f, .975f}, {.036f, .99f}}, rear{{D, .350f}, {D, .350f}, {D - .05f, .345f}, {.175f, .325f}, {.02f, .30f}, {0, .81f}, {0, .975f}, {.012f, .99f}};
    size_t low = 3, top = 5;  // there the back begins, there its bare upper part
    if (!fine) in = {{D, .350f}, {D - .01f, .408f}, {.14f, .402f}, {.072f, .81f}, {.045f, .99f}}, rear = {{D, .350f}, {D, .350f}, {.03f, .30f}, {0, .81f}, {0, .99f}}, low = 2, top = 3;
    if (t.big()) {
      t.bend(mid, A, L, W, std::vector<vec2>(in.begin(), in.begin() + top + 1), 1, p.shell);
      t.bend(mid, A, L, W, std::vector<vec2>(in.begin() + top, in.end()), 1, p.head);
      t.bend(mid, A, L, W, {in.back(), rear.back()}, 1, p.head);
      for (float e : {-1.f, 1.f}) t.cheek(mid + L * (e * W), A, L * e, in, rear, p.shell);
      t.bend(mid, A, L, W, {{D, .350f}, {.02f, .30f}}, -1, p.shell);
      for (int i = 0; i < n; i++) {
        const vec3 o = mid + L * (-W + ww * (i + .5f));
        const float h = ww * .5f - .024f;
        std::vector<vec2> c{{D - .022f, .412f}, {D - .055f, .426f}, {.180f, .412f}, {.126f, .462f}, {.085f, .805f}};
        if (!fine) c = {{D - .03f, .420f}, {.148f, .414f}, {.085f, .805f}};
        t.bend(o, A, L, h, c, 1, cloth_, uv);
        if (!wall_) {  // on the outside a seat for those who stand by the door, folded up
          std::vector<vec2> f = fold();
          for (auto &v : f) v.x = -v.x;
          if (!fine) f = {{-.004f, .25f}, {-.044f, .46f}, {-.044f, .76f}, {-.004f, .99f}};
          const size_t m = f.size() - (fine ? 3 : 2);
          t.bend(o, A, L, h + .016f, std::vector<vec2>(f.begin(), f.begin() + m + 1), -1, p.shell);
          t.bend(o, A, L, h + .016f, std::vector<vec2>(f.begin() + m, f.end()), -1, p.head);
          if (p.look == L8_JADE) t.bend(o, A, L, h + .014f, {{-.047f, .32f}, {-.047f, .785f}}, -1, cloth_);  // only a strip of the shell shows, at the bottom
          else t.bend(o, A, L, h, {{-.047f, .475f}, {-.047f, .755f}}, -1, cloth_, uv);
          if (fine)
            for (float e : {-1.f, 1.f}) t.cheek(o + L * (e * (h + .016f)), A, L * e, {f[1], f[2], f[3], f[4]}, {{0, .28f}, {0, .46f}, {0, .76f}, {0, .82f}}, p.shell);
        }
      }
      if (!wall_ && fine) {  // the one leg
        const vec3 o{mid.x - q.back * D * .42f, F, (q.z0 + q.z1 > 0 ? 1.f : -1.f) * (n > 1 ? .44f : .80f)};
        t.m.st = S(own13(p) ? 0xb8b8b3 : 0x5b5c5d, M_PLAIN, .4f);
        t.m.bbox(o + vec3{-.05f, 0, -.05f}, o + vec3{.05f, .335f, .05f}, 4 | 8);
      }
      if (wall_) {  // a box below
        t.bend(mid, A, L, W - .03f, {{D - .16f, .0f}, {D - .10f, .345f}}, 1, S(own13(p) ? 0xb8b8b3 : 0x5b5c5d, M_PLAIN, .4f));
      }
    }
    if (p.look == L13) {  // a steel arch on the seats that stand alone
      if (t.fine != K::BODY || n > 1) return;
      const vec3 o = mid + A * .03f + L * (s * (W - .15f));
      std::vector<vec3> h;
      for (int i = 0; i <= 6; i++) h.push_back(o + L * (cosf(PI * i / 6) * .115f) + vec3{0, .965f + sinf(PI * i / 6) * .155f, 0});
      t.bar(h, .015f, p.tube, 5);
      return;
    }
    if (wall_ || !t.big()) return;
    // a rail over the back, held by a white horn at either end
    const Finish horn = p.look == L8_JADE ? p.tube : S(0xdedcd5, M_PLAIN, .2f);
    const vec3 o = mid + A * .028f;
    for (float e : {-1.f, 1.f}) {
      const vec3 g = o + L * (e * (W - .035f));
      if (fine) t.bar({g + vec3{0, .96f, 0}, g + vec3{0, 1.05f, 0} - L * (e * .012f), g + vec3{0, 1.115f, 0} - L * (e * .055f), g + vec3{0, 1.13f, 0} - L * (e * .125f)}, p.look == L8_JADE ? .019f : .026f, horn, 6);
      else t.bar({g + vec3{0, .96f, 0}, g + vec3{0, 1.13f, 0} - L * (e * .10f)}, .024f, horn, 4);
    }
    t.bar({o - L * (W - .14f) + vec3{0, 1.13f, 0}, o + L * (W - .14f) + vec3{0, 1.13f, 0}}, .019f, p.tube, 6);
  }
  static bool own13(const Mf77 &p) { return p.look == L13; }
  static void seats(K &t, const Mf77 &p, const Rolling &q, bool front) {
    for (auto &c : bench(p.look, front)) {
      if (c.back != 2) {
        bench_(t, p, c);
        continue;
      }
      // a panel at the closed end, on its side to the doors seats that fold up
      const float w = c.x0 > 0 ? 1.f : -1.f, x = w > 0 ? c.x0 : c.x1, s = c.z0 > 0 ? 1.f : -1.f, z0 = std::min(fabsf(c.z0), fabsf(c.z1));
      if (t.fine == K::NEAR) continue;
      t.m.st = p.shell;
      t.m.bbox({c.x0, F + (p.own ? .10f : .25f), c.z0}, {c.x1, F + .99f, c.z1}, t.fine == K::FAR ? 4 : 0);
      if (t.fine == K::FAR) continue;
      for (int i = 0; i < (p.own ? 1 : 2); i++) {
        const vec3 o{x, F, s * (z0 + .245f + i * .45f)};
        std::vector<vec2> f = fold();
        t.bend(o, {-w, 0, 0}, {0, 0, 1}, .215f, t.fine == K::BODY ? f : std::vector<vec2>{f[0], f[2], f[3], f[5]}, 1, p.shell);
        t.bend(o, {-w, 0, 0}, {0, 0, 1}, .200f, {{.047f, p.look == L8_JADE ? .32f : .475f}, {.047f, .755f}}, 1, p.look == L8_JADE ? p.pad : S(0xffffff, M_SIGN, .8f), p.look == L8_JADE ? nullptr : &cloth);
      }
      if (t.fine != K::BODY) continue;
      if (p.own) {
        std::vector<vec3> h;
        for (int i = 0; i <= 6; i++) h.push_back({x + w * .03f, F + .97f + sinf(PI * i / 6) * .17f, s * (z0 + .17f + cosf(PI * i / 6) * .12f)});
        t.bar(h, .015f, p.tube, 5);
      } else
        t.bar({{x + w * .03f, F + .97f, s * (z0 + .04f)}, {x + w * .03f, F + 1.10f, s * (z0 + .06f)}, {x + w * .03f, F + 1.13f, s * (z0 + .14f)}, {x + w * .03f, F + 1.13f, s * 1.05f}}, .019f, p.look == L8_JADE ? p.tube : S(0xdedcd5, M_PLAIN, .2f), 6);
    }
    for (int i = 0; i < 3; i++) {
      const float c = q.door(i, front);
      if (p.own) {  // three rods that come down from a bright dish and join in one foot
        if (t.fine == K::FAR) t.bar({{c, F, 0}, {c, 3.2f, 0}}, .022f, p.tube);
        if (t.fine == K::MID) t.bar({{c, F, 0}, {c, F + .85f, 0}, {c + .10f, F + 1.0f, 0}, {c + .10f, 3.15f, 0}}, .020f, p.tube), dish(t, p, c);
        if (t.fine != K::BODY) continue;
        t.bar({{c, F, 0}, {c, F + .80f, 0}}, .021f, p.tube, 8);
        for (int j = 0; j < 3; j++) {
          const vec3 r = yawDir(j * TAU / 3 + .5f) * .12f, at{c, 0, 0};
          t.bar({at + vec3{0, F + .78f, 0}, at + r * .7f + vec3{0, F + .90f, 0}, at + r + vec3{0, F + 1.06f, 0}, at + r + vec3{0, 3.16f, 0}}, .015f, p.tube, 5);
        }
        t.m.st = p.tube;
        t.m.cyl({c, F, 0}, {c, F + .05f, 0}, .042f, .030f, 8, false);
        dish(t, p, c);
        for (float s : {-1.f, 1.f}) t.m.st = S(0xb01c14, M_PLAIN, .16f, .03f), t.m.ball({c, 2.896f, s * .980f}, {.030f, .022f, .030f}, 8, 4);  // red lamps over the doors
        continue;
      }
      if (!t.big()) continue;
      for (float e : {-.43f, .43f}) {
        t.bar({{c + e, F, 0}, {c + e, CEIL, 0}}, .020f, p.tube, 8);
        if (t.fine != K::BODY) continue;
        t.m.st = p.tube;
        t.m.cyl({c + e, F, 0}, {c + e, F + .03f, 0}, .045f, .032f, 10, false);
      }
    }
    for (int i = 0; i < 2; i++) {
      const float b = bay(i, front), sd = i ? -1.f : 1.f;
      if (p.own) {  // a dish over each bay too; from it one rod that bends aside to the corner of the benches
        if (t.fine == K::BODY || t.fine == K::MID) dish(t, p, b);
        if (t.fine == K::BODY) t.bar({{b + .78f, F + .95f, sd * .13f}, {b + .78f, F + 1.30f, sd * .11f}, {b + .60f, F + 1.65f, sd * .02f}, {b + .10f, F + 1.80f, 0}, {b, F + 1.90f, 0}, {b, 3.17f, 0}}, .017f, p.tube, 6);
        continue;
      }
      if (t.fine != K::BODY) continue;
      // a round fan behind ribs; a grip on a short arm
      const float x = b + .62f;
      for (int j = 0; j < 4; j++) t.disc({x, CEIL - .013f - j * .002f, 0}, {0, -1, 0}, .23f - j * .055f, j & 1 ? S(0x2a2b2d, M_PLAIN, .5f) : S(0x85878a, M_METAL, .4f, 0, .5f), 16);
      const Finish pale = S(0xdedcd5, M_PLAIN, .25f);
      t.bar({{b - .3f, CEIL, 0}, {b - .3f, CEIL - .10f, 0}}, .012f, p.tube, 5);
      t.bar({{b - .3f, CEIL - .09f, 0}, {b - .3f, CEIL - .15f, .02f}, {b - .3f, CEIL - .27f, 0}, {b - .3f, CEIL - .15f, -.02f}, {b - .3f, CEIL - .09f, 0}}, .014f, pale, 5);
    }
    // where a bench would be by the driver's wall: two seats a side, folded up
    if (front && t.fine == K::BODY)
      for (float s : {-1.f, 1.f})
        for (int i = 0; i < (p.own ? 1 : 2); i++) {
          const vec3 o{q.cab, F, s * (.62f + i * .0f)};
          if (i) continue;
          t.bend(o, {-1, 0, 0}, {0, 0, 1}, .215f, fold(), 1, p.shell);
          t.bend(o, {-1, 0, 0}, {0, 0, 1}, .200f, {{.047f, p.look == L8_JADE ? .32f : .475f}, {.047f, .755f}}, 1, p.look == L8_JADE ? p.pad : S(0xffffff, M_SIGN, .8f), p.look == L8_JADE ? nullptr : &cloth);
        }
  }
  static void dish(K &t, const Mf77 &p, float x) {  // a round lamp under the ceiling of line 13
    const int n = t.fine == K::BODY ? 18 : 10;
    t.m.st = S(0x8e9193, M_PLAIN, .25f);
    t.m.cyl({x, 3.165f, 0}, {x, 3.195f, 0}, .27f, .30f, n, false);
    t.disc({x, 3.165f, 0}, {0, -1, 0}, .27f, S(0x8e9193, M_PLAIN, .25f), n);
    t.disc({x, 3.160f, 0}, {0, -1, 0}, .20f, S(0xfff6e6, M_GLOW, .5f, .26f), n);
    if (t.fine == K::BODY) t.disc({x, 3.156f, 0}, {0, -1, 0}, .145f, S(0x8e9193, M_PLAIN, .25f), 14);
  }

  // ---- the face ----
  static vec3 at(float u, float v) { return nose().face(u, v); }
  static Cut glass() { return {-.985f, .985f, 1.915f, 2.93f, .035f, .115f, -.115f}; }
  static Cut pill() { return {-.725f, .725f, 2.985f, 3.265f, .139f}; }
  static void head_(K &t, const Rolling &q, const Mf77 &p) {
    const Cap &c = nose();
    const K::Surf o = [](float u, float v) { return at(u, v); };
    const std::vector<float> bow = t.fine == K::FAR ? std::vector<float>{-.5f, 0, .5f} : t.fine == K::MID ? std::vector<float>{-.7f, -.35f, 0, .35f, .7f} : std::vector<float>{-.85f, -.65f, -.43f, -.2f, 0, .2f, .43f, .65f, .85f};
    const std::vector<float> knots = t.fine == K::FAR ? std::vector<float>{1.60f, 2.38f} : std::vector<float>{.94f, 1.25f, 1.60f, 1.89f, 2.38f, 2.95f};
    const Cut win = glass(), door{DX0, DX1, FOOT, HEAD, .02f}, pane{DX0 + .11f, DX1 - .11f, 1.93f, 2.76f, .10f};
    const float A = c.A(), B = c.B();
    if (t.big()) {
      t.round_ = t.fine == K::BODY ? 4 : 3;
      t.ys = knots;
      if (t.fine == K::BODY) t.ys.push_back(1.45f), t.ys.push_back(1.77f), t.ys.push_back(2.91f);
      t.ys = t.with(c.up);
      const std::vector<float> rows = t.ys;
      const bool flat = t.fine == K::FAR;
      for (float s : {-1.f, 1.f}) {
        const K::Surf side = [&, s](float u, float v) { return c.side(u, v, s); }, back = [&, s](float u, float v) { return c.side(u, v, s) - K::normal(side, u, v, s) * .035f; };
        t.ys = rows;
        t.sheet(t.m, side, s, {c.from, DX0, FOOT, c.up.y1}, p.side());
        t.sheet(t.m, side, s, {DX0, A - (p.own ? .02f : .05f), FOOT, c.up.y1}, p.pale(), {flat ? pane : door});
        t.sheet(t.m, side, s, {A - (p.own ? .02f : .05f), A, FOOT, c.up.y1}, p.jade ? std::vector<Band>{{0, p.white}, {1.77f, p.green}, {HEAD, p.white}} : std::vector<Band>{{0, p.white}});
        t.ub = t.fine == K::BODY ? std::vector<float>{A + .033f, A + .066f} : std::vector<float>{A + .05f};
        t.ys = {.94f, 1.25f};
        t.ys = t.with(c.low);
        t.sheet(t.m, side, s, {A, B, c.low.y0, c.mid}, {{0, p.white}});
        t.ys = rows;
        t.sheet(t.m, side, s, {A, B, c.mid, c.up.y1}, {{0, p.mask}});
        t.ub.clear();
        t.ys = {.94f};
        t.ys = t.with(c.low);
        t.sheet(t.m, [&, s](float u, float v) { vec3 a = c.side(A, v, s); return vec3{a.x - u, a.y, a.z}; }, -s, {0, .24f, c.low.y0, FOOT + .01f}, {{0, p.white}});  // the skirt goes a little way back below the sides
        if (!flat) {
          t.ys = {1.60f, 2.35f};
          t.rim(t.m, side, s, door, {{.012f, .003f}, {0, .003f}, {0, -.035f}}, p.rubber);
          t.sheet(t.m, back, s, door, p.jade ? std::vector<Band>{{0, p.white}, {1.77f, p.green}} : std::vector<Band>{{0, p.white}}, {pane});
          t.sheet(t.m, side, s, {q.cab, 7.24f, F, 3.05f}, {{0, S(0x5b5e62, M_PLAIN, .5f)}}, {pane}, -.085f, -s);
          t.rim(t.m, back, s, pane, {{0, 0}, {.004f, -.05f}}, p.dark);
        }
        TrainArt::frame(t, flat ? side : back, s, pane, .035f, p.rubber, p.dark, p.pane, .020f);
        TrainArt::jamb(t, TrainMf77::skin(), c.from, FOOT, HEAD, s, -1, p.rubber);
      }
      // the roof down to the face, at its edge a white rim
      const K::Surf r = [&](float u, float v) { return c.top(u, v); };
      t.ys = t.fine == K::FAR ? std::vector<float>{0} : std::vector<float>{-.56f, 0, .56f};
      t.ub = t.fine == K::FAR ? std::vector<float>{6.9f} : std::vector<float>{6.7f, 6.85f, 7.0f, 7.10f, A, A + .05f};
      t.sheet(t.m, r, -1, {c.from, A - (p.own ? .02f : .05f), -1, 1}, {{-9, p.roof}});
      t.sheet(t.m, r, -1, {A - (p.own ? .02f : .05f), A, -1, 1}, {{-9, p.white}});
      t.sheet(t.m, r, -1, {A, B, -1, 1}, {{-9, p.mask}});
      // the face itself: a white skirt round the bumper, above it the mask with glass, display and lamps
      t.ub = bow;
      t.ys = {.94f, 1.25f};
      t.sheet(t.m, o, -1, c.plate(false), {{0, p.white}}, {Cut{-.555f, .555f, .60f, 1.10f}});
      t.ys = rows;
      const Cut pil = pill();
      if (t.fine == K::MID) t.round_ = 4;
      t.sheet(t.m, o, -1, c.plate(true), {{0, p.mask}}, {win, pil});
      t.ys = knots;
      if (t.fine == K::BODY) {
        t.rim(t.m, o, -1, win, {{.030f, 0}, {.024f, .008f}, {.010f, .008f}, {0, -.030f}}, p.rubber);
        t.rim(t.m, o, -1, pil, {{.030f, 0}, {.024f, .012f}, {.006f, .012f}, {0, -.030f}}, p.line);
      } else {
        t.rim(t.m, o, -1, win, {{.028f, .003f}, {0, .003f}, {0, -.030f}}, p.rubber);
        t.rim(t.m, o, -1, pil, {{.028f, .004f}, {0, .004f}, {0, -.030f}}, p.line);
      }
      t.fill(o, -1, pil, -.030f, S(0x0a0b0c, M_PLAIN, .3f));
      t.glass(o, -1, win, -.028f, S(0x12171a, M_PANE, .05f, 0, .28f));
      if (t.fine != K::FAR) {
        t.fill(o, -1, {-1.0f, 1.0f, 1.536f, 1.548f}, .003f, S(p.jade ? 0x12463e : 0x35597a, M_PLAIN, .5f));  // the ledge under the mask
        if (!p.jade || p.look == L8_JADE) t.fill(o, -1, {-.165f, .165f, 1.555f, 1.710f}, .004f, S(0x0d0e10, M_PLAIN, .4f));
        // one wiper, parked across the glass
        auto h = [&](float u, float v, float d) { return o(u, v) + K::normal(o, u, v, -1) * d; };
        const float e = p.jade ? .16f : -.62f;
        t.bar({h(0, 1.78f, .01f), h(e * .2f, 1.86f, .06f), h(e * .62f, 2.18f, .045f)}, .014f, p.rubber, 5);
        t.bar({h(e * .40f, 1.98f, .02f), h(e * .62f, 2.18f, .030f), h(e * 1.05f, 2.62f, .02f)}, .011f, p.rubber, 4);
        t.spot(o, -1, 0, 1.78f, .012f, .050f, p.rubber, 12);
      }
      // the bumper: a block of rubber in a gap of the skirt
      const K::Surf bf = [](float u, float v) { const vec3 a = at(u, 1.25f); return vec3{a.x + .045f, v, u}; };
      t.ys.clear();
      t.round_ = 2;
      t.ub = t.fine == K::FAR ? std::vector<float>{0} : std::vector<float>{-.36f, -.12f, .12f, .36f};
      t.plate(bf, -1, {-.545f, .545f, .77f, 1.09f, .03f}, -.30f, 0, p.bumper, .02f);
      t.round_ = 3;
      t.ub.clear();
      t.m.st = p.under;
      t.m.bbox({6.85f, .56f, -.60f}, {7.36f, 1.03f, .60f}, 8);
      t.m.bbox({6.6f, .66f, -1.0f}, {7.16f, 1.03f, 1.0f}, 8);
      TrainArt::cabin(t, q, p.look == L13 ? p.lining : p.dado, S(0x3f4245, M_PLAIN, .45f), S(0x6b6d6a, M_PLAIN, .5f));
      return;
    }
    // small things
    const Finish grip = p.own ? S(0x9b9d9c, M_METAL, .34f, 0, .7f) : p.navy;
    for (float s : {-1.f, 1.f}) {
      const K::Surf side = [&, s](float u, float v) { return c.side(u, v, s); };
      auto off = [&](float u, float v, float d) { return side(u, v) + K::normal(side, u, v, s) * d; };
      for (float x : {DX1 + .025f, DX0 - .04f}) t.bar({off(x, 1.05f, 0), off(x, 1.08f, .048f), off(x, 1.60f, .052f), off(x, 2.09f, .048f), off(x, 2.12f, 0)}, p.own ? .015f : .021f, grip, 6);
      t.ys = {1.60f, 2.35f};
      t.fill(side, s, {DX0 + .11f, DX1 - .11f, 2.33f, 2.355f}, -.034f, p.alu);
      t.bar({off(DX0 + .09f, 1.72f, -.035f), off(DX0 + .09f, 1.72f, .01f), off(DX0 + .20f, 1.72f, .01f)}, .010f, p.steel, 5);
      t.ys = {HEAD, 2.91f, 3.10f};
      t.plate(side, s, {DX0 + .10f, DX0 + .24f, 2.90f, 3.205f}, -.02f, .045f, p.white, .012f);  // two lamps on a box at the edge of the roof
      t.spot(side, s, DX0 + .17f, 3.13f, .047f, .032f, S(0xc9822a, M_PLAIN, .25f, .02f), 9);
      t.spot(side, s, DX0 + .17f, 3.00f, .047f, .032f, p.dark, 9);
      const vec3 a = off(DX0 - .22f, 1.10f, .004f), u = off(DX0 - .22f, 1.18f, .004f), f = norm(side(DX0 - .1f, 1.14f) - side(DX0 - .3f, 1.14f));
      K::pic(t.m, (a + u) * .5f, f * (s * .16f), (u - a) * .5f, units[p.jade ? 3 : 0], .4f);
      // hoses below the skirt, steps under the door
      t.bar({{7.32f, .92f, s * .62f}, {7.42f, .72f, s * .66f}, {7.40f, .50f, s * .64f}, {7.24f, .44f, s * .56f}}, .030f, p.rubber, 6);
      t.bar({{7.24f, .86f, s * .78f}, {7.32f, .62f, s * .80f}, {7.18f, .48f, s * .74f}}, .018f, p.rubber, 5);
      for (float x : {6.52f, 6.96f}) t.bar({{x, .92f, s * 1.08f}, {x, .47f, s * 1.10f}}, .012f, p.steel, 4);
      for (float y : {.48f, .70f}) t.bar({{6.52f, y, s * 1.10f}, {6.96f, y, s * 1.10f}}, .015f, p.steel, 4);
      for (float y : {1.15f, 1.44f}) t.spot(o, -1, s * .80f, y, .002f, .009f, p.dark, 5);
    }
    t.ys.clear();
    for (float y : {6.73f}) {  // the rib across the roof where it begins to sink
      std::vector<vec3> b;
      for (int i = 0; i <= 8; i++) b.push_back(c.top(y, -1 + i * .25f) + vec3{0, .004f, 0});
      t.bar(b, .022f, p.roof, 5);
    }
  }

  // ---- doors and lamps ----
  static void leaf(K &t, const Rolling &q, float d) {  // one leaf on the right side, its closing edge at 0
    const Mf77 p(q.look);
    const TrainSkin &k = TrainMf77::skin();
    const float D = q.dw - .008f, a = std::min(0.f, d * D), b = std::max(0.f, d * D), y0 = 1.035f, y1 = HEAD - .004f, T = .045f;
    if (t.fine == K::BODY) t.round_ = 2;  // there are twelve in a car
    const K::Surf o = [&](float x, float y) { return vec3{x, y, k.at(y) + .010f}; }, i = [&](float x, float y) { return vec3{x, y, k.at(y) + .010f - T}; };
    const Cut win{std::min(d * .165f, d * .745f), std::max(d * .165f, d * .745f), 1.92f, 2.76f, .075f}, all{a, b, y0, y1};
    auto strip = [&](float u, float v) { return Cut{std::min(d * u, d * v), std::max(d * u, d * v), y0, y1}; };
    const std::vector<float> bend = t.fine == K::FAR ? std::vector<float>{1.60f} : std::vector<float>{1.60f, 2.35f};
    if (t.big()) {
      t.ys = bend;
      std::vector<Cut> cut{win, strip(D - .062f, D).paint(p.rubber), strip(0, .034f).paint(p.rubber)};
      if (!p.jade) {  // a light blue stroke along the edge; close by it has round ends and lies on the sheet, which takes fewer corners than a hole
        Cut pill = strip(.034f, .108f);
        pill.y0 = 1.80f, pill.y1 = 2.72f;
        if (t.fine != K::BODY) cut.push_back(pill.paint(p.blue));
        else pill.r = .035f, t.fill(o, 1, pill, .003f, p.blue);
      }
      t.sheet(t.m, o, 1, all, p.jade ? std::vector<Band>{{0, p.white}, {1.77f, p.green}} : std::vector<Band>{{0, p.grey}, {1.45f, p.white}}, cut);
      std::vector<Cut> in{win};
      if (t.fine != K::FAR) in.push_back(strip(0, .034f).paint(p.rubber)), in.push_back(strip(D - .08f, D).paint(p.rubber));
      t.sheet(t.m, i, 1, all, p.jade ? std::vector<Band>{{0, p.door_}} : std::vector<Band>{{0, S(0x7f8184, M_PLAIN, .35f)}, {1.30f, p.door_}}, in, 0, -1);
      TrainArt::frame(t, o, 1, win, T, p.rubber, p.dark, p.pane, .022f);
      if (t.fine == K::FAR) return;
      for (float x : {0.f, d * D})
        for (int j = 0; j < 3; j++) {
          const float e = j > 1 ? 2.35f : j ? 1.60f : y0, f = j > 1 ? y1 : j ? 2.35f : 1.60f;
          Dig::face(t.m, o(x, e), i(x, e), i(x, f), o(x, f), {x == 0 ? -d : d, 0, 0}, p.rubber);
        }
      if (t.fine == K::BODY) {  // the box one opens it with
        const float x = d * .095f, z = k.at(2.05f) + .010f - T;
        t.m.st = p.latch;
        t.m.bbox({x - .048f, F + .84f, z - .045f}, {x + .048f, F + 1.15f, z + .004f}, 32);
      }
      return;
    }
    // outside a dark plate beside the edge, with a small green light; what is written on the doors lies on both leaves
    t.round_ = 1;
    const float h = d * .100f;
    t.plate(o, 1, {h - .062f, h + .062f, 1.98f, 2.18f, .02f}, 0, .016f, p.own ? S(0xa9abab, M_PLAIN, .3f) : p.jade ? S(0x3a3b3e, M_PLAIN, .35f) : p.navy, .006f);
    if (p.look == L8_JADE) {
      t.fill(o, 1, {h - d * .016f - .013f, h - d * .016f + .013f, 2.005f, 2.115f}, .017f, S(0x0c0d0e, M_PLAIN, .5f));  // the slot one puts the fingers in
      t.fill(o, 1, {a + .04f, b - .04f, 1.108f, 1.114f}, .002f, S(0x55565a, M_PLAIN, .5f));
    }
    if (d > 0) t.spot(o, 1, h - .025f, p.look == L8_JADE ? 2.15f : 2.08f, .018f, .014f, S(0x39c46a, M_GLOW, .4f, .05f), 8);
    if (!p.jade) {
      const float y = 1.665f, m = lerp(says.x, says.z, 120 / 344.f);  // the gap between the two words is the gap between the leaves
      const vec3 u = (o(0, y + .07f) - o(0, y - .07f)) * .5f;
      const float px = .0024f;  // metres to a pixel
      if (d < 0) K::pic(t.m, o(-60 * px - .034f, y) + vec3{0, 0, .004f}, {60 * px, 0, 0}, u, {says.x, says.y, m, says.w}, .3f);
      else {
        K::pic(t.m, o(112 * px + .034f, y) + vec3{0, 0, .004f}, {112 * px, 0, 0}, u, {m, says.y, says.z, says.w}, .3f);
        K::pic(t.m, o(.67f, y) + vec3{0, 0, .004f}, {.095f, 0, 0}, (o(0, y + .095f) - o(0, y - .095f)) * .5f, square[p.look], .3f);
      }
    }
    if (d < 0) {
      const vec3 c = i(d * .45f, 2.02f) - vec3{0, 0, .002f}, u = (i(0, 2.10f) - i(0, 1.94f)) * .5f;
      K::pic(t.m, c, {-.05f, 0, 0}, u, TrainSigns::mind, .4f);
      K::pic(t.m, c + vec3{0, 0, .006f}, {.05f, 0, 0}, u, TrainSigns::mind, .4f);
    }
  }
  static void lamps(MB &m, const Rolling &q, bool tail) {
    MB none(m.out);
    K t(m, none, K::BODY);
    const bool own = q.look == L13;
    for (float s : {-1.f, 1.f})
      for (int i = 0; i < 2; i++) {  // the rings stand upright in the sloping mask. The inner ones shine ahead and the outer ones behind; on line 13 the outer ones do both
        const float u = s * (i ? .77f : .55f), y = 1.735f, x = at(u, y).x + .004f;
        const bool on = own ? i == 1 : i == tail;
        m.st = S(0x8d9093, M_METAL, .22f, 0, .9f);
        m.cyl({x - .05f, y, u}, {x + .016f, y, u}, .083f, .080f, 16, false);
        t.disc({x + .016f, y, u}, {1, 0, 0}, .080f, S(0xa9acae, M_METAL, .20f, 0, 1), 16);
        t.disc({x + .018f, y, u}, {1, 0, 0}, .060f, on ? S(tail ? 0xf01c0e : 0xfff8ec, M_GLOW, .3f, tail ? .22f : .62f) : S(own ? 0x3b3f42 : 0x1a2140, M_PLAIN, .06f), 16);
        if (!on) t.disc({x + .020f, y, u}, {1, 0, 0}, .024f, S(own ? 0x8f9496 : 0x2c3872, M_PLAIN, .06f), 10);
      }
  }
  static void put(MB &m, float u, float v, float a, float b, float off, vec4 uv, float em) {  // a picture on the face
    if (uv.z == 0) return;
    const K::Surf o = [](float u, float v) { return at(u, v); };
    const vec3 c = o(u, v) + K::normal(o, u, v, -1) * off, up = norm(o(u, v + .05f) - o(u, v - .05f)) * b, r = norm(o(u - .05f, v) - o(u + .05f, v)) * a;
    K::pic(m, c, r, up, uv, .3f, em);
  }
  static void sign(MB &m, const Rolling &q, int line, int way) {
    if ((size_t)line >= words.size()) return;
    const Words &w = words[line];
    const bool own = q.look == L13, jade = q.look >= L8_JADE;
    // the display follows the bow of the face in three pieces
    for (int i = 0; i < 4; i++) {
      const float a = i / 4.f, b = (i + 1) / 4.f;
      put(m, .60f - 1.2f * (a + b) * .5f, 3.125f, .150f, .098f, -.026f, {lerp(w.sign[way].x, w.sign[way].z, a), w.sign[way].y, lerp(w.sign[way].x, w.sign[way].z, b), w.sign[way].w}, own ? .55f : .22f);
    }
    if (!own) {  // a round lamp at either end tells the way
      MB none(m.out);
      K t(m, none, K::BODY);
      for (float s : {-1.f, 1.f}) t.spot([](float u, float v) { return at(u, v); }, -1, s * .63f, 3.125f, -.022f, .042f, way ? S(0xe8c02a, M_GLOW, .3f, .16f) : S(0x3a78e8, M_GLOW, .3f, .16f), 12);
    }
    if (own) put(m, .83f, 1.40f, .155f, .082f, .006f, w.no[way], .02f);
    else put(m, 0, 1.632f, .155f, .073f, .008f, q.look == L8_JADE ? w.old[way] : w.no[way], .02f);
    if ((size_t)line >= TrainSigns::ring.size()) return;
    put(m, jade ? 0 : .22f, 1.32f, jade ? .137f : .115f, jade ? .137f : .115f, .005f, TrainSigns::ring[line], .02f);
    if (!jade) put(m, -.21f, 1.32f, .115f, .115f, .005f, tram, .02f);
    if (!jade)  // and once on each side behind the driver's door
      for (float s : {-1.f, 1.f}) {
        const Cap &c = nose();
        const K::Surf side = [&, s](float u, float v) { return c.side(u, v, s); };
        const vec3 a = side(5.90f, 2.295f), b = side(5.90f, 2.525f), f = norm(side(6.0f, 2.41f) - side(5.8f, 2.41f));
        K::pic(m, (a + b) * .5f + K::normal(side, 5.9f, 2.41f, s) * .005f, f * (s * .115f), (b - a) * .5f, TrainSigns::ring[line], .3f);
      }
  }
  static void strips(MB &m, const Rolling &q, vec4 map, int line) {
    const TrainSkin &k = TrainMf77::skin();
    if (q.look >= L8_JADE && (size_t)line < TrainSigns::ring.size())  // the line under every wide window, where the owner has his mark
      for (float s : {-1.f, 1.f})
        for (float x : {-.5f, .5f}) K::pic(m, {x * q.pitch, 1.51f, s * (k.at(1.51f) + .006f)}, {s * .17f, 0, 0}, {0, .17f, 0}, TrainSigns::ring[line], .3f);
    for (float s : {-1.f, 1.f})
      for (int i = 0; i < q.doors; i++) {
        const vec3 a = slope(q.look, s, .10f, .008f), b = slope(q.look, s, .90f, .008f), r{-s * 2 * MAPW, 0, 0}, p = a + vec3{q.door(i) + s * MAPW, 0, 0};
        m.st = S(0xffffff, M_SIGN, .3f, .10f);
        m.quadUV(p, p + r, p + r + (b - a), p + (b - a), map);
      }
  }
  static constexpr float MAPW = .86f;
  static vec3 slope(int look, float s, float t, float lift) {  // on the band over the doors, t from 0 at its foot to 1
    const vec2 a = look == L13 ? vec2{.905f, 2.990f} : vec2{.962f, 2.965f}, b = look == L13 ? vec2{.745f, 3.140f} : vec2{.905f, CEIL}, p = a + (b - a) * t, d = norm(b - a);
    return {0, p.y + d.x * lift, s * (p.x - d.y * lift)};
  }
  // On line 13 the map over each door has a small lamp for every station still to come.
  static void live(MB &m, const Rolling &q, const MetroLine &l, int to, float time) {
    if (q.look != L13) return;
    std::vector<int> on;  // as in MetroSigns::stops
    for (int j = 0; j < (int)l.stop.size(); j++)
      if (l.stop[j].pair < 0 || l.stop[j].pair > j) on.push_back(l.stop[j].station);
    const int n = (int)on.size(), at_ = (int)(std::find(on.begin(), on.end(), l.stop[to].station) - on.begin()), way = l.stop[to].nth == to ? 1 : -1;
    const float a0 = n > 7 ? .110f : .140f, a1 = n > 7 ? .910f : .940f, y = n > 7 ? .17f : .34f;
    m.st = S(0xffc21e, M_GLOW, .4f, .45f);
    for (int k = at_; k >= 0 && k < n; k += way) {
      if (k == at_ && fmodf(time, 1.f) > .6f) continue;
      for (float s : {-1.f, 1.f}) {
        const vec3 lo = slope(q.look, s, .10f, .012f), up = slope(q.look, s, .90f, .012f) - lo, r{-s * .007f, 0, 0}, h = norm(up) * .007f;
        for (int i = 0; i < q.doors; i++) {
          const vec3 p = lo + up * y + vec3{q.door(i) + s * (MAPW - 2 * MAPW * lerp(a0, a1, k / std::max(1.f, n - 1.f))), 0, 0};
          m.quad(p - r - h, p + r - h, p + r + h, p - r + h);
        }
      }
    }
  }
};

const TrainSkin &TrainMf77::skin() {
  static const TrainSkin o{{{1.03f, 1.180f}, {1.45f, 1.220f}, {1.60f, 1.230f}, {1.77f, 1.220f}, {2.35f, 1.155f}, {2.88f, 1.090f}, {2.91f, 1.115f}, {3.10f, 1.120f}, {3.21f, 1.070f}, {3.30f, .950f}, {3.36f, .800f}}, .10f};
  return o;
}
std::vector<vec2> TrainMf77::band() { return {{.960f, 2.968f}, {.905f, Mf77::CEIL}}; }
void TrainMf77::car(TrainKit &t, const Rolling &q, bool front) { Mf77::car(t, q, front); }
void TrainMf77::leaf(TrainKit &t, const Rolling &q, float d) { Mf77::leaf(t, q, d); }
void TrainMf77::lamps(MB &m, const Rolling &q, bool tail) { Mf77::lamps(m, q, tail); }
void TrainMf77::sign(MB &m, const Rolling &q, int line, int way) { Mf77::sign(m, q, line, way); }
void TrainMf77::strips(MB &m, const Rolling &q, vec4 map, int line) { Mf77::strips(m, q, map, line); }
void TrainMf77::live(MB &m, const Rolling &q, const MetroLine &l, int to, float since, float time) { Mf77::live(m, q, l, to, time); }
const std::vector<MetroNow::Seat> &MetroNow::seats77(bool cab, int look) {
  static const std::vector<std::vector<Seat>> all = [] {
    std::vector<std::vector<Seat>> o;
    for (int i = 0; i < 8; i++) o.push_back(Mf77::bench(i / 2, i & 1));
    return o;
  }();
  return all[std::min(look, 3) * 2 + cab];
}
