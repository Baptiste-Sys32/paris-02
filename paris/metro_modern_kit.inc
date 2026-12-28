// ============================================================================
//  THE METRO OF PARIS: THE PARTS OF THE HALLS OF LINE 14
//     Walls, ceilings, floors, hoops and passages across the tracks, built from
//     a row of MODERN (metro_modern.inc). All these halls are straight, so one
//     frame does for each: x along the platforms, y up from them, z across.
//     Included by metro_looks.inc, whose codes and tools they use.
// ============================================================================
struct HallModern {
  const HallDress &o;
  const ModernHall &q;
  const HallShape &h;
  const MetroStation &s;
  Dig d;
  const float half, E, in;  // in: the inner face of the walls at the ends
  const bool isle;
  static constexpr float SPAN = 5, GATE = 2.93f, HEAD = 2.62f;  // from door to door; across, to the middle of the barriers; their upper edge
  static constexpr float LOW_U = 24, LOW_Y = 5.05f;              // k: from where on the ceiling is level, and how high
  static constexpr float ARCH_U = -31, ARCH_L = 1.1f;            // A: where it stands, and half as long as that
  static constexpr float BAY = 7.5f, COLUMN = 6.6f, FAT = .62f;  // C: from column to column along the hall, how far across, half their width
  static constexpr float DEPTH = 3.0f, BRIDGE = 3.62f;           // of a passage across the tracks: how far it reaches into the hall, its underside
  static constexpr float DEEP = .55f;                            // c: so much higher lie the fields between the beams
  static constexpr float BED = -6.35f;                           // G: across, where the garden begins

  HallModern(const HallDress &o_, const ModernHall &q_) : o(o_), q(q_), h(o_.h), s(o_.s), d(o_.here(0)), half(o_.half), E(o_.E), in(o_.half - .25f), isle(o_.s.form == 1) {}
  bool on(char c) const { return strchr(q.on, c) != nullptr; }
  bool has(char c) const { return strchr(q.more, c) != nullptr; }
  float wall(float g) const { return g > 0 ? h.R : h.L; }
  // Where one has to walk round something that stands on the platform: boxes from u to u, from v to v.
  static std::vector<vec4> blocks(const ModernHall &q, float half) {
    std::vector<vec4> o;
    if (strchr(q.more, 'k'))
      for (float u = LOW_U + 4; u < half - 2.25f; u += BAY)
        for (float g : {-1.f, 1.f}) o.push_back({u - .24f, u + .24f, g * 6.9f - .24f, g * 6.9f + .24f});
    if (strchr(q.more, 'C'))
      for (float u = -half + BAY; u < half - 1; u += BAY)
        for (float g : {-1.f, 1.f}) o.push_back({u - FAT, u + FAT, g * COLUMN - FAT, g * COLUMN + FAT});
    if (strchr(q.more, 'D')) o.push_back({29.3f, 30.7f, -.7f, .7f});
    return o;
  }

  // ---- surfaces ----
  static constexpr vec2 PANEL{.15f, .075f}, FLAG{.30f, .30f};  // how large the pattern of M_TILE is drawn: for the walls, for the floors
  static Finish sheet(unsigned c, float rough, bool bond = false, float em = 0) { return S(c, M_TILE, rough, em, (bond ? (float)TI_FLAT : 8.f) / 8); }
  void join(uint32_t v, bool turn) { turn ? (d.m.tri(v, v + 2, v + 1), d.m.tri(v, v + 3, v + 2)) : (d.m.tri(v, v + 1, v + 2), d.m.tri(v, v + 2, v + 3)); }  // four corners in a row, wound so that their front looks into the hall
  // Four corners, a to b along the foot and e, c above them, with a pattern whose sheets are w by t metres. from: how many of them lie before a.
  void lay(vec3 a, vec3 b, vec3 c, vec3 e, vec3 to, const Finish &f, float w, float t, vec2 from = {0, 0}, vec2 unit = PANEL) {
    MB &m = d.m;
    m.st = f;
    vec3 n = norm(cross(b - a, e - a));
    const bool turn = dot(n, to) < 0;
    if (turn) n = -n;
    const float u1 = from.x + len(b - a) / w, v1 = from.y + len(e - a) / t;
    const uint32_t v = m.vert(a, n, {from.x * unit.x, from.y * unit.y});
    m.vert(b, n, {u1 * unit.x, from.y * unit.y}), m.vert(c, n, {u1 * unit.x, v1 * unit.y}), m.vert(e, n, {from.x * unit.x, v1 * unit.y});
    join(v, turn);
  }
  void floor(float u0, float u1, float v0, float v1, const Finish &f, float y = .006f) { lay({u0, y, v0}, {u1, y, v0}, {u1, y, v1}, {u0, y, v1}, {0, 1, 0}, f, .30f, .30f, {0, 0}, FLAG); }
  void flat(float u0, float u1, float v0, float v1, float y, const Finish &f, float w, float t) { lay({u0, y, v0}, {u1, y, v0}, {u1, y, v1}, {u0, y, v1}, {0, -1, 0}, f, w, t); }
  void glow(vec3 a, vec3 b, vec3 c, vec3 e, vec3 to, unsigned col = 0xfffaf0, float em = .16f) { d.face(a, b, c, e, to, S(col, M_GLOW, .4f, em)); }
  // A picture that repeats every `every` metres from u0 to u1, between two lines along the hall.
  void strip(float u0, float u1, vec3 low, vec3 high, vec3 to, vec4 uv, float every, float em) {
    const int n = std::max(1, (int)roundf((u1 - u0) / every));
    d.m.st = S(0xffffff, M_SIGN, .5f, em);
    for (int i = 0; i < n; i++) {
      const float a = lerp(u0, u1, (float)i / n), b = lerp(u0, u1, (i + 1.f) / n);
      HallDress::pane(d.m, vec3{a, 0, 0} + low, vec3{b, 0, 0} + low, vec3{b, 0, 0} + high, vec3{a, 0, 0} + high, to, Dig::inner(uv));
    }
  }

