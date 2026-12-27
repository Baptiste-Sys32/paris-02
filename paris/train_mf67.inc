// The MF 67: the classic of the network, on lines 3, 3bis, 10 and 12. Included by gridlock.cpp right after trains.inc, whose tools it uses.
//
// Separate cars on steel wheels, no way through. The cars at the ends are longer than those between them and their doors stand differently, see Rolling::lead.
// All heights and places are those measured on photos, with the floor 1.01 m above the rail; UP lifts the body as a whole to the platforms of the game.

struct Mf67 : TrainArt::Paints {
  typedef TrainKit K;
  typedef K::Cut Cut;
  typedef K::Band Band;
  // Rolling::look. 3: line 3, refit of 2004. JADE: the two trains there that came from line 12, with a face of jade. BIS: line 3bis, refit of the nineties.
  // L10_JADE: some of the trains of line 10 have such a face too.
  enum Look { L3, L3_JADE, L3_BIS, L10, L12, L10_JADE };
  static constexpr float UP = .04f, F = 1.01f, WAIST = 1.88f, JADE = 2.92f, HEAD = 2.86f, EDGE = 3.21f;  // lift; floor, colour change, end of the jade, top of the doorways, end of the white
  static constexpr float N = 7.5725f, XD = 6.30f, XR = 6.62f, BAY = .72f;                               // the foremost point; where the roof begins to sink and the sides to draw in; from the middle of a bay to the backs
  int look;
  bool third, jadeFace;  // third: the refit of line 3, all others look much like line 12 inside
  Finish white = S(0xd2d2ce, M_PLAIN, .26f), jade = S(0x2a7470, M_PLAIN, .24f), black = S(0x43454b, M_PLAIN, .30f), strip = S(0x1f1c1a, M_PLAIN, .7f), roof = S(0x3a3531, M_PLAIN, .75f), alu = S(0xb9b9b4, M_METAL, .34f, 0, .7f), leaf_ = S(0xc4c4c0, M_METAL, .26f, 0, .80f),
         tube = S(0xb9bbba, M_METAL, .20f, 0, .9f), glow = S(0xfff4e0, M_GLOW, .5f, .20f), hollow = S(0x15161a, M_PLAIN, .8f), blue = S(0x263c6a, M_PLAIN, .40f);
  Finish face, rim, hood, pillar, lining, dado, floor, band, ceil, shell, panel;
  static bool green(int l) { return l == L3_JADE || l == L10_JADE; }
  explicit Mf67(int l) : look(l), third(l == L3), jadeFace(green(l)) {
    face = jadeFace ? jade : black;
    hood = jadeFace ? jade : white;
    rim = third ? S(0x17191a, M_PLAIN, .35f) : hood;
    pillar = third ? jade : white;
    lining = S(l == L3 ? 0xb3b2aa : l == L3_BIS ? 0xd6cfb6 : 0xd3d0c8, M_PLAIN, .22f);
    dado = S(l == L3 ? 0x9b9a92 : l == L3_BIS ? 0x45474c : 0xcdcac2, M_PLAIN, .30f);
    floor = S(l == L3 ? 0x36373b : l == L3_BIS ? 0x363b47 : 0x505253, M_RUBBER, .38f);
    band = S(l == L3 ? 0xe6dcb8 : 0xdedbd2, M_PLAIN, .18f, l == L3 ? .05f : 0);
    ceil = third ? S(0xa9a8a2, M_METAL, .22f, 0, .7f) : S(0xe2e0d8, M_PLAIN, .12f);
    shell = l == L3_BIS ? S(0x2c9285, M_PLAIN, .24f) : S(l == L3 ? 0xd2caba : 0xd0ccc2, M_PLAIN, .26f);
    panel = l == L3_BIS ? S(0x42444a, M_PLAIN, .30f) : shell;
  }

  // ---- where people sit ----
  // The bays lie at the wide windows. For each bay from the front to the rear: 4 is four seats face to face, 3 a bench of three along the wall, a blank nothing.
  // Left and right as one looks ahead. Change it here: what is drawn, what one bumps into and who sits where all follow. The order in the middle cars is a guess.
  static const char *plan(int look, bool cab, bool right) {
    static const char *three[2][2] = {{"434", "343"},   // line 3, a car in the middle: left, right
                                      {"434", "343"}};  // the first and the last car
    return look == L3 ? three[cab][right] : "444";
  }
  static float bay(int i, bool cab) { return (1 - i) * MF67.pitch + (cab ? MF67.shift : 0); }
  static std::vector<MetroNow::Seat> bench(int look, bool cab) {
    std::vector<MetroNow::Seat> o;
    for (int i = 0; i < 3; i++)
      for (int r = 0; r < 2; r++) {
        const float b = bay(i, cab), in = r ? .24f : -.24f, out = r ? 1.08f : -1.08f;
        const char c = plan(look, cab, r)[i];
        if (c == '4')
          for (int e : {1, -1}) o.push_back({std::min(b + e * .20f, b + e * BAY), std::max(b + e * .20f, b + e * BAY), std::min(in, out), std::max(in, out), e});
        if (c == '3') o.push_back({b - .75f, b + .75f, r ? .58f : -1.08f, r ? 1.08f : -.58f, 0});
      }
    return o;
  }

