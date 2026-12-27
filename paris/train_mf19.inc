// The MF 19: the newest train, on line 7bis and one in four on line 10. Included by gridlock.cpp right after train_mf77.inc; built with the tools of trains.inc.
//
// Open from end to end. The sides are flat planes with a fold under the windows and a sharp one at the edge of the grey foot. The front is a mask of black glass
// in a blue frame with sharp folds; light runs round it in two strips and a U. The heights are those measured on photos, each good to about 3 cm.

struct Mf19 : TrainArt::Paints {
  typedef TrainKit K;
  typedef K::Cut Cut;
  typedef K::Band Band;
  enum Look { L10, L7BIS };  // Rolling::look: they differ in what is written on them
  static constexpr float F = 1.05f, FOOT = 1.00f, SILL = .85f, HEAD = 3.18f, LINE = 3.06f, IN = 2.885f, CEIL = 3.13f;  // floor, lower edge of the walls and of the bar below them, top of the doors, where the cover strip begins, top of the doorways seen from inside, ceiling
  static constexpr float FACE = 7.14f, SEAM = 5.41f;                                                                     // the plane of the face; the bumper stands .19 before it. Where the driver's cab is joined to the rest
  static constexpr float DX0 = 6.055f, DX1 = 6.665f;                                                                     // the driver's door
  int look;
  Finish white = S(0xd2cfc9, M_PLAIN, .16f), grey = S(0x94928d, M_PLAIN, .22f), blue = S(0x6284bd, M_PLAIN, .18f), sole = S(0x34383a, M_PLAIN, .6f), roof = S(0x393a3c, M_PLAIN, .65f), gear = S(0x1d1e20, M_PLAIN, .7f), mask = S(0x08090a, M_PLAIN, .06f),
         sunk = S(0xa9a7a2, M_PLAIN, .3f), alu = S(0xa4a7a8, M_METAL, .36f, 0, .6f), lining = S(0xd8d5cf, M_PLAIN, .10f), slope = S(0xcfccc6, M_PLAIN, .10f), ceil = S(0xcfccc7, M_PLAIN, .08f, .05f), strip = S(0x0b0c0e, M_PLAIN, .08f), plinth = S(0x3b3c40, M_PLAIN, .4f),
         pole = S(0xe2e0db, M_PLAIN, .14f), grip = S(0x45474c, M_PLAIN, .28f), shell = S(0xe2dcd4, M_PLAIN, .22f), door_ = S(0x57585a, M_PLAIN, .22f), wall = S(0x1c3050, M_PLAIN, .20f), foot = S(0xa6a9ab, M_METAL, .34f, 0, .55f), glow = S(0xfffaf0, M_GLOW, .4f, .34f), folds = S(0x1c1d1e, M_RUBBER, .7f);
  explicit Mf19(int l) : look(l) { pane = S(0x1b2324, M_PANE, .06f, 0, .22f); }
  std::vector<Band> side() const { return {{0, grey}, {1.29f, white}}; }

  // ---- where people sit ----
  static float bay(int i, bool cab) { return (i ? -.5f : .5f) * MF19.pitch + (cab ? MF19.shift : 0); }
  static bool chairs(int i, bool cab) { return !cab || i == 0; }  // the bay without: on one side a place for a wheelchair, on the other single seats
  static float twin(int i, bool cab) { return cab ? -1.f : i ? -1.f : 1.f; }  // the side with two seats
  static std::vector<MetroNow::Seat> bench(bool cab) {
    std::vector<MetroNow::Seat> o;
    for (int i = 0; i < 2; i++) {
      const float b = bay(i, cab);
      for (float s : {-1.f, 1.f}) {
        if (!chairs(i, cab) && s > 0) {  // the one red seat that looks across the wheelchair's place
          o.push_back({b - .99f, b - .51f, .57f, 1.10f, 0});
          continue;
        }
        const float a = s == twin(i, cab) && chairs(i, cab) ? .145f : .635f, e = 1.10f;
        for (int k : {1, -1}) {
          o.push_back({std::min(b + k * .27f, b + k * .85f), std::max(b + k * .27f, b + k * .85f), s > 0 ? a : -e, s > 0 ? e : -a, k});
          o.push_back({std::min(b + k * .85f, b + k * .95f), std::max(b + k * .85f, b + k * .95f), s > 0 ? a : -e, s > 0 ? e : -a, 2});  // on its back another one that folds up
        }
      }
    }
    for (float w : {-1.f, 1.f}) {
      if (cab && w > 0) continue;
      const float d = cab ? .35f : 0, x0 = 5.50f + d, x1 = 6.96f + d;  // three seats along the wall before each gangway
      for (float s : {-1.f, 1.f}) o.push_back({std::min(w * x0, w * x1), std::max(w * x0, w * x1), s > 0 ? .57f : -1.10f, s > 0 ? 1.10f : -.57f, 0});
    }
    return o;
  }

  // ---- what is printed for it ----
  struct Words {
    vec4 sign[2]{}, no[2]{}, ring{};  // each way: what the front says, and the number of the train; the number of the line in a white ring
  };
  inline static std::vector<Words> words;
  inline static vec4 cloth[4], dark, specks[2], says, square[2], tram, unit[4], next[2], crowd, alarm, vent, tread, mark, kind_, chair_;
  static void like(int a, int b) { words.resize(std::max(words.size(), (size_t)a + 1)), words[a] = words[b]; }
  static std::string brief(const std::string &s) {  // so short that it fits in one row of lamps
    if (s.find("Austerlitz") != std::string::npos) return "Austerlitz";
    if (s.find("Boulogne") != std::string::npos) return "Boulogne";
    if (s.find("Gervais") != std::string::npos) return "Pr-St-Gerv.";
    return s;
  }
  static void paint(Atlas &A, const std::vector<TrainSigns::Line> &line) {
    words.assign(line.size(), Words());
    auto dice = [](int x, int y, int s) { return ((uint32_t)((x * 73856093) ^ (y * 19349663) ^ (s * 83492791)) * 2654435761u >> 16 & 1023) / 1023.f; };
    for (size_t l = 0; l < line.size(); l++) {
      const std::string n = line[l].name;
      if (n != "10" && n != "7bis") continue;
      for (int e = 0; e < 2; e++) {
        words[l].sign[e] = A.add(256, 60, [&](Paint &p) {
          p.all(0x060607);
          p.text((std::string(n == "10" ? e ? "22 " : "51 " : e ? "92 " : "95 ") + brief(line[l].end[e])).c_str(), F_HELV, 44, 128, 31, 0xffab2e, 246);
          for (int x = 0; x < 256; x += 3) p.fill(0x060607, x, 0, .8f, 60, .6f);
          for (int y = 0; y < 60; y += 3) p.fill(0x060607, 0, y, 256, .8f, .6f);
        });
        static const char *no[2][2] = {{"001", "005"}, {"012", "024"}};
        words[l].no[e] = A.add(88, 44, [&](Paint &p) { p.text(no[n != "10"][e], F_HELV, 46, 44, 22, 0xe9e9e6, 84); });
      }
      words[l].ring = A.add(72, 72, [&](Paint &p) {
        p.disc(0xe9e9e6, 36, 36, 34), p.disc(0x0a0b0c, 36, 36, 28.5f);
        p.text(n.c_str(), F_HELV, n == "10" ? 34 : 24, 36, 36, 0xe9e9e6, 48);
      });
    }
    // the cloth: one colour, and over it thin bent lines like those of a map
    static const unsigned base[4][3] = {{0x7ea9cf, 0x6d99c0, 0x2b3c7c}, {0x86b0d4, 0x75a0c6, 0x3a4d8c}, {0xbad070, 0xa8bf5e, 0x64893e}, {0xba4636, 0xa6392c, 0x5c1f3c}};
    for (int k = 0; k < 4; k++)
      cloth[k] = A.add(96, 208, [&](Paint &p) {
        p.all(base[k][0]);
        for (int i = 0; i < 900; i++) p.fill(base[k][1], dice(i, k, 1) * 96, dice(i, k, 2) * 208, 2.4f, 1.2f, .7f);
        const float a = k & 1 ? 1.f : -1.f, m = 48;
        auto way = [&](std::vector<vec2> q, float w, unsigned c) {
          for (size_t i = 0; i + 1 < q.size(); i++) p.line(c, m + a * q[i].x, q[i].y, m + a * q[i + 1].x, q[i + 1].y, w);
        };
        way({{-14, 0}, {-14, 34}, {8, 62}, {8, 104}, {20, 122}, {20, 160}, {2, 182}, {2, 208}}, 2.6f, base[k][2]);
        way({{-48, 40}, {-30, 40}, {-16, 58}, {26, 58}, {48, 74}}, 1.8f, base[k][2]);
        way({{-48, 128}, {-26, 128}, {-12, 146}, {48, 146}}, 1.6f, k == 3 ? 0x7e4a86 : base[k][2]);
      });
    dark = A.add(96, 32, [&](Paint &p) {
      p.all(0x8d8b93);
      for (int i = 0; i < 260; i++) p.fill(0x9c9aa2, dice(i, 7, 1) * 96, dice(i, 7, 2) * 32, 2.2f, 1.1f, .7f);
      p.line(0x504f58, 30, 0, 44, 32, 2);
    });
    for (int k = 0; k < 2; k++)
      specks[k] = A.add(192, 192, [&](Paint &p) {
        p.all(k ? 0xaea7a0 : 0x807b78);
        for (int i = 0; i < 1500; i++) {
          const float r = .8f + dice(i, 3 + k, 9);
          p.fill(k ? i % 3 ? 0x9e9790 : 0xc3beb8 : i % 3 ? 0x918c88 : 0xb6b1ab, dice(i, 1 + k, 9) * 192, dice(i, 5 + k, 9) * 192, r, r);
        }
      });
    says = A.add(344, 56, [](Paint &p) {  // on the doors, half of it on either leaf
      p.text("Paris", F_HELV, 46, 116, 31, 0x4a7ec8, 114, 1);
      p.text("by metro", F_HELV, 46, 124, 31, 0x2b4f96, 216, -1);
    });
    auto plate = [](Paint &p, float n, unsigned c) {
      const float r = n * .16f;
      p.fill(c, r, 0, n - 2 * r, n), p.fill(c, 0, r, n, n - 2 * r);
      for (int k = 0; k < 4; k++) p.disc(c, k & 1 ? n - r : r, k & 2 ? n - r : r, r);
    };
    static const char *no[] = {"10", "7bis"};
    for (int i = 0; i < 2; i++)
      square[i] = A.add(56, 56, [&](Paint &p) {
        plate(p, 56, 0x3f74c0);
        p.text(no[i], F_HELV, i ? 26 : 38, 28, 28, 0xf4f6f8, 50);
      });
    tram = A.add(80, 80, [&](Paint &p) {  // a small train on blue
      const unsigned c = 0x3f74c0, w = 0xf4f6f8;
      plate(p, 80, c);
      p.fill(w, 23, 22, 34, 45), p.fill(c, 28, 42, 24, 16), p.disc(c, 31, 31, 3.2f), p.disc(c, 49, 31, 3.2f);
      p.line(w, 25, 21, 18, 11, 4), p.line(w, 55, 21, 62, 11, 4);
    });
    const char *id[3][2] = {{"19 S1 001", "19 S1 012"}, {"19 N1 001", "19 N1 012"}, {"19 N2 001", "19 N2 012"}};
    for (int i = 0; i < 4; i++) unit[i] = A.add(112, 24, [&](Paint &p) { p.text(id[i % 3 + i / 3][0], F_HELV, 21, 56, 12, i < 3 ? 0x2e3035 : 0x1c2f6e, 108); });  // the last one for the walls inside
    for (int i = 0; i < 2; i++)
      next[i] = A.add(224, 40, [&](Paint &p) {  // the head of the small screens
        p.all(0xd9e021);
        p.text(i ? "This stop" : "Next stop", F_HELV, 27, 12, 20, 0x1b2a78, 170, -1);
        p.disc(0x1b2a78, 206, 20, 9), p.disc(0xd9e021, 206, 20, 6);
      });
    crowd = A.add(128, 40, [](Paint &p) {
      p.all(0x1a1a1c);
      for (int i = 0; i < 3; i++) p.disc(0xeeeeea, 14 + i * 12.f, 29, 4.5f), p.fill(0xeeeeea, 9 + i * 12.f, 7, 10, 17);
      p.text("When it is full,", F_HELV, 11, 52, 30, 0xeeeeea, 74, -1);
      p.text("please leave the", F_HELV, 11, 52, 19, 0xeeeeea, 74, -1);
      p.text("folding seats up", F_HELV, 11, 52, 8, 0xeeeeea, 74, -1);
    });
    alarm = A.add(64, 144, [](Paint &p) {  // the handle for danger, below it a button to call the driver
      p.all(0xd9d6d0);
      p.fill(0x9a9893, 0, 70, 64, 2);
      p.fill(0xe8c22a, 14, 122, 36, 14), p.text("ALARM", F_HELV, 11, 32, 129, 0x16161a, 34);
      p.fill(0xb7261f, 16, 84, 32, 34), p.fill(0x7e1712, 16, 96, 32, 4);
      p.fill(0xe8c22a, 14, 52, 36, 12), p.text("CALL", F_HELV, 10, 32, 58, 0x16161a, 34);
      p.disc(0x2a2a2c, 32, 24, 11), p.disc(0xd8641e, 32, 24, 7);
      for (int k = 0; k < 8; k++) p.disc(0x8a8883, k & 1 ? 58 : 6, 6 + (k / 2) * 44.f, 2);
    });
    vent = A.add(120, 64, [](Paint &p) {
      p.all(0xc6c3bd);
      for (int i = 0; i < 19; i++) p.fill(0x8a8883, 10 + i * 5.3f, 8, 2.4f, 48);
      for (int k = 0; k < 6; k++) p.disc(0x8a8883, 5 + (k % 3) * 55.f, k < 3 ? 4.5f : 59.5f, 2);
    });
    chair_ = A.add(72, 56, [](Paint &p) {  // the place for a wheelchair
      p.all(0x2a3f9a);
      const unsigned w = 0xf2f3f8;
      p.disc(w, 26, 47, 5), p.line(w, 26, 40, 27, 26, 5), p.line(w, 27, 27, 41, 27, 5), p.line(w, 41, 27, 46, 14, 5), p.line(w, 27, 34, 38, 34, 4);
      p.disc(w, 27, 17, 13), p.disc(0x2a3f9a, 27, 17, 9.5f), p.line(w, 27, 27, 27, 22, 5);
    });
    tread = A.add(128, 48, [](Paint &p) {  // plates one does not slip on
      p.all(0xa5a5a1);
      for (int y = 0; y < 4; y++)
        for (int x = 0; x < 11; x++) {
          const float u = x * 12 + (y & 1) * 6.f, v = y * 12 + 6.f, d = (x + y) & 1 ? 3.4f : -3.4f;
          p.line(0xe6e5e0, u - 3.4f, v - d, u + 3.4f, v + d, 2.6f);
          p.line(0x5c5c59, u - 3.4f, v - d - 2.f, u + 3.4f, v + d - 2.f, 1.f);
        }
    });
    mark = A.add(48, 72, [](Paint &p) {  // on the doors
      p.all(0xe8b832);
      p.disc(0x18181a, 24, 54, 7), p.fill(0x18181a, 15, 26, 18, 20), p.line(0x18181a, 33, 42, 42, 48, 5);
      p.text("Mind the", F_HELV, 9, 24, 17, 0x18181a, 44), p.text("doors", F_HELV, 9, 24, 7, 0x18181a, 44);
    });
    kind_ = A.add(96, 40, [](Paint &p) {  // on the panes: these seats are for those who need them
      p.all(0x4a46a0);
      for (int i = 0; i < 5; i++) p.disc(0xeceaf6, 12 + i * 18.f, 29, 4), p.fill(0xeceaf6, 8 + i * 18.f, 13, 8, 12);
      p.text("Please give up this seat", F_HELV, 8, 48, 6, 0xeceaf6, 90);
    });
  }

