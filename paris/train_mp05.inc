// Three sisters on tyres: the MP 05 of lines 1 and 4 and the MP 89, without a cab on line 4 and with one on line 6. One body, one kind of doors, one face; what
// differs is paint, cloth, lamps and the cab. Included by gridlock.cpp after trains.inc, whose tools and frame it uses. The measures were taken from photos.
//
// Places along the front are given as s: metres from the foremost point of the train backwards.

struct Sisters {
  typedef TrainKit K;
  typedef K::Cut Cut;
  typedef K::Band Band;
  typedef TrainArt A;
  static constexpr float HEAD = 3.025f, LEAF = .976f, HANG = .054f, SILL = 1.07f, CANT = 3.16f;  // top of the doorways; width of a leaf, and how far outside the wall it hangs; lower edge of wall and leaves; where the strip along the roof begins

  struct Look : A::Paints {  // the finishes of one of them
    bool old, cab, jade;     // old: an MP 89; jade: still in the colours it was built in
    Finish foot, wall, upper, cant, edge, roof, cap, metal = S(0x2b2c2f, M_PLAIN, .30f), black = S(0x0e0f11, M_PLAIN, .30f), panel = S(0x505256, M_PLAIN, .34f), sole = S(0x26282a, M_PLAIN, .6f);
    Finish post, low, ledge, ceil, lintel, shell, pan, plain, floor, leafIn = S(0x8f8d88, M_PLAIN, .30f), beam, apron = S(0x2a2a2c, M_PLAIN, .45f);  // beam: the bumper
    Finish bezel = S(0x33353a, M_PLAIN, .4f), clear = S(0xb9bdc0, M_METAL, .25f, 0, .5f);
    Finish light = S(0xfffcf4, M_GLOW, .4f, .24f), grey = S(0x8a8c8e, M_PLAIN, .35f), slot = S(0x0c0c0d, M_PLAIN, .6f), gutter = S(0x1a1b1c, M_PLAIN, .7f), sill = S(0x8e8f8d, M_PLAIN, .4f);
    vec4 ground, side;
    float foot1, foot2;  // up to where the foot goes, and the band over it
    Look(int kind, int look) : old(kind != CK_MP05), cab(kind == CK_MP89C), jade(cab && !look) {
      const Finish white = S(0xd3d8dd, M_PLAIN, .20f), blue = S(0x5a88d8, M_PLAIN, .40f), green = S(0x2a6f66, M_PLAIN, .34f);
      if (jade)
        foot = white, wall = green, upper = S(0x303237, M_PLAIN, .28f), cant = green, edge = cap = S(0xb9bcbe, M_PLAIN, .35f), roof = S(0x403e3b, M_PLAIN, .7f), foot1 = 1.41f, foot2 = 1.61f;
      else
        foot = S(0x676a6f, M_PLAIN, .32f), wall = upper = white, cant = edge = cap = blue, roof = S(0x35363a, M_PLAIN, .65f), foot1 = 1.30f, foot2 = 1.32f;
      metal = S(cab ? 0x46474a : 0x37383c, M_PLAIN, .31f), panel = S(cab ? 0x606265 : 0x505256, M_PLAIN, .32f), beam = S(cab ? 0x3b3c3f : 0x35363a, M_PLAIN, .45f);
      if (!old)
        post = shell = S(0xd9d0b8, M_PLAIN, .26f), low = S(0x8c4650, M_PLAIN, .6f), ledge = S(0xb9b7b0, M_PLAIN, .4f), ceil = S(0xd2cabb, M_PLAIN, .06f, .06f), lintel = S(0xd0c7b4, M_PLAIN, .12f), pan = S(0xcfc6ae, M_PLAIN, .3f), plain = S(0x6a3a4a, M_CLOTH, .9f), floor = S(0x6c4a42, M_PLAIN, .6f);
      else if (cab)
        post = S(0x4a505c, M_PLAIN, .30f), shell = S(0xdedcd6, M_PLAIN, .24f), low = S(0x8b8d8c, M_PLAIN, .5f), ledge = S(0xc9c9c5, M_PLAIN, .4f), ceil = S(0xc6c6c2, M_PLAIN, .05f, .04f), lintel = S(0xbfbfba, M_PLAIN, .12f), pan = S(0x3f4550, M_PLAIN, .35f), plain = S(0x2f68b4, M_CLOTH, .9f), floor = S(0x94928b, M_PLAIN, .6f);
      else
        post = S(0x484b52, M_PLAIN, .30f), shell = S(0x4c4f57, M_PLAIN, .28f), low = S(0x24272c, M_PLAIN, .4f), ledge = S(0xa4a6a8, M_PLAIN, .4f), ceil = S(0x515256, M_PLAIN, .07f), lintel = S(0x77797a, M_PLAIN, .14f), pan = S(0x3c3f47, M_PLAIN, .35f), plain = S(0x55626a, M_CLOTH, .9f), floor = S(0x928a76, M_PLAIN, .6f);
      ground = floors[old ? cab ? 2 : 1 : 0], side = sides[old ? cab ? 2 : 1 : 0];
    }
    std::vector<Band> bands(float up = 0) const { return {{0, sole}, {SILL, foot}, {foot1 + up, wall}, {foot2 + up * .6f, upper}, {3.135f, slot}, {CANT, cant}, {jade ? 3.24f : 3.35f, edge}, {3.385f, gutter}}; }
  };