  // ---- what is printed for it ----
  struct Words {  // of one line
    vec4 code[2]{}, dest[2]{}, plate[2]{};  // each way: what the box behind the glass says, where it goes, the number of the train
    vec4 car{}, mark{};                     // the number of the car under the face; the line on a face of jade
    vec4 retro[2][2]{};                     // the plates of the two trains with that face on line 3, 129 and 130: far left and near the middle; on line 10 [way][0] on the right
  };
  inline static std::vector<Words> words;
  inline static vec4 cloth[3], wall, specks, grille, poster[2], horn, handle, hands, rules, series[4];
  static void like(int a, int b) { words.resize(std::max(words.size(), (size_t)a + 1)), words[a] = words[b]; }  // for tests, as TrainSigns::like
  static void paint(Atlas &A, const std::vector<TrainSigns::Line> &line) {
    words.assign(line.size(), Words());
    for (size_t l = 0; l < line.size(); l++) {
      const std::string n = line[l].name;
      const bool a = n == "3", b = n == "3bis", c = n == "10", d = n == "12";
      if (!a && !b && !c && !d) continue;
      Words &w = words[l];
      for (int e = 0; e < 2; e++) {
        static const int run[4][2] = {{19, 40}, {82, 83}, {26, 7}, {37, 12}}, unit[4][2] = {{16, 17}, {91, 23}, {37, 41}, {16, 58}};
        const int i = b ? 1 : c ? 2 : d ? 3 : 0;
        const unsigned ink = i < 2 ? 0xe8e8e2 : 0xffa21c;
        w.code[e] = A.add(120, 48, [&](Paint &p) {
          p.all(0x15171a);
          p.text(b ? "3" : n.c_str(), F_HELV, 42, i < 2 ? 22 : 30, 24, ink, 50);
          if (b) p.text("B", F_HELV, 22, 43, 32, ink);
          p.text(fmt("%02d", run[i][e]).c_str(), F_HELV, 42, 86, 24, ink, 56);
        });
        if (c)
          w.dest[e] = A.add(120, 48, [&](Paint &p) {  // two rows of white on blue
            p.all(0x1b3fae);
            std::string s = line[l].end[e], r;
            const size_t k = s.find(' ', s.size() / 3);
            if (k != std::string::npos) r = s.substr(k + 1), s = s.substr(0, k);
            p.text(s.c_str(), F_HELV, 19, 60, r.empty() ? 24 : 35, 0xf4f6fa, 110);
            if (!r.empty()) p.text(r.c_str(), F_HELV, 19, 60, 13, 0xf4f6fa, 110);
          });
        if (d)
          w.dest[e] = A.add(160, 26, [&](Paint &p) {  // small capitals of amber lamps
            p.all(0x0c0c0d);
            std::string s = line[l].end[e];
            for (char &q : s) q = (char)toupper(q);
            p.text(s.c_str(), F_HELV, 20, 80, 13, 0xffa21c, 150);
            for (int x = 0; x < 160; x += 3) p.fill(0x0c0c0d, x, 0, .8f, 26, .6f);
          });
        w.plate[e] = A.add(88, 48, [&](Paint &p) {
          const std::string s = i < 2 ? fmt("%03d", unit[i][e]) : fmt("%d %03d", i == 2 ? 2 : 3, unit[i][e]);
          if (i < 2) p.all(i ? 0x141618 : 0xe8e6de);
          p.text(s.c_str(), F_HELV, i < 2 ? 46 : 40, 44, 24, i ? 0xf0f0ec : 0x141618, 84);
        });
      }
      if (a)
        for (int e = 0; e < 2; e++)
          for (int j = 0; j < 2; j++)
            w.retro[e][j] = A.add(88, 48, [&](Paint &p) {
              const bool light = !e && !j;
              p.all(light ? 0xe8e6de : 0x141618);
              p.text(e ? "130" : "129", F_HELV, 46, 44, 24, light ? 0x141618 : 0xf0f0ec, 84);
            });
      if (c)
        for (int e = 0; e < 2; e++)
          w.retro[e][0] = A.add(88, 48, [&](Paint &p) {
            p.all(0x141618);
            p.text(e ? "212" : "092", F_HELV, 46, 44, 24, 0xd9b25e, 84);
          });
      if (a || c)
        w.mark = A.add(96, 96, [&](Paint &p) {
          p.disc(0xdcdcd6, 48, 48, 45);
          p.ring(0x1f7d72, 48, 48, 38, 9);
          p.text(n.c_str(), F_HELV, 44, 48, 48, 0x1f7d72, 50);
        });
      if (a || b) w.car = A.add(128, 28, [&](Paint &p) { p.text(a ? "M.10021" : "M.10209", F_HELV, 26, 64, 14, 0x23306a, 124); });
    }
    const char *no[] = {"S.9079", "M.10119", "N.11154", "B.12084"};
    for (int i = 0; i < 4; i++) series[i] = A.add(112, 24, [&](Paint &p) { p.text(no[i], F_HELV, 22, 56, 12, 0x23306a, 108); });
    auto mix_ = [](int x, int y, int s) { return (uint32_t)((x * 73856093) ^ (y * 19349663) ^ (s * 83492791)) * 2654435761u >> 16 & 1023; };
    cloth[1] = A.add(128, 256, [&](Paint &p) {  // blue, turning in dots to orange at the top of the back: seat and back in one piece
      const vec3 blue_ = rgb(0x294c87), grey_ = rgb(0x5a5f7c), rust_ = rgb(0x8b6b5d);
      for (int y = 0; y < 256; y++) {
        const float g = smooth(118, 176, (float)y), h = smooth(166, 214, (float)y);  // paler first, then rust
        const vec3 a = lerp(lerp(blue_, grey_, g * .7f), rust_, h);
        p.col(a);
        CGContextFillRect(p.g, CGRectMake(0, y, 128, 1));
        for (int x = y % 2; x < 128; x += 2) {  // the weave: every other thread a little brighter or darker, and in between threads of the colour that comes next
          const float m = mix_(x, y, 1) / 1023.f;
          p.col(m < g * (1 - g) * 2 ? lerp(blue_, rust_, m > .25f ? 1.f : .35f) * 1.05f : a * (m > .5f ? 1.22f : .84f));
          CGContextFillRect(p.g, CGRectMake(x, y, 1, 1));
        }
      }
    });
    cloth[0] = A.add(96, 96, [&](Paint &p) {  // dark blue with small bright dots
      p.all(0x212c50);
      for (int y = 0; y < 12; y++)
        for (int x = 0; x < 12; x++) p.fill(0x7f8db4, x * 8.f + (y & 1) * 4 + 1, y * 8.f + 2, 2, 2);
    });
    auto fur = [&](Paint &p, unsigned bg, std::vector<unsigned> c, int n, float big, float wide) {  // short crooked strokes all over
      p.all(bg);
      for (int i = 0; i < n; i++) {
        const float x = mix_(i, 1, 5) / 1023.f * p.w, y = mix_(i, 2, 6) / 1023.f * p.h, a = mix_(i, 3, 7) / 1023.f * TAU, r = big * (1 + mix_(i, 4, 8) / 1023.f);
        p.line(c[i % c.size()], x, y, x + cosf(a) * r, y + sinf(a) * r, wide);
        p.line(c[i % c.size()], x + cosf(a) * r, y + sinf(a) * r, x + cosf(a) * r + cosf(a + 1.2f) * r * .7f, y + sinf(a) * r + sinf(a + 1.2f) * r * .7f, wide);
      }
    };
    cloth[2] = A.add(128, 256, [&](Paint &p) { fur(p, 0x5e524b, {0x9c4767, 0x352c2b, 0x5b8a74, 0x3a302f, 0x8c4560, 0x352c2b}, 3000, 1.5f, .9f); });
    wall = A.add(448, 152, [&](Paint &p) { fur(p, 0x505256, {0x447067, 0x46484d, 0x5f555b, 0x42444a}, 5200, 1.4f, .8f); });
    specks = A.add(256, 192, [&](Paint &p) {  // the floor of line 3
      p.all(0x3a3c42);
      for (int i = 0; i < 2600; i++) {
        const float x = mix_(i, 1, 9) / 1023.f * 256, y = mix_(i, 2, 9) / 1023.f * 192, r = .7f + mix_(i, 3, 9) / 1023.f * .9f;
        p.fill(i % 3 ? 0x5d6068 : i % 2 ? 0x8d9097 : 0x232428, x, y, r, r);
      }
    });
    grille = A.add(160, 32, [&](Paint &p) {  // slots between thin bars
      p.all(0x0c0c0d);
      for (int i = 0; i < 4; i++) p.fill(0x3b3b39, 0, i * 8.f + 6, 160, 2);
      for (int i = 0; i < 5; i++) p.fill(0x4a4a47, i * 32.f, 0, 3, 32);
    });
    poster[0] = A.add(120, 160, [&](Paint &p) {
      p.all(0xf0ece0);
      p.fill(0x2a6fa8, 8, 40, 104, 74);
      p.disc(0xf2c04a, 82, 94, 12);
      p.poly(0x1f4c3c, {{8, 40}, {8, 66}, {40, 88}, {70, 58}, {112, 80}, {112, 40}});
      p.text("OUT FOR THE DAY", F_HELV, 14, 60, 138, 0x1b2a44, 104);
      p.text("walks from the last stop", F_HELV, 9, 60, 124, 0x3a4250, 104);
      p.text("Free map at every ticket office", F_HELV, 8, 60, 20, 0x3a4250, 106);
    });
    poster[1] = A.add(120, 160, [&](Paint &p) {
      p.all(0xc23a2a);
      p.disc(0xf4e6c8, 60, 74, 40);
      p.disc(0x2a1c18, 46, 84, 5), p.disc(0x2a1c18, 74, 84, 5);
      p.line(0x2a1c18, 42, 60, 60, 52, 4), p.line(0x2a1c18, 60, 52, 78, 60, 4);
      p.text("SPEAK UP", F_HELV, 22, 60, 140, 0xfdf3dc, 108);
      p.text("evening classes", F_HELV, 12, 60, 122, 0xfdf3dc, 104);
      p.text("in eleven languages", F_HELV, 10, 60, 16, 0xfdf3dc, 104);
    });
    horn = A.add(48, 48, [](Paint &p) {  // a loudspeaker behind rings
      p.disc(0x2a2a2a, 24, 24, 23);
      for (int r = 4; r < 22; r += 4) p.ring(0x9d9b92, 24, 24, (float)r, 1.5f);
    });
    handle = A.add(64, 112, [](Paint &p) {  // over the map beside a door
      p.all(0xf4f2ea);
      p.fill(0xefc31c, 0, 66, 64, 46);
      p.text("ALARM", F_HELV, 16, 32, 98, 0x141414, 56);
      p.text("Pull the handle", F_HELV, 8, 32, 84, 0x141414, 58);
      p.text("only in danger", F_HELV, 8, 32, 74, 0x141414, 58);
      p.fill(0x2b3a80, 0, 58, 64, 8);
      p.text("Fine for misuse", F_HELV, 7, 32, 48, 0x2a2a2a, 58);
      for (int i = 0; i < 4; i++) p.fill(0x8a8a86, 6, 36 - i * 8.f, 34 + (i * 19) % 18, 3);
    });
    hands = A.add(40, 64, [](Paint &p) {
      p.all(0xf2cb22);
      p.poly(0x17181a, {{20, 60}, {36, 34}, {4, 34}});
      p.fill(0xf2cb22, 18, 42, 4, 10), p.fill(0xf2cb22, 18, 37, 4, 3);
      p.text("Mind", F_HELV, 11, 20, 25, 0x17181a, 36);
      p.text("your hands", F_HELV, 8, 20, 13, 0x17181a, 37);
    });
    rules = A.add(256, 44, [](Paint &p) {
      p.all(0xf4f3ee);
      p.fill(0x2b3a80, 0, 36, 256, 8);
      p.text("Please give up your seat to those who need it", F_HELV, 10, 8, 27, 0x23306a, 240, -1);
      p.text("Folding seats stay up when the train is full", F_HELV, 10, 8, 15, 0x23306a, 240, -1);
      p.text("No smoking", F_HELV, 8, 8, 5, 0x8a2020, 100, -1);
    });
  }

