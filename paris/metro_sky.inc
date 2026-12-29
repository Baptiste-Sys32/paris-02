// ============================================================================
//  THE METRO OF PARIS: IN THE OPEN
//     Viaducts and stations above the street as line 6 has them. What carries a
//     viaduct from where to where is written in SKY_WAY: iron girders whose upper
//     edge dips over every support, on fluted columns of cast iron or on piers
//     of stone; an arcade of stone; or the slender colonnade over the river. A
//     line without a row there keeps the plain trough on round columns.
//     Stations in the open are rows of HALL_LOOK with the vaults G and A.
// ============================================================================
struct SkyWay {
  const char *line;
  float s;  // from here on, in metres along the line
  char on;  // c pairs of fluted columns, s pairs of stone piers under an arch, m one and the other by turns, a an arcade of stone, b slender columns with arches of iron, on the bridge below
};
static const SkyWay SKY_WAY[] = {
    {"6", 2200, 'c'}, {"6", 2329, 'b'}, {"6", 2548, 's'}, {"6", 3200, 'm'}, {"6", 3640, 'c'}, {"6", 3960, 'm'}, {"6", 4480, 's'}, {"6", 7800, 's'}, {"6", 8360, 'c'},
    {"6", 9100, 'm'}, {"6", 9440, 'c'}, {"6", 9880, 'm'}, {"6", 10290, 's'}, {"6", 10377, 'a'}, {"6", 10539, 'a'},
};
static char skyOn(const char *line, float s) {
  char on = 0;
  for (auto &k : SKY_WAY)
    if (!strcmp(k.line, line) && s >= k.s) on = k.on;
  return on;
}
static constexpr float SKY_LOW = -1.62f;  // the lower edge of the girders under the rail heads
static Finish skyIron(float v = 1) { return S(rgb(0x7c867d) * v, M_METAL, .55f, 0, .3f); }
static Finish skyStone(float v = 1, float course = .42f) { return S(rgb(0xc6b999) * v, M_MONUMENT, .86f, .01f, course); }
static Finish skyBrick(unsigned c = 0xa8977c) { return S(c, M_BRICK, .85f); }

// The parts all of them are built from. p: a place at the foot, d: along the wall, n: across it; both level and one long.
struct SkyParts {
  MB &m;
  const bool fine;
  static vec3 up(vec3 p, float y) { return {p.x, p.y + y, p.z}; }
  // A wall with an opening under a round arch. half: of the wall, open: of the opening; y0 foot, ys where the arch begins, rise how high it is, y1 the upper edge; ends: bit 1 the end at -half is seen, 2 the other
  void arch(vec3 p, vec3 d, vec3 n, float half, float open, float y0, float ys, float rise, float y1, float th, const Finish &f, int ends = 3) {
    const int N = fine ? 8 : 4;
    const vec3 t = n * (th * .5f);
    auto X = [&](int i) { return -open * cosf(PI * i / N); };
    auto Y = [&](int i) { return ys + rise * sinf(PI * i / N); };
    auto P = [&](float x, float y) { return up(p + d * x, y); };
    for (float g : {-1.f, 1.f}) {
      const vec3 o = t * g, to = n * g;
      Dig::face(m, P(-half, y0) + o, P(-open, y0) + o, P(-open, y1) + o, P(-half, y1) + o, to, f), Dig::face(m, P(open, y0) + o, P(half, y0) + o, P(half, y1) + o, P(open, y1) + o, to, f);
      for (int i = 0; i < N; i++) Dig::face(m, P(X(i), Y(i)) + o, P(X(i + 1), Y(i + 1)) + o, P(X(i + 1), y1) + o, P(X(i), y1) + o, to, f);
      Dig::face(m, P(g * open, y0) - t, P(g * open, y0) + t, P(g * open, ys) + t, P(g * open, ys) - t, d * -g, f);
      if (ends & (g < 0 ? 1 : 2)) Dig::face(m, P(g * half, y0) - t, P(g * half, y0) + t, P(g * half, y1) + t, P(g * half, y1) - t, d * g, f);
    }
    for (int i = 0; i < N; i++) Dig::face(m, P(X(i), Y(i)) - t, P(X(i + 1), Y(i + 1)) - t, P(X(i + 1), Y(i + 1)) + t, P(X(i), Y(i)) + t, {0, -1, 0}, f);
  }
  // A box that stands: a along d, b across it.
  void block(vec3 p, vec3 d, vec3 n, float a, float b, float y0, float y1, const Finish &f, bool top = true, bool under = false) {
    const vec3 A = d * a, B = n * b;
    for (float g : {-1.f, 1.f}) Dig::face(m, up(p + A * g - B, y0), up(p + A * g + B, y0), up(p + A * g + B, y1), up(p + A * g - B, y1), d * g, f), Dig::face(m, up(p - A + B * g, y0), up(p + A + B * g, y0), up(p + A + B * g, y1), up(p - A + B * g, y1), n * g, f);
    if (top) Dig::face(m, up(p - A - B, y1), up(p + A - B, y1), up(p + A + B, y1), up(p - A + B, y1), {0, 1, 0}, f);
    if (under) Dig::face(m, up(p - A - B, y0), up(p + A - B, y0), up(p + A + B, y0), up(p - A + B, y0), {0, -1, 0}, f);
  }
  // A column of cast iron with flutes on a block of stone, and the layers of its capital.
  void column(vec3 p, vec3 d, vec3 n, float y0, float y1) {
    const Finish iron = S(0xaeb0a2, M_METAL, .6f, 0, .18f);
    block(p, d, n, .52f, .52f, y0 - .4f, y0 + .42f, skyStone(.92f, .4f));
    if (!fine) return block(p, d, n, .31f, .31f, y0 + .42f, y1, iron, false);
    m.st = iron;
    const float s0 = y0 + .72f, s1 = y1 - .74f;
    m.cyl(up(p, y0 + .42f), up(p, s0), .45f, .39f, 10, false);
    const int N = 16;
    for (int i = 0; i < N; i++) {
      auto R = [&](int j) { return (d * cosf(TAU * j / N) + n * sinf(TAU * j / N)) * (j & 1 ? .335f : .385f); };
      m.quad(up(p + R(i + 1), s0), up(p + R(i), s0), up(p + R(i) * .88f, s1), up(p + R(i + 1) * .88f, s1));
    }
    m.cyl(up(p, s1), up(p, s1 + .09f), .42f, .33f, 10, false), m.cyl(up(p, s1 + .09f), up(p, y1 - .20f), .33f, .60f, 10, false);
    block(p, d, n, .66f, .66f, y1 - .20f, y1, iron, false, true);
  }
  // The arch of iron between two columns, and the net of bars that fills the corners up to y1.
  void bow(vec3 a, vec3 b, float ys, float rise, float y1, const Finish &f) {
    const int N = fine ? 8 : 4;
    auto P = [&](int i) { return up(lerp(a, b, .5f - .5f * cosf(PI * i / N)), ys + rise * sinf(PI * i / N)); };
    auto T = [&](int i) { const vec3 q = lerp(a, b, .5f - .5f * cosf(PI * i / N)); return up(q, y1); };
    for (int i = 0; i < N; i++) {
      m.st = f;
      Kit::strut(m, P(i), P(i + 1), .09f, .13f);
      if (!fine) continue;
      const float u0 = len(flat(P(i) - P(0))) / .55f, u1 = len(flat(P(i + 1) - P(0))) / .55f, h0 = (T(i).y - P(i).y) / .55f, h1 = (T(i + 1).y - P(i + 1).y) / .55f;
      m.st = S(rgb(0x8b968c), M_LATTICE, .6f, 0, .16f);
      const vec3 no = norm(cross(b - a, vec3{0, 1, 0}));
      const uint32_t v = m.vert(P(i), no, {u0, -h0});
      m.vert(P(i + 1), no, {u1, -h1}), m.vert(T(i + 1), no, {u1, 0}), m.vert(T(i), no, {u0, 0});
      m.tri(v, v + 1, v + 2), m.tri(v, v + 2, v + 3);
    }
  }
};

