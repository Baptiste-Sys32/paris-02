// ============================================================================
//  THE METRO OF PARIS: TRACKS AND PLATFORM HALLS
//     Everything a train passes, built from one row of RAIL_PART each: running
//     tunnels, platform halls, viaducts, cuttings. All of it follows the track,
//     so shapes are given across the way and drawn along it from cut to cut.
//     Across, v counts to the right from the middle between the two tracks (or
//     from the only track there is). Heights count from the rail heads in the
//     running way, from the floor of the platforms in a hall.
// ============================================================================
static constexpr float RAIL_BED = -.36f, RAIL_UP = 1.05f;  // the bed under the rail heads, the platforms above them

// The running tunnel. side: from the middle of a track to the wall beside it.
struct Tube {
  float side, spring, crown;
  static Tube of(const MetroLine &l) { return l.wide() ? Tube{2.45f, 3.2f, 5.4f} : Tube{1.85f, 2.4f, 4.5f}; }
  static constexpr float KERB = .40f, KERB_Y = -.06f;  // along either wall runs a kerb on which one can stand while a train passes
  static constexpr int CUTS = 12;  // its vault has so many flat strips
  float top(float v, float half) const {
    const float a = acosf(clampf(v / half, -1, 1)) / PI * CUTS, i = std::min(floorf(a), CUTS - 1.f), c0 = cosf(PI * i / CUTS), c1 = cosf(PI * (i + 1) / CUTS);
    return spring + (crown - spring) * lerp(sinf(PI * i / CUTS), sinf(PI * (i + 1) / CUTS), sat((v / half - c0) / (c1 - c0)));
  }
  static void corners(std::vector<float> &X, float mid, float half) {  // the seams between them
    for (int i = 0; i <= CUTS; i++) X.push_back(mid + half * cosf(PI * i / CUTS));
  }
};

// ---- where a hall is open ----
// Ways leave a platform hall by doors in its walls, or by stairs that begin on the platform itself and go down through its floor or up through its roof.
struct HallDoor {
  enum Kind { NEAR, FAR_, RIGHT, LEFT, DOWN, UP } kind;  // in the end wall where u is below 0, in the one where it is above, in the wall on the right of the axis or on the left
  int way;                                               // row of ROOM_WAY
  float u0, u1, v0, v1;                                  // DOWN and UP: from the first step to where the hole ends
  float y;                                               // how high above the platforms its floor is; for UP where it passes the end wall
  static constexpr float H = 3;                          // so high is every door
};
static const std::vector<HallDoor> &hallDoors(int stn) {
  static const std::vector<std::vector<HallDoor>> all = [] {
    std::vector<std::vector<HallDoor>> o(sizeof RAIL_STN / sizeof *RAIL_STN);
    for (int i = 0; i < (int)(sizeof ROOM_WAY / sizeof *ROOM_WAY); i++) {
      const RoomWayRow &w = ROOM_WAY[i];
      for (int e = 0; e < 2 && roomGraph().way[i]; e++) {  // what leads nowhere as long as some lines do not run is not built, so there is no door to it
        const RoomNode n = RoomNode::of(e ? w.b : w.a);
        if (n.kind != RoomNode::PLATFORM) continue;
        const MetroStation &s = gMetro.stn[n.i];
        auto pt = [&](int k) { return ROOM_PT[e ? w.p1 - 1 - k : w.p0 + k]; };
        const int m = w.p1 - w.p0;
        const vec2 a = MetroMap::local(s, pt(0).x, pt(0).z);
        const float wall = gMetro.line[s.line].wide() ? 9.9f : 7.5f;
        if (fabsf(a.x) > s.half - .8f) {
          o[n.i].push_back({a.x > 0 ? HallDoor::FAR_ : HallDoor::NEAR, i, a.x, a.x, a.y - w.hw, a.y + w.hw, pt(0).y - s.y});
          continue;
        }
        if (fabsf(a.y) > wall - .5f) {
          o[n.i].push_back({a.y > 0 ? HallDoor::RIGHT : HallDoor::LEFT, i, a.x - w.hw, a.x + w.hw, a.y, a.y, pt(0).y - s.y});
          continue;
        }
        int k = 0;
        while (k + 2 < m && fabsf(pt(k + 1).y - pt(0).y) < .05f) k++;
        const vec2 b = MetroMap::local(s, pt(k).x, pt(k).z), c = MetroMap::local(s, pt(k + 1).x, pt(k + 1).z);
        const float g = sgn(c.x - b.x), rise = (pt(k + 1).y - pt(k).y) / std::max(.1f, fabsf(c.x - b.x));
        if (fabsf(rise) < .05f) continue;
        const float v0 = std::min(b.y, c.y) - w.hw, v1 = std::max(b.y, c.y) + w.hw;
        if (rise < 0) {
          const float end = clampf(b.x + g * (HallDoor::H + .35f) / -rise, -s.half, s.half);
          o[n.i].push_back({HallDoor::DOWN, i, b.x, end, b.y - w.hw, b.y + w.hw, 0});
        } else {
          o[n.i].push_back({HallDoor::UP, i, b.x, g * s.half, v0, v1, (g * s.half - b.x) * g * rise});
          o[n.i].push_back({g > 0 ? HallDoor::FAR_ : HallDoor::NEAR, i, g * s.half, g * s.half, v0, v1, (g * s.half - b.x) * g * rise});
        }
      }
    }
    return o;
  }();
  return all[stn];
}

// Where the ways behind the doors of a platform lead: to the street or not, and to which other lines.
struct HallWays {
  bool out = false;
  std::vector<int> line;
  bool any() const { return out || !line.empty(); }
};
static HallWays hallWays(int stn, const std::function<bool(const HallDoor &)> &by) {
  HallWays o;
  const RoomGraph &G = roomGraph();
  const int g = metroRooms().group[stn];
  if (g < 0) return o;
  const RoomGraph::Net &n = G.net[g];
  for (auto &d : hallDoors(stn)) {
    if (!by(d)) continue;
    const int e = RoomNode::of(ROOM_WAY[d.way].a).kind == RoomNode::PLATFORM && RoomNode::of(ROOM_WAY[d.way].a).i == stn ? 0 : 1;
    const float s = e ? G.run[d.way].back() : 0;
    int at = -1;
    for (int i = 0; i < (int)n.spot.size(); i++)
      if (n.spot[i].way == d.way && n.spot[i].stn < 0 && (at < 0 || fabsf(n.spot[i].s - s) < fabsf(n.spot[at].s - s))) at = i;
    for (size_t k = 0; at >= 0 && k < n.goal.size(); k++) {
      if (n.next[k][at] < 0 || n.out[at][n.next[k][at]].way < 0) continue;
      const RoomGraph::Spot &t = n.spot[n.goal[k]];
      if (t.mouth >= 0) o.out |= !G.overPlatform(g, at, (int)k);
      else if (const int l = RAIL_STN[t.stn].line; l != RAIL_STN[stn].line && std::find(o.line.begin(), o.line.end(), l) == o.line.end()) o.line.push_back(l);
    }
  }
  std::sort(o.line.begin(), o.line.end());
  return o;
}
static float waysWide(const HallWays &w, float wide, float high) { return (w.out ? wide : 0) + w.line.size() * (high + .03f); }
// The sign for it: EXIT, and beside it the numbers of the lines. c: its middle, f: it faces along the platform, 1 or -1.
static void waysSign(Dig &d, vec3 c, float wide, float high, float f, const HallWays &w, float emis, float most = 9) {
  const float W = waysWide(w, wide, high), k = std::min(1.f, most / std::max(W, .01f));
  float x = -W * .5f;
  if (w.out) d.sign(c + vec3{0, 0, -f * (x + wide * .5f) * k}, wide * k, high * k, {f, 0, 0}, MetroSigns::out, emis), x += wide;
  for (int l : w.line) d.sign(c + vec3{0, 0, -f * (x + high * .5f + .03f) * k}, high * k, high * k, {f, 0, 0}, MetroSigns::disc[l], emis), x += high + .03f;
}

// ---- the pieces ----
// The board over a platform: where its trains go, or that they end there.
static vec4 whither(int stn, int dir) { return MetroSigns::bound(stn, dir); }
struct HallLook;
struct HallShape;
// The wall behind a platform as it is built: flat from cut to cut along the hall, and from corner to corner in height. What hangs on it bends at the very same places, or one of the two comes
// through the other.
struct HallWall {
  float g = 1;               // 1 on the right of the axis, -1 on the left
  std::vector<float> u;      // where along the hall it is cut
  std::vector<WayCut> cut;   // and those cuts
  std::vector<vec2> corner;  // its outline from below: across, up from the platforms
  float reach = 0;           // so far from its cuts it stands, to measure along it

  bool built() const { return cut.size() > 1 && corner.size() > 1; }
  void add(const std::vector<WayCut> &c, float u0, float u1) {  // the next stretch of it
    for (auto &e : c) {
      const float x = lerp(u0, u1, (e.s - c[0].s) / std::max(.001f, c.back().s - c[0].s));
      if (u.empty() || x > u.back() + .001f) u.push_back(x), cut.push_back(e);
    }
  }
  size_t piece(float x) const { return std::min(u.size() - 2, (size_t)std::max<ptrdiff_t>(0, std::upper_bound(u.begin(), u.end(), x) - u.begin() - 1)); }
  WayCut at(float x) const {  // a place on it: on the straight line between two cuts
    const size_t i = piece(x);
    const float f = (x - u[i]) / (u[i + 1] - u[i]);
    return {lerp(cut[i].s, cut[i + 1].s, f), lerp(cut[i].p, cut[i + 1].p, f), lerp(cut[i].r, cut[i + 1].r, f), cut[i].g};
  }
  float across(float y) const {  // where it stands at that height
    size_t i = 0;
    while (i + 2 < corner.size() && corner[i + 1].y < y) i++;
    const vec2 a = corner[i], b = corner[i + 1];
    return lerp(a.x, b.x, clampf((y - a.y) / std::max(.001f, b.y - a.y), 0, 1));
  }
  float up(float y, float d) const {  // the height d metres further up its outline
    for (size_t i = 0; i + 1 < corner.size(); i++) {
      const vec2 a = corner[i], b = corner[i + 1];
      if (b.y <= y && i + 2 < corner.size()) continue;
      const float k = len(b - a) / std::max(.001f, b.y - a.y), to = y + d / k;
      if (to <= b.y || i + 2 == corner.size()) return to;
      d -= (b.y - y) * k, y = b.y;
    }
    return y + d;
  }
  float go(float x, float d) const {  // from x along it by d metres, which in a bend is not the same as along the axis
    for (int n = 0; n < 99; n++) {
      const size_t i = piece(d < 0 ? x - .0005f : x);
      const float k = len(cut[i + 1].p + cut[i + 1].r * reach - cut[i].p - cut[i].r * reach) / (u[i + 1] - u[i]), to = x + d / k, end = d < 0 ? u[i] : u[i + 1];
      if ((d < 0 ? to >= end || !i : to <= end || i + 2 == u.size())) return to;
      d -= (end - x) * k, x = end;
    }
    return x;
  }
  // Of the places between a and b, in order, those one cannot do without if nothing is to lie more than tol beside a straight line.
  static std::vector<float> bends(float a, float b, const std::vector<float> &many, float tol, const std::function<vec3(float)> &at) {
    std::vector<float> o{a}, in;
    for (float x : many)
      if (x > a + .001f && x < b - .001f) in.push_back(x);
    in.push_back(b);
    for (size_t i = 0; i + 1 < in.size(); i++) {  // may it be left out, with all that was left out since the last one kept?
      const vec3 A = at(o.back()), D = at(in[i + 1]) - A;
      bool keep = false;
      for (size_t j = i + 1; j-- > 0 && in[j] > o.back();) {
        const vec3 q = at(in[j]) - A;
        keep |= len(q - D * (dot(q, D) / std::max(1e-6f, dot(D, D)))) > tol;
      }
      if (keep) o.push_back(in[i]);
    }
    o.push_back(b);
    return o;
  }
};
struct WayKit {
  typedef std::vector<WayCut> Cuts;
  Kit &k;
  const RailPartRow &q;
  const MetroLine &l;
  const RailPath &t;
  const int line, row;
  MB m;
  const Tube tube;
  bool fine;  // near by; else only what is seen of it from afar, and no solids
  HallWall face[2];  // of a platform hall: the wall on the right, the one on the left
  WayKit(Kit &k_, const MetroPart &p, bool fine_)
      : k(k_), q(RAIL_PART[p.b]), l(gMetro.line[p.kind ? p.a : gMetro.stn[p.a].line]), t(l.tr), line((int)(&l - gMetro.line.data())), row(p.b), m(&k_.mesh), tube(Tube::of(l)), fine(fine_) {}

  static vec3 at(const WayCut &c, float v, float y) { return c.p + c.r * v + vec3{0, y, 0}; }
  WayCut cut(float u) const { return wayCut(t, q, u); }
  // The places to cut a stretch at (a and b as shares of the piece) so that nothing lies more than tol beside a straight line, nor two cuts more than `most` apart.
  Cuts span(float a, float b, float tol, float most = 1e9f) const {
    const float L = q.s1 - q.s0;
    Cuts o{cut(a)};
    std::function<void(float, float, const WayCut &, const WayCut &, int)> split = [&](float a, float b, const WayCut &A, const WayCut &B, int deep) {
      bool bad = (b - a) * L > most;
      for (float f : {.25f, .5f, .75f}) {
        if (bad || deep > 9) break;
        const WayCut M = cut(lerp(a, b, f));
        bad = len(M.p - lerp(A.p, B.p, f)) > tol || fabsf(M.g - lerp(A.g, B.g, f)) * .5f > tol;
      }
      if (!bad || deep > 9) {
        o.push_back(B);
        return;
      }
      const float c = (a + b) * .5f;
      const WayCut M = cut(c);
      split(a, c, A, M, deep + 1);
      split(c, b, M, B, deep + 1);
    };
    split(a, b, o[0], cut(b), 0);
    return o;
  }
  Cuts whole(float tol, float most = 1e9f) const { return span(0, 1, tol, most); }