  // ---- the body ----
  static float half(float y) { return TrainMf67::skin().at(y); }
  static void car(K &t, const Rolling &q, bool front) {
    const Mf67 p(q.look);
    const TrainSkin &k = TrainMf67::skin();
    const float E = q.tip(front), SE = E - .17f, D = q.dw, xr = front ? XR : SE, xi = front ? q.cab : SE;  // SE: there the sides end and a bevel leads in to the end wall
    const mat4 lift = mTrans({0, UP, 0});
    t.m.X = t.g.X = lift;
    const std::vector<float> bend = t.fine == K::FAR ? std::vector<float>{} : t.fine == K::MID ? std::vector<float>{2.40f} : std::vector<float>{1.40f, 2.40f, 2.66f};
    const std::vector<Band> bands{{0, p.white}, {WAIST, p.jade}, {JADE, p.white}, {EDGE, p.strip}};
    const Finish lead = S(0x56524b, M_PLAIN, .5f);
    for (float s : {-1.f, 1.f}) {
      const K::Surf out = [&, s](float x, float y) { return vec3{x, y, s * k.at(y)}; }, in = [&, s](float x, float y) { return TrainArt::inside(k, x, y, s); };
      for (int i = 0; i < 5; i++) {  // the walls between the doors
        const bool wide = i % 4, none = i == 4 && front;
        const float x0 = i ? q.door(i - 1, front) + D : -SE, x1 = i < 4 ? q.door(i, front) - D : xr, c = wide ? (x0 + x1) * .5f : i ? SE - .20f : .20f - SE;
        const Cut win = wide ? Cut{c - .74f, c + .74f, 1.96f, 2.82f, .08f} : Cut{c - .115f, c + .115f, 1.97f, 2.82f, .10f};
        const std::vector<Cut> hole = none ? std::vector<Cut>{} : std::vector<Cut>{win};
        if (t.big()) {
          t.ys = bend;
          t.round_ = wide ? 3 : 2;
          t.sheet(t.m, out, s, {x0, x1, .93f, HEAD}, bands, hole);
          t.ys.clear();
          if (t.fine != K::FAR) t.ys = {2.40f};
          t.sheet(t.m, in, s, {x0, none ? xi : x1, F, HEAD}, {{0, p.dado}, {1.91f, p.lining}}, hole, 0, -s);
          t.ys = bend;
          if (!none) TrainArt::frame(t, out, s, win, k.wall, p.rubber, p.look == L3_BIS ? p.lining : p.alu, p.pane);
          if (i) TrainArt::jamb(t, k, x0, .93f, HEAD, s, 1, p.rubber);
          if (i < 4) TrainArt::jamb(t, k, x1, .93f, HEAD, s, -1, p.rubber);
          if (wide && t.fine != K::FAR) {  // the bar under the pane that slides down, seen from both sides
            t.ys.clear();
            t.sheet(t.m, out, s, {c - .74f, c + .74f, 2.36f, 2.40f}, {{0, p.alu}}, {}, -.006f);
            t.sheet(t.m, out, s, {c - .74f, c + .74f, 2.355f, 2.405f}, {{0, p.alu}}, {}, -.045f, -s);
          }
          if (p.look == L3_BIS && wide && t.fine != K::FAR) {  // printed all over under the windows
            const vec3 a = in(c, F + .16f), b = in(c, 1.90f), n{0, 0, -s * .004f};
            K::pic(t.m, (a + b) * .5f + n, {-s * (x1 - x0) * .5f, 0, 0}, (b - a) * .5f, wall, .4f);
          }
        } else {
          if (none) continue;
          if (wide)
            for (float e : {-.47f, .47f}) {  // knobs near the top of the upper pane, to pull it down by
              t.spot(out, -s, c + e, 2.71f, .042f, .019f, p.steel, 8);
              t.spot(out, s, c + e, 2.71f, -.012f, .013f, p.dark, 6);
            }
          t.ys.clear();
          if (wide) {
            for (float e : {x0, x1}) {  // beside the doors: what to do in danger, the map below it
              const float x = e + (e == x0 ? .15f : -.15f), h = .095f;
              const vec3 a = in(x, 2.10f), b = in(x, 2.36f), u = in(x, 2.68f), n{0, 0, -s * .012f};
              K::pic(t.m, (b + u) * .5f + n, {-s * h, 0, 0}, (u - b) * .5f, handle, .35f);
              K::pic(t.m, (a + b) * .5f + n, {-s * h, 0, 0}, (b - a) * .5f, TrainSigns::map, .35f);
            }
            const vec3 a = TrainArt::atCove(CK_MF67, s, .22f, .012f), b = TrainArt::atCove(CK_MF67, s, .80f, .012f), d{c, -UP, 0};
            K::pic(t.m, (a + b) * .5f + d - vec3{s * .10f, 0, 0}, {-s * .40f, 0, 0}, (b - a) * .5f, rules, .3f);
            K::pic(t.m, (a + b) * .5f + d + vec3{s * .62f, 0, 0}, {-s * .075f, 0, 0}, (b - a) * .5f, horn, .3f);
          }
        }
      }
      for (int i = 0; i < 4; i++) {  // the doorways
        const float c = q.door(i, front);
        if (t.big()) {
          Dig::face(t.m, {c - D, F + .003f, s * 1.0f}, {c + D, F + .003f, s * 1.0f}, {c + D, F + .003f, s * k.at(F)}, {c - D, F + .003f, s * k.at(F)}, {0, 1, 0}, p.steel);
          Dig::face(t.m, {c - D, HEAD, s * k.at(HEAD)}, {c + D, HEAD, s * k.at(HEAD)}, {c + D, HEAD, s * (k.at(HEAD) - k.wall)}, {c - D, HEAD, s * (k.at(HEAD) - k.wall)}, {0, -1, 0}, p.dark);
          t.m.st = p.strip;  // the step
          t.m.bbox({c - D, .93f, s * 1.215f - .025f}, {c + D, 1.008f, s * 1.215f + .025f}, (s > 0 ? 16 : 32) | 1 | 2);
          if (t.fine != K::FAR) {
            t.ys = {1.40f, WAIST, 2.40f, 2.66f};
            t.round_ = 2;
            t.rim(t.m, out, s, {c - D, c + D, F, HEAD, .10f, 0, 0, .07f}, {{.012f, .003f}, {0, .003f}}, p.rubber);
            for (float e : {-1.f, 1.f}) {  // the hole is square: what is over its round corners belongs to the wall
              const float x = c + e * D, r = .10f, u = x - e * r * .293f, v = HEAD - r * .293f;
              for (int j = 0; j < (t.fine == K::BODY ? 2 : 1); j++) {
                const vec3 n{0, 0, j ? -s * .012f : 0.f};
                Dig::face(t.m, out(x, HEAD) + n, out(x, HEAD - r) + n, out(u, v) + n, out(x - e * r, HEAD) + n, {0, 0, j ? -s : s}, j ? p.rubber : p.jade);
              }
            }
          }
          if (t.fine == K::BODY)
            for (float w : {-1.f, 1.f}) {  // upright rails on both sides
              const float x = c + w * (D + .045f), z = half(2.2f) - k.wall;
              t.bar({{x, 1.70f, s * z}, {x, 1.76f, s * (z - .055f)}, {x, 2.62f, s * (z - .075f)}, {x, 2.68f, s * (z - .03f)}}, .014f, p.tube, 4);
            }
        } else {
          for (float w : {-.55f, .55f}) t.disc({c + w, HEAD - .001f, s * (k.at(HEAD) - k.wall * .5f)}, {0, -1, 0}, .02f, p.steel, 6);
        }
      }
      if (t.big()) {
        // over the doors: jade, white, and the dark strip where the roof begins
        t.ys.clear();
        if (front) {
          t.sheet(t.m, out, s, {-SE, XR, HEAD, JADE}, {{0, p.jade}});
          t.sheet(t.m, out, s, {-SE, XD, JADE, 3.31f}, bands);
        } else
          t.sheet(t.m, out, s, {-SE, SE, HEAD, 3.31f}, bands);
        t.run(-E + .02f, front ? XD : E - .02f, {{.95f, 3.31f}, {.55f, 3.34f}, {0, 3.35f}}, s, -1, {p.roof});
        if (t.fine != K::FAR) {
          const float a = (front ? XD - .75f : SE - .05f) - (p.third ? .45f : 0), b = -SE + (p.third ? .50f : .05f);
          if (p.third) {  // smooth covers, round at the edge
            t.run(b, a, {{1.105f, 3.215f}, {1.075f, 3.30f}, {.93f, 3.345f}}, s, -1, {S(0x1b1a1a, M_PLAIN, .45f)});
          } else {
            t.run(b, a, {{1.098f, 3.205f}, {.96f, 3.312f}}, s, -1, {S(0x1b1a1a, M_PLAIN, .6f)});  // behind them it is dark: through the gaps one saw the vault of the station
            for (float x = b; x < a - .2f; x += .32f)  // slanting blades
              Dig::face(t.m, {x, 3.215f, s * 1.115f}, {x + .22f, 3.215f, s * 1.115f}, {x + .28f, 3.325f, s * .985f}, {x + .06f, 3.325f, s * .985f}, {0, 1, s * 1.f}, S(0x0f0f10, M_PLAIN, .6f));
          }
          t.plate(out, s, {-SE, front ? XD : SE, 3.195f, 3.212f}, 0, .016f, p.white);  // a small edge against the rain
        }
        inner(t, p, s, -SE, xi);
      }
      const Finish lamp = S(0xd98a2a, M_PLAIN, .3f, .02f);
      if (t.tiny()) {  // by one of the last doors a lamp that says whether they are shut; the number of the car
        const float x = q.door(0, front);
        t.plate(out, s, {x - .07f, x + .07f, 3.02f, 3.08f, .02f}, 0, .022f, S(0x8e8d88, M_PLAIN, .4f));
        t.spot(out, s, x, 3.05f, .024f, .018f, lamp, 8);
        const float n = front ? 6.27f : SE - .33f;
        const vec4 no = front ? p.look == L3 ? series[1] : p.look != L12 && p.look != L3_BIS ? series[0] : series[1] : p.look == L3_BIS ? series[3] : series[2];
        K::pic(t.m, out(n, 1.09f) + vec3{0, 0, s * .004f}, {s * .215f, 0, 0}, {0, .046f, 0}, no, .4f);
        t.ys = {1.40f, WAIST, 2.40f, 2.66f, JADE};
        for (int j = 0; j < 3; j++) t.fill(out, s, {q.door(j, front) + D + .06f, q.door(j, front) + D + .066f, .95f, 3.19f}, .002f, lead);  // seams between the sheets
      }
      for (float w : {-1.f, 1.f})
        if (t.big() && (w < 0 || !front)) {  // the bevel in to the end wall, and a corner post below the waist
          const K::Surf bev = [&, s, w](float u, float y) { return vec3{w * (SE + .17f * u), y, s * lerp(k.at(y), std::min(.92f, k.at(y)), u)}; };
          t.ys.clear();
          t.sheet(t.m, bev, s * w, {0, 1, .93f, 3.31f}, bands);
        }
    }
    for (float w : {-1.f, 1.f})
      if (w < 0 || !front) end(t, p, w, E, SE);
    seats(t, p, q, front);
    if (t.big()) {
      if (p.third && t.fine == K::BODY) {  // with bright specks
        const int n = 9;
        const float l = (xi + SE) / n;
        for (int i = 0; i < n; i++)
          for (float s : {-1.f, 1.f}) K::pic(t.m, {-SE + l * (i + .5f), F, s * .55f}, {(i & 1 ? 1 : -1) * l * .5f, 0, 0}, {0, 0, (i & 1 ? -1 : 1) * .55f}, specks, .7f);
      } else
        Dig::face(t.m, {-SE, F, -1.10f}, {xi, F, -1.10f}, {xi, F, 1.10f}, {-SE, F, 1.10f}, {0, 1, 0}, p.floor);
      t.m.st = S(0x1b1a19, M_PLAIN, .8f);
      t.m.bbox({-SE, .83f, -1.14f}, {front ? 7.12f : SE, .935f, 1.14f}, 8);
      t.m.bbox({-SE + .25f, .62f, -.95f}, {front ? 6.9f : SE - .25f, .835f, .95f}, 8);
    }
    t.m.X = t.g.X = mat4();
    below(t, q, front);
    t.m.X = t.g.X = lift;
    if (front) head(t, q, p);
    t.m.X = t.g.X = mat4();
  }
  // The band with the maps, the lamps and the ceiling on one side of the car.
  static void inner(K &t, const Mf67 &p, float s, float x0, float x1) {
    const bool old = p.look <= L3_JADE;  // there the dark strip lies inside of the lamps, on the other lines outside
    std::vector<vec2> b = TrainMf67::band();
    for (auto &v : b) v.y -= UP;
    const Finish edge = S(0x2b2a29, M_PLAIN, .5f);
    if (t.fine == K::FAR) {
      t.run(x0, x1, {b[0], b[1], {.66f, 3.15f}, {.44f, 3.15f}, {0, 3.24f}}, s, 1, {p.band, p.ceil, p.glow, p.ceil});
      return;
    }
    if (old)
      t.run(x0, x1, {b[0], b[1], {.93f, 3.130f}, {.67f, 3.185f}, {.66f, 3.160f}, {.47f, 3.170f}, {.45f, 3.105f}, {.30f, 3.125f}, {.295f, 3.215f}, {.15f, 3.245f}, {0, 3.255f}}, s, 1, {p.band, p.alu, p.ceil, edge, edge, edge, edge, edge, p.ceil, p.ceil});
    else
      t.run(x0, x1, {b[0], b[1], {.92f, 3.125f}, {.66f, 3.175f}, {.655f, 3.13f}, {.45f, 3.145f}, {.44f, 3.195f}, {.22f, 3.240f}, {0, 3.255f}}, s, 1, {p.band, p.lining, edge, edge, edge, p.ceil, p.ceil, p.ceil});
    // the lamps: a row of ribbed covers, a holder between two of them
    const int n = std::max(1, (int)roundf((x1 - x0) / 1.24f));
    const float l = (x1 - x0) / n, g = p.third ? .012f : .035f, a0 = old ? .655f : .65f, a1 = old ? .475f : .455f, y0 = old ? 3.158f : 3.128f, y1 = old ? 3.168f : 3.142f;
    for (int i = 0; i < n; i++) {
      const float a = x0 + i * l + g, b_ = x0 + (i + 1) * l - g, m = (a0 + a1) * .5f;
      Dig::face(t.m, {a, y0 - .004f, s * a0}, {b_, y0 - .004f, s * a0}, {b_, y0 - .030f, s * (m + .035f)}, {a, y0 - .030f, s * (m + .035f)}, {0, -1, s * .4f}, p.glow);
      if (t.fine == K::BODY) Dig::face(t.m, {a, y0 - .030f, s * (m + .035f)}, {b_, y0 - .030f, s * (m + .035f)}, {b_, y1 - .034f, s * (m - .035f)}, {a, y1 - .034f, s * (m - .035f)}, {0, -1, 0}, p.glow);
      const float m1 = t.fine == K::BODY ? m - .035f : m + .035f;
      Dig::face(t.m, {a, y1 - .034f, s * m1}, {b_, y1 - .034f, s * m1}, {b_, y1 - .004f, s * a1}, {a, y1 - .004f, s * a1}, {0, -1, -s * .4f}, p.glow);
      // the slotted strip, printed
      const float z0 = old ? .445f : .915f, z1 = old ? .305f : .665f, h0 = old ? 3.102f : 3.122f, h1 = old ? 3.121f : 3.171f;
      const vec3 mid{(a + b_) * .5f, (h0 + h1) * .5f, s * (z0 + z1) * .5f};
      if (!p.third) K::pic(t.m, mid, {-s * l * .5f, 0, 0}, {0, (h1 - h0) * .5f, s * (z1 - z0) * .5f}, grille, .5f);
    }
  }
  // The end wall at w: a door nobody but the staff uses, the posts at the corners, cables to the next car.
  static void end(K &t, const Mf67 &p, float w, float E, float SE) {
    const TrainSkin &k = TrainMf67::skin();
    const K::Surf out = [&, w](float u, float y) { return vec3{w * E, y, u}; }, in = [&, w](float u, float y) { return vec3{w * SE, y, u * (k.at(y) - k.wall)}; };
    const Cut pane{-.15f, .15f, 2.02f, 2.76f, .05f}, hole{-.147f / 1.09f, .147f / 1.09f, 2.023f, 2.757f, .05f}, niche{-.72f, .72f, 1.15f, 1.84f};
    if (t.big()) {
      t.ys.clear();
      std::vector<Cut> c{pane};
      if (t.fine == K::BODY) c.push_back(niche);
      t.sheet(t.m, out, -w, {-.92f, .92f, .93f, 3.31f}, {{0, p.white}, {WAIST, p.jade}, {JADE, p.white}, {EDGE, p.strip}}, c);
      Dig::face(t.m, {w * E, 3.31f, -.92f}, {w * E, 3.31f, .92f}, {w * E, 3.345f, .55f}, {w * E, 3.345f, -.55f}, {w, 0, 0}, p.strip);
      t.sheet(t.m, in, w, {-1.03f, 1.03f, F, 3.25f}, {{0, p.dado}, {1.91f, p.lining}}, {hole});  // reaches into the side walls
      t.glass(out, -w, pane, -.03f, p.pane);
      if (t.fine == K::BODY) {
        const float b = w * (E - .09f);
        Dig::face(t.m, {b, 1.15f, -.72f}, {b, 1.15f, .72f}, {b, 1.84f, .72f}, {b, 1.84f, -.72f}, {w, 0, 0}, S(0x8d8a82, M_PLAIN, .5f));
        t.rim(t.m, out, -w, niche, {{0, 0}, {0, -.09f}}, p.white);
        t.rim(t.m, out, -w, {-.30f, .30f, 1.86f, 2.90f}, {{.012f, .002f}, {0, .002f}}, p.rubber);
        t.rim(t.m, out, -w, pane, {{.03f, .004f}, {0, .004f}, {0, -.17f}}, p.rubber);
        t.rim(t.m, in, w, {-.28f, .28f, F + .04f, 2.84f}, {{.010f, .003f}, {0, .003f}}, p.rubber);
      }
      if (t.fine != K::FAR) {
        t.m.st = S(0x2a2c2d, M_PLAIN, .6f);  // the bar that couples the cars: each has its half
        t.m.bbox({std::min(w * (E - .5f), w * (E + .245f)), .50f, -.09f}, {std::max(w * (E - .5f), w * (E + .245f)), .64f, .09f}, 1 | 2);
      }
      return;
    }
    for (float s : {-1.f, 1.f}) {
      for (float z : {.42f, .58f, .66f}) t.bar({{w * (E - .02f), z < .5f ? .92f : 1.0f, s * z}, {w * (E + .08f), z < .5f ? .66f : .72f, s * z}, {w * (E + .245f), z < .5f ? .55f : .62f, s * z}}, z < .5f ? .028f : .018f, p.rubber, 5);
      const vec3 c = in(s * .66f, 2.28f) - vec3{w * .012f, 0, 0};
      const Cut frame{s * .66f - .215f, s * .66f + .215f, 2.28f - .315f, 2.28f + .315f};
      t.round_ = 1;
      t.rim(t.m, in, w, frame, {{.018f, 0}, {.012f, .010f}, {0, .010f}}, p.alu);
      K::pic(t.m, c, {0, 0, w * .23f}, {0, .315f, 0}, poster[s * w > 0], .3f);
      t.round_ = 3;
      t.plate(in, w, {s * .55f - .16f, s * .55f + .16f, F + .06f, F + .30f}, 0, .05f, s > 0 ? S(0xa3281f, M_PLAIN, .35f) : p.lining);  // where the extinguisher is
    }
    t.bar({in(.23f, 1.92f) - vec3{w * .01f, 0, 0}, in(.23f, 1.92f) - vec3{w * .04f, 0, 0}, in(.15f, 1.92f) - vec3{w * .04f, 0, 0}}, .009f, p.steel, 5);
  }
  // Under the floor: heavy frames that hide the wheels, boxes between them. Measured from the rail, not lifted.
  static void below(K &t, const Rolling &q, bool front) {
    const Finish cast = S(0x272524, M_PLAIN, .75f), box = S(0x32302e, M_PLAIN, .7f), rust = S(0x39342f, M_PLAIN, .8f), tread = S(0x6a655e, M_METAL, .4f, 0, .7f);
    const float mid = front ? -.38f : 0;
    for (float c : {mid - 5.f, mid + 5.f}) {
      if (t.big()) {
        t.m.st = cast;
        t.m.bbox({c - .40f, .26f, -.72f}, {c + .40f, .66f, .72f}, 8);
        for (float s : {-1.f, 1.f}) {
          for (float x : {-1.f, 1.f}) TrainArt::wheel(t, {c + x, .43f, s * .79f}, .43f, .13f, s, tread, cast, rust);
          t.m.st = cast;
          if (t.fine == K::FAR) {
            t.m.bbox({c - 1.55f, .36f, s * 1.0f - .07f}, {c + 1.55f, .60f, s * 1.0f + .07f}, s > 0 ? 16 : 32);
            continue;
          }
          const vec3 a{0, 0, s * 1.06f};  // the long beam: high in the middle, low over the axles
          const vec2 up[] = {{-1.72f, .50f}, {-1.30f, .58f}, {-.62f, .58f}, {-.42f, .70f}, {.42f, .70f}, {.62f, .58f}, {1.30f, .58f}, {1.72f, .50f}}, lo[] = {{-1.72f, .40f}, {-1.30f, .40f}, {-.62f, .30f}, {-.42f, .26f}, {.42f, .26f}, {.62f, .30f}, {1.30f, .40f}, {1.72f, .40f}};
          for (int i = 0; i < 7; i++) {
            const vec3 u0{c + up[i].x, up[i].y, 0}, u1{c + up[i + 1].x, up[i + 1].y, 0}, l0{c + lo[i].x, lo[i].y, 0}, l1{c + lo[i + 1].x, lo[i + 1].y, 0}, d{0, 0, -s * .14f};
            Dig::face(t.m, l0 + a, l1 + a, u1 + a, u0 + a, {0, 0, s}, cast);
            Dig::face(t.m, u0 + a, u1 + a, u1 + a + d, u0 + a + d, {0, 1, 0}, rust);
          }
          for (float x : {-1.f, 1.f}) {
            t.m.st = box;
            t.m.bbox({c + x - .17f, .27f, s * 1.10f - .07f}, {c + x + .17f, .57f, s * 1.10f + .07f}, s > 0 ? 16 : 32);
            if (t.fine == K::BODY) t.disc({c + x, .43f, s * 1.172f}, {0, 0, s}, .10f, rust, 10);
          }
          if (t.fine == K::BODY)
            for (float x : {-.21f, .21f}) {  // springs
              t.m.st = rust;
              t.m.cyl({c + x, .32f, s * 1.115f}, {c + x, .62f, s * 1.115f}, .085f, .085f, 8, false);
            }
        }
      } else {
        for (float s : {-1.f, 1.f}) {
          for (float x : {-.21f, .21f})
            for (int j = 0; j < 3; j++) {
              t.m.st = cast;
              t.m.cyl({c + x, .35f + j * .09f, s * 1.115f}, {c + x, .39f + j * .09f, s * 1.115f}, .100f, .100f, 6, false);
            }
          t.bar({{c - .62f, .655f, s * 1.08f}, {c + .62f, .655f, s * 1.08f}, {c + .74f, .60f, s * 1.10f}}, .014f, cast, 4);  // pipes and brakes
          t.bar({{c - 1.55f, .62f, s * .98f}, {c - 1.46f, .30f, s * 1.02f}, {c - 1.30f, .24f, s * 1.02f}}, .020f, cast, 4);
          for (float e : {-1.f, 1.f}) {
            t.m.st = box;
            t.m.cyl({c + e * .52f, .47f, s * 1.10f}, {c + e * .78f, .47f, s * 1.10f}, .075f, .075f, 7, false);
            t.disc({c + e * .52f, .47f, s * 1.10f}, {-e, 0, 0}, .075f, rust, 7);
            t.m.bbox({c + e * 1.42f - .05f, .30f, s * .93f - .10f}, {c + e * 1.42f + .05f, .62f, s * .93f + .10f});
          }
        }
      }
    }
    for (float x : {mid - 2.1f, mid - .1f, mid + 1.9f}) {
      if (t.big()) {
        t.m.st = box;
        t.m.bbox({x - .88f, .32f, -1.02f}, {x + .88f, .80f, 1.02f}, 8);
      } else
        for (float s : {-1.f, 1.f})
          for (int j = 0; j < 3; j++) {  // lids
            t.m.st = S(0x3d3a36, M_PLAIN, .6f);
            t.m.bbox({x - .84f + j * .57f, .37f, s * 1.025f - .006f}, {x - .30f + j * .57f, .75f, s * 1.025f + .006f}, 4 | 8 | (s > 0 ? 16 : 32));
          }
    }
  }