// Where a stretch above the street stands on the ground: as shares of it. Never in a road, if there is any place for it near by; else that span is a long one.
std::vector<float> WayKit::posts(float a, float b, float step, float wide) const {
  const float L = q.s1 - q.s0;
  const int n = std::max(1, (int)roundf((b - a) * L / step));
  std::vector<float> o;
  auto stairs = [&](vec3 p) {  // does a way of the station pass there?
    for (int i = 0; i < (int)(sizeof ROOM_WAY / sizeof *ROOM_WAY); i++) {
      const RoomWayRow &w = ROOM_WAY[i];
      if (const auto &f = ROOM_PT[w.p0]; fabsf(f.x - p.x) + fabsf(f.z - p.z) > 220) continue;
      for (int j = w.p0; j + 1 < w.p1; j++) {
        const vec2 a = {ROOM_PT[j].x, ROOM_PT[j].z}, e = vec2{ROOM_PT[j + 1].x, ROOM_PT[j + 1].z} - a, c{p.x, p.z};
        if (len(c - a - e * sat(dot(c - a, e) / std::max(.01f, dot(e, e)))) < w.hw + .85f) return true;
      }
    }
    return false;
  };
  for (int i = 0; i < n; i++)
    for (float d : {0.f, 1.5f, -1.5f, 3.f, -3.f, 4.5f, -4.5f, 6.f, -6.f, 7.5f, -7.5f, 9.f, -9.f}) {
      const float u = a + (b - a) * (i + .5f) / n + d / L;
      if (u < a || u > b) continue;
      const WayCut e = cut(u);
      bool bad = false;
      for (float w : {-1.f, 1.f})
        for (float x : {-.7f, .7f})
          for (float z : {-1.2f, 1.2f}) {  // with room for the side of a car
            const vec3 p = at(e, w * wide + z, 0) + e.ahead() * (x * 1.7f);
            bad |= paris().zone(p.x, p.z) == Paris::ROAD || openingBy({p.x, p.z}, .3f) >= RoomGraph::NM;  // the walls of a ticket hall carry it there
          }
      for (float w : {-1.f, 1.f}) bad = bad || stairs(at(e, w * wide, 0));
      if (bad) continue;
      if (o.empty() || (u - o.back()) * L > step * .45f) o.push_back(u);
      break;
    }
  return o;
}

// What carries it at one place, up to `low` under the rail heads.
void WayKit::support(const WayCut &o, char on, float low, float wide) {
  SkyParts P{m, fine};
  const vec3 d = o.ahead(), n = o.r;
  if (on == 'c') {
    for (float w : {-1.f, 1.f}) {
      const vec3 p = at(o, w * wide, 0);
      const float foot = terrainY(p.x, p.z) - p.y;
      if (low - foot < 1.5f) continue;
      P.column(p, d, n, foot, low - .36f);
      if (fine) k.solid(SOL_CYL, p, {.5f, 0, .5f}, 0, p.y + foot - .5f, p.y + low, p.y + low, SF_METAL);
    }
    P.block(o.p, d, n, .24f, wide + 1.0f, low - .36f, low + .02f, skyIron(.86f), false, true);
    return;
  }
  const vec3 a = at(o, -wide, 0), b = at(o, wide, 0);
  const float foot = std::min(terrainY(a.x, a.z), terrainY(b.x, b.z)) - o.p.y, top = low - .30f;
  if (low - foot < 1.5f) return;
  const float open = wide - .85f, half = wide + .75f, ys = std::max(foot + .5f, top - .55f - open);
  P.arch(o.p, n, d, half, open, foot - .4f, ys, top - .55f - ys, top, 1.25f, skyStone());
  for (float w : {-1.f, 1.f}) P.block(at(o, w * wide, 0), d, n, .78f, .92f, foot - .4f, foot + .55f, skyStone(.9f, 0));
  P.block(o.p, d, n, .80f, half + .14f, top, low, skyStone(1.05f, 0), true, true);
  if (!fine) return;
  for (float w : {-1.f, 1.f}) k.solid(SOL_BOX, at(o, w * wide, 0), {.70f, 0, .82f}, atan2f(d.z, d.x), o.p.y + foot - .5f, o.p.y + top, o.p.y + top, SF_CONCRETE);
}

// The underside: little vaults of brick between ribs of iron. a, b: from where to where, hw + kg the half width.
void WayKit::soffit(const Cuts &rough, float hw, float kg, float y, unsigned brick, float bay) {
  const Finish lay = tiles(TI_BEVEL, brick, .6f);
  if (!fine) return sheet(rough, {-hw, y, -kg}, {hw, y, kg}, false, lay);
  for (size_t i = 0; i + 1 < rough.size(); i++) {
    const WayCut &A = rough[i], &B = rough[i + 1];
    const int n = std::max(1, (int)roundf((B.s - A.s) / bay));
    for (int j = 0; j < n; j++) {
      auto P = [&](float x, float w, float h) {
        const float t = (j + x) / n;
        return lerp(at(A, w * (hw + kg * A.g * .5f), y + h), at(B, w * (hw + kg * B.g * .5f), y + h), t);
      };
      const float x[4] = {.05f, .32f, .68f, .95f}, h[4] = {0, .16f, .16f, 0};
      for (int e = 0; e < 3; e++) Dig::face(m, P(x[e], -1, h[e]), P(x[e], 1, h[e]), P(x[e + 1], 1, h[e + 1]), P(x[e + 1], -1, h[e + 1]), {0, -1, 0}, lay);
      const Finish rib = S(0x3b423e, M_METAL, .6f, 0, .3f);
      const vec3 d = norm(B.p - A.p);
      Dig::face(m, P(-.05f, -1, -.22f), P(-.05f, 1, -.22f), P(.05f, 1, -.22f), P(.05f, -1, -.22f), {0, -1, 0}, rib);
      Dig::face(m, P(-.05f, -1, -.22f), P(-.05f, 1, -.22f), P(-.05f, 1, .02f), P(-.05f, -1, .02f), -d, rib), Dig::face(m, P(.05f, -1, -.22f), P(.05f, 1, -.22f), P(.05f, 1, .02f), P(.05f, -1, .02f), d, rib);
    }
  }
}