  // ---- ceilings ----
  vec3 at(float a, float down = 0) const { return {0, h.SP + (h.RISE - down) * sinf(a), h.C + (h.W - down) * cosf(a)}; }  // a place on the vault, down: so far below it
  vec3 inward(float a) const { return norm(vec3{0, -sinf(a) / h.RISE, -cosf(a) / h.W}); }
  float lit(float u, float a) const {  // how much of that light a place on the vault gets
    if (q.cove != 'c') return 1;
    const float s_ = sinf(a);
    if (!on('l')) return lerp(1.f, .74f, smooth(0.f, .9f, s_));
    const float x = fabsf((u + half) / SPAN - floorf((u + half) / SPAN) - .5f) * 2;  // 0 in the middle of a bay
    return lerp(.60f, 1.f, sat((1 - x * x * 1.1f) * (1 - s_ * s_ * .95f) * 1.25f));
  }
  void barrel(float u0, float u1, bool fine) {
    const int N = on('l') ? 12 : 16;
    const bool smooth_ = q.roof == 's';
    const float w = on('n') ? 5.f : smooth_ ? 5.f : on('j') ? 2.4f : 1.5f, t = on('n') ? .62f : smooth_ ? 2.5f : 1.2f;
    const int m_ = !fine ? 1 : on('l') ? (int)roundf((u1 - u0) / 1.25f) : std::max(1, (int)roundf((u1 - u0) / 20));
    MB &m = d.m;
    float arc = 0;
    for (int i = 0; i < N; i++) {
      const float a0 = PI * i / N, a1 = PI * (i + 1) / N, L = len(at(a1) - at(a0));
      Finish f = smooth_ ? S(q.top, M_PLAIN, .55f) : sheet(q.top, .30f, on('j'));
      f.emis = q.cove == 'c' ? .055f : .015f;
      for (int j = 0; j < m_; j++) {
        const float x0 = lerp(u0, u1, (float)j / m_), x1 = lerp(u0, u1, (j + 1.f) / m_);
        auto put = [&](float x, float a, float s_) {  // the glow follows the colour: so the light behind the ledge fades towards the crown, and falls in pools
          m.st = f, m.st.col = f.col * lit(x, a);
          return m.vert(at(a) + vec3{x, 0, 0}, inward(a), {x / w * PANEL.x, s_ / t * PANEL.y});
        };
        const uint32_t v = put(x0, a0, arc);
        put(x1, a0, arc), put(x1, a1, arc + L), put(x0, a1, arc + L), join(v, true);
      }
      arc += L;
    }
    if (!fine) return;
    auto line = [&](float a, float wide, vec4 uv, float every, float em) {  // a printed strip on it: before the flat face that lies there and clear of its edges, or half of it would sink into the vault
      const int i = std::min(N - 1, (int)(a / PI * N));
      const vec3 p0 = at(PI * i / N), e = at(PI * (i + 1) / N) - p0, t_ = norm(e), n{0, t_.z, -t_.y};
      const float L = len(e), c = clampf((a / PI * N - i) * L, wide * .5f + .02f, L - wide * .5f - .02f);
      const vec3 to = dot(n, inward(a)) > 0 ? n : n * -1.f, p = p0 + t_ * c + to * .012f;
      strip(u0, u1, p - t_ * (wide * .5f), p + t_ * (wide * .5f), to, uv, every, em);
    };
    if (on('d'))
      for (float a : {.62f, .92f, 1.24f, PI - 1.24f, PI - .92f, PI - .62f}) line(a, .30f, LookArt::disks, 9.6f, .02f);
    if (on('i'))
      for (float a : {.77f, 1.42f, PI - 1.42f, PI - .77f}) line(a, .24f, LookArt::threes, 9.6f, .02f);
    if (on('p'))
      for (int i = 0; i < 9; i++) line(PI * .5f + (i - 4) * .27f, .16f, LookArt::sparks, 7.2f, .35f);
  }
  void crossing(bool fine) {  // two barrels that cut through each other: along the hall, and across it over every bay
    const int K = fine ? 8 : 4, n = (int)roundf(2 * half / BAY);
    const Finish f = S(q.top, M_PLAIN, .6f, .05f);
    MB &m = d.m;
    for (int b = 0; b < n; b++) {
      const float mid = -half + (b + .5f) * BAY, U = BAY * .5f;
      m.st = f;
      auto P = [&](int i, int j) {  // i across, j along
        const float a = PI * i / K, c = PI * j / K;
        return vec3{mid - U * cosf(c), h.SP + h.RISE * std::max(sinf(a), sinf(c)), h.C + h.W * cosf(a)};
      };
      auto put = [&](int i0, int j0, int i1, int j1, int i2, int j2) {
        const bool lengthwise = sinf(PI * (i0 + i1 + i2) / 3.f / K) > sinf(PI * (j0 + j1 + j2) / 3.f / K);  // which of the two one sees there
        auto N = [&](int i, int j) { return lengthwise ? inward(PI * i / K) : norm(vec3{cosf(PI * j / K) / U, -sinf(PI * j / K) / h.RISE, 0}); };
        const uint32_t v = m.vert(P(i0, j0), N(i0, j0), {0, 0});
        m.vert(P(i1, j1), N(i1, j1), {0, 0}), m.vert(P(i2, j2), N(i2, j2), {0, 0});
        dot(cross(P(i1, j1) - P(i0, j0), P(i2, j2) - P(i0, j0)), N(i0, j0) + N(i1, j1) + N(i2, j2)) > 0 ? m.tri(v, v + 1, v + 2) : m.tri(v, v + 2, v + 1);
      };
      for (int i = 0; i < K; i++)
        for (int j = 0; j < K; j++)
          if ((i < K / 2) == (j < K / 2)) put(i, j, i + 1, j, i + 1, j + 1), put(i, j, i + 1, j + 1, i, j + 1);
          else put(i, j, i + 1, j, i, j + 1), put(i + 1, j, i + 1, j + 1, i, j + 1);
      if (!fine) continue;
      for (float g : {-1.f, 1.f}) {  // a bright half round in the wall under every one of them
        static constexpr int M = 10;
        const float V = wall(g), r = .80f;
        auto e = [&](int j, float k_) { return vec3{mid - U * k_ * cosf(PI * j / M), h.SP + .10f + (h.RISE - .10f) * k_ * sinf(PI * j / M), V - g * .02f}; };
        for (int j = 0; j < M; j++) d.face({mid, h.SP + .10f, V - g * .02f}, {mid, h.SP + .10f, V - g * .02f}, e(j, r), e(j + 1, r), {0, 0, -g}, S(0xfbf4e2, M_PLAIN, .4f, .13f)), d.face(e(j, r), e(j + 1, r), e(j + 1, 1), e(j, 1), {0, 0, -g}, S(rgb(q.top) * .86f, M_PLAIN, .6f));
        d.along(mid - U, mid + U, V - g * .005f, h.SP - .02f, h.SP + .12f, -g, S(rgb(q.top) * .86f, M_PLAIN, .6f));
        for (float x : {-1.5f, 0.f, 1.5f}) d.along(mid + x - .035f, mid + x + .035f, V - g * .03f, h.SP + .1f, h.SP + (h.RISE - .1f) * r * sqrtf(1 - x * x / (U * U * r * r)), -g, S(0x6a6660, M_PLAIN, .5f));
        d.along(mid - U * r, mid + U * r, V - g * .03f, h.SP + 1.55f, h.SP + 1.62f, -g, S(0x6a6660, M_PLAIN, .5f));
      }
    }
  }
  void squares(float u0, float u1, float y, bool fine) {  // deep ones, with a round lamp in every other
    static constexpr float P = 1.75f, D = .42f, R_ = .16f;
    const int nu = std::max(1, (int)roundf((u1 - u0) / P)), nv = (int)roundf((h.R - h.L) / P);
    const float pu = (u1 - u0) / nu, pv = (h.R - h.L) / nv;
    const Finish white = S(q.top, M_PLAIN, .45f, .015f), low = S(rgb(q.top) * .96f, M_PLAIN, .5f, .01f);
    if (!fine) return flat(u0, u1, h.L, h.R, y, white, P, P);
    for (int i = 0; i <= nu; i++) d.deck(u0 + i * pu - (i ? R_ * .5f : 0), u0 + i * pu + (i < nu ? R_ * .5f : 0), h.L, h.R, y, low, -1);
    for (int j = 0; j <= nv; j++) d.deck(u0, u1, h.L + j * pv - (j ? R_ * .5f : 0), h.L + j * pv + (j < nv ? R_ * .5f : 0), y + .001f, low, -1);
    for (int i = 0; i < nu; i++)
      for (float e : {0.f, 1.f}) d.across(h.L, h.R, u0 + (i + e) * pu + (e ? -1 : 1) * R_ * .5f, y, y + D, e ? -1.f : 1.f, white);
    for (int j = 0; j < nv; j++)
      for (float e : {0.f, 1.f}) d.along(u0, u1, h.L + (j + e) * pv + (e ? -1 : 1) * R_ * .5f, y, y + D, e ? -1.f : 1.f, white);
    d.deck(u0, u1, h.L, h.R, y + D, S(rgb(q.top) * .93f, M_PLAIN, .5f, .03f), -1);
    d.m.st = S(0xfff6e4, M_GLOW, .4f, .18f);
    for (int i = 0; i < nu; i++)
      for (int j = i & 1; j < nv; j += 2) disc({u0 + (i + .5f) * pu, y + D - .012f, h.L + (j + .5f) * pv}, .24f, 8, {0, -1, 0});
  }
  void disc(vec3 c, float r, int n, vec3 to) {
    const uint32_t v = d.m.vert(c, to, {0, 0});
    for (int i = 0; i <= n; i++) d.m.vert(c + vec3{r * cosf(TAU * i / n), 0, r * sinf(TAU * i / n)}, to, {0, 0});
    for (int i = 0; i < n; i++) to.y < 0 ? d.m.tri(v, v + 1 + i, v + 2 + i) : d.m.tri(v, v + 2 + i, v + 1 + i);
  }
  void recesses(bool fine) {  // beams of concrete, and between them fields that lie higher
    const Finish f = S(q.top, M_TILE, .8f, .012f, TI_PLASTER / 8.f), dark = S(rgb(q.top) * .80f, M_TILE, .85f, 0, TI_PLASTER / 8.f);
    const float y = h.CROWN, D = DEEP, T = .36f;
    if (!fine) return flat(-in, in, h.L, h.R, y, f, 5, 5);
    d.deck(-in, in, h.L, h.R, y + D, dark, -1);
    const int n = (int)roundf(2 * half / SPAN);
    for (int i = 0; i <= n; i++) {
      const float u = -half + i * SPAN, a = std::max(-in, u - T), b = std::min(in, u + T);
      d.deck(a, b, h.L, h.R, y, f, -1);
      if (i) d.across(h.L, h.R, a, y, y + D, -1, f);
      if (i < n)
        for (float g : {-1.f, 1.f}) d.along(b, u + SPAN - T, wall(g) - g * .003f, y - .01f, y + D, -g, dark);
      if (i < n) d.across(h.L, h.R, b, y, y + D, 1, f);
    }
    for (float v : {-3.2f, 3.2f}) {  // two more along the hall, one over each barrier
      d.deck(-in, in, v - T, v + T, y - .001f, f, -1);
      for (float g : {-1.f, 1.f}) d.along(-in, in, v + g * T, y, y + D, g, f);
    }
    for (int i = 0; i < n; i++)  // light in every field
      for (float g : {-1.f, 1.f}) {
        const float u = -half + (i + .5f) * SPAN, v = g * 5.75f;
        glow({u - 1.5f, y + D - .03f, v - .09f}, {u + 1.5f, y + D - .03f, v - .09f}, {u + 1.5f, y + D - .03f, v + .09f}, {u - 1.5f, y + D - .03f, v + .09f}, {0, -1, 0});
      }
  }
  void fins(bool fine) {  // dark blades close together, and white light across every fourth metre
    const float y = h.CROWN;
    const Finish f = S(q.top, M_PLAIN, .6f), pale = S(0x55575b, M_METAL, .5f, 0, .3f);
    d.deck(-in, in, h.L, h.R, y + .02f, S(rgb(q.top) * .6f, M_PLAIN, .9f), -1);
    if (!fine) return;
    for (float g : {-1.f, 1.f}) {
      const float v0 = g * (GATE + .12f), v1 = wall(g);
      for (float u = -in + .3f; u < in - .1f; u += .46f) d.across(std::min(v0, v1), std::max(v0, v1), u, y - .22f, y + .02f, 1, f), d.across(std::min(v0, v1), std::max(v0, v1), u + .03f, y - .22f, y + .02f, -1, f), d.deck(u, u + .03f, std::min(v0, v1), std::max(v0, v1), y - .22f, pale, -1);
      for (float u = -half + 2.5f; u < half; u += 2.5f) glow({u - .06f, y - .24f, v0 + g * .1f}, {u + .06f, y - .24f, v0 + g * .1f}, {u + .06f, y - .24f, v1 - g * .3f}, {u - .06f, y - .24f, v1 - g * .3f}, {0, -1, 0}, 0xf4f8ff, .18f);
    }
  }
  void rounded(const std::vector<vec4> &open) {  // level concrete that comes down to the walls in a curve. open: where stairs pass through it
    const Finish f = S(q.top, M_TILE, .75f, .012f, TI_PLASTER / 8.f);
    static constexpr int N = 5;
    std::vector<float> u{-in, in};
    if (has('G')) u.push_back(GARDEN_END);
    for (auto &e : open) u.push_back(std::max(-in, e.x)), u.push_back(std::min(in, e.y));
    std::sort(u.begin(), u.end());
    const float r = HallShape::BEND, R0 = h.R - r, y = h.CROWN;
    for (size_t i = 0; i + 1 < u.size(); i++) {
      if (u[i + 1] - u[i] < .02f) continue;
      const float mid = (u[i] + u[i + 1]) * .5f, L0 = modernLeft(q, mid) + r;
      const vec4 *e = nullptr;
      for (auto &q_ : open)
        if (mid > q_.x && mid < q_.y) e = &q_;
      auto level = [&](float a, float b) { lay({u[i], y, a}, {u[i + 1], y, a}, {u[i + 1], y, b}, {u[i], y, b}, {0, -1, 0}, f, 1, 1); };
      e ? (level(L0, e->z), level(e->w, R0)) : level(L0, R0);
    }
    auto bend = [&](float g, float V, float u0, float u1) {
      for (int i = 0; i < N; i++) {
        const float a = PI * .5f * i / N, b = PI * .5f * (i + 1) / N;
        auto p = [&](float t, float x) { return vec3{x, y - r + r * cosf(t), V + g * r * sinf(t)}; };
        lay(p(a, u0), p(a, u1), p(b, u1), p(b, u0), {0, -1, -g}, f, 1, 1);
      }
    };
    bend(1, R0, -in, in);
    if (!has('G')) return bend(-1, h.L + r, -in, in);
    bend(-1, h.L + r, -in, GARDEN_END), bend(-1, r - h.R, GARDEN_END, in);
  }