  // ---- inside ----
  // A bench as MetroNow::Seat has it. Front and back of the shell are sections {ahead, up} from the floor under the back.
  static void bench_(K &t, const Mf67 &p, const MetroNow::Seat &q) {
    const bool wall_ = q.back == 0, bis = p.look == L3_BIS;
    const float w = wall_ ? sgn(q.z0 + q.z1) : 0;
    const vec3 A = wall_ ? vec3{0, 0, -w} : vec3{-(float)q.back, 0, 0}, L = wall_ ? vec3{1, 0, 0} : vec3{0, 0, 1};
    const float a = wall_ ? q.x0 : q.z0, b = wall_ ? q.x1 : q.z1, D = wall_ ? q.z1 - q.z0 : q.x1 - q.x0, W = (b - a) * .5f;
    const vec3 mid = wall_ ? vec3{(a + b) * .5f, F, w > 0 ? q.z1 : q.z0} : vec3{q.back > 0 ? q.x1 : q.x0, F, (a + b) * .5f};
    const float s = mid.z < 0 ? 1.f : -1.f;  // to the aisle
    if (t.fine == K::FAR) {
      const vec4 *uv = nullptr;
      t.bend(mid, A, L, W, {{D, .42f}, {.08f, .42f}}, 1, bis ? p.shell : p.blue, uv);
      t.bend(mid, A, L, W, {{.08f, .42f}, {.03f, .92f}}, 1, p.look == L3 ? p.blue : bis ? S(0x5a4b44, M_PLAIN, .8f) : S(0x5a4660, M_PLAIN, .8f));
      if (!wall_) t.bend(mid, A, L, W, {{0, .30f}, {0, .92f}}, -1, p.panel);
      return;
    }
    if (t.tiny()) return;
    const bool fine = t.fine == K::BODY;
    const int n = wall_ ? 3 : 2;
    const float ww = 2 * W / n;
    std::vector<vec2> in{{D, .355f}, {D - .005f, .405f}, {D - .05f, .420f}, {.17f, .405f}, {.095f, .47f}, {.060f, .72f}, {.030f, .925f}}, rear{{D, .355f}, {D, .355f}, {D - .05f, .355f}, {.17f, .335f}, {.03f, .335f}, {0, .72f}, {0, .925f}};
    if (!fine) in = {{D, .355f}, {D - .01f, .415f}, {.13f, .405f}, {.030f, .925f}}, rear = {{D, .355f}, {D, .355f}, {.03f, .335f}, {0, .925f}};
    const size_t low = fine ? 3 : 2;  // there the back begins
    if (bis) {  // the backs are two shells before a dark panel
      t.bend(mid, A, L, W, std::vector<vec2>(in.begin(), in.begin() + low + 1), 1, p.shell);
      t.bend(mid, A, L, W, std::vector<vec2>(in.begin() + low, in.end()), 1, p.panel);
      t.bend(mid, A, L, W, {in.back(), rear.back()}, 1, p.panel);
    } else {
      t.bend(mid, A, L, W, in, 1, p.shell);
      t.bend(mid, A, L, W, {in.back(), rear.back()}, 1, p.shell);
    }
    if (!wall_) t.bend(mid, A, L, W, {{-.004f, .25f}, {-.004f, .925f}}, -1, p.panel);  // the panel behind the backs
    if (!wall_ && bis && fine) K::pic(t.m, mid - A * .006f + vec3{0, .67f, 0}, cross(vec3{0, 1, 0}, -A) * (W - .02f), {0, .24f, 0}, {wall.x, wall.y, lerp(wall.x, wall.z, .4f), wall.w}, .4f);
    for (float e : {-1.f, 1.f})
      if (wall_ || e == s) t.cheek(mid + L * (e * W), A, L * e, in, rear, p.shell);
    const Finish cloth_ = S(0xffffff, M_SIGN, .8f);
    for (int i = 0; i < n; i++) {
      const vec3 o = mid + L * (-W + ww * (i + .5f));
      const float h = ww * .5f - (bis ? .034f : .018f), g = bis ? .016f : .010f;
      if (bis) {
        std::vector<vec2> b(in.begin() + low, in.end());
        for (auto &v : b) v.x += .009f;
        t.bend(o, A, L, ww * .5f, b, 1, p.shell, nullptr, fine ? std::vector<float>{0, .006f, .026f, .034f} : std::vector<float>{0, .034f});
      }
      std::vector<vec2> c{{D - .035f, .418f + g}, {D * .55f, .410f + g}, {.165f + g * .3f, .408f + g}, {.095f + g, .475f}, {.060f + g, .72f}, {.034f + g, .895f}};
      std::vector<float> nar{.016f, .004f, 0, .006f, .026f, .036f};
      if (!fine) c = {{D - .035f, .424f + g}, {.15f, .412f + g}, {.040f + g, .895f}}, nar = {.010f, 0, .034f};
      if (!bis) nar.clear();
      if (p.look == L3) {  // seat and back are two cushions
        const size_t m = fine ? 2 : 1;
        t.bend(o, A, L, h, std::vector<vec2>(c.begin(), c.begin() + m + 1), 1, cloth_, &cloth[0]);
        t.bend(o, A, L, h, std::vector<vec2>(c.begin() + m, c.end()), 1, cloth_, &cloth[0]);
      } else
        t.bend(o, A, L, h, c, 1, cloth_, &cloth[bis ? 2 : 1], nar);
    }
    const Finish iron = bis ? S(0x7a7670, M_METAL, .4f, 0, .6f) : S(0x1f2022, M_PLAIN, .4f);
    if (wall_) {
      for (int e : {-1, 0, 1}) {  // arm rests between the places
        const vec3 o = mid + L * (e < 0 ? -W + .01f : e ? W - .01f : -W + ww);
        t.bar({o + A * .05f + vec3{0, .66f, 0}, o + A * .26f + vec3{0, .645f, 0}, o + A * (D - .08f) + vec3{0, .55f, 0}, o + A * (D - .01f) + vec3{0, .41f, 0}}, .017f, S(0xa8a8a4, M_PLAIN, .25f), 5);
      }
      for (float e : {-1.f, 1.f}) {  // feet of grey tube, back to the wall along the floor
        const vec3 u = mid + L * (e * W * .62f);
        t.bar({u + A * (D * .84f) + vec3{0, .36f, 0}, u + A * (D * .84f) + vec3{0, .07f, 0}, u + A * (D * .74f) + vec3{0, .02f, 0}, u + A * .04f + vec3{0, .02f, 0}}, .019f, S(0x9a9c9c, M_PLAIN, .32f), 5);
      }
      return;
    }
    // the rail over the back, from the wall to the aisle, and the leg by the aisle
    const vec3 o = mid + A * .012f, wl = L * (-s * (W - .05f)), ai = L * (s * (W - .035f));
    const vec3 y0{0, .90f, 0}, y1{0, 1.075f, 0}, y2{0, 1.035f, 0};
    if (p.look == L3)
      t.bar({o + wl + vec3{0, .99f, 0}, o + wl * .3f + vec3{0, 1.06f, 0}, o + ai * .5f + vec3{0, 1.05f, 0}, o + ai + vec3{0, .90f, 0}}, .015f, p.tube, 5);
    else if (bis)  // with a hump by the aisle
      t.bar({o + wl + y0, o + wl + y2, o + ai * .25f + y1, o + ai * .72f + vec3{0, 1.19f, 0}, o + ai + vec3{0, 1.13f, 0}, o + ai + y0}, .015f, p.tube, 5);
    else
      t.bar({o + wl + y0, o + wl + y2, o + wl * .88f + y1, o + ai * .86f + y1, o + ai + y2, o + ai + y0}, .016f, p.tube, fine ? 6 : 4);
    if (bis)
      t.bar({mid + ai * .96f + A * .06f + vec3{0, .34f, 0}, mid + ai * .96f + A * .14f + vec3{0, .02f, 0}, mid + ai * .96f + A * .38f + vec3{0, .02f, 0}, mid + ai * .96f + A * .46f + vec3{0, .36f, 0}}, .017f, iron, 5);
    else
      t.bar({mid + ai * .96f + A * (D * .72f) + vec3{0, .36f, 0}, mid + ai * .96f + A * (D * .42f)}, .018f, iron, 4);
  }
  static void seats(K &t, const Mf67 &p, const Rolling &q, bool front) {
    const auto all = bench(p.look, front);
    for (auto &c : all) {
      bench_(t, p, c);
      if (!c.back || !t.big()) continue;
      const float s = c.z0 + c.z1 < 0 ? -1.f : 1.f, x = c.back > 0 ? c.x1 : c.x0, to = (float)c.back;
      if (p.look != L3_BIS && t.fine != K::FAR)
        for (float z : {.45f, .87f}) {  // seats that fold down, on the other side of the panel, shut
          t.m.st = p.blue;
          t.m.bbox({std::min(x + to * .006f, x + to * .055f), F + .36f, s * z - .185f}, {std::max(x + to * .006f, x + to * .055f), F + .76f, s * z + .185f}, to > 0 ? 1 : 2);
        }
      if (p.third) {  // a bent tube from the corner of the bench to the ceiling
        const float z = s * .275f;
        if (t.fine == K::FAR) t.bar({{x, F + .9f, z}, {x + to * .1f, 3.12f, z}}, .018f, p.tube);
        else t.bar({{x - to * .02f, F + .86f, z}, {x - to * .02f, 2.32f, z}, {x - to * .002f, 2.46f, z + s * .004f}, {x + to * .05f, 2.62f, z + s * .02f}, {x + to * .11f, 2.78f, z + s * .05f}, {x + to * .13f, 2.90f, z + s * .07f}, {x + to * .13f, 3.12f, z + s * .09f}}, .017f, p.tube);
      }
    }
    for (int i = 0; i < 4 && t.big(); i++) {
      const float c = q.door(i, front);
      if (p.third) {  // one pole that splits into three over the hand of a man, under a round cap
        t.bar({{c, F, 0}, {c, t.fine == K::FAR ? 3.24f : F + .92f, 0}}, .020f, p.tube, 8);
        if (t.fine == K::FAR) continue;
        for (int j = 0; j < 3; j++) {
          const vec3 r = yawDir(j * TAU / 3 + .5f) * .095f, at{c, 0, 0};
          t.bar({at + vec3{0, F + .90f, 0}, at + r * .75f + vec3{0, F + .955f, 0}, at + r + vec3{0, F + 1.05f, 0}, at + r + vec3{0, 2.86f, 0}}, .015f, p.tube, 5);
          t.bar({at + r * .6f + vec3{0, 2.91f, 0}, at + r * 1.1f + vec3{0, 3.04f, 0}, at + r * 2.3f + vec3{0, 3.13f, 0}, at + r * 3.6f + vec3{0, 3.15f, 0}}, .013f, p.tube, 4);
        }
        t.m.st = p.tube;
        t.m.cyl({c, 2.85f, 0}, {c, 2.92f, 0}, .135f, .125f, 12);
        t.m.cyl({c, F, 0}, {c, F + .05f, 0}, .042f, .030f, 8, false);
        continue;
      }
      for (float z : {-.38f, .38f}) {
        const float top = p.look == L3_JADE ? 3.115f : 3.20f;
        t.bar({{c, F, z}, {c, top, z}}, .020f, p.tube, 8);
        if (t.fine == K::FAR) continue;
        t.m.st = p.look == L3_JADE ? p.tube : S(0xe4e2da, M_PLAIN, .2f);
        t.m.cyl({c, top - .09f, z}, {c, top + .01f, z}, .024f, .050f, 8, false);
        t.m.st = p.rubber;
        t.m.cyl({c, F, z}, {c, F + .045f, z}, .034f, .026f, 8, false);
      }
    }
    // by the end walls two more on either side of the door, shut
    if (t.fine == K::BODY && p.look != L3_BIS)
      for (float w : {-1.f, 1.f})
        for (float z : {-.89f, -.50f, .50f, .89f}) {
          if (w > 0 && front) continue;
          const float x = w * (q.tip(front) - .17f);
          t.m.st = p.blue;
          t.m.bbox({std::min(x - w * .055f, x), F + .36f, z - .175f}, {std::max(x - w * .055f, x), F + .76f, z + .175f}, w > 0 ? 2 : 1);
        }
  }