void WayKit::skyway(char on) {
  const Cuts c = whole(fine ? .02f : .2f), rough = whole(.08f, 6);
  const float hw = tube.side + .6f, L = q.s1 - q.s0;
  const Finish iron = skyIron(), dark = skyIron(.62f), bars = S(rgb(0x7c867d), M_LATTICE, .6f, 0, .20f), stone = skyStone();
  SkyParts P{m, fine};
  sheet(c, {-hw + .16f, RAIL_BED, -1}, {hw - .16f, RAIL_BED, 1}, true, tiles(TI_BORE, 0x6a6055, .95f));
  track(c, c, true);
  floor(rough, {-hw, -1}, {hw, 1}, RAIL_BED, .5f, SF_METAL);
  auto V = [&](const WayCut &e, float w, float in = 0) { return w * (hw - in + e.g * .5f); };
  auto ground = [&](const WayCut &e) {  // the land under it, from the rail heads
    float y = -1e9f;
    for (float w : {-1.f, 1.f})
      if (const vec3 p = at(e, V(e, w), 0); paris().zone(p.x, p.z) != Paris::WATER) y = std::max(y, terrainY(p.x, p.z) - e.p.y);
    return y;
  };
  auto low = [&](const WayCut &e) { return ground(e) > SKY_LOW - 1.5f; };  // so near the ground it is a bank between walls
  for (float w : {-1.f, 1.f}) {  // rails to hold on to, and what keeps everybody up there
    wall(rough, {w * (hw - .1f), w}, w, .2f, SKY_LOW, 1.45f, on == 'a' ? SF_CONCRETE : SF_METAL, true);
    if (!fine) continue;
    for (float h : {.62f, 1.05f}) bar(c, w * (hw - .22f), w, h, h + .045f, .022f, dark, true);
    m.st = dark;
    for (size_t i = 0; i + 1 < rough.size(); i++) {
      const int n = std::max(1, (int)roundf((rough[i + 1].s - rough[i].s) / 2.4f));
      for (int j = 0; j < n; j++) {
        const vec3 p = lerp(at(rough[i], V(rough[i], w, .22f), 0), at(rough[i + 1], V(rough[i + 1], w, .22f), 0), (j + .5f) / n);
        Kit::strut(m, SkyParts::up(p, RAIL_BED), SkyParts::up(p, 1.08f), .05f, .05f);
      }
    }
  }
  // the banks: walls of stone from the ground up, and where the street is higher than the track up to a parapet beside it
  std::vector<bool> bank(rough.size());
  for (size_t i = 0; i < rough.size(); i++) bank[i] = on != 'b' && low(rough[i]);
  for (size_t i = 0; i + 1 < rough.size(); i++) {
    if (!bank[i] && !bank[i + 1]) continue;
    const WayCut &A = rough[i], &B = rough[i + 1];
    for (float w : {-1.f, 1.f}) {
      const vec3 a = at(A, V(A, w, .02f), 0), b = at(B, V(B, w, .02f), 0), n = A.r * w, t = n * .42f;
      const float la = terrainY((a + t).x, (a + t).z) - a.y, lb = terrainY((b + t).x, (b + t).z) - b.y, ha = la > RAIL_BED - .3f ? la + .95f : .12f, hb = lb > RAIL_BED - .3f ? lb + .95f : .12f;
      auto U = [&](vec3 p, float y) { return SkyParts::up(p, y); };
      Dig::face(m, U(a + t, std::min(la, 0.f) - .7f), U(b + t, std::min(lb, 0.f) - .7f), U(b + t, hb), U(a + t, ha), n, stone);
      Dig::face(m, U(a, RAIL_BED - .2f), U(b, RAIL_BED - .2f), U(b, hb), U(a, ha), -n, stone);
      Dig::face(m, U(a - n * .04f, ha), U(b - n * .04f, hb), U(b + t + n * .06f, hb), U(a + t + n * .06f, ha), {0, 1, 0}, skyStone(1.08f, 0));
      Dig::face(m, U(a + t + n * .06f, ha), U(b + t + n * .06f, hb), U(b + t + n * .06f, hb - .16f), U(a + t + n * .06f, ha - .16f), n, skyStone(1.08f, 0));
      for (float g : {-1.f, 1.f})
        if (g < 0 ? !bank[i] || (!i && beyond(0) < 0) : !bank[i + 1]) {  // its front, where the arches begin
          const WayCut &e = g < 0 ? A : B;
          const vec3 o = g < 0 ? a + t : b + t;
          Dig::face(m, U(at(e, 0, 0), std::min(la, lb) - .7f), U(o, std::min(la, lb) - .7f), U(o, g < 0 ? ha : hb), U(at(e, 0, 0), RAIL_BED - .3f), e.ahead() * g, stone);
        }
      if (!fine) continue;
      const vec3 e = b - a;
      k.solid(SOL_BOX, (a + b) * .5f + t * .5f, {len(flat(e)) * .5f + .04f, 0, .21f}, atan2f(e.z, e.x), std::min(a.y + la, b.y + lb) - .9f, std::max(a.y + ha, b.y + hb), std::max(a.y + ha, b.y + hb), SF_CONCRETE);
    }
  }
  auto banked = [&](float u) {
    const WayCut e = cut(u);
    return on != 'b' && low(e);
  };
  if (on == 'a') return arcade(rough, bank, hw);
  // the girders: bars crossed between two flanges, the upper one falls towards every support
  std::vector<float> stand;
  if (on == 'b') stand = colonnade(rough, hw);
  else
    for (float u : posts(0, 1, 19))
      if (!banked(u)) stand.push_back(u);
  const float top = on == 'b' ? .55f : .78f, dip = on == 'b' ? .55f : -.12f, foot = on == 'b' ? -1.1f : SKY_LOW;
  auto crest = [&](float u) {
    float a = -1, b = -1;
    for (float x : stand)
      if (x <= u) a = x;
      else if (b < 0) b = x;
    const float s = 9.5f / L;
    if (a < 0) a = b < 0 ? 0 : b - 2 * s;
    if (b < 0) b = a + 2 * s;
    const float t = std::min(u - a, b - u) / std::max(1e-4f, b - a);
    return lerp(dip, top, smooth(0, .30f, t));
  };
  const int n = std::max(1, (int)roundf(L / (fine ? 1.6f : 6)));
  WayCut A = cut(0);
  float ya = crest(0);
  bool ba = banked(0);
  for (int i = 0; i < n; i++) {
    const float u = (i + 1.f) / n;
    const WayCut B = cut(u);
    const float yb = crest(u);
    const bool bb = banked(u);
    if (!ba || !bb)
      for (float w : {-1.f, 1.f}) {
        const vec3 a = at(A, V(A, w), 0), b = at(B, V(B, w), 0), r = A.r * (w * .15f);
        auto U = [&](vec3 p, float y) { return SkyParts::up(p, y); };
        const vec3 no = A.r * w;
        m.st = bars;
        const float cols = fine ? 1 : 4;
        const uint32_t v = m.vert(U(a, foot + .1f), no, {0, 0});
        m.vert(U(b, foot + .1f), no, {cols, 0}), m.vert(U(b, yb), no, {cols, 1}), m.vert(U(a, ya), no, {0, 1});
        m.tri(v, v + 1, v + 2), m.tri(v, v + 2, v + 3);
        Dig::face(m, U(a + r, ya - .10f), U(b + r, yb - .10f), U(b + r, yb + .02f), U(a + r, ya + .02f), no, iron);
        Dig::face(m, U(a + r, ya + .02f), U(b + r, yb + .02f), U(b - r, yb + .02f), U(a - r, ya + .02f), {0, 1, 0}, iron);
        Dig::face(m, U(a + r, foot), U(b + r, foot), U(b + r, foot + .14f), U(a + r, foot + .14f), no, iron);
        Dig::face(m, U(a + r, foot), U(b + r, foot), U(b - r * 2, foot), U(a - r * 2, foot), {0, -1, 0}, dark);
        if (!fine) continue;
        Dig::face(m, U(a - r, ya - .10f), U(b - r, yb - .10f), U(b - r, yb + .02f), U(a - r, ya + .02f), -no, iron);
        Dig::face(m, U(a + r, foot + .14f), U(b + r, foot + .14f), U(b, foot + .14f), U(a, foot + .14f), {0, 1, 0}, iron);
        if (i % 2 == 0) {  // an upright of iron at every other panel
          const vec3 f = A.ahead() * .05f, o = r * .8f;
          Dig::face(m, U(a + o - f, foot + .14f), U(a + o + f, foot + .14f), U(a + o + f, ya - .1f), U(a + o - f, ya - .1f), no, iron);
          Dig::face(m, U(a - o - f, RAIL_BED), U(a - o + f, RAIL_BED), U(a - o + f, ya - .1f), U(a - o - f, ya - .1f), -no, iron);
        }
      }
    A = B, ya = yb, ba = bb;
  }
  for (float w : {-1.f, 1.f}) sweep(c, {{w * (hw - .16f), foot + .1f, w}, {w * (hw - .16f), RAIL_BED + .12f, w}}, {w * 99, 0, w}, false, dark), sweep(c, {{w * (hw - .17f), RAIL_BED, w}, {w * (hw - .17f), RAIL_BED + .12f, w}}, {0, 0, 0}, false, dark);
  soffit(rough, hw, 1, foot + .42f, 0xb9ad98);
  if (on == 'b') return;
  for (size_t i = 0; i < stand.size(); i++) {
    const WayCut e = cut(stand[i]);
    support(e, on == 'm' ? ((int)((q.s0 + stand[i] * L) / 38) & 1 ? 'c' : 's') : on, SKY_LOW, 2.75f);
  }
}

// Arches of stone along either edge from pier to pier, with a vault between them.
void WayKit::arcade(const Cuts &rough, const std::vector<bool> &bank, float hw) {
  const float L = q.s1 - q.s0, WIDE = 6.6f;
  const Finish stone = skyStone(1.04f, .40f), trim = skyStone(1.14f, 0);
  SkyParts P{m, fine};
  const Cuts c = whole(fine ? .02f : .2f);
  for (float w : {-1.f, 1.f}) {  // the parapet
    sweep(c, {{w * hw, -1.0f, w}, {w * hw, .70f, w}}, {0, 0, 0}, true, stone), sweep(c, {{w * (hw - .30f), RAIL_BED, w}, {w * (hw - .30f), .70f, w}}, {0, 0, 0}, false, stone);
    sweep(c, {{w * (hw + .10f), .70f, w}, {w * (hw + .10f), .88f, w}, {w * (hw - .36f), .88f, w}, {w * (hw - .36f), .70f, w}}, {w * hw, .5f, w}, true, trim);
    sweep(c, {{w * hw, -1.12f, w}, {w * (hw + .16f), -1.0f, w}, {w * (hw + .16f), -.82f, w}, {w * hw, -.76f, w}}, {0, -.9f, 0}, true, trim);
  }
  const int n = std::max(1, (int)roundf(L / WIDE));
  auto foot = [&](const WayCut &e, float v) {  // what it stands on: the bridge below it, or the ground
    const vec3 p = at(e, v, 0);
    float y;
    return (paris().deck({p.x, p.z}, y, nullptr, 9) && y < p.y - 2.5f ? y + CURB : paris().zone(p.x, p.z) == Paris::WATER ? p.y - 7 : terrainY(p.x, p.z)) - p.y;
  };
  auto road = [&](const WayCut &e) {
    bool o = false;
    for (float w : {-1.f, 1.f})
      for (float x : {-.6f, .6f}) {
        const vec3 p = at(e, w * (hw + e.g * .5f - .3f), 0) + e.ahead() * x;
        float y;
        o |= paris().zone(p.x, p.z) == Paris::ROAD && !paris().deck({p.x, p.z}, y, nullptr, 9);
      }
    return o;
  };
  (void)bank;
  // the piers, moved out of the roads they would stand in
  std::vector<float> u{0};
  for (int i = 1; i < n; i++) {
    const float x = (float)i / n;
    if (!road(cut(x))) u.push_back(x);
  }
  u.push_back(1);
  for (size_t i = 0; i + 1 < u.size(); i++) {
    const WayCut A = cut(u[i]), B = cut(u[i + 1]), C = cut((u[i] + u[i + 1]) * .5f);
    const vec3 d = norm(flat(B.p - A.p)), n_ = C.r;
    const float half = len(flat(B.p - A.p)) * .5f, f = std::min(foot(C, hw), foot(C, -hw)), y1 = -1.0f;
    if (y1 - f < 1.7f) continue;  // there it is a bank
    const float open = half - .55f, crown = y1 - .45f, ys = std::max(f + .3f, crown - open);
    for (float w : {-1.f, 1.f}) {
      const vec3 p = at(C, w * (hw + C.g * .5f - .30f), 0);
      P.arch(p, d, n_, half, open, f - .5f, ys, crown - ys, y1, .60f, stone, 3);
      if (!fine) continue;
      for (float g : {-1.f, 1.f}) {
        const vec3 e = p + d * (g * (half - .275f));
        k.solid(SOL_BOX, e, {.28f, 0, .32f}, atan2f(d.z, d.x), p.y + f - .5f, p.y + y1, p.y + y1, SF_CONCRETE);
        P.block(e, d, n_, .30f, .40f, f - .4f, f + .5f, trim), P.block(e, d, n_, .30f, .38f, ys - .12f, ys + .06f, trim, true, true);
      }
    }
    const int N = fine ? 8 : 4;  // the vault from one row to the other
    for (int j = 0; j < N; j++) {
      auto Q = [&](int i_, float w) { return SkyParts::up(at(C, w * (hw + C.g * .5f - .6f), 0) + d * (-open * cosf(PI * i_ / N)), ys + (crown - ys) * sinf(PI * i_ / N)); };
      Dig::face(m, Q(j, -1), Q(j + 1, -1), Q(j + 1, 1), Q(j, 1), {0, -1, 0}, skyStone(.92f, .3f));
    }
  }
}