  // ---- walls ----
  Finish skin(char c, unsigned col) const {
    if (c == 'b') return sheet(col, .07f);
    if (c == 't') return sheet(col, .16f);
    if (c == 'w') return S(col, M_WOOD, .45f);
    return sheet(col, c == 's' ? .10f : .20f, false, c == 's' ? .035f : 0);
  }
  void storey(float g, char c, unsigned col, float y0, float y1) {
    const float V = wall(g);
    const vec3 to{0, 0, -g};
    if (y1 - y0 < .05f) return;
    if (c == 'w') {  // boards on end: the grain and the joints of the wood run across its uv
      for (float u = -in; u < in - .01f; u += SPAN) {
        const float b = std::min(in, u + SPAN);
        d.m.st = skin(c, col);
        const uint32_t v = d.m.vert({u, y0, V}, to, {y0, u});
        d.m.vert({b, y0, V}, to, {y0, b}), d.m.vert({b, y1, V}, to, {y1, b}), d.m.vert({u, y1, V}, to, {y1, u}), join(v, g > 0);
      }
      return;
    }
    const float w = c == 't' ? .10f : q.bay, t = c == 't' ? .20f : c == 's' ? .46f : (y1 - y0) / std::max(1.f, roundf((y1 - y0) / 1.9f));
    lay({-in, y0, V}, {in, y0, V}, {in, y1, V}, {-in, y1, V}, to, skin(c, col), w, t);
  }
  void walls(float g, bool fine) {
    const float V = wall(g), top = q.roof == 'h' ? h.CROWN - 1.9f : h.SP;
    const bool green = has('G') && g < 0;
    if (green) garden(fine);
    if (isle) {
      const float a = green ? GARDEN_END : -in, v = green ? modernLeft(q, in) : V;
      return d.along(a, in, v, -1.4f, top, -g, S(0xd6d3ca, M_TILE, .25f, .015f, TI_FLAT / 8.f)), grid(g, a, v);
    }
    storey(g, q.low, q.cLow, .10f, q.mid), storey(g, q.high, q.cHigh, q.mid, top);
    const Finish dark = S(0x3a3b3d, M_PLAIN, .5f), silver = S(0xb4b8ba, M_METAL, .3f, 0, .8f), ledge = S(0xd9d7d0, M_PLAIN, .35f);
    d.along(-in, in, V - g * .015f, 0, .12f, -g, dark);
    if (!fine) return;
    if (top - q.mid > .3f) d.along(-in, in, V - g * .012f, q.mid - .035f, q.mid + .035f, -g, silver);
    if (q.cove == 'c') {  // a ledge, and light from behind it up the vault and from under it down the wall
      const float y = h.SP, v1 = V - g * .34f;
      d.along(-in, in, v1, y - .30f, y - .02f, -g, ledge), d.deck(-in, in, std::min(V, v1), std::max(V, v1), y - .30f, ledge, -1);
      d.along(-in, in, v1 - g * .004f, y - .22f, y - .10f, -g, S(0x9a9c9b, M_TILE, .4f, 0, TI_FLAT / 8.f));
      glow({-in, y - .03f, V}, {in, y - .03f, V}, {in, y + .01f, v1 + g * .04f}, {-in, y + .01f, v1 + g * .04f}, {0, 1, -g}), glow({-in, y - .305f, V - g * .08f}, {in, y - .305f, V - g * .08f}, {in, y - .305f, V - g * .16f}, {-in, y - .305f, V - g * .16f}, {0, -1, 0});
    } else if (q.cove == 'w') {
      const float y = q.mid + .06f, v1 = V - g * .20f;
      d.block({-in, y + .05f, std::min(V, v1)}, {in, y + .17f, std::max(V, v1)}, silver, 1 | 2);
      glow({-in, y, V - g * .05f}, {in, y, V - g * .05f}, {in, y + .049f, v1}, {-in, y + .049f, v1}, {0, -1, -g});
    }
    if (q.rib == '-') return;
    const int n = (int)roundf(2 * half / SPAN);
    const Finish f = q.rib == 's' ? S(q.cRib, M_METAL, .3f, 0, .8f) : S(q.cRib, M_PLAIN, .35f);
    for (int i = 1; i < n; i++) {
      const float u = -half + i * SPAN;
      if (q.rib == 's') d.block({u - .05f, .1f, std::min(V, V - g * .07f)}, {u + .05f, top, std::max(V, V - g * .07f)}, f, 4 | 8);
      else if (q.rib == 'g') d.block({u - .20f, 0, std::min(V, V - g * .16f)}, {u + .20f, top - .30f, std::max(V, V - g * .16f)}, f, 4 | 8), d.block({u - .035f, .3f, std::min(V, V - g * .175f)}, {u + .035f, top - .5f, std::max(V, V - g * .175f)}, S(rgb(q.cRib) * .55f, M_PLAIN, .4f), 4 | 8);
      else {  // o: along the wall, then inwards under the bright beginning of the vault
        const float y0 = top - 1.25f;
        d.block({u - .05f, q.mid, std::min(V, V - g * .10f)}, {u + .05f, y0, std::max(V, V - g * .10f)}, f, 4 | 8);
        d.m.st = f;
        vec3 a{u, y0, V - g * .05f};
        for (int j = 1; j <= 4; j++) {
          const float t = j / 4.f * 1.25f;
          const vec3 b{u, y0 + 1.75f * sinf(t), V - g * (.05f + 1.5f * (1 - cosf(t)))};
          Kit::strut(d.m, a, b, .10f, .10f), a = b;
        }
      }
    }
  }
  void grid(float g, float a, float V) {  // the wall behind a track, from a to the far end: pale squares between thin posts
    const Finish f = S(0x8f9294, M_PLAIN, .5f);
    for (float u = a + 1.25f; u < in; u += 2.5f) d.along(u - .03f, u + .03f, V - g * .012f, -1.3f, 3.3f, -g, f);
    for (float y : {-.05f, 1.1f, 2.25f}) d.along(a, in, V - g * .013f, y - .025f, y + .025f, -g, f);
  }