  // ---- the face ----
  // Places on it: u to the right of the middle, v up; it bows forward, and its glass and hood are higher in the middle. set: how far behind the foremost point.
  static float arch(float u, float v) { return .11f * (1 - sqr(std::min(1.f, u / .97f))) * sat((v - 2.11f) / .94f); }
  static float sqr(float v) { return v * v; }
  static vec3 at(float u, float v, float set) { return {N - set, v + arch(u, v), u}; }
  static float rimSet(float u) { return .02f + .215f * sqr(u / .97f); }
  static vec3 onRim(float u, float v) { return at(u, v, rimSet(u)); }                                                                        // the frame round apron and glass, with the hood
  static vec3 onApron(float u, float v) { const float s = sat((v - 1.53f) / .57f); return at(u, v, .04f + .02f * s + (.18f + .02f * s) * sqr(u / .93f)); }
  static vec3 onGlass(float u, float v) { const float s = sat((v - 2.11f) / .94f); return at(u, v, lerp(.11f, .20f, s) + lerp(.22f, .07f, s) * sqr(u / .9f)); }  // deep in the frame, its middle leans back
  static vec3 onBump(float u, float v) { return at(u, v, .20f * sqr(u / .97f)); }
  static vec3 onSkirt(float u, float v) { return at(u, v, .15f + .20f * sqr(u / 1.03f)); }
  static vec3 onBuffer(float u, float v) { return at(u, v, -.07f + .17f * sqr(u / .57f)); }
  static Cut mouth(float v0 = 1.53f) { return {-.90f, .90f, v0, 3.05f, .06f, 0, 0, 0}; }
  // The sides of the cab, drawn in from the rear edge of its door to the face. x: along the car.
  static vec2 corner(float y) {  // where they end: {along the car, half width}
    return y > 1.53f ? vec2{7.30f, .985f} : y > 1.28f ? vec2{7.2525f, 1.01f} : vec2{lerp(7.2225f, 7.240f, (y - .93f) / .35f), lerp(1.03f, 1.015f, (y - .93f) / .35f)};
  }
  static vec3 cheek(float x, float y, float s) {
    const vec2 c = corner(y);
    return {x, y, s * lerp(half(y), c.y, sat((x - XR) / (c.x - XR)))};
  }
  // The dome: from the section of the roof at XD, t = 0, to the hood, t = 1. v: 0 where the jade ends .. 1 in the middle of the roof.
  static vec3 dome(float t, float v, float s) {
    static const vec2 back[] = {{1.16f, 2.92f}, {1.135f, 3.05f}, {1.10f, 3.21f}, {1.03f, 3.26f}, {.95f, 3.31f}, {.55f, 3.34f}, {.28f, 3.345f}, {0, 3.35f}},
                      fore[] = {{.985f, 2.92f}, {.985f, 2.985f}, {.964f, 3.058f}, {.908f, 3.114f}, {.830f, 3.164f}, {.55f, 3.210f}, {.28f, 3.236f}, {0, 3.245f}};
    const float f = clampf(v, 0, 1) * 7;
    const int i = std::min(6, (int)f);
    const vec2 b = back[i] + (back[i + 1] - back[i]) * (f - i), g = fore[i] + (fore[i + 1] - fore[i]) * (f - i);
    const float xf = N - .03f - rimSet(g.x), x = t < .3f ? lerp(XD, XR, t / .3f) : lerp(XR, xf, (t - .3f) / .7f), h = powf(sat((x - XD) / (xf - XD)), 1.6f);
    return {x, lerp(b.y, g.y, h), s * lerp(b.x, g.x, sat((x - XR) / (xf - XR)))};
  }
  // What joins the way round c on one surface to the same way on another. in: seen from the middle of c, or from outside.
  static void collar(K &t, const K::Surf &a, const K::Surf &b, const Cut &c, float grow, bool in, Finish f, float from = -9) {
    const auto p = t.around(c, 0), q = t.around(c, grow);
    const vec3 mid = a((c.x0 + c.x1) * .5f, (c.y0 + c.y1) * .5f);
    for (size_t i = 0; i + 1 < p.size(); i++) {
      if ((p[i].y + p[i + 1].y) * .5f < from) continue;
      const vec3 u = a(p[i].x, p[i].y), v = a(p[i + 1].x, p[i + 1].y);
      vec3 to = mid - (u + v) * .5f;
      to.x = 0;
      Dig::face(t.m, u, v, b(q[i + 1].x, q[i + 1].y), b(q[i].x, q[i].y), in ? to : -to, f);
    }
  }
  // A strip from one row of places to another, for ledges: over u from -w to w.
  static void ledge(K &t, const std::function<vec3(float)> &a, const std::function<vec3(float)> &b, float w, vec3 to, Finish f) {
    const int n = t.fine == K::FAR ? 2 : t.fine == K::MID ? 4 : 8;
    for (int i = 0; i < n; i++) {
      const float u = lerp(-w, w, (float)i / n), v = lerp(-w, w, (i + 1.f) / n);
      Dig::face(t.m, a(u), a(v), b(v), b(u), to, f);
    }
  }
  static void head(K &t, const Rolling &q, const Mf67 &p) {
    const std::vector<float> bow = t.fine == K::FAR ? std::vector<float>{-.45f, 0, .45f} : t.fine == K::MID ? std::vector<float>{-.7f, -.4f, 0, .4f, .7f} : std::vector<float>{-.80f, -.6f, -.4f, -.2f, 0, .2f, .4f, .6f, .80f};
    const Cut all{-.97f, .97f, 1.53f, 3.12f, .14f, 0, 0, 0}, hole = mouth(), clear = mouth(2.11f);
    const Finish deep = S(0x101113, M_PLAIN, .6f);
    t.round_ = 3;
    if (t.big()) {
      // the sides of the cab, the door in them lies back a little
      const Cut door{6.63f, 7.12f, F, HEAD, .02f}, pane{6.71f, 7.03f, 2.00f, 2.77f, .05f};
      for (float s : {-1.f, 1.f}) {
        const K::Surf o = [s](float x, float y) { return cheek(x, y, s); }, back = [&, s](float x, float y) { return cheek(x, y, s) - K::normal(o, x, y, s) * .06f; };
        t.ub.clear();
        t.ys = t.fine == K::BODY ? std::vector<float>{2.40f} : std::vector<float>{};
        const bool flat = t.fine == K::FAR;
        const std::vector<Cut> way = flat ? std::vector<Cut>{pane} : std::vector<Cut>{door};
        const std::vector<Band> b{{0, p.white}, {WAIST, p.jade}};
        const Cut post = Cut{7.12f, 7.30f, WAIST, JADE}.paint(p.pillar);
        std::vector<Cut> top = way;
        top.push_back(post);
        t.sheet(t.m, o, s, {XR, 7.30f, 1.53f, JADE}, b, top);
        t.sheet(t.m, o, s, {XR, 7.2525f, 1.28f, 1.53f}, b, way);
        Cut foot{XR, 7.2225f, .93f, 1.28f};
        foot.lean1 = .0175f;
        t.sheet(t.m, o, s, foot, b, way);
        if (!flat) {
          t.ys = {WAIST, 2.40f};
          t.rim(t.m, o, s, door, {{.010f, .003f}, {0, .003f}}, p.rubber);
          for (float x : {door.x0, door.x1})
            for (int j = 0; j < 2; j++) {
              const float a = j ? WAIST : F, b = j ? HEAD : WAIST;
              Dig::face(t.m, o(x, a), back(x, a), back(x, b), o(x, b), {x == door.x0 ? 1.f : -1.f, 0, 0}, j ? p.jade : p.white);
            }
          Dig::face(t.m, o(door.x0, HEAD), o(door.x1, HEAD), back(door.x1, HEAD), back(door.x0, HEAD), {0, -1, 0}, p.jade);
          t.sheet(t.m, back, s, door, b, {pane});
          t.ub = {XR};
          t.ys = {1.40f, WAIST, 2.40f, 2.92f};
          t.sheet(t.m, o, s, {6.07f, 7.24f, F, 3.05f}, {{0, S(0x55585a, M_PLAIN, .5f)}}, {pane}, -.095f, -s);
          t.ub.clear();
          t.rim(t.m, back, s, pane, {{0, 0}, {.004f, -.040f}}, p.dark);
        }
        TrainArt::frame(t, flat ? o : back, s, pane, .035f, p.rubber, p.dark, p.pane, .022f);
        // the corner between bump and side
        const vec3 a = onBump(s * .97f, 1.28f), c = onBump(s * .97f, 1.53f);
        Dig::face(t.m, a, cheek(7.2525f, 1.29f, s), cheek(7.2525f, 1.53f, s), c, {1, 0, s * 1.f}, p.white);
        if (!flat) {  // the step, along the slant of the side
          const vec3 g = cheek(6.64f, 1.0f, s) + vec3{0, 0, s * .035f}, h = cheek(7.12f, 1.0f, s) + vec3{0, 0, s * .035f}, in{0, 0, -s * .06f}, low{0, -.075f, 0};
          Dig::face(t.m, g + low, h + low, h, g, {0, 0, s}, p.strip);
          Dig::face(t.m, g, h, h + in, g + in, {0, 1, 0}, p.strip);
          Dig::face(t.m, h + low, h + low + in, h + in, h, {1, 0, 0}, p.strip);
        }
        // the roof over it
        const K::Surf r = [s](float a, float v) { return dome(a, v, s); };
        t.ys = {1 / 7.f, 2 / 7.f, 3 / 7.f, 4 / 7.f, 5 / 7.f, 6 / 7.f};
        t.ub = t.fine == K::FAR ? std::vector<float>{.3f, .7f} : std::vector<float>{.3f, .5f, .7f, .86f};
        if (t.fine == K::FAR) t.ys = {2 / 7.f, 4 / 7.f, 5 / 7.f};
        t.sheet(t.m, r, s, {0, 1, 0, 1}, {{0, p.white}, {2 / 7.f, p.roof}}, {Cut{.88f, 1, 0, 1}.paint(p.hood)});
        if (t.fine == K::BODY) t.sheet(t.m, r, s, {.32f, .74f, .06f, .27f}, {{0, p.white}}, {}, .018f), t.sheet(t.m, r, s, {.32f, .74f, .02f, .06f}, {{0, deep}}, {}, .006f);  // a cover over the door
      }
      t.ub = bow;
      t.ys.clear();
      // from below: skirt with a gap for the buffer, bump, apron
      Cut skirt{-1.03f, 1.03f, .93f, 1.285f};
      skirt.lean0 = .015f, skirt.lean1 = -.015f;
      t.sheet(t.m, onSkirt, -1, skirt, {{0, p.white}}, {Cut{-.58f, .58f, .90f, 1.07f, 0}});
      t.sheet(t.m, onBump, -1, {-.97f, .97f, 1.28f, 1.53f}, {{0, p.white}});
      ledge(t, [](float u) { return onBump(u, 1.28f); }, [](float u) { return onSkirt(u, 1.28f); }, .97f, {0, -1, 0}, p.white);
      ledge(t, [](float u) { return onBump(u, 1.53f); }, [](float u) { return at(u, 1.53f, rimSet(u) + .05f); }, .97f, {0, 1, 0}, p.white);
      t.sheet(t.m, onApron, -1, {-.905f, .905f, 1.53f, 2.10f}, {{0, p.face}});
      for (float s : {-1.f, 1.f}) Dig::face(t.m, onApron(s * .905f, 1.53f), onApron(s * .905f, 2.10f), onRim(s * .905f, 2.12f), onRim(s * .905f, 1.53f), {0, 0, -s}, p.rim);  // it lies behind the frame
      ledge(t, [](float u) { return onApron(u, 2.10f); }, [](float u) { return onGlass(u, 2.11f) - vec3{.02f, 0, 0}; }, .90f, {0, 1, 0}, p.face);
      // the frame: pillars and hood, and what one sees of them inside
      std::vector<Cut> h{hole};
      t.sheet(t.m, onRim, -1, all, {{0, p.rim}, {2.92f, p.hood}}, h);
      // its edge back to sides and roof; the way back leans inwards at the sides, so it begins further out
      t.ys = {2.92f};
      t.rim(t.m, onRim, -1, all, {{.028f, -.034f}, {0, 0}}, p.rim, 1.56f);
      if (p.look == L3) t.rim(t.m, onRim, -1, all, {{.029f, -.034f}, {0, .001f}}, p.hood, 2.92f);
      t.ys.clear();
      collar(t, onRim, onGlass, clear, 0, true, p.jadeFace ? S(0x0f6a5e, M_PLAIN, .3f) : deep, 2.115f);
      t.glass(onGlass, -1, clear, 0, S(0x12171a, M_PANE, .05f, 0, .20f));
      if (t.fine != K::FAR) t.rim(t.m, onGlass, -1, clear, {{0, .012f}, {-.028f, .008f}, {-.030f, -.02f}}, p.rubber);
      // the box with the signs behind the top of the glass
      t.fill(onGlass, -1, {-.74f, .74f, 2.88f, 3.03f, 0}, -.045f, S(0x1c1f22, M_PLAIN, .5f));
      // the lamps stand in a dark box, on a jade face in a raised frame
      if (t.fine != K::FAR)
        for (float s : {-1.f, 1.f}) {
          const Cut c{s * .60f - .145f, s * .60f + .145f, 1.64f, 1.79f, .025f};
          t.round_ = 2;
          if (p.jadeFace) t.plate(onApron, -1, c.grow(.043f), 0, .030f, p.jade, .012f);
          else if (t.fine == K::BODY) t.rim(t.m, onApron, -1, c, {{.012f, 0}, {.008f, .016f}, {-.004f, .016f}}, S(0x4d5154, M_PLAIN, .4f));
          t.plate(onApron, -1, c, 0, p.jadeFace ? .034f : .010f, S(0x0b0c0e, M_PLAIN, .5f), .006f);
          t.round_ = 3;
        }
      if (p.jadeFace && t.fine != K::FAR) t.fill(onApron, -1, {-.90f, .90f, 1.875f, 1.905f}, .002f, S(0x0a4d44, M_PLAIN, .5f));
      // the buffer: a ribbed block of rubber
      const Finish tyre = S(0x2e3235, M_RUBBER, .8f);
      t.ub = t.fine == K::FAR ? std::vector<float>{0} : std::vector<float>{-.38f, -.19f, 0, .19f, .38f};
      if (t.fine == K::BODY)
        for (int i = 0; i < 5; i++) t.plate(onBuffer, -1, {-.57f, .57f, .700f + i * .076f, .762f + i * .076f}, i ? -.03f : -.03f, 0, tyre);
      t.plate(onBuffer, -1, {-.565f, .565f, .70f, 1.07f, .03f}, -.24f, t.fine == K::BODY ? -.018f : 0, tyre);
      t.m.st = p.under;
      t.m.bbox({6.9f, .46f, -.62f}, {7.36f, .92f, .62f}, 8);
      t.m.bbox({6.6f, .60f, -1.0f}, {7.20f, .92f, 1.0f}, 8);
      t.m.X = t.g.X = mat4();
      TrainArt::cabin(t, q, p.lining, S(0x4a4c4c, M_PLAIN, .45f), S(0x66655f, M_PLAIN, .5f));
      t.m.X = t.g.X = mTrans({0, UP, 0});
      if (t.fine == K::BODY) {
        const Finish grey = S(0x5c5f60, M_PLAIN, .5f), red = S(0xa3281f, M_PLAIN, .3f);
        t.m.st = grey;  // cupboards on the wall behind him, a fire extinguisher
        t.m.bbox({6.08f, 1.9f, -.95f}, {6.20f, 2.75f, -.42f}, 1);
        t.m.bbox({6.08f, 2.05f, .62f}, {6.18f, 2.65f, .95f}, 1);
        t.m.st = red;
        t.m.cyl({6.20f, 1.95f, .40f}, {6.20f, 2.30f, .40f}, .07f, .06f, 9);
        for (int i = 0; i < 8; i++) t.disc({6.203f, 2.15f + (i % 4) * .13f, -.82f + (i / 4) * .2f}, {1, 0, 0}, .022f, i % 3 ? S(0xd2d3cf, M_PLAIN, .4f) : red, 6);
      }
      return;
    }
    // small things
    const Finish grip = S(0xaaa9a4, M_METAL, .32f, 0, .8f);
    for (float s : {-1.f, 1.f}) {
      const K::Surf o = [s](float x, float y) { return cheek(x, y, s); };
      auto off = [&](float x, float y, float h) { return o(x, y) + K::normal(o, x, y, s) * h; };
      for (float x : {7.165f, 6.585f}) t.bar({off(x, 1.36f, 0), off(x, 1.38f, .05f), off(x, 1.93f, .05f), off(x, 1.95f, 0)}, .013f, grip, 6);
      t.bar({off(7.02f, 1.90f, -.06f), off(7.02f, 1.90f, -.02f), off(7.02f, 1.78f, -.02f)}, .010f, grip, 5);
      t.spot(onGlass, -1, s * .76f, 2.985f, .004f, .030f, S(0x8a8466, M_PLAIN, .25f), 12);
      // hoses beside the buffer, steps under the door
      t.bar({{7.30f, .86f, s * .64f}, {7.40f, .70f, s * .68f}, {7.40f, .50f, s * .66f}, {7.30f, .40f, s * .60f}, {7.16f, .46f, s * .56f}}, .030f, p.rubber, 7);
      t.bar({{7.24f, .86f, s * .80f}, {7.32f, .66f, s * .82f}, {7.26f, .52f, s * .78f}, {7.10f, .56f, s * .74f}}, .018f, p.rubber, 6);
      for (float x : {6.68f, 7.02f}) t.bar({{x, .86f, s * 1.10f}, {x, .42f, s * 1.13f}}, .012f, grip, 5);
      for (float y : {.43f, .64f}) t.bar({{6.68f, y, s * 1.13f}, {7.02f, y, s * 1.13f}}, .014f, grip, 5);
      std::vector<vec3> wheel_;  // a hand wheel in red
      for (int i = 0; i <= 10; i++) wheel_.push_back({6.44f + .07f * cosf(TAU * i / 10), .62f + .07f * sinf(TAU * i / 10), s * 1.12f});
      t.bar(wheel_, .010f, S(0x9a2f22, M_PLAIN, .4f), 4);
      t.bar({{6.44f, .62f, s * 1.00f}, {6.44f, .62f, s * 1.12f}}, .014f, p.under, 4);
      t.fill(onSkirt, -1, {std::min(s * .60f, s * 1.0f), std::max(s * .60f, s * 1.0f), .997f, 1.003f}, .002f, S(0x6d6a63, M_PLAIN, .6f));
    }
    t.fill(onSkirt, -1, {-.004f, .004f, 1.08f, 1.27f}, .002f, S(0x6d6a63, M_PLAIN, .6f));
    t.fill(onRim, -1, {-.30f, .30f, 3.066f, 3.076f}, .003f, deep);  // a slot in the hood
    if (p.look == L3) t.spot(onApron, -1, .18f, 2.00f, .010f, .022f, deep, 8);
  }

