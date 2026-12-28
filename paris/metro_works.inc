// ============================================================================
//  THE METRO OF PARIS: WORKS OF ART AND ORNAMENTS IN ITS PLATFORM HALLS
//     Statues, pictures on tiles, columns, nets. What hangs in the real halls
//     is only suggested, with shapes and drawings of our own. Included by
//     metro_looks.inc, whose codes and tools they use.
// ============================================================================
void LookArt::more(const std::function<void(vec4 &, int, int, const std::function<void(Paint &)> &)> &add) {
  add(spots, 512, 26, [](Paint &p) {  // the underside of the cornice
    p.all(0x121214);
    for (int i = 0; i < 5; i++) p.fill(0x4a4338, i * 102.4f + 24, 3, 54, 20), p.fill(0xffe9c0, i * 102.4f + 30, 6, 42, 14), p.fill(0xfffaf0, i * 102.4f + 38, 9, 26, 8);
  });
  add(memorial, 730, 290, [](Paint &p) {  // the arena for cycling that stood near Bir-Hakeim, people before it in grey, and what happened there in July 1942
    p.all(0xe9dfc6);
    Rng r(1942);
    for (int y = 0; y < 120; y++) p.fill(Kit::hex(lerp(vec3{.90f, .87f, .78f}, vec3{.80f, .80f, .77f}, y / 119.f)), 0, 170 + y, 470, 1.2f);
    p.fill(0xd8caa6, 0, 92, 452, 118), p.fill(0xb9ab8a, 0, 206, 452, 6), p.fill(0xc9ba96, 0, 160, 452, 3);  // its long front
    for (int i = 0; i < 15; i++) p.fill(0x9c9179, 9 + i * 30.f, 168, 17, 30), p.fill(0x7f7666, 11 + i * 30.f, 170, 13, 26), p.fill(0xa79b80, 7 + i * 30.f, 98, 21, 52);
    p.fill(0xcdbf9b, 170, 210, 112, 26), p.fill(0xb9ab8a, 166, 234, 120, 5);
    for (int row = 3; row >= 0; row--)  // those behind first, paler
      for (float x = r.r(-8, 12); x < 455; x += r.r(15, 24)) {
        const float h = r.r(52, 70) * (r.chance(.25f) ? .68f : 1), y = 14 + row * 21.f, g = .17f + row * .10f + r.r(-.03f, .05f), w = h * .17f;
        const unsigned coat = Kit::hex(vec3{g, g, g * .98f}), skin = Kit::hex(vec3{1, .98f, .94f} * (.62f + row * .05f));
        p.poly(coat, {{x - w * 1.25f, y - 16}, {x + w * 1.25f, y - 16}, {x + w * .85f, y + h * .74f}, {x - w * .85f, y + h * .74f}}), p.disc(skin, x, y + h * .87f, h * .095f);
        r.chance(.6f) ? p.fill(coat, x - h * .11f, y + h * .91f, h * .22f, h * .07f) : p.disc(coat, x, y + h * .93f, h * .09f);
      }
    std::vector<vec2> f{{730, 0}, {730, 290}};  // a field of dark blue with a bowed edge
    for (int i = 0; i <= 14; i++) f.push_back({430 + 44 * sinf(PI * i / 14.f), 290 - 290 * i / 14.f});
    p.poly(0x263954, f);
    const char *const say[] = {"16 AND 17 JULY 1942", "In memory of the 13,000 Jewish", "men, women and children arrested", "in Paris and its suburbs.", "Over 8,000 of them, half of them", "children, were held in the arena that", "stood near here, and then sent", "to the camps.", "LET US NEVER FORGET"};
    const float at[] = {258, 222, 201, 180, 149, 128, 107, 86, 44};
    for (int i = 0; i < 9; i++) p.text(say[i], F_HELV, i == 0 ? 21 : i == 8 ? 17 : 14.5f, 606, at[i], i == 0 || i == 8 ? 0xf4ecd8 : 0xd9dde4, 226);
    p.fill(0xb9a878, 496, 66, 220, 1.5f);
  });
  add(holes, 40, 96, [](Paint &p) {  // a side of a drum
    p.all(0x141416), p.fill(0x3a3a3e, 0, 90, 40, 6);
    Rng r(3);
    for (int i = 0; i < 9; i++) p.disc(0xffd070, r.r(4, 36), 10 + i * 8.6f, 1.5f);
  });
  add(arch, 224, 280, [](Paint &p) {  // a niche with a round head, lit from above
    p.all(0x101012);
    for (int y = 0; y < 260; y++) {  // upright to the spring of the arch, and round above it
      auto half = [&](float r) { return y < 172 ? r : sqrtf(std::max(0.f, r * r - (y - 172.f) * (y - 172.f))); };
      const float a = half(88), b = half(81);
      if (a > 0) p.fill(0x3a2f22, 112 - a, y, 2 * a, 1.2f);
      if (b > 0) p.fill(Kit::hex(lerp(vec3{.30f, .22f, .13f}, vec3{1, .86f, .62f}, powf(y / 259.f, 1.5f))), 112 - b, y, 2 * b, 1.2f);
    }
  });
  add(stele, 128, 300, [](Paint &p) {  // two figures under the round top, and below them line after line of small wedges
    p.all(0x35363a);
    Rng r(1754);
    p.fill(0x55575c, 10, 196, 108, 3), p.fill(0x6a6c72, 80, 200, 26, 34), p.fill(0x6a6c72, 84, 232, 18, 26), p.disc(0x7a7c82, 90, 266, 8), p.poly(0x7a7c82, {{74, 250}, {98, 246}, {98, 252}, {74, 256}});
    p.poly(0x6a6c72, {{30, 200}, {54, 200}, {48, 256}, {36, 256}}), p.disc(0x7a7c82, 42, 266, 8), p.poly(0x7a7c82, {{46, 246}, {62, 256}, {60, 260}, {44, 252}});
    for (int y = 0; y < 24; y++)
      for (float x = 12; x < 114; x += r.r(3.5f, 7)) {
        const float Y = 8 + y * 7.8f;
        p.fill(0x8d8f95, x, Y, r.chance(.5f) ? 1.2f : 3.2f, r.r(1.5f, 4.6f), .8f);
      }
    for (int y = 0; y <= 24; y++) p.fill(0x222327, 10, 5 + y * 7.8f, 108, 1, .8f);
  });
  static const unsigned coat[] = {0x3b5fa8, 0x6a4e9c, 0x2f4a86, 0x8a6bb4, 0x4f7fc0, 0x574088, 0x9c3a44, 0xd7c08a}, face[] = {0xf0d9c0, 0xe8c8a8, 0xf4e2cc, 0xd9b08c};
  for (int i = 0; i < 3; i++)
    add(mural[i], 900, 290, [i](Paint &p) {  // a crowd of 1789 on its way, and the houses it passes
      p.all(0xe4d3b5);
      Rng r(1789 + i * 7);
      for (float x = r.r(0, 40); x < 900; x += r.r(74, 120)) {  // house fronts in thin lines
        const float w = r.r(60, 100), h = r.r(150, 250);
        p.fill(r.chance(.5f) ? 0xefe4cc : 0xd9c6a2, x, 60, w, h), p.fill(0xb49a72, x, 60 + h, w, 3), p.fill(0xb49a72, x, 60, 2, h);
        for (float y = 110; y < 50 + h; y += 34)
          for (float a = 10; a < w - 14; a += 24) p.fill(0x9a8a78, x + a, y, 11, 19), p.fill(0xf6efdf, x + a + 1.5f, y + 1.5f, 8, 16);
      }
      if (i == 1) {  // the towers of a fortress, one of them already coming down
        for (int k = 0; k < 4; k++) {
          const float x = 520 + k * 84.f, h = k == 2 ? 120.f : 178.f;
          p.fill(0xa89c8c, x, 60, 60, h), p.fill(0x8d8172, x + 44, 60, 16, h), p.fill(0x6a6056, x + 24, 130, 8, 22);
          for (int q = 0; q < 4 && k != 2; q++) p.fill(0xa89c8c, x + q * 16.f, 60 + h, 10, 12);
          if (k == 2)
            for (int q = 0; q < 14; q++) p.fill(0x9a8e7e, x + r.r(-20, 70), r.r(180, 262), r.r(5, 13), r.r(4, 10));
        }
        p.poly(0xe8a23a, {{470, 60}, {486, 130}, {500, 90}, {512, 150}, {526, 60}}), p.poly(0xd9442c, {{480, 60}, {492, 108}, {506, 66}});
      }
      for (int row = 2; row >= 0; row--)  // people, those behind first
        for (float x = r.r(-10, 20); x < 910; x += r.r(26, 40)) {
          const float b = 14 + row * 26.f, s = 1.12f - row * .12f, h = r.r(92, 108) * s;
          const unsigned c = coat[r.i(8)];
          p.poly(c, {{x - 13 * s, b}, {x + 13 * s, b}, {x + 10 * s, b + h * .72f}, {x - 10 * s, b + h * .72f}});
          p.poly(Kit::hex(rgb(c) * .72f), {{x + 2, b}, {x + 13 * s, b}, {x + 10 * s, b + h * .72f}, {x + 4, b + h * .72f}});
          if (row < 2) p.fill(0xf4efe2, x - 3 * s, b + h * .42f, 6 * s, h * .28f);
          p.disc(face[r.i(4)], x, b + h * .86f, 9.5f * s, 11.5f * s);
          p.fill(0x3a2c28, x - 4 * s, b + h * .88f, 2, 2), p.fill(0x3a2c28, x + 3 * s, b + h * .88f, 2, 2);
          const int hat = r.i(4);
          if (hat == 0) p.poly(0x23242c, {{x - 16 * s, b + h * .94f}, {x + 16 * s, b + h * .94f}, {x, b + h * 1.06f}});
          if (hat == 1) p.poly(0xc0342c, {{x - 10 * s, b + h * .92f}, {x + 10 * s, b + h * .92f}, {x + 6 * s, b + h * 1.06f}, {x - 6 * s, b + h * 1.02f}}), p.disc(0x2f5cc0, x + 6 * s, b + h * .96f, 3);
          if (hat == 2) p.disc(0xf4efe2, x, b + h * .95f, 11 * s, 7 * s);
          if (hat == 3) p.disc(0x5f86c8, x, b + h * .96f, 11 * s, 8 * s), p.disc(0x5f86c8, x - 9 * s, b + h * .84f, 4 * s, 9 * s);
          if (r.chance(.45f)) {  // an arm stretched out, or something carried high
            const float to = r.chance(.5f) ? 1.f : -1.f, hx = x + to * r.r(18, 30) * s, hy = b + h * r.r(.80f, 1.22f);
            p.line(c, x + to * 8 * s, b + h * .64f, hx, hy, 6 * s), p.disc(face[r.i(4)], hx, hy, 3.6f * s);
            if (r.chance(.4f)) p.line(0x6a4c2c, hx, hy - 20, hx, hy + 46, 2.4f), p.poly(0xb8bcc2, {{hx - 3, hy + 44}, {hx + 3, hy + 44}, {hx, hy + 58}});
          }
        }
      for (int k = 0; k < 2; k++) {  // a long ribbon carried along over their heads, with a pale badge on it
        std::vector<vec2> q;
        for (int j = 0; j <= 30; j++) q.push_back({j * 30.f, 196 + k * 7 + 16 * sinf(j * .42f + i)});
        for (int j = 30; j >= 0; j--) q.push_back({j * 30.f, 203 + k * 7 + 16 * sinf(j * .42f + i)});
        p.poly(k ? 0xf0c030 : 0xc8302c, q);
      }
      const float bx = 180 + i * 230.f;
      p.disc(0xf0c030, bx, 204, 34), p.disc(0xf6efdf, bx, 204, 28), p.poly(0x2f5cc0, {{bx - 14, 192}, {bx + 14, 192}, {bx, 224}}), p.disc(0xc8302c, bx, 202, 6);
      for (float x = 0; x < 900; x += 14.75f) p.fill(0x9c8a68, x, 0, 1.2f, 290, .55f);  // the joints between the tiles go through everything
      for (float y = 0; y < 290; y += 14.75f) p.fill(0x9c8a68, 0, y, 900, 1.2f, .55f);
    });
  for (int i = 0; i < 3; i++)
    add(garden[i], 410, 262, [i](Paint &p) {  // branches and flowers in loose colour on white
      p.all(0xf4f3ec);
      Rng r(1564 + i * 11);
      const unsigned green[] = {0x8ea463, 0xb4b448, 0x6c8a4a, 0xd2c23c, 0x4f7048}, pink[] = {0xe88aa8, 0xf0b0c4, 0xd85a80};
      if (i < 2) {  // a tree that fills the panel
        const float X = i ? 268 : 150;
        std::function<void(float, float, float, float, int)> limb = [&](float x, float y, float a, float l, int deep) {
          const float x1 = x + cosf(a) * l, y1 = y + sinf(a) * l;
          p.line(0x5a4a34, x, y, x1, y1, 1.4f + deep * 1.5f);
          for (int k = 0; k < 7 - deep; k++) p.disc(green[r.i(5)], lerp(x, x1, r.r(0, 1)) + r.r(-16, 16), lerp(y, y1, r.r(0, 1)) + r.r(-14, 14), r.r(5, 14), r.r(3, 9), .78f);
          if (deep)
            for (int k = 0; k < 3; k++) limb(x1, y1, a + r.r(-.75f, .75f), l * r.r(.62f, .86f), deep - 1);
        };
        limb(X, 0, PI * .5f, 72, 4), limb(i ? 84 : 322, 0, PI * .5f + (i ? .10f : -.10f), 52, 4);
      }
      for (int k = 0; k < (i < 2 ? 14 : 26); k++) {  // stems that rise by themselves
        const float x = r.r(8, 402), h = r.r(70, i < 2 ? 150.f : 236.f), lean = r.r(-14, 14);
        p.line(0x5f7a44, x, 0, x + lean, h, 1.8f);
        for (int j = 1; j < 5; j++) p.disc(green[r.i(3)], x + lean * j / 5 + (j & 1 ? 7 : -7), h * j / 5.5f, 8, 2.8f, .9f);
        if (k % 3 == 2) p.disc(0x1d1a18, x + lean, h + 6, 2.8f, 11);
        else
          for (int j = 0; j < 5; j++) p.disc(pink[(k + j) % 3], x + lean + 5.5f * cosf(j * TAU / 5), h + 5.5f * sinf(j * TAU / 5), 4.6f, 4.6f, .92f);
      }
      for (int x = 1; x < 4; x++) p.fill(0xb9b7ae, x * 102.5f, 0, 1.5f, 262, .8f);  // four sheets side by side
      p.fill(0x2b2c2e, 0, 232, 410, 30);
      for (float y = 235; y < 260; y += 6) p.fill(0xb8bcbe, 2, y, 406, 2.6f);
    });
  add(light, 420, 400, [](Paint &p) {  // a lighthouse at the end of the world between two panels with words
    p.all(0x0f4a52);
    p.fill(0x07282d, 0, 326, 420, 74), p.text("ARGENTINE", F_HELV, 44, 210, 364, 0xffffff, 380);
    for (int y = 0; y < 26; y++) p.fill(Kit::hex(lerp(vec3{.80f, .88f, .93f}, vec3{.30f, .50f, .74f}, y / 25.f)), 106, 116 + y * 7.8f, 208, 8.2f);
    p.fill(0x3d6f8e, 106, 40, 208, 78), p.poly(0xdfe8ee, {{106, 118}, {150, 160}, {186, 128}, {236, 172}, {314, 122}, {314, 116}, {106, 116}});
    p.poly(0x5a5148, {{140, 40}, {150, 78}, {186, 98}, {252, 96}, {288, 66}, {296, 40}}), p.poly(0x3f3831, {{140, 40}, {176, 66}, {230, 58}, {296, 40}});
    for (int k = 0; k < 3; k++) p.poly(k == 1 ? 0xf2efe6 : 0xc8322c, {{206.f + k * 2, 94 + k * 40.f}, {240.f - k * 2, 94 + k * 40.f}, {238.f - k * 2, 134 + k * 40.f}, {208.f + k * 2, 134 + k * 40.f}});
    p.fill(0x1c1c1e, 206, 214, 34, 5), p.fill(0xf6e6a0, 214, 219, 18, 18), p.poly(0x1c1c1e, {{210, 237}, {236, 237}, {223, 252}});
    for (float x : {12.f, 326.f}) {
      p.fill(x < 100 ? 0xe9e4d4 : 0x2f6fd0, x, 206, 82, 104);
      for (int k = 0; k < 13; k++) p.fill(0xcfe0de, x, 188 - k * 11.f, k % 5 == 4 ? 42.f : 78.f - (k * 13) % 17, 3, .85f);
    }
    p.poly(0x4d8f86, {{34, 300}, {64, 296}, {70, 262}, {52, 236}, {50, 212}, {42, 212}, {38, 250}}), p.disc(0xd8322c, 47, 217, 4), p.text("FAR SOUTH", F_HELV, 11, 53, 196, 0xffffff, 80), p.text("a friendship", F_HELV, 12, 367, 262, 0xffffff, 74), p.text("since 1948", F_HELV, 12, 367, 244, 0xffffff, 74);
  });
  add(scenes, 640, 150, [](Paint &p) {  // little drawings of the town hall and its river in a row
    p.all(0xf6f5f0), p.frame(0x9a9da0, 1, 3);
    Rng r(1357);
    const unsigned c[] = {0x315190, 0xdc3329, 0xe0a83c, 0x5a8a5c, 0x8a6bb4};
    for (int i = 0; i < 8; i++) {
      const float x = 22 + i * 77.f;
      p.fill(0xe6e9ee, x, 34, 62, 92);
      if (i % 4 == 0) p.fill(c[2], x + 8, 40, 46, 34), p.poly(c[0], {{x + 6, 74}, {x + 56, 74}, {x + 46, 92}, {x + 16, 92}}), p.fill(c[2], x + 26, 88, 10, 18), p.poly(c[0], {{x + 24, 106}, {x + 38, 106}, {x + 31, 120}});
      if (i % 4 == 1) p.poly(c[1], {{x + 6, 58}, {x + 56, 58}, {x + 48, 44}, {x + 14, 44}}), p.poly(0xffffff, {{x + 30, 62}, {x + 30, 112}, {x + 52, 66}}), p.line(0x3a2c28, x + 29, 58, x + 29, 116, 2), p.fill(c[0], x, 34, 62, 9);
      if (i % 4 == 2) for (int k = 0; k < 7; k++) p.disc(0xf0d9c0, x + 9 + k * 7.4f, 78 + (k & 1) * 7, 3.6f), p.fill(c[k % 5], x + 5.5f + k * 7.4f, 42, 6.4f, 32 + (k & 1) * 7);
      if (i % 4 == 3) p.fill(c[3], x, 34, 62, 14), p.fill(0x6a4c2c, x + 28, 46, 5, 26), p.disc(c[3], x + 30, 84, 18), p.disc(c[1], x + 22, 88, 3), p.disc(c[1], x + 38, 80, 3);
      for (int k = 0; k < 3; k++) p.fill(0x8a8c90, x, 26 - k * 6.f, r.r(30, 60), 2.2f);
    }
  });
  for (int i = 0; i < 2; i++)
    add(blue[i], 400, 176, [i](Paint &p) {  // land and water, all in blue
      for (int y = 0; y < 22; y++) p.fill(Kit::hex(lerp(vec3{.86f, .92f, .97f}, vec3{.16f, .34f, .68f}, y / 21.f)), 0, y * 8.f, 400, 8.4f);
      Rng r(40 + i);
      for (int k = 0; k < 4; k++) {
        std::vector<vec2> q{{0, 0}};
        float h = 132 - k * 26.f;
        for (int j = 0; j <= 20; j++) q.push_back({j * 20.f, std::max(12.f, h + r.r(-15, 15) + (i ? 14 * sinf(j * .7f + k) : 0))});
        q.push_back({400, 0});
        p.poly(Kit::hex(lerp(vec3{.52f, .68f, .86f}, vec3{.05f, .12f, .34f}, k / 3.f)), q);
      }
      if (i)
        for (int k = 0; k < 30; k++) p.fill(0xcfe2f6, r.r(0, 380), r.r(3, 34), r.r(8, 34), 1.4f, .7f);
      else p.disc(0xf6fbff, 306, 142, 14);
      p.frame(0x1a1a1c, 2, 4);
    });
  for (int i = 0; i < 2; i++)
    add(screen[i], 128, 300, [i](Paint &p) {  // a tall black case with a picture that shines
      p.all(0x0c0c0e), p.frame(0x2c2c30, 3, 2);
      const vec3 a = i ? vec3{.95f, .74f, .30f} : vec3{.20f, .62f, .80f}, b = i ? vec3{.55f, .16f, .20f} : vec3{.12f, .16f, .48f};
      for (int y = 0; y < 48; y++) p.fill(Kit::hex(lerp(b, a, y / 47.f)), 13, 70 + y * 4.4f, 102, 4.8f);
      p.disc(0xfff4d8, 64, 214, 22), p.text(i ? "TONIGHT" : "THE RIVER", F_HELV, 20, 64, 142, 0xffffff, 92), p.text(i ? "a waltz for two" : "seen from below", F_HELV, 12, 64, 118, 0xffffff, 92);
      p.text(i ? "Mind the doors" : "Line 1", F_HELV, 13, 64, 44, 0xffc860, 92);
    });
}