  // ---- pictures ----
  inline static vec4 hello, floors[3], sides[3], cloth[6], band05, bandLong, word[3], long_, note[2], toy, call, warn, grain, slats[2], rib, folds, desk;  // [3]: MP 05, MP 89 of line 4, MP 89 of line 6
  inline static std::vector<vec4> square, about, code, said, bound;  // per line: its number in a blue square, what stands right on the face, [* 2 + direction] the amber figures and the last stop; per station its name for the screens
  inline static std::vector<vec4> own[3], tag[3];  // per type (MP 05, MP 89 of line 4, of line 6), [line * 2 + direction]: the number of the train, the number of its first car
  static int which(int kind) { return kind == CK_MP05 ? 0 : kind == CK_MP89 ? 1 : 2; }
  static void speckle(Paint &p, unsigned base, const std::vector<unsigned> &c, int n, float r) {
    p.all(base);
    Rng q(7);
    for (int i = 0; i < n; i++) p.disc(c[q.i((int)c.size())], q.r(0, p.w), q.r(0, p.h), q.r(r * .5f, r), q.r(r * .4f, r), q.r(.35f, .9f));
  }
  static void twigs(Paint &p, unsigned base, unsigned fleck, unsigned line, int seed) {  // a cloth with thin lines that branch and turn by an eighth of a circle, like a map of the network
    p.all(base);
    Rng q(seed);
    for (int i = 0; i < 1400; i++) p.fill(i & 1 ? fleck : 0x0c1024, q.r(0, p.w), q.r(0, p.h), q.r(1, 4), 1.2f, i & 1 ? .35f : .22f);
    for (int k = 0; k < 3; k++) {
      vec2 a{q.r(.15f, .85f) * p.w, k ? q.r(0, p.h) : 0.f};
      int d = 2;
      for (int i = 0; i < 4; i++) {
        const float l = q.r(.18f, .42f) * p.w, t = d * PI / 4;
        const vec2 b{a.x + cosf(t) * l, a.y + sinf(t) * l};
        p.line(line, a.x, a.y, b.x, b.y, 2.6f);
        a = b, d = 2 + (q.chance(.5f) ? 1 : -1) * (i & 1 ? 0 : q.chance(.4f) ? 2 : 1);
      }
    }
  }
  static void stripes(Paint &p, bool up) {  // the velvet of the MP 05: broad bands of seven colours, ribbed
    const unsigned red = 0x962030, wine = 0x741838, plum = 0x9c2c66, violet = 0x6a3ea0, blue = 0x323a94, teal = 0x2b8f8e, lime = 0x8fa036, gold = 0xb3a03a;
    const unsigned c[] = {red, violet, blue, lime, wine, teal, blue, red, gold, lime, plum, violet, teal, red, wine, lime, gold, red, blue, violet, plum, teal, wine, gold};
    const int wide_[] = {17, 8, 11, 13, 9, 19, 7, 21, 8, 12, 9, 13, 15, 11, 8, 15, 7, 18, 12, 9, 8, 14, 10, 9};
    const float len_ = up ? p.h : p.w, wide = up ? p.w : p.h;
    float at = 0;
    for (int i = 0; at < len_; i++) {
      const float w = wide_[i % 24];
      up ? p.fill(c[i % 24], 0, at, wide, w + 1) : p.fill(c[i % 24], at, 0, w + 1, wide);
      at += w;
    }
    for (float q = 0; q < len_; q += 3) up ? p.fill(0x100818, 0, q, wide, 1.2f, .16f) : p.fill(0x100818, q, 0, 1.2f, wide, .16f);
  }
  static void paint(Atlas &A, const std::vector<TrainSigns::Line> &line) {
    floors[0] = A.add(256, 256, [](Paint &p) { speckle(p, 0x9c6056, {0x7c443c, 0x6c3a34, 0xb0766a, 0x8a5048}, 7000, 1.1f); });
    floors[1] = A.add(256, 256, [](Paint &p) { speckle(p, 0x9d9784, {0x7d7866, 0xb5af9b, 0x69654f, 0xa8a28e}, 12000, 1.0f); });
    floors[2] = A.add(256, 256, [](Paint &p) { speckle(p, 0xa2a29d, {0x7c7c78, 0xbebeb9, 0x6a6a67, 0xb0b0ab}, 12000, 1.1f); });
    sides[0] = A.add(256, 160, [](Paint &p) {  // bright stripes, each a little wider at one end than at the other
      const unsigned c[] = {0xb4343c, 0x9c2838, 0xc8803a, 0xa82c40, 0x5a2a5c, 0x82305e, 0xd88a38, 0xc84a5c, 0xb43074, 0x7a757c, 0xb43074, 0xb8323a, 0xe08a34, 0xe6a040, 0xd4562e, 0xb8303a, 0xc03478, 0x747838, 0xa82e6c, 0xc83c80};
      const float w[] = {12, 5, 6, 10, 9, 6, 9, 5, 6, 15, 5, 5, 10, 6, 11, 9, 5, 5, 8, 13};  // from below
      float a = 0, b = 0;
      for (int i = 0; i < 20; i++) {
        const float a1 = a + w[i], b1 = b + w[i] * (i % 3 == 0 ? .75f : i % 3 == 1 ? 1.05f : 1.2f);
        p.poly(c[i], {{0, a}, {256, b}, {256, i == 19 ? 160 : b1 + 1}, {0, i == 19 ? 160 : a1 + 1}});
        a = a1, b = b1;
      }
    });
    for (int i = 1; i < 3; i++) sides[i] = A.add(512, 160, [i](Paint &p) { speckle(p, i == 1 ? 0xa2a3a2 : 0x9ea09f, {0x6c6e6f, 0xcacac8, 0x808182, 0x505254}, 9000, 1.1f); });
    grain = A.add(256, 128, [](Paint &p) { speckle(p, 0x55565a, {0x2e2f33, 0x7e8084, 0x3e3f44, 0x9a9ca0}, 5000, 1.2f); });
    band05 = A.add(96, 512, [](Paint &p) { stripes(p, true); });
    bandLong = A.add(512, 96, [](Paint &p) { stripes(p, false); });
    cloth[0] = A.add(128, 128, [](Paint &p) { twigs(p, 0x2f68b4, 0x5a94d4, 0x1b2a78, 5); });   // bright blue
    cloth[1] = A.add(128, 128, [](Paint &p) { twigs(p, 0x1b2464, 0x2c3a86, 0x86b6e4, 11); });  // dark blue
    cloth[2] = A.add(128, 128, [](Paint &p) { twigs(p, 0x5a5a60, 0x74747a, 0x1a1a1e, 23); });  // grey, for the seats that fold up
    cloth[3] = A.add(128, 128, [](Paint &p) { twigs(p, 0xa8322c, 0xc85a48, 0xe8c0a8, 31); });  // red: for those who need to sit
    cloth[4] = A.add(96, 96, [](Paint &p) {  // blue-grey waves with flecks of brick
      p.all(0x414a4e);
      Rng q(9);
      for (int y = 0; y < 32; y++)
        for (int x = 0; x < 24; x++) {
          const float a = x * 4 + (y & 3), b = y * 3;
          p.line((x * 7 + y * 3) % 11 == 0 ? 0x746050 : (x / 2 + y / 5) & 1 ? 0x7c888a : 0x3c6174, a, b, a + 2.6f, b + 2.6f, 1.1f);
        }
    });
    word[0] = A.add(224, 96, [](Paint &p) { p.text("Paris", F_HELV, 78, 214, 48, 0x5080d6, 210, 1); });
    word[1] = A.add(224, 96, [](Paint &p) { p.text("metro", F_HELV, 62, 8, 42, 0x3c4650, 180, -1); });
    word[2] = A.add(384, 64, [](Paint &p) {
      p.text("Paris", F_HELV, 54, 6, 34, 0x86b8f2, 150, -1);
      p.text("metro", F_HELV, 42, 150, 30, 0xe4e8ec, 200, -1);
    });
    long_ = A.add(416, 64, [](Paint &p) {
      p.text("Paris", F_HELV, 66, 4, 34, 0x7ab4f4, 180, -1);
      p.text("metro", F_HELV, 56, 176, 31, 0xeef1f4, 200, -1);
    });
    for (int i = 0; i < 2; i++)  // what one ought to know, on the posts beside the doors
      note[i] = A.add(64, 128, [i](Paint &p) {
        p.all(i ? 0x2a2f3a : 0xeceeee);
        p.fill(0x1f4a9c, 0, 112, 64, 16);
        p.text(i ? "Alarm" : "On board", F_HELV, 12, 5, 120, 0xffffff, 54, -1);
        for (int k = 0; k < 11; k++) p.fill(i ? 0xb8bcc4 : 0x5c6066, k % 4 ? 12 : 5, 104 - k * 5.f, 26 + (k * 17) % 24, 2, .9f);
        p.fill(i ? 0xe8c23a : 0xd8dce0, 5, 5, 54, 38);
        p.text(i ? "HOLD ON" : "PLAN", F_HELV, 12, 32, i ? 30 : 36, 0x202428, 50);
        for (int k = 0; k < 4 && !i; k++) p.line(k & 1 ? 0xc03b6e : 0x2c55a8, 8 + k * 6, 8, 54 - k * 9, 28, 1.4f);
        if (i) p.text("strong brakes", F_HELV, 8, 32, 14, 0x202428, 50);
      });
    hello = A.add(128, 128, [](Paint &p) {  // a round sticker on the windows of line 6
      p.disc(0xf2f4f6, 64, 64, 60);
      p.ring(0x24337a, 64, 64, 60, 5);
      p.text("Welcome", F_HELV, 20, 64, 92, 0x1a1e40, 90);
      p.text("on board!", F_HELV, 20, 64, 72, 0x1a1e40, 92);
      p.fill(0x24337a, 14, 34, 100, 14);
      for (int k = 0; k < 6; k++) p.fill(0xdfe6f2, 24 + k * 13.f, 38, 9, 6), p.disc(0x24337a, 26 + k * 13.f, 33, 3);
      p.poly(0x24337a, {{96, 48}, {112, 48}, {105, 58}, {104, 82}, {103, 58}});
      for (int k = 0; k < 5; k++) p.ring(0x24337a, 32 + k * 16.f, 20, 7, 2.5f);
    });
    call = A.add(48, 96, [](Paint &p) {  // the box to speak to the staff
      p.all(0xd9d0b8);
      p.fill(0xe8bc1c, 6, 10, 36, 40);
      p.text("HELP", F_HELV, 14, 24, 38, 0x202020, 32);
      p.fill(0x3a3a3a, 10, 16, 28, 8);
      for (int y = 0; y < 5; y++)
        for (int x = 0; x < 5; x++) p.disc(0x4a4640, 12 + x * 6.f, 62 + y * 6.f, 1.4f);
    });
    for (int i = 0; i < 2; i++) slats[i] = A.add(96, 64, [i](Paint &p) {  // ribs in front of a loudspeaker: black, on the older ones like the post
      p.all(i ? 0x4a4d55 : 0x2c2d30);
      for (int y = 1; y < 64; y += 5) p.fill(i ? 0x1c1d21 : 0x08080a, 0, y, 96, 2.6f);
    });
    warn = A.add(48, 96, [](Paint &p) {  // on the glass of the doors
      p.all(0xe2b81e);
      p.text("CAUTION", F_HELV, 11, 24, 84, 0x1c1c1c, 44);
      p.poly(0x1c1c1c, {{8, 30}, {40, 30}, {24, 72}});
      p.poly(0xe2b81e, {{13, 34}, {35, 34}, {24, 62}});
      p.fill(0x1c1c1c, 22.5f, 42, 3, 12), p.disc(0x1c1c1c, 24, 38, 1.8f);
      p.fill(0xf0efe8, 0, 0, 48, 24);
      p.text("MIND YOUR", F_HELV, 8, 24, 17, 0x1c1c1c, 44);
      p.text("FINGERS", F_HELV, 8, 24, 7, 0x1c1c1c, 44);
    });
    rib = A.add(128, 32, [](Paint &p) {  // where air is drawn in
      p.all(0x2a2927);
      for (int x = 1; x < 128; x += 4) p.fill(0x0c0b0a, x, 0, 2, 32);
      p.fill(0x3a3836, 0, 15, 128, 2);
    });
    toy = A.add(512, 128, [&](Paint &p) {  // the shelf under the front window of a train without a driver is printed as a desk to play with
      p.all(0x2f9d94);
      auto glass = [&](float x, float y, float w, float h) { p.fill(0x14282c, x, y, w, h), p.frame(0x2f9d94, -9, 1); };
      glass(16, 72, 84, 48), glass(16, 10, 100, 52), glass(392, 10, 30, 80), glass(90, 66, 34, 46), glass(180, 14, 152, 40), glass(470, 14, 36, 34), glass(470, 56, 36, 34);
      p.text("DRIVING IS", F_HELV, 11, 22, 50, 0x9fe6d8, 90, -1);
      p.text("FOR CHILDREN ONLY", F_HELV, 11, 22, 36, 0x9fe6d8, 88, -1);
      p.text("YOUR TURN!", F_HELV, 13, 22, 19, 0xf0f4f0, 90, -1);
      p.text("METRO LINE AT YOUR SERVICE", F_HELV, 11, 188, 44, 0x9fe6d8, 138, -1);
      for (int k = 0; k < 3; k++) p.fill(0x6fb8b0, 188, 34 - k * 7.f, 60 + (k * 37) % 70, 3), p.fill(0x6fb8b0, 24, 110 - k * 9.f, 30 + (k * 23) % 40, 3);
      for (float x : {150.f, 192.f, 316.f, 356.f}) p.disc(0x16343a, x, 92, 15, 11), p.ring(0x9fe6d8, x, 92, 8, 1.5f), p.line(0xe8f4f0, x, 92, x + 6, 97, 1.5f);
      p.fill(0x101a1c, 228, 76, 52, 38);
      p.text("36", F_HELV, 26, 254, 95, 0x86e8c4, 40);
      for (int k = 0; k < 6; k++) p.disc(k % 3 == 1 ? 0xb02a2a : 0x16343a, 136 + (k % 3) * 18.f, k < 3 ? 26 : 46, 6.5f), p.disc(0xe8f0ec, 136 + (k % 3) * 18.f, k < 3 ? 26 : 46, 3), p.disc(0x16343a, 344 + (k % 3) * 18.f, k < 3 ? 26 : 46, 6.5f), p.disc(0xe8f0ec, 344 + (k % 3) * 18.f, k < 3 ? 26 : 46, 3);
      for (int k = 0; k < 8; k++) p.disc(k & 1 ? 0xe05040 : 0xf0f0e8, 110 + (k % 4) * 7.f + (k > 3 ? 272 : 0), 118, 2);
      p.disc(0xf2b81c, 444, 34, 17, 15);
      p.text("STOP", F_HELV, 12, 444, 34, 0x2a2410, 28);
      for (int k = 0; k < 12; k++) p.fill(0x16343a, 428 + (k % 4) * 9.f, 58 + (k / 4) * 9.f, 6, 6);
    });
    folds = A.add(256, 8, [](Paint &p) {  // thick folds of rubber, a frame in their middle
      for (int x = 0; x < 256; x++) {
        const float t = fmodf(x / 256.f * 14, 1.f), k = std::max(0.f, sinf(t * PI)), l = 14 + 74 * k * k + (t > .3f && t < .5f ? 26 : 0);
        const unsigned g = (unsigned)l, f = x > 119 && x < 137 ? 0x1c1c1f : g << 16 | g << 8 | (g + 3);
        p.fill(f, x, 0, 1.1f, 8);
      }
    });
    desk = A.add(128, 128, [](Paint &p) {  // the face of the driver's dial
      p.all(0x5d6a86);
      p.disc(0x15171a, 64, 64, 56);
      for (int k = 0; k <= 16; k++) {
        const float a = PI * 1.25f - k * PI * 1.5f / 16;
        p.line(0xe8eaec, 64 + cosf(a) * (k & 1 ? 46 : 40), 64 + sinf(a) * (k & 1 ? 46 : 40), 64 + cosf(a) * 52, 64 + sinf(a) * 52, k & 1 ? 1.5f : 3);
      }
      p.line(0xe8401c, 64, 64, 34, 84, 4);
      p.disc(0xd0d2d4, 64, 64, 6);
      p.text("km/h", F_HELV, 13, 64, 34, 0xe8eaec, 40);
    });
    square.assign(line.size(), {}), about = square, code.assign(line.size() * 2, {}), bound = code;
    for (int k = 0; k < 3; k++) own[k] = tag[k] = code;
    for (size_t l = 0; l < line.size(); l++) {
#ifndef TRAINS_ALONE
      const MetroLine &m = gMetro.line[l];
      if (!TrainMp05::has(m.car.kind) && !(m.twins && TrainMp05::has(m.twin.kind))) continue;
#endif
      square[l] = A.add(96, 96, [&](Paint &p) {
        const float r = 18;
        p.fill(0x5080d6, r, 0, 96 - 2 * r, 96), p.fill(0x5080d6, 0, r, 96, 96 - 2 * r);
        for (int i = 0; i < 4; i++) p.disc(0x5080d6, i & 1 ? 96 - r : r, i & 2 ? 96 - r : r, r);
        p.text(line[l].name, F_HELV, 68, 48, 48, 0xf4f6f8, 78);
      });
      about[l] = A.add(192, 48, [&](Paint &p) {
        p.ring(0xe6e8ea, 26, 24, 19, 4.5f);
        p.text(line[l].name, F_HELV, 24, 26, 24, 0xe6e8ea, 26);
        p.text("LINE", F_HELV, 30, 56, 24, 0xe6e8ea, 130, -1);
      });
      for (int k = 0; k < 6; k++) {
        const int kind = k / 2 == 0 ? CK_MP05 : k / 2 == 1 ? CK_MP89 : CK_MP89C, d = k & 1;
#ifndef TRAINS_ALONE
        if (m.car.kind != kind && !(m.twins && m.twin.kind == kind)) continue;
#endif
        // as they are numbered: from 501 on line 1, 31 to 41 on line 4; the MP 89 from 1
        const int n = kind == CK_MP89 ? 5 + d * 11 : kind == CK_MP89C ? 15 + d * 21 : !strcmp(line[l].name, "1") ? 512 + d * 36 : 34 + d * 3;
        own[k / 2][l * 2 + d] = A.add(96, 60, [&](Paint &p) { p.text(fmt("%02d", n).c_str(), F_HELV, 56, 48, 30, 0xf2f4f6, 94); });
        tag[k / 2][l * 2 + d] = A.add(128, 24, [&](Paint &p) { p.text(fmt(kind == CK_MP05 ? "S%d RA %d" : kind == CK_MP89 ? "S%d CA %02d" : "89 S %d%02d", kind == CK_MP89C ? 0 : 1 + d, kind == CK_MP89C ? n * 2 - 1 + d : kind == CK_MP05 && n < 100 ? n + 550 : n).c_str(), F_HELV, 22, 64, 12, 0x2a3f78, 124); });
      }
      for (int d = 0; d < 2; d++) {
        code[l * 2 + d] = A.add(128, 56, [&](Paint &p) {  // figures of amber bars
          p.all(0x0a0908);
          static const uint8_t bar[] = {0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f};
          const std::string n = fmt("%04d", (int)((639 + l * 131 + d * 477) % 1000));
          for (int i = 0; i < 4; i++) {
            const float x = 10 + i * 29.f, w = 17, h = 19;
            const vec2 e[7][2] = {{{0, 2 * h}, {w, 2 * h}}, {{w, h}, {w, 2 * h}}, {{w, 0}, {w, h}}, {{0, 0}, {w, 0}}, {{0, 0}, {0, h}}, {{0, h}, {0, 2 * h}}, {{0, h}, {w, h}}};
            for (int k = 0; k < 7; k++) p.line(bar[n[i] - '0'] >> k & 1 ? 0xff6420 : 0x1c1412, x + 1 + e[k][0].x, 9 + e[k][0].y, x + 1 + e[k][1].x, 9 + e[k][1].y, 4);
          }
        });
        bound[l * 2 + d] = A.add(320, 40, [&](Paint &p) { p.text(line[l].end[d], F_HELV, 32, 2, 20, 0x1b2270, 316, -1); });
      }
    }
#ifndef TRAINS_ALONE
    said.assign(gMetro.stn.size(), {});
    for (auto &l : gMetro.line)
      for (auto &q : l.stop)
        if (l.trains > 0 && l.car.kind == CK_MP05 && said[q.station].z == 0) said[q.station] = A.add(320, 40, [&](Paint &p) { p.text(gMetro.stn[q.station].name, F_HELV, 32, 2, 20, 0x1b2270, 316, -1); });
#endif
  }

  // ---- the outline ----
  static const TrainSkin &skin() {
    static const TrainSkin k{{{SILL, 1.170f}, {1.64f, 1.170f}, {1.86f, 1.160f}, {2.33f, 1.135f}, {2.80f, 1.090f}, {3.03f, 1.070f}, {3.12f, 1.055f}, {CANT, 1.045f}, {3.25f, 1.040f}, {3.38f, .920f}, {3.42f, .900f}}};
    return k;
  }
  // The front leans back by 24 degrees below a cap, is a little bowed, and meets the sides in a bevel that ends at a slanting seam. All by the height:
  static float back(float y) { static const std::vector<vec2> t{{.95f, .27f}, {1.08f, .10f}, {1.42f, .07f}, {1.66f, .07f}, {1.81f, .14f}, {3.06f, .69f}, {CANT, .76f}, {3.30f, .90f}, {3.42f, 1.35f}}; return Kit::tab(t, y); }           // s of its middle
  static float half(float y) { static const std::vector<vec2> t{{.95f, 1.04f}, {1.08f, 1.055f}, {1.66f, 1.050f}, {1.81f, 1.045f}, {3.06f, .975f}, {CANT, .970f}, {3.30f, .940f}, {3.42f, .920f}}; return Kit::tab(t, y); }           // where the bevel begins
  static float seam(float y) { static const std::vector<vec2> t{{.95f, .92f}, {1.08f, .80f}, {1.42f, .52f}, {1.66f, .41f}, {1.81f, .48f}, {3.06f, 1.0f}, {CANT, 1.04f}, {3.25f, 1.08f}, {3.38f, 1.32f}, {3.42f, 1.50f}}; return Kit::tab(t, y); }  // s of the seam
  static constexpr float BOW = .155f;
  static float slim(float s) { return .031f * clampf(2.4f - s, 0, 2); }  // the first metres are narrower
  static const std::vector<float> &steps() { static const std::vector<float> y{.95f, 1.08f, 1.42f, 1.66f, 1.81f, 3.06f, CANT, 3.25f, 3.30f, 3.38f, 3.42f}; return y; }  // where those bend
  static K::Surf face(float N) { return [N](float u, float y) { return vec3{N - back(y) - BOW * u * u, y, u}; }; }
  static K::Surf bevel(float N, float w) {  // from the face at u = 0 to the side at u = w
    return [N, w](float u, float y) {
      const float h = half(y), t = u * w, s = seam(y);
      return vec3{lerp(N - back(y) - BOW * h * h, N - s, t), y, w * lerp(h, skin().at(y) - slim(s), t)};
    };
  }
  static K::Surf flank(const Rolling &q, float s, bool front) {
    const float N = front ? q.nose : 99;
    return [N, s](float x, float y) { return vec3{x, y, s * (skin().at(y) - slim(N - x))}; };
  }
  static K::Surf lining(const Rolling &q, float s, bool front) {
    const float N = front ? q.nose : 99;
    return [N, s](float x, float y) { return A::inside(skin(), x, y, s) - vec3{0, 0, s * slim(N - x)}; };
  }
  static Cut across(float a, float b) { return {-half(a), half(a), a, b, 0, half(a) - half(b), half(b) - half(a)}; }  // the face between two heights