  // ---- floors ----
  void floors() {
    const Finish stone = S(q.stone, M_TILE, .15f, 0, TI_FLOOR / 8.f), cream = S(q.band, M_TILE, .17f, 0, TI_FLOOR / 8.f), dark = S(0x33322f, M_PLAIN, .3f), pale = S(0xdcd8cc, M_TILE, .2f, 0, TI_FLOOR / 8.f);
    const std::vector<float> sides = isle ? std::vector<float>{0} : std::vector<float>{1, -1};
    for (float g : sides) {
      const float v0 = isle ? -E + .75f : std::min(g * (E + .75f), g * (h.R - .02f)), v1 = isle ? E - .75f : std::max(g * (E + .75f), g * (h.R - .02f));  // from the studs behind the edge to the wall
      auto across = [&](float u0, float u1, const Finish &f, float y = .007f) { floor(u0, u1, v0, v1, f, y); };
      switch (q.floor) {
        case 's':  // fields of cream, each in a dark line
          for (float u = -half + 5; u < half - 4 && !isle; u += 10) {
            const float a = isle ? v0 + .5f : g > 0 ? v0 + .55f : v0 + .45f, b = isle ? v1 - .5f : g > 0 ? v1 - .45f : v1 - .55f;
            floor(u - 1.62f, u + 1.62f, a - .12f, b + .12f, dark, .006f), floor(u - 1.5f, u + 1.5f, a, b, cream, .009f);
          }
          for (float u = -half + 15; u < half - 14 && isle; u += 10) floor(u - 2.62f, u + 2.62f, -1.42f, 1.42f, dark, .006f), floor(u - 2.5f, u + 2.5f, -1.3f, 1.3f, cream, .009f);
          break;
        case 'c':
          for (float u = -half + 7.5f; u < half; u += 15) across(u - 1.02f, u + 1.02f, dark, .006f), across(u - .9f, u + .9f, cream, .009f);
          floor(-in, in, g > 0 ? v0 : v1 - .62f, g > 0 ? v0 + .62f : v1, cream, .011f);
          break;
        case 'k':  // from every second door a cream way with dark ribs in its middle
          for (float u = -half + 2.5f; u < half; u += 10) {
            across(u - .75f, u + .75f, cream, .008f);
            for (int i = -2; i <= 2; i++) across(u + i * .11f - .035f, u + i * .11f + .035f, dark, .011f);
          }
          break;
        case 'm': floor(-in, in, g > 0 ? v0 : v1 - 1.05f, g > 0 ? v0 + 1.05f : v1, cream, .008f); break;
        case 'g':  // a pale lane, and a short bar before every door
          floor(-in, in, g > 0 ? v0 : v1 - .85f, g > 0 ? v0 + .85f : v1, pale, .008f);
          for (float u = -half + 2.5f; u < half; u += SPAN) floor(u - .55f, u + .55f, g > 0 ? v0 + .18f : v1 - .34f, g > 0 ? v0 + .34f : v1 - .18f, dark, .011f);
          break;
        case 'o':
          for (float u = -half + SPAN; u < half - 1; u += SPAN) across(u - .07f, u + .07f, S(0x121213, M_PLAIN, .12f), .008f);
          for (float u : {-37.5f, 7.5f, 42.5f}) across(u - .6f, u + .6f, cream, .010f);
          break;
        case 'r': {
          const Finish grey = S(q.band, M_TILE, .22f, 0, TI_FLOOR / 8.f);
          for (int i = 0; i < 4; i++)
            for (float u = -in + 1.f + (i & 1) * 2.1f; u < in - 2.4f; u += 4.2f) floor(u, u + 2.4f, g > 0 ? v0 + .15f + i * .80f : v1 - .55f - i * .80f, g > 0 ? v0 + .55f + i * .80f : v1 - .15f - i * .80f, grey, .008f);
          break;
        }
        case 't': {  // small stones laid in rings round one spot
          d.m.st = S(0xffffff, M_SIGN, .3f);
          for (float u = -half + 15; u < half - 10; u += 30) {
            const float c = (v0 + v1) * .5f, r = 1.95f;
            HallDress::pane(d.m, {u - r, .010f, c - r}, {u + r, .010f, c - r}, {u + r, .010f, c + r}, {u - r, .010f, c + r}, {0, 1, 0}, Dig::inner(LookArt::rings));
          }
          break;
        }
      }
    }
  }

  // ---- over the tracks ----
  void hoops() {
    if (q.hoop == '-') return;
    const Finish f = S(q.iron, q.iron > 0x808080 ? M_METAL : M_PLAIN, .35f, 0, q.iron > 0x808080 ? .75f : 0);
    if (q.hoop == 'b') {  // a beam above either barrier on short posts
      for (float g : {-1.f, 1.f}) {
        d.block({-in, 3.02f, g * GATE - .12f}, {in, 3.26f, g * GATE + .12f}, f);
        for (float u = -half + SPAN; u < half - 1; u += SPAN) d.block({u - .05f, HEAD, g * GATE - .05f}, {u + .05f, 3.02f, g * GATE + .05f}, f, 4 | 8);
      }
      return;
    }
    static constexpr int N = 8;
    const std::vector<vec2> span = isle ? std::vector<vec2>{{2.48f, h.R}, {-2.48f, BED}} : std::vector<vec2>{{GATE, -GATE}};
    const int n = (int)roundf(2 * half / SPAN);
    d.m.st = f;
    for (int i = 1; i < n; i++)
      for (float x : q.hoop == 'p' ? std::vector<float>{-.42f, .42f} : std::vector<float>{0}) {
        const float u = -half + i * SPAN + x, r = .045f;
        for (vec2 e : span) {
          if (e.y == BED && u > GARDEN_END) e.y = -h.R;
          const float c = (e.x + e.y) * .5f, w = (e.y - e.x) * .5f;
          auto p = [&](int j, float more) {  // more: outwards
            const float a = PI * j / N, cs = cosf(a), sn = sinf(a), k = powf(fabsf(cs), .82f) * sgn(cs), l = powf(std::max(0.f, sn), .82f);  // fuller than an ellipse
            return vec3{u, HEAD + (q.peak - HEAD + more) * l, c - (w + sgn(w) * more) * k};
          };
          for (int j = 0; j < N; j++) {
            const vec3 a = p(j, -r), b = p(j + 1, -r), a1 = p(j, r), b1 = p(j + 1, r), x_{r, 0, 0};
            d.face(a - x_, a + x_, b + x_, b - x_, a - a1, f), d.face(a - x_, b - x_, b1 - x_, a1 - x_, {-1, 0, 0}, f), d.face(a + x_, b + x_, b1 + x_, a1 + x_, {1, 0, 0}, f);
          }
        }
      }
  }
  void names() {  // its name on the side of the beams that looks at the track: for those in the train, and for the platform across
    const float t = .40f, w = t * o.k.pw / o.k.ph;
    for (float g : {-1.f, 1.f})
      for (float u = -half + SPAN; u < half - 1; u += 2 * SPAN) d.sign({u, 2.355f, isle ? g * 2.596f : g * 2.822f}, w, t, {0, 0, isle ? g : -g}, o.name, .16f);
  }

