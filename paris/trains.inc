// The metro trains, made new from measures and photos. Included by gridlock.cpp after the older types, whose pieces MetroArt uses the same way.
//
// How a type is made: a TrainSkin (the outline: how far out the side is at each height), a TrainNose (the front as a surface that runs round the corners into the
// sides), and TrainKit, which lays sheets on such surfaces, cuts windows with round corners into them, puts rubber round the holes and glass behind it.
// The frame of a car: x ahead, y up from the rail, z to the right; the cab is at +x; the last car is the first one turned round.
//
// Every type is built four times. BODY: for close by, and on top of it NEAR: only the small things (handles, screws, stickers). MID and FAR: the same car with
// fewer corners and thinner mouldings, for where BODY would be a waste.

struct TrainSkin {
  std::vector<vec2> side;  // {height above the rail, half width}, from the foot of the side to the edge of the flat top
  float wall = .085f;      // its thickness
  float at(float y) const { return Kit::tab(side, y); }
  float top() const { return side.back().x; }
};

// The front. Place on it: u in metres from the middle, first along the face, then round the corner, then back along the side to xe; and the height y.
struct TrainNose {
  const TrainSkin &k;
  std::vector<vec2> x;             // {height, how far ahead the middle of the face is there}
  float xe, Z, C, D, A, bow, S;    // where the side begins; half the flat part, width, depth and length of the corner, bulge of the face, length of the side part
  vec3 at(float u, float y) const {
    const float a = fabsf(u), s = sgn(u), w = k.at(y), X = Kit::tab(x, y), c = std::min(C, w * .6f), d = std::min(D, X - xe - .02f);
    if (a >= Z + A) return {lerp(X - bow - d, xe, sat((a - Z - A) / S)), y, s * w};
    const float f = a <= Z ? 0 : (a - Z) / A * PI * .5f, z = a <= Z ? a / Z * (w - c) : w - c + c * sinf(f), q = z / w;
    return {X - bow * q * q - d * (1 - cosf(f)), y, s * z};
  }
  float U() const { return Z + A + S; }
  float u(float px, float y) const { return Z + A + S * (Kit::tab(x, y) - bow - D - px) / (Kit::tab(x, y) - bow - D - xe); }  // of the place px on the side
};

struct TrainKit {
  typedef std::function<vec3(float, float)> Surf;
  enum Fine { FAR, MID, BODY, NEAR };
  struct Cut {  // a piece of a surface with round corners. lean: how much further its left and right edge lie at the top
    float x0, x1, y0, y1, r = 0, lean0 = 0, lean1 = 0, low = -1;  // low: another radius for the lower corners
    float most = 1e9f;                                           // it ends there on both sides, whatever its shape
    bool open = true;                                            // a hole, or painted with f
    Finish f{};
    float in(float y) const {  // how far the corners draw the edges in
      const float b = low < 0 ? r : low;
      if (y < y0 + b) return b - sqrtf(std::max(0.f, b * b - (y0 + b - y) * (y0 + b - y)));
      if (y > y1 - r) return r - sqrtf(std::max(0.f, r * r - (y - y1 + r) * (y - y1 + r)));
      return 0;
    }
    float l(float y) const { return std::max(-most, x0 + lean0 * (y - y0) / (y1 - y0) + in(y)); }
    float rt(float y) const { return std::min(most, x1 + lean1 * (y - y0) / (y1 - y0) - in(y)); }
    Cut grow(float g) const {
      Cut c = *this;
      const float a = lean0 / (y1 - y0), b = lean1 / (y1 - y0);
      c.x0 -= g + a * g, c.x1 += g - b * g, c.y0 -= g, c.y1 += g, c.r = std::max(0.f, r + g), c.lean0 = a * (c.y1 - c.y0), c.lean1 = b * (c.y1 - c.y0);
      if (low >= 0) c.low = std::max(0.f, low + g);
      return c;
    }
    Cut mirror() const {
      Cut c = *this;
      c.x0 = -x1, c.x1 = -x0, c.lean0 = -lean1, c.lean1 = -lean0;
      return c;
    }
    Cut paint(Finish q) const {
      Cut c = *this;
      c.open = false, c.f = q;
      return c;
    }
  };
  struct Band {  // f from this height on
    float y;
    Finish f;
  };
  MB &m, &g;  // solid things and glass
  Fine fine;
  int round_ = 3;  // steps in a round corner close by
  std::vector<float> ys, ub;  // where the surface bends, up and along: sheets and frames get corners there
  TrainKit(MB &m_, MB &g_, Fine f) : m(m_), g(g_), fine(f) {}
  bool big() const { return fine != NEAR; }
  bool tiny() const { return fine == NEAR; }
  int K() const { return fine == FAR ? 2 : fine == MID ? std::max(2, round_ - 1) : round_ + 1; }  // steps in a round corner

  static vec3 normal(const Surf &s, float u, float y, float to) {
    const float e = .006f;
    return norm(cross(s(u + e, y) - s(u - e, y), s(u, y + e) - s(u, y - e))) * to;
  }
  void corners(const Cut &c, std::vector<float> &o) const {
    const float b = c.low < 0 ? c.r : c.low;
    for (int i = 0; i <= K(); i++) {
      const float t = 1 - cosf(PI * .5f * i / K());
      if (b > 0 || !i) o.push_back(c.y0 + b * t);
      if (c.r > 0 || !i) o.push_back(c.y1 - c.r * t);
    }
  }
  static void quad4(MB &b, const vec3 *p, const vec3 *n, const vec2 *t) {
    uint32_t i[4];
    for (int k = 0; k < 4; k++) i[k] = b.vert(p[k], n[k], t[k]);
    if (len(p[0] - p[1]) > 1e-4f) b.tri(i[0], i[1], i[2]);
    if (len(p[2] - p[3]) > 1e-4f) b.tri(i[0], i[2], i[3]);
  }
  // Lays the piece `all` of a surface, lifted by off along its normal, coloured in bands, with cuts in it. to: 1 or -1, which side it is seen from.
  void sheet(MB &b, const Surf &s, float to, const Cut &all, const std::vector<Band> &band, const std::vector<Cut> &cut = {}, float off = 0, float back = 0) {
    std::vector<float> y;
    corners(all, y);
    for (float q : ys) y.push_back(q);
    for (auto &q : band) y.push_back(q.y);
    for (auto &q : cut) corners(q, y);
    std::sort(y.begin(), y.end());
    float a = all.y0;
    const float seen = back != 0 ? back : to;
    auto span = [&](float la, float ra, float lb, float rb, float yb, const Finish &f) {
      if (ra - la < 1e-4f && rb - lb < 1e-4f) return;
      b.st = f;
      // Both edges get a corner wherever the surface bends, so that the row above has the same ones and no gap opens. Then they are laced together.
      std::vector<float> at_[2] = {{la}, {lb}};
      std::vector<uint32_t> v[2];
      for (int e = 0; e < 2; e++) {
        const float l = e ? lb : la, r = e ? rb : ra;
        for (float q : ub)
          if (q > l + .004f && q < r - .004f) at_[e].push_back(q);
        if (r > l + 1e-4f) at_[e].push_back(r);
        for (float u : at_[e]) {
          const float h = e ? yb : a;
          const vec3 n = normal(s, u, clampf(h, a + .002f, yb - .002f), to);
          v[e].push_back(b.vert(s(u, h) + n * off, n * (to * seen), {u, h}));
        }
      }
      for (size_t i = 0, k = 0; i + 1 < v[0].size() || k + 1 < v[1].size();)
        if (k + 1 == v[1].size() || (i + 1 < v[0].size() && at_[0][i + 1] <= at_[1][k + 1]))
          b.tri(v[0][i], v[0][i + 1], v[1][k]), i++;
        else
          b.tri(v[0][i], v[1][k + 1], v[1][k]), k++;
    };
    for (float q : y) {
      if (q <= a + 1e-3f || q > all.y1 + 1e-4f) continue;
      const float mid = (a + q) * .5f, e = 1e-5f;
      Finish f = band[0].f;
      for (auto &k : band)
        if (mid >= k.y) f = k.f;
      std::vector<const Cut *> on;
      for (auto &c : cut)
        if (mid > c.y0 && mid < c.y1 && c.rt(mid) > all.l(mid) && c.l(mid) < all.rt(mid)) on.push_back(&c);
      std::sort(on.begin(), on.end(), [&](const Cut *p, const Cut *r) { return p->l(mid) < r->l(mid); });
      const float L0 = all.l(a + e), L1 = all.l(q - e), R0 = all.rt(a + e), R1 = all.rt(q - e);
      float la = L0, lb = L1;
      for (auto *c : on) {
        const float ca = clampf(c->l(a + e), L0, R0), cb = clampf(c->l(q - e), L1, R1), da = clampf(c->rt(a + e), L0, R0), db = clampf(c->rt(q - e), L1, R1);
        span(la, ca, lb, cb, q, f);
        if (!c->open) span(ca, da, cb, db, q, c->f);
        la = std::max(la, da), lb = std::max(lb, db);  // of two holes one may lie in the other
      }
      span(la, R0, lb, R1, q, f);
      a = q;
    }
  }
  void fill(const Surf &s, float to, const Cut &c, float off, Finish f) { sheet(m, s, to, c, {{-9, f}}, {}, off); }
  void glass(const Surf &s, float to, const Cut &c, float off, Finish f) { sheet(g, s, to, c, {{-9, f}}, {}, off); }
  // The way round a cut, counter-clockwise from its lower left, always with as many points however far it is grown.
  std::vector<vec2> around(const Cut &c, float grow) const {
    const Cut q = c.grow(grow);
    std::vector<vec2> o;
    const float b = q.low < 0 ? q.r : q.low, B = c.low < 0 ? c.r : c.low;
    auto edge = [&](float y, bool right) { return right ? q.x1 + q.lean1 * (y - q.y0) / (q.y1 - q.y0) : q.x0 + q.lean0 * (y - q.y0) / (q.y1 - q.y0); };
    auto arc = [&](bool right, bool top) {
      const float r = top ? q.r : b;
      const int n = (top ? c.r : B) > 0 ? K() : 0;
      for (int i = 0; i <= n; i++) {
        const float t = n ? PI * .5f * (right != top ? i : n - i) / n : 0, y = top ? q.y1 - r * (1 - cosf(t)) : q.y0 + r * (1 - cosf(t));
        o.push_back({edge(y, right) + (right ? -1.f : 1.f) * r * (1 - sinf(t)) * (n ? 1.f : 0.f), y});
      }
    };
    std::vector<float> up, on;
    for (float y : ys)
      if (y > c.y0 + B + .03f && y < c.y1 - c.r - .03f) up.push_back(y);
    for (float u : ub)
      if (u > std::max(c.x0, c.x0 + c.lean0) + std::max(B, c.r) + .02f && u < std::min(c.x1, c.x1 + c.lean1) - std::max(B, c.r) - .02f) on.push_back(u);
    arc(false, false);
    for (float u : on) o.push_back({u, q.y0});
    arc(true, false);
    for (float y : up) o.push_back({edge(y, true), y});
    arc(true, true);
    for (size_t i = on.size(); i-- > 0;) o.push_back({on[i], q.y1});
    arc(false, true);
    for (size_t i = up.size(); i-- > 0;) o.push_back({edge(up[i], false), up[i]});
    o.push_back(o[0]);
    return o;
  }
  // A moulding all the way round a cut. prof: its section from the outside in, {metres outside the edge of the cut, metres above the surface}.
  // floor_: leaves out what lies below that height.
  void rim(MB &b, const Surf &s, float to, const Cut &c, const std::vector<vec2> &prof, Finish f, float floor_ = -9) {
    b.st = f;
    std::vector<std::vector<vec2>> w;
    for (auto &p : prof) w.push_back(around(c, p.x));
    const std::vector<vec2> far_ = around(c, .02f), at = around(c, 0);
    for (size_t i = 0; i + 1 < at.size(); i++) {
      if ((at[i].y + at[i + 1].y) * .5f < floor_) continue;
      vec3 N[2], G[2];
      for (int e = 0; e < 2; e++) {
        const vec2 q = at[i + e], o = far_[i + e];
        N[e] = normal(s, q.x, q.y, to);
        G[e] = norm(projPlane(s(o.x, o.y) - s(q.x, q.y), N[e]));
      }
      for (size_t k = 0; k + 1 < prof.size(); k++) {
        const vec2 d = prof[k + 1] - prof[k];
        vec3 p[4], n[4];
        for (int j = 0; j < 4; j++) {
          const int e = j == 1 || j == 2, h = j > 1;
          const vec2 q = w[k + h][i + e];
          p[j] = s(q.x, q.y) + N[e] * prof[k + h].y;
          n[j] = norm(G[e] * d.y - N[e] * d.x);
        }
        const vec2 t[4] = {{0, 0}, {.1f, 0}, {.1f, .1f}, {0, .1f}};
        quad4(b, p, n, t);
      }
    }
  }
  void plate(const Surf &s, float to, const Cut &c, float in, float out, Finish f, float bevel = 0) {  // something flat that stands out from the surface, from in to out
    if (bevel > 0 && fine > MID)
      rim(m, s, to, c, {{0, in}, {0, out - bevel}, {-bevel, out}}, f), fill(s, to, c.grow(-bevel), out, f);
    else
      rim(m, s, to, c, {{0, in}, {0, out}}, f), fill(s, to, c, out, f);
  }
  // The section pts, {z, y}, drawn along the car from x0 to x1. to: 1 when it is seen from the left as one goes along it, -1 from the right.
  void run(float x0, float x1, const std::vector<vec2> &pts, float s, float to, const std::vector<Finish> &f) {
    for (size_t i = 0; i + 1 < pts.size(); i++) {
      const vec2 a = pts[i], b = pts[i + 1], d = b - a;
      if (len(d) < 1e-5f) continue;
      Dig::face(m, {x0, a.y, s * a.x}, {x1, a.y, s * a.x}, {x1, b.y, s * b.x}, {x0, b.y, s * b.x}, {0, to * d.x, -s * to * d.y}, f[std::min(i, f.size() - 1)]);
    }
  }
  void bar(const std::vector<vec3> &p, float r, Finish f, int seg = 6) {  // a bent tube without lids
    m.st = f;
    if (fine <= MID) seg = fine == FAR ? 3 : 4;
    uint32_t last = 0;
    vec3 u{};
    for (size_t i = 0; i < p.size(); i++) {
      const vec3 d = norm(norm(p[std::min(i + 1, p.size() - 1)] - p[i] + vec3{0, 1e-7f, 0}) + norm(p[i] - p[i ? i - 1 : 0] + vec3{0, 1e-7f, 0}) * (i ? 1.f : 0.f));
      u = i ? norm(projPlane(u, d)) : norm(cross(d, fabsf(d.y) < .9f ? vec3{0, 1, 0} : vec3{1, 0, 0}));
      const vec3 w = cross(d, u);
      uint32_t base = 0;
      for (int k = 0; k <= seg; k++) {
        const float t = TAU * k / seg;
        const vec3 n = u * cosf(t) + w * sinf(t);
        const uint32_t v = m.vert(p[i] + n * r, n, {t * r, (float)i});
        if (!k) base = v;
      }
      if (i)
        for (int k = 0; k < seg; k++) m.tri(last + k, last + k + 1, base + k + 1), m.tri(last + k, base + k + 1, base + k);
      last = base;
    }
  }
  void disc(vec3 c, vec3 n, float r, Finish f, int seg = 10) {
    m.st = f;
    n = norm(n);
    const vec3 u = norm(cross(n, fabsf(n.y) < .9f ? vec3{0, 1, 0} : vec3{1, 0, 0})), w = cross(n, u);
    uint32_t b = 0;
    for (int k = 0; k < seg; k++) {
      const float t = TAU * (k + .5f) / seg;
      const uint32_t v = m.vert(c + (u * cosf(t) + w * sinf(t)) * r, n, {cosf(t) * r, sinf(t) * r});
      if (!k) b = v;
    }
    for (int k = 1; k + 1 < seg; k++) m.tri(b, b + k, b + k + 1);
  }
  void spot(const Surf &s, float to, float u, float y, float off, float r, Finish f, int seg = 10) {  // a disc on a surface
    const vec3 n = normal(s, u, y, to);
    disc(s(u, y) + n * off, n, r, f, seg);
  }
  static void pic(MB &b, vec3 mid, vec3 r, vec3 up, vec4 uv, float rough = .5f, float emis = 0) {  // a picture, r and up half its size; seen from cross(r, up)
    b.st = S(0xffffff, M_SIGN, rough, emis);
    b.quadUV(mid - r - up, mid + r - up, mid + r + up, mid - r + up, uv);
  }
  // A section {f, h}, forward and up from o, drawn sideways from -w to w. to: 1 when a back is seen from ahead, -1 from behind. uv: a picture over all of it.
  // in: how much narrower it is on each side at every point, for round corners at the top of a back.
  void bend(vec3 o, vec3 F, vec3 L, float w, const std::vector<vec2> &p, float to, Finish f, const vec4 *uv = nullptr, const std::vector<float> &in = {}) {
    m.st = f;
    const vec3 up{0, 1, 0};
    float len_ = 0, at_ = 0;
    for (size_t i = 0; i + 1 < p.size(); i++) len_ += len(p[i + 1] - p[i]);
    auto nor = [&](size_t i) {
      const vec2 a = p[i ? i - 1 : 0], b = p[std::min(i + 1, p.size() - 1)], d = norm(b - a);
      return (F * d.y - up * d.x) * to;
    };
    for (size_t i = 0; i + 1 < p.size(); i++) {
      const float l = len(p[i + 1] - p[i]);
      const vec3 a = o + F * p[i].x + up * p[i].y, b = o + F * p[i + 1].x + up * p[i + 1].y, na = nor(i), nb = nor(i + 1);
      const float wa = w - (in.empty() ? 0 : in[i]), wb = w - (in.empty() ? 0 : in[i + 1]);
      const vec3 q[4] = {a - L * wa, a + L * wa, b + L * wb, b - L * wb}, n[4] = {na, na, nb, nb};
      vec2 t[4] = {{-wa, at_}, {wa, at_}, {wb, at_ + l}, {-wb, at_ + l}};
      if (uv) {
        const float v0 = lerp(uv->y, uv->w, at_ / len_), v1 = lerp(uv->y, uv->w, (at_ + l) / len_), m_ = (uv->x + uv->z) * .5f, h_ = (uv->z - uv->x) * .5f / w;
        t[0] = {m_ - h_ * wa, v0}, t[1] = {m_ + h_ * wa, v0}, t[2] = {m_ + h_ * wb, v1}, t[3] = {m_ - h_ * wb, v1};
      }
      quad4(m, q, n, t);
      at_ += l;
    }
  }
  void cheek(vec3 o, vec3 F, vec3 n, const std::vector<vec2> &a, const std::vector<vec2> &b, Finish f, const std::vector<float> &in = {}) {  // the side between two such sections
    const vec3 up{0, 1, 0};
    for (size_t i = 0; i + 1 < std::min(a.size(), b.size()); i++) {
      const vec3 p = n * -(in.empty() ? 0 : in[i]), q = n * -(in.empty() ? 0 : in[i + 1]);
      Dig::face(m, o + p + F * a[i].x + up * a[i].y, o + q + F * a[i + 1].x + up * a[i + 1].y, o + q + F * b[i + 1].x + up * b[i + 1].y, o + p + F * b[i].x + up * b[i].y, n + up * ((in.empty() ? 0 : in[i + 1] - in[i]) * 20), f);
    }
  }
  std::vector<float> with(const Cut &c) const {  // the bends, and the heights where the corners of a cut lie: a thin line on a sheet with that cut needs them all, or it sinks into the sheet
    std::vector<float> o = ys;
    corners(c, o);
    std::sort(o.begin(), o.end());
    return o;
  }
};