  // ---- the shape of the front ----
  // Three lines run round it from the lower left over the top to the lower right: the edge of the mask, the first fold of the blue frame, and its rear edge.
  // Here their right halves, from below to the middle of the top, each point as {half width, height, how far behind the plane of the face}.
  static constexpr int RN = 18, TOP = 10;  // from TOP on they lie over the side
  static const vec3 *ring(int i) {
    static const vec3 a[RN] = {{.84f, .91f, .14f}, {.82f, 1.05f, .03f}, {.81f, 1.24f, 0}, {.86f, 1.42f, .01f}, {.90f, 1.62f, .04f}, {.94f, 1.86f, .06f}, {.96f, 2.05f, .08f}, {.985f, 2.60f, .11f}, {.975f, 2.90f, .12f}, {.93f, 3.05f, .14f}, {.885f, 3.11f, .14f}, {.83f, 3.17f, .14f}, {.76f, 3.23f, .135f}, {.68f, 3.29f, .13f}, {.58f, 3.335f, .125f}, {.48f, 3.36f, .12f}, {.30f, 3.365f, .11f}, {0, 3.365f, .11f}},
                      b[RN] = {{.92f, .91f, .11f}, {.90f, 1.05f, .04f}, {.89f, 1.24f, 0}, {.93f, 1.42f, .03f}, {.975f, 1.62f, .05f}, {1.015f, 1.86f, .07f}, {1.03f, 2.05f, .10f}, {1.045f, 2.60f, .14f}, {1.04f, 2.90f, .15f}, {1.00f, 3.05f, .16f}, {.97f, 3.11f, .165f}, {.93f, 3.17f, .17f}, {.865f, 3.24f, .18f}, {.78f, 3.305f, .19f}, {.67f, 3.37f, .19f}, {.55f, 3.415f, .185f}, {.33f, 3.44f, .17f}, {0, 3.44f, .17f}},
                      c[RN] = {{1.05f, .98f, .31f}, {1.07f, 1.05f, .28f}, {1.085f, 1.24f, .21f}, {1.10f, 1.42f, .24f}, {1.11f, 1.62f, .27f}, {1.13f, 1.86f, .28f}, {1.135f, 2.05f, .30f}, {1.14f, 2.60f, .35f}, {1.13f, 2.90f, .37f}, {1.12f, 3.05f, .40f}, {1.115f, 3.18f, .42f}, {1.095f, 3.24f, .43f}, {1.055f, 3.31f, .44f}, {1.01f, 3.35f, .44f}, {.92f, 3.41f, .45f}, {.78f, 3.46f, .45f}, {.42f, 3.475f, .44f}, {0, 3.475f, .43f}},
                      d[RN] = {{}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {1.142f, 3.18f, .88f}, {1.13f, 3.24f, .88f}, {1.077f, 3.31f, .88f}, {1.04f, 3.335f, .88f}, {.95f, 3.40f, .88f}, {.90f, 3.475f, .88f}, {.45f, 3.48f, .88f}, {0, 3.48f, .88f}};
    static const vec3 *all[] = {a, b, c, d};
    return all[i];
  }
  static vec3 on(int r, int i, float s) {
    const vec3 q = ring(r)[i];
    return {FACE - q.z, q.y, s * q.x};
  }
  static float across(int r, float y, bool depth = false) {  // its half width at a height, or its setback there
    const vec3 *q = ring(r);
    int i = 0;
    while (i + 2 < RN && q[i + 1].y < y) i++;
    const float t = sat((y - q[i].y) / std::max(1e-4f, q[i + 1].y - q[i].y));
    return depth ? lerp(q[i].z, q[i + 1].z, t) : lerp(q[i].x, q[i + 1].x, t);
  }
  static vec3 face(float z, float y) {  // the mask: a sheet of glass that bulges a little
    static const std::vector<vec2> m{{.91f, 7.078f}, {1.05f, 7.175f}, {1.24f, 7.212f}, {1.42f, 7.211f}, {1.62f, 7.190f}, {1.86f, 7.177f}, {2.05f, 7.161f}, {2.60f, 7.137f}, {2.90f, 7.120f}, {3.05f, 7.095f}, {3.17f, 7.076f}, {3.29f, 7.057f}, {3.365f, 7.032f}};
    return {Kit::tab(m, y) - .11f * z * z, y, z};
  }
  static float half(float y) { return TrainMf19::skin().at(y); }
  static vec3 cheek(float u, float y, float s) {  // the white side of the cab, which draws in towards the frame. u: along the car, x itself up to 6.70, at 6.86 the frame
    const float e = FACE - across(2, y, true), x = u <= 6.70f ? u : lerp(6.70f, e, (u - 6.70f) / .16f), t = sat((x - SEAM) / (e - SEAM));
    return {x, y, s * lerp(half(y), across(2, y), t)};
  }
  static std::vector<int> knots(K::Fine f, int from) {  // which points of the lines a level of detail uses
    static const std::vector<int> all[] = {{0, 2, 4, 7, 9, 11, 13, 15, 17}, {0, 1, 2, 3, 5, 7, 9, 10, 12, 13, 14, 15, 17}, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17}};
    std::vector<int> o;
    for (int i : all[std::min((int)f, 2)])
      if (i >= from) o.push_back(i);
    if (o[0] != from) o.insert(o.begin(), from);
    return o;
  }
  // A strip of skin between two such lines: round along them, with a fold at either edge.
  static void loft(MB &m, const std::vector<vec3> &a, const std::vector<vec3> &b, Finish f) {
    m.st = f;
    const vec3 mid{5.8f, 2.1f, 0};
    auto nor = [&](size_t i) {
      const size_t p = i ? i - 1 : 0, q = std::min(i + 1, a.size() - 1);
      const vec3 n = norm(cross((a[q] - a[p]) + (b[q] - b[p]), b[i] - a[i]));
      return dot(n, a[i] - mid) < 0 ? n * -1.f : n;
    };
    for (size_t i = 0; i + 1 < a.size(); i++) {
      const vec3 n0 = nor(i), n1 = nor(i + 1);
      const vec3 g = cross(a[i + 1] - a[i], b[i + 1] - a[i]);
      const bool turn = dot(g, n0 + n1) < 0;
      const vec3 p[4] = {a[i], turn ? b[i] : a[i + 1], b[i + 1], turn ? a[i + 1] : b[i]}, n[4] = {n0, turn ? n0 : n1, n1, turn ? n1 : n0};
      const vec2 t[4] = {{0, 0}, {.1f, 0}, {.1f, .1f}, {0, .1f}};
      K::quad4(m, p, n, t);
    }
  }

  // ---- the body ----
  static vec3 in(float x, float y, float s, float d = 0) {  // on the lining
    const vec3 a = TrainArt::inside(TrainMf19::skin(), x, y, s);
    return {a.x, a.y, a.z - s * d};
  }
  static void window(K &t, const K::Surf &o, float s, const Cut &c, const Mf19 &p, float frame, bool low) {  // a pane with a black rim in a sunk frame. low: black in its lower part
    const float rim = t.fine == K::FAR ? 0 : .045f;
    if (frame > 0) t.rim(t.m, o, s, c, t.fine == K::BODY ? std::vector<vec2>{{frame, 0}, {frame - .012f, -.014f}, {0, -.014f}} : std::vector<vec2>{{frame, 0}, {0, -.010f}}, p.sunk);
    if (rim > 0) {
      t.rim(t.m, o, s, c, {{0, -.012f}, {-rim, -.012f}}, p.mask);
      t.rim(t.m, o, s, c.grow(-rim), {{0, -.012f}, {0, -.095f}}, p.lining);
    }
    t.glass(o, s, c.grow(-rim), -.014f, p.pane);
    if (low) t.fill(o, s, {c.x0 + rim, c.x1 - rim, c.y0 + rim, 2.11f, 0, 0, 0, .05f}, -.020f, p.mask), t.fill([&](float u, float v) { return o(u, v); }, s, {c.x0 + rim, c.x1 - rim, c.y0 + rim, 2.11f}, -.020f, p.mask);
  }
  static void car(K &t, const Rolling &q, bool front) {
    const Mf19 p(q.look);
    const TrainSkin &k = TrainMf19::skin();
    const float D = q.dw, e0 = q.tip(front), xr = front ? SEAM : e0;  // from -e0 to xr the body is straight
    const std::vector<float> bend = t.fine == K::FAR ? std::vector<float>{1.29f} : std::vector<float>{1.29f, 1.73f};
    for (float s : {-1.f, 1.f}) {
      const K::Surf out = [&, s](float x, float y) { return vec3{x, y, s * k.at(y)}; };
      for (int i = 0; i < 4; i++) {  // the walls between the doors
        const bool wide = i == 1 || i == 2;
        const float x0 = i ? q.door(i - 1, front) + D : -e0, x1 = i < 3 ? q.door(i, front) - D : xr, c = wide ? (x0 + x1) * .5f : i ? 6.05f : front ? -6.40f : -6.05f, h = wide ? .90f : .215f;
        const bool pane_ = wide || !i || !front;
        const Cut win{c - h, c + h, 1.82f, 2.86f, wide ? .10f : .09f};
        const float frame = wide ? .055f : .045f;
        if (t.big()) {
          t.round_ = 3;
          t.ys = bend;
          t.sheet(t.m, out, s, {x0, x1, FOOT, LINE}, p.side(), pane_ ? std::vector<Cut>{win.grow(frame)} : std::vector<Cut>{});
          t.run(x0, x1, t.fine == K::FAR ? std::vector<vec2>{{k.at(LINE), LINE}, {k.at(HEAD), HEAD}} : std::vector<vec2>{{k.at(LINE), LINE}, {1.198f, 3.068f}, {1.194f, 3.172f}, {k.at(HEAD), HEAD}}, s, -1, {t.fine == K::FAR ? p.white : p.sole, p.white});
          t.run(x0, x1, {{1.10f, SILL}, {k.at(FOOT) - .02f, FOOT}}, s, -1, {p.sole});
          t.ys = t.fine == K::BODY ? std::vector<float>{1.73f, 2.3f} : std::vector<float>{1.73f};
          t.sheet(t.m, out, s, {x0, x1, F, IN}, {{0, p.plinth}, {1.27f, p.lining}}, pane_ ? std::vector<Cut>{win.grow(t.fine == K::FAR ? 0 : -.045f)} : std::vector<Cut>{}, -k.wall, -s);
          t.ys = bend;
          if (pane_) window(t, out, s, win, p, frame, !wide || (front && i == 1 && s > 0));
          for (float x : {x0, x1})
            if (fabsf(x) < 6.2f && x != xr) TrainArt::jamb(t, k, x, FOOT, HEAD, s, x == x0 ? 1.f : -1.f, p.rubber);
          if (t.fine == K::BODY) {  // the ledge along the floor, with the grille of the heating
            t.run(x0, x1, {{1.03f, F}, {1.045f, F + .15f}, {in(0, F + .20f, 1).z + .002f, F + .20f}}, s, 1, {p.plinth});
            for (float x : {x0, x1})
              if (fabsf(x) < 6.2f) Dig::face(t.m, {x, F, s * 1.03f}, {x, F, s * 1.09f}, {x, F + .20f, s * 1.10f}, {x, F + .15f, s * 1.045f}, {x == x0 ? -1.f : 1.f, 0, 0}, p.plinth);
          }
          continue;
        }
        details(t, p, out, s, x0, x1, c, wide, pane_, front, i);
      }
      if (t.big())
        for (int i = 0; i < 3; i++) {  // the doorways
          const float c = q.door(i, front), z = k.at(3.0f) - .075f;
          Dig::face(t.m, {c - D, IN, s * z}, {c + D, IN, s * z}, {c + D, HEAD, s * z}, {c - D, HEAD, s * z}, {0, 0, s}, p.gear);
          Dig::face(t.m, {c - D, IN, s * 1.085f}, {c + D, IN, s * 1.085f}, {c + D, IN, s * z}, {c - D, IN, s * z}, {0, -1, 0}, p.lining);
          Dig::face(t.m, {c - D, F + .003f, s * 1.03f}, {c + D, F + .003f, s * 1.03f}, {c + D, F + .003f, s * 1.145f}, {c - D, F + .003f, s * 1.145f}, {0, 1, 0}, p.alu);
          t.run(c - D, c + D, {{1.10f, SILL}, {1.125f, .885f}, {1.150f, .895f}, {1.150f, .975f}, {1.135f, .980f}, {1.135f, 1.02f}, {1.10f, 1.03f}}, s, -1, {p.sole, p.sunk, p.sunk, p.sunk, p.alu, p.alu});
          if (t.fine != K::BODY) continue;
          for (float w : {-1.f, 1.f}) {  // upright rails at both sides
            const float x = c + w * (D + .055f);
            t.bar({in(x, 1.86f, s, .002f), in(x, 1.90f, s, .060f), in(x, 2.68f, s, .070f), in(x, 2.72f, s, .002f)}, .017f, p.grip, 6);
          }
        }
      if (t.big()) {
        roof_(t, p, s, -e0, xr, front);
        inner(t, p, q, s, front);
      }
    }
    for (float w : {-1.f, 1.f})
      if (w < 0 || !front) gangway(t, p, w, e0);
    seats(t, p, q, front);
    if (t.big()) floor_(t, p, q, front);
    under_(t, p, front);
    if (front) head_(t, q, p);
  }
  // Small things on and in the wall from x0 to x1; c: the middle of its window.
  static void details(K &t, const Mf19 &p, const K::Surf &out, float s, float x0, float x1, float c, bool wide, bool pane_, bool front, int i) {
    t.ys = {1.29f, 1.73f};
    auto flat_ = [&](float x, float y, float w, float h, vec4 uv, float rough) {  // a picture on the outside
      const vec3 a = out(x, y - h), b = out(x, y + h);
      K::pic(t.m, (a + b) * .5f + vec3{0, 0, s * .004f}, {s * w, 0, 0}, (b - a) * .5f, uv, rough);
    };
    for (float x = x0 + .13f; x < x1 - .1f; x += (x1 - x0 - .26f) / (wide ? 6 : 3)) t.disc({x, 3.12f, s * 1.198f}, {0, 0, s}, .020f, p.sunk, 6);  // rubbers on the cover strip, against them the open leaves lean
    if (wide) {
      t.disc({c, 3.12f, s * 1.200f}, {0, 0, s}, .042f, p.sunk, 10);
      flat_(c, 1.43f, .225f, .12f, vent, .4f);
    }
    if (pane_ && !wide) flat_(c, 1.13f, .19f, .040f, unit[front ? 0 : i ? 1 : 2], .4f);
    if (front && i == 3) return;
    // inside
    auto pic = [&](float x, float y0, float y1, float w, vec4 uv, float d = .006f, float em = 0) {
      const vec3 a = in(x, y0, s, d), b = in(x, y1, s, d);
      K::pic(t.m, (a + b) * .5f, {-s * w, 0, 0}, (b - a) * .5f, uv, .3f, em);
    };
    for (float e : {x0, x1}) {  // beside the doors a map, or the alarm with a button to call
      if (fabsf(e) > 6.2f) continue;
      const float x = e + (e == x0 ? .21f : -.21f);
      if ((e == x0) == (s > 0) || !wide) {
        pic(x, 2.13f, 2.47f, .125f, TrainSigns::map);
        pic(x, 1.98f, 2.07f, .125f, crowd);
      } else
        pic(x, 2.02f, 2.62f, .10f, alarm);
    }
    if (wide && !(front && i == 1 && s > 0)) {
      t.bar({in(c - .20f, 1.60f, s), in(c - .16f, 1.63f, s, .05f), in(c + .16f, 1.63f, s, .05f), in(c + .20f, 1.60f, s)}, .015f, p.grip, 5);
      for (float e : {-.42f, .42f}) Dig::face(t.m, {c + e - .22f, F + .035f, s * 1.027f}, {c + e + .22f, F + .035f, s * 1.027f}, {c + e + .22f, F + .115f, s * 1.036f}, {c + e - .22f, F + .115f, s * 1.036f}, {0, .1f, -s}, p.gear);
    } else if (wide)
      t.bar({in(c - .62f, 1.68f, s), in(c - .58f, 1.70f, s, .06f), in(c + .38f, 1.70f, s, .06f), in(c + .42f, 1.68f, s)}, .016f, p.grip, 6);
    if (wide) {
      const float x = c + (s > 0 ? -.62f : .62f);
      auto on_ = [&](float x, float y0, float y1, float w, vec4 uv) {  // on the pane, to be read from both sides
        const vec3 a = in(x, y0, s, -.072f), b = in(x, y1, s, -.072f);
        for (float e : {-1.f, 1.f}) K::pic(t.m, (a + b) * .5f + vec3{0, 0, s * e * .001f}, {s * e * w, 0, 0}, (b - a) * .5f, uv, .3f);
      };
      on_(x, 2.62f, 2.74f, .16f, kind_);
      if (front && i == 1 && s > 0) on_(c - .45f, 2.16f, 2.36f, .13f, chair_);
    }
  }
  // Blue slopes along both edges, between them dark covers with ribs; in one place the gear lies open. The roof ends where the nose begins.
  static void roof_(K &t, const Mf19 &p, float s, float x0, float x1, bool front) {
    const float a = front ? -2.1f : -1.75f, b = front ? 1.4f : 1.75f;
    const bool far_ = t.fine == K::FAR;
    t.run(x0, x1, far_ ? std::vector<vec2>{{1.18f, HEAD}, {1.18f, 3.24f}, {.98f, 3.40f}} : std::vector<vec2>{{1.18f, HEAD}, {1.18f, 3.24f}, {1.11f, 3.31f}, {1.095f, 3.312f}, {1.08f, 3.325f}}, s, -1, far_ ? std::vector<Finish>{p.blue} : std::vector<Finish>{p.blue, p.blue, p.sole, p.blue});
    for (int i = 0; i < 2; i++) {
      const float u = i ? b : x0, v = i ? x1 : a;
      t.run(u, v, far_ ? std::vector<vec2>{{.98f, 3.40f}, {.92f, 3.48f}, {0, 3.48f}} : std::vector<vec2>{{1.08f, 3.325f}, {.98f, 3.40f}, {.955f, 3.475f}, {.92f, 3.48f}, {0, 3.48f}}, s, -1, far_ ? std::vector<Finish>{p.roof} : std::vector<Finish>{p.blue, p.roof, p.roof});
      if (far_) continue;
      for (float e : {u, v})
        if (e == a || e == b) Dig::face(t.m, {e, 3.32f, 0}, {e, 3.32f, s * 1.08f}, {e, 3.44f, s * .96f}, {e, 3.48f, 0}, {e == a ? 1.f : -1.f, 0, 0}, p.gear);
      if (t.fine == K::BODY && s > 0)
        for (int j = 0; j < 5; j++) {  // ribs across
          const float x = i ? x1 - .22f - j * .13f : x0 + .35f + j * .13f;
          t.m.st = p.gear;
          t.m.bbox({x - .025f, 3.478f, -.91f}, {x + .025f, 3.500f, .91f}, 4);
        }
    }
    if (far_) return t.run(a, b, {{.98f, 3.40f}, {.9f, 3.42f}, {0, 3.42f}}, s, -1, {p.gear});
    t.run(a, b, {{1.08f, 3.325f}, {0, 3.325f}}, s, -1, {p.gear});
    if (s < 0) return;
    static const float box[][5] = {{.06f, .30f, -.85f, .15f, 3.47f}, {.06f, .22f, .30f, .92f, 3.44f}, {.34f, .60f, -.90f, .90f, 3.50f}, {.63f, .80f, -.70f, .05f, 3.46f}, {.66f, .95f, .20f, .88f, 3.49f}, {.83f, .95f, -.88f, -.10f, 3.48f}};
    for (auto &q : box) {
      t.m.st = q[4] > 3.48f ? p.gear : S(0x2b2c2e, M_PLAIN, .6f);
      t.m.bbox({lerp(a, b, q[0]), 3.33f, q[2]}, {lerp(a, b, q[1]), q[4], q[3]}, 4);
    }
    if (t.fine != K::BODY) return;
    for (float z : {-.95f, .97f})
      for (float x : {.25f, .75f}) t.bar({{lerp(a, b, x) - .5f, 3.38f, z}, {lerp(a, b, x) + .5f, 3.38f, z}}, .022f, p.rubber, 5);
  }
  // The ceiling: white and glossy, large panes of light in it, along both sides a slanting black band for the screens and below that a white one with the lights of the doors.
  static void inner(K &t, const Mf19 &p, const Rolling &q, float s, bool front) {
    const float x0 = -q.tip(front) + .10f, x1 = front ? q.cab : q.tip(false) - .10f, foot = in(0, IN, 1).z;
    t.run(x0, x1, t.fine == K::FAR ? std::vector<vec2>{{foot, IN}, {.685f, 2.927f}, {.50f, 3.12f}, {0, CEIL}} : std::vector<vec2>{{foot, IN}, {1.07f, 2.905f}, {.69f, 2.925f}, {.68f, 2.930f}, {.50f, 3.12f}, {.49f, CEIL}, {0, CEIL}}, s, 1,
          t.fine == K::FAR ? std::vector<Finish>{p.slope, p.strip, p.ceil} : std::vector<Finish>{p.slope, p.slope, p.sunk, p.strip, p.sunk, p.ceil});
    if (t.fine == K::NEAR) return;
    for (int i = 0; i < 3; i++) {  // a bar of light over each door
      const float c = q.door(i, front);
      Dig::face(t.m, {c - .95f, 2.9035f, s * 1.045f}, {c + .95f, 2.9035f, s * 1.045f}, {c + .95f, 2.906f, s * .995f}, {c - .95f, 2.906f, s * .995f}, {0, -1, 0}, p.glow);
    }
    if (s < 0) return;
    const K::Surf up = [](float u, float v) { return vec3{u, CEIL, v}; };
    std::vector<float> at{bay(0, front), bay(1, front), -q.tip(front) + .93f};
    if (!front) at.push_back(q.tip(false) - .93f);
    t.ys.clear();
    for (float c : at) {
      const Cut a{c - .465f, c + .465f, -.25f, .25f, t.fine == K::BODY ? .08f : 0};
      t.fill(up, 1, a, .012f, p.glow);
      if (t.fine != K::FAR) t.rim(t.m, up, 1, a, {{.018f, 0}, {.012f, .016f}, {0, .012f}}, p.lining);
    }
  }
  static float open(float y) {  // half the way through between two cars, narrower towards the floor
    static const std::vector<vec2> o{{1.05f, .625f}, {1.25f, .66f}, {1.62f, .80f}, {2.1f, .81f}, {3.1f, .81f}};
    return Kit::tab(o, y);
  }
  // The end wall with the way to the next car: an arch with a line of light round it.
  static void gangway(K &t, const Mf19 &p, float w, float e) {
    const TrainSkin &k = TrainMf19::skin();
    auto wall = [&k](float x, float off) {
      return [&k, x, off](float u, float y) {
        const float a = open(y), v = fabsf(u);
        return vec3{x, y, v < 1 ? u * a : sgn(u) * lerp(a, k.at(y) - off, (v - 1) / .3f)};
      };
    };
    const K::Surf o = wall(w * e, 0), i = wall(w * (e - .10f), .07f);
    const Cut way{-1, 1, F, 2.97f, .42f, 0, 0, 0};
    if (t.tiny()) {
      for (float s : {-1.f, 1.f}) t.bar({{w * (e - .10f), 1.42f, s * .87f}, {w * (e - .17f), 1.46f, s * .84f}, {w * (e - .17f), 2.52f, s * .86f}, {w * (e - .10f), 2.56f, s * .89f}}, .017f, p.pole, 6);
      K::pic(t.m, {w * (e - .106f), 2.86f, -w * .95f}, {0, 0, w * .11f}, {0, .022f, 0}, unit[3], .3f);  // at the upper left
      return;
    }
    t.round_ = 4;
    t.ys = t.fine == K::FAR ? std::vector<float>{1.62f} : std::vector<float>{1.25f, 1.62f, 2.1f};
    t.ub = {-1, 1};
    const std::vector<float> rows = t.ys;
    t.sheet(t.m, i, w, {-1.3f, 1.3f, F, CEIL + .01f}, {{0, p.lining}}, {way});
    for (float y : {1.29f, 1.73f, 3.24f, 3.31f, 3.40f}) t.ys.push_back(y);
    t.sheet(t.m, o, -w, {-1.3f, 1.3f, SILL, 3.48f}, {{0, p.folds}}, {way});
    t.ys = rows;
    t.rim(t.m, i, w, way, t.fine == K::BODY ? std::vector<vec2>{{.045f, 0}, {.036f, .028f}, {0, .028f}, {0, -.10f}} : std::vector<vec2>{{.045f, .01f}, {0, .01f}, {0, -.10f}}, p.lining, F + .01f);
    t.rim(t.m, i, w, way, {{.082f, .004f}, {.050f, .004f}}, p.glow, F + .01f);
    t.ub.clear();
    // the black band goes across over the arch
    const float a = w * (e - .11f), b = w * (e - .27f);
    Dig::face(t.m, {a, 3.060f, -.555f}, {a, 3.060f, .555f}, {b, CEIL - .004f, .50f}, {b, CEIL - .004f, -.50f}, {-w, -1.2f, 0}, p.strip);
  }
  static void floor_(K &t, const Mf19 &p, const Rolling &q, bool front) {  // dark, with a pale band before every pair of doors
    const float a = -q.tip(front), b = front ? q.cab : q.tip(false);
    std::vector<vec3> part;  // from, to, pale
    float x = a;
    for (int i = 0; i < 3; i++) {
      const float c = q.door(i, front);
      part.push_back({x, c - .90f, 0}), part.push_back({c - .90f, c + .90f, 1});
      x = c + .90f;
    }
    part.push_back({x, b, 0});
    for (auto &v : part) {
      const int pale_ = v.z > .5f;
      if (t.fine != K::BODY) {
        Dig::face(t.m, {v.x, F, -1.14f}, {v.y, F, -1.14f}, {v.y, F, 1.14f}, {v.x, F, 1.14f}, {0, 1, 0}, S(pale_ ? 0xaea7a0 : 0x827d7a, M_RUBBER, .4f));
        continue;
      }
      const int n = std::max(1, (int)roundf((v.y - v.x) / 1.1f));
      const float l = (v.y - v.x) / n;
      for (int i = 0; i < n; i++)
        for (float s : {-1.f, 1.f}) K::pic(t.m, {v.x + l * (i + .5f), F, s * .57f}, {(i & 1 ? 1 : -1) * l * .5f, 0, 0}, {0, 0, (i & 1 ? -1 : 1) * .57f}, specks[pale_], .42f);
    }
    t.m.st = p.sole;
    t.m.bbox({a, SILL - .02f, -1.09f}, {front ? 6.75f : b, F - .02f, 1.09f}, 8 | 1 | 2 | 16 | 32);
  }

  // ---- inside ----
  // One seat. o: on the floor under the foot of its back, A: where it looks, L: to its side.
  static void seat(K &t, const Mf19 &p, vec3 o, vec3 A, vec3 L, float D, int colour, bool folded) {
    const float w = .225f;
    if (t.fine == K::FAR) {
      static const unsigned c[] = {0x7ea9cf, 0x86b0d4, 0xbad070, 0xba4636};
      t.bend(o, A, L, w, {{D, .42f}, {.08f, .42f}, {.03f, .97f}}, 1, S(c[colour], M_PLAIN, .8f));
      t.bend(o, A, L, w, {{D, .40f}, {0, .36f}, {0, .97f}}, -1, p.shell);
      return;
    }
    const bool fine = t.fine == K::BODY;
    const std::vector<vec2> in_ = fine ? std::vector<vec2>{{D, .385f}, {D - .012f, .425f}, {.17f, .405f}, {.105f, .455f}, {.055f, .72f}, {.038f, .90f}, {.033f, .940f}, {.031f, .960f}, {.030f, .97f}} : std::vector<vec2>{{D, .39f}, {D - .01f, .425f}, {.12f, .41f}, {.030f, .97f}},
                            rear = fine ? std::vector<vec2>{{D, .385f}, {D - .012f, .370f}, {.17f, .350f}, {.05f, .37f}, {.004f, .72f}, {0, .90f}, {0, .940f}, {.001f, .960f}, {.004f, .97f}} : std::vector<vec2>{{D, .39f}, {D - .01f, .37f}, {.03f, .36f}, {0, .97f}};
    const std::vector<float> top = fine ? std::vector<float>{.030f, 0, 0, 0, 0, 0, .011f, .030f, .052f} : std::vector<float>{0, 0, 0, .01f};
    t.bend(o, A, L, w, in_, 1, p.shell, nullptr, top);
    t.bend(o, A, L, w, rear, -1, p.shell, nullptr, top);
    if (fine) t.bend(o, A, L, w - .052f, {in_.back(), rear.back()}, 1, p.shell);
    for (float e : {-1.f, 1.f}) t.cheek(o + L * (e * w), A, L * e, in_, rear, p.shell, top);
    const std::vector<vec2> c = fine ? std::vector<vec2>{{D - .026f, .429f}, {.175f, .412f}, {.114f, .461f}, {.064f, .72f}, {.050f, .885f}, {.045f, .925f}, {.043f, .945f}} : std::vector<vec2>{{D - .03f, .431f}, {.127f, .417f}, {.042f, .945f}};
    t.bend(o, A, L, w - .020f, c, 1, S(0xffffff, M_SIGN, .85f), &cloth[colour], fine ? std::vector<float>{.020f, 0, 0, 0, 0, .010f, .034f} : std::vector<float>{});
    if (!folded) return;
    // behind it, for those who stand by the door, a seat that is folded up
    const std::vector<vec2> f = fine ? std::vector<vec2>{{-.004f, .20f}, {-.040f, .235f}, {-.060f, .70f}, {-.050f, .775f}, {-.004f, .79f}} : std::vector<vec2>{{-.004f, .20f}, {-.045f, .23f}, {-.060f, .76f}, {-.004f, .79f}};
    const std::vector<float> g = fine ? std::vector<float>{.03f, .010f, 0, .006f, .02f} : std::vector<float>{};
    t.bend(o, A, L, w - .012f, f, -1, p.shell, nullptr, g);
    t.bend(o, A, L, w - .045f, {{-.0605f, .615f}, {-.062f, .735f}}, -1, S(0xffffff, M_SIGN, .8f), &dark);
    if (!fine) return;
    std::vector<vec2> back;
    for (auto &v : f) back.push_back({-.003f, v.y});
    for (float e : {-1.f, 1.f}) t.cheek(o + L * (e * (w - .012f)), A, L * e, f, back, p.shell, g);
  }
  static void seats(K &t, const Mf19 &p, const Rolling &q, bool front) {
    static const int hue[2][2][2] = {{{0, 2}, {2, 1}}, {{1, 2}, {3, 0}}}, solo[2] = {0, 3}, row[4][3] = {{2, 0, 1}, {2, 2, 0}, {3, 2, 0}, {1, 1, 2}};  // colours: bay, direction, place
    int ends_ = 0;
    for (auto &c : bench(front)) {
      if (c.back == 2) continue;
      if (c.back == 0) {  // along the wall
        const float s = c.z0 > 0 ? 1.f : -1.f, w = c.x0 > 0 ? 1.f : -1.f, D = c.z1 - c.z0 - .03f;
        const bool one = c.x1 - c.x0 < .6f;
        const vec3 A{0, 0, -s}, L{1, 0, 0};
        const float z = s * 1.10f;
        if (t.tiny()) {
          if (one) t.bar({{c.x1 + .02f, F + .60f, z}, {c.x1 + .02f, F + .64f, z - s * .06f}, {c.x1 + .02f, F + .64f, z - s * .36f}, {c.x1 + .02f, F + .46f, z - s * .40f}}, .016f, p.grip, 6);
          else {  // the arm between the seat by the door and the two others
            const float x = w * (fabsf(w > 0 ? c.x0 : c.x1) + .485f);
            t.bar({{x, F + .80f, z - s * .06f}, {x, F + .82f, z - s * .10f}, {x, F + .80f, z - s * .40f}, {x, F + .72f, z - s * .46f}, {x, F + .43f, z - s * .46f}}, .018f, p.pole, 6);
            const float a = w > 0 ? c.x0 + .72f : c.x1 - .72f;  // where the fire extinguisher is
            K::pic(t.m, {a, F + .20f, s * .607f}, {-s * .05f, 0, 0}, {0, .06f, 0}, TrainSigns::push, .4f);
          }
          continue;
        }
        const int n = one ? 1 : 3;
        for (int i = 0; i < n; i++) {
          const float x = one ? (c.x0 + c.x1) * .5f : w * (std::min(fabsf(c.x0), fabsf(c.x1)) + .235f + i * .47f + (i ? .035f : 0));
          seat(t, p, {x, F, z}, A, L, D, one ? 3 : row[(ends_ + (front ? 2 : 0)) & 3][i], false);
        }
        ends_ += !one;
        if (one) {
          if (t.fine != K::FAR) Dig::face(t.m, {c.x0 + .06f, F + .36f, s * .72f}, {c.x1 - .06f, F + .36f, s * .72f}, {c.x1 - .06f, F + .16f, s * 1.06f}, {c.x0 + .06f, F + .16f, s * 1.06f}, {0, -.6f, -s}, p.plinth);
          continue;
        }
        t.m.st = p.plinth;  // on a dark box
        t.m.bbox({c.x0, F, s > 0 ? .61f : -1.10f}, {c.x1, F + .375f, s > 0 ? 1.10f : -.61f}, 8);
        if (t.fine == K::BODY) t.m.st = p.shell, t.m.bbox({w > 0 ? c.x0 - .028f : c.x1, F + .30f, s > 0 ? .62f : -1.10f}, {w > 0 ? c.x0 : c.x1 + .028f, F + .82f, s > 0 ? 1.10f : -.62f}, w > 0 ? 1 : 2);
        continue;
      }
      const float s = c.z0 + c.z1 > 0 ? 1.f : -1.f, D = c.x1 - c.x0, x = c.back > 0 ? c.x1 : c.x0;
      const int n = c.z1 - c.z0 > .6f ? 2 : 1, i = (c.x0 + c.x1) * .5f < 0, k = c.back < 0;
      const vec3 A{-(float)c.back, 0, 0}, L{0, 0, 1};
      if (t.tiny()) {
        const float z = s * (n > 1 ? .165f : .655f);
        if (n > 1) continue;
        std::vector<vec3> g;  // a grey ring to hold on to at the corner by the aisle
        for (int j = 0; j <= 10; j++) {
          const float a = TAU * j / 10;
          g.push_back(vec3{x - c.back * .02f, 2.165f + sinf(a) * .105f, z + cosf(a) * .042f});
        }
        t.bar(g, .017f, p.grip, 6);
        t.bar({{x - c.back * .02f, F + .92f, z}, {x - c.back * .02f, 2.07f, z}}, .020f, p.grip, 6);
        continue;
      }
      for (int j = 0; j < n; j++) seat(t, p, {x, F, s * (n > 1 ? .38f + j * .48f : .87f)}, A, L, D, n > 1 ? hue[i][k][j] : solo[k], true);
      // it hangs from the wall by a dark arm; two seats have a pole at their corner, with a long loop to hold on to
      const float z0 = s * (n > 1 ? .22f : .70f), z1 = s * 1.09f, y = F + .355f, m = x - c.back * .20f;
      if (t.fine != K::FAR) {
        for (float e : {-1.f, 1.f}) Dig::face(t.m, {m + e * .08f, y, z0}, {m + e * .08f, y, z1}, {m + e * .08f, y - .24f, z1}, {m + e * .08f, y - .08f, z0}, {e, 0, 0}, p.plinth);
        Dig::face(t.m, {m - .08f, y - .08f, z0}, {m + .08f, y - .08f, z0}, {m + .08f, y - .24f, z1}, {m - .08f, y - .24f, z1}, {0, -1, 0}, p.plinth);
      }
      if (n < 2) continue;
      const vec3 g{x - c.back * .02f, 0, s * .150f};
      auto up = [&](float y, float d = 0) { return g + vec3{0, y, -s * d}; };
      t.bar({up(t.fine == K::BODY ? F + .93f : F + .5f), up(CEIL)}, .017f, p.pole, 7);
      if (t.fine == K::BODY) t.bar({up(2.07f), up(2.12f, .055f), up(2.68f, .055f), up(2.73f)}, .015f, p.pole, 5);
    }
    for (int i = 0; i < 3; i++) {  // the poles in the middle: steel below, then a cage of three white strands
      const float c = q.door(i, front);
      if (!t.big()) continue;
      const bool fine = t.fine == K::BODY;
      t.bar({{c, F, 0}, {c, 1.70f, 0}}, .017f, p.foot, 8);
      t.bar({{c, 2.72f, 0}, {c, CEIL, 0}}, .019f, p.pole, 7);
      if (t.fine == K::FAR) {
        t.bar({{c, 1.70f, 0}, {c, 2.72f, 0}}, .035f, p.pole);
        continue;
      }
      for (int j = 0; j < 3; j++) {
        const vec3 r = yawDir(j * TAU / 3 + .3f) * .058f, at{c, 0, 0};
        t.bar({at + vec3{0, 1.69f, 0}, at + r + vec3{0, 1.76f, 0}, at + r + vec3{0, 2.66f, 0}, at + vec3{0, 2.73f, 0}}, .018f, p.pole, fine ? 6 : 4);
      }
      if (!fine) continue;
      t.m.st = p.steel;
      t.m.cyl({c, F, 0}, {c, F + .055f, 0}, .10f, .022f, 14, false);
    }
    if (t.fine == K::BODY)
      for (int i = 0; i < 2; i++)  // bent rails under the ceiling
        for (float s : {-1.f, 1.f}) {
          const float b = bay(i, front), z = s * .38f;
          t.bar({{b - .72f, CEIL, z}, {b - .70f, 2.99f, z}, {b - .62f, 2.95f, z}, {b + .62f, 2.95f, z}, {b + .70f, 2.99f, z}, {b + .72f, CEIL, z}}, .017f, p.pole, 6);
        }
    if (!t.tiny()) return;
    for (int i = 0; i < 3; i++) {  // small lamps before the doors, and an eye of glass
      const float c = q.door(i, front);
      for (int j = 0; j < 8; j++) t.disc({c - .72f + (j / 2) * .48f, CEIL - .003f, j & 1 ? .27f : -.27f}, {0, -1, 0}, .026f, p.glow, 7);
      t.m.st = p.strip;
      t.m.ball({c + .32f, CEIL, 0}, {.055f, .055f, .055f}, 8, 5);
    }
    for (float s : {-1.f, 1.f}) Dig::face(t.m, {-5.2f, CEIL - .002f, s * .445f}, {front ? 5.0f : 5.2f, CEIL - .002f, s * .445f}, {front ? 5.0f : 5.2f, CEIL - .002f, s * .465f}, {-5.2f, CEIL - .002f, s * .465f}, {0, -1, 0}, p.gear);  // where the air comes in
  }

  // ---- under the floor ----
  static void under_(K &t, const Mf19 &p, bool front) {
    const Finish cast = S(0x2c2f30, M_PLAIN, .65f), pale_ = S(0x484c4d, M_PLAIN, .6f), tread_ = S(0x6a655e, M_METAL, .4f, 0, .7f);
    for (float c : {front ? -5.35f : -5.f, front ? 4.80f : 5.f}) {
      const bool fine = t.fine == K::BODY;
      if (t.big()) {
        t.m.st = cast;
        t.m.bbox({c - .42f, .34f, -.78f}, {c + .42f, .74f, .78f}, 8);
        for (float s : {-1.f, 1.f}) {
          for (float x : {-1.f, 1.f}) TrainArt::wheel(t, {c + x, .42f, s * .79f}, .42f, .13f, s, tread_, cast, pale_);
          t.m.st = cast;
          if (t.fine == K::FAR) {
            t.m.bbox({c - 1.35f, .36f, s * .98f - .07f}, {c + 1.35f, .62f, s * .98f + .07f}, s > 0 ? 16 : 32);
            continue;
          }
          const vec3 a{0, 0, s * 1.04f}, d{0, 0, -s * .14f};  // the beam: over the axles, and low between them
          const vec2 up[] = {{-1.28f, .62f}, {-.72f, .74f}, {-.46f, .60f}, {.46f, .60f}, {.72f, .74f}, {1.28f, .62f}}, lo[] = {{-1.28f, .52f}, {-.72f, .52f}, {-.46f, .36f}, {.46f, .36f}, {.72f, .52f}, {1.28f, .52f}};
          for (int i = 0; i < 5; i++) {
            const vec3 u0{c + up[i].x, up[i].y, 0}, u1{c + up[i + 1].x, up[i + 1].y, 0}, l0{c + lo[i].x, lo[i].y, 0}, l1{c + lo[i + 1].x, lo[i + 1].y, 0};
            Dig::face(t.m, l0 + a, l1 + a, u1 + a, u0 + a, {0, 0, s}, pale_);
            Dig::face(t.m, u0 + a, u1 + a, u1 + a + d, u0 + a + d, {0, 1, 0}, cast);
          }
          for (float x : {-1.f, 1.f}) {  // the boxes at the ends of the axles, a coil spring on either side of each
            t.m.st = cast;
            t.m.cyl({c + x, .42f, s * .94f}, {c + x, .42f, s * 1.10f}, .150f, .135f, fine ? 12 : 8, false);
            t.disc({c + x, .42f, s * 1.10f}, {0, 0, s}, .135f, pale_, fine ? 12 : 8);
            if (!fine) continue;
            for (float e : {-.24f, .24f}) t.m.st = p.rubber, t.m.cyl({c + x + e, .40f, s * .99f}, {c + x + e, .56f, s * .99f}, .070f, .060f, 8, false);
          }
          t.m.st = cast;  // carries the shoe that slides on the third rail
          t.m.bbox({c - .62f, .27f, s * 1.08f - .03f}, {c + .62f, .35f, s * 1.08f + .03f}, s > 0 ? 16 : 32);
          t.m.st = p.rubber;  // the bellows the car rests on
          t.m.cyl({c, .60f, s * .92f}, {c, .84f, s * .92f}, .235f, .235f, fine ? 12 : 8, false);
        }
      } else
        for (float s : {-1.f, 1.f}) {
          t.m.st = S(0x7d7a73, M_METAL, .5f, 0, .6f);
          t.m.bbox({c - .15f, .275f, s * 1.20f - .06f}, {c + .15f, .305f, s * 1.20f + .06f});
          t.bar({{c - .62f, .80f, s * 1.05f}, {c - .20f, .50f, s * 1.08f}}, .030f, cast, 6);  // dampers
          t.bar({{c + .62f, .80f, s * 1.05f}, {c + .20f, .50f, s * 1.08f}}, .030f, cast, 6);
          t.bar({{c - 1.35f, .78f, s * 1.0f}, {c - .8f, .82f, s * 1.0f}, {c - .5f, .78f, s * 1.06f}}, .016f, p.rubber, 5);
          t.bar({{c + .5f, .78f, s * 1.06f}, {c + .8f, .82f, s * 1.0f}, {c + 1.35f, .78f, s * 1.0f}}, .016f, p.rubber, 5);
          for (float x : {-1.f, 1.f}) t.disc({c + x, .42f, s * 1.104f}, {0, 0, s}, .060f, S(0x8c8f90, M_METAL, .4f, 0, .5f), 8);
        }
    }
    if (!t.big()) return;
    static const float box[][4] = {{-3.30f, -1.95f, .50f, 1.04f}, {-1.85f, -.75f, .56f, 1.0f}, {-.62f, 1.20f, .48f, 1.05f}, {1.32f, 2.75f, .55f, 1.02f}};
    for (auto &b : box) {
      t.m.st = b[2] < .52f ? S(0x33363a, M_PLAIN, .6f) : cast;
      t.m.bbox({b[0], b[2], -b[3]}, {b[1], SILL, b[3]}, 8);
    }
  }

  // ---- the front ----
  static Cut glass() { return {-.795f, .795f, 2.10f, 2.925f, .065f}; }  // in parts of the mask's width
  static void head_(K &t, const Rolling &q, const Mf19 &p) {
    const bool fine = t.fine == K::BODY;
    const K::Surf fc = [](float z, float y) { return face(z, y); }, mk = [](float u, float y) { return face(u * across(0, y), y); };
    if (t.big()) {
      for (float s : {-1.f, 1.f}) {
        auto line_ = [&](int r, const std::vector<int> &k) {
          std::vector<vec3> o;
          for (int i : k) o.push_back(on(r, i, s));
          return o;
        };
        const auto k = knots(t.fine, 0), u = knots(t.fine, TOP);
        loft(t.m, line_(0, k), line_(1, k), p.blue);
        loft(t.m, line_(1, k), line_(2, k), p.blue);
        loft(t.m, line_(2, u), line_(3, u), p.blue);
        const K::Surf side = [s](float x, float y) { return cheek(x, y, s); }, back = [&side, s](float x, float y) { return side(x, y) - vec3{0, 0, s * .045f}; };
        // from the nose to the seam: the sides of the roof stay blue, in the middle a black box with grilles
        std::vector<vec3> d, e;
        for (int i = TOP; i < RN; i++) d.push_back(on(3, i, s));
        const vec2 end_[] = {{1.18f, HEAD}, {1.18f, 3.24f}, {1.11f, 3.31f}, {1.08f, 3.325f}, {.98f, 3.40f}, {.94f, 3.475f}, {.45f, 3.48f}, {0, 3.48f}};
        for (auto &v : end_) e.push_back({SEAM, v.y, s * v.x});
        loft(t.m, {d.begin(), d.begin() + 5}, {e.begin(), e.begin() + 5}, p.blue);
        loft(t.m, {d.begin() + 4, d.end()}, {e.begin() + 4, e.end()}, p.gear);
        if (fine && s > 0) {
          for (float x : {5.68f, 5.98f}) t.m.st = p.sunk, t.m.bbox({x - .006f, 3.476f, -.88f}, {x + .006f, 3.484f, .88f}, 4);
          for (float z : {-.66f, .66f})
            for (int j = 0; j < 7; j++) t.m.st = S(0x45474a, M_PLAIN, .5f), t.m.bbox({5.50f + j * .022f, 3.476f, z - .18f}, {5.508f + j * .022f, 3.486f, z + .18f}, 4 | 16 | 32);
        }
        const Cut door{DX0, DX1, F, 2.95f, .10f, 0, 0, 0}, pane_{DX0 + .15f, DX0 + .46f, 1.83f, 2.86f, .03f};
        t.round_ = 3;
        t.ys = t.fine == K::FAR ? std::vector<float>{1.29f, 1.73f} : std::vector<float>{1.05f, 1.24f, 1.29f, 1.42f, 1.62f, 1.73f, 2.05f, 2.6f, 2.9f};
        const std::vector<float> rows = t.ys;
        t.ub = t.fine == K::FAR ? std::vector<float>{} : std::vector<float>{6.05f};
        t.sheet(t.m, side, s, {SEAM, 6.70f, FOOT, HEAD}, p.side(), {door});
        t.ub.clear();
        Cut pale_{5, 6.86f, .5f, HEAD, fine ? .15f : t.fine == K::MID ? .12f : 0, 0, 0, 0};
        t.sheet(t.m, side, s, {6.70f, 6.86f, FOOT, 1.29f}, {{0, p.grey}});
        t.sheet(t.m, side, s, {6.70f, 6.86f, 1.29f, HEAD}, {{0, p.blue}}, {pale_.paint(p.white)});
        t.ys = {1.29f, 1.73f};
        if (t.fine != K::FAR) t.rim(t.m, side, s, door, {{0, 0}, {0, -.05f}}, p.sunk);
        t.sheet(t.m, back, s, door, p.side(), {pane_});
        t.fill(back, s, pane_, -.006f, S(0x101416, M_PLAIN, .06f));
        if (fine) {
          t.rim(t.m, back, s, pane_, {{.025f, .002f}, {0, .002f}}, p.rubber);
          t.fill(back, s, {pane_.x0, pane_.x1, 2.28f, 2.30f}, .003f, p.sunk);
          t.sheet(t.m, side, s, {q.cab + .03f, 6.70f, F, 3.05f}, {{0, S(0x86888a, M_PLAIN, .4f)}}, {}, -.09f, -s);  // the cab's own walls
        }
        t.run(SEAM, 6.70f, {{1.08f, SILL}, {1.09f, FOOT}}, s, -1, {p.sole});
        TrainArt::jamb(t, TrainMf19::skin(), SEAM, FOOT, HEAD, s, -1, p.rubber);
      }
      // the mask: one pane of black glass, clear where the driver looks out
      t.round_ = 3;
      t.ys.clear();
      for (int i : knots(t.fine, 0)) t.ys.push_back(ring(0)[i].y);
      t.ub = t.fine == K::FAR ? std::vector<float>{0} : t.fine == K::MID ? std::vector<float>{-.55f, 0, .55f} : std::vector<float>{-.72f, -.45f, -.2f, 0, .2f, .45f, .72f};
      t.sheet(t.m, mk, -1, {-1, 1, .91f, 3.365f}, {{0, p.mask}}, {glass()});
      t.glass(mk, -1, glass(), 0, S(0x0d1214, M_PANE, .04f, 0, .30f));
      if (t.fine != K::FAR) t.rim(t.m, mk, -1, glass(), {{0, 0}, {0, -.05f}}, p.mask);
      t.ub.clear();
      t.ys.clear();
      bumper(t, p);
      cab(t, q, p);
      return;
    }
    // small things on the mask: the seam under the glass and its flap, the wiper, two studs
    const Finish seam = S(0x2d3033, M_PLAIN, .3f);
    auto h = [&](float z, float y, float d) { return fc(z, y) + K::normal(fc, z, y, -1) * d; };
    auto line_ = [&](const std::vector<vec2> &q, float w) {
      for (size_t i = 0; i + 1 < q.size(); i++) {
        const vec2 d = norm(q[i + 1] - q[i]), n{-d.y * w, d.x * w};
        Dig::face(t.m, h(q[i].x + n.x, q[i].y + n.y, .003f), h(q[i + 1].x + n.x, q[i + 1].y + n.y, .003f), h(q[i + 1].x - n.x, q[i + 1].y - n.y, .003f), h(q[i].x - n.x, q[i].y - n.y, .003f), {1, 0, 0}, seam);
      }
    };
    line_({{-.93f, 2.00f}, {-.60f, 1.985f}, {-.25f, 1.97f}, {.25f, 1.97f}, {.60f, 1.985f}, {.93f, 2.00f}}, .004f);
    line_({{-.25f, 1.97f}, {-.20f, 1.77f}, {-.14f, 1.71f}, {.14f, 1.71f}, {.20f, 1.77f}, {.25f, 1.97f}}, .003f);
    line_({{-.80f, 1.26f}, {-.35f, 1.235f}, {.35f, 1.235f}, {.80f, 1.26f}}, .005f);
    for (float s : {-1.f, 1.f}) t.spot(fc, -1, s * .49f, 1.75f, .004f, .040f, S(0x1b1d1f, M_PLAIN, .25f), 12), t.spot(fc, -1, s * .49f, 1.75f, .007f, .020f, p.alu, 9);
    t.bar({h(-.06f, 1.82f, .02f), h(-.40f, 2.15f, .055f), h(-.75f, 2.49f, .040f)}, .013f, p.rubber, 5);
    t.bar({h(-.14f, 1.80f, .02f), h(-.46f, 2.11f, .055f), h(-.77f, 2.42f, .040f)}, .009f, p.rubber, 5);
    t.bar({h(-.75f, 2.08f, .018f), h(-.752f, 2.50f, .024f), h(-.75f, 2.98f, .018f)}, .013f, p.rubber, 5);
    t.spot(fc, -1, -.06f, 1.82f, .022f, .045f, p.rubber, 10);
    for (float s : {-1.f, 1.f}) {
      const K::Surf side = [s](float x, float y) { return cheek(x, y, s); };
      auto off = [&](float x, float y, float d) { return side(x, y) + vec3{0, 0, s * d}; };
      for (float x : {5.99f, 6.735f}) {  // rails in sunk pockets on both sides of the driver's door
        t.ys = {1.29f, 1.73f};
        t.fill(side, s, {x - .035f, x + .035f, 1.21f, 2.30f, .03f}, .003f, S(0x8f8d88, M_PLAIN, .4f));
        t.bar({off(x, 1.24f, .0f), off(x, 1.28f, .030f), off(x, 1.73f, .036f), off(x, 2.22f, .032f), off(x, 2.26f, 0)}, .013f, p.alu, 6);
      }
      t.plate(side, s, {DX0 + .04f, DX1 - .04f, 3.00f, 3.06f, .01f}, 0, .006f, p.sunk);
      t.fill(side, s, {SEAM - .006f, SEAM + .006f, FOOT, HEAD}, .003f, p.rubber);
      const vec3 a = off(5.71f, 1.10f, .006f), b = off(5.71f, 1.18f, .006f);
      K::pic(t.m, (a + b) * .5f, norm(side(5.8f, 1.14f) - side(5.6f, 1.14f)) * (s * .19f), (b - a) * .5f, unit[0], .4f);
    }
    // what hangs below: the coupler, a grey box, hoses
    t.m.st = S(0x5a5e60, M_PLAIN, .5f);
    t.m.bbox({6.62f, .50f, .76f}, {6.98f, .92f, 1.04f});
    t.m.bbox({6.72f, .62f, -1.0f}, {6.98f, .84f, -.62f});
    t.m.st = S(0x26282a, M_PLAIN, .6f);
    t.m.bbox({6.7f, .66f, -.13f}, {7.24f, .82f, .13f});
    t.m.cyl({7.24f, .74f, 0}, {7.34f, .74f, 0}, .085f, .070f, 10);
    t.disc({6.985f, .87f, -.55f}, {1, 0, 0}, .035f, S(0xb0231c, M_PLAIN, .25f, .03f), 9);
    t.m.st = S(0x2b2d2f, M_PLAIN, .4f);
    t.m.bbox({6.50f, .66f, -1.10f}, {6.68f, .86f, -1.02f});
    t.disc({6.55f, .76f, -1.103f}, {0, 0, -1}, .025f, S(0xd8b52c, M_PLAIN, .3f), 8), t.disc({6.62f, .76f, -1.103f}, {0, 0, -1}, .025f, S(0x15161a, M_PLAIN, .3f), 8);
    for (float s : {-1.f, 1.f}) {
      t.bar({{6.95f, .80f, s * .42f}, {7.10f, .62f, s * .46f}, {7.04f, .48f, s * .40f}, {6.86f, .46f, s * .34f}}, .022f, p.rubber, 6);
      t.bar({{6.95f, .86f, s * .60f}, {7.06f, .72f, s * .62f}, {6.98f, .60f, s * .58f}}, .016f, S(0xa3a5a6, M_METAL, .35f, 0, .6f), 5);
      for (float x : {6.12f, 6.50f}) t.bar({{x, .86f, s * 1.05f}, {x, .40f, s * 1.05f}}, .018f, S(0x484c4d, M_PLAIN, .6f), 4);  // the step
      for (float y : {.40f, .62f}) t.bar({{6.12f, y, s * 1.05f}, {6.50f, y, s * 1.05f}}, .020f, S(0x484c4d, M_PLAIN, .6f), 4);
    }
  }
  static void bumper(K &t, const Mf19 &p) {  // a block with three ribs like clapboards, bent back at its ends
    const Finish rib = S(0x111214, M_PLAIN, .20f), gap = S(0x050505, M_PLAIN, .6f);
    const float W = .74f;
    if (t.fine == K::FAR) {
      t.m.st = rib;
      t.m.bbox({6.95f, .86f, -.70f}, {7.30f, 1.14f, .70f}, 2);
    } else {
      std::vector<vec2> q{{-.13f, 1.160f}, {-.012f, 1.142f}};  // back and height, from above
      for (float y : {1.130f, 1.040f, .950f}) q.insert(q.end(), {{0, y}, {-.006f, y - .062f}, {-.030f, y - .070f}, {-.026f, y - .084f}});
      q.back() = {-.12f, .862f};
      auto at_ = [&](float z, vec2 v) { return vec3{7.335f - .13f * powf(fabsf(z), 5) - .03f * z * z + v.x, v.y, z * W}; };
      const float z[] = {-1, -.86f, -.55f, 0, .55f, .86f, 1};
      for (size_t k = 0; k + 1 < q.size(); k++) {
        const vec2 d = q[k + 1] - q[k];
        for (int i = 0; i < 6; i++) Dig::face(t.m, at_(z[i], q[k]), at_(z[i + 1], q[k]), at_(z[i + 1], q[k + 1]), at_(z[i], q[k + 1]), {-d.y, d.x, 0}, k > 3 && (k - 1) % 4 == 2 ? gap : rib);
        for (float e : {-1.f, 1.f}) {
          const vec3 a = at_(e, q[k]), b = at_(e, q[k + 1]);
          Dig::face(t.m, a, b, {7.05f, b.y, b.z}, {7.05f, a.y, a.z}, {0, 0, e}, rib);
        }
      }
    }
    t.m.st = p.gear;
    t.m.bbox({6.55f, .84f, -.80f}, {7.08f, 1.02f, .80f}, 0);
    t.m.bbox({6.45f, .60f, -.55f}, {6.95f, .90f, .55f}, 8);
  }
  static void cab(K &t, const Rolling &q, const Mf19 &p) {  // the driver's place, and the dark blue wall towards the passengers
    const TrainSkin &k = TrainMf19::skin();
    const float x = q.cab;
    const Finish grey_ = S(0x9b9d9c, M_PLAIN, .4f), desk = S(0x2b2e32, M_PLAIN, .45f);
    const Cut pane_{-.14f, .14f, 1.95f, 2.70f, .06f};
    t.ub.clear();
    t.ys = {1.73f, 2.5f};
    for (float to : {-1.f, 1.f}) {
      const K::Surf s = [&k, x, to](float u, float y) { return vec3{x + (to > 0 ? .03f : 0), y, u * (k.at(y) - .08f)}; };
      t.sheet(t.m, s, -to, {-1, 1, F, CEIL + .02f}, {{0, to > 0 ? grey_ : p.wall}}, {pane_});
      if (to > 0) continue;
      t.glass(s, 1, pane_, -.01f, S(0x0c0f10, M_PANE, .06f, 0, .75f));
      if (t.fine != K::BODY) continue;
      t.rim(t.m, s, 1, {-.30f, .30f, F + .02f, 2.96f, .05f}, {{.008f, .003f}, {0, .003f}}, p.rubber);
      t.rim(t.m, s, 1, pane_, {{.035f, .004f}, {0, .004f}, {0, -.03f}}, S(0xc9c7c2, M_PLAIN, .2f));
      for (float e : {-1.f, 1.f}) {
        K::pic(t.m, {x - .008f, 2.30f, e * .66f}, {0, 0, .16f}, {0, .17f, 0}, TrainSigns::map, .3f);
        if (e < 0) K::pic(t.m, {x - .008f, 2.72f, e * .66f}, {0, 0, .24f}, {0, .075f, 0}, crowd, .2f, .10f);  // a screen
        t.bar({{x, F + .25f, e * .36f}, {x - .06f, F + .29f, e * .36f}, {x - .06f, F + 1.62f, e * .36f}, {x, F + 1.66f, e * .36f}}, .015f, p.pole, 6);
      }
    }
    t.ys.clear();
    auto wide = [](float x, float y) { const float e = FACE - across(2, y, true); return (x < e ? lerp(TrainMf19::skin().at(y), across(2, y), sat((x - SEAM) / (e - SEAM))) : lerp(across(2, y), across(1, y), sat((x - e) / .2f))) - .06f; };  // what room there is between the walls
    auto slab = [&](float a, float b, float y0, float y1, vec3 n, Finish f) { Dig::face(t.m, {a, y0, -wide(a, y0)}, {a, y0, wide(a, y0)}, {b, y1, wide(b, y1)}, {b, y1, -wide(b, y1)}, n, f); };
    if (t.fine != K::FAR) slab(x, 6.70f, 3.10f, 3.10f, {0, -1, 0}, grey_);
    slab(6.74f, 6.74f + .001f, F, 1.80f, {-1, 0, 0}, desk);
    slab(6.74f, 7.02f, 1.80f, 1.86f, {0, 1, 0}, desk);
    if (t.fine != K::BODY) return;
    slab(x, 6.74f, F, F, {0, 1, 0}, S(0x2f3133, M_RUBBER, .7f));
    Dig::face(t.m, {6.90f, 1.84f, -.55f}, {6.90f, 1.84f, .55f}, {7.04f, 2.05f, .52f}, {7.04f, 2.05f, -.52f}, {-1, .7f, 0}, S(0x1b1d1f, M_PLAIN, .4f));
    K::pic(t.m, {6.965f, 1.948f, 0}, {0, 0, .36f}, {.052f, .078f, 0}, TrainSigns::desk, .3f, .16f);
    t.bar({{6.86f, 1.82f, .42f}, {6.83f, 1.93f, .42f}}, .014f, p.steel, 6);
    for (int i = 0; i < 6; i++) t.disc({6.83f, 1.822f, -.70f + i * .07f}, {0, 1, 0}, .016f, S(i % 3 ? 0xd8dadc : 0x3fae5a, M_PLAIN, .3f), 7);
    const Finish cloth_ = S(0x24272b, M_CLOTH, .85f);
    t.m.st = cloth_;
    t.m.box({6.30f, F + .50f, 0}, {.22f, .05f, .23f});
    t.m.box({6.09f, F + .85f, 0}, {.045f, .32f, .22f});
    t.m.st = p.steel;
    t.m.cyl({6.30f, F, 0}, {6.30f, F + .46f, 0}, .05f, .04f, 8);
    t.m.st = grey_;  // a cupboard behind him
    t.m.bbox({x + .04f, F, .42f}, {x + .40f, 2.25f, 1.0f});
  }

  // ---- doors and lamps ----
  static void leaf(K &t, const Rolling &q, float d) {  // one leaf on the right side, its closing edge at 0
    const Mf19 p(q.look);
    const TrainSkin &k = TrainMf19::skin();
    const float D = q.dw - .006f, y0 = F, y1 = HEAD - .004f, T = .042f;
    if (t.fine == K::BODY) t.round_ = 2;  // there are twelve in a car
    const K::Surf o = [&](float x, float y) { return vec3{x, y, k.at(y) + .020f}; };
    const Cut all{std::min(0.f, d * D), std::max(0.f, d * D), y0, y1}, win{std::min(d * .20f, d * .73f), std::max(d * .20f, d * .73f), 1.82f, 2.86f, .09f};
    if (t.big()) {
      t.ys = t.fine == K::FAR ? std::vector<float>{1.29f} : std::vector<float>{1.29f, 1.73f};
      Cut pill{-.10f, .10f, 1.92f, 2.81f, t.fine == K::FAR ? 0 : .098f};
      t.sheet(t.m, o, 1, all, p.side(), {win, pill.paint(p.blue)});
      const float rim = t.fine == K::FAR ? 0 : .040f;
      if (rim > 0) t.rim(t.m, o, 1, win, {{0, .001f}, {-rim, .001f}}, p.mask);
      t.glass(o, 1, win.grow(-rim), -.004f, p.pane);
      if (t.fine != K::FAR) t.rim(t.m, o, 1, win.grow(-rim), {{0, 0}, {0, -T}}, p.door_);
      const float r = d * .0275f;
      t.fill(o, 1, {std::min(0.f, r), std::max(0.f, r), y0, y1}, .004f, p.rubber);  // the rubber along the edge
      t.sheet(t.m, o, 1, all, {{0, p.door_}}, {win.grow(-rim)}, -T, -1);
      if (t.fine == K::FAR) return;
      for (float x : {0.f, d * D})
        for (int j = 0; j < 3; j++) {
          const float y[] = {y0, 1.29f, 1.73f, y1};
          Dig::face(t.m, o(x, y[j]), o(x, y[j]) - vec3{0, 0, T}, o(x, y[j + 1]) - vec3{0, 0, T}, o(x, y[j + 1]), {x == 0 ? -d : d, 0, 0}, p.rubber);
        }
      return;
    }
    // two small plates beside the edge; what is written on the doors lies on both leaves
    t.ys = {1.29f, 1.73f};
    t.round_ = 1;
    t.plate(o, 1, {std::min(d * .045f, d * .066f), std::max(d * .045f, d * .066f), 1.79f, 1.90f}, 0, .006f, p.sunk);
    const float y = 1.60f, m = lerp(says.x, says.z, 120 / 344.f), px = .00250f;  // the gap between the two words is the gap between the leaves
    const vec3 u = (o(0, y + 28 * px) - o(0, y - 28 * px)) * .5f;
    if (d < 0) K::pic(t.m, o(-60 * px - .030f, y) + vec3{0, 0, .004f}, {60 * px, 0, 0}, u, {says.x, says.y, m, says.w}, .3f);
    else {
      K::pic(t.m, o(112 * px + .034f, y) + vec3{0, 0, .004f}, {112 * px, 0, 0}, u, {m, says.y, says.z, says.w}, .3f);
      K::pic(t.m, o(.725f, y) + vec3{0, 0, .004f}, {.125f, 0, 0}, (o(0, y + .125f) - o(0, y - .125f)) * .5f, square[p.look], .3f);
    }
    const vec3 c = o(d * .63f, 2.06f), v = (o(0, 2.15f) - o(0, 1.97f)) * .5f;
    if (d > 0) K::pic(t.m, c + vec3{0, 0, .0035f}, {.06f, 0, 0}, v, mark, .4f);
    K::pic(t.m, c - vec3{0, 0, .010f}, {-.06f, 0, 0}, v, mark, .4f);
  }
  static void lamps(MB &m, const Rolling &q, bool tail) {
    MB none(m.out);
    K t(m, none, K::BODY);
    const K::Surf o = [](float z, float y) { return face(z, y); };
    auto line_ = [&](const std::vector<vec2> &q, Finish f, float off) {  // a band of light on the glass, .05 wide
      m.st = f;
      for (size_t i = 0; i + 1 < q.size(); i++) {
        vec3 p[4], n[4];
        for (int e = 0; e < 2; e++) {
          const size_t j = i + e;
          const vec2 d = norm(q[std::min(j + 1, q.size() - 1)] - q[j ? j - 1 : 0]), r{-d.y * .025f, d.x * .025f};
          const vec3 g = K::normal(o, q[j].x, q[j].y, -1);
          p[e ? 1 : 0] = o(q[j].x + r.x, q[j].y + r.y) + g * off, p[e ? 2 : 3] = o(q[j].x - r.x, q[j].y - r.y) + g * off;
          n[e ? 1 : 0] = n[e ? 2 : 3] = g;
        }
        if (dot(cross(p[1] - p[0], p[2] - p[0]), n[0]) < 0) std::swap(p[1], p[3]), std::swap(n[1], n[3]);
        const vec2 u[4] = {{0, 0}, {.1f, 0}, {.1f, .1f}, {0, .1f}};
        K::quad4(m, p, n, u);
      }
    };
    const Finish soft = S(tail ? 0xf0180e : 0xf6fbff, M_GLOW, .3f, tail ? .16f : .42f), hard = S(tail ? 0xff2a18 : 0xffffff, M_GLOW, .3f, tail ? .34f : .85f);
    std::vector<vec2> u;
    for (float s : {-1.f, 1.f}) {
      line_({{s * .862f, 2.075f}, {s * .866f, 2.45f}, {s * .860f, 2.86f}, {s * .840f, 2.95f}, {s * .775f, 3.05f}, {s * .670f, 3.165f}}, soft, .006f);
      std::vector<vec2> a{{s * .845f, 1.94f}, {s * .828f, 1.78f}, {s * .802f, 1.62f}};
      for (int i = 0; i <= 5; i++) {
        const float g = PI * .5f * i / 5;
        a.push_back({s * (.60f + .185f * cosf(g)), 1.57f - .18f * sinf(g)});
      }
      for (float z : {.42f, .22f, 0.f})
        if (z > 0 || s < 0) a.push_back({s * z, 1.39f});  // the pane bulges between them
      if (s > 0) std::reverse(a.begin(), a.end());
      u.insert(u.end(), a.begin(), a.end());
      line_({{s * .845f, 1.94f}, {s * .832f, 1.82f}}, hard, .010f);  // the lamps proper
    }
    line_(u, soft, .006f);
  }
  static void put(MB &m, float z, float y, float a, float b, float off, vec4 uv, float em) {  // a picture on the face
    if (uv.z == 0) return;
    const K::Surf o = [](float z, float y) { return face(z, y); };
    const vec3 c = o(z, y) + K::normal(o, z, y, -1) * off, up = norm(o(z, y + .05f) - o(z, y - .05f)) * b, r = norm(o(z - .05f, y) - o(z + .05f, y)) * a;
    K::pic(m, c, r, up, uv, .3f, em);
  }
  static void sign(MB &m, const Rolling &q, int line, int way) {
    if ((size_t)line >= words.size()) return;
    const Words &w = words[line];
    for (int i = 0; i < 4; i++) {  // in four pieces, for the pane is not flat
      const float a = i / 4.f, b = (i + 1) / 4.f;
      put(m, .4975f - .995f * (a + b) * .5f, 3.095f, .1245f, .115f, .004f, {lerp(w.sign[way].x, w.sign[way].z, a), w.sign[way].y, lerp(w.sign[way].x, w.sign[way].z, b), w.sign[way].w}, .60f);
    }
    put(m, .62f, 1.875f, .115f, .058f, .004f, w.no[way], .02f);
    put(m, .35f, 1.58f, .09f, .09f, .004f, tram, .02f);
    if ((size_t)line >= TrainSigns::ring.size()) return;
    put(m, -.35f, 1.57f, .10f, .10f, .004f, w.ring, .02f);  // white here
    for (float s : {-1.f, 1.f}) {  // behind the driver's door
      auto on_ = [&](float y0, float y1, float w, vec4 uv) {
        const vec3 a = cheek(5.71f, y0, s), b = cheek(5.71f, y1, s), f = norm(cheek(5.8f, 2.4f, s) - cheek(5.6f, 2.4f, s));
        K::pic(m, (a + b) * .5f + vec3{0, 0, s * .005f}, f * (s * w), (b - a) * .5f, uv, .3f);
      };
      on_(2.49f, 2.85f, .175f, tram);
      on_(2.02f, 2.26f, .118f, TrainSigns::ring[line]);
    }
  }
  static constexpr float MAPW = .93f;
  static vec3 screen(float s, float t, float lift) {  // on the black band, t from 0 at its foot to 1
    const vec2 a{.68f, 2.930f}, b{.50f, 3.12f}, p = a + (b - a) * t, d = norm(b - a);
    return {0, p.y - fabsf(d.x) * lift, s * (p.x - d.y * lift)};
  }
  static void strips(MB &m, const Rolling &q, vec4 map, int line) {  // over each door a long screen with the line and its stops
    for (float s : {-1.f, 1.f})
      for (int i = 0; i < q.doors; i++) {
        const vec3 a = screen(s, .10f, .006f), b = screen(s, .90f, .006f), r{-s * 2 * MAPW, 0, 0}, p = a + vec3{q.door(i) + s * MAPW, 0, 0};
        m.st = S(0xffffff, M_SIGN, .3f, .30f);
        m.quadUV(p, p + r, p + r + (b - a), p + (b - a), map);
      }
  }
  // The small screens name the next stop, on the long ones a lamp blinks where the train is; the bars over the doors turn orange before they close. X: the car.
  static void live(MB &m, const Rolling &q, vec4 name, const MetroLine &l, int to, float since, float time) {
    const bool warn = since > MetroLine::TONE && since < MetroLine::SHUT + MetroLine::SHUTS;
    auto show = [&](vec3 lo, vec3 up, vec3 r) {  // a yellow head over the name
      K::pic(m, lo + up * .36f, r, up * .36f, name, .25f, .26f);
      K::pic(m, lo + up * .86f, r, up * .14f, next[since >= 0], .25f, .26f);
    };
    for (float s : {-1.f, 1.f}) {
      const vec3 lo = screen(s, .10f, .006f), up = screen(s, .92f, .006f) - lo;
      for (int i = 0; i + 1 < q.doors; i++) show(lo + vec3{(q.door(i) + q.door(i + 1)) * .5f, 0, 0}, up, {-s * .31f, 0, 0});
      if (!warn) continue;
      m.st = S(0xff8a1e, M_GLOW, .4f, .40f);
      for (int i = 0; i < q.doors; i++) {
        const vec3 a{q.door(i), 2.900f, s * 1.020f}, r{.95f, 0, 0}, w{0, 0, .027f};
        m.quad(a - r - w, a + r - w, a + r + w, a - r + w);
      }
    }
    std::vector<int> on;  // as in MetroSigns::stops
    for (int j = 0; j < (int)l.stop.size(); j++)
      if (l.stop[j].pair < 0 || l.stop[j].pair > j) on.push_back(l.stop[j].station);
    const int n = (int)on.size(), at_ = (int)(std::find(on.begin(), on.end(), l.stop[to].station) - on.begin());
    if (at_ >= n || fmodf(time, 1.f) > .6f) return;
    const float a0 = n > 7 ? .110f : .140f, a1 = n > 7 ? .910f : .940f, y = n > 7 ? .17f : .34f;
    m.st = S(0xe03a1e, M_GLOW, .4f, .45f);
    for (float s : {-1.f, 1.f}) {
      const vec3 lo = screen(s, .10f, .010f), up = screen(s, .90f, .010f) - lo, r{-s * .010f, 0, 0}, h = norm(up) * .010f;
      for (int i = 0; i < q.doors; i++) {
        const vec3 p = lo + up * y + vec3{q.door(i) + s * (MAPW - 2 * MAPW * lerp(a0, a1, at_ / std::max(1.f, n - 1.f))), 0, 0};
        m.quad(p - r - h, p + r - h, p + r + h, p - r + h);
      }
    }
  }
  // Between two cars: folds as wide and as high as the body, others round the way through, two plates on the floor. ea, en: how far the ends of the two cars are from their middles.
  // name: of the next stop, for the wide screens over the way through; since: how long the train has stood, or -1.
  static void bellows(MB &b, const CarPose &a, const CarPose &n, float ea, float en, float d, vec4 name, float since) {
    if (d < 14)
      for (float w : {-1.f, 1.f}) {
        const CarPose &P = w < 0 ? a : n;
        const vec3 mid{w * ((w < 0 ? ea : en) - .190f), 3.090f, 0}, O = P.at({0, 0, 0}), r = P.at({0, 0, w}) - O, up = P.at({-w * .070f, .029f, 0}) - O;
        K::pic(b, P.at(mid) - r * .29f, r * .13f, up * .92f, next[since >= 0], .25f, .26f);
        K::pic(b, P.at(mid) + r * .13f, r * .28f, up * .92f, name, .25f, .26f);
      }
    const int N = d < 12 ? 17 : d < 22 ? 9 : 5;
    const Finish dark_ = S(0x18191a, M_RUBBER, .7f), pale_ = S(0x303133, M_RUBBER, .5f), metal = S(0xb0b1b0, M_METAL, .35f, 0, .6f);
    auto at = [&](vec2 p, float t) { return lerp(a.at({-ea, p.y, p.x}), n.at({en, p.y, p.x}), t); };
    auto tube = [&](const std::vector<vec2> &p, const std::vector<vec2> &o, float to) {
      for (int j = 0; j < N; j++)
        for (size_t e = 0; e + 1 < p.size(); e++) {
          const float t0 = (float)j / N, t1 = (j + 1.f) / N;
          const auto &u = j & 1 ? o : p, &v = j & 1 ? p : o;
          const vec2 m = ((p[e] + p[e + 1]) * .5f - vec2{0, 2.1f}) * to;
          Dig::face(b, at(u[e], t0), at(u[e + 1], t0), at(v[e + 1], t1), at(v[e], t1), a.at(vec3{0, m.y, m.x}) - a.p, j & 1 ? pale_ : dark_);
        }
    };
    static const float Y[] = {.88f, 1.29f, 1.75f, 2.86f, 3.20f, 3.36f, 3.44f};
    std::vector<vec2> p, o;
    for (int e = 0; e < 14; e++) {
      const float y = Y[e < 7 ? e : 13 - e], s = e < 7 ? 1.f : -1.f, z = half(y);
      p.push_back({s * (z - .005f), y}), o.push_back({s * (z - .065f), y - (y > 3 ? .05f : 0)});
    }
    tube(p, o, 1);
    p.clear(), o.clear();
    for (float g : {0.f, .055f})
      for (int e = 0; e < 16; e++) {
        const int h = e < 8 ? e : 15 - e;
        const float s = e < 8 ? 1.f : -1.f, t = PI * .5f * std::max(0, h - 4) / 3, y = h < 4 ? (h == 0 ? F - .02f : h == 1 ? 1.25f : h == 2 ? 1.62f : 2.1f) : 2.59f + .38f * sinf(t), z = h < 4 ? open(y) : .81f - .30f * (1 - cosf(t));
        (g > 0 ? o : p).push_back({s * (z + g), y + (h > 5 ? g : 0)});
      }
    tube(p, o, -1);
    const float W = .66f;
    for (int j = 0; j < 2; j++) {
      const float t0 = j ? .52f : .06f, t1 = j ? .94f : .48f, y = F + .004f;
      b.st = S(0xffffff, M_SIGN, .35f);
      b.quadUV(at({-W, y}, t0), at({W, y}, t0), at({W, y}, t1), at({-W, y}, t1), tread);
      for (float t : {t0 - .06f, t1}) Dig::face(b, at({-W, y}, t), at({W, y}, t), at({W, y}, t + .06f), at({-W, y}, t + .06f), {0, 1, 0}, metal);
    }
    Dig::face(b, at({-W, F - .01f}, 0), at({W, F - .01f}, 0), at({W, F - .01f}, 1), at({-W, F - .01f}, 1), {0, 1, 0}, metal);
  }
};

