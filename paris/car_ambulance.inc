// The ambulance of the emergency doctors of Paris: the cab of the Master (car_master2.inc) with a square white box behind it. No photograph of 2002 was found; box and dress
// are those of the following years, the face is the one of 2002.
#ifdef KIT_CAR
KIT_CAR(VK_AMBULANCE, "Ambulance", VK_VAN, "AN AMBULANCE", 2, false, 0, .04f, ambulanceShape,
        {2.945f, 1.120f, 1.060f}, 1.500f, .328f, .205f, 2.039f, -1.541f, .832f, 2900, 84, 37, .84f, .82f, .52f, .95f, 1, 2, {1.16f, 1.07f, -.52f}, {1.30f, 0, -1.65f}, 38000)
#else
// The box, in body axes. Flat things on its faces are given in metres across and up.
struct AmbulanceBox {
  enum Face { RIGHT, LEFT, REAR };
  Mesh &d;
  int lod;
  float front, back, wide = 1.057f, foot = .335f, edge = 2.600f;
  vec3 at(Face f, float a, float h, float off) const { return f == REAR ? vec3{back - off, h, a} : vec3{a, h, (wide + off) * (f == RIGHT ? 1 : -1)}; }
  static void face(MB &m, vec3 a, vec3 b, vec3 c, vec3 e, vec3 n) { dot(cross(b - a, e - a), n) > 0 ? m.quad(a, b, c, e) : m.quad(e, c, b, a); }
  // The same in small pieces, near version only: a dent moves corners, and with few of them the words sank into the big flat walls
  void fine(MB &m, vec3 a, vec3 b, vec3 c, vec3 e, vec3 n, vec4 uv = {0, 0, 0, 0}) const {
    const bool turn = dot(cross(b - a, e - a), n) <= 0, sign = uv.x != uv.z;
    const int nu = lod ? 1 : std::max(1, (int)ceilf(len(b - a) / .08f)), nv = lod ? 1 : std::max(1, (int)ceilf(len(e - a) / .08f));
    auto at = [&](int i, int j) { return lerp(lerp(a, b, i / (float)nu), lerp(e, c, i / (float)nu), j / (float)nv); };
    for (int j = 0; j < nv; j++)
      for (int i = 0; i < nu; i++) {
        const float u0 = lerp(uv.x, uv.z, i / (float)nu), u1 = lerp(uv.x, uv.z, (i + 1) / (float)nu), v0 = lerp(uv.y, uv.w, j / (float)nv), v1 = lerp(uv.y, uv.w, (j + 1) / (float)nv);
        if (sign) m.quadUV(at(i, j), at(i + 1, j), at(i + 1, j + 1), at(i, j + 1), {u0, v0, u1, v1});
        else turn ? m.quad(at(i, j + 1), at(i + 1, j + 1), at(i + 1, j), at(i, j)) : m.quad(at(i, j), at(i + 1, j), at(i + 1, j + 1), at(i, j + 1));
      }
  }
  vec3 out(Face f) const { return f == REAR ? vec3{-1, 0, 0} : vec3{0, 0, f == RIGHT ? 1.f : -1.f}; }
  // a plate with round corners
  void plate(Mesh &on, Face f, vec2 lo, vec2 hi, float r, Finish s, float off) const {
    MB m(&on);
    m.st = s;
    if (lod || r <= 0) return fine(m, at(f, lo.x, lo.y, off), at(f, hi.x, lo.y, off), at(f, hi.x, hi.y, off), at(f, lo.x, hi.y, off), out(f));
    const int N = 5;
    std::vector<vec2> p;
    for (int c = 0; c < 4; c++)
      for (int i = 0; i < N; i++) {
        const float t = (c + i / (N - 1.f)) * PI / 2;
        p.push_back({(c == 0 || c == 3 ? hi.x - r : lo.x + r) + cosf(t) * r, (c < 2 ? hi.y - r : lo.y + r) + sinf(t) * r});
      }
    for (int i = 0; i < 2 * N - 1; i++) {  // in strips from the right to the left half, from the top to the foot
      const int a = (N + 4 * N - i - 1) % (4 * N), b = (a + 4 * N - 1) % (4 * N), c = (N + i) % (4 * N), e = (c + 1) % (4 * N);
      fine(m, at(f, p[a].x, p[a].y, off), at(f, p[b].x, p[b].y, off), at(f, p[e].x, p[e].y, off), at(f, p[c].x, p[c].y, off), out(f));
    }
  }
  void word(Mesh &on, Face f, vec2 lo, vec2 hi, vec4 uv, float off) const {
    MB m(&on);
    m.st = S(0xffffff, M_SIGN, .4f);
    const bool turn = f != LEFT;  // seen from the right the front lies to the right, seen from behind the right side does
    const float l = turn ? lo.x : hi.x, r = turn ? hi.x : lo.x;
    fine(m, at(f, l, lo.y, off), at(f, r, lo.y, off), at(f, r, hi.y, off), at(f, l, hi.y, off), out(f), uv);
  }
  // a strip of metal, standing out a little
  void strip(Face f, vec2 lo, vec2 hi, float t, Finish s) const {
    MB m(&d);
    m.st = s;
    const vec3 a = at(f, lo.x, lo.y, 0), b = at(f, hi.x, hi.y, t);
    m.bbox({std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z)}, {std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z)}, f == REAR ? 2 : f == RIGHT ? 16 : 32);
  }
  void walls(const CarShape::Line &arch) const {
    MB m(&d);
    m.st = S(0xffffff, M_CARPAINT, .36f);
    const float over = .92f;
    for (float s : {1.f, -1.f}) {
      const Face f = s > 0 ? RIGHT : LEFT;
      auto part = [&](float x0, float x1, float a0, float a1, float h) { fine(m, at(f, x0, a0, 0), at(f, x1, a1, 0), at(f, x1, h, 0), at(f, x0, h, 0), out(f)); };
      fine(m, at(f, front, over, 0), at(f, back, over, 0), at(f, back, edge, 0), at(f, front, edge, 0), out(f));
      part(front, arch[0].x, foot, foot, over), part(arch.back().x, back, foot, foot, over);
      for (size_t i = 0; i + 1 < arch.size(); i++) {
        part(arch[i].x, arch[i + 1].x, arch[i].y, arch[i + 1].y, over);
        if (lod > 1) continue;
        MB t(&d);  // the wheel house from the wall of the box in to that of the van
        t.st = S(0x101112, M_PLAIN, .9f);
        const vec3 a = at(f, arch[i].x, arch[i].y, 0), b = at(f, arch[i + 1].x, arch[i + 1].y, 0), in{0, 0, -.13f * s};
        face(t, a, b, b + in, a + in, vec3{(arch[0].x + arch.back().x) * .5f, .3f, a.z} - a);
        if (lod) continue;
        t.st = S(0x1a1b1d, M_PLAIN, .55f);
        const vec2 c{(arch[0].x + arch.back().x) * .5f, .33f};
        const vec2 u = arch[i] + norm(arch[i] - c) * .040f, v = arch[i + 1] + norm(arch[i + 1] - c) * .040f;
        face(t, at(f, arch[i].x, arch[i].y, .006f), at(f, arch[i + 1].x, arch[i + 1].y, .006f), at(f, v.x, v.y, .006f), at(f, u.x, u.y, .006f), out(f));
      }
    }
    // roof, a little higher in the middle, front and back
    const vec2 top[] = {{wide, edge}, {wide - .015f, edge + .030f}, {wide - .055f, edge + .044f}, {0, edge + .060f}};
    const int n = lod > 1 ? 1 : 3;
    for (float s : {1.f, -1.f})
      for (int i = 0; i < n; i++) {
        const vec2 a = top[i], b = n == 1 ? top[3] : top[i + 1];
        face(m, {front, a.y, a.x * s}, {back, a.y, a.x * s}, {back, b.y, b.x * s}, {front, b.y, b.x * s}, {0, 1, .3f * s});
        for (float x : {front, back}) face(m, {x, foot, a.x * s}, {x, foot, b.x * s}, {x, b.y, b.x * s}, {x, a.y, a.x * s}, {x == front ? 1.f : -1.f, 0, 0});
      }
    if (lod > 1) return;
    m.st = S(0x141516, M_PLAIN, .9f);  // the floor beside the narrower van
    for (float s : {1.f, -1.f}) face(m, {front, foot, wide * s}, {arch[0].x, foot, wide * s}, {arch[0].x, foot, .85f * s}, {front, foot, .85f * s}, {0, -1, 0}), face(m, {arch.back().x, foot, wide * s}, {back, foot, wide * s}, {back, foot, 0}, {arch.back().x, foot, 0}, {0, -1, 0});
  }
};
static CarShape ambulanceShape() {
  CarShape c = masterBody(MASTER_CAB);
  const CarShape::Mm q{4890}, Q{5890};
  longerVan(c, q.x(2720), .5f, .5f);
  c.paints = {0xf3f4ef};
  c.more = [Q](CarKit &k, CarModel &o, int lod, Mesh *all) {
    typedef CarShape C;
    typedef AmbulanceBox B;
    Mesh &body = all ? *all : o.body;
    {  // what the box hides goes: the upper half of the body behind its front wall
      const float x = Q.x(2300);
      std::vector<uint32_t> keep;
      for (size_t i = 0; i + 2 < body.i.size(); i += 3) {
        bool gone = true;
        for (int j = 0; j < 3; j++) {
          const vec3 p = body.v[body.i[i + j]].p;
          gone &= p.x < x && (p.y > .80f || p.x < Q.x(4950) || fabsf(p.z) > .945f);
        }
        if (!gone) keep.insert(keep.end(), &body.i[i], &body.i[i] + 3);
      }
      body.i = keep;
    }
    const Finish blue = S(0x2f55a8, M_PLAIN, .35f), amber = S(0xe2a41c, M_PLAIN, .35f), alu = S(0xb4b9bc, M_METAL, .34f, 0, .8f), black = S(0x17181a, M_PLAIN, .5f), milk = S(0xdfe5e6, M_PLAIN, .25f), dark = S(0x10161a, M_METAL, .07f, 0, .30f),
                 red = S(0xb01620, M_PLAIN, .10f), orange = S(0xd87a14, M_PLAIN, .10f);
    B b{body, lod, Q.x(2200), Q.x(5815)};
    b.walls(lod ? Q.line({{4081, 335}, {4180, 640}, {4390, 760}, {4610, 750}, {4800, 580}, {4870, 335}})
                : Q.line({{4081, 335}, {4090, 450}, {4130, 565}, {4200, 660}, {4295, 727}, {4400, 760}, {4504, 765}, {4600, 752}, {4690, 712}, {4765, 650}, {4825, 560}, {4860, 455}, {4870, 335}}));
    const float d0 = Q.x(958), d1 = Q.x(2088), step = lod > 1 ? .9f : lod ? .4f : .12f;
    for (auto f : {B::RIGHT, B::LEFT}) {
      const auto X = [&](float a, float h) { return vec2{Q.x(a), h * .001f}; };
      const auto flat_ = [&](float a0, float h0, float a1, float h1, Finish s, float off) { b.plate(body, f, X(a1, h0), X(a0, h1), 0, s, off); };
      flat_(2245, 2500, 5770, 2580, amber, .005f);
      flat_(2245, 710, 4120, 785, amber, .005f), flat_(4850, 710, 5770, 785, amber, .005f);
      b.word(body, f, X(5220, 1112), X(2900, 1332), CarSigns::medics, .005f);
      if (lod < 2) {
        flat_(2245, 1360, 5770, 1388, blue, .005f), flat_(2245, 1062, 5770, 1090, blue, .005f);
        b.plate(body, f, X(5700, 867), X(4990, 1003), 0, black, .001f);
        b.word(body, f, X(5690, 877), X(5000, 935), CarSigns::slanted[0], .005f), b.word(body, f, X(5690, 935), X(5000, 993), CarSigns::slanted[0], .005f);
        b.word(body, f, X(5080, 2235), X(3580, 2355), CarSigns::doctor, .005f);
      }
      // the window: two panes, clear only at the top
      b.plate(body, f, X(4117, 1535), X(3255, 2005), .070f, S(0x1a1b1d, M_PLAIN, .55f), .010f);
      b.plate(body, f, X(4075, 1577), X(3297, 1963), .045f, milk, .012f);
      if (lod < 2) flat_(3297, 1850, 4075, 1920, dark, .0135f);
      if (lod) continue;
      flat_(3697, 1577, 3723, 1963, S(0x1a1b1d, M_PLAIN, .55f), .015f);
      b.strip(f, X(4040, 345), X(2330, 460), .012f, S(0x24272a, M_PLAIN, .6f)), b.strip(f, X(5675, 345), X(4915, 460), .012f, S(0x24272a, M_PLAIN, .6f));  // rubber along the foot
      for (int i = 0; i < 3; i++) flat_(2330, 372 + i * 28.f, 4040, 380 + i * 28.f, black, .0135f), flat_(4915, 372 + i * 28.f, 5675, 380 + i * 28.f, black, .0135f);
      // the low door for bottles and gear at the right, a high narrow one at the left
      const float a0 = f == B::RIGHT ? 2305 : 2290, a1 = f == B::RIGHT ? 3215 : 2600, h0 = 478, h1 = f == B::RIGHT ? 1050 : 1470;
      for (int i = 0; i < 4; i++) b.strip(f, i < 2 ? X(a1, i ? h1 - 22 : h0) : X(i == 2 ? a0 + 22 : a1, h0), i < 2 ? X(a0, i ? h1 : h0 + 22) : X(i == 2 ? a0 : a1 - 22, h1), .006f, alu);
      b.strip(f, X(a1 - 70, 880), X(a1 - 190, 975), .014f, black);
      if (f == B::RIGHT) {
        b.strip(f, X(2890, 870), X(2640, 985), .008f, black);
        for (int i = 0; i < 4; i++) flat_(2650, 888 + i * 24.f, 2880, 896 + i * 24.f, S(0x3a3d40, M_PLAIN, .5f), .010f);
      }
      b.strip(f, X(5200, 500), X(5125, 540), .012f, orange);
      for (float x : {2412.f, 5580.f}) b.strip(f, X(x + 60, 2517), X(x - 60, 2562), .025f, S(0x1a3cc0, M_PLAIN, .08f));
      // a blue star with six arms
      for (int i = 0; i < 3; i++) {
        MB m(&body);
        m.st = blue;
        const float t = i * PI / 3;
        const vec2 mid = X(4560, 1770), u = vec2{cosf(t), sinf(t)} * .035f, v = vec2{-sinf(t), cosf(t)} * .190f;
        auto P = [&](vec2 p) { return b.at(f, p.x, p.y, .005f + i * .0004f); };
        B::face(m, P(mid - u - v), P(mid + u - v), P(mid + u + v), P(mid - u + v), b.out(f));
      }
    }
    if (lod < 2) {  // silver profiles on the upright edges and round the roof
      MB m(&body);
      m.st = alu;
      for (float s : {-1.f, 1.f}) {
        for (float x : {b.front - .020f, b.back + .020f}) m.box({x, 1.468f, (b.wide - .018f) * s}, {.024f, 1.133f, .022f});
        if (!lod) m.box({(b.front + b.back) * .5f, 2.598f, (b.wide - .012f) * s}, {(b.front - b.back) * .5f, .016f, .016f});
      }
      m.box({b.back + .02f, 2.60f, 0}, {.024f, .020f, b.wide - .02f});
    }
    // the back: two upright doors with windows, tall lamps on the posts, a step
    for (float s : {-1.f, 1.f}) {
      const float w0 = s > 0 ? .245f : -.655f, w1 = s > 0 ? .655f : -.245f;
      b.plate(body, B::REAR, {w0, 1.570f}, {w1, 2.135f}, .090f, S(0x1a1b1d, M_PLAIN, .55f), .010f);
      b.plate(body, B::REAR, {w0 + .035f, 1.605f}, {w1 - .035f, 2.100f}, .060f, milk, .012f);
      if (lod < 2) b.plate(body, B::REAR, {w0 + .036f, 1.880f}, {w1 - .036f, 2.050f}, 0, dark, .0135f);
      const float l0 = s > 0 ? .950f : -1.030f, l1 = s > 0 ? 1.030f : -.950f;
      b.strip(B::REAR, {l0, 1.020f}, {l1, 1.220f}, .035f, red);
      if (lod < 2) b.strip(B::REAR, {l0, 1.220f}, {l1, 1.320f}, .035f, orange), b.strip(B::REAR, {l0 + .008f, 1.080f}, {l1 - .008f, 1.120f}, .037f, S(0xe8ecec, M_PLAIN, .10f));
      if (lod < 2) b.word(body, B::REAR, {s > 0 ? .870f : -.930f, 1.42f}, {s > 0 ? .930f : -.870f, 2.42f}, CarSigns::slanted[1], .005f);
      if (lod) continue;
      auto shine = [&](int l, float h0, float h1, unsigned col, float e) { b.plate(o.lit[l], B::REAR, {l0 + .004f, h0}, {l1 - .004f, h1}, 0, S(col, M_GLOW, .4f, e), .0385f); };
      shine(LT_TAIL, 1.024f, 1.078f, 0xa80f12, .0f), shine(LT_BRAKE, 1.122f, 1.216f, 0xff2214, .28f), shine(s > 0 ? LT_IND_R : LT_IND_L, 1.224f, 1.316f, 0xff9a1e, .30f), shine(LT_REV, 1.082f, 1.118f, 0xf4f8ff, .22f);
      for (float h : {.74f, 1.48f, 2.24f}) b.strip(B::REAR, {s > 0 ? .690f : -.870f, h - .028f}, {s > 0 ? .870f : -.690f, h + .028f}, .022f, alu);  // hinges
      b.strip(B::REAR, {s > 0 ? .840f : -.862f, .480f}, {s > 0 ? .862f : -.840f, 2.440f}, .006f, alu);
      b.strip(B::REAR, {s > 0 ? .950f : -1.050f, .400f}, {s > 0 ? 1.050f : -.950f, .660f}, .040f, S(0x1c1d1f, M_PLAIN, .7f));
    }
    b.word(body, B::REAR, {-.80f, 1.045f}, {.80f, 1.205f}, CarSigns::medics, .005f);
    if (lod < 2) {
      b.plate(body, B::REAR, {-.84f, 1.240f}, {.84f, 1.268f}, 0, blue, .005f), b.plate(body, B::REAR, {-.84f, .982f}, {.84f, 1.010f}, 0, blue, .005f);
      b.word(body, B::REAR, {-.84f, .556f}, {.84f, .665f}, CarSigns::slanted[0], .005f);
    }
    if (!lod) {
      b.strip(B::REAR, {-.84f, 2.418f}, {.84f, 2.440f}, .006f, alu), b.strip(B::REAR, {-.84f, .480f}, {.84f, .502f}, .006f, alu);
      b.plate(body, B::REAR, {-.006f, .500f}, {.006f, 2.420f}, 0, black, .003f);
      b.strip(B::REAR, {.045f, 1.300f}, {.165f, 1.500f}, .026f, black);
      b.strip(B::REAR, {-.10f, 2.510f}, {.10f, 2.550f}, .014f, red);
      b.plate(o.lit[LT_BRAKE], B::REAR, {-.10f, 2.510f}, {.10f, 2.550f}, 0, S(0xff2214, M_GLOW, .4f, .28f), .016f);
      vanWall(k, o, 2.36f, 2.00f);
    }
    {
      MB m(&body);
      m.st = alu;
      m.bbox({Q.x(5960), .265f, -1.04f}, {b.back + .01f, .300f, 1.04f});  // the step
      m.st = S(0x1a3cc0, M_PLAIN, .08f);
      m.bbox({Q.x(5750), 2.672f, -.95f}, {Q.x(5550), 2.780f, .95f});  // blue lamps: the bar over the doors, the one over the cab, two behind the slots of the nose
      vec3 p, n;
      if (k.find(C::TOP, Q.x(1880), .02f, p, n)) {
        m.box({p.x, p.y + .070f, 0}, {.115f, .060f, .55f});
        if (lod < 2) m.st = S(0x2a2d30, M_PLAIN, .6f), m.box({p.x, p.y - .005f, 0}, {.075f, .030f, .42f});
      }
      if (lod < 2) {
        m.st = S(0x2a2d30, M_PLAIN, .6f), m.bbox({Q.x(5735), 2.64f, -.88f}, {Q.x(5565), 2.675f, .88f});
        for (float s : {-1.f, 1.f})
          if (k.find(C::FRONT, .27f, .783f, p, n)) m.st = S(0x1a3cc0, M_PLAIN, .08f), m.box({p.x + .004f, .783f, .27f * s}, {.020f, .024f, .065f});
      }
    }
    // the dress goes on over the cab
    if (lod < 2) {
      ribbon(k, o, all, C::SIDE, Q.line({{lod ? 780.f : 640.f, lod ? 1061.f : 1044.f}, {1000, 1088}, {1802, 1143}, {2085, 1250}, {2195, 1312}}), .014f, blue, d0, d1, step);
      ribbon(k, o, all, C::SIDE, Q.line({{lod ? 780.f : 640.f, 941}, {1000, 945}, {1884, 950}, {2085, 1028}, {2195, 1052}}), .014f, blue, d0, d1, step);
    }
    ribbon(k, o, all, C::SIDE, Q.line({{1345, 742}, {2085, 742}, {2195, 742}}), .036f, amber, d0, d1, step, .020f * !!lod);
    const vec4 w = CarSigns::medics;
    if (lod < 2) k.print(all ? *all : o.part[VP_HOOD], C::FRONT, {-.45f, 1.08f}, {.45f, 1.18f}, {w.z, w.y, w.x, w.w}, 1, lod ? .012f : .004f, lod ? 2 : 6, lod ? 1 : 3);  // in mirror writing
    if (!all) o.plate[1] = mTrans({b.back - .012f, .420f, 0}) * mQuat(qbasis({0, 0, 1}, {0, 1, 0})), o.plateOn[1] = -1;
  };
  return c;
}
#endif