  static vec4 part(vec4 r, float u0, float u1, float v0, float v1) { return {lerp(r.x, r.z, u0), lerp(r.y, r.w, v0), lerp(r.x, r.z, u1), lerp(r.y, r.w, v1)}; }
  // Which piece of cloth goes on a cushion. i: a number for the place, so that no two look the same. what: 0 to sit on, 1 the back, 2 for the head, 3 folded up.
  static vec4 cutting(int kind, int what, int i, bool wall, bool dark) {
    const float a = fmodf(i * .371f + what * .23f, 1.f);
    if (kind == CK_MP05) {
      const float w = what == 2 ? .10f : what == 0 ? .22f : .19f, b = a * (1 - w);
      return what == 0 ? part(bandLong, b, b + w, 0, 1) : part(band05, 0, 1, b, b + w);  // to sit on: stripes from front to back; to lean on: across
    }
    if (kind == CK_MP89) return part(cloth[4], 0, 1, 0, what == 2 ? .5f : 1);
    const vec4 c = cloth[wall ? (i % 3 == 0 ? 3 : 0) : what == 3 && dark ? 2 : dark ? 1 : 0];
    const bool m = i & 1;
    return part(c, m ? 1 : 0, m ? 0 : 1, what == 2 ? a * .6f : 0, what == 2 ? a * .6f + .4f : 1);
  }

  // A cushion with round corners that follows the line pts, {forward, up}, with a piece of cloth on it. lean: how much narrower it gets on each side towards its end.
  static void pad(K &t, vec3 o, vec3 F_, vec3 L, float half, const std::vector<vec2> &pts, float to, float r, vec4 uv, float lean = 0) {
    std::vector<float> at{0};
    for (size_t i = 0; i + 1 < pts.size(); i++) at.push_back(at.back() + len(pts[i + 1] - pts[i]));
    const K::Surf s = [&](float u, float v) {
      size_t i = 0;
      while (i + 2 < pts.size() && v > at[i + 1]) i++;
      const vec2 p = pts[i] + (pts[i + 1] - pts[i]) * ((v - at[i]) / (at[i + 1] - at[i]));
      return o + L * u + F_ * p.x + vec3{0, p.y, 0};
    };
    const std::vector<float> ys = t.ys, ub = t.ub;
    t.ys.assign(at.begin() + 1, at.end() - 1), t.ub.clear();
    const float side = dot(cross(L, vec3{0, 1, 0}), F_) > 0 ? to : -to;
    const Cut c{-half, half, 0, at.back(), r, lean, -lean};
    const size_t n = t.m.out->v.size();
    t.sheet(t.m, s, side, c, {{-9, S(0xffffff, M_SIGN, .85f)}});
    for (size_t i = n; i < t.m.out->v.size(); i++) {
      vec2 &q = t.m.out->v[i].uv;
      q = {lerp(uv.x, uv.z, clampf(q.x / half * .5f + .5f, 0, 1)), lerp(uv.y, uv.w, clampf(q.y / at.back(), 0, 1))};
    }
    t.ys = ys, t.ub = ub;
  }

  // A row of seats across the car (back is 1 or -1), or a bench along the wall. Shells with a rim, cushions let into them, a roll for the head, a rail round it all;
  // and behind each back across the car, towards the door, a seat that is folded up.
  static void chair(K &t, const Rolling &q, const MetroNow::Seat &c, const Look &p, int no, bool box) {  // box: a bench that stands on one
    const bool wall = c.back == 0;
    const float w = wall ? sgn(c.z0 + c.z1) : 0;
    const vec3 F_ = wall ? vec3{0, 0, -w} : vec3{-(float)c.back, 0, 0}, L = wall ? vec3{1, 0, 0} : vec3{0, 0, 1};
    const float a = wall ? c.x0 : c.z0, b = wall ? c.x1 : c.z1, W = (b - a) * .5f, D = .45f;
    const vec3 mid = wall ? vec3{(a + b) * .5f, c.y, w > 0 ? c.z1 : c.z0} : vec3{c.back > 0 ? c.x1 : c.x0, c.y, (a + b) * .5f};
    const bool dark = !wall && (c.z0 + c.z1) * (c.x0 + c.x1) > 0;
    if (t.fine == K::FAR) {
      t.bend(mid, F_, L, W, {{D, .42f}, {.08f, .42f}, {.03f, .97f}}, 1, p.plain);
      t.bend(mid, F_, L, W, {{D, .40f}, {wall ? 0 : -.04f, .40f}, {wall ? 0 : -.04f, .97f}}, -1, p.shell);
      return;
    }
    const int n = std::max(1, (int)((b - a) / .37f));
    const float ww = 2 * W / n;
    const Finish print = S(0xffffff, M_SIGN, .85f);
    const bool full = t.fine == K::BODY;
    if (t.big()) {
      const std::vector<vec2> in{{D, .385f}, {D - .015f, .412f}, {.105f, .400f}, {.070f, .45f}, {.035f, .785f}}, rear{{D, .355f}, {D - .03f, .340f}, {.02f, .330f}, {-.010f, .40f}, {-.012f, .785f}};
      for (int i = 0; i < (full ? n : 1); i++) {
        const float h = full ? ww * .5f - .001f : W;
        const vec3 o = mid + L * (full ? -W + ww * (i + .5f) : 0.f);
        t.bend(o, F_, L, h, in, 1, p.shell);
        if (full && p.cab && !wall) {  // on line 6 cloth shows between the seats folded up behind it
          t.bend(o, F_, L, h, {rear[0], rear[1], rear[2]}, -1, p.shell);
          t.bend(o, F_, L, h, {rear[2], rear[3], rear[4]}, -1, S(dark ? 0x1b2464 : 0x2f68b4, M_CLOTH, .9f));
        } else if (full || !wall)
          t.bend(o, F_, L, h, full ? rear : std::vector<vec2>{rear[0], rear[2], rear[4]}, -1, wall ? p.pan : p.shell);
        for (float s : {-1.f, 1.f})
          if (full || !wall) t.cheek(o + L * (s * h), F_, L * s, full ? in : std::vector<vec2>{in[0], in[2], in[4]}, full ? rear : std::vector<vec2>{rear[0], rear[2], rear[4]}, p.shell);
      }
      for (int i = 0; i < n; i++) {
        const vec3 o = mid + L * (-W + ww * (i + .5f));
        const float h = ww * .5f - .030f;
        const vec4 seat = cutting(q.kind, 0, no * 3 + i, wall, dark), lean = cutting(q.kind, 1, no * 3 + i, wall, dark);
        if (full) {
          pad(t, o, F_, L, h, {{D - .030f, .413f}, {D - .055f, .432f}, {.125f, .418f}}, 1, .045f, seat);
          pad(t, o, F_, L, h, {{.090f, .455f}, {.076f, .61f}, {.050f, .755f}}, 1, .040f, lean);
        } else {
          t.bend(o, F_, L, h, {{D - .030f, .425f}, {.125f, .415f}}, 1, print, &seat);
          t.bend(o, F_, L, h, {{.080f, .455f}, {.050f, .755f}}, 1, print, &lean);
        }
        if (wall) continue;
        const vec4 fold = cutting(q.kind, 3, no * 5 + i, false, dark);  // the seat behind it, folded up
        const vec3 r = o - F_ * .012f;
        const float g = ww * .5f - .018f;
        if (full) {
          t.bend(r, F_, L, g, {{0, .775f}, {-.066f, .770f}, {-.075f, .735f}, {-.075f, .405f}, {-.066f, .370f}, {0, .365f}}, 1, p.shell);
          for (float s : {-1.f, 1.f}) t.cheek(r + L * (s * g), F_, L * s, {{0, .365f}, {0, .775f}}, {{-.070f, .385f}, {-.070f, .755f}}, p.shell);
        }
        if (full)
          pad(t, r, F_, L, g - .034f, {{-.079f, .400f}, {-.079f, .742f}}, -1, .030f, fold);
        else
          t.bend(r, F_, L, g - .036f, {{-.03f, .405f}, {-.03f, .740f}}, -1, print, &fold);
      }
      // the roll for the head, between two cheeks of the shell
      const float h = W - .004f;
      const vec4 roll = cutting(q.kind, 2, no * 7, wall, dark);
      const std::vector<vec2> f{{.075f, .795f}, {.060f, .940f}, {.030f, .970f}}, r{{-.045f, .795f}, {-.035f, .940f}, {-.010f, .970f}};
      if (!wall) {
        if (full) {
          pad(t, mid, F_, L, W - .062f, f, 1, 0, roll, .040f);
          pad(t, mid, F_, L, W - .062f, r, -1, 0, roll, .040f);
          for (float s : {-1.f, 1.f}) {  // wings, broad below
            const float y[] = {.775f, .845f, .945f, .985f}, in[] = {.060f, .073f, .092f, .100f}, out[] = {.002f, .024f, .044f, .054f}, a[] = {.086f, .080f, .072f, .032f}, b[] = {-.056f, -.052f, -.046f, -.012f};
            auto at = [&](int i, bool o, bool back) { return mid + L * (s * (W - (o ? out[i] : in[i]))) + F_ * (back ? b[i] : a[i]) + vec3{0, y[i], 0}; };
            for (int i = 0; i < 3; i++) {
              Dig::face(t.m, at(i, 0, 0), at(i, 1, 0), at(i + 1, 1, 0), at(i + 1, 0, 0), F_ + vec3{0, i == 2 ? 1.f : .1f, 0}, p.shell);
              Dig::face(t.m, at(i, 0, 1), at(i, 1, 1), at(i + 1, 1, 1), at(i + 1, 0, 1), vec3{0, i == 2 ? 1.f : .1f, 0} - F_, p.shell);
              Dig::face(t.m, at(i, 1, 0), at(i, 1, 1), at(i + 1, 1, 1), at(i + 1, 1, 0), L * s, p.shell);
              if (i) Dig::face(t.m, at(i, 0, 0), at(i, 0, 1), at(i + 1, 0, 1), at(i + 1, 0, 0), L * -s, p.shell);
            }
            Dig::face(t.m, at(3, 0, 0), at(3, 1, 0), at(3, 1, 1), at(3, 0, 1), {0, 1, 0}, p.shell);
          }
        } else {
          t.bend(mid, F_, L, W - .080f, {f[0], f[2]}, 1, print, &roll);
          t.bend(mid, F_, L, W - .080f, {r[0], r[2]}, -1, print, &roll);
          for (float s : {-1.f, 1.f}) {
            for (int e = 0; e < 2; e++) Dig::face(t.m, mid + L * (s * (W - .080f)) + F_ * (e ? r[0] : f[0]).x + vec3{0, .78f, 0}, mid + L * (s * W) + F_ * (e ? r[0] : f[0]).x + vec3{0, .78f, 0}, mid + L * (s * (W - .045f)) + F_ * .01f + vec3{0, .98f, 0}, mid + L * (s * (W - .080f)) + F_ * .01f + vec3{0, .98f, 0}, e ? -F_ : F_, p.shell);
          }
        }
      } else {
        t.bend(mid, F_, L, h, {f[0], f[2]}, 1, p.shell);
        t.bend(mid, F_, L, h, {{.028f, .972f}, {-.015f, .972f}}, 1, p.shell);
      }
      if (wall && !box) {  // it hangs on the wall, but for a foot at the end by the passage
        t.bend(mid, F_, L, W - .005f, {{D - .03f, .35f}, {D - .09f, .285f}, {0, .27f}}, 1, p.shell);
        for (float s : {-1.f, 1.f}) t.cheek(mid + L * (s * (W - .005f)), F_, L * s, {{0, .27f}, {0, .37f}}, {{D - .09f, .285f}, {D - .03f, .35f}}, p.shell);
        const float e = (a + b) * .5f > 0 ? 1.f : -1.f;
        const vec3 o = mid + L * (e * (W - .055f));
        t.bend(o, F_, L, .05f, {{D - .13f, 0}, {D - .13f, .30f}}, 1, p.pan);
        if (full)
          for (float s : {-1.f, 1.f}) t.cheek(o + L * (s * .05f), F_, L * s, {{0, 0}, {0, .30f}}, {{D - .13f, 0}, {D - .13f, .30f}}, p.pan);
      } else if (wall) {
        t.bend(mid, F_, L, W, {{D - .10f, .02f}, {D - .06f, .37f}}, 1, p.pan);
        for (float s : {-1.f, 1.f}) t.cheek(mid + L * (s * W), F_, L * s, {{0, .02f}, {0, .37f}}, {{D - .10f, .02f}, {D - .06f, .37f}}, p.pan);
      } else {  // it hangs on the wall by a beam and a bracket
        t.bend(mid, F_, L, W - .01f, {{D - .06f, .345f}, {D - .08f, .27f}, {0, .27f}, {-.02f, .345f}}, 1, p.pan);
        const float s = mid.z < 0 ? 1.f : -1.f;
        const vec3 o{mid.x, mid.y, s > 0 ? a : b};
        for (float e : {.10f, .32f}) Dig::face(t.m, o + F_ * e + vec3{0, .27f, 0}, o + F_ * e + vec3{0, .27f, s * .34f}, o + F_ * e + vec3{0, .08f, 0}, o + F_ * e + vec3{0, .27f, 0}, e < .2f ? -F_ : F_, p.pan);
        if (full) Dig::face(t.m, o + F_ * .10f + vec3{0, .27f, s * .34f}, o + F_ * .32f + vec3{0, .27f, s * .34f}, o + F_ * .32f + vec3{0, .08f, 0}, o + F_ * .10f + vec3{0, .08f, 0}, {0, -1, s}, p.pan);
      }
    }
    if (wall ? t.fine == K::BODY : t.big()) {
      if (wall) {  // a rail for the arm at the end by the door
        const float e = (a + b) * .5f > 0 ? -1.f : 1.f;
        const vec3 o = mid + L * (e * (W - .02f));
        t.bar({o + F_ * .03f + vec3{0, .64f, 0}, o + F_ * .29f + vec3{0, .64f, 0}, o + F_ * .35f + vec3{0, .60f, 0}, o + F_ * .37f + vec3{0, .45f, 0}, o + F_ * .33f + vec3{0, .385f, 0}, o + F_ * .24f + vec3{0, .37f, 0}}, .014f, p.steel, 5);
      } else {
        const float r = .016f, H = 1.075f, y0 = .36f;
        std::vector<vec3> o;
        auto at = [&](float l, float f, float y) { o.push_back(mid + L * l + F_ * f + vec3{0, y, 0}); };
        at(-W - .012f, .05f, y0), at(-W - .012f, .0f, .93f);
        if (full) at(-W + .015f, -.008f, 1.045f);
        at(-W + .080f, -.01f, H), at(W - .080f, -.01f, H);
        if (full) at(W - .015f, -.008f, 1.045f);
        at(W + .012f, .0f, .93f), at(W + .012f, .05f, y0);
        t.bar(o, r, p.steel, 5);
      }
    }
  }