// What is printed on the trains and woven for them.
struct TrainSigns {
  struct Line {  // name, colours and the ends of a line, the way out (0) and back (1)
    const char *name;
    unsigned col, ink;
    const char *end[2];
  };
  inline static std::vector<vec4> dest, number;  // [line * 2 + direction]: what the display in front says, and the number of a train
  inline static vec4 word, badge[3], push;  // on the doors of the MP 14 instead of the owner's mark: "line", and the numbers 11, 14, 4; on its windows
  inline static std::vector<vec4> plate, ring;  // per line: its number in a black square and in a ring, where other people have their mark
  inline static vec4 lines14, seat14, back14, blue14, holes, map, lines01, alarm, board, mind, desk;
  static void like(int a, int b) {  // line a looks like line b (for tests)
    for (auto *v : {&dest, &number}) {
      v->resize(std::max(v->size(), (size_t)a * 2 + 2));
      for (int i = 0; i < 2; i++) (*v)[a * 2 + i] = (*v)[b * 2 + i];
    }
    for (auto *v : {&plate, &ring}) v->resize(std::max(v->size(), (size_t)a + 1)), (*v)[a] = (*v)[b];
  }
  static void paint(Atlas &A, const std::vector<Line> &line, vec4 plan) {  // plan: the map of the network
    map = plan;
    dest.clear(), number.clear();
    for (size_t l = 0; l < line.size(); l++)
      for (int d = 0; d < 2; d++) {
        dest.push_back(A.add(448, 60, [&](Paint &p) {  // lamps of amber in rows
          p.all(0x070707);
          p.text(line[l].name, F_HELV, 50, 44, 30, 0xffa21c, 84);
          p.text(line[l].end[d], F_HELV, 42, 96, 30, 0xffa21c, 344, -1);
          for (int x = 0; x < 448; x += 4) p.fill(0x070707, x, 0, 1.2f, 60, .75f);
          for (int y = 0; y < 60; y += 4) p.fill(0x070707, 0, y, 448, 1.2f, .75f);
        }));
        number.push_back(A.add(96, 60, [&](Paint &p) {  // on nothing: the paint shows through
          const int n = (int)(1 + (l * 23 + d * 38) % 88);
          p.text(fmt(!strcmp(line[l].name, "2") || !strcmp(line[l].name, "5") || !strcmp(line[l].name, "9") ? "%03d" : "%02d", n).c_str(), F_HELV, 56, 48, 30, 0xf2f4f6, 94);
        }));
      }
    auto square = [](Paint &p, unsigned c, float r) {
      p.fill(c, r, 0, p.w - 2 * r, p.h), p.fill(c, 0, r, p.w, p.h - 2 * r);
      for (int i = 0; i < 4; i++) p.disc(c, i & 1 ? p.w - r : r, i & 2 ? p.h - r : r, r);
    };
    plate.clear(), ring.clear();
    for (auto &l : line)
      ring.push_back(A.add(96, 96, [&](Paint &p) {
        const unsigned c = strcmp(l.name, "9") ? 0x4fa593 : 0xb4babd;
        p.ring(c, 48, 48, 38, 9);
        p.text(l.name, F_HELV, 44, 48, 48, c, 50);
      }));
    for (auto &l : line)
      plate.push_back(A.add(64, 64, [&](Paint &p) {
        square(p, 0x0b0c0e, 12);
        p.text(l.name, F_HELV, 44, 32, 32, 0xe9ebee, 54);
      }));
    word = A.add(192, 80, [](Paint &p) { p.text("line", F_HELV, 74, 190, 44, 0x4b97dd, 186, 1); });
    for (int i = 0; i < 3; i++)
      badge[i] = A.add(80, 80, [&](Paint &p) {
        square(p, 0x4b97dd, 15);
        const char *n[] = {"11", "14", "4"};
        p.text(n[i], F_HELV, 56, 40, 40, 0xf6f8fa, 66);
      });
    push = A.add(128, 40, [](Paint &p) {  // people moving along, between two arrows
      p.all(0xd2532a);
      for (int i = 0; i < 5; i++) {
        const float x = 36 + i * 14.f;
        p.disc(0xf6ece4, x, 32, 3.4f), p.fill(0xf6ece4, x - 3.5f, 17, 7, 11), p.fill(0xf6ece4, x - 3.5f, 6, 2.6f, 12), p.fill(0xf6ece4, x + .9f, 6, 2.6f, 12);
      }
      for (float x : {14.f, 114.f}) p.fill(0xf6ece4, x - 2, 14, 4, 20), p.poly(0xf6ece4, {{x - 7, 16}, {x + 7, 16}, {x, 6}});
    });
    auto weave = [](Paint &p, unsigned a, unsigned b) {  // a cloth: two shades crossing
      p.all(a);
      for (int y = 0; y < 96; y += 4)
        for (int x = (y / 4 & 1) * 4; x < 96; x += 8) p.fill(b, x, y, 4, 4, .55f);
    };
    seat14 = A.add(96, 96, [&](Paint &p) { weave(p, 0xb0a69b, 0x9b9287); });
    back14 = A.add(96, 96, [&](Paint &p) { weave(p, 0xdd5f35, 0xcc5029); });
    blue14 = A.add(96, 96, [&](Paint &p) { weave(p, 0x434aa3, 0x383e8e); });
    lines14 = A.add(96, 192, [](Paint &p) {  // fine level lines of grey, sand and orange
      p.all(0xd6d0c6);
      const unsigned c[] = {0x8d8880, 0xc9a27c, 0xd9814f, 0xa59d92, 0x77716a, 0xb98a62};
      for (int i = 0; i < 90; i++) {  // none goes all the way across
        const float x = (i * 37) % 80, w = 18 + (i * 23) % 60;
        p.fill(c[(i * 7 + i / 5) % 6], x, i * 2.13f + 1, w, i % 5 ? 1.f : 1.7f, .85f);
      }
    });
    holes = A.add(128, 64, [](Paint &p) {  // the pierced panel over the backs
      p.all(0x737474);
      for (int y = 0; y < 8; y++)
        for (int x = 0; x < 16; x++) p.disc(0x3a3b3b, x * 8 + (y & 1 ? 6.f : 2.f), y * 8 + 4, 2.2f);
    });
    lines01 = A.add(128, 128, [](Paint &p) {  // thin level lines, always a dark one next to a bright one
      p.all(0x251d1e);
      const unsigned lit[] = {0xc8a868, 0xa8322c, 0xc96a30, 0xd8c392, 0x8c2a34, 0xb5802f, 0xd07a3a, 0xd0b27c, 0xb23a2c, 0xcdb078}, dim[] = {0x1d181b, 0x3a1c22, 0x232a44, 0x2a1d18};
      float y = 0;
      for (int i = 0; y < 128; i++) {
        const float a = 1.6f + (i * 5 + i / 3) % 3 * .7f, b = 1.3f + (i * 7 + i / 5) % 3 * .6f;
        p.fill(lit[(i * 3 + i / 7) % 10], 0, y, 128, a);
        p.fill(dim[(i + i / 3) % 4], 0, y + a, 128, b);
        y += a + b;
      }
    });
    alarm = A.add(96, 128, [](Paint &p) {
      p.all(0xf2c81e);
      p.fill(0xc8201c, 8, 44, 80, 76);
      p.fill(0xf4f4f0, 22, 74, 52, 14);
      p.text("ALARM", F_HELV, 17, 48, 106, 0xffffff, 74);
      p.text("PULL THE HANDLE", F_HELV, 10, 48, 30, 0x101010, 86);
      p.text("in case of danger", F_HELV, 9, 48, 14, 0x101010, 84);
    });
    board = A.add(128, 192, [](Paint &p) {  // the upper part of the black board beside a door; the map hangs below it
      p.all(0x121315);
      p.text("Good to know", F_HELV, 14, 12, 176, 0xf2f2ec, 104, -1);
      for (int i = 0; i < 9; i++) {
        p.fill(i % 3 ? 0x9a9c9e : 0xd8dadc, 12, 154 - i * 11.f, 30, 4, .9f);
        p.fill(0x7c7e80, 48, 154 - i * 11.f, 34 + (i * 29) % 34, 4, .9f);
      }
      p.text("Offer your seat", F_HELV, 10, 64, 40, 0xf2f2ec, 110);
      p.text("to those who need it", F_HELV, 10, 64, 26, 0xf2f2ec, 112);
      p.text("No smoking", F_HELV, 10, 64, 10, 0xf2f2ec, 110);
    });
    mind = A.add(96, 96, [](Paint &p) {
      p.all(0xf4f4f0);
      p.poly(0xe9b81a, {{48, 90}, {90, 30}, {6, 30}});
      p.fill(0x17181a, 44, 50, 8, 22);
      p.disc(0x17181a, 48, 41, 4.5f);
      p.text("Mind your hands", F_HELV, 9, 48, 14, 0x17181a, 92);
    });
    desk = A.add(192, 96, [](Paint &p) {  // two screens of the driver's desk
      p.all(0x15171a);
      for (int i = 0; i < 2; i++) {
        p.fill(0x0d2236, 6 + i * 94.f, 8, 86, 80);
        for (int k = 0; k < 5; k++) p.fill(k % 2 ? 0x59c07a : 0x4a90c8, 14 + i * 94.f, 18 + k * 13.f, 20 + (k * 29 + i * 17) % 46, 6);
      }
      p.ring(0xe8eaec, 49, 48, 24, 3);
      p.line(0xffa21c, 49, 48, 62, 62, 3);
    });
  }
};

struct TrainMf67 {  // the MF 67 stands in a file of its own, train_mf67.inc
  static const TrainSkin &skin();
  static std::vector<vec2> band();  // the slope over the doors, as TrainArt::cove
  static void car(TrainKit &t, const Rolling &q, bool front);
  static void leaf(TrainKit &t, const Rolling &q, float d);
  static void rail(TrainKit &t, const Rolling &q, float d);  // what the leaves of one door have besides
  static void lamps(MB &m, const Rolling &q, bool tail);
  static void sign(MB &m, const Rolling &q, int line, int way);
};

struct TrainMp05 {  // the MP 05 and the MP 89 stand in a file of their own, train_mp05.inc
  static bool has(int kind) { return kind == CK_MP05 || kind == CK_MP89 || kind == CK_MP89C; }
  static const TrainSkin &skin();
  static void paint(Atlas &A, const std::vector<TrainSigns::Line> &line);
  static void like(int a, int b);  // as TrainSigns::like
  static void car(TrainKit &t, const Rolling &q, bool front);
  static void leaf(TrainKit &t, const Rolling &q, float d);
  static void strips(MB &m, const Rolling &q, vec4 map, int line);
  static void live(MB &m, const Rolling &q, const MetroLine &l, int to, float since, float time);
  static void bellows(MB &b, const Rolling &q, const CarPose &a, const CarPose &n, float d);
  static void lamps(MB &m, const Rolling &q, bool tail);
  static void sign(MB &m, const Rolling &q, int line, int way);
};

struct TrainMf77 {  // the MF 77 in train_mf77.inc
  static const TrainSkin &skin();
  static std::vector<vec2> band();
  static void car(TrainKit &t, const Rolling &q, bool front);
  static void leaf(TrainKit &t, const Rolling &q, float d);
  static void lamps(MB &m, const Rolling &q, bool tail);
  static void sign(MB &m, const Rolling &q, int line, int way);
  static void strips(MB &m, const Rolling &q, vec4 map, int line);
  static void live(MB &m, const Rolling &q, const MetroLine &l, int to, float since, float time);
};

struct TrainMf19 {  // the MF 19 in train_mf19.inc
  static const TrainSkin &skin();
  static std::vector<vec2> band();
  static void car(TrainKit &t, const Rolling &q, bool front);
  static void leaf(TrainKit &t, const Rolling &q, float d);
  static void lamps(MB &m, const Rolling &q, bool tail);
  static void sign(MB &m, const Rolling &q, int line, int way);
  static void strips(MB &m, const Rolling &q, vec4 map, int line);
  static void live(MB &m, const Rolling &q, vec4 name, const MetroLine &l, int to, float since, float time);
  static void bellows(MB &b, const CarPose &a, const CarPose &n, float ea, float en, float d, vec4 name, float since);
};