  // ---- doors and lamps ----
  // One leaf on the right side, its closing edge at 0. It lies a little behind the skin and slides into the wall.
  static void leaf(K &t, const Rolling &q, float d) {
    const Mf67 p(q.look);
    const TrainSkin &k = TrainMf67::skin();
    const float D = q.dw, a = std::min(0.f, d * D), b = std::max(0.f, d * D), y1 = HEAD, set = -.012f, T = .040f;
    const mat4 was = t.m.X;
    t.m.X = t.g.X = was * mTrans({0, UP, 0});
    if (t.fine == K::BODY) t.round_ = 2;  // there are sixteen in a car
    // bent only at the waist and once above, so that thin things laid on it need few corners
    auto z = [&](float y) { return set + (y < WAIST ? lerp(k.at(F), k.at(WAIST), (y - F) / (WAIST - F)) : y < 2.40f ? lerp(k.at(WAIST), k.at(2.40f), (y - WAIST) / (2.40f - WAIST)) : lerp(k.at(2.40f), k.at(HEAD), (y - 2.40f) / (HEAD - 2.40f))); };
    const K::Surf o = [&](float x, float y) { return vec3{x, y, z(y)}; }, i = [&](float x, float y) { return vec3{x, y, z(y) - T}; };
    const Cut win{std::min(d * .15f, d * .68f), std::max(d * .15f, d * .68f), 1.95f, 2.78f, .08f}, all{a, b, F, y1};
    if (t.big()) {
      t.ys = {WAIST, 2.40f};
      t.sheet(t.m, o, 1, all, {{0, p.white}, {WAIST, p.jade}}, {win});
      t.sheet(t.m, i, 1, all, {{0, p.look == L3_BIS ? S(0xb9bab4, M_PLAIN, .3f) : p.leaf_}}, {win}, 0, -1);
      TrainArt::frame(t, o, 1, win, T, p.rubber, p.dark, p.pane, .024f);
      const Cut lip = d > 0 ? Cut{0, .040f, F, y1} : Cut{-.040f, 0, F, y1}, bright = d > 0 ? Cut{.040f, .056f, F, y1} : Cut{-.056f, -.040f, F, y1};
      t.sheet(t.m, o, 1, lip, {{0, p.rubber}}, {}, .004f);
      if (t.fine != K::FAR) {
        t.sheet(t.m, o, 1, bright, {{0, p.alu}}, {}, .003f);
        t.sheet(t.m, i, 1, lip, {{0, p.rubber}}, {}, -.004f, -1);
        t.fill(o, 1, {a, b, WAIST - .007f, WAIST + .007f}, .006f, p.alu);
      }
      if (t.fine != K::FAR)
        for (float x : {0.f, d * D})  // the edge that closes, and the other one: it shows in the window beside when the door is open
          for (int j = 0; j < 3; j++) {
            const float a = j > 1 ? 2.40f : j ? WAIST : F, b = j > 1 ? y1 : j ? 2.40f : WAIST;
            Dig::face(t.m, o(x, a), i(x, a), i(x, b), o(x, b), {x == 0 ? -d : d, 0, 0}, x == 0 ? p.rubber : p.leaf_);
          }
      t.m.X = t.g.X = was;
      return;
    }
    // the handle: a lever on the leaf that is left for somebody on the platform, a plate on the other
    t.round_ = 1;
    t.plate(o, 1, {d * .085f - .024f, d * .085f + .024f, 2.02f, 2.16f}, 0, .012f, p.steel);
    if (d < 0) t.bar({o(-.085f, 2.09f) + vec3{0, 0, .012f}, o(-.085f, 2.09f) + vec3{0, 0, .040f}, o(-.030f, 2.115f) + vec3{0, 0, .045f}}, .011f, p.steel, 5);
    // inside: the latch over the gap, a sticker on the glass
    t.bar({i(d * .075f, 1.98f) - vec3{0, 0, .004f}, i(d * .075f, 1.98f) - vec3{0, 0, .045f}, i(d * .012f, 1.99f) - vec3{0, 0, .045f}}, .010f, p.steel, 5);
    if (p.look != L3_BIS) {
      const float m = d * (.055f + D) * .5f, w = (D - .055f) * .5f - .02f;
      auto line = [&](float y, float h, Finish f) {
        const vec3 a = i(m, y) - vec3{0, 0, .003f};
        Dig::face(t.m, a + vec3{-w, -h, 0}, a + vec3{w, -h, 0}, a + vec3{w, h, 0}, a + vec3{-w, h, 0}, {0, 0, -1}, f);
      };
      line(1.885f, .010f, p.alu);
      if (p.third)
        for (int j = 0; j < 5; j++) line(1.16f + j * .135f, .0035f, S(0x55544f, M_METAL, .4f, 0, .6f));
    }
    t.bar({i(d * .115f, 1.90f), i(d * .115f, 1.91f) - vec3{0, 0, .035f}, i(d * .115f, 2.06f) - vec3{0, 0, .035f}, i(d * .115f, 2.07f)}, .009f, p.steel, 5);
    if (d < 0) {
      const vec3 c = i(d * .27f, 2.06f) - vec3{0, 0, .002f}, u = (i(0, 2.14f) - i(0, 1.98f)) * .5f;
      K::pic(t.m, c, {-.05f, 0, 0}, u, hands, .4f);
      K::pic(t.m, c + vec3{0, 0, .004f}, {.05f, 0, 0}, u, hands, .4f);
    }
    t.m.X = t.g.X = was;
  }
  // One door in every car has low upright rails on its leaves, in the first car that behind the cab.
  static void rail(K &t, const Rolling &q, float d) {
    const Finish grip = S(0xaaa9a4, M_METAL, .32f, 0, .8f);
    const float x = d * .085f, a = half(1.40f) - .015f, y0 = 1.37f + UP, y1 = 1.80f + UP;
    t.bar({{x, y0, a}, {x, y0 + .015f, a + .045f}, {x, y1 - .015f, a + .048f}, {x, y1, a}}, .012f, grip, 5);
  }
  static void lamps(MB &m, const Rolling &q, bool tail) {
    MB none(m.out);
    K t(m, none, K::BODY);
    m.X = mTrans({0, UP, 0});
    const float h = green(q.look) ? .036f : .014f;
    for (float s : {-1.f, 1.f})
      for (int i = 0; i < 2; i++) {  // the inner one shines white ahead, the outer one red behind; the glass of the other looks blue
        const float u = s * (i ? .675f : .528f);
        const bool on = i == tail;
        t.spot(onApron, -1, u, 1.715f, h, .0625f, S(0xa9acae, M_METAL, .18f, 0, 1), 14);
        t.spot(onApron, -1, u, 1.715f, h + .003f, .049f, on ? S(tail ? 0xf01c0e : 0xfff8ec, M_GLOW, .3f, tail ? .20f : .60f) : S(0x232c4a, M_PLAIN, .06f), 14);
      }
    m.X = mat4();
  }
  static void sign(MB &m, const Rolling &q, int line, int way) {
    if ((size_t)line >= words.size()) return;
    const Words &w = words[line];
    m.X = mTrans({0, UP, 0});
    auto put = [&](const K::Surf &o, float u, float v, float a, float b, float off, vec4 uv, float em) {  // a: half as wide, b: half as high
      if (uv.z == 0) return;
      const vec3 c = o(u, v) + K::normal(o, u, v, -1) * off, up = norm(o(u, v + .05f) - o(u, v - .05f)) * b, r = norm(o(u - .05f, v) - o(u + .05f, v)) * a;
      K::pic(m, c, r, up, uv, .3f, em);
    };
    put(onGlass, .24f, 2.955f, .205f, .082f, -.040f, w.code[way], q.look >= L10 ? .50f : .16f);
    put(onGlass, q.look == L12 ? -.27f : -.25f, 2.955f, q.look == L12 ? .22f : .205f, q.look == L12 ? .036f : .082f, -.040f, w.dest[way], .40f);
    const bool side = q.look <= L3_BIS;
    if (q.look == L3_JADE) {
      put(onApron, .775f, 2.000f, .120f, .070f, .008f, w.retro[way][0], .02f);
      put(onApron, way ? .19f : -.19f, 2.000f, .120f, .070f, .008f, w.retro[way][1], .02f);
    } else if (q.look == L10_JADE) put(onApron, -.70f, 2.000f, .135f, .072f, .008f, w.retro[way][0], .02f);
    else if (q.look == L3) put(onApron, .60f, 1.945f, .150f, .082f, .008f, w.plate[way], .02f);  // right above the lamps
    else put(onApron, side ? .775f : 0, 2.005f, side ? .120f : .15f, side ? .078f : .080f, .008f, w.plate[way], .02f);
    if ((size_t)line < TrainSigns::ring.size()) put(onApron, 0, green(q.look) ? 1.70f : side ? 1.74f : 1.71f, .145f, .145f, .006f, green(q.look) ? w.mark : TrainSigns::ring[line], .02f);  // the line, where the owner has his mark
    if (side) put(onBump, 0, 1.42f, .175f, .038f, .004f, q.look == L3_JADE ? series[0] : w.car, 0);
    m.X = mat4();
  }
};