  // The post between a door and the window beside it: notices on it, a loudspeaker on top, a rail. x: its middle, e: 1 if the door is ahead of it.
  static void post(K &t, const Rolling &q, const Look &p, const K::Surf &in, float x, float s, float e, int no, bool high = false) {  // high: over a bench
    const float w = .145f, F = q.floor, y0 = F + (high ? .97f : .68f);
    auto at = [&](float dx, float y, float d) { return in(x + dx, y) - vec3{0, 0, s * d}; };
    if (t.big()) {
      const vec3 to{0, 0, -s};
      Dig::face(t.m, at(-w, y0, .09f), at(w, y0, .09f), at(w, 2.99f, .06f), at(-w, 2.99f, .06f), to, p.post);
      if (t.fine == K::FAR) return;
      for (float d : {-1.f, 1.f}) Dig::face(t.m, at(d * w, y0 - .06f, 0), at(d * w, 2.99f, 0), at(d * w, 2.99f, .06f), at(d * w, y0, .09f), {d, 0, 0}, p.post);
      Dig::face(t.m, at(-w, y0 - .10f, 0), at(w, y0 - .10f, 0), at(w, y0, .09f), at(-w, y0, .09f), {0, -1, -s}, p.post);
      // the loudspeaker leans forward out of it
      const float a = 2.76f, b = 2.96f;
      Dig::face(t.m, at(-w, a, .15f), at(w, a, .15f), at(w, b, .125f), at(-w, b, .125f), to, p.post);
      for (float d : {-1.f, 1.f}) Dig::face(t.m, at(d * w, a, .06f), at(d * w, a, .15f), at(d * w, b, .125f), at(d * w, b, .05f), {d, 0, 0}, p.post);
      Dig::face(t.m, at(-w, a, .06f), at(w, a, .06f), at(w, a, .15f), at(-w, a, .15f), {0, -1, 0}, p.post);
      if (t.fine == K::BODY) t.bar({at(e * (w - .03f), y0 + .07f, .06f), at(e * (w - .015f), y0 + .13f, .13f), at(e * (w - .015f), 2.66f, .115f), at(e * (w - .03f), 2.72f, .05f)}, .015f, p.steel, 5);
      return;
    }
    const vec3 r{-s * .115f, 0, 0};
    auto put = [&](vec4 uv, float y, float h, float d, float k, float x1 = 0) {
      const vec3 a = at(x1, y - h, d), b = at(x1, y + h, d - .012f * h);
      K::pic(t.m, (a + b) * .5f, r * k, (b - a) * .5f, uv, .4f);
    };
    const vec3 a = at(0, 2.766f, .1525f), b = at(0, 2.954f, .1290f);
    K::pic(t.m, (a + b) * .5f, r * 1.23f, (b - a) * .5f, slats[p.old], .4f);
    put(note[no & 1], 2.44f, .20f, .092f, .86f, -e * .02f);
    if (no % 3 == 0) {  // the box to call for help
      const vec3 c = at(-e * .02f, 2.05f, .10f);
      t.m.st = p.post;
      t.m.bbox(c - vec3{.07f, .15f, .035f}, c + vec3{.07f, .15f, .035f});
      K::pic(t.m, c - vec3{0, 0, s * .038f}, {-s * .055f, 0, 0}, {0, .13f, 0}, call, .4f);
    }
  }

  // The end wall with the way through, at w * E.
  static void gangway(K &t, const Rolling &q, const Look &p, float w) {
    const TrainSkin &k = skin();
    const float a = q.way + .02f, T = 3.06f;
    auto wall = [&](float x) {
      return [&k, a, x](float u, float y) {
        const float r = k.at(y), i = std::min(a, r), v = fabsf(u);
        return vec3{x, y, v < a ? u * i / a : sgn(u) * lerp(i, r, (v - a) / (1.3f - a))};
      };
    };
    const std::vector<float> ys = t.ys;
    t.ys = {1.64f, 2.3f, 2.8f, 3.12f, 3.25f, 3.38f};
    t.ub = {-a, a};
    const Cut way{-q.way, q.way, q.floor, T, .32f, 0, 0, 0};
    const Finish ribs = S(0x17181a, M_RUBBER, .7f);
    t.sheet(t.m, wall(w * q.end), -w, {-1.3f, 1.3f, .97f, k.top()}, {{0, ribs}}, {way});
    t.sheet(t.m, wall(w * (q.end - .10f)), w, {-1.3f, 1.3f, q.floor, 3.13f}, {{0, p.post}}, {way});
    t.rim(t.m, wall(w * q.end), -w, way, {{0, .02f}, {0, -.10f}}, ribs, q.floor + .01f);
    if (t.fine != K::FAR) t.rim(t.m, wall(w * (q.end - .10f)), w, way, t.fine == K::BODY ? std::vector<vec2>{{.085f, 0}, {.075f, .030f}, {.030f, .034f}, {0, .010f}, {0, -.12f}} : std::vector<vec2>{{.085f, .01f}, {0, .03f}, {0, -.12f}}, ribs, q.floor + .01f);
    t.ub.clear();
    t.ys = ys;
  }