struct TrainArt {
  typedef TrainKit K;
  typedef K::Cut Cut;
  typedef K::Band Band;
  static bool has(int kind) { return kind == CK_MP14 || kind == CK_MP14C || kind == CK_MF01 || kind == CK_MF67 || kind == CK_MF77 || kind == CK_MF19 || TrainMp05::has(kind); }
  static const TrainSkin &skin(int kind) {
    if (kind == CK_MF67) return TrainMf67::skin();
    if (kind == CK_MF77) return TrainMf77::skin();
    if (kind == CK_MF19) return TrainMf19::skin();
    if (TrainMp05::has(kind)) return TrainMp05::skin();
    static const TrainSkin mp14{{{.93f, 1.170f}, {1.10f, 1.195f}, {1.50f, 1.220f}, {1.90f, 1.222f}, {2.40f, 1.190f}, {2.90f, 1.135f}, {3.16f, 1.090f}, {3.27f, 1.045f}, {3.36f, .965f}, {3.42f, .850f}, {3.455f, .660f}, {3.47f, .400f}}},
        mf01{{{.42f, 1.030f}, {.70f, 1.090f}, {.90f, 1.140f}, {1.15f, 1.175f}, {1.50f, 1.198f}, {1.90f, 1.202f}, {2.30f, 1.186f}, {2.70f, 1.146f}, {3.00f, 1.092f}, {3.09f, 1.068f}, {3.16f, 1.040f}, {3.22f, .995f}, {3.27f, .920f}, {3.295f, .800f}, {3.30f, .260f}}, .09f};
    return kind == CK_MF01 ? mf01 : mp14;
  }
  static constexpr float HEAD = 3.04f;                       // top of the doorways, where the slope to the ceiling begins
  static std::vector<vec2> cove(int kind) {                  // from there to the middle of the ceiling: {out, height}
    if (kind == CK_MF67) return TrainMf67::band();
    if (kind == CK_MF77) return TrainMf77::band();
    if (kind == CK_MF19) return TrainMf19::band();
    const vec3 p = inside(skin(kind), 0, HEAD, 1);
    if (kind == CK_MF01) return {{p.z, p.y}, {.78f, 3.155f}, {.74f, 3.165f}, {.27f, 3.225f}, {.25f, 3.190f}, {0, 3.190f}};
    return {{p.z, p.y}, {.80f, 3.165f}, {.74f, 3.185f}, {0, 3.205f}};
  }
  static const std::vector<float> &bends(int kind) {  // heights at which the sides get corners
    static const std::vector<float> a{1.20f, 1.70f, 2.30f, 2.65f, 3.14f, 3.25f, 3.32f, 3.36f, 3.39f, 3.42f, 3.455f}, b{.70f, 1.15f, 1.40f, 2.05f, 2.35f, 2.65f, 3.00f, 3.08f, 3.15f, 3.21f, 3.27f};
    return kind == CK_MF01 ? b : a;
  }
  // A leading car is longer than the others: so far its front, its cab and all that belongs to them is moved ahead of the places written below.
  static float longer(int kind) { return rollingOf(kind).nose - (kind == CK_MF01 || kind == CK_MF67 || kind == CK_MF77 ? 7.65f : 7.45f); }
  static TrainNose nose(int kind) {
    const TrainSkin &k = skin(kind);
    const float d = longer(kind);
    TrainNose o = noseAt(kind, k);
    for (auto &v : o.x) v.y += d;
    o.S += d;
    return o;
  }
  static TrainNose noseAt(int kind, const TrainSkin &k) {
    if (kind == CK_MF01) return {k, {{.42f, 7.52f}, {.80f, 7.61f}, {1.10f, 7.65f}, {1.80f, 7.60f}, {2.40f, 7.50f}, {3.00f, 7.36f}, {3.16f, 7.31f}, {3.24f, 7.25f}, {3.28f, 7.16f}, {3.30f, 7.02f}}, 5.80f, .80f, .30f, .34f, .50f, .09f, 1.42f};
    return {k, {{.93f, 7.42f}, {1.15f, 7.45f}, {1.90f, 7.45f}, {3.27f, 7.33f}, {3.36f, 7.27f}, {3.42f, 7.15f}, {3.455f, 6.95f}, {3.47f, 6.70f}}, 5.82f, 1.0f, .20f, .22f, .34f, .05f, 1.36f};
  }
  static std::vector<float> across(const TrainNose &n, K::Fine fine) {
    std::vector<float> o{0};
    for (float s : {-1.f, 1.f}) {
      o.push_back(s * n.Z * .55f), o.push_back(s * n.Z);
      for (int i = 1, N = fine == K::FAR ? 2 : fine == K::MID ? 3 : 4; i <= N; i++) o.push_back(s * (n.Z + n.A * i / N));
    }
    std::sort(o.begin(), o.end());
    return o;
  }
  static Cut on(const TrainNose &n, float xa, float xb, float y0, float y1, float r) {  // a cut in the right side of the front, from xa ahead to xb
    Cut c{n.u(std::max(xa, xb), y0), n.u(std::min(xa, xb), y0), y0, y1, r};
    c.lean0 = n.u(std::max(xa, xb), y1) - c.x0, c.lean1 = n.u(std::min(xa, xb), y1) - c.x1;
    return c;
  }
  struct Paints {  // the finishes most parts share
    Finish rubber = S(0x111213, M_RUBBER, .75f), steel = S(0xb4b8bb, M_METAL, .28f, 0, .9f), under = S(0x1a1b1d, M_PLAIN, .8f), pane = S(0x20272a, M_PANE, .08f, 0, .22f), dark = S(0x0b0c0e, M_PLAIN, .12f);
  };

  // ---- parts for all types ----
  // The end wall at w * E with the way through. o: outside, i: inside, frame: its edge.
  static void portal(K &t, const Rolling &q, float w, Finish o, Finish i, Finish frame) {
    const TrainSkin &k = skin(q.kind);
    const float a = q.way + .05f, T = 2.98f;
    auto wall = [&](float x) {
      return [&k, a, x](float u, float y) {
        const float r = k.at(y), i = std::min(a, r), v = fabsf(u);
        return vec3{x, y, v < a ? u * i / a : sgn(u) * lerp(i, r, (v - a) / (1.3f - a))};
      };
    };
    const std::vector<float> ys = t.ys;
    t.ys = {1.5f, 2.2f, 2.8f, 3.16f, 3.27f, 3.36f};
    t.ub = {-a, a};
    const Cut way{-q.way, q.way, q.floor, T, .16f, 0, 0, 0};
    const float y0 = k.side[0].x > .8f ? .93f : .90f;
    t.sheet(t.m, wall(w * q.end), -w, {-1.3f, 1.3f, y0, k.top()}, {{0, o}}, {way});
    t.sheet(t.m, wall(w * (q.end - .10f)), w, {-1.3f, 1.3f, q.floor, 3.2f}, {{0, i}}, {way});
    t.rim(t.m, wall(w * q.end), -w, way, {{0, .02f}, {0, -.10f}}, frame, q.floor + .01f);
    if (q.kind != CK_MF01 && t.fine == K::BODY) {
      std::vector<vec2> p{{.205f, 0}};
      for (int j = 0; j < 4; j++) p.push_back({.195f - j * .050f, .030f}), p.push_back({.170f - j * .050f, .006f});
      p.push_back({0, .025f});
      t.rim(t.m, wall(w * (q.end - .10f)), w, way, p, S(0x222325, M_RUBBER, .5f), q.floor + .01f);
    } else if (t.fine != K::FAR)
      t.rim(t.m, wall(w * (q.end - .10f)), w, way, {{q.kind != CK_MF01 ? .20f : .07f, 0}, {.05f, .025f}, {0, .025f}}, frame, q.floor + .01f);
    t.ub.clear();
    t.ys = ys;
  }
  static vec3 inside(const TrainSkin &k, float x, float y, float s) {  // the lining, as far behind the skin as the edges of the windows are deep
    const float d = (k.at(y + .02f) - k.at(y - .02f)) / .04f, n = 1 / sqrtf(1 + d * d);
    return {x, y + d * n * k.wall, s * (k.at(y) - n * k.wall)};
  }
  static void notice(K &t, const TrainSkin &k, float x, float s, float y1, float y2, float y0, float w) {  // a board on the wall: what one ought to know from y1 to y2, the map from y0 to y1
    for (int i = 0; i < 2; i++) {
      const vec3 a = inside(k, x, i ? y0 : y1, s) - vec3{0, 0, s * .012f}, b = inside(k, x, i ? y1 : y2, s) - vec3{0, 0, s * .012f};
      K::pic(t.m, (a + b) * .5f, {-s * w, 0, 0}, (b - a) * .5f, i ? TrainSigns::map : TrainSigns::board, .3f, .02f);
    }
  }
  static void jamb(K &t, const TrainSkin &k, float x, float y0, float y1, float s, float to, Finish f) {  // the thickness of the wall beside a doorway
    const float y[] = {y0, 1.7f, 2.4f, y1};
    for (int i = 0; i < 3; i++) {
      const float a = s * k.at(y[i]), b = s * k.at(y[i + 1]), w = s * k.wall;
      Dig::face(t.m, {x, y[i], a}, {x, y[i], a - w}, {x, y[i + 1], b - w}, {x, y[i + 1], b}, {to, 0, 0}, f);
    }
  }
  static void frame(K &t, const K::Surf &out, float s, const Cut &c, float wall, Finish rubber, Finish lining, Finish pane, float door = 0) {  // a window: rubber round it, the pane, the edge inside. door: for one in a leaf, how wide its rubber is
    if (t.fine <= K::MID || door > 0)
      t.rim(t.m, out, s, c, {{door > 0 ? door : .048f, .004f}, {0, .012f}}, rubber);
    else
      t.rim(t.m, out, s, c, {{.050f, 0}, {.038f, .013f}, {0, .011f}}, rubber);
    if (t.fine != K::FAR) t.rim(t.m, out, s, c, {{0, .013f}, {0, -wall}}, lining);  // from a little over the rubber, or light shines through between them
    t.glass(out, s, c, -.016f, pane);
  }
  // On an axle across the car; s: the side its face looks to. A dark dish in the tyre with a cap of cast metal in the middle.
  static void wheel(K &t, vec3 c, float r, float w, float s, Finish tread, Finish dish, Finish cap) {
    const int N = t.fine == K::FAR ? 8 : t.fine == K::MID ? 10 : 14;
    const vec3 to{0, 0, s};
    t.m.st = tread;
    t.m.cyl(c - to * w, c, r, r, N, false);
    t.disc(c, to, r, tread, N);
    t.disc(c + to * .005f, to, r * .60f, dish, t.fine == K::FAR ? 6 : 12);
    if (t.fine == K::FAR) return;
    t.disc(c + to * .010f, to, r * .33f, cap, t.fine == K::BODY ? 12 : 8);
    if (t.fine != K::BODY || w < .2f) return;  // a steel wheel stands behind its frame
    t.m.st = S(0x5d6063, M_METAL, .5f, 0, .5f);
    t.m.cyl(c, c + to * .035f, r * .62f, r * .56f, 16, false);  // the edge of the rim
    t.m.st = cap;
    t.m.cyl(c, c + to * .055f, r * .34f, r * .20f, 10, false);
    t.disc(c + to * .055f, to, r * .20f, cap, 10);
  }

  struct Chair {  // how a type's seats look
    Finish shell, pan, edge;  // edge: of the seat itself, round the cushion
    vec4 seat, back;
    int kind;  // 0: MP 14 across the car, 1: MP 14 along the wall, 2: MF 01 across, 3: MF 01 along the wall
  };
  static void chair(K &t, const MetroNow::Seat &q, const Chair &c, Finish tube) {
    const bool wall = q.back == 0;
    const float w = wall ? sgn(q.z0 + q.z1) : 0;
    const vec3 F = wall ? vec3{0, 0, -w} : vec3{-(float)q.back, 0, 0}, L = wall ? vec3{1, 0, 0} : vec3{0, 0, 1};
    const float a = wall ? q.x0 : q.z0, b = wall ? q.x1 : q.z1, D = wall ? q.z1 - q.z0 : q.x1 - q.x0, W = (b - a) * .5f;
    const vec3 mid = wall ? vec3{(a + b) * .5f, q.y, w > 0 ? q.z1 : q.z0} : vec3{q.back > 0 ? q.x1 : q.x0, q.y, (a + b) * .5f};
    if (t.fine == K::FAR) {
      t.bend(mid, F, L, W, {{D, .40f}, {.05f, .42f}, {.02f, .95f}}, 1, c.shell);
      t.bend(mid, F, L, W, {{D, .40f}, {0, .40f}, {0, .95f}}, -1, c.shell);
      return;
    }
    const int n = t.fine == K::MID && c.kind != 2 ? 1 : b - a > .6f ? std::max(1, (int)((b - a) / .39f)) : 1;
    const float ww = (b - a) / n;
    if (t.big()) {
      // the shell, with round corners at the top of the back
      const std::vector<vec2> in{{D, .385f}, {D - .05f, .415f}, {.16f, .400f}, {.085f, .455f}, {.050f, .70f}, {.037f, .88f}, {.034f, .925f}, {.033f, .945f}},
          rear{{D, .355f}, {D - .05f, .375f}, {.11f, .355f}, {.035f, .43f}, {.008f, .70f}, {.001f, .88f}, {0, .925f}, {0, .945f}};
      const std::vector<float> top{0, 0, 0, 0, 0, 0, .018f, .060f};
      const std::vector<vec2> in0(in.begin(), in.begin() + 3), in1(in.begin() + 2, in.end()), rear0(rear.begin(), rear.begin() + 3), rear1(rear.begin() + 2, rear.end());
      const std::vector<float> top1(top.begin() + 2, top.end());
      const int parts = c.kind == 2 ? n : 1;
      for (int i = 0; i < parts; i++) {
        const vec3 o = mid + L * (-W + 2 * W * (i + .5f) / parts);
        const float w = W / parts - (parts > 1 ? .010f : 0);
        t.bend(o, F, L, w, in0, 1, c.edge);
        t.bend(o, F, L, w, in1, 1, c.shell, nullptr, top1);
        t.bend(o, F, L, w, rear, -1, c.kind == 0 ? c.pan : c.shell, nullptr, top);
        t.bend(o, F, L, w - .060f, {in.back(), rear.back()}, 1, c.shell);
        for (float s : {-1.f, 1.f}) {
          t.cheek(o + L * (s * w), F, L * s, in0, rear0, c.edge);
          t.cheek(o + L * (s * w), F, L * s, in1, rear1, c.shell, top1);
        }
      }
      if (c.kind == 0) {  // behind the back, towards the doors, a plate for the seats that fold up
        t.bend(mid, F, L, W - .01f, {{-.006f, .26f}, {-.006f, .90f}}, -1, S(0xc6c4bf, M_PLAIN, .3f));
        t.bend(mid, F, L, W - .01f, {{-.004f, .26f}, {-.004f, .90f}}, 1, c.pan);
      }
      if (c.kind == 1 || c.kind == 3)  // a box below
        t.bend(mid, F, L, W - .02f, {{D - .09f, .02f}, {D - .06f, .37f}}, 1, c.pan);
      else {  // it hangs on the wall by a bracket
        const vec3 o{mid.x, mid.y, mid.z < 0 ? a : b};
        const float s = mid.z < 0 ? 1.f : -1.f;
        const vec3 p = o + F * (D * .5f);
        Dig::face(t.m, p + vec3{0, .36f, 0}, p + vec3{0, .36f, s * W * 1.5f}, p + vec3{0, .12f, 0}, p + vec3{0, .36f, 0}, F, c.pan);
        Dig::face(t.m, p + vec3{0, .36f, 0}, p + vec3{0, .36f, s * W * 1.5f}, p + vec3{0, .12f, 0}, p + vec3{0, .36f, 0}, -F, c.pan);
      }
    }
    for (int i = 0; i < n; i++) {
      const vec3 o = mid + L * (-W + ww * (i + .5f));
      const float h = ww * .5f - .022f;
      if (c.kind == 0) {
        const Finish pale = S(0xdcdbd7, M_PLAIN, .22f);
        const std::vector<vec2> f{{-.008f, .30f}, {-.050f, .33f}, {-.062f, .75f}, {-.045f, .84f}, {-.008f, .86f}};
        if (t.big()) {
          t.bend(o, F, L, h - .005f, f, -1, pale);
          t.bend(o, F, L, h - .045f, {{-.055f, .40f}, {-.066f, .77f}}, -1, S(0xffffff, M_SIGN, .5f), &TrainSigns::lines14);
        } else
          for (float s : {-1.f, 1.f}) t.cheek(o + L * (s * (h - .005f)), F, L * s, f, {{-.008f, .30f}, {-.008f, .33f}, {-.008f, .75f}, {-.008f, .84f}, {-.008f, .86f}}, pale);
      }
      const std::vector<vec2> sit{{D - .012f, .395f}, {D - .028f, .445f}, {D * .5f, .448f}, {.13f, .435f}}, lean{{.092f, .50f}, {.075f, .70f}, {.060f, .87f}, {.056f, .905f}};
      const std::vector<float> front{.045f, .010f, 0, 0}, crown{0, 0, 0, .030f};
      if (t.big()) {
        const Finish cloth = S(0xffffff, M_SIGN, .8f);
        t.bend(o, F, L, h, sit, 1, cloth, &c.seat, front);
        t.bend(o, F, L, h, lean, 1, cloth, &c.back, crown);
      } else {  // the thickness of the cushions
        const Finish side = c.kind < 2 ? S(0x9a9186, M_PLAIN, .8f) : S(0x5c2c24, M_PLAIN, .8f), pad = c.kind == 0 ? S(0xb23f1c, M_PLAIN, .8f) : c.kind == 1 ? S(0x343b8c, M_PLAIN, .8f) : side;
        for (float s : {-1.f, 1.f}) {
          t.cheek(o + L * (s * h), F, L * s, {sit[1], sit[3]}, {{D - .03f, .40f}, {.13f, .40f}}, side);
          t.cheek(o + L * (s * h), F, L * s, lean, {{.07f, .50f}, {.045f, .70f}, {.034f, .87f}, {.032f, .905f}}, pad, crown);
        }
        t.bend(o, F, L, h - .030f, {{.056f, .905f}, {.032f, .905f}}, 1, pad);
      }
    }
    if (c.kind == 0) {  // a curved, pierced panel over the backs, between two tubes that bend forward to it
      const std::vector<vec2> p{{.070f, 1.00f}, {.040f, 1.05f}, {.028f, 1.12f}, {.034f, 1.19f}, {.012f, 1.225f}}, r{{.055f, .995f}, {.024f, 1.05f}, {.012f, 1.12f}, {.014f, 1.19f}, {.004f, 1.215f}};
      if (t.big()) {
        t.bend(mid, F, L, W - .05f, p, 1, S(0xffffff, M_SIGN, .5f), &TrainSigns::holes);
        t.bend(mid, F, L, W - .05f, r, -1, S(0x4a4744, M_PLAIN, .28f));
        t.bend(mid, F, L, W - .05f, {p.back(), r.back()}, 1, tube);
        if (t.fine == K::BODY)
          for (float s : {-1.f, 1.f})
            t.bar({mid + L * (s * (W - .022f)) + F * .02f + vec3{0, .88f, 0}, mid + L * (s * (W - .022f)) + F * .018f + vec3{0, 1.09f, 0}, mid + L * (s * (W - .034f)) + F * .020f + vec3{0, 1.15f, 0}, mid + L * (s * (W - .080f)) + F * .022f + vec3{0, 1.17f, 0}}, .017f, tube, 5);
      } else
        for (float s : {-1.f, 1.f}) t.cheek(mid + L * (s * (W - .05f)), F, L * s, p, r, tube);
    }
    if (c.kind == 2 && t.tiny() && ((q.x0 + q.x1) * .5f - (q.x0 < 0 ? -2.5f : 2.5f)) * q.back > 0) {  // a half ring to hold on to: between two seats, or on the corner by the aisle
      const float s = mid.z < 0 ? 1.f : -1.f, u = n > 1 ? 0 : s * (W - .13f), R = .105f;
      std::vector<vec3> p;
      for (int i = 0; i <= 8; i++) {
        const float g = PI * i / 8;
        p.push_back(mid + F * .018f + L * (u + cosf(g) * R) + vec3{0, .905f + sinf(g) * .125f, 0});
      }
      t.bar(p, .017f, tube, 6);
    }
  }
  static vec3 atCove(int kind, float s, float t, float lift) {  // on the slope above the doors, t from 0 at its foot to 1
    const auto c = cove(kind);
    const vec2 p = c[0] + (c[1] - c[0]) * t, d = norm(c[1] - c[0]);
    return {0, p.y + d.x * lift, s * (p.x - d.y * lift)};
  }
  // What differs from line to line within a type: the map over the doors.
  static void strips(MB &m, const Rolling &q, vec4 map, int line) {
    if (TrainMp05::has(q.kind)) return TrainMp05::strips(m, q, map, line);
    if (q.kind == CK_MF77) return TrainMf77::strips(m, q, map, line);
    if (q.kind == CK_MF19) return TrainMf19::strips(m, q, map, line);
    const TrainSkin &k = skin(q.kind);
    const float t0 = q.kind == CK_MF01 ? .12f : q.kind == CK_MF67 ? .16f : .38f, t1 = q.kind == CK_MF01 ? .86f : q.kind == CK_MF67 ? .84f : .97f, w = q.kind == CK_MF01 ? .82f : q.kind == CK_MF67 ? .78f : .70f;
    if (q.kind == CK_MF67 && (size_t)line < TrainSigns::ring.size())  // below the window in the middle
      for (float s : {-1.f, 1.f}) K::pic(m, {0, 1.53f, s * (k.at(1.49f) + .004f)}, {s * .19f, 0, 0}, {0, .19f, 0}, TrainSigns::ring[line], .3f);
    if (q.kind == CK_MF01 && (size_t)line < TrainSigns::ring.size())  // the number of the line on the white under the windows
      for (float s : {-1.f, 1.f})
        for (float x : {-2.5f, 2.5f}) K::pic(m, {x, 1.22f, s * (k.at(1.22f) + .004f)}, {s * .085f, 0, 0}, {0, .085f, s * (k.at(1.30f) - k.at(1.14f)) * .5f}, TrainSigns::ring[line], .3f);
    for (float s : {-1.f, 1.f})
      for (int i = 0; i < q.doors; i++) {
        const vec3 a = atCove(q.kind, s, t0, .012f), b = atCove(q.kind, s, t1, .012f);
        m.st = S(0xffffff, M_SIGN, .3f, .12f);
        const vec3 p = a + vec3{q.door(i) + s * w, 0, 0}, r{-s * 2 * w, 0, 0};
        m.quadUV(p, p + r, p + r + (b - a), p + (b - a), map);
      }
  }
  // What changes in a train as it runs, drawn anew for every picture and only close by. name: the picture of the next station's name, to: that stop, since: how
  // long the train has stood, or -1; time: for what blinks.
  static void live(MB &b, const Rolling &q, const mat4 &X, vec4 name, const MetroLine &l, int to, float since, float time) {
    MB m(b.out);
    m.X = X;
    if (TrainMp05::has(q.kind)) return TrainMp05::live(m, q, l, to, since, time);
    if (q.kind == CK_MF77) return TrainMf77::live(m, q, l, to, since, time);
    if (q.kind == CK_MF19) return TrainMf19::live(m, q, name, l, to, since, time);
    if (q.kind == CK_MF67 && q.look) return;  // paper maps
    if (q.kind == CK_MF01 || q.kind == CK_MF67) {  // on the map a lamp for every station still to come
      const bool old = q.kind == CK_MF67;
      const float t0 = old ? .16f : .12f, t1 = old ? .84f : .86f, w = old ? .78f : .82f;
      std::vector<int> on;  // as in MetroSigns::stops
      for (int j = 0; j < (int)l.stop.size(); j++)
        if (l.stop[j].pair < 0 || l.stop[j].pair > j) on.push_back(l.stop[j].station);
      const int n = (int)on.size(), at_ = (int)(std::find(on.begin(), on.end(), l.stop[to].station) - on.begin()), way = l.stop[to].nth == to ? 1 : -1;
      const float a0 = n > 7 ? .110f : .140f, a1 = n > 7 ? .910f : .940f, y = n > 7 ? .17f : .34f;
      m.st = S(0xffa31e, M_GLOW, .4f, .45f);
      for (int k = at_; k >= 0 && k < n; k += way) {
        if (k == at_ && fmodf(time, 1.f) > .6f) continue;
        for (float s : {-1.f, 1.f}) {
          const vec3 lo = atCove(q.kind, s, t0, .016f), up = atCove(q.kind, s, t1, .016f) - lo, r{-s * .007f, 0, 0}, h = norm(up) * .007f;
          for (int i = 0; i < q.doors; i++) {
            const vec3 p = lo + up * y + vec3{q.door(i) + s * (w - 2 * w * lerp(a0, a1, k / std::max(1.f, n - 1.f))), 0, 0};
            m.quad(p - r - h, p + r - h, p + r + h, p - r + h);
          }
        }
      }
      return;
    }
    const bool warn = since > MetroLine::TONE && since < MetroLine::SHUT + MetroLine::SHUTS;
    const TrainSkin &k = skin(q.kind);
    for (float s : {-1.f, 1.f}) {
      for (int i = 0; i + 1 < q.doors; i++) {  // screens between the doors: the name of the next station
        const float x = (q.door(i) + q.door(i + 1)) * .5f;
        const vec3 a = atCove(q.kind, s, .64f, .016f), u = atCove(q.kind, s, .92f, .016f) - a;
        K::pic(m, a + vec3{x, 0, 0}, {-s * .44f, 0, 0}, u, name, .25f, .16f);
      }
      m.st = warn ? S(0xff8a1e, M_GLOW, .4f, .35f) : S(0xfff6e8, M_GLOW, .4f, .05f);  // upright lights beside the doors, orange while they are about to close
      for (int i = 0; i < q.doors; i++)
        for (float w : {-1.f, 1.f}) {
          const float x = q.door(i) + w * (q.dw + .028f);
          const vec3 a = inside(k, x, 1.75f, s) - vec3{0, 0, s * .006f}, b = inside(k, x, 2.85f, s) - vec3{0, 0, s * .006f}, r{-s * .010f, 0, 0};
          m.quad(a - r, a + r, b + r, b - r);
        }
    }
  }