const TrainSkin &TrainMf19::skin() {
  static const TrainSkin o{{{.85f, 1.10f}, {1.00f, 1.135f}, {1.29f, 1.205f}, {1.73f, 1.225f}, {3.18f, 1.180f}, {3.24f, 1.180f}, {3.31f, 1.110f}, {3.40f, .980f}, {3.48f, .920f}}, .095f};
  return o;
}
std::vector<vec2> TrainMf19::band() { return {{.68f, 2.930f}, {.50f, 3.12f}}; }
void TrainMf19::car(TrainKit &t, const Rolling &q, bool front) { Mf19::car(t, q, front); }
void TrainMf19::leaf(TrainKit &t, const Rolling &q, float d) { Mf19::leaf(t, q, d); }
void TrainMf19::lamps(MB &m, const Rolling &q, bool tail) { Mf19::lamps(m, q, tail); }
void TrainMf19::sign(MB &m, const Rolling &q, int line, int way) { Mf19::sign(m, q, line, way); }
void TrainMf19::strips(MB &m, const Rolling &q, vec4 map, int line) { Mf19::strips(m, q, map, line); }
void TrainMf19::live(MB &m, const Rolling &q, vec4 name, const MetroLine &l, int to, float since, float time) { Mf19::live(m, q, name, l, to, since, time); }
void TrainMf19::bellows(MB &b, const CarPose &a, const CarPose &n, float ea, float en, float d, vec4 name, float since) { Mf19::bellows(b, a, n, ea, en, d, name, since); }
const std::vector<MetroNow::Seat> &MetroNow::seats19(bool cab) {
  static const std::vector<Seat> all[2] = {Mf19::bench(false), Mf19::bench(true)};
  return all[cab];
}