  static void car(K &t, const Rolling &q, bool front) {
    const Look p(q.kind, q.look);
    const TrainSkin &k = skin();
    const float E = q.end, D = q.dw, F = q.floor, N = q.nose, P = q.pitch - 4.5f, xe = front ? q.door(2) + D : E, xi = front ? p.cab ? q.cab : N - 1.12f : E - .10f;
    const std::vector<float> bends = t.fine == K::FAR ? std::vector<float>{1.9f, 2.6f} : t.fine == K::MID ? std::vector<float>{1.75f, 2.33f, 2.80f} : std::vector<float>{1.64f, 1.86f, 2.33f, 2.80f, 3.03f};
    t.ys = bends;
    const std::vector<Band> bands = p.bands();
    for (float s : {-1.f, 1.f}) {
      const K::Surf out = flank(q, s, front), in = lining(q, s, front);
      for (int i = 0; i < (front ? 3 : 4); i++) {
        const float x0 = i ? q.door(i - 1) + D : -E, x1 = i < 3 ? q.door(i) - D : E, g = 1.275f - D + P * .2f, h = 1.275f - D;
        const Cut win{i ? i < 3 ? x0 + g : x0 + h : x0 + .375f, i < 3 ? i ? x1 - g : x1 - h : x1 - .375f, 1.885f, 2.965f, .050f};
        const float m = (win.x0 + win.x1) * .5f;
        if (t.big()) {
          t.sheet(t.m, out, s, {x0, x1, .97f, CANT}, bands, {win});
          t.sheet(t.m, in, s, {x0, x1, F, HEAD}, t.fine == K::BODY ? std::vector<Band>{{0, p.old ? p.low : p.post}, {1.80f, p.ledge}, {1.855f, p.rubber}} : std::vector<Band>{{0, p.low}, {1.855f, p.rubber}}, {win}, 0, -s);
          A::frame(t, out, s, win, k.wall, p.rubber, p.rubber, p.pane);
          t.fill(out, s, {win.x0, win.x1, 2.64f, 2.70f}, -.012f, p.rubber);  // the bar under the part that tilts
          for (float x : {x0, x1}) A::jamb(t, k, x, .97f, HEAD, s, x == x0 ? -1.f : 1.f, p.rubber);
          if (t.fine != K::FAR) {  // along the floor a foot of metal
            const float d = i ? .012f : 0.f, e = i < 3 ? .012f : 0.f, z = in(m, F + .085f).z - s * .004f;
            Dig::face(t.m, {x0 + d, F, s * 1.01f}, {x1 - e, F, s * 1.01f}, {x1 - e, F + .085f, z}, {x0 + d, F + .085f, z}, {0, .4f, -s}, p.sill);
            for (float x : {x0 + d, x1 - e}) Dig::face(t.m, {x, F, s * 1.01f}, {x, F, z}, {x, F + .085f, z}, {x, F + .085f, z}, {x < m ? -1.f : 1.f, 0, 0}, p.sill);
          }
          if (t.fine == K::BODY && i % 3) {  // a picture on the wall between the seats
            const vec3 a = in(m, F + .10f), b = in(m, 1.80f);
            K::pic(t.m, (a + b) * .5f - vec3{0, 0, s * .008f}, {-s * ((x1 - x0) * .5f - .30f), 0, 0}, (b - a) * .5f, p.side, .4f);
          }
          if (p.jade && t.fine != K::FAR && i % 3) {  // under the window whose trains these are; on the white and blue ones it stands on the doors
            const vec3 a = out(m, 1.635f), b = out(m, 1.825f), c = (a + b) * .5f + vec3{0, 0, s * .004f};
            K::pic(t.m, c - vec3{s * .30f, 0, 0}, {s * .62f, 0, 0}, (b - a) * .5f, long_, .3f);
          }
          if (p.cab && t.fine != K::FAR && i == (s > 0 ? 2 : 1)) {
            const vec3 a = out(win.x0 + .33f, 2.0f), b = out(win.x0 + .33f, 2.30f), c = (a + b) * .5f;
            for (float e : {-1.f, 1.f}) K::pic(t.m, c - vec3{0, 0, s * (.016f - e * .006f)}, {s * e * .15f, 0, 0}, (b - a) * .5f, hello, .3f);
          }
        } else
          for (float x : {win.x0 + .07f, win.x1 - .07f}) t.fill(out, s, {x - .05f, x + .05f, 2.915f, 2.94f, .01f}, -.010f, p.black);  // catches of the vent
        const float side = .145f + .045f;
        if (i) post(t, q, p, in, x0 + side, s, -1, i * 2 + (s > 0), i == 3);
        if (i < 3) post(t, q, p, in, x1 - side, s, 1, i * 2 + 5 + (s > 0), i == 0);
      }
      for (int i = 0; i < 3; i++) {
        const float c = q.door(i);
        if (t.big()) {
          Dig::face(t.m, {c - D, .97f, s * k.at(1)}, {c + D, .97f, s * k.at(1)}, {c + D, F, s * k.at(1)}, {c - D, F, s * k.at(1)}, {0, 0, s}, p.steel);
          Dig::face(t.m, {c - D, F + .003f, s * .99f}, {c + D, F + .003f, s * .99f}, {c + D, F + .003f, s * k.at(1)}, {c - D, F + .003f, s * k.at(1)}, {0, 1, 0}, p.steel);
          Dig::face(t.m, {c - D, HEAD, s * k.at(HEAD)}, {c + D, HEAD, s * k.at(HEAD)}, {c + D, HEAD, s * (k.at(HEAD) - k.wall)}, {c - D, HEAD, s * (k.at(HEAD) - k.wall)}, {0, -1, 0}, p.slot);
          t.sheet(t.m, out, s, {c - D, c + D, HEAD, CANT}, {{0, p.slot}});
        } else {
          for (int j = 0; j < 4; j++) Dig::face(t.m, {c - D, F + .006f, s * (1.005f + j * .04f)}, {c + D, F + .006f, s * (1.005f + j * .04f)}, {c + D, F + .006f, s * (1.018f + j * .04f)}, {c - D, F + .006f, s * (1.018f + j * .04f)}, {0, 1, 0}, p.dark);
          t.disc({c, HEAD + .012f, s * .92f}, {0, -1, -s * .3f}, .026f, S(0x5a1414, M_PLAIN, .2f), 8);  // it shines red when the doors close
        }
      }
      if (t.big()) {
        // the strip along the roof, upright below and leaning in above
        const std::vector<vec2> cant{{1.045f, CANT}, {1.040f, 3.24f}, {1.040f, 3.25f}, {.920f, 3.38f}, {.900f, 3.42f}};
        if (t.fine == K::FAR)
          t.run(-E, xe, {cant[0], cant[2], cant[3], cant[4]}, s, -1, {p.cant, p.edge, p.gutter});
        else
          t.run(-E, xe, cant, s, -1, {p.cant, p.cant, p.edge, p.gutter});
        // inside: from the doors a lintel, a slope of lit panels, a grey strip, a slot for the air, and the shiny ceiling
        const float z = A::inside(k, 0, HEAD, 1).z;
        t.run(-E + .1f, xi, {{z, HEAD}, {.835f, 3.030f}, {.81f, 3.055f}, {.51f, 3.235f}, {.405f, 3.250f}, {.345f, 3.290f}, {.345f, 3.270f}, {0, 3.270f}}, s, 1, {p.lintel, p.lintel, p.light, p.grey, p.slot, p.slot, p.ceil});
        if (t.fine != K::FAR)
          for (float c : {-q.pitch * .5f, q.pitch * .5f})
            for (float e : {-1.f, 1.f}) {  // rails to hold on to
              const float a = c + e * .10f, b = c + e * (1.02f + P * .3f), y = 2.97f;
              if (t.fine == K::BODY)
                t.bar({{a, 3.245f, s * .475f}, {a, y + .07f, s * .475f}, {a + e * .05f, y, s * .475f}, {b - e * .05f, y, s * .475f}, {b, y + .07f, s * .475f}, {b, 3.245f, s * .475f}}, .018f, p.steel, 5);
              else
                t.bar({{a, 3.245f, s * .475f}, {a, y, s * .475f}, {b, y, s * .475f}, {b, 3.245f, s * .475f}}, .018f, p.steel, 3);
            }
      } else {
        for (int i = 0; i < 3; i++)  // joints in the roof strip and between the lit panels
          for (float e : {-1.f, 1.f}) {
            const float x = q.door(i) + e * .97f;
            if (x > xi) continue;
            Dig::face(t.m, {x - .004f, 3.052f, s * .807f}, {x + .004f, 3.052f, s * .807f}, {x + .004f, 3.229f, s * .512f}, {x - .004f, 3.229f, s * .512f}, {0, -1, 0}, p.dark);
          }
        for (float x = -E + 2.2f; x < xe - .4f; x += 2.45f) {
          Dig::face(t.m, {x - .004f, CANT, s * 1.048f}, {x + .004f, CANT, s * 1.048f}, {x + .004f, 3.25f, s * 1.043f}, {x - .004f, 3.25f, s * 1.043f}, {0, 0, s}, p.dark);
          Dig::face(t.m, {x - .004f, 3.25f, s * 1.043f}, {x + .004f, 3.25f, s * 1.043f}, {x + .004f, 3.38f, s * .923f}, {x - .004f, 3.38f, s * .923f}, {0, 1, s}, p.dark);
          for (float e : {-.05f, .05f}) t.disc({x + e, 3.20f, s * 1.046f}, {0, 0, s}, .010f, p.dark, 5);
        }
      }
    }
    int no = 0;
    for (auto &c : MetroNow::seats(q.kind, front)) chair(t, q, c, p, no++, front && c.x0 > 0);
    if (t.big()) {
      const float xf = front ? p.cab ? q.cab : N - 1.0f : E;
      if (t.fine == K::BODY) {  // speckled, laid in squares of a metre
        const int n = (int)roundf(xf + E);
        for (int i = 0; i < n * 2; i++) {
          const float a = lerp(-E, xf, (i / 2) / (float)n), b = lerp(-E, xf, (i / 2 + 1) / (float)n), z = i & 1 ? .53f : -.53f;
          K::pic(t.m, {(a + b) * .5f, F, z}, {(b - a) * .5f, 0, 0}, {0, 0, -.53f}, i % 3 ? part(p.ground, .08f, .92f, .08f, .92f) : part(p.ground, .92f, .08f, .92f, .08f), .5f);
        }
      } else
        Dig::face(t.m, {-E, F, -1.06f}, {xf, F, -1.06f}, {xf, F, 1.06f}, {-E, F, 1.06f}, {0, 1, 0}, p.floor);
      // the roof: a flat deck, a little higher in the middle
      const float z4[] = {-.90f, -.45f, 0, .45f, .90f}, y4[] = {3.42f, 3.455f, 3.47f, 3.455f, 3.42f};
      for (int i = 0; i < 4; i++) {
        auto x = [&](int j) { return front ? N - 1.47f - BOW * z4[j] * z4[j] : E; };
        if (front) Dig::face(t.m, {x(i) + .12f, 3.42f, z4[i]}, {x(i + 1) + .12f, 3.42f, z4[i + 1]}, {x(i + 1), y4[i + 1], z4[i + 1]}, {x(i), y4[i], z4[i]}, {.3f, 1, 0}, p.cap);
        const float mid = front ? N - 2.4f : E;  // from there on the body gets narrower
        Dig::face(t.m, {-E, y4[i], z4[i]}, {mid, y4[i], z4[i]}, {mid, y4[i + 1], z4[i + 1]}, {-E, y4[i + 1], z4[i + 1]}, {0, 1, 0}, p.roof);
        if (front) Dig::face(t.m, {mid, y4[i], z4[i]}, {x(i), y4[i], z4[i] * .95f}, {x(i + 1), y4[i + 1], z4[i + 1] * .95f}, {mid, y4[i + 1], z4[i + 1]}, {0, 1, 0}, p.roof);
      }
      if (t.fine != K::FAR) {  // a hatch with two fans under gratings
        t.m.st = S(p.cab ? 0x383634 : 0x2b2c30, M_PLAIN, .6f);
        t.m.bbox({-E + .5f, 3.42f, -.72f}, {-E + 2.75f, 3.476f, .72f}, 4);
      }
      for (int i = 0; i < 3; i++) {  // a pole at every door that opens into a long ring
        const float c = q.door(i), a = 1.80f, b = 3.02f;
        if (t.fine == K::FAR) {
          t.bar({{c, F, 0}, {c, 3.27f, 0}}, .024f, p.steel);
          continue;
        }
        t.m.st = p.steel;
        t.m.cyl({c, F, 0}, {c, F + .06f, 0}, .058f, .024f, 10, false);
        t.bar({{c, F + .05f, 0}, {c, a, 0}}, .020f, p.steel, 8);
        t.bar({{c, b, 0}, {c, 3.27f, 0}}, .020f, p.steel, 8);
        for (float w : {-1.f, 1.f}) {
          if (t.fine == K::BODY) {  // half a circle at each end
            std::vector<vec3> o;
            for (int k = 0; k < 8; k++) {
              const float v = PI * .5f * (k < 4 ? k : 7 - k) / 3, h = .075f * (1 - cosf(v));
              o.push_back({c, k < 4 ? a - .005f + h : b + .005f - h, w * .075f * sinf(v)});
            }
            t.bar(o, .017f, p.steel, 6);
          } else
            t.bar({{c, a, 0}, {c, a + .09f, w * .072f}, {c, b - .09f, w * .072f}, {c, b, 0}}, .017f, p.steel);
        }
        if (!p.cab && (front || p.old) && i == 2) t.bar({{c, a, 0}, {c, b, 0}}, .017f, p.steel);
        t.m.cyl({c, b + .03f, 0}, {c, b + .10f, 0}, .028f, .028f, 8, false);
      }
      if (p.old && t.fine == K::BODY)  // the MP 89 has eyes and loudspeakers in white shells on the ceiling
        for (float x : {-1.15f, q.pitch + .95f}) {
          if (x > 6 || (front && x > 3)) continue;
          t.m.st = S(0xd4d5d3, M_PLAIN, .35f);
          t.m.bbox({x - .20f, 3.215f, -.13f}, {x + .20f, 3.275f, .13f}, 8);
          t.disc({x - .06f, 3.213f, -.02f}, {0, -1, 0}, .045f, p.grey, 10);
          t.disc({x - .06f, 3.211f, -.02f}, {0, -1, 0}, .024f, p.dark, 8);
        }
      for (float w : {-1.f, 1.f})
        if (w < 0 || !front) gangway(t, q, p, w);
      if (t.fine != K::FAR) {  // over the passage the ceiling comes down
        for (float w : {-1.f, 1.f}) {
          if (w > 0 && front) continue;
          const float a = w * (E - .10f), b = w * (E - .52f), y = 3.13f;
          Dig::face(t.m, {a, y, -.72f}, {a, y, .72f}, {b, y, .72f}, {b, y, -.72f}, {0, -1, 0}, p.ceil);
          Dig::face(t.m, {b, y, -.72f}, {b, y, .72f}, {b, 3.27f, .46f}, {b, 3.27f, -.46f}, {-w, 0, 0}, p.lintel);
          Dig::face(t.m, {b + w * .05f, y - .004f, -.44f}, {b + w * .05f, y - .004f, .44f}, {b + w * .21f, y - .004f, .44f}, {b + w * .21f, y - .004f, -.44f}, {0, -1, 0}, p.light);  // a lamp of its own
        }
      }
      // below: sole bar, boxes, bogies on tyres
      const float end = front ? N - .95f : E, bo = 5.05f + P * .3f, bf = front ? N - 3.15f : bo;
      t.m.st = p.under;
      t.m.bbox({-E, .66f, -1.00f}, {end, .985f, 1.00f});
      for (float s : {-1.f, 1.f}) Dig::face(t.m, {-E, .97f, s * 1.17f}, {end, .97f, s * 1.13f}, {end, .97f, s * .95f}, {-E, .97f, s * .95f}, {0, -1, 0}, p.under);
      for (int i = 0; i < 3; i++) {
        const float x = -1.95f + i * 1.95f;
        t.m.st = S(i & 1 ? 0x3c3f42 : 0x2b2d30, M_PLAIN, .6f);
        t.m.bbox({x - .85f, .42f + (i & 1) * .08f, -1.06f}, {x + .85f, .67f, 1.06f}, 8);
      }
      for (float c : {-bo, bf}) {
        t.m.st = p.under;
        t.m.bbox({c - 1.35f, .34f, -.66f}, {c + 1.35f, .62f, .66f});
        for (float x : {-1.05f, 1.05f})
          for (float s : {-1.f, 1.f}) {
            A::wheel(t, {c + x, .485f, s * 1.12f}, .485f, .29f, s, p.rubber, S(0x33353a, M_PLAIN, .5f), S(0x4c4e52, M_METAL, .5f, 0, .4f));
            if (t.fine != K::FAR) {
              const vec3 g{c + x * 1.62f, .20f, s * 1.02f};
              t.m.st = p.rubber;
              t.m.cyl(g, g + vec3{0, .13f, 0}, .21f, .21f, 8, false);
              t.disc(g + vec3{0, .13f, 0}, {0, 1, 0}, .21f, p.rubber, 8);
              if (t.fine == K::BODY) {
                t.m.st = S(0x55585c, M_PLAIN, .6f);
                t.m.cyl(g + vec3{0, .13f, 0}, g + vec3{0, .26f, 0}, .17f, .06f, 8, false);
              }
            }
          }
      }
    } else {
      for (float x = -E + 3.05f; x < (front ? N - 1.7f : E); x += 2.45f)  // joints between the plates of the roof
        for (float s : {-1.f, 1.f}) Dig::face(t.m, {x - .012f, 3.4745f, 0}, {x + .012f, 3.4745f, 0}, {x + .012f, 3.424f, s * .90f}, {x - .012f, 3.424f, s * .90f}, {0, 1, 0}, p.gutter);
      for (float z : {-.38f, .38f}) {  // the fans in the roof
        t.disc({-E + 1.6f, 3.480f, z}, {0, 1, 0}, .21f, S(0x141517, M_PLAIN, .7f), 14);
        for (int j = 0; j < 4; j++)
          for (float e : {-1.f, 1.f}) {
            const float x = -E + 1.6f + e * (.42f + j * .10f);
            Dig::face(t.m, {x, 3.480f, z - .26f}, {x + .05f, 3.480f, z - .26f}, {x + .05f, 3.480f, z + .26f}, {x, 3.480f, z + .26f}, {0, 1, 0}, p.dark);
          }
      }
      for (float s : {-1.f, 1.f})
        for (int i = 0; i < 3; i++) {  // lids and yellow labels on the boxes
          const float x = -1.95f + i * 1.95f, y = .42f + (i & 1) * .08f;
          t.m.st = S(0x1e2023, M_PLAIN, .5f);
          for (float e : {-.42f, .42f}) t.m.bbox({x + e - .36f, y + .03f, s * 1.063f - .006f}, {x + e + .36f, .64f, s * 1.063f + .006f}, 4 | 8);
          t.m.st = S(0xe2b81c, M_PLAIN, .5f);
          for (float e : {-.70f, .70f}) t.m.bbox({x + e - .03f, .55f, s * 1.072f - .003f}, {x + e + .03f, .59f, s * 1.072f + .003f}, 4 | 8);
        }
      for (float w : {-1.f, 1.f})
        if (w < 0 || !front) K::pic(t.m, {w * (E - .525f), 3.195f, 0}, {0, 0, w * .40f}, {0, .030f, 0}, rib, .5f);
      if (p.old && !p.cab)  // a dark speckled ceiling
        for (int i = 0, n = 10; i < n; i++) {
          const float a = lerp(-E + .53f, front ? xi : E - .53f, (float)i / n), b = lerp(-E + .53f, front ? xi : E - .53f, (i + 1.f) / n);
          K::pic(t.m, {(a + b) * .5f, 3.267f, 0}, {i & 1 ? (b - a) * .5f : (a - b) * .5f, 0, 0}, {0, 0, i & 1 ? .345f : -.345f}, grain, .08f);
        }
    }
    if (front) nose(t, q, p);
  }

  static Cut window(const Rolling &q) {  // the one beside the passengers who sit in front; its front edge leans with the face
    return {q.nose - 2.055f, q.nose - .665f, 1.885f, 2.995f, .06f, -.05f, -.50f};
  }
  static Cut door(const Rolling &q) { return {q.nose - 1.60f, q.nose - 1.08f, 1.10f, 2.98f, .10f, .03f, -.05f, 0}; }  // the driver's, in its niche