  // ---- MP 14 ----
  // Black face with a smile of light, white sides over a grey foot, a stripe of sky blue behind the front and along the roof, doors that run outside the walls.
  struct Mp14 : Paints {
    Finish white = S(0xd3d8dd, M_PLAIN, .20f), grey = S(0x74746f, M_PLAIN, .24f), blue = S(0x4a92dc, M_PLAIN, .20f), black = S(0x060708, M_PLAIN, .12f), roof = S(0x45484b, M_PLAIN, .55f), lining = S(0xe6e6e3, M_PLAIN, .16f), dado = S(0x817a73, M_PLAIN, .35f),
           ceil = S(0xaba5a0, M_PLAIN, .10f), slope = S(0xb9b4ae, M_PLAIN, .08f), bronze = S(0x5d534c, M_PLAIN, .22f), floor = S(0x7d7873, M_RUBBER, .45f), light = S(0xfffaf0, M_GLOW, .4f, .20f);
    static constexpr float FOOT = 1.40f, BAND = 3.13f, CAP = 3.39f;  // the grey ends, the blue begins, the blue ends
  };
  static std::vector<vec4> smile() {  // the lamp under the glass: a level bar whose thin ends stand up. Its lower and its upper edge, {u, y, u, y}, from the left
    std::vector<vec4> o;
    for (int s : {-1, 1})
      for (int i = 0; i < 12; i++) {
        const int j = (s < 0 ? 11 - i : i) - 3;
        const float t = PI * .5f * clampf((j - 1) / 5.f, 0, 1), f = (j + 3) * .245f;
        const vec2 a = j <= 0 ? vec2{f, 1.30f} : j > 6 ? vec2{1.075f + (j - 6) * .003f, 1.47f + (j - 6) * .175f} : vec2{.905f + .17f * sinf(t), 1.47f - .17f * cosf(t)},
                   b = j <= 0 ? vec2{f, 1.49f} : j > 6 ? vec2{1.010f + (j - 6) * .020f, 1.65f + (j - 6) * .087f} : vec2{.850f + .16f * sinf(t), 1.65f - .16f * cosf(t)};
        if (j > -3 || s > 0) o.push_back({s * a.x, a.y, s * b.x, b.y});
      }
    return o;
  }
  static Cut glass14() { return {-1.08f, 1.08f, 1.93f, 3.27f, .17f, 0, 0, .10f}; }
  static void mp14(K &t, const Rolling &q, bool front) {
    const Mp14 p;
    const bool crew = q.kind == CK_MP14C;
    const TrainSkin &k = skin(q.kind);
    const TrainNose n = nose(q.kind);
    const float E = q.end, D = q.dw, F = q.floor, xe = front ? n.xe : E, xi = front ? crew ? q.cab : 7.02f : E;
    t.ys = bends(q.kind);
    if (t.fine == K::FAR) t.ys = {1.5f, 2.4f, 3.25f, 3.36f, 3.42f};
    for (float s : {-1.f, 1.f}) {
      const K::Surf out = [&, s](float x, float y) { return vec3{x, y, s * k.at(y)}; }, in = [&, s](float x, float y) { return inside(k, x, y, s); };
      for (int i = 0; i < (front ? 3 : 4); i++) {
        const float x0 = i ? q.door(i - 1) + D : -E, x1 = i < 3 ? q.door(i) - D : E;
        const Cut win{i ? i < 3 ? x0 + .64f : x0 + .34f : x0 + .26f, i < 3 ? i ? x1 - .64f : x1 - .34f : x1 - .26f, 1.84f, 2.90f, .10f};
        if (t.big()) {
          t.sheet(t.m, out, s, {x0, x1, .93f, HEAD}, {{0, p.grey}, {p.FOOT, p.white}}, {win});
          t.sheet(t.m, in, s, {x0, x1, F, HEAD}, {{0, p.dado}, {1.24f, p.lining}}, {win}, 0, -s);
          frame(t, out, s, win, k.wall, p.rubber, p.lining, p.pane);
          for (float x : {x0, x1}) jamb(t, k, x, .93f, HEAD, s, x == x0 ? -1.f : 1.f, p.rubber);
          if (i % 3 && t.fine != K::FAR)  // the red of the seats goes on along the wall from back to back
            t.sheet(t.m, in, s, {(x0 + x1) * .5f - 1.17f, (x0 + x1) * .5f + 1.17f, F + .30f, 1.825f, .03f}, {{0, p.dado}, {F + .40f, S(0xcf5730, M_PLAIN, .20f)}}, {}, -.030f, -s);
        } else {
          t.rim(t.m, out, s, {win.x0 + .01f, win.x1 - .01f, 2.73f, 2.755f, 0}, {{0, -.02f}, {0, .012f}, {-.012f, .012f}}, p.rubber);  // the vent at the top of the window
          t.spot(out, s, (win.x0 + win.x1) * .5f, 3.02f, .004f, .024f, p.dark, 10);
          const int N = i % 3 ? 5 : 2;
          for (int j = 0; j < N; j++) t.spot(out, s, lerp(x0 + .2f, x1 - .2f, j / (N - 1.f)), 3.07f, .004f, .028f, S(0xb4babf, M_PLAIN, .3f), 9);
          if (i % 3)
            for (float x : {x0 + .75f, x1 - .75f}) {  // hatches with round ends in the grey foot
              const Cut h{x - .26f, x + .26f, 1.08f, 1.28f, .10f};
              t.round_ = 2;
              t.rim(t.m, out, s, h, {{.012f, .004f}, {0, .004f}}, S(0x5e6469, M_PLAIN, .4f));
              t.round_ = 3;
              for (float e : {-.18f, .18f}) t.spot(out, s, x + e, 1.18f, .004f, .012f, p.steel, 6);
            }
          if (i % 3) {
            for (float e : {x0 + .42f, x1 - .42f})  // vents in the blue
              for (int j = 0; j < 4; j++) t.fill(out, s, {e - .26f, e + .26f, 3.275f + j * .022f, 3.286f + j * .022f, 0}, .004f, S(0x16324e, M_PLAIN, .5f));
            for (float to : {1.f, -1.f}) {  // a sticker on the glass, for both sides
              const vec3 c = out((win.x0 + win.x1) * .5f, 2.62f) + K::normal(out, 0, 2.62f, s) * (to * .012f - .02f), u = (out(0, 2.67f) - out(0, 2.57f)) * .5f;
              K::pic(t.m, c, {s * to * .16f, 0, 0}, u, TrainSigns::push, .4f);
            }
            for (float e : {-.55f, .55f}) {  // a white grip on the red shell of each bay
              const float x = (x0 + x1) * .5f + e;
              t.bar({in(x - .13f, 1.60f) - vec3{0, 0, s * .02f}, in(x - .11f, 1.62f) - vec3{0, 0, s * .06f}, in(x + .09f, 1.70f) - vec3{0, 0, s * .06f}, in(x + .13f, 1.70f) - vec3{0, 0, s * .02f}}, .014f, S(0xe6e6e3, M_PLAIN, .2f), 5);
            }
            // inside: what is printed beside the doors
            for (float e : {x0 + .33f, x1 - .33f}) {
              notice(t, k, e, s, 2.30f, 2.78f, 2.01f, .145f);
            }
            const vec3 c = in(x1 - .33f, 1.86f) - vec3{0, 0, s * .03f}, u = (in(0, 1.97f) - in(0, 1.75f)) * .5f;
            K::pic(t.m, c, {-s * .08f, 0, 0}, u, TrainSigns::alarm, .4f);
          }
        }
      }
      for (int i = 0; i < 3; i++) {
        const float c = q.door(i);
        if (t.big()) {
          Dig::face(t.m, {c - D, .93f, s * k.at(.93f)}, {c + D, .93f, s * k.at(.93f)}, {c + D, F, s * k.at(F)}, {c - D, F, s * k.at(F)}, {0, 0, s}, p.steel);
          Dig::face(t.m, {c - D, F + .003f, s * .98f}, {c + D, F + .003f, s * .98f}, {c + D, F + .003f, s * k.at(F)}, {c - D, F + .003f, s * k.at(F)}, {0, 1, 0}, p.steel);
          Dig::face(t.m, {c - D, HEAD, s * k.at(HEAD)}, {c + D, HEAD, s * k.at(HEAD)}, {c + D, HEAD, s * (k.at(HEAD) - k.wall)}, {c - D, HEAD, s * (k.at(HEAD) - k.wall)}, {0, -1, 0}, p.dark);
          if (t.fine != K::FAR) {
            t.plate(out, s, {c - 1.12f, c + 1.12f, 3.10f, 3.24f, .015f}, 0, .060f, p.blue, .014f);  // the rail the leaves hang on
            t.plate(out, s, {c - D - .06f, c + D + .06f, .945f, .985f, 0}, 0, .05f, p.steel);
            for (float w : {-1.f, 1.f}) {  // bars to hold on to on both sides
              const float x = c + w * (D + .075f);
              t.bar({{x, 1.62f, s * (k.at(1.62f) - k.wall - .005f)}, {x, 1.68f, s * (k.at(1.68f) - k.wall - .055f)}, {x, 2.74f, s * (k.at(2.74f) - k.wall - .055f)}, {x, 2.80f, s * (k.at(2.80f) - k.wall - .005f)}}, .015f, p.bronze, 4);
            }
          }
        } else {
          for (int j = 0; j < 5; j++) Dig::face(t.m, {c - D, F + .006f, s * (1.0f + j * .035f)}, {c + D, F + .006f, s * (1.0f + j * .035f)}, {c + D, F + .006f, s * (1.012f + j * .035f)}, {c - D, F + .006f, s * (1.012f + j * .035f)}, {0, 1, 0}, p.dark);
          for (float w : {-1.f, 1.f}) t.disc({c + w * .5f, HEAD + .02f, s * (k.at(HEAD) - k.wall - .035f)}, {0, -1, -s * .5f}, .03f, p.light, 8);
        }
      }
      if (t.big()) {
        t.sheet(t.m, out, s, {-E, xe, HEAD, k.top()}, {{0, p.white}, {p.BAND, p.blue}, {p.CAP, p.roof}});
        const auto c = cove(q.kind);
        // a bright slope, on it a band of black glass with maps and screens from end to end, then the ceiling
        const vec2 cut = c[0] + (c[1] - c[0]) * .30f;
        t.run(-E, xi, {c[0], cut}, s, 1, {p.slope});
        t.run(-E, xi, {cut, c[1]}, s, 1, {S(0x0d0f12, M_PLAIN, .07f)});
        t.run(-E, xi, {c[1], c[2], c[3]}, s, 1, {p.steel, p.ceil});
        if (t.fine != K::FAR)
          for (float x : {-2.5f, 2.5f}) t.bar({{x - 1.30f, 3.18f, s * .60f}, {x - 1.27f, 2.97f, s * .60f}, {x - 1.20f, 2.93f, s * .60f}, {x + 1.20f, 2.93f, s * .60f}, {x + 1.27f, 2.97f, s * .60f}, {x + 1.30f, 3.18f, s * .60f}}, .019f, p.bronze);  // rails to hold on to
        if (t.fine != K::FAR)
          for (float x = -6.6f; x < xi - .2f; x += .6f)
            if (fabsf(x - q.nearest(x)) > .5f) t.disc({x, 3.190f, s * (fmodf(x + 9, 1.2f) < .6f ? .50f : .26f)}, {0, -1, 0}, .046f, p.light, t.fine == K::BODY ? 9 : 5);
        for (int i = 0; i < 3; i++)
          Dig::face(t.m, {q.door(i) - .40f, 3.192f, s * .16f}, {q.door(i) + .40f, 3.192f, s * .16f}, {q.door(i) + .40f, 3.186f, s * .52f}, {q.door(i) - .40f, 3.186f, s * .52f}, {0, -1, 0}, p.light);
      } else {
        for (int i = 0; i < 3; i++)  // over the corners of the doorways lamps with round ends
          for (float w : {-1.f, 1.f}) {
            const float x = q.door(i) + w * (D + .20f);
            const vec3 a = atCove(q.kind, s, .04f, .010f), u = atCove(q.kind, s, .26f, .010f) - a, r{.17f, 0, 0};
            if (front && x > xi - .2f) continue;
            t.m.st = p.light;
            const vec3 o = a + vec3{x, 0, 0};
            Dig::face(t.m, o - r, o + r, o + u + r * .72f, o + u - r * .72f, {0, -1, -s}, p.light);
          }
        for (float x : {-2.5f, 2.5f}) {
          const vec3 a = atCove(q.kind, s, .64f, .008f), u = atCove(q.kind, s, .95f, .008f) - a;
          t.m.st = p.dark;
          t.m.quad(a + vec3{x + s * .48f, 0, 0} - u, a + vec3{x - s * .48f, 0, 0} - u, a + vec3{x - s * .48f, 0, 0} + u, a + vec3{x + s * .48f, 0, 0} + u);
        }
      }
    }
    // seats, each bay with a pole at the end of its backs that bends away to the ceiling
    const Finish coral = S(0xcf5730, M_PLAIN, .20f), royal = S(0x232d92, M_PLAIN, .20f), pan = S(0x4d4641, M_PLAIN, .22f), box = S(0xa39d97, M_PLAIN, .35f);
    for (auto &c : MetroNow::seats(q.kind, front)) {
      chair(t, c, c.back ? Chair{coral, pan, pan, TrainSigns::seat14, TrainSigns::back14, 0} : Chair{royal, box, pan, TrainSigns::seat14, TrainSigns::blue14, 1}, p.bronze);
      if (!c.back || !t.big()) continue;
      const float s = c.z0 + c.z1 < 0 ? 1.f : -1.f, z = s > 0 ? c.z1 + .012f : c.z0 - .012f, x = c.back > 0 ? c.x1 - .03f : c.x0 + .03f;
      if (t.fine == K::FAR)
        t.bar({{x, F + .4f, z}, {x, 3.19f, z}}, .018f, p.bronze);
      else
        t.bar({{x, F + .34f, z}, {x, 2.42f, z}, {x - c.back * .05f, 2.62f, z - s * .10f}, {x - c.back * .08f, 2.82f, z - s * .17f}, {x - c.back * .08f, 3.19f, z - s * .18f}}, .018f, p.bronze);
    }
    if (t.big()) {
      Dig::face(t.m, {-E, F, -1.13f}, {xi + (front && !crew ? .1f : 0), F, -1.13f}, {xi + (front && !crew ? .1f : 0), F, 1.13f}, {-E, F, 1.13f}, {0, 1, 0}, p.floor);
      const float xr = front ? 6.70f : E;
      Dig::face(t.m, {-E, k.top(), -k.side.back().y}, {xe, k.top(), -k.side.back().y}, {xe, k.top(), k.side.back().y}, {-E, k.top(), k.side.back().y}, {0, 1, 0}, p.roof);
      for (int i = 0; i < 3; i++) {  // equipment under long low covers
        const float x = -4.6f + i * 4.3f, l = i == 1 ? 1.75f : 1.45f;
        t.m.st = S(0x393c3f, M_PLAIN, .6f);
        t.m.bbox({x - l, 3.44f, -.66f}, {std::min(xr, x + l), 3.495f, .66f}, 4);
      }
      for (int i = 0; i < 3; i++) {  // a pole at every door, for half its height three tubes side by side
        const float c = q.door(i);
        if (t.fine == K::FAR) {
          t.bar({{c, F, 0}, {c, 3.2f, 0}}, .024f, p.bronze);
          continue;
        }
        t.m.st = p.bronze;
        t.m.cyl({c, F, 0}, {c, F + .07f, 0}, .062f, .024f, 10, false);
        t.bar({{c, F + .05f, 0}, {c, 3.2f, 0}}, .019f, p.bronze, 8);
        for (float w : {-1.f, 1.f}) t.bar({{c, F + .54f, 0}, {c + w * .070f, F + .68f, 0}, {c + w * .080f, F + 1.2f, 0}, {c + w * .070f, F + 1.72f, 0}, {c, F + 1.86f, 0}}, .017f, p.bronze);
      }
      const Finish ribs = S(0x161718, M_RUBBER, .7f);
      for (float w : {-1.f, 1.f})
        if (w < 0 || !front) portal(t, q, w, ribs, p.lining, ribs);
      // underneath: frame, boxes, bogies on tyres with their guide wheels lying flat
      t.m.st = p.under;
      t.m.bbox({-E, .66f, -1.05f}, {front ? 7.05f + longer(q.kind) : E, .935f, 1.05f});
      for (float x : {-1.9f, .1f, 1.75f}) {
        t.m.st = S(x == .1f ? 0x44484b : 0x303336, M_PLAIN, .6f);
        t.m.bbox({x - .78f, .30f, -1.02f}, {x + .78f, .67f, 1.02f}, 8);
      }
      for (float c : {-4.95f, 4.95f}) {
        t.m.st = p.under;
        t.m.bbox({c - 1.45f, .30f, -.70f}, {c + 1.45f, .62f, .70f});
        for (float x : {-.98f, .98f})
          for (float s : {-1.f, 1.f}) {
            wheel(t, {c + x, .49f, s * 1.10f}, .49f, .28f, s, p.rubber, S(0x222426, M_PLAIN, .6f), S(0x7b7f82, M_METAL, .45f, 0, .6f));
            if (t.fine != K::FAR) {
              t.m.st = p.rubber;
              t.m.cyl({c + x * 1.52f, .30f, s * 1.05f}, {c + x * 1.52f, .40f, s * 1.05f}, .15f, .15f, 7, false);
              t.disc({c + x * 1.52f, .40f, s * 1.05f}, {0, 1, 0}, .15f, p.rubber, 7);
            }
          }
      }
    } else {
      for (float s : {-1.f, 1.f})
        for (float x : {-1.9f, .1f, 1.75f}) {  // lids and yellow labels on the boxes
          t.m.st = S(0x232628, M_PLAIN, .5f);
          for (float e : {-.38f, .38f}) t.m.bbox({x + e - .33f, .35f, s * 1.025f - .006f}, {x + e + .33f, .62f, s * 1.025f + .006f}, 4 | 8);
          t.m.st = S(0xe2b81c, M_PLAIN, .5f);
          t.m.bbox({x + .52f, .50f, s * 1.034f - .003f}, {x + .62f, .57f, s * 1.034f + .003f}, 4 | 8);
        }
    }
    if (front) face14(t, q, n, p);
  }
  static void face14(K &t, const Rolling &q, const TrainNose &n, const Mp14 &p) {
    const bool crew = q.kind == CK_MP14C;
    const float dx = longer(q.kind);
    const TrainSkin &k = n.k;
    const K::Surf o = [&](float u, float y) { return n.at(u, y); };
    const float in = k.wall, F = q.floor, top = k.top();
    t.ub = across(n, t.fine);
    // where the black ends on the side: further back at the foot
    auto rake = [&](float y, float back) { return std::max(n.Z + n.A, n.u(lerp(6.94f, 7.11f, (y - .93f) / 2.34f) + dx, y)) + back; };  // never on the face itself
    auto strip = [&](float y0, float y1, float a, float b) {  // from a to b metres behind that line; below 0 the end of the front
      Cut c{rake(y0, a), b < 0 ? n.U() : rake(y0, b), y0, y1};
      c.lean0 = rake(y1, a) - c.x0, c.lean1 = b < 0 ? 0 : rake(y1, b) - c.x1;
      return c;
    };
    const Cut win = glass14(), clear = crew ? Cut{-.96f, .96f, 2.02f, 2.99f, .10f} : Cut{-.92f, .92f, 2.05f, 2.92f, .06f},  // what is left clear of the black print on the glass
               side = crew ? on(n, 6.72f + dx, 6.17f + dx, F + .02f, 3.02f, .13f) : [&] {  // the driver's door, or the window that narrows downwards
      Cut c = on(n, 6.64f, 5.99f, 1.84f, 3.05f, .10f);
      c.lean0 = n.u(6.87f, 3.05f) - c.x0;
      return c;
    }();
    if (t.big()) {
      for (int i = 0; i < 2; i++) {  // the face, below the blue band and beside it
        const float y0 = i ? p.BAND : .93f, y1 = i ? top : p.BAND;
        Cut mask{-rake(y0, 0), rake(y0, 0), y0, y1};
        mask.lean1 = rake(y1, 0) - mask.x1, mask.lean0 = -mask.lean1;
        t.sheet(t.m, o, -1, mask, {{0, p.black}, {3.44f, p.roof}}, {win});
      }
      for (int e = 0; e < 2; e++) {
        auto way = [&](const Cut &c) { return e ? c.mirror() : c; };
        t.sheet(t.m, o, -1, way(strip(.93f, p.BAND, 0, .15f)), {{0, p.blue}});
        if (t.fine != K::FAR) t.sheet(t.m, o, -1, way(strip(.93f, p.BAND, -.02f, .17f)), {{0, p.blue}}, {}, -.006f);  // below the seams, where the sheets do not bend at the same heights
        t.sheet(t.m, o, -1, way(strip(.93f, p.BAND, .15f, -1)), {{0, p.grey}, {p.FOOT, p.white}}, {way(side)});
        t.sheet(t.m, o, -1, way(strip(p.BAND, top, 0, -1)), {{0, p.blue}, {p.CAP, p.roof}});
        if (crew) {  // the door lies back in a niche
          const Cut d = way(side), w = way(on(n, 6.61f + dx, 6.29f + dx, 1.86f, 2.92f, .08f));
          t.rim(t.m, o, -1, d, {{.02f, .006f}, {0, .006f}, {0, -.045f}}, p.rubber);
          t.sheet(t.m, o, -1, d, {{0, p.grey}, {p.FOOT, p.white}}, {w}, -.045f);
          const K::Surf back = [&](float u, float y) { return n.at(u, y) - K::normal(o, u, y, -1) * .045f; };
          frame(t, back, -1, w, .04f, p.rubber, p.dark, p.pane);
        } else
          frame(t, o, -1, way(side), in, p.rubber, p.lining, p.pane);
        const float x = n.xe;
        jamb(t, k, x, .93f, HEAD, e ? -1.f : 1.f, -1, p.rubber);
      }
      // the top between the two sides
      const float w = k.side.back().y;
      std::vector<vec3> cap;
      for (float u : t.ub) cap.push_back(n.at(u, top));
      for (size_t i = 0; i + 1 < cap.size(); i++) Dig::face(t.m, {n.xe, top, cap[i].z}, cap[i], cap[i + 1], {n.xe, top, cap[i + 1].z}, {0, 1, 0}, p.roof);
      (void)w;
      // inside
      const Finish trim = S(0x2a2b2d, M_PLAIN, .35f), pale = S(0xc6c4bf, M_PLAIN, .25f);
      std::vector<Cut> hole{clear};
      if (!crew) hole.push_back(side), hole.push_back(side.mirror());
      const std::vector<float> ys = t.ys;
      if (t.fine == K::MID) t.ys = {2.5f};
      if (t.fine != K::FAR) t.sheet(t.m, o, -1, {-n.U(), n.U(), F, 3.33f}, crew ? std::vector<Band>{{0, trim}, {1.9f, S(0x8b8883, M_PLAIN, .4f)}, {3.0f, trim}} : std::vector<Band>{{0, p.dado}, {1.24f, p.lining}, {1.96f, p.dark}}, hole, -in, 1);
      t.ys = ys;
      if (t.fine == K::FAR)
        t.rim(t.m, o, -1, win, {{0, 0}, {0, -.05f}}, p.rubber);
      else {
        t.rim(t.m, o, -1, win, {{.028f, 0}, {.022f, .008f}, {.004f, .008f}, {0, -.024f}}, p.rubber);
        t.rim(t.m, o, -1, clear, {{0, -.022f}, {0, -in}}, p.rubber);
        // below the glass: a raised panel for the lamp, and between them a trough where the wipers rest
        t.plate(o, -1, {-1.09f, 1.09f, 1.19f, 1.865f, .10f, 0, 0, .20f}, 0, .028f, p.black, .012f);
        t.fill(o, -1, {-.98f, .98f, 1.868f, 1.925f, .01f}, .003f, S(0x1b1c1e, M_RUBBER, .85f));
      }
      t.sheet(t.m, o, -1, win, {{0, p.black}}, {clear}, -.022f);  // the print; the line of light and the display lie on it
      t.glass(o, -1, win, -.008f, S(0x1c2326, M_PANE, .06f, 0, crew ? .10f : .05f));
      const K::Surf low = [&](float u, float y) { return n.at(u, y); };
      t.plate(low, -1, {-1.17f, 1.17f, .70f, 1.05f, .05f}, -.12f, .085f, S(0x151618, M_PLAIN, .25f), .03f);  // the bumper beam, a groove along it
      if (t.fine != K::FAR) t.plate(low, -1, {-1.10f, 1.10f, .84f, 1.00f, .03f}, .085f, .115f, S(0x101113, M_PLAIN, .22f), .015f);
      t.m.st = p.under;
      t.m.bbox({6.9f, .42f, -.95f}, {7.30f + dx, .72f, .95f});
      // coupler: a plate with a cone and a round hole
      const Finish cast = S(0x85898c, M_METAL, .5f, 0, .5f);
      t.m.st = cast;
      t.m.bbox({7.25f + dx, .50f, -.09f}, {7.50f + dx, .66f, .09f});
      t.m.bbox({7.50f + dx, .42f, -.20f}, {7.56f + dx, .74f, .20f});
      if (t.fine != K::FAR) {
        t.m.cyl({7.56f + dx, .58f, -.09f}, {7.68f + dx, .58f, -.09f}, .065f, .03f, 10);
        t.disc({7.563f + dx, .58f, .09f}, {1, 0, 0}, .065f, p.dark, 10);
        for (float s : {-1.f, 1.f}) {
          t.m.st = S(0x5b5f62, M_PLAIN, .5f);
          t.m.bbox({6.95f, .22f, s * 1.0f - .13f}, {7.25f, .46f, s * 1.0f + .13f});
          t.m.st = p.rubber;
          t.m.cyl({7.30f, .29f, s * 1.0f}, {7.30f, .40f, s * 1.0f}, .17f, .17f, 14);
        }
        t.bar({{7.32f, .26f, -.95f}, {7.32f, .26f, .95f}}, .03f, p.under);
      }
      if (t.fine != K::FAR)
        for (float s : {-1.f, 1.f}) {  // two wipers at rest, crossed low on the glass
          auto at = [&](float u, float y, float h) { return n.at(u, y) + K::normal(o, u, y, -1) * h; };
          t.bar({at(s * .14f, 1.84f, .03f), at(s * .20f, 1.87f, .07f), at(s * -.40f, 2.005f, .05f)}, .017f, p.rubber, 5);
          t.bar({at(s * .10f, 2.06f, .012f), at(s * -.40f, 2.005f, .024f), at(s * -.86f, 1.965f, .012f)}, .014f, p.rubber, 4);
        }
      if (crew) {
        cabin(t, q, p.lining, S(0x3a3d40, M_PLAIN, .4f), S(0x9a9791, M_PLAIN, .4f));
      } else {  // a shelf under the glass, the wall below it
        const float x = 6.98f, y = 1.80f;
        for (float s : {-1.f, 1.f}) {
          Dig::face(t.m, {x, F, 0}, {x, F, s * 1.08f}, {x, y, s * 1.10f}, {x, y, 0}, {-1, 0, 0}, pale);
          Dig::face(t.m, {x, y, 0}, {x, y, s * 1.10f}, {7.38f, y + .06f, s * .95f}, {7.38f, y + .06f, 0}, {0, 1, 0}, pale);
        }
        t.run(6.9f, 7.32f, {{.80f, 3.165f}, {0, 3.205f}}, 1, 1, {p.ceil});
        t.run(6.9f, 7.32f, {{.80f, 3.165f}, {0, 3.205f}}, -1, 1, {p.ceil});
        if (t.fine != K::FAR) t.bar({{x - .02f, y + .02f, -.8f}, {x - .05f, y + .10f, -.76f}, {x - .05f, y + .10f, .76f}, {x - .02f, y + .02f, .8f}}, .016f, p.bronze);
      }
      return;
    }
    // small things: screws round the glass, wipers, seams, hoses, handrails
    const Finish screw = S(0x3a3d40, M_METAL, .4f, 0, .6f);
    const auto r = t.around(win, .045f);
    for (size_t i = 0; i + 1 < r.size(); i++) {
      const int m = std::max(1, (int)(len(r[i + 1] - r[i]) / .16f));
      for (int j = 0; j < m; j++) {
        const vec2 a = r[i] + (r[i + 1] - r[i]) * ((float)j / m);
        t.spot(o, -1, a.x, a.y, .003f, .008f, screw, 5);
      }
    }
    for (float s : {-1.f, 1.f}) {
      auto at = [&](float u, float y, float h) { return n.at(u, y) + K::normal(o, u, y, -1) * h; };
      const Cut seam = on(n, crew ? 6.17f : 5.93f, crew ? 6.16f : 5.92f, .95f, 3.12f, 0);
      t.fill(o, -1, s > 0 ? seam : seam.mirror(), .002f, S(0x5a5f63, M_PLAIN, .5f));
      if (crew) {
        for (float x : {6.78f + dx, 6.11f + dx}) {
          const float u = s * n.u(x, 1.9f);
          t.bar({at(u, 1.42f, 0), at(u, 1.45f, .04f), at(u, 2.35f, .04f), at(u, 2.38f, 0)}, .012f, p.steel, 6);
        }
        const float u = s * n.u(6.26f + dx, 1.7f);
        t.bar({at(u, 1.70f, -.045f), at(u, 1.70f, .0f), at(u - s * .09f, 1.70f, .0f)}, .010f, p.steel, 5);
      }
      t.bar({{7.45f + dx, .60f, s * .24f}, {7.52f + dx, .44f, s * .27f}, {7.46f + dx, .33f, s * .34f}, {7.30f + dx, .42f, s * .42f}}, .018f, p.rubber, 6);
    }
    for (int i = 0; i < 4; i++) t.fill(o, -1, {-.95f, .95f, .46f + i * .06f, .485f + i * .06f, 0}, -.13f, S(0x2b2d2f, M_PLAIN, .5f));
  }
  // The driver's place: wall and door behind him, the desk, his chair. A plain one that any type can take.
  static void cabin(K &t, const Rolling &q, Finish wall, Finish desk, Finish back) {  // wall: towards the passengers, back: behind the driver
    const TrainSkin &k = skin(q.kind);
    const Paints p;
    const float F = q.floor, x = q.cab, dx = longer(q.kind), up = high(q.kind);
    const std::vector<float> ys = t.ys, ub = t.ub;
    t.ys = {1.5f, 2.2f, 2.8f, 3.1f};
    t.ub.clear();
    const Cut pane{-.17f, .17f, 2.0f, 2.75f, .06f};
    for (float to : {-1.f, 1.f}) {
      const K::Surf s = [&](float u, float y) { return vec3{x + (to > 0 ? .03f : 0), y, u * (k.at(y) - .06f)}; };
      t.sheet(t.m, s, -to, {-1, 1, F, 3.22f}, {{0, to > 0 ? back : wall}}, {pane});
      if (t.fine == K::BODY && to < 0) {
        t.rim(t.m, s, 1, {-.32f, .32f, F + .02f, 2.98f, .05f}, {{.008f, .003f}, {0, .003f}}, p.rubber);
        t.rim(t.m, s, 1, pane, {{.03f, 0}, {.025f, .008f}, {0, .008f}, {0, -.03f}}, p.rubber);
      }
      if (to < 0) t.glass(s, 1, pane, -.01f, S(0x0c0f10, M_PANE, .06f, 0, .75f));
    }
    t.ys = ys, t.ub = ub;
    if (t.fine != K::FAR)
      for (float s : {-1.f, 1.f}) {
        t.run(x, 6.80f + dx, {{1.0f, 3.08f}, {.7f, 3.17f}, {0, 3.17f}}, s, 1, {desk});
        t.run(6.80f + dx, 7.12f + dx, {{.60f, 3.17f}, {0, 3.17f}}, s, 1, {desk});
      }
    if (t.fine == K::MID) Dig::face(t.m, {7.06f + dx, 1.77f + up, -.62f}, {7.06f + dx, 1.77f + up, .62f}, {7.24f + dx, 2.01f + up, .60f}, {7.24f + dx, 2.01f + up, -.60f}, {-1, .7f, 0}, S(0x1b1d1f, M_PLAIN, .4f));  // the board of the desk already shows through the glass
    if (t.fine != K::BODY) return Dig::face(t.m, {6.86f + dx, F, -1.02f}, {6.86f + dx, F, 1.02f}, {6.86f + dx, 1.76f, 1.02f}, {6.86f + dx, 1.76f, -1.02f}, {-1, 0, 0}, desk);
    Dig::face(t.m, {x, F, -1.1f}, {7.3f + dx, F, -1.1f}, {7.3f + dx, F, 1.1f}, {x, F, 1.1f}, {0, 1, 0}, S(0x2f3133, M_RUBBER, .7f));
    const float d = 6.86f + dx, h = 1.74f + up;
    Dig::face(t.m, {d, F, -1.02f}, {d, F, 1.02f}, {d, h, 1.02f}, {d, h, -1.02f}, {-1, 0, 0}, desk);
    Dig::face(t.m, {d, h, -1.02f}, {d, h, 1.02f}, {7.22f + dx, h + .05f, 1.0f}, {7.22f + dx, h + .05f, -1.0f}, {0, 1, 0}, desk);
    Dig::face(t.m, {7.06f + dx, h + .03f, -.62f}, {7.06f + dx, h + .03f, .62f}, {7.24f + dx, h + .27f, .60f}, {7.24f + dx, h + .27f, -.60f}, {-1, .7f, 0}, S(0x1b1d1f, M_PLAIN, .4f));
    K::pic(t.m, {7.143f + dx, h + .155f, 0}, {0, 0, .40f}, {.07f, .095f, 0}, TrainSigns::desk, .3f, .16f);
    t.bar({{6.98f + dx, h + .02f, .42f}, {6.95f + dx, h + .13f, .42f}}, .014f, p.steel, 6);
    t.m.st = S(0xb02420, M_PLAIN, .3f);
    t.m.ball({6.95f + dx, h + .15f, .42f}, {.028f, .028f, .028f}, 6, 3);
    for (int i = 0; i < 6; i++) t.disc({6.95f + dx, h + .017f, -.75f + i * .07f}, {0, 1, 0}, .016f, S(i % 3 ? 0xd8dadc : 0x3fae5a, M_PLAIN, .3f), 7);
    const Finish seat = S(0x24272b, M_CLOTH, .85f);
    t.m.st = seat;
    t.m.box({6.42f + dx, F + .50f + up, 0}, {.22f, .05f, .23f});
    t.m.box({6.21f + dx, F + .85f + up, 0}, {.045f, .32f, .22f});
    t.m.st = p.steel;
    t.m.cyl({6.42f + dx, F, 0}, {6.42f + dx, F + .46f + up, 0}, .05f, .04f, 8);
  }
  // The driver, hands on the desk. He belongs to the lamps of the leading end, so nobody sits in the cab behind.
  static float high(int kind) { return kind == CK_MF67 ? .18f : kind == CK_MF77 ? .06f : 0; }  // how much higher the driver sits: in the old cars one sees half of him over the desk
  static void driver(MB &m, const Rolling &q) {
    MB none(m.out);
    K t(m, none, K::BODY);
    const float F = q.floor + high(q.kind), dx = longer(q.kind);
    const Finish coat = S(q.kind == CK_MF67 || q.kind == CK_MF77 ? 0x8297ab : 0x1c2530, M_CLOTH, .85f), skin_ = S(0xa8806a, M_PLAIN, .65f), hair = S(0x241c17, M_PLAIN, .8f);
    m.st = coat;
    m.ball({6.40f + dx, F + .80f, 0}, {.14f, .30f, .20f}, 10, 7);
    m.ball({6.40f + dx, F + 1.03f, 0}, {.10f, .10f, .235f}, 10, 6);
    for (float s : {-1.f, 1.f}) {
      t.bar({{6.40f + dx, F + 1.04f, s * .21f}, {6.50f + dx, F + .80f, s * .27f}, {6.62f + dx, F + .76f, s * .25f}, {6.84f + dx, F + .80f, s * .17f}}, .046f, coat, 7);
      t.bar({{6.42f + dx, F + .58f, s * .10f}, {6.78f + dx, F + .58f, s * .12f}, {6.80f + dx, F + .10f, s * .12f}}, .070f, coat, 7);
      m.st = skin_;
      m.ball({6.88f + dx, F + .81f, s * .16f}, {.05f, .025f, .035f}, 7, 5);
    }
    m.st = skin_;
    m.cyl({6.41f + dx, F + 1.08f, 0}, {6.42f + dx, F + 1.22f, 0}, .05f, .048f, 8, false);
    m.ball({6.44f + dx, F + 1.31f, 0}, {.095f, .125f, .078f}, 10, 8);
    m.ball({6.532f + dx, F + 1.300f, 0}, {.022f, .020f, .012f}, 5, 4);  // nose
    m.st = hair;
    m.ball({6.415f + dx, F + 1.345f, 0}, {.098f, .110f, .086f}, 10, 8);
    for (float s : {-1.f, 1.f}) t.disc({6.533f + dx, F + 1.325f, s * .030f}, {1, 0, s * .3f}, .012f, hair, 5), t.disc({6.525f + dx, F + 1.347f, s * .032f}, {1, .3f, s * .3f}, .016f, hair, 4);
  }
  static void leaf14(K &t, const Rolling &q, float d) {  // one leaf on the right side, its closing edge at 0
    const Mp14 p;
    const TrainSkin &k = skin(q.kind);
    const float D = q.dw, a = std::min(0.f, d * D), b = std::max(0.f, d * D), y0 = .985f, y1 = 3.10f, o_ = .034f;
    t.ys = t.fine == K::FAR ? std::vector<float>{1.5f, 2.4f} : std::vector<float>{1.24f, 1.70f, 2.45f};
    if (t.fine == K::BODY) t.round_ = 2;  // there are twelve leaves in a car
    const K::Surf o = [&](float x, float y) { return vec3{x, y, k.at(y) + o_}; }, i = [&](float x, float y) { return o(x, y) - K::normal(o, x, y, 1) * .062f; };
    const Cut win = d > 0 ? Cut{.118f, D - .060f, 1.78f, 2.92f, .12f} : Cut{-D + .060f, -.118f, 1.78f, 2.92f, .12f};
    const Cut pill = Cut{-.080f, .080f, 1.94f, 2.90f, .078f}.paint(p.blue), all{a, b, y0, y1};
    if (t.big()) {
      t.sheet(t.m, o, 1, all, {{0, p.grey}, {p.FOOT, p.white}}, {win, pill});
      t.sheet(t.m, i, 1, all, {{0, p.dado}, {1.24f, p.lining}, {1.70f, p.dark}}, {win}, 0, -1);
      frame(t, o, 1, win, .062f, p.rubber, p.dark, p.pane, .032f);
      t.rim(t.m, o, 1, all, {{0, 0}, {0, -.062f}}, p.rubber);
      const Cut post = d > 0 ? Cut{D, D + .095f, .96f, 3.12f} : Cut{-D - .095f, -D, .96f, 3.12f};
      t.plate(o, 1, post, -.028f, .042f, p.rubber);
      if (t.fine != K::FAR) {  // where the operators have their mark: the line
        const float x = d * (d > 0 ? .20f : .24f), h = d > 0 ? .090f : .078f, w = d > 0 ? .090f : .187f;
        const vec3 c = o(x, 1.58f) + vec3{0, 0, .004f}, u = (o(0, 1.58f + h) - o(0, 1.58f - h)) * .5f;
        K::pic(t.m, c, {w, 0, 0}, u, d > 0 ? TrainSigns::badge[q.kind == CK_MP14C ? 0 : q.look ? 2 : 1] : TrainSigns::word, .3f);
        t.ys = t.with(win);
      }
      if (t.fine != K::FAR) for (int e = 0; e < (t.fine == K::BODY ? 2 : 1); e++) t.sheet(t.m, e ? i : o, 1, d > 0 ? Cut{0, .014f, y0, y1} : Cut{-.014f, 0, y0, y1}, {{0, p.rubber}}, {}, e ? -.006f : .008f, e ? -1 : 1);
      return;
    }
    for (float y : {1.84f, 1.16f}) {  // small steel handles let into it
      t.round_ = 1;
      t.fill(o, 1, {d * .058f - .030f, d * .058f + .030f, y - .058f, y + .058f, .02f}, .002f, p.steel);
      t.fill(o, 1, {d * .058f - .022f, d * .058f + .022f, y - .050f, y + .050f, .015f}, .004f, S(0x34373a, M_METAL, .5f, 0, .5f));
      t.bar({o(d * .058f, y - .045f) + vec3{0, 0, .005f}, o(d * .058f, y + .045f) + vec3{0, 0, .005f}}, .007f, p.steel, 3);
    }
    const vec3 c = i(d * .40f, 1.92f) - vec3{0, 0, .010f}, u = (i(0, 1.99f) - i(0, 1.85f)) * .5f;
    K::pic(t.m, c, {-.07f, 0, 0}, u, TrainSigns::mind, .4f);
    K::pic(t.m, c + vec3{0, 0, .004f}, {.07f, 0, 0}, u, TrainSigns::mind, .4f);
  }
  static void lamps14(MB &m, const Rolling &q, bool tail) {
    MB none(m.out);
    K t(m, none, K::BODY);
    const TrainNose n = nose(q.kind);
    const K::Surf o = [&](float u, float y) { return n.at(u, y); };
    const Finish u_ = tail ? S(0xd02a1a, M_PLAIN, .22f, .14f) : S(0xdcdcd4, M_PLAIN, .22f, .05f), led = tail ? S(0xffb27a, M_GLOW, .3f, .45f) : S(0xffffff, M_GLOW, .3f, .75f), line_ = tail ? S(0xff2a18, M_GLOW, .3f, .12f) : S(0xf6f9ff, M_GLOW, .3f, .20f);
    const auto e = smile();
    for (size_t i = 0; i + 1 < e.size(); i++) {
      auto P = [&](const vec4 &v, bool up, float h) { return up ? n.at(v.z, v.w) + K::normal(o, v.z, v.w, -1) * h : n.at(v.x, v.y) + K::normal(o, v.x, v.y, -1) * h; };
      const vec3 f = K::normal(o, (e[i].x + e[i + 1].x) * .5f, 1.5f, -1), mid = n.at(0, 1.70f);
      Dig::face(m, P(e[i], false, .042f), P(e[i + 1], false, .042f), P(e[i + 1], true, .042f), P(e[i], true, .042f), f, u_);
      for (bool up : {false, true}) {
        const vec3 a = P(e[i], up, .042f), b = P(e[i + 1], up, .042f), to = mid - (a + b) * .5f;
        Dig::face(m, a, b, P(e[i + 1], up, .02f), P(e[i], up, .02f), up ? to : -to, u_);
      }
    }
    for (float s : {-1.f, 1.f})
      for (int i = 0; i < 4; i++) t.spot(o, -1, s * (.62f + i * .085f), 1.395f, .046f, i & 1 ? .030f : .022f, led, 10);
    t.ub = across(n, K::BODY);
    t.ys = {2.4f, 2.8f};
    t.rim(m, o, -1, glass14(), {{-.030f, .004f}, {-.052f, .004f}}, line_, 2.02f);  // the line of light along the glass, open at its foot
  }