// A figure about 1.7 m high that looks to `to` (1 or -1 across the track). who: 0 a woman without arms, a cloth round her hips; 1 a king of Egypt in his kilt, one foot before the other;
// 2 a slender goddess with the sign of a house on her head; 3 a stone with a round top, covered with writing; 4 a youth who twists and lifts an arm over his head; 5 somebody wrapped in a
// long cloth who raises a hand; 6 a prince with a cap and folded hands.
void HallDress::figure(Dig &d, vec3 foot, float to, int who) const {
  struct Cut {
    float y, a, b, x, z;  // height, half its width and depth, how far beside its foot
  };
  static const std::vector<Cut> body[7] = {
      {{0, .21f, .20f, 0, 0}, {.12f, .18f, .18f, 0, 0}, {.50f, .17f, .18f, .01f, .03f}, {.86f, .20f, .16f, .04f, .02f}, {.95f, .19f, .15f, .04f, .01f}, {.97f, .155f, .12f, .04f, .01f}, {1.12f, .115f, .095f, .02f, 0}, {1.30f, .15f, .115f, -.01f, .01f}, {1.42f, .175f, .09f, -.03f, -.01f}, {1.47f, .06f, .055f, -.03f, 0}, {1.55f, .05f, .05f, -.02f, .01f}},
      {{.50f, .19f, .14f, 0, .02f}, {.72f, .175f, .13f, 0, .01f}, {.92f, .15f, .11f, 0, 0}, {1.08f, .125f, .095f, 0, 0}, {1.30f, .185f, .12f, 0, .01f}, {1.42f, .215f, .10f, 0, 0}, {1.47f, .08f, .07f, 0, 0}, {1.55f, .065f, .065f, 0, .01f}},
      {{0, .105f, .11f, 0, 0}, {.30f, .10f, .10f, 0, 0}, {.60f, .125f, .11f, 0, 0}, {.84f, .155f, .12f, 0, 0}, {1.02f, .105f, .09f, 0, 0}, {1.22f, .14f, .105f, 0, .01f}, {1.33f, .165f, .085f, 0, 0}, {1.38f, .055f, .055f, 0, 0}, {1.45f, .05f, .05f, 0, 0}},
      {},
      {{.80f, .14f, .12f, .05f, 0}, {.90f, .155f, .125f, .06f, .02f}, {1.02f, .125f, .10f, .04f, .02f}, {1.20f, .155f, .12f, -.01f, .02f}, {1.36f, .18f, .11f, -.05f, 0}, {1.42f, .08f, .07f, -.06f, 0}, {1.49f, .055f, .055f, -.08f, .01f}},
      {{0, .23f, .19f, 0, 0}, {.10f, .19f, .17f, 0, 0}, {.45f, .18f, .16f, .02f, .02f}, {.80f, .19f, .155f, .03f, .01f}, {1.05f, .175f, .14f, .01f, 0}, {1.28f, .20f, .13f, 0, 0}, {1.42f, .18f, .10f, 0, 0}, {1.48f, .07f, .06f, 0, 0}, {1.55f, .05f, .05f, 0, .01f}},
      {{.12f, .23f, .18f, 0, 0}, {.18f, .22f, .17f, 0, 0}, {.60f, .17f, .14f, 0, 0}, {.95f, .165f, .13f, 0, 0}, {1.22f, .20f, .14f, 0, .01f}, {1.38f, .21f, .12f, 0, 0}, {1.44f, .08f, .07f, 0, 0}, {1.50f, .07f, .07f, 0, .01f}}};
  static const unsigned COL[] = {0xeee3d7, 0xc9ab7c, 0x3d3f43, 0x44464a, 0xe6d8c4, 0xe9dcc8, 0x4a4b4f};
  const Finish f = S(COL[who], M_PLAIN, who == 2 || who == 6 ? .22f : .5f);
  auto P = [&](float x, float y, float z) { return foot + vec3{x * to, y, z * to}; };  // to its left, up, forward
  d.m.st = f;
  if (who == 3) {
    const Finish side = S(0x2c2d31, M_PLAIN, .4f);
    static constexpr int N = 8;
    const float X = .33f, Z = .10f, spring = 1.62f;
    d.sign(foot + vec3{0, spring * .5f + .13f, to * (Z + .001f)}, X * 1.98f, spring + .26f, {0, 0, to}, LookArt::stele);
    vec2 last{-X, 0};
    for (int i = 0; i <= N + 1; i++) {
      const vec2 q = i > N ? vec2{X, 0} : vec2{-X * cosf(PI * i / N), spring + .30f * sinf(PI * i / N)};
      const vec3 n{(last.y + q.y > spring ? (last.x + q.x) * .5f : q.x + last.x), std::max(0.f, (last.y + q.y) * .5f - spring), 0};
      d.face(foot + vec3{last.x, last.y, -Z}, foot + vec3{q.x, q.y, -Z}, foot + vec3{q.x, q.y, Z}, foot + vec3{last.x, last.y, Z}, n, side);
      if (i && i <= N) d.face(foot + vec3{last.x, last.y, to * Z}, foot + vec3{q.x, q.y, to * Z}, foot + vec3{q.x, spring, to * Z}, foot + vec3{last.x, spring, to * Z}, {0, 0, to}, side);
      last = q;
    }
    return;
  }
  Ring q[11];
  int n = 0;
  for (auto &c : body[who]) q[n++] = {P(c.x, c.y, c.z), {c.a, 0, 0}, {0, 0, c.b}, f.col, M_PLAIN, f.rough};
  d.m.loft(q, n, 6);
  const vec3 top = q[n - 1].c;
  auto limb = [&](vec3 a, vec3 b, float r0, float r1) { d.m.cyl(a, b, r0, r1, 5, false); };
  auto head = [&](vec3 c, float s) { orb(d.m, c, {.074f * s, .105f * s, .088f * s}, 6, 3); };
  switch (who) {
    case 0:
      head(top + P(.005f, .095f, .015f) - foot, 1), orb(d.m, top + P(0, .12f, -.08f) - foot, {.05f, .045f, .05f}, 5, 2), orb(d.m, top + P(0, .13f, 0) - foot, {.082f, .085f, .088f}, 6, 3);
      limb(P(-.19f, 1.38f, 0), P(-.24f, 1.20f, .02f), .05f, .04f), orb(d.m, P(.155f, 1.375f, 0), {.05f, .05f, .05f}, 5, 2);
      d.m.st = S(rgb(COL[0]) * .80f, M_PLAIN, .6f);  // folds
      for (int i = 0; i < 5; i++) Kit::strut(d.m, P(-.15f + i * .07f, .90f - i * .015f, .165f), P(-.12f + i * .055f, .03f, .20f), .018f, .018f);
      return;
    case 1:
      head(top + P(0, .09f, .02f) - foot, 1);
      for (float e : {-1.f, 1.f}) {
        const float z = e > 0 ? .17f : -.05f;
        limb(P(e * .085f, .55f, z * .4f), P(e * .085f, .02f, z), .078f, .052f), d.m.box(P(e * .085f, .03f, z + .06f), {.05f, .03f, .12f}, 4);
        limb(P(e * .225f, 1.38f, 0), P(e * .235f, 1.02f, 0), .05f, .042f), limb(P(e * .235f, 1.02f, 0), P(e * .215f, .74f, .04f), .042f, .036f), orb(d.m, P(e * .213f, .70f, .045f), {.04f, .05f, .045f}, 5, 2);
        d.m.st = S(rgb(COL[1]) * .82f, M_PLAIN, .5f);
        d.m.quad(P(e * .075f, 1.72f, .03f), P(e * .155f, 1.50f, .01f), P(e * .12f, 1.34f, .085f), P(e * .055f, 1.50f, .085f)), d.m.quad(P(e * .055f, 1.50f, .085f), P(e * .12f, 1.34f, .085f), P(e * .155f, 1.50f, .01f), P(e * .075f, 1.72f, .03f));
        d.m.st = f;
      }
      d.m.st = S(rgb(COL[1]) * .82f, M_PLAIN, .5f), orb(d.m, top + P(0, .14f, -.015f) - foot, {.098f, .085f, .10f}, 6, 3), d.m.box(P(0, .90f, 0), {.158f, .022f, .118f}, 4 | 8), d.m.box(P(0, .02f, .06f), {.24f, .03f, .34f}, 4);
      return;
    case 2:
      head(top + P(0, .09f, .015f) - foot, .95f);
      d.m.st = S(0x2a2b2f, M_PLAIN, .3f), orb(d.m, top + P(0, .11f, -.02f) - foot, {.105f, .105f, .10f}, 6, 3);
      for (float e : {-1.f, 1.f}) limb(top + P(e * .088f, .10f, .02f) - foot, P(e * .085f, 1.16f, .08f), .035f, .03f);
      d.m.box(top + P(0, .30f, 0) - foot, {.045f, .11f, .035f}), d.m.box(top + P(0, .43f, 0) - foot, {.10f, .022f, .07f});
      d.m.st = f;
      for (float e : {-1.f, 1.f}) limb(P(e * .165f, 1.30f, 0), P(e * .185f, .98f, 0), .04f, .034f), limb(P(e * .185f, .98f, 0), P(e * .165f, .70f, .03f), .034f, .028f);
      d.m.box(P(0, .02f, .02f), {.16f, .03f, .20f}, 4);
      return;
    case 4:
      orb(d.m, top + P(-.05f, .07f, .01f) - foot, {.078f, .10f, .088f}, 6, 3);
      limb(P(-.02f, .84f, 0), P(-.03f, .44f, .06f), .095f, .062f), limb(P(-.03f, .44f, .06f), P(-.05f, .02f, 0), .062f, .042f);  // the leg he stands on, and the bent one
      limb(P(.12f, .84f, .02f), P(.15f, .46f, .14f), .095f, .062f), limb(P(.15f, .46f, .14f), P(.10f, .04f, .02f), .062f, .042f);
      limb(P(-.20f, 1.38f, 0), P(-.36f, 1.60f, .02f), .055f, .046f), limb(P(-.36f, 1.60f, .02f), P(-.14f, 1.68f, -.04f), .046f, .036f);
      limb(P(.12f, 1.36f, .02f), P(.20f, 1.10f, .08f), .052f, .044f), limb(P(.20f, 1.10f, .08f), P(.02f, 1.20f, .15f), .044f, .034f);
      Kit::strut(d.m, P(.06f, 0, -.12f), P(.04f, .80f, -.10f), .16f, .12f);  // the rock behind him
      return;
    case 5:
      head(top + P(.01f, .09f, .02f) - foot, 1), orb(d.m, top + P(0, .12f, -.02f) - foot, {.088f, .09f, .095f}, 6, 3);
      limb(P(-.18f, 1.38f, .02f), P(-.27f, 1.18f, .12f), .06f, .05f), limb(P(-.27f, 1.18f, .12f), P(-.25f, 1.44f, .22f), .05f, .034f), orb(d.m, P(-.248f, 1.49f, .225f), {.034f, .055f, .03f}, 5, 2);
      limb(P(.19f, 1.38f, 0), P(.22f, 1.06f, .06f), .07f, .06f), limb(P(.22f, 1.06f, .06f), P(.04f, 1.02f, .16f), .06f, .045f);
      d.m.st = S(rgb(COL[5]) * .80f, M_PLAIN, .6f);
      for (int i = 0; i < 6; i++) Kit::strut(d.m, P(.17f - i * .015f, 1.32f - i * .12f, .12f), P(-.13f + i * .05f, .06f, .19f), .02f, .02f);
      return;
    case 6:
      head(top + P(0, .085f, .02f) - foot, 1.05f), d.m.cyl(top + P(0, .10f, .01f) - foot, top + P(0, .21f, .01f) - foot, .112f, .10f, 10);
      for (float e : {-1.f, 1.f}) limb(P(e * .20f, 1.32f, 0), P(e * .235f, 1.08f, .06f), .06f, .052f), limb(P(e * .235f, 1.08f, .06f), P(e * .02f, 1.12f, .18f), .052f, .038f), limb(P(e * .08f, .14f, .03f), P(e * .08f, .02f, .05f), .055f, .05f);
      d.m.box(P(0, .02f, .04f), {.17f, .03f, .18f}, 4);
      return;
  }
}