// The bridge of Bir-Hakeim: two rows of slender columns on the walk between the roadways, arches of iron from each to the next, and one great arch of stone on the island in the river.
std::vector<float> WayKit::colonnade(const Cuts &rough, float hw) {
  const float L = q.s1 - q.s0, V = 2.55f, low = -1.1f;
  const Finish iron = S(0x8b968c, M_METAL, .5f, 0, .3f), pale = S(0x98a398, M_METAL, .5f, 0, .25f);
  SkyParts P{m, fine};
  const int n = std::max(2, (int)roundf(L / 6.2f));
  auto foot = [&](const WayCut &e) {
    float y;
    if (paris().deck({e.p.x, e.p.z}, y, nullptr, 9) && y < e.p.y - 2.5f) return y + CURB - e.p.y;
    return paris().zone(e.p.x, e.p.z) == Paris::WATER ? -20.f : terrainY(e.p.x, e.p.z) - e.p.y;
  };
  float a0 = -1, a1 = -1;  // the island
  for (int i = 0; i <= 200; i++) {
    const float u = i / 200.f;
    const WayCut e = cut(u);
    float y;
    const bool dry = paris().zone(e.p.x, e.p.z) != Paris::WATER && paris().deck({e.p.x, e.p.z}, y, nullptr, 9);
    bool in = false;
    for (float x : {-26.f, 26.f}) {  // land on both sides of the bridge, water before and behind it
      const float o = u + x / L;
      in |= o < 0 || o > 1 || paris().zone(cut(o).p.x, cut(o).p.z) != Paris::WATER;
    }
    if (dry && !in) a1 = u, a0 < 0 ? (void)(a0 = u) : (void)0;
  }
  const float isle = a0 >= 0 ? (a0 + a1) * .5f : -1;
  auto stands = [&](int i) {
    const float u = (i + .5f) / n;
    if (isle >= 0 && fabsf(u - isle) * L < 3.6f) return false;
    const WayCut e = cut(u);
    for (float w : {-1.f, 1.f})
      if (const vec3 p = at(e, w * V, 0); paris().zone(p.x, p.z) == Paris::ROAD) {
        float y;
        if (!paris().deck({p.x, p.z}, y, nullptr, 0)) return false;  // not in the road along the bank
      }
    return true;
  };
  std::vector<float> all;
  for (int i = 0; i < n; i++) {
    if (!stands(i)) continue;
    all.push_back((i + .5f) / n);
    const WayCut e = cut((i + .5f) / n);
    const float f = foot(e), ys = low - 1.75f;
    const vec3 d = e.ahead();
    const bool on = i + 1 < n && stands(i + 1);
    const WayCut z = cut(std::min(1.f, (i + 1.5f) / n));
    for (float w : {-1.f, 1.f}) {
      const vec3 p = at(e, w * V, 0);
      if (fine) {
        P.block(p, d, e.r, .30f, .30f, f - .3f, f + .30f, skyStone(.95f, 0));
        m.st = iron;
        m.cyl(SkyParts::up(p, f + .30f), SkyParts::up(p, f + 1.05f), .23f, .19f, 8, false), m.cyl(SkyParts::up(p, f + 1.05f), SkyParts::up(p, f + 1.15f), .25f, .25f, 8);
        m.cyl(SkyParts::up(p, f + 1.15f), SkyParts::up(p, ys - .20f), .165f, .13f, 8, false), m.cyl(SkyParts::up(p, ys - .20f), SkyParts::up(p, ys), .15f, .27f, 8);
        P.block(p, d, e.r, .09f, .09f, ys, low, iron, false);
        k.solid(SOL_CYL, p, {.28f, 0, .28f}, 0, p.y + f - .3f, p.y + low, p.y + low, SF_METAL);
      } else P.block(p, d, e.r, .18f, .18f, f - .3f, low, iron, false);
      if (on) P.bow(p, at(z, w * V, 0), ys + .05f, low - .16f - ys, low, pale);
    }
    P.bow(at(e, -V, 0), at(e, V, 0), ys + .05f, low - .16f - ys, low, pale);
    for (float w : {-1.f, 1.f}) {  // brackets carry what reaches out over the columns
      m.st = pale;
      Kit::strut(m, SkyParts::up(at(e, w * V, 0), ys + .3f), SkyParts::up(at(e, w * (hw + e.g * .5f - .1f), 0), low - .05f), .09f, .14f);
    }
    P.block(e.p, d, e.r, .12f, hw + e.g * .5f, low - .02f, low + .30f, iron, false, true);
    if (fine && i % 2 == 0) m.st = S(0xffe9bc, M_GLOW, .4f, .20f), m.ball(SkyParts::up(e.p, low - .55f), {.15f, .21f, .15f}, 8, 5), m.st = iron, m.cyl(SkyParts::up(e.p, low - .36f), SkyParts::up(e.p, low - .10f), .05f, .04f, 5, false);
    if (fine && i % 4 == 0) k.lights.push_back({SkyParts::up(e.p, low - .9f), vec3{1, .86f, .60f} * .9f, 10, {0, 0, 0}, 0});
  }
  for (float w : {-1.f, 1.f}) bar(whole(fine ? .02f : .2f), w * V, 0, low - .02f, low + .24f, .12f, iron, true);
  if (isle >= 0) {
    const WayCut e = cut(isle);
    const vec3 d = e.ahead();
    const float f = foot(e), top = low - .05f, open = 1.75f, half = hw + e.g * .5f - .45f, ys = f + 2.2f;
    P.arch(e.p, e.r, d, half, open, f - .4f, ys, open, top - .5f, 3.6f, skyStone(1.06f, .48f));
    P.block(e.p, d, e.r, 2.05f, half + .6f, top - .5f, top, skyStone(1.14f, 0), true, true);
    for (float w : {-1.f, 1.f}) {
      const vec3 p = at(e, w * (open + half) * .5f, 0);
      P.block(p, d, e.r, 2.0f, (half - open) * .5f + .12f, f - .4f, f + .55f, skyStone(1.0f, 0));
      if (fine) k.solid(SOL_BOX, p, {1.85f, 0, (half - open) * .5f}, atan2f(d.z, d.x), p.y + f - .5f, p.y + top, p.y + top, SF_CONCRETE);
      for (float g : {-1.f, 1.f}) {  // a shield with a wreath on either face
        const vec3 c = SkyParts::up(p + d * (g * 1.82f), ys + 1.0f);
        m.st = skyStone(1.12f, 0);
        m.cyl(c, c + d * (g * .14f), .62f, .54f, 14), m.cyl(c + d * (g * .14f), c + d * (g * .24f), .34f, .28f, 10);
      }
    }
    all.push_back(isle);
    std::sort(all.begin(), all.end());
  }
  return all;
}