  // ---- MF 01 ----
  // A dark shield between cheeks of jade, bulging sides, jade over white with a white line under a dark roof; or, look 1, silver over white with jade doors.
  struct Mf01 : Paints {
    Finish white = S(0xd0d2d1, M_PLAIN, .24f), jade = S(0x34887b, M_PLAIN, .24f), up, line, door, shield = S(0x26282a, M_PLAIN, .42f), roof = S(0x26282a, M_PLAIN, .6f), cream = S(0xd8cdb0, M_PLAIN, .28f), dado = S(0x5a554e, M_PLAIN, .45f),
           floor = S(0x4b4743, M_RUBBER, .36f), inner = S(0x3a3532, M_METAL, .35f, 0, .5f), panel = S(0x17181a, M_PLAIN, .08f), glow = S(0xf0dcaa, M_GLOW, .5f, .06f), tube = S(0x9da0a1, M_PLAIN, .16f), bellows = S(0x1d1e20, M_RUBBER, .8f);
    bool silver;
    explicit Mf01(int look) : silver(look == 1) {
      up = silver ? S(0x9aa0a4, M_PLAIN, .18f) : jade;
      line = silver ? up : white;
      door = jade;
    }
  };
  static Cut shield01() { return {-.62f, .62f, 1.06f, 3.25f, .05f, -.50f, .50f, .30f}; }
  static Cut glass01() { return {-.775f, .775f, 1.87f, 3.21f, .05f, -.30f, .30f, .04f}; }
  static void mf01(K &t, const Rolling &q, bool front) {
    const Mf01 p(q.look);
    const TrainSkin &k = skin(q.kind);
    const TrainNose n = nose(q.kind);
    const float E = q.end, D = q.dw, F = q.floor, xe = front ? n.xe : E, xi = front ? q.cab : E;
    t.ys = bends(q.kind);
    if (t.fine == K::FAR) t.ys = {1.4f, 2.05f, 2.65f, 3.08f, 3.21f, 3.27f};
    const std::vector<Band> bands{{0, p.white}, {1.52f, p.up}, {3.08f, p.line}, {3.21f, p.roof}};
    for (float s : {-1.f, 1.f}) {
      const K::Surf out = [&, s](float x, float y) { return vec3{x, y, s * k.at(y)}; }, in = [&, s](float x, float y) { return inside(k, x, y, s); };
      for (int i = 0; i < (front ? 3 : 4); i++) {
        const float x0 = i ? q.door(i - 1) + D : -E, x1 = i < 3 ? q.door(i) - D : E;
        const Cut win{i ? i < 3 ? x0 + .42f : x0 + .36f : x0 + .30f, i < 3 ? i ? x1 - .42f : x1 - .36f : x1 - .30f, 1.64f, 2.93f, .11f};
        if (t.big()) {
          t.sheet(t.m, out, s, {x0, x1, .90f, HEAD}, bands, {win});
          const std::vector<float> ys = t.ys;
          if (t.fine == K::BODY) t.ys = {1.4f, 2.05f, 2.65f, 3.0f};  // the lining does not need every bend of the outside
          t.sheet(t.m, in, s, {x0, x1, F, HEAD}, {{0, p.dado}, {1.30f, p.cream}}, {win}, 0, -s);
          t.ys = ys;
          frame(t, out, s, win, k.wall, p.rubber, p.cream, p.pane);
          for (float x : {x0, x1}) jamb(t, k, x, .90f, HEAD, s, x == x0 ? -1.f : 1.f, p.rubber);
        } else {
          t.fill(out, s, {win.x0 + .05f, win.x1 - .05f, 2.72f, 2.742f, 0}, .004f, S(0xb9bdbf, M_METAL, .35f, 0, .7f));  // the bar of the part that opens
          for (float x : {win.x0 + .22f, win.x1 - .22f})  // vents over the window
            for (int j = 0; j < 5; j++) t.fill(out, s, {x - .10f + j * .045f, x - .078f + j * .045f, 2.985f, 3.055f, 0}, .003f, S(0x1c2022, M_PLAIN, .5f));
          t.fill(out, s, {x0 + .02f, x1 - .02f, 1.512f, 1.528f, 0}, .004f, S(0x9aa09e, M_PLAIN, .4f));
          if (i % 3) {
            notice(t, k, x1 - .20f, s, 2.32f, 2.68f, 2.10f, .11f);
            const vec3 c2 = in(x0 + .20f, 2.0f) - vec3{0, 0, s * .02f}, u2 = (in(0, 2.11f) - in(0, 1.89f)) * .5f;
            K::pic(t.m, c2, {-s * .08f, 0, 0}, u2, TrainSigns::alarm, .4f);
          }
        }
      }
      for (int i = 0; i < 3; i++) {
        const float c = q.door(i);
        if (t.big()) {
          Dig::face(t.m, {c - D, .90f, s * k.at(.90f)}, {c + D, .90f, s * k.at(.90f)}, {c + D, F, s * k.at(F)}, {c - D, F, s * k.at(F)}, {0, 0, s}, p.steel);
          Dig::face(t.m, {c - D, F + .003f, s * .98f}, {c + D, F + .003f, s * .98f}, {c + D, F + .003f, s * k.at(F)}, {c - D, F + .003f, s * k.at(F)}, {0, 1, 0}, p.steel);
          Dig::face(t.m, {c - D, HEAD, s * k.at(HEAD)}, {c + D, HEAD, s * k.at(HEAD)}, {c + D, HEAD, s * (k.at(HEAD) - k.wall)}, {c - D, HEAD, s * (k.at(HEAD) - k.wall)}, {0, -1, 0}, p.dark);
          if (t.fine != K::FAR) {
            t.plate(out, s, {c - D - .05f, c + D + .05f, 3.075f, 3.115f, .01f}, 0, .035f, p.silver ? p.jade : p.white, .01f);  // a lip against the rain
            t.plate(out, s, {c - .42f, c + .42f, .93f, .965f, 0}, 0, .055f, p.steel);                                       // the step
            for (float w : {-1.f, 1.f}) {
              const float x = c + w * (D + .085f);
              t.bar({{x, 1.60f, s * (k.at(1.60f) - k.wall)}, {x, 1.72f, s * (k.at(1.72f) - k.wall - .065f)}, {x, 2.72f, s * (k.at(2.72f) - k.wall - .06f)}, {x, 2.84f, s * (k.at(2.84f) - k.wall)}}, .016f, p.tube, 5);
            }
          }
        } else
          for (int j = 0; j < 4; j++) Dig::face(t.m, {c - D, F + .006f, s * (.995f + j * .04f)}, {c + D, F + .006f, s * (.995f + j * .04f)}, {c + D, F + .006f, s * (1.01f + j * .04f)}, {c - D, F + .006f, s * (1.01f + j * .04f)}, {0, 1, 0}, p.dark);
      }
      if (t.big()) {
        std::vector<Cut> over;
        if (p.silver)
          for (int i = 0; i < 3; i++) over.push_back(Cut{q.door(i) - D, q.door(i) + D, HEAD - .01f, 3.21f}.paint(p.jade));  // the green of the doors goes on up to the roof
        t.sheet(t.m, out, s, {-E, xe, HEAD, k.top()}, bands, over);
        const auto c = cove(q.kind);  // a dark slope with a line of light on top, bright panels, a dark strip along the middle
        t.run(-E, xi, c, s, 1, {p.panel, S(0xfff6e4, M_GLOW, .5f, .22f), t.fine == K::BODY ? S(0x8d8468, M_PLAIN, .4f) : p.glow, p.panel, p.panel});
        if (t.fine == K::BODY)
          for (int j = 0, N = (int)((xi + E) / 1.2f); j < N; j++) {  // the bright panels, from end to end with fine joints
            const float a = lerp(-E, xi, (float)j / N) + .008f, b = lerp(-E, xi, (j + 1.f) / N) - .008f;
            Dig::face(t.m, {a, 3.158f, s * .735f}, {b, 3.158f, s * .735f}, {b, 3.217f, s * .275f}, {a, 3.217f, s * .275f}, {0, -1, 0}, p.glow);
          }
        t.m.st = S(0xa29b8b, M_PLAIN, .2f);
        t.m.cyl({-E + .2f, 2.955f, s * .945f}, {xi - .15f, 2.955f, s * .945f}, .019f, .019f, t.fine == K::FAR ? 3 : 6, false);
        if (t.fine != K::FAR)
          for (float x : {-2.5f, 2.5f}) t.bar({{x - 1.30f, 3.20f, s * .40f}, {x - 1.22f, 3.01f, s * .36f}, {x - 1.12f, 2.98f, s * .36f}, {x + 1.12f, 2.98f, s * .36f}, {x + 1.22f, 3.01f, s * .36f}, {x + 1.30f, 3.20f, s * .40f}}, .018f, p.tube);
        // the black hood along the roof, with steep sides; in front it slopes down to the glass
        const std::vector<vec2> hood{{.82f, 3.275f}, {.75f, 3.395f}, {.60f, 3.445f}, {0, 3.460f}};
        const float xh = front ? 6.60f + longer(q.kind) : E;
        t.run(-E, xh, hood, s, -1, {p.roof});
        for (size_t i = 0; i + 1 < hood.size(); i++) {
          const vec2 a = hood[i], b = hood[i + 1];
          Dig::face(t.m, {-E, a.y, s * a.x}, {-E, b.y, s * b.x}, {-E, 3.25f, s * b.x}, {-E, 3.25f, s * a.x}, {-1, 0, 0}, p.roof);
          if (front)
            Dig::face(t.m, {xh, a.y, s * a.x}, {xh, b.y, s * b.x}, {7.06f + longer(q.kind), 3.285f + (b.y - 3.275f) * .15f, s * b.x * .94f}, {7.06f + longer(q.kind), 3.285f, s * a.x * .94f}, {.4f, 1, i ? 0 : s * 2.f}, p.roof);
          else
            Dig::face(t.m, {E, a.y, s * a.x}, {E, b.y, s * b.x}, {E, 3.25f, s * b.x}, {E, 3.25f, s * a.x}, {1, 0, 0}, p.roof);
        }
      } else {
        for (float x = -E + .4f; x < xi - .2f; x += 1.1f) t.bar({{x, 2.955f, s * .945f}, {x, 3.04f, s * .97f}}, .009f, p.steel, 4);
        for (float x : {-5.6f, -3.1f, -.6f, 1.9f, 4.4f})  // grilles in the hood
          for (int j = 0; j < 4; j++) {
            const float y = 3.300f + j * .021f, z = .82f - (y - 3.275f) * .583f + .004f;
            Dig::face(t.m, {x, y, s * z}, {x + .55f, y, s * z}, {x + .55f, y + .012f, s * (z - .007f)}, {x, y + .012f, s * (z - .007f)}, {0, .5f, s}, S(0x060708, M_PLAIN, .8f));
          }
      }
    }
    const Finish shell = S(0x9c9484, M_PLAIN, .30f), pan = S(0x26272a, M_PLAIN, .5f);
    for (auto &c : MetroNow::seats(q.kind, front)) {
      chair(t, c, {c.back ? shell : p.cream, c.back ? pan : p.cream, c.back ? shell : p.cream, TrainSigns::lines01, TrainSigns::lines01, c.back ? 2 : 3}, S(0x9da0a1, M_PLAIN, .2f));
      if (!c.back || !t.big() || ((c.x0 + c.x1) * .5f - (c.x0 < 0 ? -2.5f : 2.5f)) * c.back < 0) continue;  // one pole for two backs
      const float s = c.z0 + c.z1 < 0 ? 1.f : -1.f, z = s > 0 ? c.z1 : c.z0, x = c.back > 0 ? c.x1 - .02f : c.x0 + .02f;
      if (t.fine == K::FAR)
        t.bar({{x, F + .9f, z}, {x, 3.18f, z}}, .018f, p.tube);
      else
        t.bar({{x, F + .86f, z}, {x + c.back * .02f, 2.55f, z - s * .03f}, {x + c.back * .09f, 2.98f, z - s * .12f}, {x + c.back * .18f, 3.20f, z - s * .22f}}, .017f, p.tube);
    }
    if (t.big()) {
      Dig::face(t.m, {-E, F, -1.12f}, {xi, F, -1.12f}, {xi, F, 1.12f}, {-E, F, 1.12f}, {0, 1, 0}, p.floor);
      for (int i = 0; i < 3; i++) {  // three tubes from the ceiling that run together above the floor
        const float c = q.door(i);
        if (t.fine == K::FAR) {
          t.bar({{c, F, 0}, {c, 3.19f, 0}}, .026f, p.tube);
          continue;
        }
        t.m.st = p.tube;
        t.m.cyl({c, F, 0}, {c, F + .05f, 0}, .055f, .024f, 10, false);
        t.bar({{c, F + .04f, 0}, {c, F + .84f, 0}}, .021f, p.tube, 8);
        for (int j = 0; j < 3; j++) {
          const vec3 r = yawDir(j * TAU / 3 + .5f) * .085f;
          t.bar({{c, F + .82f, 0}, vec3{c, F + .88f, 0} + r * .7f, vec3{c, F + .98f, 0} + r, vec3{c, 3.185f, 0} + r}, .016f, p.tube);
        }
        t.disc({c, 3.182f, 0}, {0, -1, 0}, .14f, p.steel, 12);
      }
      for (float w : {-1.f, 1.f})
        if (w < 0 || !front) portal(t, q, w, p.bellows, p.cream, p.cream);
      // steel wheels in frames that hold them from outside, boxes between
      t.m.st = p.under;
      t.m.bbox({-E, .66f, -1.05f}, {front ? 7.0f + longer(q.kind) : E, .905f, 1.05f});
      for (float x : {-1.8f, .15f, 1.9f}) {
        t.m.st = S(0x3f4245, M_PLAIN, .6f);
        t.m.bbox({x - .80f, .28f, -1.05f}, {x + .80f, .67f, 1.05f}, 8);
      }
      for (float c : {-4.95f, 4.95f}) {
        t.m.st = p.under;
        t.m.bbox({c - .35f, .26f, -.95f}, {c + .35f, .62f, .95f});
        for (float s : {-1.f, 1.f}) {
          for (float x : {-1.0f, 1.0f}) {
            wheel(t, {c + x, .43f, s * .79f}, .43f, .13f, s, S(0x5c5853, M_METAL, .45f, 0, .7f), S(0x2c2b2a, M_PLAIN, .6f), S(0x3a3a3a, M_METAL, .5f, 0, .5f));
            t.m.st = S(0x2a2c2e, M_PLAIN, .6f);
            t.m.bbox({c + x - .15f, .30f, s * .98f - .09f}, {c + x + .15f, .56f, s * .98f + .09f});
          }
          t.m.st = S(0x2a2c2e, M_PLAIN, .6f);
          t.m.bbox({c - 1.3f, .50f, s * .98f - .06f}, {c + 1.3f, .64f, s * .98f + .06f});
        }
      }
    } else
      for (float s : {-1.f, 1.f})
        for (float x : {-1.8f, .15f, 1.9f}) {
          t.m.st = S(0x2d3032, M_PLAIN, .5f);
          for (float e : {-.4f, .4f}) t.m.bbox({x + e - .35f, .33f, s * 1.055f - .006f}, {x + e + .35f, .62f, s * 1.055f + .006f}, 4 | 8);
        }
    if (front) face01(t, q, n, p, bands);
  }
  static void face01(K &t, const Rolling &q, const TrainNose &n, const Mf01 &p, const std::vector<Band> &bands) {
    const TrainSkin &k = n.k;
    const K::Surf o = [&](float u, float y) { return n.at(u, y); };
    const float top = k.top(), F = q.floor, C = n.Z + n.A, dx = longer(q.kind);
    t.ub = across(n, t.fine);
    const Cut sh = shield01(), win = glass01(), door = on(n, 6.88f + dx, 6.31f + dx, F + .02f, 2.98f, .10f), pane = on(n, 6.77f + dx, 6.43f + dx, 1.70f, 2.86f, .05f),
              edge = Cut{-.655f, .655f, .905f, 3.27f, .05f, -.505f, .505f, .42f};  // on line 9 the jade is only a border round the shield, wide below
    const Finish cheek = p.silver ? p.white : p.jade;
    if (t.big()) {
      t.round_ = t.fine == K::BODY ? 6 : 5;
      // the cheeks run together under the shield, and the white below rises to both sides
      t.round_ = 5;
      Cut mask{-1.42f, 1.42f, .90f, top, 0, 0, 0, 1.0f};
      mask.most = C;
      const Cut gap = Cut{-.76f, .76f, .42f, .70f, .04f, .02f, -.02f, 0}.paint(p.dark);
      const std::vector<float> bare = t.ys;
      for (const Cut &c : {mask, sh, edge, gap}) t.ys = t.with(c);  // all sheets of the front bend at the same heights, or white and jade cut through each other in the corners
      t.sheet(t.m, o, -1, {-C, C, .42f, 1.90f}, {{0, p.white}}, {mask, sh, gap});
      t.sheet(t.m, o, -1, mask, {{0, cheek}, {3.265f, p.roof}}, {p.silver ? edge : sh});
      if (p.silver) t.sheet(t.m, o, -1, edge, {{0, p.jade}}, {sh});
      t.ys = bare;
      // the shield: a matt foot, everything above it one sheet of glass
      t.sheet(t.m, o, -1, sh, {{0, p.shield}, {1.85f, p.dark}}, {win});
      t.round_ = 3;
      if (t.fine != K::FAR) {
        t.round_ = 5;
        t.rim(t.m, o, -1, sh, {{.016f, 0}, {.008f, .010f}, {-.010f, 0}}, p.rubber);
        t.round_ = 3;
        t.rim(t.m, o, -1, win, {{0, 0}, {-.012f, -.02f}, {0, -.06f}}, p.rubber);
        for (int i = 0; i < 2; i++) t.plate(o, -1, {-.715f + i * .010f, .715f - i * .010f, .370f + i * .145f, .505f + i * .145f, .02f}, -.05f, .135f - i * .012f, S(0x4b4845, M_METAL, .5f, 0, .5f), .025f);  // the bumper: two ribs of worn steel, wide open above
        auto at = [&](float u, float y, float h) { return n.at(u, y) + K::normal(o, u, y, -1) * h; };  // the one wiper: its arm beside the number, the blade along the foot of the glass
        t.bar({at(.40f, 1.60f, .015f), at(.34f, 1.64f, .05f), at(-.22f, 1.935f, .05f)}, .017f, p.rubber, 5);
        t.bar({at(.06f, 1.935f, .020f), at(-.22f, 1.945f, .030f), at(-.74f, 1.955f, .020f)}, .014f, p.rubber, 4);
      }
      t.glass(o, -1, win, -.008f, S(0x181d20, M_PANE, .05f, 0, .10f));
      if (t.fine != K::FAR) {
        const std::vector<float> ys = t.ys;
        if (t.fine == K::MID) t.ys = {2.5f};
        t.sheet(t.m, o, -1, {-n.U(), n.U(), F, 3.20f}, {{0, S(0x3c4043, M_PLAIN, .5f)}}, {win, pane, pane.mirror()}, -.07f, 1);
        t.ys = ys;
      }
      for (int e = 0; e < 2; e++) {
        auto way = [&](const Cut &c) { return e ? c.mirror() : c; };
        t.sheet(t.m, o, -1, way({C, n.U(), .90f, top}), bands, {way(pane)});
        if (t.fine != K::FAR) t.sheet(t.m, o, -1, way({C - .02f, C + .02f, .90f, 3.2f}), {{0, p.white}, {1.52f, cheek}}, {}, -.006f);  // below the seam
        t.sheet(t.m, o, -1, way({C, C + .16f, .42f, .90f, 0, 0, -.12f}), {{0, p.white}});  // the apron runs out behind the corner
        frame(t, o, -1, way(pane), .05f, p.rubber, p.dark, p.pane);
        if (t.fine != K::FAR) t.rim(t.m, o, -1, way(door), {{.022f, 0}, {.014f, .010f}, {-.008f, .010f}, {-.014f, 0}}, p.rubber);
        jamb(t, k, n.xe, .90f, HEAD, e ? -1.f : 1.f, -1, p.rubber);
      }
      std::vector<vec3> cap;
      for (float u : t.ub) cap.push_back(n.at(u, top));
      for (size_t i = 0; i + 1 < cap.size(); i++) Dig::face(t.m, {n.xe, top, cap[i].z}, cap[i], cap[i + 1], {n.xe, top, cap[i + 1].z}, {0, 1, 0}, p.roof);
      if (t.fine != K::FAR)
        for (float s : {-1.f, 1.f})  // on each cheek two lamps in oval frames, one above the other
          for (float y : {1.29f, 1.57f}) t.plate(o, -1, oval01(s, y), 0, .022f, S(0x9b9fa2, M_METAL, .38f, 0, .5f), .014f);
      t.round_ = 3;
      t.m.st = p.under;
      t.m.bbox({7.0f, .36f, -.75f}, {7.42f + dx, .55f, .75f});
      t.m.st = S(0x2b2d2f, M_METAL, .5f, 0, .5f);
      t.m.bbox({7.30f + dx, .34f, -.10f}, {7.78f + dx, .46f, .10f});
      t.m.bbox({7.78f + dx, .28f, -.16f}, {7.84f + dx, .52f, .16f});
      cabin(t, q, S(0x7c1f22, M_PLAIN, .3f), S(0x34373a, M_PLAIN, .45f), S(0x565b60, M_PLAIN, .45f));
      return;
    }
    auto at = [&](float u, float y, float h) { return n.at(u, y) + K::normal(o, u, y, -1) * h; };
    for (float s : {-1.f, 1.f}) {
      for (float x : {6.94f + dx, 6.24f + dx}) {
        const float u = s * n.u(x, 1.9f);
        t.bar({at(u, 1.35f, 0), at(u, 1.38f, .045f), at(u, 2.45f, .045f), at(u, 2.48f, 0)}, .013f, p.steel, 6);
      }
      const Cut c = on(n, 6.77f + dx, 6.43f + dx, 2.28f, 2.31f, 0), joint = on(n, 6.335f, 6.32f, .92f, 3.20f, 0);
      t.ys = t.with(pane);
      t.fill(o, -1, s > 0 ? joint : joint.mirror(), .005f, S(0x14201d, M_PLAIN, .6f));
      t.fill(o, -1, s > 0 ? c : c.mirror(), .004f, p.steel);
      const float u = s * n.u(6.38f + dx, 1.62f);
      t.bar({at(u, 1.62f, 0), at(u, 1.62f, .035f), at(u - s * .10f, 1.62f, .035f)}, .011f, p.steel, 5);
      t.m.st = p.steel;
      for (float y : {.44f, .70f}) t.m.bbox({6.42f + dx, y, s * 1.10f - .06f}, {6.78f + dx, y + .025f, s * 1.10f + .06f});
      for (float y : {1.29f, 1.57f})
        for (int j = 0; j < 4; j++) {
          const Cut v = oval01(s, y);
          t.spot(o, -1, (v.x0 + v.x1) * .5f + (j & 1 ? 1 : -1) * (v.x1 - v.x0) * .40f, y + (j & 2 ? 1 : -1) * .066f, .024f, .008f, p.steel, 5);
        }
    }
  }
  static Cut oval01(float s, float y) { return s > 0 ? Cut{.80f, 1.07f, y - .108f, y + .108f, .107f} : Cut{-1.07f, -.80f, y - .108f, y + .108f, .107f}; }
  static void leaf01(K &t, const Rolling &q, float d) {
    const Mf01 p(q.look);
    const TrainSkin &k = skin(q.kind);
    const float D = q.dw, a = std::min(0.f, d * D), b = std::max(0.f, d * D), y0 = .97f, y1 = 3.075f, o_ = .012f;
    t.ys = t.fine == K::FAR ? std::vector<float>{1.4f, 2.05f, 2.65f} : std::vector<float>{1.25f, 1.90f, 2.25f, 2.60f};
    if (t.fine == K::BODY) t.round_ = 1;  // nearly square corners, and twelve leaves in a car
    const K::Surf o = [&](float x, float y) { return vec3{x, y, k.at(y) + o_}; }, i = [&](float x, float y) { return o(x, y) - K::normal(o, x, y, 1) * .047f; };
    const Cut win = d > 0 ? Cut{.085f, D - .080f, 1.58f, 2.94f, .035f} : Cut{-D + .080f, -.085f, 1.58f, 2.94f, .035f}, all{a, b, y0, y1};
    if (t.big()) {
      t.sheet(t.m, o, 1, all, p.silver ? std::vector<Band>{{0, p.jade}} : std::vector<Band>{{0, p.white}, {1.52f, p.jade}}, {win});
      t.sheet(t.m, i, 1, all, {{0, p.inner}}, {win}, 0, -1);
      frame(t, o, 1, win, .047f, p.rubber, p.dark, p.pane, .024f);
      if (t.fine != K::FAR) t.ys = t.with(win);
      t.rim(t.m, o, 1, all, {{0, 0}, {0, -.047f}}, p.rubber);
      for (int e = 0; e < (t.fine == K::BODY ? 2 : 1); e++) t.sheet(t.m, e ? i : o, 1, d > 0 ? Cut{0, .022f, y0, y1} : Cut{-.022f, 0, y0, y1}, {{0, p.rubber}}, {}, e ? -.006f : .008f, e ? -1 : 1);
      if (t.fine != K::FAR) {
        t.fill(o, 1, d > 0 ? Cut{D - .020f, D, y0, y1} : Cut{-D, -D + .020f, y0, y1}, .008f, p.rubber);
      }
      return;
    }
    for (float y : {1.93f, 1.22f}) {  // slots to pull it by
      t.round_ = 1;
      t.fill(o, 1, {d * .050f - .017f, d * .050f + .017f, y - .062f, y + .062f, .015f}, .003f, S(0x15181a, M_PLAIN, .4f));
    }
    const vec3 c = i(d * .40f, 1.44f) - vec3{0, 0, .004f}, u = (i(0, 1.50f) - i(0, 1.38f)) * .5f;
    K::pic(t.m, c, {-.06f, 0, 0}, u, TrainSigns::mind, .4f);
  }
  static void lamps01(MB &m, const Rolling &q, bool tail) {
    MB none(m.out);
    K t(m, none, K::BODY);
    const TrainNose n = nose(q.kind);
    const K::Surf o = [&](float u, float y) { return n.at(u, y); };
    for (float s : {-1.f, 1.f})
      for (float y : {1.29f, 1.57f}) {
        const Cut v = oval01(s, y);
        const float u = (v.x0 + v.x1) * .5f - s * .022f;
        const bool red = tail, on = y > 1.4f;
        t.spot(o, -1, u, y, .025f, .088f, S(0x9aa0a4, M_METAL, .15f, 0, 1), 14);
        t.spot(o, -1, u, y, .028f, .070f, on ? S(red ? 0xff2412 : 0xf8fbff, M_GLOW, .3f, red ? .35f : .65f) : S(0x7d8488, M_METAL, .12f, 0, .8f), 14);
        if (red && on)
          for (int j = 0; j < 6; j++) {
            const float a = TAU * j / 6;
            t.spot(o, -1, u + cosf(a) * .042f, y + sinf(a) * .042f, .031f, .013f, S(0xff6a50, M_GLOW, .2f, .6f), 6);
          }
        if (!on) t.spot(o, -1, u, y, .031f, .046f, S(0x25292c, M_PLAIN, .06f), 12), t.spot(o, -1, u, y, .034f, .020f, S(0xd6dbde, M_METAL, .1f, 0, 1), 8);
      }
  }