  static void nose(K &t, const Rolling &q, const Look &p) {
    const float N = q.nose, F = q.floor, xe = q.door(2) + q.dw;
    const K::Surf f = face(N);
    const std::vector<float> bends = t.ys, &Y = steps();
    const std::vector<float> ub = t.fine == K::FAR ? std::vector<float>{0} : t.fine == K::MID ? std::vector<float>{-.55f, 0, .55f} : std::vector<float>{-.75f, -.40f, 0, .40f, .75f};
    const Cut win{-1.030f, 1.030f, 1.825f, 3.050f, .06f, .068f, -.068f}, clear = p.cab ? Cut{-.935f, .935f, 2.23f, 3.00f, .03f, .035f, -.035f} : Cut{-.960f, .960f, 2.05f, 2.99f, .05f, .060f, -.060f};
    const Cut box{-.72f, .72f, 1.465f, 1.655f, .008f}, pane = window(q), dr = door(q);
    if (t.big()) {
      t.ub = ub;
      for (size_t i = 0; i + 1 < Y.size(); i++) {
        const float a = Y[i], b = Y[i + 1];
        const Finish c = b < 1.2f ? p.apron : b < 1.7f ? p.metal : b < 1.9f ? p.panel : b < CANT + .01f ? p.metal : p.cap;
        std::vector<Cut> cut;
        if (a > 1.4f && a < 1.5f) {
          cut.push_back(box);
          for (float s : {-1.f, 1.f}) cut.push_back(Cut{s > 0 ? .745f : -1.06f, s > 0 ? 1.06f : -.745f, 1.42f, 1.615f}.paint(p.cant));
        }
        if (a > 1.7f && a < 3) cut.push_back(win);
        t.ub = ub;
        t.sheet(t.m, f, -1, across(a, b), {{0, c}}, cut);
        t.ub.clear();
        for (float s : {-1.f, 1.f}) {
          std::vector<Cut> stripe;
          if (p.jade && a > 1.4f && a < 1.5f) stripe.push_back(Cut{std::min(0.f, s), std::max(0.f, s), 1.42f, 1.615f}.paint(p.wall));
          const Finish e = b < 1.2f ? p.apron : b < CANT + .01f ? p.metal : p.cap;
          t.sheet(t.m, bevel(N, s), -1, {std::min(0.f, s), std::max(0.f, s), a, b}, {{0, e}}, stripe);
        }
      }
      for (float s : {-1.f, 1.f}) {
        const K::Surf out = flank(q, s, true), in = lining(q, s, true);
        for (size_t i = 0; i + 1 < Y.size(); i++) {
          const float a = std::max(Y[i], .97f), b = Y[i + 1];
          std::vector<Cut> cut;
          if (b < CANT + .01f) cut.push_back(p.cab ? dr : pane);
          t.sheet(t.m, out, s, {xe, N - seam(a), a, b, 0, 0, seam(a) - seam(b)}, p.bands(), cut);
        }
        A::jamb(t, skin(), xe, .97f, HEAD, s, -1, p.rubber);
        if (!p.cab) {
          A::frame(t, out, s, pane, skin().wall, p.rubber, p.rubber, p.pane);
          t.sheet(t.m, in, s, {xe, N - 1.02f, F, 1.66f}, {{0, p.old ? p.low : p.post}}, {}, 0, -s);
          t.sheet(t.m, in, s, {xe, N - .50f, 1.66f, 3.10f, 0, 0, -.52f}, {{0, p.old ? p.low : p.post}, {1.80f, p.ledge}, {1.855f, p.old ? p.post : p.shell}}, {pane}, 0, -s);
          post(t, q, p, in, xe + .19f, s, -1, 3 + (s > 0));
        } else {  // the driver's door: a niche with cut corners, in it a tall window with a steel frame
          const K::Surf deep = [&](float x, float y) { return out(x, y) - vec3{0, 0, s * .045f}; };
          const Cut glass{N - 1.525f, N - 1.195f, 1.655f, 2.81f, .06f, .010f, -.010f};
          t.rim(t.m, out, s, dr, {{.016f, .005f}, {0, .005f}, {0, -.045f}}, p.rubber);
          t.sheet(t.m, deep, s, dr, p.bands(), {glass});
          if (t.fine != K::FAR) t.rim(t.m, deep, s, glass, {{.030f, .002f}, {.024f, .012f}, {.004f, .012f}, {0, -.02f}}, p.steel);
          t.glass(deep, s, glass, -.012f, p.pane);
          t.fill(deep, s, {glass.x0, glass.x1, 2.205f, 2.235f}, .002f, p.steel);
          t.sheet(t.m, in, s, {q.cab, N - .50f, F, 3.10f, 0, 0, -.52f}, {{0, p.post}}, {glass}, -.02f, -s);
          t.sheet(t.m, in, s, {xe, q.cab, F, HEAD}, {{0, p.low}, {1.80f, p.ledge}, {1.855f, p.post}}, {}, 0, -s);
        }
        if (t.fine != K::FAR) {  // the grey step ahead of the first door
          t.m.st = S(0x8b8e91, M_METAL, .45f, 0, .5f);
          const float z = skin().at(1) - slim(1.4f);
          t.m.bbox({N - 2.38f, .975f, std::min(s * 1.09f, s * (z + .028f))}, {N - .92f, 1.062f, std::max(s * 1.09f, s * (z + .028f))});
        }
        if (t.fine != K::FAR) t.sheet(t.m, bevel(N, s), -1, {std::min(0.f, s), std::max(0.f, s), p.cab ? F : 1.95f, 3.12f}, {{0, p.old ? p.post : p.shell}}, {}, -.055f, 1);
      }
      // the glass: a black print round what is clear of it
      t.ub = ub;
      if (t.fine != K::FAR) {
        t.rim(t.m, f, -1, win, {{.022f, 0}, {.014f, .009f}, {0, .009f}, {0, -.020f}}, p.rubber);
        t.sheet(t.m, f, -1, {-.93f, .93f, 1.95f, 3.12f, 0, .03f, -.03f}, {{0, p.old ? p.post : p.shell}}, {clear}, -.055f, 1);
        t.rim(t.m, f, -1, clear, {{0, -.012f}, {0, -.058f}}, p.rubber);
      }
      t.sheet(t.m, f, -1, win, {{0, p.dark}}, {clear}, -.014f);
      t.glass(f, -1, win, -.006f, S(0x1a2124, M_PANE, .05f, 0, p.cab ? .16f : .07f));
      // the lamps lie deep in a dark box, under the edge of the panel
      t.rim(t.m, f, -1, box, {{0, 0}, {0, -.09f}}, p.dark);
      t.fill(f, -1, box, -.09f, S(0x1b1c1e, M_PLAIN, .4f));
      if (t.fine != K::FAR)
        for (float s : {-1.f, 1.f})
          for (float z : p.cab ? std::vector<float>{.305f, .495f} : std::vector<float>{.107f, .31f, .50f}) {
            const float w = z < .2f ? .062f : z < .4f ? .058f : .066f, h = z < .2f ? .048f : .040f;
            const Cut c{s * z - w, s * z + w, 1.558f - h, 1.558f + h, t.fine == K::BODY ? .008f : 0};
            t.ub.clear();
            if (t.fine == K::BODY) t.rim(t.m, f, -1, c, {{.012f, -.088f}, {.008f, -.070f}, {0, -.070f}, {0, -.082f}}, S(0x4a4c4f, M_PLAIN, .4f));
            t.fill(f, -1, c, -.082f, z < .2f ? S(0x3c3f42, M_PLAIN, .10f) : p.cab ? S(0x9b9c8a, M_PLAIN, .12f) : z < .4f ? S(0x85888a, M_PLAIN, .12f) : S(0x74777a, M_PLAIN, .12f));
            if (z < .2f && t.fine == K::BODY) t.spot(f, -1, s * z, 1.558f, -.078f, .040f, p.clear, 12), t.spot(f, -1, s * z, 1.558f, -.075f, .017f, S(0x24272a, M_PLAIN, .1f), 8);
          }
      // the bumper: one bowed beam that stands out, two dark steps under it
      const K::Surf beam = [N](float u, float y) { return vec3{N - BOW * u * u, y, u}; };
      t.ub = ub;
      t.plate(beam, -1, {-1.0f, 1.0f, 1.16f, 1.385f, .015f}, -.13f, 0, p.beam, .016f);
      if (t.fine != K::FAR) t.plate(beam, -1, {-1.03f, 1.03f, 1.02f, 1.10f, .01f}, -.32f, -.075f, S(0x1d1e20, M_PLAIN, .5f));
      t.ub.clear();
      // what hangs below: coupler with cone and hole, a bar across the track, guide wheels
      t.m.st = p.under;
      t.m.bbox({N - 1.25f, .50f, -.80f}, {N - .62f, .98f, .80f}, 8);
      const Finish cast = S(0x33312f, M_PLAIN, .55f);
      t.m.st = cast;
      t.m.bbox({N - .62f, .70f, -.10f}, {N + .03f, .89f, .10f});
      t.m.bbox({N + .02f, .66f, -.215f}, {N + .07f, .93f, .215f});
      if (t.fine != K::FAR) {
        t.m.cyl({N + .07f, .80f, .10f}, {N + .19f, .80f, .10f}, .088f, .035f, 12);
        t.disc({N + .073f, .80f, -.105f}, {1, 0, 0}, .092f, p.dark, 14);
        t.bar({{N + .03f, .68f, -.02f}, {N + .10f, .62f, -.08f}, {N + .10f, .57f, -.16f}}, .014f, S(0xb8b2a4, M_PLAIN, .4f), 5);
        t.m.st = S(0x303235, M_PLAIN, .6f);
        p.old ? t.m.bbox({N - .46f, .13f, -.95f}, {N - .36f, .22f, .95f}) : t.m.bbox({N - .47f, .09f, -1.04f}, {N - .39f, .15f, 1.04f});
        t.m.bbox({N - .78f, .24f, -.66f}, {N - .62f, .46f, .66f});  // the frame between the guide wheels
        for (float s : {-1.f, 1.f}) {
          t.m.st = S(0x303235, M_PLAIN, .6f);
          if (p.old) t.m.bbox({N - .43f, .09f, s * .92f - .13f}, {N - .345f, .29f, s * .92f + .13f});  // a plate that keeps things off the rail
          t.m.bbox({N - .76f, .40f, s * .74f - .07f}, {N - .60f, .64f, s * .74f + .07f}, 8);
          const vec3 g{N - .74f, .15f, s * .95f};
          t.m.st = p.rubber;
          t.m.cyl(g, g + vec3{0, .19f, 0}, .25f, .25f, 14, false);
          t.disc(g + vec3{0, .19f, 0}, {0, 1, 0}, .25f, p.rubber, 14);
          t.m.st = S(0x36383b, M_PLAIN, .55f);
          t.m.cyl(g + vec3{0, .19f, 0}, g + vec3{0, .24f, 0}, .21f, .17f, 12, false);
          t.m.cyl(g + vec3{0, .24f, 0}, g + vec3{0, .33f, 0}, .17f, .11f, 12, false);
          t.disc(g + vec3{0, .33f, 0}, {0, 1, 0}, .11f, t.m.st, 10);
        }
        // the one wiper at rest
        auto at = [&](float z, float y, float h) { return f(z, y) + K::normal(f, z, y, -1) * h; };
        const float y1 = p.cab ? 2.05f : 1.97f, y2 = p.cab ? 2.155f : 2.02f, a = p.cab ? .24f : .28f;
        t.bar({at(a, 1.765f, .01f), at(a - .03f, 1.79f, .06f), at(-.45f, y1, .055f)}, .016f, p.rubber, 5);
        t.bar({at(.16f, y1 - .19f, .010f), at(-.45f, y1, .030f), at(-.93f, y2, .010f)}, .013f, p.rubber, 4);
        t.disc(at(a, 1.765f, .014f), K::normal(f, a, 1.765f, -1), .034f, p.rubber, 8);
      }
      if (p.cab)
        cabin(t, q, p);
      else
        lounge(t, q, p);
      t.ys = bends;
      return;
    }
    // small things
    if (p.cab)
      for (float s : {-1.f, 1.f}) {  // rails on both sides of the driver's door, its handle
        const K::Surf out = flank(q, s, true);
        for (float x : {N - 1.69f, N - 1.02f}) {
          auto at = [&](float y, float d) { return out(x, y) + vec3{0, 0, s * d}; };
          t.bar({at(1.18f, 0), at(1.185f, .055f), at(1.23f, .072f), at(2.28f, .072f), at(2.325f, .055f), at(2.33f, 0)}, .016f, p.steel, 6);
        }
        auto at = [&](float x, float y, float d) { return out(x, y) + vec3{0, 0, s * d}; };
        t.bar({at(N - 1.16f, 1.72f, -.04f), at(N - 1.16f, 1.72f, .005f), at(N - 1.16f, 1.58f, .005f)}, .010f, p.steel, 5);
      }
    else {  // the eye of the control room behind the top of the glass, a ring printed on the side window
      const vec3 c = f(.03f, 2.935f) - vec3{.07f, 0, 0};
      t.m.st = p.black;
      t.m.bbox(c - vec3{.05f, .045f, .075f}, c + vec3{.05f, .045f, .075f});
      t.disc(c + vec3{.052f, 0, 0}, {1, 0, 0}, .022f, p.grey, 8);
      t.m.st = S(0xcfc9b8, M_PLAIN, .3f);  // pale from inside
      t.m.bbox(c - vec3{.17f, .055f, .085f}, c + vec3{-.05f, .075f, .085f});
    }
    for (float s : {-1.f, 1.f}) {  // hoses, screws of the lamp box, yellow steps by the first bogie
      t.bar({{N - .05f, .84f, s * .24f}, {N + .02f, .66f, s * .28f}, {N - .08f, .52f, s * .36f}, {N - .3f, .60f, s * .44f}}, .018f, p.rubber, 6);
      for (float y : {1.48f, 1.64f}) t.spot(f, -1, s * .733f, y, .003f, .006f, p.steel, 5);
      t.m.st = S(0xd8ae1c, M_PLAIN, .5f);
      for (float y : {.52f, .80f}) t.m.bbox({q.nose - 3.26f, y, s * 1.10f - .05f}, {q.nose - 3.04f, y + .03f, s * 1.10f + .07f});
    }
  }