  // A shape drawn along the way. pt: its outline as (across, up, share of half the way between the tracks by which a point lies further out), mid: seen from there, or when
  // out is set from anywhere but there. round: a smooth curve.
  void sweep(const Cuts &c, const std::vector<vec3> &pt, vec3 mid, bool out, const Finish &f, bool round = false) {
    const float g = c[c.size() / 2].g * .5f;
    auto P = [&](vec3 a) { return vec2{a.x + a.z * g, a.y}; };
    const size_t n = pt.size() - 1;
    std::vector<vec2> no(n);
    for (size_t i = 0; i < n; i++) {
      const vec2 a = P(pt[i]), b = P(pt[i + 1]), d = b - a;
      no[i] = norm(vec2{d.y, -d.x});
      if ((dot(no[i], P(mid) - (a + b) * .5f) < 0) != out) no[i] = no[i] * -1.f;
    }
    m.st = f;
    float w = 0;
    for (size_t i = 0; i < n; i++) {
      const float w1 = w + len(P(pt[i + 1]) - P(pt[i]));
      const vec2 n0 = round && i ? norm(no[i - 1] + no[i]) : no[i], n1 = round && i + 1 < n ? norm(no[i + 1] + no[i]) : no[i];
      uint32_t last = 0;
      for (size_t j = 0; j < c.size(); j++) {
        const WayCut &e = c[j];
        const uint32_t v = m.vert(at(e, pt[i].x + pt[i].z * e.g * .5f, pt[i].y), e.r * n0.x + vec3{0, n0.y, 0}, {e.s, w});
        m.vert(at(e, pt[i + 1].x + pt[i + 1].z * e.g * .5f, pt[i + 1].y), e.r * n1.x + vec3{0, n1.y, 0}, {e.s, w1});
        if (j) {
          const vec3 x = m.out->v[last].p, y = m.out->v[last + 1].p, z = m.out->v[v].p;
          if (dot(cross(y - x, z - x), e.r * no[i].x + vec3{0, no[i].y, 0}) > 0) m.tri(last, last + 1, v + 1), m.tri(last, v + 1, v);
          else m.tri(last, v + 1, last + 1), m.tri(last, v, v + 1);
        }
        last = v;
      }
      w = w1;
    }
  }
  // A bar with a rectangular section; its underside only when asked for.
  void bar(const Cuts &c, float v, float kg, float y0, float y1, float hw, const Finish &f, bool under = false) {
    std::vector<vec3> p{{v + hw, y0, kg}, {v + hw, y1, kg}, {v - hw, y1, kg}, {v - hw, y0, kg}};
    if (under) p.push_back(p[0]);
    sweep(c, p, {v, (y0 + y1) * .5f, kg}, true, f);
  }
  void sheet(const Cuts &c, vec3 a, vec3 b, bool up, const Finish &f) { sweep(c, {a, b}, {(a.x + b.x) * .5f, a.y + (up ? 9.f : -9.f), (a.z + b.z) * .5f}, false, f); }  // a level strip
  // A floor to stand on between two places across, as (across, share).
  void floor(const Cuts &c, vec2 a, vec2 b, float y, float thick, int surf) {
    if (!fine) return;
    for (size_t i = 0; i + 1 < c.size(); i++) {
      const WayCut &A = c[i], &B = c[i + 1];
      auto V = [](const WayCut &e, vec2 v) { return v.x + v.y * e.g * .5f; };
      const float hw = std::max(V(A, b) - V(A, a), V(B, b) - V(B, a)) * .5f;
      k.slope(at(A, (V(A, a) + V(A, b)) * .5f, 0), at(B, (V(B, a) + V(B, b)) * .5f, 0), hw, thick, y, surf, false, .02f + hw * .5f * len(A.r - B.r));
    }
  }
  // A roof that slopes across the way from v0 to v1: solid in level strips, so that nobody falls through who steps on it from the street.
  void roofed(const Cuts &c, float v0, float y0, float v1, float y1) {
    const int n = std::max(1, (int)ceilf(fabsf(y1 - y0) / .16f));
    for (int i = 0; i < n; i++) {
      const float a = lerp(v0, v1, (float)i / n), b = lerp(v0, v1, (i + 1.f) / n);
      const float y = lerp(y0, y1, (i + .5f) / n);
      floor(c, {std::min(a, b), 0}, {std::max(a, b), 0}, y, .12f - y, SF_METAL);  // its thickness counts from the rail heads, or the platform below would be full of it
    }
  }
  // A wall one cannot pass, th thick, on the far side of a line along the way. side: 1 when that is on the right of it.
  void wall(const Cuts &c, vec2 v, float side, float th, float y0, float y1, int surf, bool thin = false) {
    if (!fine) return;
    for (size_t i = 0; i + 1 < c.size(); i++) {
      const WayCut &A = c[i], &B = c[i + 1];
      const vec3 a = at(A, v.x + v.y * A.g * .5f + side * th * .5f, 0), b = at(B, v.x + v.y * B.g * .5f + side * th * .5f, 0), d = b - a;
      const float up = std::max(a.y, b.y) + y1;
      k.solid(SOL_BOX, (a + b) * .5f, {len(flat(d)) * .5f + .01f + th * .25f * len(A.r - B.r), 0, th * .5f}, atan2f(d.z, d.x), std::min(a.y, b.y) + y0, up, up, surf, thin);
    }
  }
  // Upright, straight across the way at one cut: what is left between a lower and an upper outline. at_: metres further along; X: where the outlines may jump;
  // lim(middle of a strip, v) says from where to where it goes there. to: 1 when it is seen from ahead, -1 from behind.
  void curtain(const WayCut &c, float at_, float x0, float x1, std::vector<float> X, const std::function<vec2(float, float)> &lim, float to, const Finish &f) {
    X.push_back(x0), X.push_back(x1);
    for (float x = x0 + .35f; x < x1 - .1f; x += .35f) X.push_back(x);
    std::sort(X.begin(), X.end());
    const vec3 o = c.ahead() * at_, n = c.ahead() * to;
    for (size_t i = 0; i + 1 < X.size(); i++) {
      const float a = X[i], b = X[i + 1], mid = (a + b) * .5f;
      if (a < x0 - 1e-4f || b > x1 + 1e-4f || b - a < 1e-3f) continue;
      const vec2 p = lim(mid, a), r = lim(mid, b);
      if (p.y - p.x < .004f && r.y - r.x < .004f) continue;
      Dig::face(m, at(c, a, p.x) + o, at(c, b, r.x) + o, at(c, b, std::max(r.x, r.y)) + o, at(c, a, std::max(p.x, p.y)) + o, n, f);
    }
  }
  std::vector<vec3> arch(bool two, float foot) const {  // the shell of the tunnel, from the right foot over the top to the left one
    std::vector<vec3> p{{tube.side, foot, two ? 1.f : 0.f}};
    for (int i = 0; i <= Tube::CUTS; i++) {
      const float a = PI * i / Tube::CUTS;
      p.push_back({tube.side * cosf(a), tube.spring + (tube.crown - tube.spring) * sinf(a), two ? cosf(a) : 0});
    }
    p.push_back({-tube.side, foot, two ? -1.f : 0.f});
    return p;
  }

  // Rails, for tyres the strips they run on and the guide bars, and sleepers. y: the rail heads above the heights of the cuts.
  void track(const Cuts &c, const Cuts &bed, bool two, float y = 0, bool lit = false) {  // lit: in a hall, where one sees that the rails are worn bright
    const Finish steel = lit ? S(0x74777a, M_METAL, .26f, 0, .1f) : tiles(TI_STEEL, 0x9a9da0, .30f), dull = tiles(TI_STEEL, 0x4c4640, .6f);
    const bool ty = l.car.tyres;
    for (float e : two ? std::vector<float>{1, -1} : std::vector<float>{0}) {
      const float in = e ? -e : 1;  // the side with the live rail: between the tracks
      for (float w : {-1.f, 1.f}) {
        if (ty) bar(c, w * .98f, e, y - .20f, y, .14f, steel);
        bar(c, w * .72f, e, y - .20f, y - (ty ? .04f : 0), .035f, steel);
        if (ty && fine) bar(c, w * 1.27f, e, y + .06f, y + .18f, .03f, dull);
      }
      if (!ty && fine && !l.wide()) bar(c, in * 1.16f, e, y - .12f, y + .04f, .05f, dull);
      if (l.wide()) bar(c, 0, e, y + 4.78f, y + 4.87f, .04f, tiles(TI_STEEL, 0x6a5a4a, .5f), true);
      if (!fine || ty) continue;
      m.st = tiles(TI_BORE, 0x2c2520, .9f);
      for (size_t i = 0; i + 1 < bed.size(); i++) {  // the sleepers
        const WayCut &A = bed[i], &B = bed[i + 1];
        const vec3 a = at(A, e * A.g * .5f, y - .27f), b = at(B, e * B.g * .5f, y - .27f), d = b - a;
        const int n = std::max(1, (int)roundf(len(d) / .9f));
        for (int j = 0; j < n; j++) {
          const vec3 p = lerp(a, b, (j + .5f) / n), f = flat(d) / len(flat(d)) * .12f, r = vec3{-f.z, 0, f.x} * (1.18f / .12f), h{0, .06f, 0};
          Dig::face(m, p - f - r + h, p + f - r + h, p + f + r + h, p - f + r + h, {0, 1, 0}, m.st);
          for (float s : {-1.f, 1.f}) Dig::face(m, p + f * s - r - h, p + f * s + r - h, p + f * s + r + h, p + f * s - r + h, f * s, m.st);
        }
      }
    }
  }
  // Is there something else beyond an end of this piece? e: 0 its beginning, 1 its end.
  int beyond(int e) const { return railRow(RAIL_LINE[line], t, e ? q.s1 + .3f : q.s0 - .3f); }

  void tunnel() {
    const bool two = q.kind != 2;
    const Cuts rough = whole(.08f, 24);
    Cuts c = whole(.02f);
    for (int e = 0; e < 2 && !two; e++)
      if (const int o = beyond(e); o >= 0 && RAIL_PART[o].kind != 2) {  // the wall it comes out of stands square to the other track, so it reaches a little through
        WayCut &x = e ? c.back() : c.front();
        x.p += x.ahead() * (e ? .1f : -.1f), x.s += e ? .1f : -.1f;
      }
    const float kg = two, S_ = tube.side, B = RAIL_BED, K = Tube::KERB_Y, in = S_ - Tube::KERB;
    const Finish shell = tiles(TI_BORE, BORE_COL, .92f), kerb = tiles(TI_BORE, 0x77706a, .9f);
    sweep(c, arch(two, K), {0, 2, 0}, false, shell, true);
    sheet(c, {-in, B, -kg}, {in, B, kg}, true, tiles(TI_BORE, 0x3a342d, .95f));
    for (float w : {-1.f, 1.f}) {
      sweep(c, {{w * S_, K, w * kg}, {w * in, K, w * kg}, {w * in, B, w * kg}}, {0, 1, 0}, false, kerb);
      for (int i = 0; i < 2; i++) bar(c, w * (S_ - .07f), w * kg, 1.0f + i * .42f, 1.22f + i * .42f, .045f, tiles(TI_BORE, i ? 0x4a2a20 : 0x1c1c1e, .8f), true);  // cables
    }
    track(c, c, two);
    for (int e = 0; e < 2; e++)
      if (const int o = beyond(e); two && o >= 0 && RAIL_PART[o].kind == 2) {  // from here on each track has a tunnel of its own
        const WayCut x = e ? c.back() : c.front();
        const float g = x.g * .5f, half = g + S_;
        std::vector<float> X;
        Tube::corners(X, 0, half), Tube::corners(X, -g, S_), Tube::corners(X, g, S_);
        curtain(x, 0, -half, half, X, [&](float mid, float v) {
          const float d = fabsf(mid) - g, dv = fabsf(v) - g;
          return vec2{fabsf(d) < S_ ? tube.top(std::min(S_, fabsf(dv)), S_) : B, tube.top(std::min(half, fabsf(v)), half)};
        }, e ? -1.f : 1.f, shell);
      }
    for (int e = 0; e < 2; e++)  // the ends of the kerbs
      for (float w : {-1.f, 1.f}) {
        const WayCut &x = e ? c.back() : c.front();
        const float o = w * x.g * .5f * kg;
        Dig::face(m, at(x, o + w * in, B), at(x, o + w * S_, B), at(x, o + w * S_, K), at(x, o + w * in, K), x.ahead() * (e ? 1.f : -1.f), kerb);
      }
    lamps(c, two, 14);
    floor(rough, {-S_, -kg}, {S_, kg}, B, .36f, SF_CONCRETE);
    for (float w : {-1.f, 1.f}) {
      floor(rough, w > 0 ? vec2{in, kg} : vec2{-S_ - .15f, -kg}, w > 0 ? vec2{S_ + .15f, kg} : vec2{-in, -kg}, K, .3f, SF_CONCRETE);
      wall(rough, {w * S_, w * kg}, w, .30f, B - .3f, tube.spring + 1, SF_CONCRETE);
    }
    if (fine)
      for (size_t i = 0; i + 1 < rough.size(); i++) {  // the vault, as the camera feels it
        const WayCut &A = rough[i], &Z = rough[i + 1];
        const vec3 d = Z.p - A.p;
        const float y = std::min(A.p.y, Z.p.y) + tube.crown - .25f, half = std::max(A.g, Z.g) * .5f + S_;
        k.solid(SOL_BOX, (A.p + Z.p) * .5f, {len(flat(d)) * .5f + .1f, 0, half}, atan2f(d.z, d.x), y, y + .9f + fabsf(d.y), y + .9f + fabsf(d.y), SF_CONCRETE);
      }
  }
  void lamps(const Cuts &c, bool two, float gap) {  // small ones on the walls, now left, now right. They glow and light nothing
    if (!fine) return;
    for (size_t i = 0; i + 1 < c.size(); i++)
      for (float s = ceilf(c[i].s / gap) * gap; s < c[i + 1].s; s += gap) {
        const float f = (s - c[i].s) / (c[i + 1].s - c[i].s), w = ((int)roundf(s / gap) & 1) ? 1.f : -1.f, g = lerp(c[i].g, c[i + 1].g, f) * (two ? .5f : 0);
        const vec3 r = norm(lerp(c[i].r, c[i + 1].r, f));
        m.X = mAt(lerp(c[i].p, c[i + 1].p, f), atan2f(-r.x, r.z));
        m.st = S(0x3a3c3e, M_METAL, .5f);
        m.box({0, 2.35f, w * (g + tube.side - .06f)}, {.36f, .09f, .06f}, w > 0 ? 32 : 16);
        m.st = S(0xfff0d0, M_GLOW, .4f, .12f);
        m.box({0, 2.35f, w * (g + tube.side - .13f)}, {.30f, .035f, .02f}, w > 0 ? 32 : 16);
      }
    m.X = mat4();
  }
  // Does a road run over it there? The land is still whole over the cuttings: then nothing of them may rise above it.
  bool paved(const WayCut &c) const {
    return paris().zone(c.p.x, c.p.z) == Paris::ROAD && terrainY(c.p.x, c.p.z) > c.p.y + 1;  // its middle counts: beside a narrow island the walls may touch the kerb
  }
  // The end of a tunnel in daylight: a frame of stone round it, up to a parapet over the street. from: the piece in the open it leads to. That one draws it, so it
  // shows from every side, also to who stands over it and cannot look in.
  void mouth(int from) {
    const Finish stone = S(0x9a917f, M_STONE, .85f, 0, .7f), cap = S(0xb3aa98, M_STONE, .8f, 0, .4f);
    for (int e = 0; e < 2; e++) {
      if (beyond(e) != from) continue;
      const WayCut x = cut((float)e);
      const float half = x.g * .5f + tube.side, W = half + .9f, dir = e ? 1.f : -1.f;
      const vec3 a = at(x, -W, 0), b = at(x, W, 0), o = x.p + x.ahead() * dir;
      const bool lid = terrainY(o.x, o.z) > x.p.y + tube.crown && !gMetro.dugOut(o.x, o.z, false);  // the street goes on over it, on a bridge: Bastille
      const float land = std::max(terrainY(a.x, a.z), terrainY(b.x, b.z)) - x.p.y, up = paved(x) || lid ? std::max(tube.crown + .02f, land - .3f) : std::max(tube.crown + .5f, land + 1);
      std::vector<float> X;
      Tube::corners(X, 0, half);
      curtain(x, 0, -W, W, X, [&](float mid, float v) { return vec2{fabsf(mid) < half ? tube.top(std::min(half, fabsf(v)), half) : -1.f, up}; }, dir, stone);
      m.X = mAt(x.p, atan2f(-x.r.x, x.r.z));
      m.st = cap;
      m.bbox({std::min(-dir * .45f, dir * .12f), up, -W - .1f}, {std::max(-dir * .45f, dir * .12f), up + .16f, W + .1f});
      m.st = stone;
      m.bbox({std::min(-dir * .40f, 0.f), std::max(tube.crown, land - .3f), -W}, {std::max(-dir * .40f, 0.f), up, W}, e ? 2 : 1);
      m.X = mat4();
      if (!fine) continue;
      const vec3 c = x.p - x.ahead() * (dir * .2f);
      k.solid(SOL_BOX, c, {.2f, 0, W}, atan2f(-x.r.x, x.r.z), x.p.y + tube.crown - .1f, x.p.y + up + .16f, x.p.y + up + .16f, SF_CONCRETE);
    }
  }