  // ---- for the rest of the game ----
  static void car(K &t, const Rolling &q, bool front) { TrainMp05::has(q.kind) ? TrainMp05::car(t, q, front) : q.kind == CK_MF19 ? TrainMf19::car(t, q, front) : q.kind == CK_MF77 ? TrainMf77::car(t, q, front) : q.kind == CK_MF67 ? TrainMf67::car(t, q, front) : q.kind == CK_MF01 ? mf01(t, q, front) : mp14(t, q, front); }
  static void leaf(K &t, const Rolling &q, float d) { TrainMp05::has(q.kind) ? TrainMp05::leaf(t, q, d) : q.kind == CK_MF19 ? TrainMf19::leaf(t, q, d) : q.kind == CK_MF77 ? TrainMf77::leaf(t, q, d) : q.kind == CK_MF67 ? TrainMf67::leaf(t, q, d) : q.kind == CK_MF01 ? leaf01(t, q, d) : leaf14(t, q, d); }
  static void shut(K &t, const Rolling &q, bool front) {  // all leaves in their place, closed
    for (int j = 0; j < q.doors; j++)
      for (int w = 0; w < 2; w++) {
        t.m.X = t.g.X = mTrans({q.door(j, front), 0, 0}) * mQuat(qaxis({0, 1, 0}, w ? PI : 0));
        for (float e : {-1.f, 1.f}) {
          leaf(t, q, e);
          if (q.kind == CK_MF67 && j == q.doors - 1 && t.fine != K::FAR) TrainMf67::rail(t, q, e);
        }
      }
    t.m.X = t.g.X = mat4();
  }
  // The bellows from the rear end of a car to the next one: folds outside, folds round the way through, plates on the floor. d: how far he is who looks.
  static void bellows(MB &b, const Rolling &q, const CarPose &a, const CarPose &n, float d) {
    if (TrainMp05::has(q.kind)) return TrainMp05::bellows(b, q, a, n, d);
    const TrainSkin &k = skin(q.kind);
    const float E = q.end, F = q.floor, W = q.way + .015f, T = 2.985f, r = .17f;
    const int N = d < 12 ? 16 : d < 22 ? 8 : 4;
    const Finish dark = S(0x232323, M_RUBBER, .7f), pale = S(0x585654, M_RUBBER, .5f), plate = S(0x6f7275, M_METAL, .45f, 0, .7f);
    auto at = [&](vec2 p, float t) { return lerp(a.at({-E, p.y, p.x}), n.at({E, p.y, p.x}), t); };
    auto tube = [&](const std::vector<vec2> &p, const std::vector<vec2> &o, float to) {  // folds between the outlines p and o
      const vec2 mid{0, 2.1f};
      for (int j = 0; j < N; j++)
        for (size_t e = 0; e + 1 < p.size(); e++) {
          const float t0 = (float)j / N, t1 = (j + 1.f) / N;
          const auto &u = j & 1 ? o : p, &v = j & 1 ? p : o;
          const vec2 m = ((p[e] + p[e + 1]) * .5f - mid) * to;
          Dig::face(b, at(u[e], t0), at(u[e + 1], t0), at(v[e + 1], t1), at(v[e], t1), a.at(vec3{0, m.y, m.x}) - a.p, j & 1 ? pale : dark);
        }
    };
    static const float Y[] = {.98f, 1.5f, 2.1f, 2.7f, 3.0f, 3.16f, 3.27f, 3.36f, 3.42f};
    std::vector<vec2> p, o;
    for (int e = 0; e < 18; e++) {
      const float y = Y[e < 9 ? e : 17 - e], s = e < 9 ? 1.f : -1.f, z = std::min(k.at(y), 1.2f);
      p.push_back({s * (z - .05f), y - .02f}), o.push_back({s * (z - .12f), y - .07f});
    }
    tube(p, o, 1);
    p.clear(), o.clear();
    for (float g : {0.f, .06f})
      for (int e = 0; e < 10; e++) {
        const int h = e < 5 ? e : 9 - e;
        const float s = e < 5 ? 1.f : -1.f, t = PI * .5f * std::max(0, h - 1) / 3;
        (g > 0 ? o : p).push_back(h ? vec2{s * (W + g - r * (1 - cosf(t))), T + g - r * (1 - sinf(t))} : vec2{s * (W + g), F - .02f});
      }
    tube(p, o, -1);
    for (int j = 0; j < 3; j++) {  // the middle one lies on the two others
      const float t0 = j == 1 ? .22f : j * .5f, t1 = j == 1 ? .78f : .5f + j * .25f, y = F + (j == 1 ? .006f : .001f);
      Dig::face(b, at({-W, y}, t0), at({W, y}, t0), at({W, y}, t1), at({-W, y}, t1), {0, 1, 0}, plate);
      if (d < 12 && j == 1)
        for (float t : {.24f, .75f}) Dig::face(b, at({-W, y + .002f}, t), at({W, y + .002f}, t), at({W, y + .002f}, t + .02f), at({-W, y + .002f}, t + .02f), {0, 1, 0}, S(0xe4e2dc, M_PLAIN, .5f));
    }
  }
  static void lamps(MB &m, const Rolling &q, bool tail) {
    TrainMp05::has(q.kind) ? TrainMp05::lamps(m, q, tail) : q.kind == CK_MF19 ? TrainMf19::lamps(m, q, tail) : q.kind == CK_MF77 ? TrainMf77::lamps(m, q, tail) : q.kind == CK_MF67 ? TrainMf67::lamps(m, q, tail) : q.kind == CK_MF01 ? lamps01(m, q, tail) : lamps14(m, q, tail);
    if (!tail && !driverless(q.kind)) driver(m, q);
  }
  // What the front of the trains of a line says, in the direction way: where they go, and their number.
  static void sign(MB &m, const Rolling &q, int line, int way) {
    if (q.kind == CK_MF67) return TrainMf67::sign(m, q, line, way);
    if (TrainMp05::has(q.kind)) return TrainMp05::sign(m, q, line, way);
    if (q.kind == CK_MF77) return TrainMf77::sign(m, q, line, way);
    if (q.kind == CK_MF19) return TrainMf19::sign(m, q, line, way);
    if ((size_t)line * 2 + way >= TrainSigns::dest.size()) return;
    const TrainNose n = nose(q.kind);
    const bool mf = q.kind == CK_MF01;
    const K::Surf o = [&](float u, float y) { return n.at(u, y); };
    auto put = [&](float u, float y, float w, float h, float off, vec4 uv, float em) {
      const vec3 c = n.at(u, y) + K::normal(o, u, y, -1) * off, up = norm(n.at(u, y + .05f) - n.at(u, y - .05f)) * h;
      K::pic(m, c, {0, 0, -w}, up, uv, .25f, em);
    };
    if (q.kind != CK_MP14) put(mf ? .12f : .05f, mf ? 3.14f : 3.10f, .66f, .088f, mf ? -.05f : -.016f, TrainSigns::dest[line * 2 + way], .55f);  // the driverless ones show nothing
    put(mf ? .60f : -.86f, mf ? 1.75f : 1.785f, mf ? .150f : .125f, mf ? .094f : .078f, mf ? .014f : .034f, TrainSigns::number[line * 2 + way], .02f);
    if (mf) put(0, 1.38f, .125f, .125f, .006f, TrainSigns::ring[line], .02f);
    if (!mf) put(.21f, 1.395f, .055f, .055f, .046f, TrainSigns::plate[line], .02f);  // on the lamp, where the owner has his mark
  }
};