  // In front of a train without a driver: a shelf under the glass, printed as a desk, with a rail; doors of cupboards below.
  static void lounge(K &t, const Rolling &q, const Look &p) {
    const float N = q.nose, F = q.floor, x = N - 1.0f, y = 1.985f, z = 1.03f;
    const Finish board = p.old ? p.post : p.shell;
    Dig::face(t.m, {x, F, -z}, {x, F, z}, {x, y, z}, {x, y, -z}, {-1, 0, 0}, board);
    const float g[] = {-z, -.5f, 0, .5f, z};
    auto far_ = [&](float w) { return vec3{N - back(2.04f) - BOW * w * w - .055f, 2.045f, w * .90f}; };
    for (int i = 0; i < 4; i++) Dig::face(t.m, {x, y, g[i]}, {x, y, g[i + 1]}, far_(g[i + 1]), far_(g[i]), {0, 1, 0}, board);
    // the ceiling ends in a beam over the glass
    for (float s : {-1.f, 1.f}) Dig::face(t.m, {N - 1.12f, 3.03f, 0}, {N - 1.12f, 3.03f, s * .90f}, {N - 1.12f, 3.30f, s * .40f}, {N - 1.12f, 3.30f, 0}, {-1, 0, 0}, p.lintel);
    Dig::face(t.m, {N - 1.12f, 3.03f, -.90f}, {N - 1.12f, 3.03f, .90f}, {N - .76f, 3.045f, .90f}, {N - .76f, 3.045f, -.90f}, {0, -1, 0}, p.lintel);
    if (t.fine != K::BODY) return;
    if (!p.old)
      for (int i = 0; i < 4; i++) {  // bent with the shelf
        auto at = [&](float w, float k) { return lerp(vec3{x, y, w}, far_(w), k) + vec3{0, .004f, 0}; };
        auto u = [&](float w) { return lerp(toy.x, toy.z, clampf(w / (2 * z) + .5f, 0, 1)); };
        const float a = std::max(g[i], -.99f), b = std::min(g[i + 1], .99f);
        t.m.st = S(0xffffff, M_SIGN, .25f);
        t.m.quadUV(at(a, .05f), at(b, .05f), at(b, .93f), at(a, .93f), {u(a), toy.y, u(b), toy.w});
      }
    t.bar({{x + .09f, y, -.50f}, {x + .05f, y + .08f, -.46f}, {x + .05f, y + .08f, .46f}, {x + .09f, y, .50f}}, .017f, p.steel, 7);
    for (float w : {-.52f, 0.f, .52f}) Dig::face(t.m, {x - .003f, F + .42f, w - .004f}, {x - .003f, F + .42f, w + .004f}, {x - .003f, y - .02f, w + .004f}, {x - .003f, y - .02f, w - .004f}, {-1, 0, 0}, p.dark);
    Dig::face(t.m, {x - .003f, F + .412f, -z}, {x - .003f, F + .412f, z}, {x - .003f, F + .42f, z}, {x - .003f, F + .42f, -z}, {-1, 0, 0}, p.dark);
    for (float w : {-.08f, .08f}) t.disc({x - .004f, F + .62f, w}, {-1, 0, 0}, .016f, p.dark, 8);
    // over it a grating and a lamp of its own; the desk has a lip in front, a lock in one door, metal along the floor
    K::pic(t.m, {N - 1.56f, 3.2675f, 0}, {0, 0, .33f}, {-.045f, 0, 0}, rib, .5f);
    Dig::face(t.m, {N - 1.47f, 3.267f, -.33f}, {N - 1.47f, 3.267f, .33f}, {N - 1.29f, 3.267f, .33f}, {N - 1.29f, 3.267f, -.33f}, {0, -1, 0}, p.light);
    if (!p.old) {
      const Finish jade = S(0x2f9d94, M_PLAIN, .25f);
      Dig::face(t.m, {x - .012f, y - .05f, -.99f}, {x - .012f, y - .05f, .99f}, {x - .012f, y + .003f, .99f}, {x - .012f, y + .003f, -.99f}, {-1, 0, 0}, jade);
      Dig::face(t.m, {x - .012f, y + .003f, -.99f}, {x - .012f, y + .003f, .99f}, {x + .07f, y + .010f, .99f}, {x + .07f, y + .010f, -.99f}, {0, 1, 0}, jade);
      Dig::face(t.m, {x - .012f, y - .05f, -.99f}, {x - .012f, y - .05f, .99f}, {x, y - .05f, .99f}, {x, y - .05f, -.99f}, {0, -1, 0}, jade);
    }
    Dig::face(t.m, {x - .02f, F, -.66f}, {x - .02f, F, .66f}, {x - .004f, F + .07f, .66f}, {x - .004f, F + .07f, -.66f}, {-1, .2f, 0}, p.sill);
    for (float w : {-.47f, -.27f}) Dig::face(t.m, {x - .003f, F + .56f, w - .002f}, {x - .003f, F + .56f, w + .002f}, {x - .003f, F + .69f, w + .002f}, {x - .003f, F + .69f, w - .002f}, {-1, 0, 0}, p.dark);
    for (float h : {.56f, .69f}) Dig::face(t.m, {x - .003f, F + h - .002f, -.47f}, {x - .003f, F + h - .002f, -.27f}, {x - .003f, F + h + .002f, -.27f}, {x - .003f, F + h + .002f, -.47f}, {-1, 0, 0}, p.dark);
    Dig::face(t.m, {x - .003f, F + .612f, -.40f}, {x - .003f, F + .612f, -.345f}, {x - .003f, F + .638f, -.345f}, {x - .003f, F + .638f, -.40f}, {-1, 0, 0}, p.dark);
  }

  // The driver's place on line 6: the wall and door behind him, a slate desk with a dial on it, his chair.
  static void cabin(K &t, const Rolling &q, const Look &p) {
    const TrainSkin &k = skin();
    const float N = q.nose, F = q.floor, x = q.cab, y = 1.78f;
    const Finish slate = S(0x7f8a9a, M_PLAIN, .32f), wall = S(0x5d6a86, M_PLAIN, .34f), gloom = S(0x757c88, M_PLAIN, .5f);
    const std::vector<float> ys = t.ys, ub = t.ub;
    t.ys = {1.64f, 2.3f, 2.8f, 3.0f}, t.ub.clear();
    const Cut pane{-.17f, .17f, 2.0f, 2.75f, .05f};
    for (float to : {-1.f, 1.f}) {
      const K::Surf s = [&](float u, float v) { return vec3{x + (to > 0 ? .03f : 0), v, u * (k.at(v) - .075f)}; };
      t.sheet(t.m, s, -to, {-1, 1, F, 3.12f}, {{0, to > 0 ? gloom : wall}}, {pane});
      if (to > 0) continue;
      for (float e : {-1.f, 1.f}) Dig::face(t.m, {x, 3.10f, 0}, {x, 3.10f, e * .75f}, {x, 3.235f, e * .51f}, {x, 3.27f, 0}, {-1, 0, 0}, wall);
      if (t.fine == K::BODY) {
        t.rim(t.m, s, 1, {-.32f, .32f, F + .02f, 2.98f, .05f}, {{.008f, .003f}, {0, .003f}}, p.rubber);
        t.rim(t.m, s, 1, pane, {{.03f, 0}, {.025f, .008f}, {0, .008f}, {0, -.03f}}, p.rubber);
        t.bar({{x - .01f, F + .92f, .26f}, {x - .05f, F + .92f, .26f}, {x - .05f, F + .92f, .16f}}, .010f, p.steel, 5);
      }
      t.glass(s, 1, pane, -.01f, S(0x0c0f10, M_PANE, .06f, 0, .75f));
    }
    t.ys = ys, t.ub = ub;
    if (t.fine == K::FAR) return;
    Dig::face(t.m, {x, 3.11f, -.98f}, {N - 1.04f, 3.10f, -.98f}, {N - 1.04f, 3.10f, .98f}, {x, 3.11f, .98f}, {0, -1, 0}, gloom);
    Dig::face(t.m, {N - 1.04f, 3.10f, -.98f}, {N - .76f, 3.05f, -.88f}, {N - .76f, 3.05f, .88f}, {N - 1.04f, 3.10f, .98f}, {0, -1, 0}, gloom);
    const float d = N - .82f, g[] = {-1.0f, -.5f, 0, .5f, 1.0f};
    auto far_ = [&](float w) { return vec3{N - back(1.95f) - BOW * w * w - .06f, 1.93f, w * .97f}; };
    Dig::face(t.m, {d, F, -1.02f}, {d, F, 1.02f}, {d, y, 1.02f}, {d, y, -1.02f}, {-1, 0, 0}, slate);
    for (int i = 0; i < 4; i++) Dig::face(t.m, {d, y, g[i] * 1.02f}, {d, y, g[i + 1] * 1.02f}, far_(g[i + 1]), far_(g[i]), {-.2f, 1, 0}, slate);
    if (t.fine != K::BODY) return;
    Dig::face(t.m, {x, F, -1.08f}, {d, F, -1.08f}, {d, F, 1.08f}, {x, F, 1.08f}, {0, 1, 0}, S(0x2f3133, M_RUBBER, .7f));
    // the dial in its round housing, a microphone on a bent stalk, knobs
    t.m.st = S(0xc2c6ca, M_PLAIN, .35f);
    t.m.cyl({d + .13f, 1.90f, 0}, {d + .32f, 1.98f, 0}, .125f, .10f, 16, false);
    K::pic(t.m, {d + .128f, 1.90f, 0}, {0, 0, .085f}, vec3{.035f, .078f, 0}, desk, .3f, .06f);
    t.bar({{d + .16f, 1.85f, .30f}, {d + .10f, 2.00f, .31f}, {d + .02f, 2.05f, .28f}}, .009f, p.dark, 5);
    t.m.st = p.dark;
    t.m.ball({d + .01f, 2.05f, .275f}, {.026f, .016f, .016f}, 7, 5);
    for (int i = 0; i < 9; i++) t.disc({d + .08f + (i % 3 == 1) * .05f, 1.823f + (i % 3 == 1) * .022f, -.86f + i * .078f + (i > 5) * .72f}, {-.4f, 1, 0}, .017f, S(i % 4 == 0 ? 0xb02a22 : i % 4 == 1 ? 0x2f9a52 : i % 4 == 2 ? 0xd8b02a : 0xd8dadc, M_PLAIN, .3f), 7);
    t.m.st = S(0x202226, M_PLAIN, .4f);
    t.m.bbox({d + .06f, 1.80f, -.36f}, {d + .16f, 1.90f, -.24f});
    t.bar({{N - .80f, 2.52f, -.92f}, {N - .74f, 2.52f, -.68f}, {N - .88f, 2.93f, -.66f}, {N - .88f, 2.93f, .66f}, {N - .74f, 2.52f, .68f}, {N - .80f, 2.52f, .92f}}, .009f, p.steel, 4);  // for the blind
    const Finish seat = S(0x24272b, M_CLOTH, .85f);
    t.m.st = seat;
    const float c = q.nose - 1.03f;  // as TrainArt::driver sits
    t.m.box({c, F + .50f, 0}, {.22f, .05f, .23f});
    t.m.box({c - .21f, F + .85f, 0}, {.045f, .32f, .22f});
    t.m.st = p.steel;
    t.m.cyl({c, F, 0}, {c, F + .46f, 0}, .05f, .04f, 8);
  }

  static void leaf(K &t, const Rolling &q, float d) {  // one leaf on the right side, its closing edge at 0. It hangs outside the wall and is wider than half the doorway
    const Look p(q.kind, q.look);
    const TrainSkin &k = skin();
    const float a = std::min(0.f, d * LEAF), b = std::max(0.f, d * LEAF), y1 = 3.125f, th = .044f;
    t.ys = t.fine == K::FAR ? std::vector<float>{1.9f, 2.6f} : std::vector<float>{1.86f, 2.33f, 2.80f};
    if (t.fine == K::BODY) t.round_ = 1;  // nearly square corners, and twelve leaves in a car
    const K::Surf o = [&](float x, float y) { return vec3{x, y, k.at(y) + HANG}; }, i = [&](float x, float y) { return o(x, y) - vec3{0, 0, th}; };
    const Cut win = d > 0 ? Cut{.180f, .812f, 1.662f, 2.978f, .03f} : Cut{-.812f, -.180f, 1.662f, 2.978f, .03f}, all{a, b, SILL, y1};
    const float r = .090f;
    const Cut pill = Cut{-r, r, 1.84f, 2.79f, r * .9f}.paint(p.cap);
    if (t.big()) {
      std::vector<Cut> cut{win};
      if (!p.jade) t.round_ = 2, cut.push_back(pill);
      t.sheet(t.m, o, 1, all, p.bands(.02f), cut);
      t.round_ = 1;
      if (t.fine == K::BODY) t.ys = {2.33f};
      t.sheet(t.m, i, 1, all, {{0, p.leafIn}}, {win}, 0, -1);
      A::frame(t, o, 1, win, th, p.rubber, p.rubber, p.pane, .024f);
      if (t.fine != K::FAR) t.ys = t.with(win);
      t.rim(t.m, o, 1, all, {{0, 0}, {0, -.052f}}, p.rubber);
      if (t.fine != K::FAR) {
        t.ys = t.with(p.jade ? win : pill);
        const Cut line = d > 0 ? Cut{0, .014f, SILL, y1} : Cut{-.014f, 0, SILL, y1}, edge = d > 0 ? Cut{LEAF - .012f, LEAF, SILL, y1} : Cut{-LEAF, -LEAF + .012f, SILL, y1};
        t.fill(o, 1, line, .004f, p.rubber);
        t.fill(o, 1, edge, .004f, p.rubber);
        if (t.fine == K::BODY) t.sheet(t.m, i, 1, line, {{0, p.rubber}}, {}, -.004f, -1);
        if (!p.jade) {  // whose trains these are, in the place where that stands on the real ones
          const vec3 c = o(d * .27f, 1.475f) + vec3{0, 0, .004f}, u = (o(0, 1.58f) - o(0, 1.37f)) * .5f;
          K::pic(t.m, c, {.245f, 0, 0}, u, word[d > 0], .3f);
        }
      }
      return;
    }
    // plates to pull it by, a warning on the glass, the hinge covers at the top corners
    t.round_ = 1;
    const float x = d * .058f;
    t.fill(o, 1, {x - .015f, x + .015f, 1.93f, 2.04f, .006f}, .003f, S(0x15171a, M_PLAIN, .4f));
    t.fill(o, 1, {x - .008f, x + .008f, 1.945f, 2.025f, .004f}, .005f, p.steel);
    if (p.cab) t.plate(o, 1, d > 0 ? Cut{.02f, .075f, 3.045f, 3.105f, .008f} : Cut{-.075f, -.02f, 3.045f, 3.105f, .008f}, 0, .012f, p.black);
    const vec3 c = o(d * .74f, 2.30f) - vec3{0, 0, .012f}, u = (o(0, 2.37f) - o(0, 2.23f)) * .5f;
    K::pic(t.m, c, {.034f, 0, 0}, u, warn, .4f);
    K::pic(t.m, c - vec3{0, 0, .010f}, {-.034f, 0, 0}, u, warn, .4f);
  }

  static void lamps(MB &m, const Rolling &q, bool tail) {
    MB none(m.out);
    K t(m, none, K::BODY);
    const Look p(q.kind, q.look);
    const K::Surf f = face(q.nose);
    const float z = tail ? p.cab ? .495f : .50f : p.cab ? .305f : .31f, w = tail ? .066f : .058f;
    for (float s : {-1.f, 1.f}) {
      t.fill(f, -1, {s * z - w, s * z + w, 1.518f, 1.598f, .008f}, -.078f, tail ? S(0xff2a1a, M_GLOW, .3f, .42f) : S(p.old ? 0xfff6e0 : 0xe8f0ff, M_GLOW, .3f, .70f));  // the newer ones shine a little blue
      if (tail) t.fill(f, -1, {s * z - w * .5f, s * z + w * .5f, 1.538f, 1.578f, .008f}, -.074f, S(0xff9a80, M_GLOW, .3f, .6f));
    }
  }