  // ---- what crosses the hall ----
  static float under(const ModernHall &q) { return clampf(q.crown - 1.65f, 3.5f, BRIDGE); }  // the underside of a passage: the doors in the walls at the ends are 3 m high
  void gallery(float g, char kind) {  // a passage behind glass above the mouth of the tunnel, which it leaves free
    const float u1 = g * in, u0 = g * (in - DEPTH), y0 = under(q), y1 = y0 + .28f, top = h.CROWN, A = std::min(u0, u1), B = std::max(u0, u1);
    const Finish stone = S(0xa9a69d, M_TILE, .75f, 0, TI_PLASTER / 8.f), silver = S(0xb4b8ba, M_METAL, .3f, 0, .8f), dark = S(0x1b1c1f, M_PLAIN, .35f);
    const unsigned light = kind == 'b' ? 0x5a78ff : kind == 'm' ? 0x4a4c52 : 0xf6efdf;
    d.block({A, y0, h.L}, {B, y1, h.R}, stone, 1 | 2 | 16 | 32), d.across(h.L, h.R, u0, y0, y1, -g, kind == 'm' ? dark : stone);
    const int N = 18;
    auto roof = [&](float v) { return modernLevel(q) ? top : h.top(clampf(v, h.L + .001f, h.R - .001f)); };
    for (int i = 0; i < N; i++) {  // what one sees behind the glass: the lit wall there
      const float a = lerp(h.L, h.R, (float)i / N), b = lerp(h.L, h.R, (i + 1.f) / N);
      if (std::max(roof(a), roof(b)) < y1 + .1f) continue;
      d.face({u1 - g * .02f, y1, a}, {u1 - g * .02f, y1, b}, {u1 - g * .02f, std::max(y1, roof(b)), b}, {u1 - g * .02f, std::max(y1, roof(a)), a}, {-g, 0, 0}, S(light, M_PLAIN, .6f, kind == 'm' ? .02f : .11f));
    }
    for (float v : {-6.2f, 6.2f}) {  // ways on, dark
      if (roof(v) < y1 + 1.5f) continue;
      d.face({u1 - g * .05f, y1, v - .8f}, {u1 - g * .05f, y1, v + .8f}, {u1 - g * .05f, std::min(roof(v) - .25f, y1 + 2.2f), v + .8f}, {u1 - g * .05f, std::min(roof(v) - .25f, y1 + 2.2f), v - .8f}, {-g, 0, 0}, dark);
    }
    if (top - y1 > 1.5f) d.sign({u1 - g * .06f, y1 + std::min(1.75f, top - y1 - .4f), 0}, 1.7f, .44f, {-g, 0, 0}, MetroSigns::out, .08f);
    d.g.st = S(kind == 'b' ? 0x8fa8ff : 0xa9c0c4, M_PANE, .06f, 0, .05f);
    const float high = kind == 'a' || kind == 'p' ? top : std::min(top, y1 + (top - y1 > 2.2f ? 2.1f : 1.15f));
    if (kind == 'a' || kind == 'p') {  // a wall with a round opening full of glass
      const float R = std::min(4.6f, (top - y1) * 1.02f), high_ = top - y1 - .32f;
      const Finish round = kind == 'a' ? dark : S(0xe9dfca, M_PLAIN, .5f), wall_ = kind == 'a' ? S(q.top, M_PLAIN, .4f, .01f) : S(0xd9a28c, M_CORRUGATE, .6f);
      const int M = 14;
      auto e = [&](int i, float more) { return vec3{u0, y1 + (high_ + more) * sinf(PI * i / M), -(R + more) * cosf(PI * i / M)}; };
      for (int i = 0; i < M; i++) {
        const vec3 a = e(i, 0), b = e(i + 1, 0), a1 = e(i, .24f), b1 = e(i + 1, .24f);
        d.face(a, b, b1, a1, {-g, 0, 0}, round), d.face(a, b, b + vec3{g * .3f, 0, 0}, a + vec3{g * .3f, 0, 0}, vec3{0, 1, 0} * (y1 + 1 - (a.y + b.y) * .5f) - vec3{0, 0, a.z + b.z}, round);
        d.face({u0, a1.y, a1.z}, {u0, b1.y, b1.z}, {u0, std::max(b1.y, roof(b1.z)), b1.z}, {u0, std::max(a1.y, roof(a1.z)), a1.z}, {-g, 0, 0}, wall_);
      }
      for (float w : {-1.f, 1.f}) {
        const float a = w * (R + .24f), b = w > 0 ? h.R : h.L;
        for (int i = 0; i < 5; i++) {
          const float x0 = lerp(a, b, i / 5.f), x1 = lerp(a, b, (i + 1) / 5.f);
          if (std::max(roof(x0), roof(x1)) > y1) d.face({u0, y1, x0}, {u0, y1, x1}, {u0, std::max(y1, roof(x1)), x1}, {u0, std::max(y1, roof(x0)), x0}, {-g, 0, 0}, wall_);
        }
      }
      for (float v = -R + R / 3; v < R - .1f; v += R / 3) d.across(v - .03f, v + .03f, u0 - g * .01f, y1, y1 + high_ * sqrtf(1 - v * v / (R * R)), -g, silver);
      d.across(-R, R, u0 - g * .01f, y1 + 1.05f, y1 + 1.10f, -g, silver);
      d.g.quad({u0, y1, -R * .86f}, {u0, y1, R * .86f}, {u0, y1 + high_ * .5f, R * .86f}, {u0, y1 + high_ * .5f, -R * .86f}), d.g.quad({u0, y1 + high_ * .5f, -R * .6f}, {u0, y1 + high_ * .5f, R * .6f}, {u0, y1 + high_ * .8f, R * .6f}, {u0, y1 + high_ * .8f, -R * .6f});
    } else {
      const float V0 = h.L + (modernLevel(q) ? 0 : .3f), V1 = h.R - (modernLevel(q) ? 0 : .3f);
      const int n = (int)roundf((V1 - V0) / 1.4f);
      for (int i = 0; i <= n; i++) {
        const float v = lerp(V0, V1, (float)i / n);
        d.across(v - .03f, v + .03f, u0 - g * .01f, y1, std::min(high, roof(v)), -g, silver);
      }
      for (float y : {y1 + 1.05f, high - .06f}) d.across(V0, V1, u0 - g * .012f, y, y + .06f, -g, silver);
      d.g.quad({u0, y1, V0}, {u0, y1, V1}, {u0, high, V1}, {u0, high, V0});
      if (kind == 'b')  // thin dark rods that rise from the edge and spread
        for (int i = 0; i < 9; i++) {
          const float v = (i - 4) * .85f;
          d.m.st = dark, Kit::strut(d.m, {u0 - g * .06f, y1, v * .55f}, {u0 - g * .06f, std::min(top - .1f, roof(v * 1.5f) - .1f), v * 1.5f}, .035f, .035f);
        }
    }
    for (float v : {(E + h.R) * .5f, -(E + h.R) * .5f})  // light below it, over the platforms
      glow({A + .5f, y0 - .012f, v - 1.2f}, {A + .62f, y0 - .012f, v - 1.2f}, {A + .62f, y0 - .012f, v + 1.2f}, {A + .5f, y0 - .012f, v + 1.2f}, {0, -1, 0}), glow({B - .62f, y0 - .012f, v - 1.2f}, {B - .5f, y0 - .012f, v - 1.2f}, {B - .5f, y0 - .012f, v + 1.2f}, {B - .62f, y0 - .012f, v + 1.2f}, {0, -1, 0});
  }
  void arch() {  // of bare concrete from wall to wall, thick enough to carry a street
    static constexpr int N = 12;
    const float u0 = ARCH_U - ARCH_L, u1 = ARCH_U + ARCH_L, R = h.R - .55f, top = h.CROWN - (q.crown > 6 ? .95f : .42f), foot = std::max(2.4f, h.SP - .9f);
    const Finish f = S(0x9d9a92, M_TILE, .8f, 0, TI_PLASTER / 8.f), dark = S(0x7d7a73, M_TILE, .85f, 0, TI_PLASTER / 8.f);
    auto p = [&](int i) { return vec3{0, foot + (top - foot) * sinf(PI * i / N), R * cosf(PI * i / N)}; };
    for (int i = 0; i < N; i++) {
      const vec3 a = p(i), b = p(i + 1), x0{u0, 0, 0}, x1{u1, 0, 0};
      lay(a + x0, a + x1, b + x1, b + x0, vec3{0, foot, 0} - (a + b) * .5f + vec3{0, .01f, 0}, dark, 1, 1);
      for (float e : {0.f, 1.f}) {
        const vec3 x = e ? x1 : x0;
        auto up = [&](vec3 v) { return vec3{0, std::max(v.y, h.top(clampf(v.z, h.L + .001f, h.R - .001f))) + .02f, v.z}; };
        lay(a + x, b + x, up(b) + x, up(a) + x, {e ? 1.f : -1.f, 0, 0}, f, 1, 1);
      }
    }
    for (float g : {-1.f, 1.f}) {
      d.block({u0, 0, g * R}, {u1, foot, wall(g)}, f, 4 | 8), d.hard({u0, 0, g * R}, {u1, 4, wall(g)}, SF_BRICK);
      for (float x : {u0, u1}) d.across(std::min(g * R, wall(g)), std::max(g * R, wall(g)), x, foot, h.top(g * (h.R - .3f)), x > ARCH_U ? 1 : -1, f);
      glow({u0 + .4f, .02f, g * (R - .03f)}, {u1 - .4f, .02f, g * (R - .03f)}, {u1 - .4f, .06f, g * (R - .03f)}, {u0 + .4f, .06f, g * (R - .03f)}, {0, .5f, -g});
    }
  }
  void columns() {  // giants of dark drums, with light on two of their sides
    const Finish f = sheet(0x494c50, .45f), collar = S(0x1c1d1f, M_PLAIN, .4f);
    static constexpr int N = 12;
    for (float u = -half + BAY; u < half - 1; u += BAY)
      for (float g : {-1.f, 1.f}) {
        const float v = g * COLUMN, top = h.top(v) + .1f;
        for (int i = 0; i < N; i++) {
          const float a = TAU * i / N, b = TAU * (i + 1) / N;
          MB &m = d.m;
          m.st = f;
          const vec3 A{cosf(a), 0, sinf(a)}, B{cosf(b), 0, sinf(b)}, c{u, 0, v};
          const float x0 = 3.f * i / N * PANEL.x, x1 = 3.f * (i + 1) / N * PANEL.x, y1 = top / .95f * PANEL.y;
          const uint32_t k = m.vert(c + A * FAT, A, {x0, 0});
          m.vert(c + B * FAT, B, {x1, 0}), m.vert(c + B * FAT + vec3{0, top, 0}, B, {x1, y1}), m.vert(c + A * FAT + vec3{0, top, 0}, A, {x0, y1}), join(k, true);
        }
        d.m.st = collar, d.m.cyl({u, 0, v}, {u, .16f, v}, FAT + .05f, FAT + .05f, 12, false);
        for (float e : {-1.f, 1.f}) {
          const float x = u + e * (FAT + .06f);
          d.m.st = S(0xfff8ea, M_GLOW, .4f, .17f);
          for (float o_ : {-.13f, .13f}) d.m.box({x, 3.55f, v + o_}, {.035f, 1.15f, .035f}, 4 | 8 | (e > 0 ? 1 : 2));
          d.m.st = collar;
          for (float y : {2.36f, 3.55f, 4.74f}) d.m.box({x - e * .02f, y, v}, {.07f, .06f, .24f}, e > 0 ? 1 : 2);
        }
        d.hard({u - FAT * .86f, 0, v - FAT * .86f}, {u + FAT * .86f, 4, v + FAT * .86f}, SF_BRICK);
      }
    const Finish clay = S(0xb4684c, M_PLAIN, .4f);  // and thin courses of burnt clay along the cream walls
    for (float g : {-1.f, 1.f})
      for (float y : {.62f, 1.22f, 1.82f, 2.86f, 3.30f, 3.74f, 4.16f}) d.along(-in, in, wall(g) - g * .010f, y - .035f, y + .035f, -g, clay);
  }
  void drum() {  // a red cabinet let into a round block of stone
    const vec3 c{30, 0, 0};
    d.m.st = S(0xcfc4ae, M_PLAIN, .35f), d.m.cyl(c, c + vec3{0, 2.35f, 0}, .62f, .62f, 16), d.m.st = S(0x8f8a80, M_PLAIN, .4f), d.m.cyl(c, c + vec3{0, .12f, 0}, .65f, .65f, 16, false);
    for (float g : {-1.f, 1.f}) d.block({29.68f, .45f, g * .5f}, {30.32f, 1.95f, g * .635f}, S(0xc8242c, M_PLAIN, .3f)), d.along(29.78f, 30.22f, g * .64f, 1.35f, 1.75f, g, S(0xf4f2ec, M_PLAIN, .4f, .03f));
    d.hard({29.45f, 0, -.55f}, {30.55f, 2.4f, .55f}, SF_BRICK);
  }
  void garden(bool fine) {  // behind the glass beyond one track: round piers, dark soil, and plants of the tropics under white light
    const float V = h.L, y0 = -.55f, top = h.CROWN - HallShape::BEND, to = GARDEN_END, L = to + in;
    const Finish back = S(0x36443a, M_TILE, .85f, 0, TI_PLASTER / 8.f), stone = S(0xb9b6ad, M_TILE, .7f, 0, TI_PLASTER / 8.f), soil = S(0x3a2d22, M_PLAIN, .95f);
    d.along(-in, to, V, y0, top, 1, back), d.along(-in, to, BED, -1.42f, y0 + .12f, 1, stone), d.deck(-in, to, BED - .22f, BED, y0 + .12f, stone), d.deck(-in, to, V, BED - .22f, y0, soil);
    d.across(V, BED, .01f - in, y0, h.CROWN, 1, stone), d.across(V, -h.R, to, -1.4f, h.CROWN, -1, stone);
    if (!fine) return;
    d.hard({-in, -1.6f, BED - .3f}, {to, 3, BED}, SF_CONCRETE), d.hard({to, -1.6f, -h.R - .3f}, {in, 3, -h.R}, SF_CONCRETE);
    const float P = 6;
    for (float u = -in + 3; u < to - .6f; u += P) {
      d.m.st = stone, d.m.cyl({u, y0, BED - .62f}, {u, h.CROWN, BED - .62f}, .52f, .52f, 14, false);
      d.hard({u - .4f, -1.4f, BED - 1.02f}, {u + .4f, 3, BED - .22f}, SF_BRICK);
    }
    d.m.st = S(0xb4b8ba, M_METAL, .3f, 0, .8f);  // the frames of its panes; the glass itself would be hardly seen
    for (float u = -in + .5f; u < to; u += 3) d.m.box({u, 1.6f, BED - .05f}, {.03f, 2.1f, .03f}, 4 | 8);
    for (float y : {.42f, 3.6f}) d.m.box({(to - in) * .5f, y, BED - .05f}, {L * .5f, .03f, .03f}, 1 | 2);
    // plants: painted leaves on two sheets that cross
    Rng r(1998);
    static constexpr int N = 170;
    for (int i = 0; i < N; i++) {
      const float u = -in + 1.2f + (L - 2.4f) * (i + r.r(-.3f, .3f)) / (N - 1), k_ = r.r(.06f, .94f);  // the tall ones behind
      const int what = k_ > .55f ? r.i(2) : 1 + r.i(2);  // a palm, broad leaves, ferns
      const float H = what == 0 ? r.r(2.9f, 4.4f) : what == 1 ? r.r(1.5f, 2.6f) : r.r(.7f, 1.2f), W = H * (what == 0 ? .82f : what == 1 ? .95f : 1.7f), a = r.r(-.5f, .5f);
      const float deep = W * .5f * std::max(fabsf(sinf(a)), what == 2 ? 0 : fabsf(sinf(a + 1.4f))), v = clampf(lerp(BED - .35f, V + .45f, k_), V + .05f + deep, std::max(V + .06f + deep, BED - .26f - deep));  // no leaf goes through the parapet or the wall
      d.m.st = S(what == 2 ? 0xdfe8c8 : 0xffffff, M_SIGN, .75f, .035f);
      for (float t : what == 2 ? std::vector<float>{a} : std::vector<float>{a, a + 1.4f}) {
        const vec3 x{cosf(t) * W * .5f, 0, sinf(t) * W * .5f}, c{u, y0 - .02f, v};
        d.m.quadUV(c - x, c + x, c + x + vec3{0, H, 0}, c - x + vec3{0, H, 0}, Dig::inner(LookArt::leaves[what]));
      }
    }
    for (int i = 0; i < 6; i++) {  // lights at several levels among them
      const float u = -in + (i + .5f) * L / 6, y = i & 1 ? 3.9f : 2.9f;
      d.m.st = S(0xf4fbff, M_GLOW, .4f, .22f), d.m.box({u, y, V + .9f}, {.30f, .05f, .10f});
      d.lamp({u, y - .2f, V + 1.6f}, vec3{.86f, 1.0f, .90f} * 1.8f, 12);
    }
  }
  void bulkhead() {  // grey steel from the doors up to the ceiling
    const Finish f = S(0x8f9294, M_PLAIN, .35f);
    for (float g : {-1.f, 1.f}) {
      d.along(-in, in, g * (GATE + .115f), HEAD - .01f, h.CROWN + .02f, g, f), d.along(-in, in, g * (GATE - .10f), HEAD - .01f, h.CROWN + .02f, -g, f);
      for (float u = -half + SPAN; u < half - 1; u += SPAN) d.along(u - .012f, u + .012f, g * (GATE + .12f), HEAD, h.CROWN, g, S(0x55575a, M_PLAIN, .5f));
    }
  }
  void red() {  // over a door that waits for a repair: a red disc and its light on the floor
    for (float g : {-1.f, 1.f}) {
      const float u = g * 17.5f, v = g * (GATE + .17f), y = HEAD + .16f, v0 = v - g * .11f;
      d.block({u - .05f, HEAD - .01f, v0 - .04f}, {u + .05f, HEAD + .08f, v0 + .04f}, S(0x232426, M_PLAIN, .4f));  // it stands on the beam
      d.m.st = S(0xff1424, M_GLOW, .4f, .22f);
      d.m.cyl({u, y, v0 - g * .03f}, {u, y, v0 + g * .03f}, .11f, .11f, 12);
      d.lamp({u, 2.6f, v + g * .55f}, vec3{1.5f, .06f, .08f}, 4.6f);
    }
  }