const TrainSkin &TrainMf67::skin() {
  static const TrainSkin o{{{.93f, 1.190f}, {1.40f, 1.198f}, {1.88f, 1.200f}, {2.40f, 1.190f}, {2.92f, 1.160f}, {3.21f, 1.100f}, {3.31f, .950f}, {3.34f, .550f}}, .11f};
  return o;
}
std::vector<vec2> TrainMf67::band() {
  const vec3 foot = TrainArt::inside(skin(), 0, Mf67::HEAD, 1);
  return {{foot.z + .004f, foot.y - .012f + Mf67::UP}, {.965f, 3.110f + Mf67::UP}};
}
void TrainMf67::car(TrainKit &t, const Rolling &q, bool front) { Mf67::car(t, q, front); }
void TrainMf67::leaf(TrainKit &t, const Rolling &q, float d) { Mf67::leaf(t, q, d); }
void TrainMf67::rail(TrainKit &t, const Rolling &q, float d) { Mf67::rail(t, q, d); }
void TrainMf67::lamps(MB &m, const Rolling &q, bool tail) { Mf67::lamps(m, q, tail); }
void TrainMf67::sign(MB &m, const Rolling &q, int line, int way) { Mf67::sign(m, q, line, way); }
const std::vector<MetroNow::Seat> &MetroNow::seats67(bool cab, int look) {
  static const std::vector<std::vector<Seat>> all = [] {
    std::vector<std::vector<Seat>> o;
    for (int i = 0; i < 16; i++) o.push_back(Mf67::bench(i / 2, i & 1));
    return o;
  }();
  return all[std::min(look, 7) * 2 + cab];
}