// The works along a wall, one for every code that wallThings does not know. nth: which of them it is, so that no two alike stand side by side.
void HallDress::work(Dig &d, float u, char what, float g, float out, int nth) const {
  const Finish night = S(0x111113, M_PLAIN, .28f);
  switch (what) {
    case 'A': seats(d, 0, g); break;
    case 'N':
      slab(u, 0, g, k.pw, k.low, k.low + k.ph, out, name, LookArt::shines(k) ? .30f : .05f, LookArt::rim(k));
      seats(d, 0, g);
      break;
    case 'S': case 'C': {
      const bool two = what == 'C';
      const int back = g > 0 ? 32 : 16;  // what stands against the wall there
      const float X = two ? 1.70f : 1.12f, w0 = V(g, .5f), b = w0 - g * .05f, f = w0 - g * .74f, H = 2.86f;
      for (int i = 0; i < (two ? 2 : 1); i++) {
        const float c = two ? (i - .5f) * 1.70f : 0, Y = two ? .30f : .46f;
        d.m.st = print(.34f);
        pane(d.m, {c + g * .84f, .10f, b}, {c - g * .84f, .10f, b}, {c - g * .84f, 2.62f, b}, {c + g * .84f, 2.62f, b}, {0, 0, -g}, LookArt::arch);
        d.block({c - .40f, .06f, f + g * .10f}, {c + .40f, Y, b}, S(0x242427, M_PLAIN, .35f), 4 | back);
        d.face({c - .24f, Y - .20f, f + g * .06f}, {c + .24f, Y - .20f, f + g * .06f}, {c + .24f, Y - .05f, f + g * .12f}, {c - .24f, Y - .05f, f + g * .12f}, {0, .4f, -g}, S(0xe6dfd0, M_PLAIN, .5f, .04f));  // its label
        static const int row[] = {5, 3, 0, 2, 4, 1};
        Unseen body(d.m);
        figure(d, {c, Y, f + g * .38f}, -g, two ? (i ? 1 : 6) : row[nth % 6]);
        const float n = f - g * .30f, far = f - g * 5;  // eyes come no nearer than this; what only shows itself from further round than 50 degrees is left out too
        body.drop(d.m, {{c - .8f, .5f, n}, {c + .8f, .5f, n}, {c - .8f, 2.9f, n}, {c + .8f, 2.9f, n}, {c - 6.4f, .5f, far}, {c + 6.4f, .5f, far}});
        d.m.st = S(0xffe6b8, M_GLOW, .4f, .22f), d.m.quad({c - .10f, 2.575f, f + g * .16f}, {c + .10f, 2.575f, f + g * .16f}, {c + .10f, 2.575f, f + g * .30f}, {c - .10f, 2.575f, f + g * .30f});
      }
      for (float e : two ? std::vector<float>{-X, -.0f, X} : std::vector<float>{-X, X}) d.block({e - .06f, 0, f + (e == 0 ? g * .06f : 0)}, {e + .06f, 2.60f, w0}, night, 4 | 8 | back);
      d.block({-X - .06f, 2.58f, f}, {X + .06f, H, w0}, night, back);
      d.block({-X, 0, f + g * .02f}, {X, .08f, w0}, night, 4 | back);
      d.hard({-X - .06f, 0, f}, {X + .06f, H, w0}, SF_CONCRETE);
      break;
    }
    case 'M': {
      paper(u, 0, g, 9.1f, .30f, .30f + 9.1f * 290 / 900, .014f, LookArt::mural[nth % 3], S(0xffffff, M_SIGN, .22f, .05f));
      break;
    }
    case 'W': slab(u, 0, g, 4.05f, .28f, .28f + 4.05f * 262 / 410, out, LookArt::garden[nth % 3], .05f, S(0xd9d8d0, M_PLAIN, .25f)); break;
    case 'e': poster(u, 0, g, LookArt::light, 2.75f, 2.62f, .55f, 'm'); break;
    case 'c':
      for (float x : {-.74f, .74f}) {  // each map on a navy disc, close to the wall
        const float v = V(g, 1.4f) - g * .035f, r = .70f;
        const int N = 18;
        for (int j = 0; j < 2; j++) {
          d.m.st = j ? S(0x233954, M_PLAIN, .3f) : S(0x3c5678, M_PLAIN, .3f);
          const float z = v + (j ? 0 : g * .012f), R_ = r + (j ? 0 : .025f);
          const uint32_t c = d.m.vert({x, 1.27f, z}, {0, 0, -g}, {0, 0});
          for (int i = 0; i <= N; i++) d.m.vert({x + R_ * cosf(TAU * i / N), 1.27f + R_ * sinf(TAU * i / N), z}, {0, 0, -g}, {0, 0});
          for (uint32_t i = 0; i < N; i++) g > 0 ? d.m.tri(c, c + 2 + i, c + 1 + i) : d.m.tri(c, c + 1 + i, c + 2 + i);
        }
        d.sign({x, 1.27f, v - g * .02f}, 1.02f, .86f, {0, 0, -g}, LookArt::map[(x > 0) ^ (stn & 1)], .06f);
      }
      slab(u, 0, g, k.pw, k.low, k.low + k.ph, out, name, .05f, LookArt::rim(k));
      break;
    case 'm': {
      const float V0 = V(g, 1);
      slab(u, 0, g, k.pw, k.low, k.low + k.ph, out, name, .05f, LookArt::rim(k)), slab(u, 0, g, 3.90f, .26f, 1.80f, .07f, LookArt::memorial, .07f, S(0x3a4552, M_PLAIN, .3f));
      const Finish iron = S(k.beam, M_METAL, .5f, 0, .3f);
      for (float x : {-2.10f, 2.10f}) d.block({x - .10f, 0, std::min(V0, V0 - g * .09f)}, {x + .10f, 3.05f, std::max(V0, V0 - g * .09f)}, iron);
      d.block({-1.98f, .17f, std::min(V0, V0 - g * .11f)}, {1.98f, .23f, std::max(V0, V0 - g * .11f)}, S(k.wall, M_PLAIN, .15f));
      break;
    }
    case 'P': slab(u, 0, g, 5.0f, .92f, .92f + 5.0f * 150 / 640, out, LookArt::scenes, .07f, white); break;
    case 'K': chest(d, 0, g, .98f, 2.42f, k.vault == 'L' ? .26f : .50f, LookArt::screen[nth & 1], night, .20f); break;
    case 'Q': slab(u, 0, g, 4.05f, .85f, .85f + 4.05f * 176 / 400, out, LookArt::blue[nth & 1], .12f, night); break;
    case 'V': wing(d, u, g, out); break;
    case 'h': bust(d, g); break;
    case 'Y': case 'y':
      paper(u, 0, g, 8.0f, .30f, w.face[g < 0].up(.30f, 3.45f), .02f, LookArt::script[nth % 3], print(.02f));
      if (what == 'y') seats(d, 0, g);
      break;
    case 'O': porthole(u, g, nth); break;
    case 'R': {  // and a bright line of light at the foot of the wall shows between their feet
      const float X = ((k.row - 1) * hallPitch(k) + 1.30f) * .5f - .24f, v = V(g, .4f) - g * .27f;
      Unseen body(d.m);
      d.m.st = S(0xb0683f, M_METAL, .35f, 0, .5f);
      d.m.cyl({X, 0, v}, {X, .74f, v}, .15f, .15f, 10, false), d.m.cyl({X, .74f, v}, {X, .79f, v}, .175f, .175f, 10);
      body.drop(d.m, {{X - 9, 1.6f, v - g * 3}, {X + 9, 1.6f, v - g * 3}, {X, 1.6f, v - g * 3}, {X - 9, .4f, v - g * 6}, {X + 9, .4f, v - g * 6}});
      d.face({X - .05f, .42f, v - g * .154f}, {X + .05f, .42f, v - g * .154f}, {X + .05f, .66f, v - g * .154f}, {X - .05f, .66f, v - g * .154f}, {0, 0, -g}, S(0x0e0c0b, M_PLAIN, .8f));
      d.hard({X - .16f, 0, v - .16f}, {X + .16f, .79f, v + .16f}, SF_METAL);
      seats(d, -.30f, g);
      break;
    }
    case 'I': {
      const float v = V(g, 0) - g * .30f;
      d.block({-.13f, 0, v - .10f}, {.13f, 1.22f, v + .10f}, S(0x1d56a6, M_PLAIN, .3f), 4 | 8), d.block({-.14f, 1.22f, v - .11f}, {.14f, 1.62f, v + .11f}, S(0xc4242c, M_PLAIN, .3f), 4);
      d.deck(-.05f, .05f, v - g * .16f, v - g * .11f, 1.36f, S(0xe8e8e4, M_METAL, .3f, 0, .6f)), d.hard({-.14f, 0, v - .11f}, {.14f, 1.62f, v + .11f}, SF_METAL);
      break;
    }
  }
}