  // Open to the sky between walls, or on the level behind fences: both where the way comes out of the ground.
  void cutting() {
    const bool level = q.flags & 4;
    bool road = false;
    for (float u = 0; u <= 1; u += .1f) road |= paved(cut(u));
    const Cuts c = whole(fine ? .02f : .2f), rough = whole(.08f, road ? 3 : 12);
    const float W = tube.side + .35f;
    const Finish stone = S(0x9a917f, M_STONE, .88f, 0, .7f), cap = S(0xb3aa98, M_STONE, .8f, 0, .4f), gravel = tiles(TI_BORE, 0x6a6055, .95f), iron = S(0x3f6152, M_METAL, .5f, 0, .3f);
    sheet(c, {-W, RAIL_BED, -1}, {W, RAIL_BED, 1}, true, gravel);
    track(c, c, true);
    floor(rough, {-W, -1}, {W, 1}, RAIL_BED, .4f, SF_CONCRETE);
    for (float w : {-1.f, 1.f})
      for (size_t i = 0; i + 1 < rough.size(); i++) {
        const WayCut &A = rough[i], &Z = rough[i + 1];
        vec3 a = at(A, w * (W + A.g * .5f), 0), b = at(Z, w * (W + Z.g * .5f), 0), a1 = a + A.r * (w * .4f), b1 = b + Z.r * (w * .4f);
        const bool shut = road && (paved(A) || paved(Z));
        const float la = terrainY(a1.x, a1.z), lb = terrainY(b1.x, b1.z), ha = shut ? la - .1f : std::max(la + .95f, a.y + (level ? .1f : 1.2f)), hb = shut ? lb - .1f : std::max(lb + .95f, b.y + (level ? .1f : 1.2f));  // the wall ends in a parapet
        auto Y = [](vec3 p, float y) { return vec3{p.x, y, p.z}; };
        const vec3 n = A.r * w;
        Dig::face(m, Y(a, a.y - .5f), Y(b, b.y - .5f), Y(b, hb), Y(a, ha), -n, stone);
        Dig::face(m, Y(a1, std::min(la, a.y) - .6f), Y(b1, std::min(lb, b.y) - .6f), Y(b1, hb), Y(a1, ha), n, stone);
        Dig::face(m, Y(a, ha), Y(b, hb), Y(b1, hb), Y(a1, ha), {0, 1, 0}, cap);
        if (!fine) continue;
        const vec3 d = b - a;
        k.solid(SOL_BOX, (a + b1) * .5f, {len(flat(d)) * .5f + .03f, 0, .2f}, atan2f(d.z, d.x), std::min(a.y, b.y) - .9f, std::max(ha, hb), std::max(ha, hb), SF_CONCRETE);
        if (shut) continue;
        for (float h : {.45f, .85f}) m.st = iron, Kit::strut(m, Y((a + a1) * .5f, ha + h), Y((b + b1) * .5f, hb + h), .05f, .05f);
        const vec3 p = (a + a1) * .5f, p1 = (b + b1) * .5f;
        m.bbox({p.x - .03f, ha, p.z - .03f}, {p.x + .03f, ha + .9f, p.z + .03f}, 4);
        if (i + 2 < rough.size() && road && paved(rough[i + 2])) m.bbox({p1.x - .03f, hb, p1.z - .03f}, {p1.x + .03f, hb + .9f, p1.z + .03f}, 4);  // the last one before a road
      }
    // Where it ends the rails run into a pier of stone, and so do the walls of what comes next
    for (int e = 0; e < 2; e++) {
      const int o = beyond(e);
      if (o < 0 || RAIL_PART[o].kind == 9 || RAIL_PART[o].kind == 10) continue;
      const WayCut x = cut((float)e);
      if (paved(x)) continue;
      const bool hall = !RAIL_PART[o].kind;
      for (float w : {-1.f, 1.f}) {
        const float v = w * (W + x.g * .5f + .2f);
        float hw = .30f;
        if (hall)  // slimmer where a door of the hall lies right beside it (Bastille)
          for (auto &d : hallDoors(RAIL_PART[o].flags))
            if (d.kind == (e ? HallDoor::NEAR : HallDoor::FAR_) && v + .30f > std::min(d.v0, d.v1) && v - .30f < std::max(d.v0, d.v1)) hw = .22f;
        const vec3 p = at(x, v, 0) + x.ahead() * (e ? -.28f : .28f);
        const float la = terrainY(p.x, p.z), foot = std::min(la, x.p.y) - .6f, top = std::max({la + 1.95f, x.p.y + (level ? 1.1f : 2.2f), hall ? x.p.y + RAIL_UP + 2.95f : 0.f});
        m.X = mAt({p.x, 0, p.z}, atan2f(-x.r.x, x.r.z));
        m.st = stone, m.bbox({-.30f, foot, -hw}, {.30f, top, hw});
        m.st = cap, m.bbox({-.37f, top, -.37f}, {.37f, top + .14f, .37f});
        m.X = mat4();
        if (fine) k.solid(SOL_BOX, p, {.30f, 0, hw}, atan2f(-x.r.x, x.r.z), foot, top + .14f, top + .14f, SF_CONCRETE);
      }
    }
  }

  // The viaduct: a trough of iron on pairs of columns. hw: half the width of its deck, y: its floor from the rail heads.
  void deck(const Cuts &c, const Cuts &rough, float hw, float kg, float y, bool rails) {
    const Finish iron = S(0x6d8076, M_METAL, .55f, 0, .3f), dark = S(0x4f5f57, M_METAL, .6f, 0, .3f), stone = S(0x9d9583, M_STONE, .9f, 0, .7f);
    const float low = y - 1.35f;
    for (float w : {-1.f, 1.f}) {
      sweep(c, {{w * hw, low, w * kg}, {w * hw, y + .7f, w * kg}}, {0, 0, 0}, true, iron);
      sweep(c, {{w * (hw - .3f), low, w * kg}, {w * hw, low, w * kg}}, {0, 9, 0}, true, dark);
      if (!rails) continue;
      sweep(c, {{w * (hw - .3f), y, w * kg}, {w * (hw - .3f), y + .7f, w * kg}, {w * hw, y + .7f, w * kg}}, {0, 9, 0}, false, iron);
      if (!fine) continue;
      for (float h : {1.0f, 1.35f, 1.7f}) bar(c, w * (hw - .1f), w * kg, y + h, y + h + .05f, .025f, dark, true);
      wall(rough, {w * (hw - .15f), w * kg}, w, .2f, y - .5f, y + 1.75f, SF_METAL, true);
      for (size_t i = 0; i + 1 < rough.size(); i++) {
        const int n = std::max(1, (int)roundf((rough[i + 1].s - rough[i].s) / 3));
        for (int j = 0; j < n; j++) {
          const vec3 p = lerp(at(rough[i], w * (hw + rough[i].g * .5f * kg), y), at(rough[i + 1], w * (hw + rough[i + 1].g * .5f * kg), y), (j + .5f) / n);
          m.X = mAt(p, atan2f(-rough[i].r.x, rough[i].r.z));
          m.st = iron;
          m.box({0, -.33f, w * .03f}, {.06f, 1.0f, .05f});
          m.box({0, 1.2f, -w * .1f}, {.03f, .55f, .03f});
          m.X = mat4();
        }
      }
    }
    sheet(c, {-hw, y - .35f, -kg}, {hw, y - .35f, kg}, false, dark);
    if (q.flags & 1 && q.kind == 6) return;  // over water it is a bridge: deeper beams instead of columns
    const float L = q.s1 - q.s0;
    const int n = std::max(1, (int)roundf(L / 19));
    for (int i = 0; i < n; i++) {
      WayCut o = cut((i + .5f) / n);
      for (float d : {0.f, 3.f, -3.f, 6.f, -6.f, 8.5f, -8.5f}) {  // not in the middle of a street, if there is a better place near by
        const WayCut e = cut(clampf((i + .5f) / n + d / L, 0, 1));
        bool road = false;
        for (float w : {-1.f, 1.f})
          if (const vec3 p = at(e, w * 2.6f, 0); paris().zone(p.x, p.z) == Paris::ROAD) road = true;
        if (road) continue;
        o = e;
        break;
      }
      const float yaw = atan2f(-o.r.x, o.r.z), up = o.p.y + low;
      for (float w : {-1.f, 1.f}) {
        const vec3 p = at(o, w * 2.6f, 0);
        if (openingBy({p.x, p.z}, .3f) >= RoomGraph::NM) continue;  // the walls of a ticket hall carry it there
        const float foot = std::min(terrainY(p.x, p.z), up - .5f);
        if (up - foot < 1) continue;
        m.st = iron;
        if (fine) {
          m.cyl({p.x, foot, p.z}, {p.x, up, p.z}, .40f, .34f, 16, false);
          m.cyl({p.x, foot + .7f, p.z}, {p.x, foot + .85f, p.z}, .50f, .50f, 16);
          m.cyl({p.x, up - .6f, p.z}, {p.x, up, p.z}, .36f, .66f, 16);
          k.solid(SOL_CYL, {p.x, 0, p.z}, {.45f, 0, .45f}, 0, foot - .5f, up, up, SF_METAL);
        }
        m.X = mAt({p.x, foot, p.z}, yaw);
        if (!fine) m.bbox({-.36f, 0, -.36f}, {.36f, up - foot, .36f}, 4 | 8);
        m.st = stone;
        m.bbox({-.7f, -.5f, -.7f}, {.7f, .7f, .7f}, 4);
        m.X = mat4();
      }
      m.X = mAt({o.p.x, up, o.p.z}, yaw);
      m.st = dark;
      m.bbox({-.35f, 0, -std::min(hw + .5f, 3.4f)}, {.35f, .55f, std::min(hw + .5f, 3.4f)});
      m.X = mat4();
    }
  }
  // Viaducts with a look of their own, see metro_sky.inc.
  std::vector<float> posts(float a, float b, float step, float wide = 2.75f) const;
  void support(const WayCut &o, char on, float low, float wide), soffit(const Cuts &rough, float hw, float kg, float y, unsigned brick, float bay = 1.7f), skyway(char on), arcade(const Cuts &rough, const std::vector<bool> &bank, float hw);
  std::vector<float> colonnade(const Cuts &rough, float hw);
  void skyHall(const HallLook &look, const HallShape &h, int stn), archway(const HallArch &h, float half, float top, float bed);
  void viaduct();
  void trough() {
    const Cuts c = whole(fine ? .02f : .2f), rough = whole(.08f, 12);
    const float hw = tube.side + .6f;
    sheet(c, {-hw + .3f, RAIL_BED, -1}, {hw - .3f, RAIL_BED, 1}, true, tiles(TI_BORE, 0x5b5852, .95f));
    track(c, c, true);
    floor(rough, {-hw, -1}, {hw, 1}, RAIL_BED, .5f, SF_METAL);
    deck(c, rough, hw, 1, RAIL_BED, true);
    if (!(q.flags & 1)) return;
    const Finish iron = S(0x6d8076, M_METAL, .55f, 0, .3f);  // over water: arches of iron above the deck on either side, one from end to end of the piece
    if (q.s1 - q.s0 < 12) return;
    const int n = fine ? 16 : 8;
    const float L = q.s1 - q.s0, high = std::min(7.f, L * .11f);
    for (float w : {-1.f, 1.f}) {
      auto P = [&](int i, float y) {
        const float u = (float)i / n;
        const WayCut e = cut(u);
        return at(e, w * (hw + .1f + e.g * .5f), y < -5 ? high * 4 * u * (1 - u) : y);
      };
      for (int i = 0; i < n; i++) {
        m.st = iron;
        Kit::strut(m, P(i, -9), P(i + 1, -9), .34f, .42f);
        if (fine && i) Kit::strut(m, P(i, 0), P(i, -9), .12f, .12f);
      }
    }
  }
  void hall();
};
#include "metro_gates.inc"
#include "metro_looks.inc"
#include "metro_sky.inc"
void WayKit::viaduct() {
  const char on = skyOn(l.name, (q.s0 + q.s1) * .5f);
  on ? skyway(on) : trough();
}