  // The room itself. open: where stairs pass through the ceiling. For whoever is near also all that stands and hangs in it, but for what HALL_LOOK lists.
  void build(bool fine, const std::vector<vec4> &open) {
    const float to = has('k') ? LOW_U : in;
    if (q.roof == 'b' || q.roof == 's') barrel(-in, to, fine);
    if (q.roof == 'x') crossing(fine);
    if (q.roof == 'c') recesses(fine);
    if (q.roof == 'd') fins(fine);
    if (q.roof == 'h') rounded(open);
    if (q.roof == 'q') flat(-in, in, h.L, h.R, h.CROWN, sheet(q.top, .4f, false, .02f), 1.25f, 1.25f);
    for (float g : {1.f, -1.f}) walls(g, fine);
    if (has('k')) {  // the lower part at the far end, and the wall above its beginning
      squares(LOW_U, in, LOW_Y, fine);
      const Finish f = S(rgb(q.top) * .95f, M_PLAIN, .5f, .01f);
      for (int i = 0; i < 18; i++) {
        const float a = lerp(h.L, h.R, i / 18.f), b = lerp(h.L, h.R, (i + 1) / 18.f), A = h.top(clampf(a, h.L + .001f, h.R - .001f)), B = h.top(clampf(b, h.L + .001f, h.R - .001f));
        if (std::max(A, B) > LOW_Y) d.face({LOW_U, std::min(LOW_Y, A), a}, {LOW_U, std::min(LOW_Y, B), b}, {LOW_U, B, b}, {LOW_U, A, a}, {-1, 0, 0}, f);
        if (std::min(A, B) < LOW_Y + .43f) d.face({LOW_U, A, a}, {LOW_U, B, b}, {LOW_U, LOW_Y + .43f, b}, {LOW_U, LOW_Y + .43f, a}, {1, 0, 0}, f);  // and seen from below it, where the vault comes down lower
      }
      for (float g : {-1.f, 1.f}) {
        const float y0 = h.SP - .02f, y1 = LOW_Y + .43f, a = g * 6.5f, V = wall(g);  // where the vault would begin the wall goes on, and at the end too, in sheets as wide as below
        lay({LOW_U, y0, V}, {in, y0, V}, {in, y1, V}, {LOW_U, y1, V}, {0, 0, -g}, skin(q.high, q.cHigh), q.bay, y1 - y0, {(LOW_U + in) / q.bay, 0});
        lay({in + .01f, y0, a}, {in + .01f, y0, V}, {in + .01f, y1, V}, {in + .01f, y1, a}, {-1, 0, 0}, skin(q.high, q.cHigh), q.bay, y1 - y0);
      }
    }
    if (!fine) return;
    floors(), hoops();
    if (has('k'))
      for (float u = LOW_U + 4; u < in - 2; u += BAY)
        for (float g : {-1.f, 1.f}) d.m.st = S(0xd9d6cc, M_PLAIN, .4f), d.m.cyl({u, 0, g * 6.9f}, {u, LOW_Y, g * 6.9f}, .24f, .24f, 14, false), d.hard({u - .2f, 0, g * 6.9f - .2f}, {u + .2f, 4, g * 6.9f + .2f}, SF_BRICK);
    for (int e = 0; e < 2; e++)
      if (q.end[e] != '-') gallery(e ? 1.f : -1.f, q.end[e]);
    if (has('A')) arch();
    if (has('C')) columns();
    if (has('D')) drum();
    if (has('B')) bulkhead();
    if (has('R')) red();
    if (has('N')) names();
  }
};