// One arch of a passage that is shut, where the wall is left out from the floor to where the paint begins. c: the cuts at its two sides; edge: the corners of the wall as it is
// built, from the floor up to there. Between two of them it is flat.
void HallDress::arched(const Cuts &c, float g, const std::vector<vec2> &edge) const {
  static constexpr float RISE = ARCH_TOP - ARCH_SPRING, BARS = 7.74f, DARK = 8.75f, RIM = .14f;  // the bars stand so near that nobody looks out of the hall from there
  MB &m = w.m;
  const WayCut &A = c.front(), &B = c.back();
  const Finish clay = hallSkin(k.tile, k.wall).f, cream = hallSkin('f', 0xf2e4c2).f, rim = S(0xc9622a, M_TILE, .14f, 0, TI_FLAT / 8.f), night = S(0x14110d, M_PLAIN, .9f);
  const float top = edge.back().y;
  auto on = [&](float y) {  // the wall at that height
    for (size_t j = 0; j + 1 < edge.size(); j++)
      if (y <= edge[j + 1].y || j + 2 == edge.size()) return lerp(edge[j].x, edge[j + 1].x, sat((y - edge[j].y) / (edge[j + 1].y - edge[j].y)));
    return edge[0].x;
  };
  auto Q = [&](float x, float y, float v) { return lerp(w.at(A, v, UP + y), w.at(B, v, UP + y), x); };  // x: 0 to 1 from one side to the other
  auto P = [&](float x, float y, float in = 0) { return Q(x, y, on(y) - g * in); };
  auto face = [&](vec3 a, vec3 b, vec3 e, vec3 f, vec3 to, const Finish &fi) { Dig::face(m, a, b, e, f, to, fi); };
  const vec3 in = A.r * -g, ahead = norm(flat(B.p - A.p));
  // the line of the arch, with a corner wherever it crosses one of the wall
  std::vector<float> t;
  for (int i = 0; i <= 10; i++) t.push_back(PI * i / 10);
  for (auto &e : edge)
    if (e.y > ARCH_SPRING + .02f && e.y < ARCH_TOP - .02f) t.push_back(asinf((e.y - ARCH_SPRING) / RISE)), t.push_back(PI - t.back());
  std::sort(t.begin(), t.end());
  auto X = [&](float a, float more = 0) { return .5f - .5f * cosf(a) * (1 + 2 * more / ARCH_WIDE); };
  auto Y = [&](float a, float more = 0) { return ARCH_SPRING + (RISE + more) * sinf(a); };
  float arc = 0;
  std::vector<float> len_{0};
  for (size_t j = 0; j + 1 < edge.size(); j++) len_.push_back(arc += len(edge[j + 1] - edge[j]));
  auto along_ = [&](float y) {
    for (size_t j = 0; j + 1 < edge.size(); j++)
      if (y <= edge[j + 1].y || j + 2 == edge.size()) return lerp(len_[j], len_[j + 1], sat((y - edge[j].y) / (edge[j + 1].y - edge[j].y)));
    return 0.f;
  };
  auto tile = [&](float x, float y) { return m.vert(P(x, y), in, {lerp(A.s, B.s, x), g > 0 ? along_(y) : arc - along_(y)}); };
  for (size_t i = 0; i + 1 < t.size(); i++) {
    const float x0 = X(t[i]), x1 = X(t[i + 1]), y0 = Y(t[i]), y1 = Y(t[i + 1]);
    for (size_t j = 0; j + 1 < edge.size(); j++) {  // the wall above it
      const float a = std::max(y0, edge[j].y), b = std::max(y1, edge[j].y), hi = std::min(edge[j + 1].y, top);
      if (std::min(a, b) > hi - .002f) continue;
      m.st = clay;
      const uint32_t v = tile(x0, std::min(a, hi));
      tile(x1, std::min(b, hi)), tile(x1, hi), tile(x0, hi);
      if (dot(cross(m.out->v[v + 1].p - m.out->v[v + 2].p, m.out->v[v + 3].p - m.out->v[v + 2].p), in) > 0) m.tri(v, v + 2, v + 1), m.tri(v, v + 3, v + 2);
      else m.tri(v, v + 1, v + 2), m.tri(v, v + 2, v + 3);
    }
    const vec3 to = Q(.5f, ARCH_SPRING, on(1)) - Q(X((t[i] + t[i + 1]) * .5f), Y((t[i] + t[i + 1]) * .5f), on(1));
    face(P(x0, y0), P(x1, y1), Q(x1, y1, g * DARK), Q(x0, y0, g * DARK), to, cream);  // the return
    face(P(x0, y0, .012f), P(x1, y1, .012f), P(X(t[i + 1], RIM), Y(t[i + 1], RIM), .012f), P(X(t[i], RIM), Y(t[i], RIM), .012f), in, rim);
  }
  for (float e : {0.f, 1.f})
    for (size_t j = 0; j + 1 < edge.size() && edge[j].y < ARCH_SPRING; j++) {
      const float y0 = edge[j].y, y1 = std::min(edge[j + 1].y, ARCH_SPRING), o = e + (e > 0 ? RIM : -RIM) / ARCH_WIDE;
      face(P(e, y0), P(e, y1), Q(e, y1, g * DARK), Q(e, y0, g * DARK), ahead * (e > 0 ? -1.f : 1.f), cream);
      face(P(e, y0, .012f), P(e, y1, .012f), P(o, y1, .012f), P(o, y0, .012f), in, rim);
    }
  face(Q(0, -.004f, edge[0].x - g * .05f), Q(1, -.004f, edge[0].x - g * .05f), Q(1, -.004f, g * DARK), Q(0, -.004f, g * DARK), {0, 1, 0}, HallKit::of(k).floor);
  face(Q(0, 0, g * DARK), Q(1, 0, g * DARK), Q(1, ARCH_TOP, g * DARK), Q(0, ARCH_TOP, g * DARK), in, night);
  for (int i = 0; i < 3; i++) {  // stairs that go up in there
    const float v = g * (BARS + .30f + i * .24f), y = .16f * i;
    face(Q(0, y, v), Q(1, y, v), Q(1, y + .16f, v), Q(0, y + .16f, v), in, S(0x9a958a, M_STONE, .8f)), face(Q(0, y + .16f, v), Q(1, y + .16f, v), Q(1, y + .16f, v + g * .24f), Q(0, y + .16f, v + g * .24f), {0, 1, 0}, S(0x6f6b63, M_STONE, .8f));
  }
  const vec3 mid = Q(.5f, 0, g * BARS);
  Dig d(w.k, mid, atan2f(-A.r.x, A.r.z));  // x along, z across
  const float H_ = ARCH_WIDE * .5f;
  const Finish iron = S(0x4d5a55, M_METAL, .5f, 0, .3f);
  d.m.st = S(0x5c6b65, M_LATTICE, .5f, 0, .25f);
  pane(d.m, {g * H_, .06f, 0}, {-g * H_, .06f, 0}, {-g * H_, ARCH_TOP, 0}, {g * H_, ARCH_TOP, 0}, {0, 0, -g}, {0, 0, 9, 7});
  for (float y : {.06f, 1.02f, 1.84f}) d.face({-H_, y, -g * .02f}, {H_, y, -g * .02f}, {H_, y + .07f, -g * .02f}, {-H_, y + .07f, -g * .02f}, {0, 0, -g}, iron);
  for (float x : {-.035f, .035f}) d.face({x - .03f, .06f, -g * .024f}, {x + .03f, .06f, -g * .024f}, {x + .03f, ARCH_TOP, -g * .024f}, {x - .03f, ARCH_TOP, -g * .024f}, {0, 0, -g}, iron);
  d.sign({g * .55f, 1.45f, -g * .04f}, .30f, .30f, {0, 0, -g}, MetroSigns::nogo, .03f);
  // what stops people beside the wall behind the bars, which hall() puts up: the two sides, what is above the arch, its shoulders
  const float back = g * (6.95f - BARS), front = -g * .05f;
  for (float e : {-1.f, 1.f}) d.hard({std::min(e * H_, e * (H_ + .25f)), -.3f, std::min(back, front)}, {std::max(e * H_, e * (H_ + .25f)), 3.2f, std::max(back, front)}, SF_BRICK), d.hard({std::min(e * H_, e * (H_ - .35f)), 1.85f, std::min(back, front)}, {std::max(e * H_, e * (H_ - .35f)), 3.2f, std::max(back, front)}, SF_BRICK);
  d.hard({-H_, ARCH_TOP, std::min(back, front)}, {H_, 3.2f, std::max(back, front)}, SF_BRICK);
}