  // What differs from line to line: the maps over the doors, and on line 6 the number of the line on the white under the windows.
  static vec3 slope(float s, float t, float lift) {  // on the lit panels over the doors, t from 0 at their foot to 1
    const vec2 a{.81f, 3.055f}, b{.51f, 3.235f}, d = norm(b - a), c = a + (b - a) * t;
    return {0, c.y + d.x * lift, s * (c.x - d.y * lift)};
  }
  static void strips(MB &m, const Rolling &q, vec4 map, int line) {
    const TrainSkin &k = skin();
    for (float s : {-1.f, 1.f})
      for (int i = 0; i < q.doors; i++) {
        const vec3 a = slope(s, .20f, .010f), b = slope(s, .82f, .010f), p = a + vec3{q.door(i) + s * .94f, 0, 0}, r{-s * 1.88f, 0, 0};
        m.st = S(0xffffff, M_SIGN, .3f, .20f);
        m.quadUV(p, p + r, p + r + (b - a), p + (b - a), map);
      }
    if (q.kind == CK_MP89C && !q.look && (size_t)line < TrainSigns::ring.size())
      for (float s : {-1.f, 1.f})
        for (float x : {-q.pitch * .5f, q.pitch * .5f}) K::pic(m, {x - s * .1f, 1.265f, s * (k.at(1.3f) + .004f)}, {s * .105f, 0, 0}, {0, .105f, 0}, TrainSigns::ring[line], .3f);
  }

  static void live(MB &m, const Rolling &q, const MetroLine &l, int to, float since, float time) {
    if (since > MetroLine::TONE && since < MetroLine::SHUT + MetroLine::SHUTS && fmodf(time, .5f) < .3f) {  // the red lamps over the doors
      m.st = S(0xff2414, M_GLOW, .4f, .5f);
      for (int i = 0; i < q.doors; i++)
        for (float s : {-1.f, 1.f}) {
          const vec3 c{q.door(i), HEAD + .008f, s * .918f}, u{.022f, 0, 0}, v{0, 0, .022f};
          m.quad(c - u - v, c + u - v, c + u + v, c - u + v);
        }
    }
#ifndef TRAINS_ALONE
    if (q.kind != CK_MP05) return;  // the older ones have no screens
    const int L = (int)(&l - gMetro.line.data()), way = l.stop[to].nth != to;
    if (to >= (int)l.stop.size() || (size_t)L >= square.size()) return;
    for (float s : {-1.f, 1.f}) {  // beside a map a screen: where the train goes, and the next three stops
      const float x = q.pitch * .5f * s + s * .62f, w = .185f;
      const vec3 a = slope(s, .10f, .012f), up = slope(s, .90f, .012f) - a, out = norm(cross(vec3{-s, 0, 0}, up)) * .003f, r{-s, 0, 0};
      auto at = [&](float u, float v, float k) { return a + vec3{x, 0, 0} + r * (u * w) + up * v + out * k; };
      auto box = [&](float u0, float u1, float v0, float v1, float k, Finish f) { m.st = f, m.quad(at(u0, v0, k), at(u1, v0, k), at(u1, v1, k), at(u0, v1, k)); };
      auto pic = [&](float u0, float u1, float v0, float v1, float k, vec4 uv) { m.st = S(0xffffff, M_SIGN, .3f, .20f), m.quadUV(at(u0, v0, k), at(u1, v0, k), at(u1, v1, k), at(u0, v1, k), uv); };
      box(-1.45f, 1.45f, -.06f, 1.06f, 0, S(0x8a8274, M_METAL, .45f, 0, .4f));
      box(-1, 1, 0, 1, 1, S(0xd8d2f0, M_GLOW, .4f, .16f));
      box(-1, 1, .80f, 1, 2, S(0xe6ecfa, M_GLOW, .4f, .16f));
      pic(-.95f, -.70f, .82f, .98f, 3, square[L]);
      pic(-.60f, .95f, .81f, .99f, 3, bound[L * 2 + way]);
      box(-.90f, -.84f, .28f, .78f, 2, S(l.col, M_GLOW, .4f, .10f));
      for (int j = 0, n = to; j < 3; j++) {
        const float v = .68f - j * .19f;
        if (j || fmodf(time, 1.f) < .6f) box(-.93f, -.81f, v - .035f, v + .035f, 3, S(j ? 0xffffff : 0xd8402a, M_GLOW, .4f, .15f));
        pic(-.72f, .95f, v - .095f, v + .095f, 3, said[l.stop[n].station]);
        if (!l.stop[n].left) break;
        n++;
      }
    }
#else
    (void)l, (void)to;
#endif
  }

  // On the face and beside it: the number of the train, whose it is, and which line; on line 6 the amber figures.
  static void sign(MB &m, const Rolling &q, int line, int way) {
    if ((size_t)line * 2 + way >= code.size()) return;
    const bool cab = q.kind == CK_MP89C;
    const K::Surf f = face(q.nose);
    auto put = [&](float z, float y, float w, float h, float off, vec4 uv, float em) {
      const vec3 c = f(z, y) + K::normal(f, z, y, -1) * off, u = norm(f(z, y + .02f) - f(z, y - .02f)) * h, r = norm(f(z - .05f, y) - f(z + .05f, y)) * w;
      K::pic(m, c, r, u, uv, .25f, em);
    };
    put(0, cab ? 1.555f : 1.738f, .140f, .088f, cab ? -.080f : .006f, own[which(q.kind)][line * 2 + way], .02f);
    put(.72f, 1.740f, .27f, .045f, .006f, word[2], .02f);
    put(-.80f, 1.740f, .19f, .048f, .006f, about[line], .02f);
    if (cab) put(0, 1.985f, .185f, .080f, -.009f, code[line * 2 + way], .5f);
    for (float s : {-1.f, 1.f}) {
      const K::Surf out = flank(q, s, true);
      const float x = q.nose - (cab ? 2.03f : 1.0f), y = cab ? 2.35f : 1.575f, h = cab ? .235f : .170f;
      const vec3 a = out(x, y - h), b = out(x, y + h);
      const float X_ = q.nose - (cab ? .93f : 1.0f), Y_ = cab ? 1.355f : 1.34f;  // low down by the seam the number of the car
      K::pic(m, out(X_, Y_) + vec3{0, 0, s * .005f}, {s * .16f, 0, -.031f * .16f}, (out(X_, Y_ + .03f) - out(X_, Y_ - .03f)) * .5f, tag[which(q.kind)][line * 2 + way], .25f);
      K::pic(m, (a + b) * .5f + vec3{0, 0, s * .005f}, {s * h, 0, -.031f * h}, (b - a) * .5f, square[line], .25f);
    }
  }

  // From the rear end of a car to the next one: thick folds that lie in each other, two mats with ribbed strips between them, a bent rail on each side.
  static void bellows(MB &b, const Rolling &q, const CarPose &a, const CarPose &n, float d) {
    const float E = q.end, F = q.floor, W = q.way + .005f, T = 3.07f, r = .33f;
    const int N = d < 12 ? 12 : d < 22 ? 8 : 4, M = d < 22 ? 4 : 2;
    const Finish dark = S(0x1c1c1e, M_RUBBER, .75f), pale = S(0x36363a, M_RUBBER, .55f), mat = S(0x232325, M_RUBBER, .8f), steel = S(0x7e8286, M_METAL, .42f, 0, .8f), rail = S(0xb4b8bb, M_METAL, .28f, 0, .9f);
    auto at = [&](vec2 p, float t) { return lerp(a.at({-E, p.y, p.x}), n.at({E, p.y, p.x}), t); };
    auto tube = [&](const std::vector<vec2> &p, const std::vector<vec2> &o, float to) {
      const vec2 mid{0, 2.1f};
      for (int j = 0; j < N; j++)
        for (size_t e = 0; e + 1 < p.size(); e++) {
          const float t0 = (float)j / N, t1 = (j + 1.f) / N;
          const auto &u = j & 1 ? o : p, &v = j & 1 ? p : o;
          const vec2 m = ((p[e] + p[e + 1]) * .5f - mid) * to;
          Dig::face(b, at(u[e], t0), at(u[e + 1], t0), at(v[e + 1], t1), at(v[e], t1), a.at(vec3{0, m.y, m.x}) - a.p, j & 1 ? pale : dark);
        }
    };
    std::vector<vec2> p, o;
    for (int k = 0; k < 2; k++)
      for (int e = 0; e < 10; e++) {  // outside: upright, with round shoulders
        const int h = e < 5 ? e : 9 - e;
        const float s = e < 5 ? 1.f : -1.f, t = PI * .5f * std::max(0, h - 1) / 3, g = k * .055f;
        (k ? o : p).push_back(h ? vec2{s * (1.04f - g - .22f * (1 - cosf(t))), 3.25f - g - .22f * (1 - sinf(t))} : vec2{s * (1.04f - g), .98f});
      }
    tube(p, o, 1);
    p.clear();
    for (int e = 0; e < 2 * (M + 2); e++) {  // inside: smooth, with the folds as a picture
      const int h = std::min(e, 2 * M + 3 - e);
      const float s = e < M + 2 ? 1.f : -1.f, t = PI * .5f * std::max(0, h - 1) / M;
      p.push_back(h ? vec2{s * (W - r * (1 - cosf(t))), T - r * (1 - sinf(t))} : vec2{s * W, F - .02f});
    }
    b.st = S(0xffffff, M_SIGN, .4f, .05f);  // a little light of its own, for the lamps do not reach into it
    for (int j = 0, J = d < 22 ? 3 : 1; j < J; j++)
      for (size_t e = 0; e + 1 < p.size(); e++) {
        const float t0 = (float)j / J, t1 = (j + 1.f) / J;
        b.quadUV(at(p[e], t0), at(p[e], t1), at(p[e + 1], t1), at(p[e + 1], t0), part(folds, t0, t1, 0, 1));
      }
    const float cut[] = {0, .10f, .44f, .56f, .90f, 1};
    for (int j = 0; j < 5; j++) Dig::face(b, at({-W, F}, cut[j]), at({W, F}, cut[j]), at({W, F}, cut[j + 1]), at({-W, F}, cut[j + 1]), {0, 1, 0}, j & 1 ? mat : steel);
    if (d < 12) {
      K t(b, b, K::BODY);
      for (float s : {-1.f, 1.f}) t.bar({at({s * (W + .02f), F + .66f}, .5f), at({s * (W - .06f), F + .70f}, .5f), at({s * (W - .07f), F + 1.10f}, .5f), at({s * (W - .09f), F + 1.44f}, .5f), at({s * (W - .02f), F + 1.50f}, .5f)}, .016f, rail, 6);
    }
  }
};

const TrainSkin &TrainMp05::skin() { return Sisters::skin(); }
void TrainMp05::paint(Atlas &A, const std::vector<TrainSigns::Line> &line) { Sisters::paint(A, line); }
void TrainMp05::like(int a, int b) {
  for (auto *v : {&Sisters::square, &Sisters::about}) v->resize(std::max(v->size(), (size_t)a + 1)), (*v)[a] = (*v)[b];
  for (auto *v : {&Sisters::code, &Sisters::bound, &Sisters::own[0], &Sisters::own[1], &Sisters::own[2], &Sisters::tag[0], &Sisters::tag[1], &Sisters::tag[2]}) {
    v->resize(std::max(v->size(), (size_t)a * 2 + 2));
    for (int i = 0; i < 2; i++) (*v)[a * 2 + i] = (*v)[b * 2 + i];
  }
}
void TrainMp05::car(TrainKit &t, const Rolling &q, bool front) { Sisters::car(t, q, front); }
void TrainMp05::leaf(TrainKit &t, const Rolling &q, float d) { Sisters::leaf(t, q, d); }
void TrainMp05::strips(MB &m, const Rolling &q, vec4 map, int line) { Sisters::strips(m, q, map, line); }
void TrainMp05::live(MB &m, const Rolling &q, const MetroLine &l, int to, float since, float time) { Sisters::live(m, q, l, to, since, time); }
void TrainMp05::bellows(MB &b, const Rolling &q, const CarPose &a, const CarPose &n, float d) { Sisters::bellows(b, q, a, n, d); }
void TrainMp05::lamps(MB &m, const Rolling &q, bool tail) { Sisters::lamps(m, q, tail); }
void TrainMp05::sign(MB &m, const Rolling &q, int line, int way) { Sisters::sign(m, q, line, way); }

// Where one sits in them: in each bay two rows look at each other. Two and one, and the single seats change sides from bay to bay; in the
// middle of the trains with a driver two and two. By the passages benches for three along the walls, in front of the trains without a driver as well.
void MetroNow::seats05(std::vector<std::vector<Seat>> &o) {
  for (int kind : {CK_MP05, CK_MP89, CK_MP89C}) {
    const Rolling &q = rollingOf(kind);
    const float P = q.pitch - 4.5f, in = 1.10f;
    std::vector<Seat> v, w;  // of the cars in the middle and of those at the ends
    for (float c : {-1.f, 1.f})
      for (float m : {-1.f, 1.f}) {
        const float x = c * q.pitch * .5f + m * (.70f + P * .2f), a = std::min(x, x - m * .45f), b = std::max(x, x - m * .45f);
        for (float s : {-1.f, 1.f})
          for (int i = 0; i < 2; i++) {
            const float z = s * c < 0 || (kind == CK_MP89C && i == 0) ? .23f : .66f;
            (i ? w : v).push_back({a, b, s > 0 ? z : -in, s > 0 ? in : -z, (int)m});
          }
      }
    const float x0 = q.door(2) + .90f, x1 = std::min(q.end - .10f, x0 + 1.34f);
    auto bench = [&](std::vector<Seat> &w, float a, float b) {
      for (float s : {-1.f, 1.f}) w.push_back({a, b, s > 0 ? in - .45f : -in, s > 0 ? in : -in + .45f, 0});
    };
    auto &mid = o[kind * 2], &end = o[kind * 2 + 1];
    mid = v, end = w;
    bench(mid, -x1, -x0), bench(mid, x0, x1), bench(end, -x1, -x0);
    if (kind != CK_MP89C) bench(end, x0 + .28f, q.nose - 1.01f);  // in front it begins beyond the post by the door and ends at the desk
  }
}