float HallShape::hang(float u, float v, float half) const {
  const char roof = mod ? mod->roof : 0;
  if (roof == 'c') return CROWN + HallModern::DEEP;
  if (roof != 'x') return top(v);
  const float x = fmodf(u + half, HallModern::BAY) / HallModern::BAY * 2 - 1;  // -1 to 1 across the bay he is in
  return std::max(top(v), SP + RISE * sqrtf(std::max(0.f, 1 - x * x)));
}

// ---- what hangs over the platforms there and stands along their walls ----
void HallDress::modernLamps(float g) const {
  const float v = lampV(g);
  if (k.lamp == 'l') {  // tubes under a bar, on rods, with a basket for the cables above them
    const float y = std::min(3.35f, h.CROWN - 1.2f), a = row(v, y).x, b = row(v, y).y;
    w.bar(along(a, b), v, 0, UP + y + .05f, UP + y + .11f, .07f, S(k.iron, M_PLAIN, .4f));
    w.bar(along(a, b), v, 0, UP + y, UP + y + .05f, .05f, S(0xfff9ec, M_GLOW, .4f, .20f), true);
    laid(w.m, {1.7f, 1.7f}, [&] { w.sweep(along(a, b), {{v - .13f, UP + y + .34f, 0}, {v - .13f, UP + y + .24f, 0}, {v + .13f, UP + y + .24f, 0}, {v + .13f, UP + y + .34f, 0}}, {v, UP + y + .4f, 0}, true, S(0x8f9294, M_FENCE, .5f)); });
    const int n = (int)roundf(2 * half / 5);
    for (int i = 1; i < n; i++) {
      const float x = -half + i * 2 * half / n;
      if (x < a || x > b) continue;
      Dig d = here(x);
      for (float e : {-.11f, .11f}) rod(d, 0, v + e, y + .1f, h.hang(x, v + e, half), .012f, black);
    }
  } else if (k.lamp == 'e') {  // a slender bar of light beside every door
    const float z = g * (E + 1.15f), y = 3.05f;
    for (float x = -half + 5; x < half - 1; x += 5) {
      Dig d = here(x);
      d.block({-1.1f, y + .05f, z - .035f}, {1.1f, y + .09f, z + .035f}, S(k.iron, M_PLAIN, .4f));
      d.m.st = S(0xfff9ec, M_GLOW, .4f, .20f), d.m.box({0, y + .025f, z}, {1.08f, .025f, .025f}, 8);
      for (float e : {-.9f, .9f}) rod(d, e, z, y + .09f, h.hang(x + e, z, half), .010f, black);
    }
  }
}
// A bench as long as the row, of slats: v the foot of its back.
void HallDress::long_(Dig &d, float x, float v, float to) const {
  const float X = k.row * hallPitch(k) * .5f;
  d.m.st = S(k.shell, M_WOOD, .42f);
  auto lath = [&](float y0, float v0, float y1, float v1, float ny, float nv) {  // one board: its face and its front edge
    d.face({x - X, y0, v + to * v0}, {x + X, y0, v + to * v0}, {x + X, y1, v + to * v1}, {x - X, y1, v + to * v1}, {0, ny, to * nv}, d.m.st);
    d.face({x - X, y0 - ny * .035f, v + to * (v0 - nv * .035f)}, {x + X, y0 - ny * .035f, v + to * (v0 - nv * .035f)}, {x + X, y0, v + to * v0}, {x - X, y0, v + to * v0}, {0, ny ? 0.f : -1.f, ny ? to : 0.f}, d.m.st);
  };
  for (int i = 0; i < 4; i++) lath(.45f - i * .003f, .50f - i * .112f, .45f - i * .003f, .40f - i * .112f, 1, 0);
  for (int i = 0; i < 3; i++) lath(.55f + i * .115f, .075f - i * .022f, .65f + i * .115f, .055f - i * .022f, 0, 1);
  d.m.st = steel;
  for (int i = 0; i <= k.row; i++) {  // a frame of metal between every two places
    const float u = x - X + i * hallPitch(k);
    Kit::strut(d.m, {u, .43f, v}, {u, .43f, v + to * .50f}, .035f, .05f), Kit::strut(d.m, {u, .45f, v + to * .46f}, {u, .66f, v + to * .42f}, .03f, .035f), Kit::strut(d.m, {u, .66f, v + to * .44f}, {u, .66f, v + to * .05f}, .035f, .03f);
    if (i % 2 == 0) Kit::strut(d.m, {u, 0, v + to * .24f}, {u, .42f, v + to * .24f}, .06f, .10f);
  }
  d.hard({x - X, 0, v}, {x + X, .46f, v + to * .52f}, SF_METAL, true);
}
void HallDress::lean(Dig &d, float x, float g) const {  // three slats at the height of the hip, on feet of metal
  const float X = k.row * .30f, v = V(g, .7f);
  for (int i = 0; i < 3; i++) d.block({x - X, .70f + i * .055f, v - g * (.36f - i * .10f)}, {x + X, .735f + i * .055f, v - g * (.28f - i * .10f)}, S(k.shell, M_WOOD, .42f));
  d.m.st = steel;
  for (float e : {-X * .8f, 0.f, X * .8f}) Kit::strut(d.m, {x + e, 0, v - g * .22f}, {x + e, .74f, v - g * .22f}, .06f, .06f), Kit::strut(d.m, {x + e, .67f, v - g * .36f}, {x + e, .80f, v}, .035f, .04f);
  d.hard({x - X, 0, v - g * .37f}, {x + X, .85f, v}, SF_METAL, true);
}
void HallDress::modernThings(float g) {
  const int e = g < 0;
  const float out = .05f;
  const Finish frame = S(0xb4b8ba, M_METAL, .3f, 0, .8f);
  int ad = e * 20;
  for (auto &q : set.side[e]) {
    Dig d = here(q.u);
    const float v = V(g, 1);
    auto lit = [&](float x) {  // a sheet of 1.36 by 2.04 behind glass, lit from within
      slab(q.u, x, g, 1.36f, .46f, 2.50f, .10f, Posters::uprightAt(stn, ad++), .13f, frame);
      for (float s_ : {-1.f, 1.f}) d.block({x + s_ * .68f, .40f, v - g * .11f}, {x + s_ * .74f, 2.56f, v}, frame, g > 0 ? 32 : 16);
      for (float y : {.40f, 2.50f}) d.block({x - .74f, y, v - g * .11f}, {x + .74f, y + .06f, v}, frame, 1 | 2 | (g > 0 ? 32 : 16));
    };
    switch (q.what) {
      case 'n': case 'N':
        slab(q.u, 0, g, k.pw, k.low, k.low + k.ph, .09f, name, .24f, LookArt::rim(k));
        q.what == 'n' ? maps(q.u, 0, g, out) : seats(d, 0, g);
        break;
      case 'A': seats(d, 0, g); break;
      case 'T': lit(-.86f), lit(.86f); break;
      case 'U': {
        lit(-.55f);
        const float x = 1.05f, f = v - g * .24f;  // yellow, with a blue head: whoever needs help calls from here
        d.both({x - .19f, 0, f}, {x + .19f, 1.62f, v}, S(0xe9b91d, M_PLAIN, .35f), SF_METAL);
        d.block({x - .19f, 1.62f, f}, {x + .19f, 1.98f, v}, S(0x1637a0, M_PLAIN, .3f, .03f));
        d.sign({x, 1.80f, f - g * .004f}, .36f, .115f, {0, 0, -g}, LookArt::alarm, .12f);
        d.block({x - .12f, 1.12f, f - g * .006f}, {x + .12f, 1.44f, f}, S(0x2b2d30, M_METAL, .4f));
        d.m.st = S(0x3fd06a, M_GLOW, .4f, .15f), d.m.box({x, 1.22f, f - g * .010f}, {.03f, .03f, .006f});
        break;
      }
      case 'G': {
        d.block({-2.42f, .10f, v - g * .04f}, {2.42f, 3.55f, v}, S(0x8f9294, M_PLAIN, .35f), 4);
        const Hung p(w, g, q.u, -1.80f, 1.80f, .62f, 3.32f);
        p.picture(.09f, Posters::wideAt(stn, ad++), print(.14f)), p.edge(.09f, frame);
        for (float x : {-1.83f, 1.83f}) d.block({x - .03f, .56f, v - g * .10f}, {x + .03f, 3.38f, v}, frame);
        for (float y : {.56f, 3.32f}) d.block({-1.83f, y, v - g * .10f}, {1.83f, y + .06f, v}, frame);
        break;
      }
      case 'b': chest(d, 0, g, 1.80f, 2.30f, .55f, LookArt::box, white); break;
      case 'v': chest(d, 0, g, 1.30f, 2.0f, .70f, LookArt::vend, S(0x62b545, M_PLAIN, .3f), .09f); break;
      case 'i': chest(d, 0, g, .86f, 2.08f, .03f, LookArt::door, white); break;
    }
  }
}