// Which other lines one gets to by the doors at one end of a hall from the platform on side g. far_: the end where u is above 0.
static std::vector<int> changesAt(int stn, float g, bool far_) {
  std::vector<int> o;
  const int gi = metroRooms().group[stn];
  if (gi < 0) return o;
  const RoomGraph::Net &n = roomGraph().net[gi];
  for (int a : n.goal) {
    if (n.spot[a].stn != stn || (n.spot[a].side && n.spot[a].side * g < 0)) continue;
    for (size_t b = 0; b < n.goal.size(); b++) {
      const RoomGraph::Spot &t = n.spot[n.goal[b]];
      if (t.stn < 0 || RAIL_STN[t.stn].line == RAIL_STN[stn].line || n.next[b][a] < 0) continue;
      const int way = n.spot[n.out[a][n.next[b][a]].to].way, l = RAIL_STN[t.stn].line;
      for (auto &d : hallDoors(stn))
        if (d.way == way && (d.u0 + d.u1 > 0) == far_ && std::find(o.begin(), o.end(), l) == o.end()) o.push_back(l);
    }
  }
  std::sort(o.begin(), o.end());
  return o;
}
// White signs across the platform, beside those for the way out: the lines one changes to at the end he walks to, or with the arrow turned round behind him.
void HallDress::change(float g) const {
  if (!strchr(k.has, 'x') || s.form == 1 || h.twin) return;
  for (float x0 : {-half * .52f, half * .52f}) {
    Dig d = here(x0 - sgn(x0) * 5.5f);
    const std::vector<int> to[2] = {changesAt(stn, g, false), changesAt(stn, g, true)};
    if (to[0].empty() && to[1].empty()) return;
    size_t rows = 1;
    for (auto &q : to) rows = std::max(rows, q.size());
    const float tall = rows > 1 ? .29f : .36f, wide = tall * 640 / 110, high = tall * rows, v = lampV(g) - g * (.65f + .16f + wide * .5f), H = std::min(2.47f, lampY() - .30f);
    d.block({-.05f, H - high * .5f - .02f, v - wide * .5f - .03f}, {.05f, H + high * .5f + .02f, v + wide * .5f + .03f}, S(0xe2e4e6, M_METAL, .4f));
    for (float f : {-1.f, 1.f}) {  // -1 is read on the way to where u grows
      const bool on = !to[f < 0].empty();
      const auto &l = on ? to[f < 0] : to[f > 0];
      const vec3 r = cross({0, 1, 0}, vec3{f, 0, 0});
      for (size_t i = 0; i < l.size(); i++) {
        const vec4 u = MetroSigns::onward[l[i] * 3 + 2];
        const vec3 c{f * .056f, H + high * .5f - tall * (i + .5f), v};
        d.sign(c, wide, tall, {f, 0, 0}, u, .06f);
        const float a = 92 / 640.f;
        for (int j = 0; j < (int)gMetro.stn.size(); j++)  // where that line begins only one of its ends is worth a name
          if (gMetro.stn[j].line == l[i] && metroRooms().group[j] == metroRooms().group[stn])
            for (int e = 0; e < 2; e++)
              if (gMetro.line[l[i]].ends(j, 1 - e) && !gMetro.line[l[i]].ends(j, e)) d.sign(c + r * (wide * a * .5f) + vec3{f * .002f, 0, 0}, wide * (1 - a), tall, {f, 0, 0}, MetroSigns::onto[l[i] * 2 + e], .06f);
        if (on) continue;
        const float y0 = lerp(u.y, u.w, 14 / 110.f), y1 = lerp(u.y, u.w, 106 / 110.f);  // the arrow, upside down over the other one
        d.sign(c + r * (wide * (a - 1) * .5f) + vec3{f * .003f, tall * 5 / 110.f, 0}, wide * a, tall * 92 / 110.f, {f, 0, 0}, {u.x, y1, lerp(u.x, u.z, a), y0}, .06f);
      }
    }
    for (float z : {-.42f, .42f}) rod(d, 0, v + z * wide, H + high * .5f, h.top(v + z * wide), .014f, black);
  }
}