// ---- platform halls ----
void WayKit::hall() {
  const int stn = q.flags;
  const MetroStation &s = gMetro.stn[stn];
  const HallLook *look = hallLook(stn);
  const HallKit kit = look ? HallKit::of(*look) : HallKit::of(s.look);
  const HallShape shape = HallShape::of(s, l.wide(), look, kit.flat);
  const vec2 laid_ = look ? hallSkin(look->tile, 0).k : vec2{1, 1};  // how large its tiles are
  const auto &doors = hallDoors(stn);
  const bool rer = l.wide(), isle = s.form == 1, one = s.form >= 2, twin = shape.twin, upright = shape.up;  // one: a platform on the right only
  const bool split = shape.split, wide = shape.wide;                                                         // see HallShape
  const float half = s.half, G = s.gap * .5f, E = s.edge(), UP = RAIL_UP, BED = RAIL_BED - RAIL_UP, THICK = .35f, END = .25f;  // THICK: of the floor; END: of the walls at the ends
  auto part = [&](float u) { return (u / half + 1) * .5f; };
  const float TOL = hallTol(stn);
  auto along = [&](float a, float b, float tol = 0, float most = 1e9f) { return span(part(a), part(b), tol > 0 ? tol : TOL, most); };
  // the walls: where they stand at the floor, and the vault from one to the other
  const float R_ = shape.R, L_ = shape.L, C = shape.C, W0 = shape.W0, SP = shape.SP, CROWN = shape.CROWN, RISE = shape.RISE, W = shape.W;
  auto top = [&](float v) { return shape.top(v); };
  auto wallV = [&](float w, float y) { return shape.wall(w, y); };
  const std::vector<float> sides = one ? std::vector<float>{1} : std::vector<float>{1, -1};
  auto platform = [&](float w) { return !isle && !twin && (w > 0 || (!one && !wide)); };  // has that wall a platform before it?

  // where the edge of a platform gives way to the ends of the cars
  const int N = (int)ceilf(half);
  std::vector<float> give[2] = {std::vector<float>(N + 1, 0.f), std::vector<float>(N + 1, 0.f)};
  for (float w : sides) give[w < 0] = hallGive(q, s, w);
  auto lip = [&](Cuts c, float w) {  // cuts whose g / 2 is the edge of the platform on that side
    for (auto &e : c) {
      const float x = clampf((e.s - q.s0) / (q.s1 - q.s0), 0, 1) * N;
      const int i = std::min(N - 1, (int)x);
      const float g = lerp(give[w < 0][i], give[w < 0][i + 1], x - i);
      e.g = 2 * (E + (isle ? -g : g));
    }
    return c;
  };
  auto edgeCuts = [&](float a, float b, float w, float tol) {
    std::vector<float> u{a, b};
    for (auto &d : doors)  // where stairs go down through the platform its floor begins anew: in a bend the strip along the edge must turn at the same places
      if (d.kind == HallDoor::DOWN && (isle || (d.v0 + d.v1) * w >= 0))
        for (float x : {d.u0, d.u1})
          if (x > a + .1f && x < b - .1f) u.push_back(x);
    float most = 0;
    for (float g : give[w < 0]) most = std::max(most, g);
    if (most > .01f)
      for (float d = 2; d < 11; d += 2)
        for (float x : {-half + d, half - d})
          if (x > a + .1f && x < b - .1f) u.push_back(x);
    std::sort(u.begin(), u.end());
    Cuts o;
    for (size_t i = 0; i + 1 < u.size(); i++) {
      const Cuts c = along(u[i], u[i + 1], tol);
      o.insert(o.end(), c.begin() + (i ? 1 : 0), c.end());
    }
    return lip(o, w);
  };

  auto wallOf = [&](float g, const std::vector<float> &u, const std::vector<vec2> &corner) {  // u: from where to where its stretches run, each cut for itself
    HallWall &f = face[g < 0];
    f = {}, f.g = g, f.corner = corner, f.reach = f.across(1.6f);
    for (size_t i = 0; i + 1 < u.size(); i++)
      if (u[i + 1] - u[i] >= .02f) f.add(along(u[i], u[i + 1]), u[i], u[i + 1]);
  };
  const Cuts all = along(-half, half), rough = along(-half, half, .06f);
  const float air0 = 2.5f;  // how high the back walls of a station in the open are
  // ---- track ----
  for (float w : isle ? std::vector<float>{1, -1} : std::vector<float>{0}) {
    const vec3 a = !w ? vec3{one ? L_ : -E - .3f, RAIL_BED, 0} : w > 0 ? vec3{E - .3f, RAIL_BED, 0} : vec3{L_, RAIL_BED, 0}, b = !w ? vec3{E + .3f, RAIL_BED, 0} : w > 0 ? vec3{R_, RAIL_BED, 0} : vec3{-E + .3f, RAIL_BED, 0};
    sheet(all, a, b, true, look ? tiles(TI_BITUME, 0x575047, .95f) : tiles(TI_BORE, 0x3a342d, .95f));  // under the lamps of a hall the stones are grey with dust, and the sleepers paler still
    floor(rough, {a.x, 0}, {b.x, 0}, RAIL_BED, s.air == 6 ? .3f : .45f, SF_CONCRETE);
  }
  if (s.form == 3) {  // the only track there is lies on the right of the axis
    Cuts c = all;
    for (auto &e : c) e.p += e.r * G, e.g = 0;
    track(c, c, false);
  } else if (look && !l.car.tyres && fine) {  // of its sleepers one sees the tops only
    track(all, {all[0]}, true, 0, true);
    const int n = (int)roundf(2 * half / .9f);
    for (int i = 0; i < n; i++) {
      const WayCut c = cut((i + .5f) / n);
      const vec3 f = c.ahead() * .12f, r = c.r * 1.18f;
      for (float e : {-G, G}) Dig::face(m, at(c, e, -.21f) - f - r, at(c, e, -.21f) + f - r, at(c, e, -.21f) + f + r, at(c, e, -.21f) - f + r, {0, 1, 0}, tiles(TI_PLASTER, 0x7a7265, .9f));
    }
  } else
    track(all, all, true);
  // ---- platforms ----
  auto holes = [&](HallDoor::Kind kind, float w) {
    std::vector<const HallDoor *> o;
    for (auto &d : doors)
      if (d.kind == kind && (isle || (d.v0 + d.v1) * w >= 0)) o.push_back(&d);
    return o;
  };
  Cuts lips[2];  // the edges as they are laid
  for (float w : sides) {
    const float in = isle ? -w : w, F = isle ? 0 : twin || (wide && w < 0) ? w * shape.E2 : w > 0 ? R_ : L_;
    const auto down = holes(HallDoor::DOWN, w);
    std::vector<float> cutU{-half, half};
    for (auto *d : down) cutU.push_back(d->u0), cutU.push_back(d->u1);
    std::sort(cutU.begin(), cutU.end());
    const Cuts rim = lips[w < 0] = edgeCuts(-half, half, w, .02f), rimRough = edgeCuts(-half, half, w, .06f);
    sheet(rim, {0, UP, w}, {in * .42f, UP, w}, true, kit.edge);
    if (look) {
      laid(m, hallSkin('s', 0).k, [&] { sheet(rim, {in * .46f, UP + .004f, w}, {in * .88f, UP + .004f, w}, true, kit.band); });
      if (look->floor == 'y' || look->floor == 'b') sheet(rim, {in * .92f, UP + .004f, w}, {in * 1.02f, UP + .004f, w}, true, S(0xd8ad3c, M_PLAIN, .6f));
    } else
      sheet(rim, {in * .46f, UP + .004f, w}, {in * .60f, UP + .004f, w}, true, kit.band);
    sweep(rim, {{0, RAIL_BED, w}, {0, UP, w}}, {-in * 5, 0, w}, false, kit.bed);
    if (fine) sweep(rim, {{-in * .05f, UP - .10f, w}, {-in * .05f, UP - .02f, w}, {0, UP - .02f, w}}, {-in * 5, 3, w}, false, S(0x2a2a2c, M_RUBBER, .8f));
    for (size_t i = 0; i + 1 < cutU.size(); i++) {
      const float a = cutU[i], b = cutU[i + 1], mid = (a + b) * .5f;
      if (b - a < .05f) continue;
      const HallDoor *h = nullptr;
      for (auto *d : down)
        if (mid > std::min(d->u0, d->u1) && mid < std::max(d->u0, d->u1)) h = d;
      const Cuts c = edgeCuts(a, b, w, .02f), r = edgeCuts(a, b, w, .06f);
      const vec2 e{0, w}, f{F, 0};
      auto lay = [&](vec3 p, vec3 q_, vec2 x, vec2 y) {  // seen, and trodden on
        laid(m, kit.slab, [&] { sheet(c, p, q_, true, kit.floor); });
        const bool turn = w * in < 0;
        const float thick = s.air == 6 || !down.empty() ? THICK - UP : THICK;  // counted from the rails. On a viaduct stairs pass close below it, and where they go down through it heads would meet more than one sees
        (w > 0) != turn ? floor(r, x, y, UP, thick, SF_CONCRETE) : floor(r, y, x, UP, thick, SF_CONCRETE);
      };
      if (!h) lay({in * .42f, UP, w}, {F, UP, 0}, e, f);
      else {
        const float n = in > 0 ? h->v0 : h->v1, o = in > 0 ? h->v1 : h->v0;  // the near side of the hole and the far one
        lay({in * .42f, UP, w}, {n, UP, 0}, e, {n, 0});
        if (fabsf(F - o) > .02f) lay({o, UP, 0}, {F, UP, 0}, {o, 0}, f);
        const Finish par = S(0xd9d6cc, M_PLAIN, .4f);
        for (float v : {n - in * .06f, o + in * .06f}) {
          if (fabsf(F - v) < .5f) continue;
          bar(c, v, 0, UP - THICK, UP + 1.0f, .06f, par);
          wall(r, {v - in * .06f, 0}, in, .12f, UP - THICK, UP + 1.0f, SF_CONCRETE);
          const WayCut e = cut(part(h->u0));  // its end beside the first step
          Dig::face(m, at(e, v - .06f, UP), at(e, v + .06f, UP), at(e, v + .06f, UP + 1.0f), at(e, v - .06f, UP + 1.0f), e.ahead() * -sgn(h->u1 - h->u0), par);
        }
        const float g = sgn(h->u1 - h->u0);
        const WayCut x = cut(part(h->u1));
        if (fabsf(h->u1) < half - .5f) {  // and across its far end, where the stairs have passed below the floor
          Dig d(k, x.p + vec3{0, UP, 0}, atan2f(-x.r.x, x.r.z));
          d.block({0, -THICK, n - in * .12f}, {g * .12f, 1.0f, o}, par);
          if (fine) d.hard({0, -THICK, n - in * .12f}, {g * .12f, 1.0f, o}, SF_CONCRETE);
        }
      }
    }
    if (twin || (wide && w < 0)) {  // the other side of the island, and a track on which nothing runs behind it
      const float O = w * shape.E2, T = w * HallShape::TRACK2;
      sheet(all, {O - w * .42f, UP + .003f, 0}, {O, UP + .003f, 0}, true, kit.edge);
      sweep(all, {{O, RAIL_BED, 0}, {O, UP, 0}}, {w * 99, 0, 0}, false, kit.bed);
      sheet(all, {O - w * .3f, RAIL_BED, 0}, {w > 0 ? R_ : L_, RAIL_BED, 0}, true, tiles(TI_BITUME, 0x575047, .95f));
      for (float x : {-.72f, .72f}) bar(all, T + x, 0, -.20f, 0, .035f, tiles(TI_STEEL, 0x8a7a6c, .5f));
      if (fine) {
        bar(all, T - w * 1.16f, 0, -.12f, .04f, .05f, tiles(TI_STEEL, 0x4c4640, .6f));
        for (float x = -half + 1; x < half; x += 4) {
          const WayCut c = cut(part(x));
          const vec3 f = c.ahead() * .12f, r = c.r * 1.18f, p = at(c, T, -.21f);
          Dig::face(m, p - f - r, p + f - r, p + f + r, p - f + r, {0, 1, 0}, tiles(TI_PLASTER, 0x7a7265, .9f));
        }
        w > 0 ? floor(rough, {O - .3f, 0}, {R_, 0}, RAIL_BED, .45f, SF_CONCRETE) : floor(rough, {L_, 0}, {O + .3f, 0}, RAIL_BED, .45f, SF_CONCRETE);
        wall(rough, {O, 0}, -w, .4f, RAIL_BED - .3f, UP - .02f, SF_CONCRETE);
      }
    }
    if (fine)  // the front of the platform: whoever falls down stands before a wall
      for (size_t i = 0; i + 1 < rimRough.size(); i++) wall({rimRough[i], rimRough[i + 1]}, {0, w}, in, .4f, RAIL_BED - .3f, UP - .02f, SF_CONCRETE);
    if (gateRow(stn, (int)w)) {
      gateLine(k, stn, (int)w, fine);
      if (fine && s.bend != 0) sheet(rim, {in * .02f, UP + .006f, w}, {in * .05f, UP + .006f, w}, true, S(0x4f86ff, M_GLOW, .4f, .14f));  // where the cars leave a gap a blue line shows it
    }
  }

  // ---- in the open: walls at the back, roofs on posts ----
  auto here = [&](float u) {  // a frame of its own for all that is straight and short: along, up from the platforms, across
    const WayCut c = cut(part(u));
    return Dig(k, c.p + vec3{0, UP, 0}, atan2f(-c.r.x, c.r.z));
  };
  auto shut = [&](float a, float b, float w) {  // is there a door in that wall, or a hole before it?
    for (auto &d : doors) {
      const bool side = d.kind == (w > 0 ? HallDoor::RIGHT : HallDoor::LEFT), hole = (d.kind == HallDoor::DOWN || d.kind == HallDoor::UP) && (isle || (d.v0 + d.v1) * w > 0);
      if ((side || hole) && std::max(d.u0, d.u1) > a - .3f && std::min(d.u0, d.u1) < b + .3f) return true;
    }
    return false;
  };
  if (shape.sky) {
    skyHall(*look, shape, stn);
    if (!fine) return;
  } else if (s.air) {
    // The stone parapet round a cutting, but for the side that is the wall below: a, b: its upper edge there; out: to the side of the street.
    auto parapet = [&](vec3 a, vec3 b, vec3 out) {
      const vec3 o = norm(flat(out)) * .38f, dn{0, -1.5f, 0}, lip = o * .13f, rise{0, .09f, 0};
      const Finish stone = S(0x9a917f, M_STONE, .88f, 0, .7f), cap = S(0xb3aa98, M_STONE, .8f, 0, .4f);
      Dig::face(m, a + dn + o, b + dn + o, b + o, a + o, o, stone);
      Dig::face(m, a - lip + rise, b - lip + rise, b + o + lip + rise, a + o + lip + rise, {0, 1, 0}, cap);
      Dig::face(m, a + o + lip, b + o + lip, b + o + lip + rise, a + o + lip + rise, o, cap), Dig::face(m, a - lip, b - lip, b - lip + rise, a - lip + rise, o * -1.f, cap);
      if (!fine) return;
      const vec3 d = b - a;
      k.solid(SOL_BOX, (a + b + o) * .5f, {len(flat(d)) * .5f + .05f, 0, .19f}, atan2f(d.z, d.x), std::min(a.y, b.y) - 2, std::max(a.y, b.y) + .09f, std::max(a.y, b.y) + .09f, SF_CONCRETE);
    };
    // Where two of them meet: a pier of the same stone, a little higher. u: along the hall, w: the side, to: 1 when it stands ahead of that place, -1 behind it.
    auto pier = [&](float u, float w, float to) {
      const WayCut c = cut(part(u));
      const vec3 p = at(c, (w > 0 ? R_ : L_) + w * .44f, 0) + c.ahead() * (to * .25f), f = c.ahead() * .27f, r = c.r * .27f;
      const float land = terrainY(p.x, p.z), top = land + 1.24f;
      if (land - c.p.y <= UP + .5f) return;
      const Finish stone = S(0x9a917f, M_STONE, .88f, 0, .7f), cap = S(0xb3aa98, M_STONE, .8f, 0, .4f);
      auto block = [&](float k_, float y0, float y1, const Finish &s_) {
        const vec3 F = f * k_, R = r * k_;
        const vec3 q_[] = {p - F - R, p + F - R, p + F + R, p - F + R};
        for (int i = 0; i < 4; i++) {
          const vec3 a = q_[i], b = q_[(i + 1) & 3];
          Dig::face(m, {a.x, y0, a.z}, {b.x, y0, b.z}, {b.x, y1, b.z}, {a.x, y1, a.z}, (a + b) * .5f - p, s_);
        }
        Dig::face(m, {q_[0].x, y1, q_[0].z}, {q_[1].x, y1, q_[1].z}, {q_[2].x, y1, q_[2].z}, {q_[3].x, y1, q_[3].z}, {0, 1, 0}, s_);
      };
      block(1, land - .8f, top, stone), block(1.22f, top, top + .12f, cap);
      if (fine) k.solid(SOL_BOX, p, {.27f, 0, .27f}, atan2f(f.z, f.x), land - 1.2f, top + .12f, top + .12f, SF_CONCRETE);
    };
    const Finish iron = look ? S(look->beam, M_PLAIN, .22f) : S(0x6d8076, M_METAL, .5f, 0, .3f), pane = S(0xb8ccca, M_PANE, .1f, 0, .05f), roof = S(0x8f979a, M_CORRUGATE, .5f), brick = tiles(TI_BEVEL, 0xe9e4d6, .14f), wood = S(look ? look->arch : 0xd8d2c2, M_PLAIN, .6f);
    for (float w : {1.f, -1.f}) {
      const float V = w > 0 ? R_ : L_;
      const bool whole = look && strchr(look->side[w < 0], 'M');  // a wall up to the roof, for a picture
      std::vector<float> u{-half, half};
      for (auto &d : doors)
        if (d.kind == (w > 0 ? HallDoor::RIGHT : HallDoor::LEFT)) u.push_back(d.u0), u.push_back(d.u1);
      std::sort(u.begin(), u.end());
      const float foot = platform(w) ? UP : RAIL_BED;
      wallOf(w, u, {{V, 0}, {V, whole ? 3.58f : air0}});
      for (size_t i = 0; i + 1 < u.size(); i += 2) {
        const Cuts c = along(u[i], u[i + 1]), r = along(u[i], u[i + 1], .06f, 12);
        for (float e : {-1.f, 1.f}) laid(m, whole && e < 0 ? laid_ : vec2{1, 1}, [&] { sweep(c, {{V + (e > 0 ? .16f : 0) * w, foot - .4f, 0}, {V + (e > 0 ? .16f : 0) * w, UP + (whole ? 3.58f : 1.15f), 0}}, {V + e * w * 9, 1, 0}, false, whole && e < 0 ? kit.wall : brick); });
        if (!whole) bar(c, V + w * .08f, 0, UP + 1.15f, UP + 1.22f, .10f, iron), bar(c, V + w * .08f, 0, UP + air0, UP + air0 + .10f, .07f, iron, true);
        wall(r, {V, 0}, w, s.air == 9 ? .75f : .2f, foot - .5f, UP + air0, SF_BRICK);
        if (fine && !whole) {
          MB g(&k.glass);
          std::swap(m.out, g.out);
          for (float e : {-1.f, 1.f}) sweep(c, {{V + w * .08f, UP + 1.2f, 0}, {V + w * .08f, UP + air0, 0}}, {V + e * w * 9, 1, 0}, false, pane);
          std::swap(m.out, g.out);
        }
      }
      if (s.air == 9) {  // sunk into the ground: a bank of stone up to the street, and through it the passages behind the doors
        const Finish stone = S(0x9a917f, M_STONE, .88f, 0, .7f);
        const float ROOF = UP + 3.48f;
        auto spotAt = [&](float x) { return at(cut(part(x)), V + w * .25f, 0); };
        auto wet = [&](float x) { const vec3 p = spotAt(x); return paris().zone(p.x, p.z) <= Paris::QUAYSIDE; };
        // Over an arm of water the wall goes on straight from bank to bank, on the roof: below it one looks out from the platform
        auto brink = [&](float x) {
          const vec3 p = spotAt(x);
          if (!wet(x)) return std::max(terrainY(p.x, p.z), p.y);
          float d[2] = {}, y[2] = {};
          for (int e = 0; e < 2; e++)
            for (float o = .25f; o < 16 && !d[e]; o += .25f)
              if (const float v = x + (e ? o : -o); fabsf(v) < half && !wet(v)) y[e] = terrainY(spotAt(v).x, spotAt(v).z), d[e] = o;
          return d[0] && d[1] ? lerp(y[0], y[1], d[0] / (d[0] + d[1])) : p.y;
        };
        for (size_t j = 0; j + 1 < u.size(); j++) {
          std::vector<float> x{u[j], u[j + 1]};
          for (float v = u[j] + .25f; v < u[j + 1]; v += .25f)
            if (wet(v) != wet(v - .25f)) {
              float a = v - .25f, b = v;
              for (int k = 0; k < 7; k++) (wet((a + b) * .5f) == wet(a) ? a : b) = (a + b) * .5f;
              x.push_back(b);
            }
          for (float e : s.lid)
            if (e > u[j] + .05f && e < u[j + 1] - .05f) x.push_back(e);
          std::sort(x.begin(), x.end());
          for (size_t n = 0; n + 1 < x.size(); n++) {
            const float mid = (x[n] + x[n + 1]) * .5f;
            const bool lid = mid > s.lid[0] && mid < s.lid[1];
            if (x[n + 1] - x[n] < .02f) continue;
            const Cuts c = along(x[n], x[n + 1], .06f, 6);
            const bool water = wet(mid);
            const float Y0 = brink(lerp(x[n], x[n + 1], .02f)), Y1 = brink(lerp(x[n], x[n + 1], .98f));
            for (size_t i = 0; i + 1 < c.size(); i++) {
              const float from = j & 1 ? UP + HallDoor::H : 0;
              const vec3 a = at(c[i], V + w * .25f, 0), b = at(c[i + 1], V + w * .25f, 0);
              const float y0 = water || !i ? lerp(Y0, Y1, (float)i / (c.size() - 1)) : std::max(terrainY(a.x, a.z), a.y), y1 = water || i + 2 == c.size() ? lerp(Y0, Y1, (i + 1.f) / (c.size() - 1)) : std::max(terrainY(b.x, b.z), b.y);  // at its ends the land as it is just before them: the next step may be the water
              if (water && !lid && y0 - a.y > ROOF && y1 - b.y > ROOF) {
                const vec3 o = c[i].r * (w * .38f), r{0, ROOF, 0};
                Dig::face(m, a + r, b + r, {b.x, y1 + 1, b.z}, {a.x, y0 + 1, a.z}, c[i].r * -w, stone);
                Dig::face(m, a + o + r, b + o + r, vec3{b.x, y1 - .4f, b.z} + o, vec3{a.x, y0 - .4f, a.z} + o, c[i].r * w, stone);
                Dig::face(m, a + r, b + r, b + o + r, a + o + r, {0, -1, 0}, stone);
                parapet({a.x, y0 + 1, a.z}, {b.x, y1 + 1, b.z}, c[i].r * w);
                continue;
              }
              if (y0 - a.y <= UP + .5f && y1 - b.y <= UP + .5f) continue;
              if (lid) {
                Dig::face(m, a + vec3{0, from, 0}, b + vec3{0, from, 0}, {b.x, y1 - .3f, b.z}, {a.x, y0 - .3f, a.z}, c[i].r * -w, stone);
                continue;
              }
              Dig::face(m, a + vec3{0, from, 0}, b + vec3{0, from, 0}, {b.x, y1 + 1, b.z}, {a.x, y0 + 1, a.z}, c[i].r * -w, stone);
              parapet({a.x, y0 + 1, a.z}, {b.x, y1 + 1, b.z}, c[i].r * w);
            }
          }
        }
        for (auto &d : doors) {
          if (d.kind != (w > 0 ? HallDoor::RIGHT : HallDoor::LEFT)) continue;
          const Cuts c = along(d.u0, d.u1), r = along(d.u0, d.u1, .06f);
          const float O = d.v0, O_ = O + w * .04f;  // where the way begins: its face is flat, the wall is round
          laid(m, kit.slab, [&] { sheet(c, {V - w * .05f, UP - .004f, 0}, {O_, UP - .004f, 0}, true, kit.floor); });
          sheet(c, {whole ? V : V + w * .16f, UP + HallDoor::H, 0}, {O_, UP + HallDoor::H, 0}, false, kit.trim);
          if (whole) laid(m, laid_, [&] { sweep(c, {{V, UP + HallDoor::H, 0}, {V, UP + 3.58f, 0}}, {V - w * 9, 1, 0}, false, kit.wall); });
          if (fine) w > 0 ? floor(r, {V, 0}, {O, 0}, UP, THICK, SF_CONCRETE) : floor(r, {O, 0}, {V, 0}, UP, THICK, SF_CONCRETE);
          for (float e : {-1.f, 1.f}) {
            const WayCut x = cut(part(e > 0 ? d.u1 : d.u0));
            Dig::face(m, at(x, V, UP - .02f), at(x, O_, UP - .02f), at(x, O_, UP + HallDoor::H), at(x, V, UP + HallDoor::H), x.ahead() * -e, kit.trim);
          }
        }
      }
      if (!platform(w)) continue;
      const float r0 = w * (E + .35f), y0 = 3.55f, y1 = 4.05f;  // the roof falls towards the back
      for (bool up : {true, false}) sweep(all, {{r0, UP + y1, 0}, {V + w * .5f, UP + y0, 0}}, {r0, up ? 99.f : -99.f, 0}, false, up ? roof : wood);
      bar(all, r0, 0, UP + y1 - .16f, UP + y1 + .03f, .05f, iron, true);
      if (s.air == 9) roofed(rough, r0, UP + y1, V + w * .5f, UP + y0);
      for (float x = -half + 3.75f; x < half; x += 7.5f) {
        Dig d = here(x);
        d.m.st = iron;
        d.m.cyl({0, 1.15f, V - w * .02f}, {0, y0, V - w * .02f}, .07f, .07f, 8, false);
        Kit::strut(d.m, {0, y0 - .03f, V}, {0, y1 - .06f, r0}, .10f, .14f);
        Kit::strut(d.m, {0, 2.6f, V - w * .05f}, {0, y0 + .12f, V - w * 1.4f}, .07f, .07f);
      }
    }
    if (isle) {  // one roof in the middle
      for (bool up : {true, false}) sweep(all, {{E - .5f, UP + 3.9f, 0}, {0, UP + 3.6f, 0}, {-E + .5f, UP + 3.9f, 0}}, {0, up ? 99.f : -99.f, 0}, false, up ? roof : wood);
      for (float x = -half + 3.75f; x < half; x += 7.5f)
        if (!shut(x - 1, x + 1, 1)) here(x).both({-.09f, 0, -.09f}, {.09f, 3.6f, .09f}, iron, SF_METAL);
    }
    for (float g : {-1.f, 1.f})  // and across their ends
      for (float w : isle ? std::vector<float>{0} : sides) {
        std::vector<float> v{w ? w * E : -E, w ? w * R_ : E};
        for (auto &d : doors)
          if (d.kind == (g > 0 ? HallDoor::FAR_ : HallDoor::NEAR) && (d.v0 + d.v1) * w >= 0) v.push_back(d.v0), v.push_back(d.v1);
        std::sort(v.begin(), v.end());
        Dig d = here(g * half);
        for (size_t i = 0; i + 1 < v.size(); i += 2) {
          if (v[i + 1] - v[i] < .05f) continue;
          d.block({-g * .16f, -THICK, v[i]}, {0, 1.15f, v[i + 1]}, brick);
          for (float y : {1.15f, 1.55f, 1.95f, 2.4f}) d.block({-g * .11f, y, v[i]}, {-g * .05f, y + .06f, v[i + 1]}, iron);
          if (fine) d.hard({-g * .16f, -THICK, v[i]}, {0, air0, v[i + 1]}, SF_BRICK);
        }
      }
    if (s.air == 9)  // and behind them the ground, from beside the tracks to the banks: a wall of stone up to the street
      for (float g : {-1.f, 1.f}) {
        const Finish stone = S(0x9a917f, M_STONE, .88f, 0, .7f);
        const WayCut c = cut(part(g * half));
        const float in = c.g * .5f + tube.side + .30f;
        auto spot = [&](float v, float y) { return c.p + c.r * v + c.ahead() * (g * .06f) + vec3{0, y, 0}; };
        for (float w : {-1.f, 1.f}) {
          std::vector<float> v{in, std::max(in, w > 0 ? R_ : -L_) + .30f};
          for (float x = in + 1; x < v[1] - .5f; x += 1) v.push_back(x);
          for (auto &q : doors)
            if (q.kind == (g > 0 ? HallDoor::FAR_ : HallDoor::NEAR))
              for (float x : {q.v0 * w, q.v1 * w})
                if (x > in && x < v[1]) v.push_back(x);
          std::sort(v.begin(), v.end());
          for (size_t i = 0; i + 1 < v.size(); i++) {
            if (v[i + 1] - v[i] < .01f) continue;
            const float mid = (v[i] + v[i + 1]) * .5f * w;
            float foot = -.6f;
            for (auto &q : doors)
              if (q.kind == (g > 0 ? HallDoor::FAR_ : HallDoor::NEAR) && mid > std::min(q.v0, q.v1) && mid < std::max(q.v0, q.v1)) foot = UP + HallDoor::H;
            float top_[2];
            const bool lid = s.lid[0] < s.lid[1] && s.lid[g > 0] * g > half - .1f;
            for (int k = 0; k < 2; k++) {
              const vec3 o = spot(v[i + k] * w, 0) + c.ahead() * (g * .5f);
              top_[k] = terrainY(o.x, o.z) - c.p.y + (lid ? -.3f : 1.f);
            }
            if (std::max(top_[0], top_[1]) < UP + 1.4f) continue;
            const vec3 a = spot(v[i] * w, foot), b = spot(v[i + 1] * w, foot), b1 = spot(v[i + 1] * w, std::max(foot, top_[1])), a1 = spot(v[i] * w, std::max(foot, top_[0]));
            Dig::face(m, a, b, b1, a1, c.ahead() * -g, stone);
            if (!lid) parapet(a1, b1, c.ahead() * g);
          }
        }
      }
    if (s.air == 9)
      for (int e = 0; e < 2; e++) {
        const float g = e ? 1.f : -1.f, l = s.lid[e];
        const bool lid = s.lid[0] < s.lid[1], shut_ = lid && l * g > half - .1f;
        for (float w : {-1.f, 1.f}) {
          if (!shut_) pier(g * half, w, g);
          if (lid && !(fabsf(s.lid[e]) > half - .1f)) pier(s.lid[e], w, -g);
        }
      }
    if (s.lid[0] < s.lid[1]) {  // the bridge of the street over it: girders of iron across, a floor of concrete on them
      const Finish under = S(0x8e8a80, M_PLAIN, .9f, 0, .3f), iron = S(0x6d8076, M_METAL, .5f, 0, .3f);
      const int n = std::max(1, (int)roundf((s.lid[1] - s.lid[0]) / 3)), M = 4;
      const float a_ = L_ - .25f, b_ = R_ + .25f, DEEP = .55f;
      auto low = [&](const WayCut &c, float v, float d) { const vec3 p = at(c, v, 0); return vec3{p.x, terrainY(p.x, p.z) - d, p.z}; };
      for (int i = 0; i < n; i++) {
        const WayCut c = cut(part(lerp(s.lid[0], s.lid[1], (float)i / n))), e = cut(part(lerp(s.lid[0], s.lid[1], (i + 1.f) / n)));
        for (int j = 0; j < M; j++) {
          const float p = lerp(a_, b_, (float)j / M), q_ = lerp(a_, b_, (j + 1.f) / M);
          Dig::face(m, low(c, p, DEEP), low(c, q_, DEEP), low(e, q_, DEEP), low(e, p, DEEP), {0, -1, 0}, under);
        }
      }
      for (int i = 0; i <= n; i++) {
        const WayCut c = cut(part(clampf(lerp(s.lid[0], s.lid[1], (float)i / n), s.lid[0] + .2f, s.lid[1] - .2f)));
        const vec3 f = c.ahead() * .14f;
        for (int j = 0; j < M; j++) {
          const vec3 p = low(c, lerp(a_, b_, (float)j / M), 0), q_ = low(c, lerp(a_, b_, (j + 1.f) / M), 0), t{0, -DEEP + .05f, 0}, d{0, -DEEP - .45f, 0};
          for (float e : {-1.f, 1.f}) Dig::face(m, p + f * e + d, q_ + f * e + d, q_ + f * e + t, p + f * e + t, f * e, iron);
          Dig::face(m, p - f + d, q_ - f + d, q_ + f + d, p + f + d, {0, -1, 0}, iron);
        }
      }
      for (int e = 0; e < 2; e++) {  // where it ends over the tracks: its edge, and the parapet on that
        if (fabsf(s.lid[e]) > half - .1f) continue;
        const WayCut c = cut(part(s.lid[e]));
        const vec3 out = c.ahead() * (e ? 1.f : -1.f);
        for (int j = 0; j < M; j++) {
          const vec3 p = low(c, lerp(a_, b_, (float)j / M), 0) + out * .03f, q_ = low(c, lerp(a_, b_, (j + 1.f) / M), 0) + out * .03f;
          const vec3 up{0, 1, 0}, d{0, -DEEP - .5f, 0};
          Dig::face(m, p + d, q_ + d, q_, p, out, iron);
          Dig::face(m, p, q_, q_ + up, p + up, out, S(0x9a917f, M_STONE, .88f, 0, .7f));
          parapet(p + up, q_ + up, out * -1.f);
        }
      }
    }
    if (s.air == 6) deck(all, rough, R_ + .35f, 0, RAIL_BED - .02f, false);
    if (!fine) return;
  }

  // ---- below ground: the vault and the walls at the ends ----
  std::vector<vec4> roof;  // where stairs pass through it: from u to u, from v to v
  struct Lintel {
    float u, v, y;  // where their own vault begins: along, its middle across, the steps there above the platforms
    const HallDoor *d;
  };
  std::vector<Lintel> lintel;
  if (!s.air) {
    auto foot0 = [&](float w) { return platform(w) ? UP : RAIL_BED; };
    const ModernHall *mod = shape.mod;
    const float a0 = upright ? 0 : kit.flat ? -atanf(SP / RISE) : -asinf(SP / RISE), aDoor = kit.flat ? atanf((HallDoor::H - SP) / RISE) : asinf(clampf((HallDoor::H - SP) / RISE, -1, 1));
    auto over = [&](float v) { return kit.flat ? atan2f(1, (v - C) / W) : acosf(clampf((v - C) / W, -1, 1)); };  // the angle of what is above a place on the floor
    const float paint = look && strchr("PU", look->vault) ? look->paint : 0;
    std::vector<float> ang;  // where the vault is cut lengthwise: the same along the whole hall, so that no cracks open beside doors
    auto vault = [&](const Cuts &c, float from, float to, bool footR, bool footL) {  // between two angles, 0 is the right side
      if (mod) return;  // HallModern puts it up, all of it at once
      std::vector<vec3> p;
      if (footR && upright) p.push_back({R_, UP, 0});
      if (footR && !platform(1)) p.insert(p.begin(), {R_, RAIL_BED, 0});
      for (float a : ang)
        if (a > from - 1e-4f && a < to + 1e-4f) {
          const float k_ = kit.flat ? 1 / std::max(fabsf(cosf(a)), sinf(a)) : 1;  // the same lines drawn on a box
          p.push_back({C + W * cosf(a) * k_, UP + SP + RISE * sinf(a) * k_, 0});
        }
      if (footL && upright) p.push_back({L_, UP, 0});
      if (footL && !platform(-1)) p.push_back({L_, RAIL_BED, 0});
      if (paint > 0) {  // tiles up to there, above it paint
        const float y = UP + paint - .001f;
        std::vector<vec3> a, b, e;
        for (auto &q : p) {
          if (q.y >= y) b.push_back(q);
          if (q.y < y + .002f) (q.x > C ? a : e).push_back(q);
        }
        if (a.size() > 1) sweep(c, a, {C, UP + SP, 0}, false, kit.wall, true);
        if (e.size() > 1) sweep(c, e, {C, UP + SP, 0}, false, kit.wall, true);
        if (b.size() > 1 && !(fine && look->lamp == 'm')) {  // under blue light HallDress::coloured puts it up
          const HallSkin s_ = hallSkin(look->tile == 'c' ? 'v' : strchr(look->has, 'f') ? 'c' : 'p', look->arch ? look->arch : 0xf1eee6, look->worn);  // over walls of metal it is of panels, beside a canopy of slats
          laid(m, s_.k, [&] { sweep(c, b, {C, UP + SP, 0}, false, s_.f, true); });
        }
        return;
      }
      laid(m, laid_, [&] { sweep(c, p, {C, UP + SP, 0}, false, kit.wall, !kit.flat); });
    };
    std::vector<float> u{-half, half};
    std::vector<vec3> arches;  // from u to u, and in which wall: openings of passages that are shut, see HallDress::arched
    for (int e = 0; e < 2 && fine && look && paint > 0 && !twin; e++)
      for (auto &p : hallSet(stn).side[e])
        for (float x : {-1.f, 1.f})
          if (const float mid = p.u + x * (ARCH_WIDE + ARCH_PIER) * .5f; p.what == 'a') arches.push_back({mid - ARCH_WIDE * .5f, mid + ARCH_WIDE * .5f, e ? -1.f : 1.f}), u.push_back(arches.back().x), u.push_back(arches.back().y);
    const float aArch = paint > 0 ? asinf((paint - SP) / RISE) : 0;
    for (auto &d : doors) {
      if (d.kind == HallDoor::RIGHT || d.kind == HallDoor::LEFT) u.push_back(d.u0), u.push_back(d.u1);
      if (d.kind != HallDoor::UP) continue;
      const float vm = std::max(fabsf(d.v0 - C), fabsf(d.v1 - C)) + C;
      float x = d.u0 + (d.u1 - d.u0) * clampf((top(vm) - HallDoor::H) / std::max(.1f, d.y), 0, 1);
      const RoomGraph &rooms = roomGraph();
      for (auto &g : rooms.gap[d.way])
        if (g.kind == RoomGraph::Gap::FREE) {
          const vec3 p = rooms.onWay(d.way, g.s0 < .01f ? g.s1 : g.s0);
          const vec2 l = MetroMap::local(s, p.x, p.z);
          if (fabsf(l.x) >= half - END || p.y < s.y) continue;
          x = l.x;
          lintel.push_back({l.x, l.y, p.y - s.y, &d});
        }
      roof.push_back({std::min(x, d.u1), std::max(x, d.u1), d.v0, d.v1});
      u.push_back(x);
    }
    const size_t stairs = roof.size();
    if (shape.well < half) roof.push_back({shape.well, half, L_, R_}), u.push_back(shape.well), HallDress(*this, *look, shape, stn).well(fine);
    std::sort(u.begin(), u.end());
    for (int i = 0; i <= 24; i++) ang.push_back(lerp(a0, PI - a0, i / 24.f));
    if (kit.flat) ang = {a0, PI / 4, PI * 3 / 4, PI - a0};
    if (paint > 0) {  // it is cut where the paint begins
      const float a = asinf((paint - SP) / RISE);
      ang.push_back(a), ang.push_back(PI - a);
    }
    if (twin || split) {  // a vault over either half, down to the wall between them
      const float to = PI - acosf(C / W);
      std::vector<float> a_;
      for (int i = 0; i <= 22; i++) a_.push_back(lerp(a0, to, i / 22.f));
      if (paint > 0) a_.push_back(asinf((paint - SP) / RISE)), a_.push_back(PI - a_.back()), std::sort(a_.begin(), a_.end());
      for (float w : {1.f, -1.f}) {
        std::vector<vec3> p;
        if (twin) p.push_back({w * R_, RAIL_BED, 0});
        for (float a : a_) p.push_back({w * (C + W * cosf(a)), UP + SP + RISE * sinf(a), 0});
        p.back().x = 0;
        std::vector<std::vector<vec3>> run{p};
        if (shape.eave > 0) {  // the wall and the ceiling of the track there, the step up from it, and the vault
          const float y = UP + shape.eave, x0 = w * shape.out(shape.eave), x1 = w * HallShape::BROW, y1 = UP + SP + RISE * sqrtf(1 - x1 * x1 / (W * W));
          run = {{}, {{x0, y, 0}, {x1, y, 0}}, {{x1, y, 0}, {x1, y1, 0}}, {{x1, y1, 0}}};
          for (vec3 q_ : p)
            if (q_.y < y - .01f && fabsf(q_.x) > HallShape::BROW) run[0].push_back(q_);
            else if (fabsf(q_.x) < HallShape::BROW - .01f) run[3].push_back(q_);
          run[0].push_back({x0, y, 0});
        }
        std::vector<vec2> corner;
        for (size_t i = twin; i < p.size() && (!i || p[i].y > p[i - 1].y); i++) corner.push_back({p[i].x, p[i].y - UP});
        wallOf(w, {-half, half}, corner);
        if (paint > 0) {  // tiles on its flanks, and smooth along its crown
          std::vector<vec3> part_[3];
          for (size_t i = 0; i < p.size(); i++) {
            const bool up = p[i].y > UP + paint - .002f;
            const int q_ = up ? 1 : fabsf(p[i].x) > C ? 0 : 2;
            if (i && !up && p[i - 1].y > UP + paint - .002f) part_[2].push_back(p[i - 1]);
            if (up && part_[1].empty()) part_[0].push_back(p[i]);
            part_[q_].push_back(p[i]);
          }
          for (int i = 0; i < 3; i++)
            if (part_[i].size() > 1) sweep(all, part_[i], {w * C, UP + SP, 0}, false, i == 1 ? hallSkin('p', look->arch ? look->arch : 0xf1eee6, look->worn).f : kit.wall, true);
        } else if (const HallLook *o = w < 0 ? hallLook(stn, true) : nullptr) {  // the left half has tiles of its own
          const HallSkin s_ = hallSkin(o->tile, o->wall, o->worn);
          laid(m, s_.k, [&] { sweep(all, p, {w * C, UP + SP, 0}, false, s_.f, true); });
        } else
          for (auto &q_ : run) laid(m, laid_, [&] { sweep(all, q_, {w * C, UP + SP, 0}, false, kit.wall, true); });
        wall(rough, {w * R_, 0}, w, .75f, (twin ? RAIL_BED : UP) - .4f, UP + 3.2f, SF_BRICK);
        if (split && look->skirt) sweep(all, {{w * R_ - w * .012f, UP, 0}, {face[w < 0].across(.15f) - w * .012f, UP + .15f, 0}}, {0, UP, 0}, false, S(look->skirt, M_PLAIN, .2f));
      }
      HallDress d(*this, *look, shape, stn);
      if (shape.eave <= 0) twin ? d.middle(fine) : d.divide(fine);
      u.clear();
    } else if (look && strchr(look->has, 'W')) HallDress(*this, *look, shape, stn).divide(fine);
    for (auto &d : doors)
      if (d.kind == HallDoor::RIGHT || d.kind == HallDoor::LEFT) ang.push_back(d.kind == HallDoor::RIGHT ? aDoor : PI - aDoor);
    for (auto &e : roof)
      for (float v : {e.z, e.w}) ang.push_back(over(v));
    std::sort(ang.begin(), ang.end());
    ang.erase(std::unique(ang.begin(), ang.end(), [](float a, float b) { return b - a < 1e-4f; }), ang.end());
    for (float w : {1.f, -1.f}) {
      if (twin || split) break;
      std::vector<vec2> corner;
      if (upright) corner.push_back({w > 0 ? R_ : L_, 0});
      if (mod && modernLevel(*mod)) {  // upright to the ceiling
        corner.push_back({w > 0 ? R_ : L_, SP}), wallOf(w, u, corner);
        continue;
      }
      for (size_t i = 0; i < ang.size(); i++) {
        const float a = w > 0 ? ang[i] : ang[ang.size() - 1 - i], k_ = kit.flat ? 1 / std::max(fabsf(cosf(a)), sinf(a)) : 1;
        if (cosf(a) * w > .05f) corner.push_back({C + W * cosf(a) * k_, SP + RISE * sinf(a) * k_});
      }
      wallOf(w, u, corner);
    }
    for (size_t i = 0; i + 1 < u.size(); i++) {
      const float mid = (u[i] + u[i + 1]) * .5f;
      if (u[i + 1] - u[i] < .02f) continue;
      const HallDoor *dr = nullptr, *dl = nullptr;
      for (auto &d : doors)
        if (mid > d.u0 && mid < d.u1) (d.kind == HallDoor::RIGHT ? dr : d.kind == HallDoor::LEFT ? dl : dr) = &d;
      if (dr && dr->kind != HallDoor::RIGHT) dr = nullptr;
      const Cuts c = along(u[i], u[i + 1]), r = along(u[i], u[i + 1], .06f);
      bool ar = false, al = false;
      for (auto &a : arches)
        if (mid > a.x && mid < a.y) (a.z > 0 ? ar : al) = true;
      const float A = dr ? aDoor : ar ? aArch : a0, B = PI - (dl ? aDoor : al ? aArch : a0);
      const vec4 *h = nullptr;
      for (auto &e : roof)
        if (mid > e.x && mid < e.y) h = &e;
      if (h) vault(c, A, over(h->w), !dr, false), vault(c, over(h->z), B, false, !dl);
      else if (look && kit.flat) {  // its ceiling hangs below: see HallDress::extras
        vault(c, A, PI / 4, !dr, false), vault(c, PI * 3 / 4, B, false, !dl);
        if (!fine) sheet(c, {L_, UP + CROWN, 0}, {R_, UP + CROWN, 0}, false, S(rgb(look->beam) * .4f + rgb(look->arch) * .5f, M_PLAIN, .7f));
      } else vault(c, A, B, !dr && !ar, !dl && !al);
      for (float w : {1.f, -1.f}) {
        if (w > 0 ? ar : al) {
          std::vector<vec2> edge;
          for (float a : ang)
            if (w > 0 ? a < aArch + 1e-4f : a > PI - aArch - 1e-4f) edge.push_back({C + W * cosf(a), SP + RISE * sinf(a)});
          std::sort(edge.begin(), edge.end(), [](vec2 a, vec2 b) { return a.y < b.y; });
          HallDress(*this, *look, shape, stn).arched(c, w, edge);
          wall(r, {w * 7.70f, 0}, w, .75f, foot0(w) - .4f, UP + 3.2f, SF_BRICK);
          w > 0 ? floor(r, {R_, 0}, {7.9f, 0}, UP, THICK, SF_CONCRETE) : floor(r, {-7.9f, 0}, {L_, 0}, UP, THICK, SF_CONCRETE);
          continue;
        }
        const HallDoor *d = w > 0 ? dr : dl;
        const float V = w > 0 ? R_ : L_, foot = platform(w) ? UP : RAIL_BED;
        if (!d) {
          if (platform(w) && (!look || (look->skirt && look->on != 't'))) sweep(c, {{V - w * .012f, UP, 0}, {face[w < 0].across(.15f) - w * .012f, UP + .15f, 0}}, {0, UP, 0}, false, look ? S(look->skirt, M_PLAIN, .2f) : S(0x4a4744, M_PLAIN, .5f));
          wall(r, {V, 0}, w, upright ? .5f : .75f, foot - .4f, UP + 3.2f, SF_BRICK);
          continue;
        }
        const float O = d->v0, y1 = HallDoor::H, O_ = O + w * .04f;  // the outer side of the wall, where the way begins. In a bend that side is round and the face of the way is flat: a little is seen to go on behind it
        laid(m, kit.slab, [&] { sheet(c, {V - w * .05f, UP - .004f, 0}, {O_, UP - .004f, 0}, true, kit.floor); });  // where the hall bends, the floor of the way reaches a little into it
        sheet(c, {wallV(w, y1), UP + y1, 0}, {O_, UP + y1, 0}, false, kit.trim);
        if (fine) w > 0 ? floor(r, {V, 0}, {O, 0}, UP, THICK, SF_CONCRETE) : floor(r, {O, 0}, {V, 0}, UP, THICK, SF_CONCRETE);
        wall(r, {wallV(w, y1), 0}, w, std::max(.05f, fabsf(O - wallV(w, y1))), UP + y1, UP + CROWN, SF_BRICK);
        std::vector<vec2> edge;  // of the vault beside it, at the very corners it is built with: between two of them it is flat, and a slit would stay open beside a round one
        if (upright) edge.push_back({V, 0});
        for (float a : ang)
          if (w > 0 ? a < aDoor + 1e-4f : a > PI - aDoor - 1e-4f) {
            const float k_ = kit.flat ? 1 / std::max(fabsf(cosf(a)), sinf(a)) : 1;
            edge.push_back({C + W * cosf(a) * k_, SP + RISE * sinf(a) * k_});
          }
        std::sort(edge.begin(), edge.end(), [](vec2 a, vec2 b) { return a.y < b.y; });
        if (!edge.empty() && fabsf(edge[0].y) < .05f) edge[0].y = -.02f;  // behind the floor, which lies a little lower than its edge
        for (float e : {-1.f, 1.f}) {  // its cheeks
          const WayCut x = cut(part(e > 0 ? d->u1 : d->u0));
          for (size_t j = 0; j + 1 < edge.size(); j++) {
            const vec2 a = edge[j], b = edge[j + 1];
            Dig::face(m, at(x, a.x, UP + a.y), at(x, O_, UP + a.y), at(x, O_, UP + b.y), at(x, b.x, UP + b.y), x.ahead() * -e, kit.trim);
          }
        }
      }
    }
    if (mod) HallModern(HallDress(*this, *look, shape, stn), *mod).build(fine, roof);
    if (fine && look && (look->lamp == 'o' || look->lamp == 'm') && look->vault != 'C')
      for (float g : sides) HallDress(*this, *look, shape, stn).coloured(g, ang);
    for (auto &e : lintel) {  // what stays open in the vault above and beside the stairs, before it is their own that one sees
      const float hw = ROOM_WAY[e.d->way].hw, g = sgn(e.d->u1 - e.d->u0);
      curtain(cut(part(e.u)), 0, e.d->v0 - .02f, e.d->v1 + .02f, {e.v - hw, e.v + hw}, [&](float mid, float v) { return vec2{UP + e.y + (fabsf(mid - e.v) < hw ? HallDoor::H - .25f : -.3f), UP + top(v) + .004f}; }, -g, kit.wall);
    }
    if (fine && !twin && !split)  // the vault as the camera feels it
      for (float w : {1.f, -1.f})
        for (auto &e : {vec2{0, .48f}, vec2{.48f, .68f}, vec2{.68f, .84f}, vec2{.84f, .98f}}) {
          const float v0 = C + w * W * e.x, v1 = C + w * W * e.y;
          bool open = false;
          for (size_t i = 0; i < stairs; i++) open |= std::max(v0, v1) > roof[i].z - .2f && std::min(v0, v1) < roof[i].w + .2f;
          if (!open) wall(mod && w < 0 && modernLeft(*mod, half) != L_ ? along(-half, GARDEN_END, .06f) : shape.well < half ? along(-half, shape.well, .06f) : rough, {v0, 0}, w, fabsf(v1 - v0), UP + top((v0 + v1) * .5f) + .05f, UP + CROWN + .35f, SF_BRICK);
        }
    for (int e = 0; e < 2; e++) {
      const float g = e ? 1.f : -1.f;
      const int o = beyond(e);
      const bool two = !isle && s.form != 3 && !(o >= 0 && RAIL_PART[o].kind == 2);
      struct Bore {
        float c, h;
      };
      std::vector<Bore> bore = two ? std::vector<Bore>{{0, G + tube.side}} : s.form == 3 ? std::vector<Bore>{{G, tube.side}} : std::vector<Bore>{{G, tube.side}, {-G, tube.side}};
      if (twin || wide)
        for (float w : twin ? std::vector<float>{1, -1} : std::vector<float>{-1}) {  // the tracks behind the islands go a few steps on into the dark, in a tunnel narrow enough to stay clear of the stairs beside it
          const float H = std::min(tube.side, HallShape::TRACK2 - shape.E2 + .15f);
          bore.push_back({w * HallShape::TRACK2, H});
          const Cuts c{cut(part(std::min(g * half, g * (half + 5)))), cut(part(std::max(g * half, g * (half + 5))))};
          std::vector<vec3> p = arch(false, RAIL_BED);
          for (auto &a : p) a.x = w * HallShape::TRACK2 + a.x * H / tube.side;
          sweep(c, p, {w * HallShape::TRACK2, 1, 0}, false, tiles(TI_BORE, BORE_COL, .92f), true);
          sheet(c, {w * (HallShape::TRACK2 - H), RAIL_BED, 0}, {w * (HallShape::TRACK2 + H), RAIL_BED, 0}, true, tiles(TI_BORE, 0x3a342d, .95f));
          Dig d(k, cut(part(g * (half + 5))).p, atan2f(-c[0].r.x, c[0].r.z));
          d.across(w * (HallShape::TRACK2 - H), w * (HallShape::TRACK2 + H), 0, RAIL_BED, tube.crown, -g, tiles(TI_BORE, 0x14110e, .95f));
        }
      const WayCut in = cut(part(g * (half - END))), end = cut(part(g * half));
      std::vector<const HallDoor *> dd;
      std::vector<float> X{mod ? modernLeft(*mod, g * half) : L_, R_, E, one ? E : -E};
      for (auto &d : doors)
        if (d.kind == (e ? HallDoor::FAR_ : HallDoor::NEAR)) dd.push_back(&d), X.push_back(d.v0), X.push_back(d.v1);
      for (auto &b : bore) Tube::corners(X, b.c, b.h);
      if (twin || wide) X.push_back(shape.E2), X.push_back(-shape.E2), X.push_back(0);
      if (shape.eave > 0)
        for (float w : {1.f, -1.f}) X.push_back(w * (HallShape::BROW - .002f)), X.push_back(w * shape.out(shape.eave));
      if (split) {
        X.push_back(0);
        for (auto &f : face)
          for (vec2 a : f.corner) X.push_back(a.x);
      } else if (!twin && !kit.flat)
        for (float a : ang)  // where the walls bulge it has their corners, or a slit stays open beside it
          if (fabsf(cosf(a)) > .9f) X.push_back(C + W * cosf(a));
      auto lim = [&](float mid, float v, bool above) {
        const bool track_ = twin ? fabsf(mid) < E || fabsf(mid) > shape.E2 : wide ? fabsf(mid) < E || mid < -shape.E2 : isle ? fabsf(mid) > E : one ? mid < E : fabsf(mid) < E;
        if (mod && mid < modernLeft(*mod, g * half)) return vec2{0, 0};  // there the wall stands nearer
        float hi = top(v), lo = track_ ? BED : (split ? fabsf(v) > R_ : fabsf(v - C) > W0) ? 2 * SP - hi : 0;
        for (auto &b : bore)
          if (fabsf(mid - b.c) < b.h) lo = std::max(lo, tube.top(std::min(b.h, fabsf(v - b.c)), b.h) - UP);
        for (auto *d : dd)
          if (mid > d->v0 && mid < d->v1) {
            if (d->y < 1) lo = std::max(lo, std::min(hi, d->y + HallDoor::H));
            else if (above) lo = std::min(hi, d->y + HallDoor::H);
            else hi = std::min(hi, d->y);
          }
        return vec2{lo + UP, std::max(lo, hi) + UP};
      };
      const HallSkin last = mod ? HallSkin{kit.wall, {.15f / mod->bay, .075f}} : look && look->ends ? hallSkin(look->ends, look->endCol ? look->endCol : look->wall) : HallSkin{kit.wall, laid_};
      const size_t first = m.out->v.size();
      laid(m, last.k, [&] {
        curtain(in, 0, twin || split ? -C - W : C - W, C + W, X, [&](float mid, float v) { return lim(mid, v, false); }, -g, last.f);
        for (auto *d : dd)
          if (d->y >= 1) curtain(in, 0, d->v0, d->v1, {}, [&](float mid, float v) { return lim(mid, v, true); }, -g, last.f);
      });
      if (mod)  // large sheets show what small tiles hide: a kilometre from the middle of the town the pieces of this wall do not agree by some centimetres where their pattern begins. Here it begins in the middle of the hall
        for (size_t i = first; i < m.out->v.size(); i++) m.out->v[i].uv = {dot(m.out->v[i].p - in.p, in.r) * last.k.x, (m.out->v[i].p.y - in.p.y - UP) * last.k.y};
      const Cuts deep{cut(part(std::min(g * half, g * (half - END)))), cut(part(std::max(g * half, g * (half - END))))};  // through the wall
      for (auto &b : bore) {
        std::vector<vec3> p = arch(false, isle || one || b.c != 0 ? RAIL_BED : UP);
        for (auto &a : p) a.x = b.c + a.x * b.h / tube.side;
        if (o >= 0 && RAIL_PART[o].kind == 2 && !two) {  // that tunnel reaches a little into the wall: the lining closes in by a finger's breadth towards it, or both would lie in one place
          auto less = [&](vec3 a) { return vec3{b.c + (a.x - b.c) * (1 - .008f / b.h), a.y > RAIL_BED + .02f ? 1 + (a.y - 1) * (1 - .008f / b.h) : a.y, 0}; };
          for (size_t j = 0; j + 1 < p.size(); j++) {
            const vec3 A = p[j], B = p[j + 1], A_ = less(A), B_ = less(B), to = in.r * (b.c - (A.x + B.x) * .5f) + vec3{0, 1 - (A.y + B.y) * .5f, 0};
            Dig::face(m, at(in, A.x, A.y), at(end, A_.x, A_.y), at(end, B_.x, B_.y), at(in, B.x, B.y), norm(to), kit.trim);
          }
        } else sweep(deep, p, {b.c, 1, 0}, false, kit.trim, true);
        if ((twin || wide) && b.c != 0) continue;
        for (float w : sides) {  // what the tunnel sees of the end of a platform
          const float a = w * E, z = b.c - (isle ? w : -w) * b.h;
          if ((isle ? (z - b.c) * w < 0 && b.c * w > 0 && w * z < E : w * z > E)) Dig::face(m, at(end, a, RAIL_BED), at(end, z, RAIL_BED), at(end, z, UP), at(end, a, UP), end.ahead() * g, kit.bed);
        }
      }
      for (auto *d : dd) {
        const float y0 = UP + d->y, y1 = UP + std::min(d->y + HallDoor::H, CROWN);
        for (float w : {-1.f, 1.f}) {
          const float v = w > 0 ? d->v1 : d->v0, h = std::min(y1, UP + top(v));
          if (h > y0) sweep(deep, {{v, y0, 0}, {v, h, 0}}, {(d->v0 + d->v1) * .5f, 0, 0}, false, kit.trim);
        }
        bool own = false;  // stairs that have their vault already before they come to the wall: a ceiling here would hang in their way
        for (auto &q : lintel) own |= q.d == d || (q.d->way == d->way && q.d->u1 * g > 0);
        if (!own) sheet(deep, {d->v0, y1, 0}, {d->v1, y1, 0}, false, kit.trim);
      }
      if (!fine) continue;
      // solid: whatever is left between the openings, and above each of them
      struct Gap {
        float a, b, lo, hi;
      };
      std::vector<Gap> gap;
      for (auto &b : bore)
        if (!(twin || wide) || b.c == 0) gap.push_back({b.c - b.h, b.c + b.h, -9, tube.crown - UP});
      for (auto *d : dd) gap.push_back({d->v0, d->v1, d->y < 1 ? -9 : d->y, d->y + HallDoor::H});
      std::sort(gap.begin(), gap.end(), [](const Gap &a, const Gap &b) { return a.a < b.a; });
      Dig d(k, end.p + vec3{0, UP, 0}, atan2f(-end.r.x, end.r.z));
      const float lo = BED - .3f, hi = CROWN + .35f;
      auto shut = [&](float a, float b) {  // beyond the brow only as high as the level ceiling: people walk above it
        const float B = shape.eave > 0 ? HallShape::BROW : 1e9f;
        if (a < -B) d.hard({-g * END, lo, a}, {0, shape.eave + .1f, std::min(b, -B)}, SF_BRICK);
        if (b > B) d.hard({-g * END, lo, std::max(a, B)}, {0, shape.eave + .1f, b}, SF_BRICK);
        if (std::max(a, -B) < std::min(b, B)) d.hard({-g * END, lo, std::max(a, -B)}, {0, hi, std::min(b, B)}, SF_BRICK);
      };
      float x = L_ - .6f;
      for (auto &b : gap) {
        if (b.a > x + .02f) shut(x, b.a);
        if (b.hi < hi) d.hard({-g * END, b.hi, b.a}, {0, hi, b.b}, SF_BRICK);
        if (b.lo > lo) d.hard({-g * END, lo, b.a}, {0, b.lo, b.b}, SF_BRICK);
        x = std::max(x, b.b);
      }
      if (x < R_ + .6f) shut(x, R_ + .6f);
      // signs beside the openings: the way out, and that nobody goes on along the track
      Dig f(k, in.p + vec3{0, UP, 0}, d.yaw);
      for (auto *q_ : dd)
        if (const float v = (q_->v0 + q_->v1) * .5f; q_->y < 1) {
          bool rail = false;  // a line of lamps ends right before it: then it is lower, in the recess over the way
          if (look && HallDress::lampY(*look) < 3.5f)
            for (float w : sides) rail |= fabsf(HallDress::lampV(*look, shape, w) - v) < 1.1f;
          if (rail) waysSign(f, {g * (END - .02f), 2.85f, v}, 1.08f, .28f, -g, hallWays(stn, [&](const HallDoor &o) { return o.way == q_->way; }), .05f, 1.9f);
          else waysSign(f, {-g * .02f, mod && mod->end[e] != '-' ? HallModern::under(*mod) - .24f : std::min(3.32f, top(v) - .35f), v}, 1.5f, .39f, -g, hallWays(stn, [&](const HallDoor &o) { return o.way == q_->way; }), .05f, 2.2f);
        }
      for (float w : sides) {
        const float v = isle ? w * (E - .5f) : w * (G + tube.side + .24f);
        f.sign({-g * .02f, 1.25f, v}, .36f, .36f, {-g, 0, 0}, MetroSigns::nogo, .03f);
        for (int i = 0; i < 2; i++) f.block({-g * .06f, .38f + i * .5f, w * E}, {0, .44f + i * .5f, isle ? w * (G - tube.side) : w * (G + tube.side)}, S(0xd8b020, M_METAL, .5f));
      }
    }
  }
  if (!fine) return;
  if (look) {  // a hall with a face of its own
    HallDress d(*this, *look, shape, stn);
    const HallWays ways[2] = {hallWays(stn, [](const HallDoor &d) { return d.u0 + d.u1 <= 0; }), hallWays(stn, [](const HallDoor &d) { return d.u0 + d.u1 > 0; })};  // what one gets to at that end
    const HallLook *other = hallLook(stn, true);  // two platforms that differ
    HallDress dl(*this, other ? *other : *look, shape, stn);
    for (int i = 0; i < 2; i++) d.lip[i] = dl.lip[i] = lips[i];
    for (float g : sides) {
      HallDress &x = g < 0 ? dl : d;
      x.wallThings(g), x.lamps(g), x.boards(g, whither(stn, g > 0 ? 0 : 1), ways), x.change(g), x.alarms(g);
    }
    if (isle || twin) d.islands();
    return d.extras();
  }

  // ---- what hangs on the walls and stands before them ----
  Rng r(stn * 7 + 71);
  const int bays = std::max(1, (int)(half / 7.5f + .01f)) | 1;  // every other one has the name, those between them posters
  const vec4 name = MetroSigns::plate[stn];
  for (float w : {1.f, -1.f})
    for (int i = 0; i < bays; i++) {
      const float u = (i - (bays - 1) * .5f) * 15, plate = rer ? 4.4f : 3.0f;
      const float low = s.air ? 1.55f : 2.0f;
      if (fabsf(u) + plate * .5f < half - .3f && !shut(u - plate * .5f, u + plate * .5f, w)) {
        Dig d = here(u);
        const Hung board(*this, w, u, -plate * .5f - .06f, plate * .5f + .06f, low - .06f, low + plate * .2f + .06f), sign(*this, w, u, -plate * .5f, plate * .5f, low, low + plate * .2f);
        board.sheet(.03f, S(0xe9edf0, M_PLAIN, .3f)), board.edge(.03f, S(0xe9edf0, M_PLAIN, .3f)), sign.picture(.042f, name, S(0xffffff, M_SIGN, .45f, .05f));
        if (platform(w))
          for (int j = 0; j < 4; j++) {  // moulded seats on the wall
            const float x = -.9f + j * .6f, v = wallV(w, .45f) - w * .30f;
            d.m.st = S(kit.seat[0], M_PLAIN, .3f);
            d.m.box({x, .44f, v}, {.21f, .025f, .20f});
            d.face({x - .21f, .45f, v + w * .19f}, {x + .21f, .45f, v + w * .19f}, {x + .19f, .86f, v + w * .25f}, {x - .19f, .86f, v + w * .25f}, {0, 0, -w}, d.m.st);
            d.m.st = S(0x9a9da0, M_METAL, .4f, 0, .7f);
            d.m.box({x, .37f, v + w * .08f}, {.03f, .05f, .20f});
          }
        if (platform(w)) d.hard({-1.15f, 0, wallV(w, .4f) - w * .5f}, {1.15f, .46f, wallV(w, .4f)}, SF_METAL, true);
      }
      if (s.air) continue;
      for (float o : {rer ? -4.8f : -4.3f, rer ? 4.8f : 4.3f}) {
        if (fabsf(u + o) + 2.2f > half - .3f || shut(u + o - 2.2f, u + o + 2.2f, w)) continue;
        const HallWall &f = face[w < 0];  // a frame of 4 x 3 m
        const Hung frame(*this, w, u + o, -2.14f, 2.14f, .70f, f.up(.70f, 3.28f)), paper(*this, w, u + o, -2, 2, f.up(.70f, .14f), f.up(.70f, 3.14f));
        frame.sheet(.035f, kit.frame), frame.edge(.035f, kit.frame), paper.picture(.047f, Posters::wideAt(stn, i * 2 + (o > 0) + (w < 0 ? 5 : 0)), S(0xffffff, M_SIGN, .45f, .15f));
      }
    }
  if (isle)  // seats down the middle of the platform
    for (float u = -half + 16; u < half - 15; u += 11) {
      if (shut(u - 1.5f, u + 1.5f, 1)) continue;
      Dig d = here(u);
      for (float w : {-1.f, 1.f})
        for (int j = 0; j < 4; j++) d.block({-1.11f + j * .6f, .42f, w * .06f}, {-.69f + j * .6f, .47f, w * .48f}, S(kit.seat[0], M_PLAIN, .3f)), d.block({-1.11f + j * .6f, .47f, w * .03f}, {-.69f + j * .6f, .88f, w * .08f}, S(kit.seat[0], M_PLAIN, .3f));
      d.both({-1.2f, 0, -.04f}, {1.2f, .42f, .04f}, S(0x9a9da0, M_METAL, .4f, 0, .7f), SF_METAL, true);
    }
  // ---- light: lines of tubes the whole length, few lamps with a long reach; signs hanging between them ----
  const HallWays ways[2] = {hallWays(stn, [](const HallDoor &d) { return d.u0 + d.u1 <= 0; }), hallWays(stn, [](const HallDoor &d) { return d.u0 + d.u1 > 0; })};  // what one gets to at that end
  for (float w : sides) {
    const float v = isle ? w * 1.35f : rer ? w * 5.6f : w * (E + 1.75f), roofY = s.air ? 3.62f : top(v), y = s.air ? 3.42f : std::min(rer ? 4.6f : 4.12f, roofY - .22f);
    float s0 = -half + .6f, s1 = half - .6f;
    for (auto &e : roof)
      if (v > e.z - .3f && v < e.w + .3f) (e.x + e.y > 0 ? s1 : s0) = e.x + e.y > 0 ? std::min(s1, e.x - .5f) : std::max(s0, e.y + .5f);
    const Cuts strip = along(s0, s1);
    bar(strip, v, 0, UP + y + .03f, UP + y + .12f, .16f, S(0xe2e2dc, M_PLAIN, .5f));
    sweep(strip, {{v - .16f, UP + y + .03f, 0}, {v + .16f, UP + y + .03f, 0}}, {v, -99, 0}, false, S(0xe2e2dc, M_PLAIN, .5f));
    bar(strip, v, 0, UP + y - .02f, UP + y + .03f, .055f, S(kit.tube, M_GLOW, .4f, .16f), true);
    const int n = std::max(1, (int)roundf(2 * half / 11.5f));
    for (int i = 0; i < n; i++) here(-half + (i + .5f) * 2 * half / n).lamp({0, y - .35f, v}, NEON * (rer ? 1.4f : 1.15f), rer ? 13.f : 11.f);
    const int dir = isle ? (w > 0 ? 0 : 1) : w > 0 ? 0 : 1;
    for (float x : {-half * .52f, half * .52f}) {
      if (shut(x - 1, x + 1, w)) x -= sgn(x) * 5;
      Dig d = here(x);
      const float h = 2.95f;
      auto hang = [&](float o, float wide, float high, vec4 a, vec4 b, bool named = true) {  // a: read on the way to where u grows
        d.block({o - .05f, h - high * .5f - .02f, v - wide * .5f - .03f}, {o + .05f, h + high * .5f + .02f, v + wide * .5f + .03f}, S(0xd8dade, M_METAL, .4f));
        if (a.z > a.x) d.sign({o - .056f, h, v}, wide, high, {-1, 0, 0}, a, .05f);
        if (b.z > b.x) d.sign({o + .056f, h, v}, wide, high, {1, 0, 0}, b, .05f);
        for (float g : {-1.f, 1.f})  // nothing to say: then it says where he is
          if (!named) break;
          else if (const vec4 &e = g < 0 ? a : b; e.z <= e.x) d.sign({o + g * .056f, h, v}, wide, wide * .2f, {g, 0, 0}, name, .05f);
        d.m.st = S(0x8a8d90, M_METAL, .4f, 0, .6f);
        for (float z : {-.38f, .38f}) d.m.cyl({o, h + high * .5f, v + z * wide}, {o, s.air ? y + .05f : top(v + z * wide), v + z * wide}, .014f, .014f, 5, false);
      };
      const vec4 to = whither(stn, dir);
      hang(0, 1.8f, .43f, to, to);
      if (ways[0].any() || ways[1].any()) {
        const float o = -sgn(x) * 5.5f, wide = std::max({waysWide(ways[0], 1.3f, .36f), waysWide(ways[1], 1.3f, .36f), 1.3f});
        hang(o, wide, .36f, {}, {}, false);
        for (int e : {0, 1}) {
          const float f = e ? -1.f : 1.f;  // read on the way to that end
          if (ways[e].any()) waysSign(d, {o + f * .056f, h, v}, 1.3f, .36f, f, ways[e], .05f);
          else d.sign({o + f * .056f, h, v}, 1.3f, .26f, {f, 0, 0}, name, .05f);
        }
      }
    }
  }
}