// What such a hall stands on, see HallArch: walls of dressed stone with a basket arch over the street, pillars where it begins and at the corner of the hall. top: their upper edge, where the brick of the hall begins; bed: the underside of the hall.
void WayKit::archway(const HallArch &h, float half, float top, float bed) {
  SkyParts P{m, fine};
  const float V = h.V, CROWN = bed - .10f, YS = CROWN - 1.45f, PW = 1.0f, OUT = .20f;  // where the arch begins and how high it comes; a pillar: how wide, how far before the wall
  const Finish stone = skyStone(), trim = skyStone(1.08f, 0), ring = skyStone(1.12f, .30f), vault = skyStone(.92f, .3f);
  const WayCut mid = cut(.5f);
  const vec3 d = mid.ahead(), n = mid.r;
  auto at3 = [&](float u, float v, float y) { return mid.p + d * u + n * v + vec3{0, y, 0}; };
  auto land = [&](float u, float v) { const vec3 p = at3(u, v, 0); return terrainY(p.x, p.z) - mid.p.y; };
  auto hard = [&](vec3 a, vec3 b, float th, float y0, float y1) {  // from a to b
    const vec3 e = b - a;
    if (fine) k.solid(SOL_BOX, (a + b) * .5f, {len(flat(e)) * .5f + .02f, 0, th}, atan2f(e.z, e.x), mid.p.y + y0, mid.p.y + y1, mid.p.y + y1, SF_CONCRETE);
  };
  const int N = fine ? 20 : 8;
  auto curve = [&](int i) {  // across the opening -1 .. 1, and how high there 0 .. 1: flatter in the middle than an ellipse, so that a bus passes near the kerb
    const float x = -cosf(PI * i / N);
    return vec2{x, powf(std::max(0.f, 1 - powf(fabsf(x), 2.4f)), 1 / 2.4f)};
  };
  for (int e = 0; e < 2; e++) {
    const float w = e ? 1.f : -1.f, v = w * V, a = h.a[e], b = h.b[e], c = (a + b) * .5f, r = (b - a) * .5f;
    auto face = [&](float u0, float u1, float top) {  // the plain wall, its foot follows the land
      const int k_ = std::max(1, (int)ceilf((u1 - u0) / 2));
      float low = 0;
      for (int i = 0; i < k_; i++) {
        const float x0 = lerp(u0, u1, (float)i / k_), x1 = lerp(u0, u1, (i + 1.f) / k_), y0 = std::min(land(x0, v), top) - .5f, y1 = std::min(land(x1, v), top) - .5f;
        Dig::face(m, at3(x0, v, y0), at3(x1, v, y1), at3(x1, v, top), at3(x0, v, top), n * w, stone);
        low = std::min({low, y0, y1});
        hard(at3(x0, v - w * .15f, 0), at3(x1, v - w * .15f, 0), .15f, std::min(y0, y1), top);
      }
    };
    face(h.from, a, top), face(b, half, top), face(half, h.to, bed - .30f);
    P.block(at3((h.from + half) * .5f, v, 0), d, n, (half - h.from) * .5f, .12f, top - .03f, top + .16f, trim, true, true);
    for (int i = 0; i < N; i++) {  // over the arch
      const vec2 p = curve(i), q = curve(i + 1);
      const float yp = lerp(YS, CROWN, p.y), yq = lerp(YS, CROWN, q.y);
      Dig::face(m, at3(c + r * p.x, v, yp), at3(c + r * q.x, v, yq), at3(c + r * q.x, v, top), at3(c + r * p.x, v, top), n * w, stone);
      if (!fine) continue;
      auto rim = [&](int j) {  // the outer edge of the ring of stones
        const vec2 s = curve(std::max(0, j - 1)), t = curve(std::min(N, j + 1)), o = curve(j), g = norm(vec2{(t.x - s.x) * r, (t.y - s.y) * (CROWN - YS)});
        return vec2{c + r * o.x - g.y * .36f, std::min(top, lerp(YS, CROWN, o.y) + g.x * .36f)};
      };
      const vec2 A = rim(i), B = rim(i + 1);
      const float z = v + w * .07f;
      Dig::face(m, at3(c + r * p.x, z, yp), at3(c + r * q.x, z, yq), at3(B.x, z, B.y), at3(A.x, z, A.y), n * w, ring);
      Dig::face(m, at3(A.x, z, A.y), at3(B.x, z, B.y), at3(B.x, v, B.y), at3(A.x, v, A.y), {0, 1, 0}, ring);
      Dig::face(m, at3(c + r * p.x, z, yp), at3(c + r * q.x, z, yq), at3(c + r * q.x, v, yq), at3(c + r * p.x, v, yp), {0, -1, 0}, ring);
    }
    {  // its end, up to the wall of the ticket hall, which stands a little further in
      const float foot = land(h.to, v) - .5f;
      Dig::face(m, at3(h.to, v - w * .66f, foot), at3(h.to, v, foot), at3(h.to, v, bed - .30f), at3(h.to, v - w * .66f, bed - .30f), d, stone);
      hard(at3(h.to - .15f, v - w * .66f, 0), at3(h.to - .15f, v, 0), .15f, foot, bed - .30f);
    }
    auto pillar = [&](float u, float hw, float y1) {  // before the wall, with a plinth, and a moulding where the arch begins
      const float foot = std::min({land(u - hw, v + w * OUT), land(u + hw, v + w * OUT), y1}), z = v + w * (OUT * .5f - .06f), t = OUT * .5f + .06f;
      P.block(at3(u, z, 0), d, n, hw, t, foot - .5f, y1, skyStone(1.04f, .46f));
      P.block(at3(u, z, 0), d, n, hw + .07f, t + .07f, foot - .5f, foot + .60f, trim);
      P.block(at3(u, z, 0), d, n, hw + .07f, t + .07f, YS - .14f, YS + .10f, trim, true, true);
      hard(at3(u - hw, z, 0), at3(u + hw, z, 0), t, foot - .5f, y1);
    };
    pillar(a - PW * .5f, PW * .5f, top), pillar(b + PW * .5f, PW * .5f, top);
    {  // the corner of the hall: its pier of stone goes on down to the ground, clear of the stairs behind it
      const float u = half + .30f, z0 = V - .28f, z1 = 7.70f, foot = land(u, w * z1);
      const vec3 p = at3(u, w * (z0 + z1) * .5f, 0);
      P.block(p, d, n, .52f, (z1 - z0) * .5f, foot - .5f, bed - .35f, skyStone(1.04f, .46f), false);
      P.block(p, d, n, .60f, (z1 - z0) * .5f + .08f, foot - .5f, foot + .60f, trim);
      hard(at3(u - .52f, w * (z0 + z1) * .5f, 0), at3(u + .52f, w * (z0 + z1) * .5f, 0), (z1 - z0) * .5f, foot - .5f, bed);
    }
  }
  // the two walls along the street, and the vault between the faces
  for (int e = 0; e < 2; e++) {
    const float u0 = e ? h.b[0] : h.a[0], u1 = e ? h.b[1] : h.a[1], y0 = std::min(land(u0, -V), land(u1, V)) - .5f;
    const vec3 p = at3(u0, -V, 0), q = at3(u1, V, 0), along = norm(q - p), to = norm(cross(along, vec3{0, 1, 0})), in = to * (dot(to, d) * (e ? -1.f : 1.f) > 0 ? 1.f : -1.f);
    Dig::face(m, SkyParts::up(p, y0), SkyParts::up(q, y0), SkyParts::up(q, YS), SkyParts::up(p, YS), in, stone);
    if (fine) Dig::face(m, SkyParts::up(p + in * .06f, YS - .14f), SkyParts::up(q + in * .06f, YS - .14f), SkyParts::up(q + in * .06f, YS + .06f), SkyParts::up(p + in * .06f, YS + .06f), in, trim), Dig::face(m, SkyParts::up(p, YS - .14f), SkyParts::up(q, YS - .14f), SkyParts::up(q + in * .06f, YS - .14f), SkyParts::up(p + in * .06f, YS - .14f), {0, -1, 0}, trim);
    hard(p - in * .2f, q - in * .2f, .2f, y0, YS);  // no higher: the stairs cross over it
    if (!fine) continue;
    for (float t : {.27f, .73f}) {  // a lamp on the wall
      const vec3 l = SkyParts::up(lerp(p, q, t) + in * .16f, YS - .55f);
      m.st = S(0x23262a, M_METAL, .5f, 0, .3f), m.cyl(l - in * .16f, l, .05f, .05f, 6), m.cyl(SkyParts::up(l, .17f), SkyParts::up(l, .24f), .17f, .08f, 8);
      m.st = S(0xffe9bc, M_GLOW, .4f, .20f), m.ball(l, {.13f, .17f, .13f}, 8, 5);
      k.lights.push_back({l + in * .25f, vec3{1, .86f, .60f} * 1.1f, 9, {0, 0, 0}, 0});
    }
  }
  for (int i = 0; i < N; i++) {
    const vec2 p = curve(i), q = curve(i + 1);
    auto Q = [&](int e, vec2 o) { return at3((h.a[e] + h.b[e]) * .5f + (h.b[e] - h.a[e]) * .5f * o.x, e ? V : -V, lerp(YS, CROWN, o.y)); };
    Dig::face(m, Q(0, p), Q(0, q), Q(1, q), Q(1, p), {0, -1, 0}, vault);
  }
  // behind the hall the walls go on to the ticket hall: a slab of stone closes them
  Dig::face(m, at3(half, -V, bed - .30f), at3(h.to, -V, bed - .30f), at3(h.to, V, bed - .30f), at3(half, V, bed - .30f), {0, 1, 0}, trim);
}