// What a hall has besides, by the letters of HallLook::has.
void HallDress::ornaments() {
  const auto has = [&](char c) { return strchr(k.has, c) != nullptr; };
  const std::vector<float> sides = s.form >= 2 ? std::vector<float>{1} : std::vector<float>{1, -1};
  if (has('d')) {  // two rows of dashes keep those who walk between those who sit and those who wait
    const Finish f = S(0xdcd9d0, M_PLAIN, .6f);
    for (float x = -half + 1.6f; x < half - 1.4f; x += 1.9f) {
      Dig d = here(x);
      for (float g : sides)
        for (float in : {1.25f, 2.55f}) d.deck(-.30f, .30f, g * (E + in) - .035f, g * (E + in) + .035f, .006f, f);
    }
  }
  if (has('y')) {  // fluted columns of iron
    const Finish f = S(k.beam, M_PLAIN, .28f), dark = S(rgb(k.beam) * .55f, M_PLAIN, .4f), foot = S(0x2c2c2e, M_PLAIN, .5f);
    const int n = (int)roundf(2 * half / 11.4f);
    for (float g : sides)
      for (int i = 0; i < n; i++) {
        const float x = -half + (i + .5f) * 2 * half / n, v = h.wall(g, 1) - g * .92f;
        bool shut = false;
        for (auto &q : hallDoors(stn)) shut |= ((q.kind == (g > 0 ? HallDoor::RIGHT : HallDoor::LEFT)) || ((q.kind == HallDoor::DOWN || q.kind == HallDoor::UP) && (q.v0 + q.v1) * g > 0)) && std::max(q.u0, q.u1) > x - .8f && std::min(q.u0, q.u1) < x + .8f;
        if (shut) continue;
        Dig d = here(x);
        Unseen body(d.m);
        d.m.st = foot, d.m.cyl({0, 0, v}, {0, .07f, v}, .24f, .205f, 8, false);
        d.m.st = f;
        d.m.cyl({0, .07f, v}, {0, .30f, v}, .21f, .145f, 10, false), d.m.cyl({0, .30f, v}, {0, 3.24f, v}, .135f, .12f, 10, false);
        for (float y : {.46f, .60f}) d.m.cyl({0, y, v}, {0, y + .045f, v}, .168f, .134f, 8, false);
        d.m.cyl({0, 3.24f, v}, {0, 3.42f, v}, .13f, .25f, 10, false), d.m.box({0, 3.56f, v}, {.27f, .14f, .27f}, 8);
        for (int j = 0; j < 10; j++) {
          const float a = TAU * (j + .5f) / 10;
          const vec3 r{cosf(a), 0, sinf(a)}, t{-sinf(a) * .014f, 0, cosf(a) * .014f};
          const vec3 p0 = vec3{0, .68f, v} + r * .132f, p1 = vec3{0, 3.20f, v} + r * .119f;
          if (r.z * g < .9f) Dig::face(d.m, p0 - t, p0 + t, p1 + t, p1 - t, r, dark);  // but for the one towards the wall
        }
        body.drop(d.m, {{-30, .75f, v - 15}, {30, .75f, v - 15}, {-30, .75f, v + 15}, {30, .75f, v + 15}, {-30, 3.9f, v - 15}, {30, 3.9f, v - 15}, {-30, 3.9f, v + 15}, {30, 3.9f, v + 15}});
        d.hard({-.15f, 0, v - .15f}, {.15f, 3.6f, v + .15f}, SF_METAL);
      }
  }
  if (has('n')) {  // a net that hangs in wide loops from one row of lamps to the other
    const float v = 3.0f;
    std::vector<vec3> p;
    for (int i = 0; i <= 8; i++) {
      const float x = i / 4.f - 1, y = std::min(h.top(v * x) - .06f, 4.42f + .16f * fabsf(sinf(x * PI * 1.5f)));
      p.push_back({v * x, UP + y, 0});
    }
    laid(w.m, {.30f, .30f}, [&] { w.sweep(along(-half + .4f, half - .4f), p, {0, UP, 0}, false, S(0x84878a, M_FENCE, .7f), true); });
    for (float x = -half + 3.8f; x < half - 3; x += 7.6f) {
      Dig d = here(x);
      for (float g : {-1.f, 1.f}) rod(d, 0, g * v, h.top(v) - .5f, h.top(v), .012f, black);
    }
  }
  if (has('l')) {  // thin grey lines, as if tall sheets leaned one behind the other
    const Finish f = S(0x9fa4a8, M_PLAIN, .5f);
    for (float g : sides)
      for (float x = -half + 1.2f; x < half - 2.4f; x += 1.75f) {
        const int i = (int)(x * 3 + 500);
        bool shut = false;
        for (auto &q : hallDoors(stn)) shut |= q.kind == (g > 0 ? HallDoor::RIGHT : HallDoor::LEFT) && q.u1 > x - .3f && q.u0 < x + 1.8f;
        if (shut) continue;
        Dig d = here(x);
        const float v = V(g, 1) - g * .006f, lean = .55f + .25f * (i % 3), y0 = .25f + .30f * (i % 2), y1 = 3.15f + .22f * (i % 4), r = .010f;
        d.face({-r, y0, v}, {r, y0, v}, {r + lean, y1, v}, {-r + lean, y1, v}, {0, 0, -g}, f);
        d.face({lean, y1 - r, v}, {lean + 1.0f, y1 + .20f - r, v}, {lean + 1.0f, y1 + .20f + r, v}, {lean, y1 + r, v}, {0, 0, -g}, f);
      }
  }
  if (has('r'))  // clear bags for litter that hang from rings on the wall, where something is left of it
    for (float g : sides) {
      const auto &q = set.side[g < 0];
      for (size_t i = 1; i + 1 < q.size(); i += 3) {
        const float a = q[i].u + q[i].len * .5f, b = q[i + 1].u - q[i + 1].len * .5f, x = (a + b) * .5f;
        bool shut = b - a < .8f;
        for (auto &o : hallDoors(stn)) shut |= std::max(o.u0, o.u1) > x - .5f && std::min(o.u0, o.u1) < x + .5f;
        if (shut) continue;
        Dig d = here(x);
        const float v = V(g, .95f) - g * .28f;
        d.m.st = S(0x55595c, M_METAL, .5f, 0, .5f);
        d.m.cyl({0, .93f, v}, {0, .97f, v}, .20f, .20f, 8, false), d.m.box({0, .95f, v + g * .24f}, {.02f, .02f, .05f}, 4 | 16 | 32);
        d.g.st = S(0xb9cdb2, M_PANE, .45f, 0, .5f), d.g.cyl({0, .28f, v}, {0, .945f, v}, .12f, .195f, 8, false);
        d.hard({-.2f, .28f, v - .2f}, {.2f, .97f, v + .2f}, SF_METAL, true);
      }
    }
  if (has('b'))  // the blue between the beams in the middle of the hall: lines of light on top of the cornice
    for (float g : sides) {
      const float v = V(g, 3) - g * .22f;
      w.bar(along(-9, 9), v, 0, UP + 3.22f, UP + 3.25f, .10f, S(0x6a7cff, M_GLOW, .4f, .18f));
    }
}