static void wayPiece(Kit &k, const MetroPart &p, bool fine) {
  WayKit w(k, p, fine);
  if (p.kind == 0) w.hall();
  if (p.kind == 1 || p.kind == 2 || p.kind == 8) w.tunnel();
  if (p.kind == 6) w.viaduct();
  if (p.kind == 9) w.cutting();
  if (railAir(p.b))
    for (int e = 0; e < 2; e++)
      if (const int o = w.beyond(e); o >= 0 && RAIL_PART[o].kind == 8) {
        MetroPart n = p;
        n.kind = 8, n.a = w.line, n.b = o;
        WayKit(k, n, fine).mouth(p.b);
      }
}

// ---- what can be seen of it ----
// Halls and tunnels of several lines lie over each other. Drawn is only what somebody can look into: the line he stands at, as far as his eye reaches along its tunnel,
// and from the ways between them those halls that have a door near him.
struct MetroSight {
  static constexpr float ALONG = 210, DOOR = 42, C = 64;  // so far along a tunnel; so near a door. C: cells of the pieces
  struct Reach {
    int line;
    float s, o, r;  // where on the ring, on the other track (-1: there is none), and how far from there
  };
  std::vector<Reach> on;
  vec3 eye{1e9f, 0, 0};
  bool hall = false;  // he is at a line himself
  static int cellOf(float x, float z) { return std::max(0, std::min(CZ - 1, (int)((z - MAP_Z0 + 200) / C))) * CX + std::max(0, std::min(CX - 1, (int)((x - MAP_X0 + 200) / C))); }
  static constexpr int CX = (int)((MAP_X1 - MAP_X0 + 400) / C) + 1, CZ = (int)((MAP_Z1 - MAP_Z0 + 400) / C) + 1;
  std::vector<std::vector<int>> cell;  // the pieces of track over each of them
  std::vector<int> home;               // the hall of each station, as a row of RAIL_PART
  void sort() {
    cell.assign((size_t)CX * CZ, {});
    home.assign(gMetro.stn.size(), -1);
    for (int i = 0; i < (int)gMetro.part.size(); i++) {
      const MetroPart &p = gMetro.part[i];
      if (p.kind >= 20) continue;
      if (!p.kind) home[p.a] = p.b;
      const int a = cellOf(p.x0, p.z0), b = cellOf(p.x1, p.z1);
      for (int z = a / CX; z <= b / CX; z++)
        for (int x = a % CX; x <= b % CX; x++) cell[z * CX + x].push_back(i);
    }
  }
  static float other(const RailPartRow &q, float s) { return q.o0 < 0 ? -1 : lerp(q.o0, q.o1, (s - q.s0) / std::max(.01f, q.s1 - q.s0)); }
  void look(vec3 e) {
    if (e.x == eye.x && e.y == eye.y && e.z == eye.z) return;
    if (cell.empty()) sort();
    eye = e;
    on.clear();
    hall = false;
    for (int i : cell[cellOf(e.x, e.z)]) {
      const MetroPart &p = gMetro.part[i];
      if (e.x < p.x0 || e.x > p.x1 || e.z < p.z0 || e.z > p.z1) continue;
      const RailPartRow &q = RAIL_PART[p.b];
      const int l = p.kind ? p.a : gMetro.stn[p.a].line;
      const RailPath &t = gMetro.line[l].tr;
      float u = .5f, w = .5f;
      for (int k = 0; k < 4; k++, w *= .34f) {  // the nearest place along it, closer and closer
        float best = 1e9f, at = u;
        for (int j = -2; j <= 2; j++)
          if (const float x = sat(u + j * w * .5f), d = len(flat(wayCut(t, q, x).p - e)); d < best) best = d, at = x;
        u = at;
      }
      const WayCut c = wayCut(t, q, u);
      const float y = e.y - c.p.y;
      const float niche = p.kind ? 0 : 1.f;  // the wall of a hall has arches one can step into
      if (y < -1.2f || y > 8.5f || fabsf(dot(e - c.p, c.r)) > railRoom(q, c.g, gMetro.line[l].wide()) + niche || fabsf(dot(e - c.p, c.ahead())) > 1.5f) continue;
      on.push_back({l, c.s, other(q, c.s), ALONG});
      hall = true;
    }
    if (!hall)
      for (int i = 0; i < (int)gMetro.stn.size(); i++) {
        const MetroStation &s = gMetro.stn[i];
        if (home[i] < 0 || fabsf(s.x - e.x) + fabsf(s.z - e.z) > (s.half + DOOR) * 1.5f) continue;
        for (auto &d : hallDoors(i)) {
          const vec2 p = MetroMap::place(s, d.u0, (d.v0 + d.v1) * .5f);
          if (len(vec3{p.x, s.y + d.y + 1.5f, p.y} - e) > DOOR) continue;
          const RailPartRow &q = RAIL_PART[home[i]];
          const float m = (q.s0 + q.s1) * .5f;
          on.push_back({s.line, m, other(q, m), s.half + 40});
          break;
        }
      }
  }
  static float off(const RailPath &t, float s, float a, float b) {  // from a place on the ring to a stretch of it
    if (a > b) std::swap(a, b);
    const float w = t.wrap(s - a);
    return w <= b - a ? 0 : std::min(w - (b - a), t.total - w);
  }
  bool sees(int l, float a, float b, float c, float d) const {  // from a to b on the ring, and from c to d on the other track
    const RailPath &t = gMetro.line[l].tr;
    for (auto &r : on)
      if (r.line == l)
        for (float s : {r.s, r.o})
          if (s >= 0 && (off(t, s, a, b) < r.r || (c >= 0 && off(t, s, c, d) < r.r))) return true;
    return false;
  }
  bool sees(const MetroPart &p) const {
    if (p.kind >= 20) return true;  // rooms and ways: how near they lie decides
    const RailPartRow &q = RAIL_PART[p.b];
    return sees(p.kind ? p.a : gMetro.stn[p.a].line, q.s0, q.s1, q.o0, q.o1);
  }
};
static MetroSight gSight;