// ---- what is printed for these halls: with nothing behind it, so that the ceiling, the floor and the green of the garden show through ----
void LookArt::modern(const std::function<void(vec4 &, int, int, const std::function<void(Paint &)> &)> &add) {
  add(disks, 1024, 32, [](Paint &p) {
    for (int i = 0; i < 16; i++) p.disc(0x3d1c1a, 32 + i * 64.f, 16, 13), p.disc(0x6d322c, 32 + i * 64.f, 16, 11.5f);
  });
  add(threes, 1024, 26, [](Paint &p) {
    for (int i = 0; i < 3; i++) p.fill(0x77756f, 0, 3 + i * 8.5f, 1024, 2.6f);
  });
  add(sparks, 1024, 24, [](Paint &p) {
    Rng r(14);
    for (int i = 0; i < 22; i++) {
      const float x = 14 + i * 46.f + r.r(-9, 9), y = r.r(6, 18);
      p.disc(0xffe9bc, x, y, 3.6f), p.disc(0xffffff, x, y, 2.4f);
    }
  });
  add(rings, 300, 300, [](Paint &p) {
    Rng r(2020);
    p.disc(0xe6dfcd, 150, 150, 9);
    for (int k = 1; k < 9; k++) {
      const float R = k * 16.5f;
      const int n = (int)(TAU * R / 13);
      for (int i = 0; i < n; i++) {
        const float a = TAU * (i + r.r(-.12f, .12f)) / n, x = 150 + R * cosf(a), y = 150 + R * sinf(a), l = 4.3f, t = 2.9f;
        p.poly(r.chance(.12f) ? 0xb9ae98 : 0xe6dfcd, {{x - sinf(a) * l + cosf(a) * t, y + cosf(a) * l + sinf(a) * t}, {x + sinf(a) * l + cosf(a) * t, y - cosf(a) * l + sinf(a) * t}, {x + sinf(a) * l - cosf(a) * t, y - cosf(a) * l - sinf(a) * t}, {x - sinf(a) * l - cosf(a) * t, y + cosf(a) * l - sinf(a) * t}});
      }
    }
  });
  static const unsigned green[] = {0x2f5a2a, 0x3f7434, 0x568c3e, 0x6fa04c, 0x274a26};
  auto blade = [](Paint &p, unsigned c, vec2 a, vec2 b, float w, float sag) {  // a leaf from a to its tip b, w wide, that hangs through by sag
    std::vector<vec2> q;
    const vec2 d = b - a, n = norm(vec2{-d.y, d.x});
    auto at = [&](float t) { return vec2{a.x + d.x * t, a.y + d.y * t - sag * 4 * t * (1 - t) * -1.f}; };
    for (int i = 0; i <= 8; i++) q.push_back(at(i / 8.f) + n * (w * sinf(PI * powf(i / 8.f, .8f)) * .5f));
    for (int i = 8; i >= 0; i--) q.push_back(at(i / 8.f) - n * (w * sinf(PI * powf(i / 8.f, .8f)) * .5f));
    p.poly(c, q);
  };
  add(leaves[0], 230, 290, [=](Paint &p) {  // a palm: a stem, and fronds with fringes
    Rng r(1);
    p.poly(0x6a5338, {{110, 0}, {122, 0}, {119, 160}, {113, 160}});
    for (int i = 0; i < 11; i++) {
      const float a = lerp(-.35f, PI + .35f, i / 10.f) + r.r(-.08f, .08f), L = r.r(88, 112);
      const vec2 o{116, 158}, e{116 + L * cosf(a), 158 + L * (sinf(a) * .98f - .10f)};
      const unsigned c = green[r.i(4)];
      for (int j = 1; j < 11; j++) {
        const float t = j / 10.5f;
        const vec2 m{lerp(o.x, e.x, t), lerp(o.y, e.y, t) + 26 * 4 * t * (1 - t) * .5f}, dir = norm(e - o), s_ = vec2{-dir.y, dir.x};
        const float l = 30 * sinf(PI * (.18f + .78f * t));
        for (float w : {-1.f, 1.f}) blade(p, green[(i + j) % 4], m, m + dir * (l * .75f) + s_ * (w * l * .8f) - vec2{0, l * .30f}, 6.5f, 0);
      }
      p.line(c, o.x, o.y, (o.x + e.x) * .5f, (o.y + e.y) * .5f + 13, 2.5f);
    }
  });
  add(leaves[1], 240, 250, [=](Paint &p) {  // broad leaves on long stalks
    Rng r(2);
    for (int i = 0; i < 13; i++) {
      const float a = lerp(.25f, PI - .25f, (i * 5 % 13) / 12.f), L = r.r(95, 175), x = 120 + r.r(-14, 14);
      const vec2 m{x + L * .55f * cosf(a), L * .62f * sinf(a)}, e{x + L * .95f * cosf(a), L * 1.35f * sinf(a) * .98f};
      const unsigned c = green[i % 5];
      p.line(0x3c5a2c, x, 0, m.x, m.y, 3.2f), blade(p, c, m, {clampf(e.x, 8, 232), std::min(e.y, 242.f)}, r.r(36, 54), 0), p.line(green[3], m.x, m.y, lerp(m.x, clampf(e.x, 8, 232), .85f), lerp(m.y, std::min(e.y, 242.f), .85f), 1.6f);
    }
  });
  add(leaves[2], 300, 176, [=](Paint &p) {  // ferns and grasses near the ground
    Rng r(3);
    for (int i = 0; i < 46; i++) {
      const float x = r.r(20, 280), a = PI * .5f + (150 - x) * .004f + r.r(-.75f, .75f), L = r.r(60, 150);
      blade(p, green[r.i(5)], {x, 0}, {clampf(x + L * cosf(a), 4, 296), std::min(L * sinf(a), 170.f)}, r.r(7, 15), r.r(-6, 14));
    }
  });
}