// ---- stations in the open ----
// Two platforms between walls that are tiled inside and of brick outside. G: a roof from wall to wall on light trusses, boards over the platforms and glass over the tracks, with
// glazed gables; A: a folded roof of metal over either platform, on one row of posts. HallLook::beam is the colour of the iron, HallLook::arch that of the boards.
void WayKit::skyHall(const HallLook &look, const HallShape &h, int stn) {
  const MetroStation &s = gMetro.stn[stn];
  const auto &doors = hallDoors(stn);
  const bool glass = look.vault == 'G';
  const float half = s.half, E = s.edge(), UP = RAIL_UP, R = h.R, OUT = R + .34f, WALL = glass ? 3.62f : 3.46f, EAVE = HallShape::roofAt(look.vault, R), KINK = HallShape::kink(look.vault), BED = RAIL_BED - .95f;
  auto part = [&](float u) { return (u / half + 1) * .5f; };
  auto along = [&](float a, float b, float tol = .02f, float most = 1e9f) { return span(part(a), part(b), tol, most); };
  auto here = [&](float u) {
    const WayCut c = cut(part(u));
    return Dig(k, c.p + vec3{0, UP, 0}, atan2f(-c.r.x, c.r.z));
  };
  const Finish iron = S(look.beam, M_METAL, .5f, 0, .3f), net = S(look.beam, M_LATTICE, .6f, 0, .20f), brick = skyBrick(0xcdb98d), red = S(0x7d3b2c, M_BRICK, .85f), boards = S(look.arch, M_PLAIN, .6f), zinc = S(0x8d9698, M_CORRUGATE, .5f), pane = S(0xc2d2cc, M_PANE, .1f, 0, .05f), kerb = skyStone(1.06f, 0);
  const HallSkin tile = hallSkin(look.tile, look.wall, look.worn);
  const Cuts all = along(-half, half), rough = along(-half, half, .06f, 7.5f);
  SkyParts P{m, fine};
  const HallArch *stands = nullptr;  // on walls of stone instead of a girder
  for (auto &a : hallArches())
    if (a.stn == stn) stands = &a;
  auto T = [&](float v) { return UP + h.top(v); };
  auto panes = [&](const std::function<void()> &fn) {  // what is of glass
    if (!fine) return;
    MB g(&k.glass);
    std::swap(m.out, g.out);
    fn();
    std::swap(m.out, g.out);
  };
  for (float w : {1.f, -1.f}) {
    const float V = w * R;
    std::vector<const HallDoor *> dd;
    std::vector<float> u{-half, half};
    for (auto &d : doors)
      if (d.kind == (w > 0 ? HallDoor::RIGHT : HallDoor::LEFT)) dd.push_back(&d), u.push_back(d.u0), u.push_back(d.u1);
    std::sort(u.begin(), u.end());
    HallWall &f = face[w < 0];
    f = {}, f.g = w, f.corner = {{V, 0}, {V, WALL}}, f.reach = V;
    for (size_t i = 0; i + 1 < u.size(); i++) {
      if (u[i + 1] - u[i] < .03f) continue;
      const HallDoor *d = nullptr;
      for (auto *e : dd)
        if ((u[i] + u[i + 1]) * .5f > e->u0 && (u[i] + u[i + 1]) * .5f < e->u1) d = e;
      const Cuts c = along(u[i], u[i + 1]), r = along(u[i], u[i + 1], .06f, 12);
      f.add(c, u[i], u[i + 1]);
      const float y0 = UP + (d ? HallDoor::H : 0);
      laid(m, tile.k, [&] { sweep(c, {{V, y0, 0}, {V, UP + WALL, 0}}, {0, UP, 0}, false, tile.f); });
      wall(r, {V, 0}, w, .34f, d ? y0 : RAIL_BED - .5f, UP + EAVE, SF_BRICK);
      if (!d) {
        if (look.skirt) sweep(c, {{V - w * .012f, UP, 0}, {V - w * .012f, UP + .15f, 0}}, {0, UP, 0}, false, S(look.skirt, M_PLAIN, .2f));
      } else {  // the way through the wall
        const float O = w * std::max(OUT, fabsf(d->v0));
        sheet(c, {V - w * .05f, UP - .004f, 0}, {O + w * .04f, UP - .004f, 0}, true, tiles(TI_BITUME, 0x39383b, .32f)), sheet(c, {V, y0, 0}, {O, y0, 0}, false, tile.f);
        w > 0 ? floor(r, {V, 0}, {O, 0}, UP, .35f, SF_CONCRETE) : floor(r, {O, 0}, {V, 0}, UP, .35f, SF_CONCRETE);
        for (float e : {-1.f, 1.f}) {
          const WayCut x = cut(part(e > 0 ? d->u1 : d->u0));
          Dig::face(m, at(x, V, UP), at(x, O, UP), at(x, O, y0), at(x, V, y0), x.ahead() * -e, tile.f);
        }
      }
      if (s.air == 6) sweep(c, {{w * OUT, d ? y0 : RAIL_BED + .1f, 0}, {w * OUT, UP + WALL + .1f, 0}}, {w * 99, 0, 0}, false, brick);
    }
    // the edge of the roof on the wall
    sweep(all, {{V, UP + WALL, 0}, {V - w * .06f, UP + WALL + .04f, 0}, {V - w * .06f, UP + EAVE, 0}}, {0, 0, 0}, false, iron);
    sweep(all, {{w * OUT, UP + WALL + .06f, 0}, {w * (OUT + .14f), UP + WALL + .16f, 0}, {w * (OUT + .14f), UP + EAVE - .04f, 0}, {V, UP + EAVE + .02f, 0}}, {0, UP + 2, 0}, true, kerb);
    if (s.air == 6) {  // brick over a riveted edge of iron: a border of dark red diamonds, and pillars that part it
      if (!stands) sweep(all, {{w * (OUT + .05f), BED - .35f, 0}, {w * (OUT + .05f), RAIL_BED + .1f, 0}, {w * OUT, RAIL_BED + .1f, 0}}, {0, 0, 0}, true, skyIron());
      if (!stands) sweep(all, {{w * (OUT + .13f), BED - .35f, 0}, {w * (OUT + .13f), BED - .23f, 0}, {w * (OUT + .04f), BED - .23f, 0}}, {0, 9, 0}, true, skyIron(.85f)), sweep(all, {{w * (OUT + .11f), RAIL_BED + .06f, 0}, {w * (OUT + .11f), RAIL_BED + .2f, 0}, {w * OUT, RAIL_BED + .2f, 0}}, {0, -9, 0}, true, skyIron(.85f));
      if (fine) {
        const int n = (int)roundf(2 * half / 1.7f);
        for (int i = 0; i < n; i++) {
          const float x = -half + (i + .5f) * 2 * half / n;
          bool hole = false;
          for (auto *d : dd) hole |= x > d->u0 - .7f && x < d->u1 + .7f;
          Dig d = here(x);
          const float v = w * (OUT + .012f);
          for (int e = 0; e < 2; e++)
            if (const float a = e ? .24f : .50f, y = 2.72f; !hole) d.face({-a, y, v + w * e * .008f}, {0, y - a * .86f, v + w * e * .008f}, {a, y, v + w * e * .008f}, {0, y + a * .86f, v + w * e * .008f}, {0, 0, w}, e ? brick : red);
        }
        for (float y : {2.18f, 3.26f}) sweep(all, {{w * (OUT + .015f), UP + y, 0}, {w * (OUT + .015f), UP + y + .09f, 0}}, {w * 99, 0, 0}, false, red);
        for (int i = 0; i <= 10; i++) {
          const float x = -half + 2 * half * i / 10;
          bool hole = false;
          for (auto *d : dd) hole |= x > d->u0 - .4f && x < d->u1 + .4f;
          if (hole || i == 0 || i == 10) continue;
          Dig d = here(x);
          d.block({-.24f, RAIL_BED - UP + .2f, std::min(w * OUT, w * (OUT + .10f))}, {.24f, WALL + .08f, std::max(w * OUT, w * (OUT + .10f))}, kerb, 4 | 8);
        }
      }
    }
    // sunk into the ground: walls of stone up to the street, a parapet on them. On a viaduct that comes out of a slope only where that is as high as the roof
      for (size_t i = 0; i + 1 < rough.size(); i++) {
        const vec3 a = at(rough[i], w * OUT, 0), b = at(rough[i + 1], w * OUT, 0), n = rough[i].r * w, in = n * -.36f;
        const float la = terrainY(a.x, a.z) - a.y, lb = terrainY(b.x, b.z) - b.y;
        auto U = [&](vec3 p, float y) { return SkyParts::up(p, y); };
        if (s.air != 6) Dig::face(m, U(a, std::min(la, 0.f) - .6f), U(b, std::min(lb, 0.f) - .6f), U(b, UP + WALL + .1f), U(a, UP + WALL + .1f), n, skyStone(.96f));
        if (std::max(la, lb) < UP + EAVE - .9f) continue;
        const float ha = std::max(la + .95f, UP + EAVE), hb = std::max(lb + .95f, UP + EAVE);
        Dig::face(m, U(a + in, UP + WALL), U(b + in, UP + WALL), U(b + in, hb), U(a + in, ha), -n, skyStone(.96f)), Dig::face(m, U(a, UP + WALL), U(b, UP + WALL), U(b, hb), U(a, ha), n, skyStone(.96f));
        Dig::face(m, U(a + in, ha), U(b + in, hb), U(b + n * .05f, hb), U(a + n * .05f, ha), {0, 1, 0}, kerb);
        if (fine) k.solid(SOL_BOX, (a + b + in) * .5f, {len(flat(b - a)) * .5f + .03f, 0, .18f}, atan2f((b - a).z, (b - a).x), std::min(a.y, b.y) + UP + EAVE - .3f, std::max(a.y + ha, b.y + hb), std::max(a.y + ha, b.y + hb), SF_CONCRETE);
      }
    // the roof on that side
    const float in = glass ? KINK : E + .28f;
    std::vector<vec3> o{{w * (R + .42f), T(R) + .03f, 0}, {w * KINK, T(KINK) + .03f, 0}}, b{{V, T(R), 0}, {w * KINK, T(KINK), 0}};
    if (!glass) o.push_back({w * in, T(in) + .03f, 0}), b.push_back({w * in, T(in), 0});
    sweep(all, o, {0, 99, 0}, false, zinc), sweep(all, b, {0, -99, 0}, false, boards);
    bool near = s.air == 9;  // can one step on it from the street?
    for (auto &c : rough) near |= terrainY(at(c, w * OUT, 0).x, at(c, w * OUT, 0).z) > c.p.y + UP + 1.5f;
    if (near) {
      for (size_t i = 0; i + 1 < o.size(); i++) roofed(rough, o[i].x, o[i].y, o[i + 1].x, o[i + 1].y);
      if (glass) roofed(rough, w * KINK, T(KINK) + .02f, 0, T(0) + .02f);
    }
    if (glass) {
      if (fine) panes([&] { for (float e : {-1.f, 1.f}) sweep(all, {{w * KINK, T(KINK) + .02f, 0}, {0, T(0) + .02f, 0}}, {w * KINK * .5f, T(0) + e * 99, 0}, false, pane); });
      else sweep(all, {{w * KINK, T(KINK), 0}, {0, T(0), 0}}, {0, 99, 0}, false, S(0x8b9c9a, M_PLAIN, .2f));
      laid(m, {2.f, 2.f}, [&] { sweep(all, {{w * KINK, T(KINK) - .52f, 0}, {w * KINK, T(KINK), 0}}, {0, 0, 0}, false, net); });  // a truss along the seam between boards and glass
      bar(all, w * KINK, 0, T(KINK) - .58f, T(KINK) - .50f, .05f, iron, true);
    } else {
      bar(all, w * in, 0, T(in) - .20f, T(in) + .05f, .04f, iron, true), bar(all, w * KINK, 0, T(KINK) - .06f, T(KINK) + .10f, .10f, iron, true);
      laid(m, {2.4f, 2.4f}, [&] { sweep(all, {{w * KINK, T(KINK) - .46f, 0}, {w * KINK, T(KINK) - .04f, 0}}, {0, 0, 0}, false, net); });
      bar(all, w * KINK, 0, T(KINK) - .52f, T(KINK) - .44f, .045f, iron, true);
    }
    if (!fine) continue;
    const int n = (int)roundf(2 * half / 7.5f);
    for (int i = 0; i < n; i++) {
      const float x = -half + (i + .5f) * 2 * half / n;
      Dig d = here(x);
      auto Y = [&](float v) { return h.top(v); };
      if (glass) {  // half a truss: the rafter, a chord that bends down to a knee on the wall, crossed bars between them
        const vec2 lo[] = {{R - .04f, 3.0f}, {R - .75f, 3.68f}, {KINK, Y(KINK) - .56f}, {0, Y(0) - .52f}};
        d.m.st = iron;
        Kit::strut(d.m, {0, Y(R) - .05f, V}, {0, Y(KINK) - .05f, w * KINK}, .09f, .10f), Kit::strut(d.m, {0, Y(KINK) - .05f, w * KINK}, {0, Y(0) - .05f, 0}, .09f, .10f);
        for (int j = 0; j < 3; j++) Kit::strut(d.m, {0, lo[j].y, w * lo[j].x}, {0, lo[j + 1].y, w * lo[j + 1].x}, .08f, .09f);
        d.m.st = net;
        for (int j = 1; j < 3; j++) {
          const float a = lo[j].x, b_ = lo[j + 1].x, l = std::max(1.f, roundf((a - b_) / .55f));
          d.m.quadUV({0, lo[j].y, w * a}, {0, lo[j + 1].y, w * b_}, {0, Y(b_) - .05f, w * b_}, {0, Y(a) - .05f, w * a}, {0, 0, l, 1});
        }
        if (strchr(look.has, 'u') && i % 2) {  // a floodlight at the foot of the truss that shines up along it. Lamps of stations in the open burn after dark only
          const float v = w * (R - .42f), y = 3.02f, x_ = i % 4 == 1 ? .55f : -.55f;  // beside it, now on this side and now on that, so that its bars catch the light
          d.block({x_ - .09f, y - .10f, v - .07f}, {x_ + .09f, y + .04f, v + .07f}, S(0x23262a, M_METAL, .5f, 0, .3f));
          Kit::strut(d.m, {x_, y - .04f, v}, {0, y - .04f, v}, .03f, .03f);
          k.lights.push_back({xform(d.m.X, vec3{x_, y + .10f, v}), vec3{.10f, .13f, 1} * 13.f, 6.4f, xdir(d.m.X, norm(vec3{-x_ * .5f, .50f, -w * .86f})), .50f});
        }
      } else {  // a post in the fold of the roof, arms to both sides
        bool hole = false;
        for (auto &q_ : doors) hole |= (q_.kind == HallDoor::DOWN || q_.kind == HallDoor::UP) && w * KINK > q_.v0 - .3f && w * KINK < q_.v1 + .3f && std::max(q_.u0, q_.u1) > x - .3f && std::min(q_.u0, q_.u1) < x + .3f;
        d.m.st = iron;
        for (float v : {R, in}) Kit::strut(d.m, {0, Y(KINK) - .10f, w * KINK}, {0, Y(v) - .06f, w * v}, .08f, .11f);
        if (hole) continue;
        if (strchr(look.has, 'k')) {  // a round shaft on a black foot, a moulded ring, and from there two bent arms to the roof
          const float v = w * KINK;
          for (float g : {-1.f, 1.f}) Kit::strut(d.m, {0, 2.34f, v}, {0, 2.86f, v + g * .34f}, .09f, .10f), Kit::strut(d.m, {0, 2.86f, v + g * .34f}, {0, Y(KINK + g * w * 1.25f) - .08f, v + g * 1.25f}, .08f, .10f);
          d.m.cyl({0, .36f, v}, {0, 2.30f, v}, .085f, .075f, 8, false), d.m.cyl({0, 2.24f, v}, {0, 2.40f, v}, .09f, .15f, 8), d.m.cyl({0, .36f, v}, {0, .44f, v}, .12f, .10f, 8);
          d.m.st = S(0x161719, M_PLAIN, .45f), d.m.cyl({0, 0, v}, {0, .36f, v}, .135f, .125f, 8);
          d.hard({-.11f, 0, v - .11f}, {.11f, 2.6f, v + .11f}, SF_METAL);
          continue;
        }
        d.m.cyl({0, 0, w * KINK}, {0, .5f, w * KINK}, .11f, .10f, 8, false), d.m.cyl({0, .5f, w * KINK}, {0, Y(KINK) - .5f, w * KINK}, .075f, .065f, 8, false), d.m.cyl({0, Y(KINK) - .72f, w * KINK}, {0, Y(KINK) - .5f, w * KINK}, .07f, .16f, 8);
        d.hard({-.09f, 0, w * KINK - .09f}, {.09f, 2.6f, w * KINK + .09f}, SF_METAL);
      }
    }
    if (glass) {  // narrow bars across the glass
      m.st = iron;
      const int n2 = (int)roundf(2 * half / 1.25f);
      for (int i = 0; i <= n2; i++) {
        const WayCut e = cut((float)i / n2);
        const vec3 a = at(e, w * KINK, T(KINK)), b_ = at(e, 0, T(0)), d = e.ahead() * .022f;
        Dig::face(m, a - d, a + d, b_ + d, b_ - d, {0, -1, 0}, iron);
      }
    }
  }
  if (glass) bar(all, 0, 0, T(0) - .10f, T(0) + .10f, .06f, iron, true);
  if (fine && strchr(look.has, 'k'))
    for (float x = -half + 1.6f; x < half - 1.2f; x += 2.4f) {
      Dig d = here(x);
      for (float w : {-1.f, 1.f})
        for (float o : {-.55f, .55f}) {
          bool hole = false;
          for (auto &q_ : doors) hole |= (q_.kind == HallDoor::DOWN || q_.kind == HallDoor::UP) && w * (KINK + o) > q_.v0 - .3f && w * (KINK + o) < q_.v1 + .3f && std::max(q_.u0, q_.u1) > x - .6f && std::min(q_.u0, q_.u1) < x + .6f;
          if (!hole) d.deck(-.40f, .40f, w * (KINK + o) - .04f, w * (KINK + o) + .04f, .006f, S(0xdcd9d0, M_PLAIN, .6f));
        }
    }
  // ---- its two ends: walls across the platforms, over the tracks the open arch of a glazed gable ----
  for (float g : {-1.f, 1.f}) {
    const WayCut e = cut(part(g * half));
    Dig d = here(g * half);
    const float TH = .24f;
    auto lower = [&](float v) { return glass ? 3.42f + .75f * sqrtf(std::max(0.f, 1 - v * v / (R * R))) : 2.75f; };
    for (float w : {-1.f, 1.f}) {
      std::vector<const HallDoor *> dd;
      std::vector<float> X, v{E, R};
      for (auto &q_ : doors)
        if (q_.kind == (g > 0 ? HallDoor::FAR_ : HallDoor::NEAR) && (q_.v0 + q_.v1) * w > 0) dd.push_back(&q_), X.push_back(q_.v0), X.push_back(q_.v1);
      auto lim = [&](float mid, float v_) {
        float lo = RAIL_BED;
        for (auto *q_ : dd)
          if (mid > q_->v0 && mid < q_->v1) lo = UP + std::max(0.f, q_->y) + HallDoor::H;
        return vec2{lo, std::max(lo, UP + lower(v_))};
      };
      const float a = std::min(w * E, w * OUT), b = std::max(w * E, w * OUT);
      laid(m, tile.k, [&] { curtain(e, -g * TH, a, b, X, lim, -g, tile.f); });
      curtain(e, .02f * g, a, b, X, lim, g, s.air == 6 ? brick : skyStone(.96f));
      for (auto *q_ : dd)
        for (float o : {q_->v0, q_->v1}) d.along(std::min(0.f, -g * TH), std::max(0.f, -g * TH), o, 0, HallDoor::H, o == q_->v0 ? 1 : -1, tile.f);
      d.along(std::min(0.f, -g * TH), std::max(0.f, -g * TH), w * E, RAIL_BED - UP, lower(E), -w, kerb);
      if (!glass) d.deck(-g * TH - .02f, .02f, a, b, 2.75f, kerb);
      if (fine) {
        std::vector<vec2> gap;
        for (auto *q_ : dd) gap.push_back({q_->v0, q_->v1});
        std::sort(gap.begin(), gap.end(), [](vec2 x, vec2 y) { return x.x < y.x; });
        float x = a;
        for (auto &q_ : gap) {
          if (q_.x > x + .02f) d.hard({std::min(0.f, -g * TH), RAIL_BED - UP - .3f, x}, {std::max(0.f, -g * TH), lower(R), q_.x}, SF_BRICK);
          d.hard({std::min(0.f, -g * TH), HallDoor::H, q_.x}, {std::max(0.f, -g * TH), lower(R) + .3f, q_.y}, SF_BRICK), x = q_.y;
        }
        if (x < b - .02f) d.hard({std::min(0.f, -g * TH), RAIL_BED - UP - .3f, x}, {std::max(0.f, -g * TH), lower(R), b}, SF_BRICK);
        for (auto *q_ : dd) waysSign(d, {-g * (TH + .03f), 3.22f, (q_->v0 + q_->v1) * .5f}, 1.3f, .30f, -g, hallWays(stn, [&](const HallDoor &o) { return o.way == q_->way; }), .05f, 1.9f);
        for (int i = 0; i < 2; i++) d.block({-g * .06f - .03f, .38f + i * .5f, std::min(w * (E - .02f), w * (E - .55f))}, {-g * .06f + .03f, .44f + i * .5f, std::max(w * (E - .02f), w * (E - .55f))}, S(0xd8b020, M_METAL, .5f));
      }
      // where the street lies as high as the roof: over that wall one more, up to a parapet, from beside the tracks to the pier
      {
        const float v0 = e.g * .5f + tube.side + .30f, v1 = OUT;
        auto land = [&](float v) { const vec3 p = at(e, w * v, 0) + e.ahead() * (g * .6f); return terrainY(p.x, p.z) - e.p.y; };
        const int n = 4;
        for (int i = 0; i < n; i++) {
          const float a_ = lerp(v0, v1, (float)i / n), b_ = lerp(v0, v1, (i + 1.f) / n), la = land(a_), lb = land(b_);
          if (std::max(la, lb) < UP + 1.4f) continue;
          const vec3 p = at(e, w * a_, 0) + e.ahead() * (g * .03f), q_ = at(e, w * b_, 0) + e.ahead() * (g * .03f), o = e.ahead() * (g * .36f);
          const float low = UP + lower(R) - .1f, ha = std::max(la + .95f, low), hb = std::max(lb + .95f, low);
          auto U = [&](vec3 x, float y) { return SkyParts::up(x, y); };
          Dig::face(m, U(p, low), U(q_, low), U(q_, hb), U(p, ha), e.ahead() * -g, skyStone(.96f));
          Dig::face(m, U(p + o, std::min(la - .6f, ha)), U(q_ + o, std::min(lb - .6f, hb)), U(q_ + o, hb), U(p + o, ha), e.ahead() * g, skyStone(.96f));
          if (!i) Dig::face(m, U(p, std::min(low, la - .6f)), U(p + o, std::min(low, la - .6f)), U(p + o, ha), U(p, ha), e.r * -w, skyStone(.96f));
          Dig::face(m, U(p - o * .14f, ha), U(q_ - o * .14f, hb), U(q_ + o * 1.14f, hb), U(p + o * 1.14f, ha), {0, 1, 0}, kerb);
          const vec3 d_ = q_ - p;
          if (fine) k.solid(SOL_BOX, (p + q_ + o) * .5f, {len(flat(d_)) * .5f + .03f, 0, .18f}, atan2f(d_.z, d_.x), e.p.y + low, e.p.y + std::max(ha, hb), e.p.y + std::max(ha, hb), SF_CONCRETE);
        }
      }
      // a pier of stone at the corner, under a rounded cap
      const vec3 c = at(e, w * (R + .16f), 0) + e.ahead() * (g * .30f);
      const float foot = s.air == 6 ? BED - .4f : std::min(terrainY(c.x, c.z) - c.y, 0.f) - .5f, top = UP + EAVE + (glass ? .75f : .35f);
      P.block(c, e.ahead(), e.r, .52f, .62f, foot, top, skyStone(1.04f, .46f)), P.block(c, e.ahead(), e.r, .62f, .72f, top, top + .18f, kerb, true, true), P.block(c, e.ahead(), e.r, .46f, .56f, top + .18f, top + .42f, kerb);
      if (fine) k.solid(SOL_BOX, c, {.52f, 0, .62f}, atan2f(e.ahead().z, e.ahead().x), c.y + foot, c.y + top, c.y + top, SF_CONCRETE);
      if (fine) m.st = kerb, m.cyl(SkyParts::up(c, top - .75f) + e.ahead() * (g * .50f), SkyParts::up(c, top - .75f) + e.ahead() * (g * .62f), .36f, .30f, 9);
    }
    if (!glass) continue;
    const int N = 12;
    auto X = [&](int i) { return -R + 2 * R * i / N; };
    for (int i = 0; i < N; i++) {
      const float a = X(i), b = X(i + 1), z = -g * .12f;
      auto f = [&](const Finish &fi) { for (float q_ : {-1.f, 1.f}) d.face({z, lower(a), a}, {z, lower(b), b}, {z, h.top(b), b}, {z, h.top(a), a}, {q_, 0, 0}, fi); };
      if (fine) {
        for (float q_ : {-1.f, 1.f}) Dig::face(d.g, {z, lower(a), a}, {z, lower(b), b}, {z, h.top(b), b}, {z, h.top(a), a}, {q_, 0, 0}, pane);
        d.m.st = iron;
        for (float o : {0.f, .5f})  // upright bars
          for (float q_ : {-1.f, 1.f}) {
            const float x = lerp(a, b, o);
            if (i || o > 0) Dig::face(d.m, {z + q_ * .015f, lower(x), x - .02f}, {z + q_ * .015f, lower(x), x + .02f}, {z + q_ * .015f, h.top(x), x + .02f}, {z + q_ * .015f, h.top(x), x - .02f}, {q_, 0, 0}, iron);
          }
      } else f(S(0x8b9c9a, M_PLAIN, .2f));
      d.m.st = iron;
      Kit::strut(d.m, {z, lower(a), a}, {z, lower(b), b}, .14f, .16f), Kit::strut(d.m, {z, h.top(a) - .04f, a}, {z, h.top(b) - .04f, b}, .14f, .10f);
    }
  }
  if (s.air != 6) return;
  // ---- below: ribs and brick on two rows of columns ----
  if (stands) return archway(*stands, half, RAIL_BED + .06f, BED);
  soffit(along(-half, half, .06f, 6), OUT, 0, BED, 0xb9ad98, 2.6f);
  for (float u : posts(0, 1, 15, 4.4f)) support(cut(u), 'c', BED - .22f, 4.4f);
}
