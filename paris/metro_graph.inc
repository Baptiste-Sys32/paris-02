// ============================================================================
//  THE METRO OF PARIS: HOW ITS ROOMS HANG TOGETHER
//     Made once out of the tables of rooms.inc: the inner shape of every way,
//     which rooms lead anywhere now that only some lines run, and for every
//     name a net of spots with the shortest way from each of them to every
//     platform and opening. The signs, the passengers, the test that walks,
//     what is loaded, what is in sight and "where am I" all ask the same net.
// ============================================================================
struct RoomGraph {
  enum { LEVEL, STEPS, RIDES, CORNER };  // what a piece of a way has for a floor; a corner is a level one that fills the outer side of a bend
  static constexpr float SPRING = 1.9f, CROWN = 2.65f, ROUND = 1.38f;  // the vault of a way: where it springs from the walls, its top, and how far from the wall it reaches that
  static constexpr float HWALL = .25f, HTOP = 2.7f;                    // walls of a ticket hall, and its ceiling
  static float inside(float hw) { return hw > 1.7f ? hw - .2f : hw - .12f; }  // from the outer half width in the table to the face of the tiles
  static float vault(float d) {  // height over the floor, d metres from the wall
    const float t = 1 - sat(d / ROUND);
    return SPRING + (CROWN - SPRING) * sqrtf(std::max(0.f, 1 - t * t));
  }
  struct Cell {  // a convex piece of a way
    vec2 p[7];
    int n = 0;
    vec2 o, u, v;  // a point of its middle line, the way along it, and across to the right
    float w = 0, L = 1, y0 = 0, y1 = 0;  // from the middle to the walls; the floor at o and L metres along
    uint8_t side = 0, kind = LEVEL;      // side: 1 there is a wall at v = w, 2 at v = -w
    short seg = 0;
    float g0 = 1, g1 = 0, gy = 0;        // from g0 to g1 along u it has no vault, see Gap
    int8_t gap = -1;                     // its kind
    bool mitre = false;                  // it ends in a bend at the line that halves the corner, not square: see shape()
    float floor(vec2 q) const { return y0 + (y1 - y0) * sat(dot(q - o, u) / L); }
    float line(vec2 q) const { return y0 + (y1 - y0) * dot(q - o, u) / L; }  // the same, going on beyond its ends
    float across(vec2 q) const { return dot(q - o, v); }
    bool has(vec2 q, float r = 0) const {
      for (int i = 0; i < n; i++) {
        const vec2 a = p[i], e = p[(i + 1) % n] - a;
        if (e.x * (q.y - a.y) - e.y * (q.x - a.x) < -r * len(e)) return false;
      }
      return n > 2;
    }
    void add(vec2 q) {
      if (n < 7) p[n++] = q;
    }
    void cut(vec2 m, float d) {  // keeps what lies beyond d along m
      Cell c = *this;
      n = 0;
      for (int i = 0; i < c.n; i++) {
        const vec2 a = c.p[(i + c.n - 1) % c.n], b = c.p[i];
        const float e = dot(m, a) - d, f = dot(m, b) - d;
        if ((e >= 0) != (f >= 0)) add(a + (b - a) * (e / (e - f)));
        if (f >= 0) add(b);
      }
    }
  };
  // Where a way is open above: it goes down through the floor of a platform (PIT: walls up to that floor), climbs from one before it passes its vault (FREE: no walls), or
  // comes up through the floor of a hall (WELL: as a pit). Or it crosses a shaft like a bridge (SHAFT).
  struct Gap {
    enum { PIT, FREE, WELL, SHAFT };
    int kind;
    float s0, s1, y;  // from where to where along the way; the height of that floor
  };
  struct Join {
    int way, end;  // the way that ends here, and with which end
    float s;       // metres along the way it ends at
  };
  struct Door {  // a hole in the wall of a hall
    int way, end, mouth;  // the way that ends there, or the door to the street; else -1
    int wall;             // 0 the end away from the platforms, 1 the one towards them, 2 the right side, 3 the left, 4 none: stairs that come up through the floor
    float at, hw;         // place along the wall and half the width, in the frame of the hall
    bool in;              // on the side of the platforms, before the gates
    vec2 p, d;            // the middle of it on the outer face of the wall, and the way into the hall
    float mid = 0, w = 0, k = 1;  // of its way: its middle where it comes through the wall, half its width, and the cosine of the angle at which it comes
  };
  struct Spot {
    vec3 p;
    int way = -1;
    float s = 0;                            // on a way, so far along
    int hall = -1, door = -1;               // at a door of a hall
    int mouth = -1, stn = -1, side = 0;     // on the street over an opening or before a door; on a platform
  };
  struct Step {
    int to;
    float len;
    int way, hall;  // through which of the two, else -1: down from the street, or along a platform
  };
  struct Net {
    std::vector<Spot> spot;
    std::vector<std::vector<Step>> out;
    std::vector<int> goal;                  // the spots people want to get to: platforms and the street
    std::vector<std::vector<short>> next;   // per goal and spot: which of its steps to take, -1 there or cut off
    std::vector<std::vector<float>> far;    // and how far it is
  };
  static const int NG = sizeof ROOM_GROUP / sizeof *ROOM_GROUP, NH = sizeof ROOM_HALL / sizeof *ROOM_HALL, NW = sizeof ROOM_WAY / sizeof *ROOM_WAY, NM = sizeof ROOM_MOUTH / sizeof *ROOM_MOUTH,
                   NS = sizeof RAIL_STN / sizeof *RAIL_STN;
  std::vector<uint8_t> hall, way, mouth;    // does it lead anywhere?
  std::vector<uint8_t> open;                // per group: does any train stop there?
  std::vector<std::vector<RoomPoint>> path;  // per way: its points, so that every bend lies on level ground
  std::vector<std::vector<Cell>> cell;      // per way
  std::vector<std::vector<Gap>> gap;        // per way
  std::vector<std::vector<short>> house;    // per square of MetroRooms: the halls on the street that reach near it
  std::vector<uint8_t> pit;                 // per station: stairs go down through its platforms
  std::vector<MetroStation> axis;           // per station: where its platforms lie and how they bend
  std::vector<uint8_t> airy;                // per way: it hangs from a viaduct, so it has an outside
  std::vector<uint8_t> stub;                // per way: 1 its first end, 2 its last one led to a line that does not run; there it is walled up, see lay()
  std::vector<float> gate;                  // per hall: where the line of gates stands, as in the table but for halls with stairs in their floor
  std::vector<std::vector<float>> run;      // per way: metres up to each of its points
  std::vector<std::vector<Join>> join;      // per way: others that end at it
  std::vector<std::vector<Door>> door;      // per hall
  std::vector<Net> net;                     // per group
  static constexpr float C = 32;
  static const int GX_ = 322, GZ_ = 278;
  std::vector<std::vector<int>> at;         // rooms by place: 1000000 * kind + number, see RoomNode

  static bool runs(int stn) { return railOpen(RAIL_LINE[RAIL_STN[stn].line].name); }
  vec2 pt(int i, int k) const { return {path[i][k].x, path[i][k].z}; }  // a point of a way
  vec2 last(int i, int e) const { return pt(i, e ? (int)path[i].size() - 1 : 0); }  // one of its ends
  static vec2 dirOf(float a) { return {cosf(a), sinf(a)}; }
  static vec2 right(vec2 u) { return {-u.y, u.x}; }
  static vec2 world(const RoomHallRow &h, float u, float v) {
    const vec2 c = dirOf(h.yaw);
    return vec2{h.x, h.z} + c * u + right(c) * v;
  }
  static vec2 local(const RoomHallRow &h, vec2 p) {
    const vec2 c = dirOf(h.yaw), d = p - vec2{h.x, h.z};
    return {dot(d, c), dot(d, right(c))};
  }
  static vec2 world(const RoomMouthRow &m, float u, float v) {
    const vec2 c = dirOf(m.yaw);
    return vec2{m.x, m.z} + c * u + right(c) * v;
  }
  static vec2 local(const RoomMouthRow &m, vec2 p) {
    const vec2 c = dirOf(m.yaw), d = p - vec2{m.x, m.z};
    return {dot(d, c), dot(d, right(c))};
  }
  static vec2 outOf(int wall) { return wall == 0 ? vec2{1, 0} : wall == 1 ? vec2{-1, 0} : wall == 2 ? vec2{0, 1} : vec2{0, -1}; }  // which way a wall of a hall looks, in its frame
  static vec2 doorAt(const RoomHallRow &, const Door &d, float in) { return d.p + d.d * in; }  // `in` metres inside the outer face of the wall; in the frame of the hall
  static float topOf(const RoomHallRow &h) { return h.kind == 1 ? h.head - .3f : h.kind == 2 ? 3.4f : HTOP; }  // its ceiling over the floor

  static vec2 track(const RailLineRow &l, float s, vec2 *u) {  // a place on the ring of a line, and the way it runs there
    for (int b = l.bit0; b < l.bit1; b++) {
      const RailBitRow &r = RAIL_BIT[b];
      if (s > r.L + 1e-3f && b + 1 < l.bit1) {
        s -= r.L;
        continue;
      }
      const float e = r.a + r.k * s;
      *u = dirOf(e);
      return fabsf(r.k) < 1e-9f ? vec2{r.x, r.z} + *u * s : vec2{r.x + (sinf(e) - sinf(r.a)) / r.k, r.z - (cosf(e) - cosf(r.a)) / r.k};
    }
    return {0, 0};
  }
  // The wall of a platform hall that a way begins behind: which way it looks, from the platform out. Mostly the wall at an end, else the one along the platform.
  static vec2 quay(int stn, vec2 p) {
    const RailLineRow &l = RAIL_LINE[RAIL_STN[stn].line];
    for (int i = l.part0; i < l.part1; i++) {
      const RailPartRow &q = RAIL_PART[i];
      if (q.kind != 0 || q.flags != stn) continue;
      vec2 u, o{1, 0};
      for (int e : {0, 1})
        if (const vec2 a = track(l, e ? q.s1 : q.s0, &u); fabsf(dot(p - a, u)) < .15f && len(p - a) < 16) return u * (e ? 1.f : -1.f);
      float best = 1e9f;
      for (float s = q.s0; s <= q.s1; s += .5f)
        if (const vec2 a = track(l, s, &u); fabsf(dot(p - a, u)) < best) best = fabsf(dot(p - a, u)), o = right(u) * sgn(dot(p - a, right(u)));
      return o;
    }
    return {1, 0};
  }

  static float byPit(int stn) { return RAIL_LINE[RAIL_STN[stn].line].gates ? 3.72f : 3.4f; }  // across: the lane between stairs that go down through a platform and its edge, or the doors that stand there
  std::vector<vec2> beside(int stn, vec2 a, vec2 b) const {  // along the platform from somewhere at its ends to somewhere else there
    const RailLineRow &l = RAIL_LINE[RAIL_STN[stn].line];
    std::vector<vec2> o;
    for (int i = l.part0; i < l.part1; i++) {
      const RailPartRow &q = RAIL_PART[i];
      if (q.kind != 0 || q.flags != stn) continue;
      float s[2] = {q.s0, q.s0}, v[2] = {0, 0};
      for (int e : {0, 1}) {
        const vec2 p = e ? b : a;
        float best = 1e9f;
        vec2 u;
        for (float x = q.s0; x <= q.s1; x += .5f)
          if (const vec2 c = track(l, x, &u); len(p - c) < best) best = len(p - c), s[e] = x, v[e] = dot(p - c, right(u)) + q.gap0 * .5f;
      }
      const float g = sgn(s[1] - s[0]), w = RAIL_STN[stn].form == 1 ? g * std::min(1.25f, q.gap0 * .25f - .65f) : sgn(v[0]) * (pit[stn] ? byPit(stn) : 5.1f);  // on an island beside its seats and boards, on the right
      for (float x = s[0] + g * 3; (s[1] - x) * g > 2; x += g * 6) {
        vec2 u;
        const vec2 c = track(l, x, &u);
        o.push_back(c + right(u) * (w - q.gap0 * .5f));
      }
      break;
    }
    return o;
  }
  std::vector<vec3> landing(int i, int e) const {  // stairs that begin on a platform itself: one steps off them straight on, then aside before the rail round them
    const Cell &c = cell[i][e ? path[i].size() - 2 : 0];
    if (c.gap < 0) return {};
    const int stn = RoomNode::of(e ? ROOM_WAY[i].b : ROOM_WAY[i].a).i;
    const RoomPoint &p = e ? path[i].back() : path[i][0];
    const vec2 q = vec2{p.x, p.z} + c.u * (e ? 1.1f : -1.1f), r = right(dirOf(RAIL_STN[stn].yaw));
    const float v = across(stn, q);
    std::vector<vec3> o{{q.x, p.y, q.y}};
    if (RAIL_STN[stn].form != 1 && c.gap == Gap::PIT) o.push_back(vec3{q.x, p.y, q.y} + vec3{r.x, 0, r.y} * (sgn(v) * byPit(stn) - v));
    return o;
  }
  static float across(int stn, vec2 p) {  // how far a place lies from the middle of a platform hall, to the right; 1e9 for one at its ends
    const RailLineRow &l = RAIL_LINE[RAIL_STN[stn].line];
    float best = 1e9f, o = 1e9f;
    for (int i = l.part0; i < l.part1; i++) {
      const RailPartRow &q = RAIL_PART[i];
      if (q.kind != 0 || q.flags != stn) continue;
      vec2 u;
      for (float s : {q.s0, q.s1})
        if (const vec2 a = track(l, s, &u); fabsf(dot(p - a, u)) < .15f && len(p - a) < 16) return 1e9f;
      for (float s = q.s0; s <= q.s1; s += .5f)
        if (const vec2 a = track(l, s, &u); fabsf(dot(p - a, u)) < best) best = fabsf(dot(p - a, u)), o = dot(p - a, right(u)) + q.gap0 * .5f;
    }
    return o;
  }
  static bool ashore(int stn, vec3 &p) {  // from a way that opens in the wall along a platform straight out on it: only then does one turn, or one would walk through the jamb
    const float v = fabsf(across(stn, {p.x, p.z}));
    if (v < 6 || v > 1e8f) return false;
    const vec2 q = vec2{p.x, p.z} - quay(stn, {p.x, p.z}) * (1.3f + std::max(0.f, v - 7));
    p.x = q.x, p.z = q.y;
    return true;
  }
  static bool onQuay(int stn, vec2 p) {  // do stairs begin there on the platform itself, away from its walls?
    const bool wide = !strncmp(RAIL_LINE[RAIL_STN[stn].line].name, "A", 1);
    return fabsf(across(stn, p)) < (wide ? 9.4f : 7);
  }
  static float over(int stn, vec2 p, float hw) {  // how high the vault of a platform hall is over the outer side of stairs that climb there; the measures of WayKit::hall()
    const RailStnRow &s = RAIL_STN[stn];
    const float G = s.gap * .5f, R = s.form == 1 ? G + 1.9f : 6.92f, L = s.form < 2 ? -R : s.form == 2 ? -G - 1.9f : G - 1.9f, C = (L + R) * .5f, W0 = (R - L) * .5f;
    const float SP = 1.4f, rise = (s.form == 1 ? 5.0f : s.form == 2 ? 4.8f : s.form == 3 ? 4.3f : 5.2f) - SP, W = W0 / sqrtf(1 - SP * SP / (rise * rise)), v = fabsf(across(stn, p) - C) + hw;
    return SP + rise * sqrtf(std::max(0.f, 1 - v * v / (W * W)));
  }
  // The plane in which an end of a way opens: the inner face of the wall of a hall, the outer face of that of a platform, the foot of the stairs from the street. m looks
  // into the way, d is its place along m. False where it ends in the middle of a floor or at another way.
  bool plane(int i, int e, vec2 *m, float *d) const {
    const RoomWayRow &q = ROOM_WAY[i];
    if (stub[i] >> e & 1) return false;
    const RoomNode to = RoomNode::of(e ? q.b : q.a);
    const vec2 P = last(i, e);
    if (to.kind == RoomNode::WAY || (to.kind == RoomNode::PLATFORM && onQuay(to.i, P))) return false;
    if (to.kind == RoomNode::HALL) {
      const RoomHallRow &h = ROOM_HALL[to.i];
      const Door g = doorOf(h, P, pt(i, e ? (int)path[i].size() - 2 : 1));
      if (g.wall == 4) return false;
      const vec2 f = outOf(g.wall), x = dirOf(h.yaw);
      *m = x * f.x + right(x) * f.y, *d = dot(*m, world(h, 0, 0)) + (g.wall < 2 ? h.hl : h.hw) - HWALL;
    } else if (to.kind == RoomNode::PLATFORM)
      *m = quay(to.i, P), *d = dot(*m, P);
    else
      *m = dirOf(ROOM_MOUTH[to.i].yaw) * -1.f, *d = dot(*m, P);
    return true;
  }
  // Where the passages between the lines are so long that moving walkways run in them: two belts side by side in every straight piece of at least so many metres.
  struct Belt {
    int i, k;  // a way and a piece of it
  };
  std::vector<Belt> belt;
  // A deep round shaft that two flights beside each other cross in the open, so that from the one you see the other. way: the first of the two, counted from the first way of the name; at: how far along it the
  // middle of the shaft lies; a, b: half of it along the flights and across them; y0, y1: its floor and its top; open: so far on both sides of the middle a flight has no vault.
  struct Shaft {
    const char *name;
    int way;
    float at, a, b, y0, y1, open;
  };
  static const Shaft *shaftOf(int i, int *mate = nullptr) {
    static const Shaft ROOM_SHAFT[] = {
        {"Cite", 0, 23.4f, 9.4f, 8.4f, -13.4f, 4.35f, 5.1f},
        {"Saint-Michel", 0, 18.2f, 7.7f, 8.8f, -9.5f, 3.6f, 4.4f},
        {"Saint-Michel", 2, 15.9f, 5.3f, 8.8f, -9.5f, .75f, 3.1f},  // a passage goes over it
    };
    const RoomGroupRow &g = ROOM_GROUP[ROOM_WAY[i].group];
    for (auto &q : ROOM_SHAFT)
      if (const int j = i - g.way0 - q.way; (j == 0 || j == 1) && !strcmp(q.name, g.name)) {
        if (mate) *mate = j ? i - 1 : i + 1;
        return &q;
      }
    return nullptr;
  }
  void belts(int i) {
    static const struct {
      const char *name;
      float least;
    } ROOM_BELT[] = {{"Chatelet", 40}, {"Montparnasse - Bienvenue", 35}};
    const RoomWayRow &q = ROOM_WAY[i];
    float least = 1e9f;
    for (auto &b : ROOM_BELT)
      if (q.kind == 1 && !strcmp(b.name, ROOM_GROUP[q.group].name)) least = b.least;
    auto &o = path[i];
    for (size_t k = 0; k + 1 < o.size(); k++) {
      const vec2 a{o[k].x, o[k].z}, d = vec2{o[k + 1].x, o[k + 1].z} - a;
      const float L = len(d), y = o[k].y, s0 = 4.5f, s1 = L - 4.5f;  // room to step on and off
      if (L < least || fabsf(o[k + 1].y - y) > .002f) continue;
      const vec2 u = d * (1 / L);
      bool free_ = true;  // nobody comes in from the side
      for (int j = ROOM_GROUP[q.group].way0; j < ROOM_GROUP[q.group].way1; j++)
        for (int e : {0, 1})
          if (const RoomNode to = RoomNode::of(e ? ROOM_WAY[j].b : ROOM_WAY[j].a); way[j] && to.kind == RoomNode::WAY && to.i == i) {
            const RoomPoint &p = ROOM_PT[e ? ROOM_WAY[j].p1 - 1 : ROOM_WAY[j].p0];
            const vec2 t = vec2{p.x, p.z} - a;
            if (dot(t, u) > s0 - 4 && dot(t, u) < s1 + 4 && fabsf(turn(u, t)) < 3) free_ = false;
          }
      if (!free_) continue;
      const vec2 g = a + u * s0, h = a + u * s1;
      o.insert(o.begin() + k + 1, {RoomPoint{g.x, g.y, y}, RoomPoint{h.x, h.y, y}});
      belt.push_back({i, (int)k + 1}), k += 2;
    }
  }
  void lay(int i) {  // in the table stairs may begin right at a bend; here first comes as much level floor as the corner takes up, and the stairs are a little steeper for it
    const RoomWayRow &q = ROOM_WAY[i];
    const float w = inside(q.hw);
    auto at_ = [&](int k) { return vec2{ROOM_PT[k].x, ROOM_PT[k].z}; };
    auto way_ = [&](int k) { return norm(at_(k + 1) - at_(k)); };
    auto bend = [&](int k) {  // so much level floor the way needs at the point k
      if (k == q.p0 || k + 1 == q.p1) return 0.f;
      const vec2 a = way_(k - 1), b = way_(k);
      const float t = fabsf(wrapPi(atan2f(b.y, b.x) - atan2f(a.y, a.x)));
      return t < .1f ? 0.f : w * tanf(std::min(t, 2.f) * .5f) + .04f;
    };
    auto level = [&](int k) { return k >= q.p0 && k + 1 < q.p1 && fabsf(ROOM_PT[k + 1].y - ROOM_PT[k].y) < .011f; };
    auto wall = [&](int k, int to) {  // where the way ends in the middle of another one: how far that one's wall still is from the point k
      float s = 0;
      while (k != q.p0 && k + 1 != q.p1 && level(to > 0 ? k : k - 1) && bend(k) == 0) s += len(at_(k + to) - at_(k)), k += to;
      if (k != q.p0 && k + 1 != q.p1) return 0.f;
      const RoomNode e = RoomNode::of(k == q.p0 ? q.a : q.b);
      return e.kind == RoomNode::WAY ? std::max(0.f, inside(ROOM_WAY[e.i].hw) + .04f - s) : 0.f;
    };
    auto deep = [&](int k, int to, float w0, float most) {  // the same where that one bends just there or runs aslant: over the whole width of this way its wall is further off, up to `most`
      if (w0 <= 0 || most <= w0) return w0;
      const RoomNode e = RoomNode::of(to < 0 ? q.a : q.b);
      const RoomWayRow &h = ROOM_WAY[e.i];
      const vec2 u = way_(to < 0 ? k : k - 1) * (float)-to, r = right(u);
      const float W = inside(h.hw);
      float o = w0;
      for (float v : {-w, 0.f, w})
        for (float s = most; s > o; s -= .02f) {
          const vec2 p = at_(k) + u * s + r * v;
          bool in = false;
          for (int j = h.p0; j + 1 < h.p1 && !in; j++) {
            const vec2 a = at_(j), d = at_(j + 1) - a;
            in = len(a + d * sat(dot(p - a, d) / std::max(1e-6f, dot(d, d))) - p) < W;
          }
          if (in) o = std::min(most, s + .04f);
        }
      return o;
    };
    auto spare = [&](int k, int on) {  // how much of the level piece k lies straight before or behind the stairs beside it and is free
      if (!level(k) || dot(way_(k), way_(on)) < .995f) return 0.f;
      const int far = k < on ? k : k + 1;
      const float ends = far == q.p0 || far + 1 == q.p1 ? wall(k < on ? k + 1 : k, k < on ? -1 : 1) > 0 ? 1e9f : .6f : 0;
      return std::max(0.f, len(at_(k + 1) - at_(k)) - bend(far) - .1f - ends);
    };
    auto &o = path[i];
    float later = 0;  // the stairs before reach so far into this piece
    for (int k = q.p0; k + 1 < q.p1; k++) {
      const RoomPoint &a = ROOM_PT[k], &b = ROOM_PT[k + 1];
      const vec2 u = way_(k);
      auto put = [&](const RoomPoint &p, float s) { o.push_back({p.x + u.x * s, p.z + u.y * s, p.y}); };
      const float rise = fabsf(b.y - a.y), L = len(at_(k + 1) - at_(k));
      if (rise < .011f) {
        put(a, later), later = 0;
        continue;
      }
      const float w0 = deep(k, -1, wall(k, -1), L - rise / .85f), w1 = deep(k + 1, 1, wall(k + 1, 1), L - rise / .85f), m0 = bend(k), m1 = bend(k + 1), all = m0 + m1, need = std::max(.25f, std::min(L, rise / (w0 + w1 > 0 ? .85f : .66f)));
      float room = L - w0 - w1 - need, back = 0, on = 0;
      if (room < all) back = std::min(all - room, spare(k - 1, k)), room += back;
      if (room < all) on = std::min(all - room, spare(k + 1, k)), room += on;
      const float f = all > 0 ? sat(room / all) : 0, s0 = w0 + m0 * f, s1 = w1 + m1 * f;  // no stairs in another way, and as few as may be in a bend
      put(a, -back);
      if (s0 > .03f) put(a, s0 - back);
      if (s1 > .03f) put(b, on - s1);
      later = on;
    }
    o.push_back(ROOM_PT[q.p1 - 1]);
    for (int e : {0, 1})  // a few platforms lie some centimetres off what the table of the rooms thinks: the level floor before them follows
      if (const RoomNode to = RoomNode::of(e ? q.b : q.a); to.kind == RoomNode::PLATFORM) {
        const float was = (e ? o.back() : o[0]).y, d = RAIL_STN[to.i].y - was;
        size_t k = 0;
        while (k < o.size() && fabsf(o[e ? o.size() - 1 - k : k].y - was) < .011f) k++;
        if (fabsf(d) > .0002f && fabsf(d) < .06f && k < o.size())
          for (size_t j = 0; j < k; j++) o[e ? o.size() - 1 - j : j].y += d;
      }
    for (int e : {0, 1}) {  // where it comes aslant to its door the floor is level as far as the corner of the door reaches
      vec2 m;
      float at_1;
      if (o.size() < 2 || !plane(i, e, &m, &at_1)) continue;
      auto T = [&](int k) -> RoomPoint & { return o[e ? o.size() - 1 - k : k]; };
      auto P = [&](int k) { return vec2{T(k).x, T(k).z}; };
      const float L = len(P(1) - P(0));
      const vec2 u = norm(P(1) - P(0));
      const float need = w * slant(dot(u, m)) + .04f;
      if (need < .06f) continue;
      if (fabsf(T(1).y - T(0).y) > .011f) {
        const float s = std::min(need, L * .4f);
        const RoomPoint p{T(0).x + u.x * s, T(0).z + u.y * s, T(0).y};
        o.insert(e ? o.end() - 1 : o.begin() + 1, p);
      } else if (L < need && o.size() > 2 && fabsf(T(2).y - T(1).y) > .011f && dot(norm(P(2) - P(1)), u) > .995f) {
        const float s = std::min(need - L, len(P(2) - P(1)) * .4f);
        T(1).x += u.x * s, T(1).z += u.y * s;
      }
    }
    for (int e : {0, 1}) {  // the hall or way at this end is not built, but others come into this way: it goes on just beyond the last of them and ends at a wall
      if (!(stub[i] >> e & 1)) continue;
      const int n = (int)o.size();
      auto P = [&](int k) { const RoomPoint &p = o[e ? n - 1 - k : k]; return vec2{p.x, p.z}; };
      float keep = 1e9f;  // so much of this end leads nowhere
      for (int j = ROOM_GROUP[q.group].way0; j < ROOM_GROUP[q.group].way1; j++) {
        const RoomWayRow &r = ROOM_WAY[j];
        for (int f : {0, 1}) {
          const RoomNode to = RoomNode::of(f ? r.b : r.a);
          if (!way[j] || to.kind != RoomNode::WAY || to.i != i) continue;
          const vec2 a = at_(f ? r.p1 - 1 : r.p0), d = norm(a - at_(f ? r.p1 - 2 : r.p0 + 1));
          float s = 0, best = 1e9f, at_1 = 0, off = 1;
          for (int k = 0; k + 1 < n; k++) {
            const vec2 b = P(k), g = P(k + 1) - b;
            const float L = std::max(1e-4f, len(g)), x = clampf(dot(a - b, g) / L, 0, L), far = len(b + g * (x / L) - a);
            if (far < best) best = far, at_1 = s + x, off = std::max(.5f, fabsf(turn(g, d)) / L);
            s += L;
          }
          keep = std::min(keep, at_1 - (inside(r.hw) + w * sqrtf(1 - off * off)) / off - .15f);
        }
      }
      int k = 0;
      while (k + 2 < n && keep > len(P(k + 1) - P(k)) && keep < 1e8f) keep -= len(P(k + 1) - P(k)), k++;
      RoomPoint a = o[e ? n - 1 - k : k];
      const RoomPoint &b = o[e ? n - 2 - k : k + 1];
      if (keep > .02f && fabsf(a.y - b.y) < .011f && keep < 1e8f) {  // stairs are left whole
        const vec2 g = P(k + 1) - P(k);
        const float t = std::min(keep, len(g) - .1f) / len(g);
        a.x += g.x * t, a.z += g.y * t;
      }
      e ? o.erase(o.end() - k, o.end()) : o.erase(o.begin(), o.begin() + k);
      (e ? o.back() : o[0]) = a;
    }
  }
  static float slant(float c) {  // the tangent of the angle at which a way comes to a door, c its cosine
    c = clampf(fabsf(c), .5f, 1);
    return sqrtf(1 - c * c) / c;
  }
  void shape(int i) {  // the inside of a way, cut where walls of halls and platforms stand
    const RoomWayRow &q = ROOM_WAY[i];
    const float w = inside(q.hw);
    lay(i), belts(i);
    const auto &T = path[i];
    const int n = (int)T.size();
    auto &o = cell[i];
    auto &d = run[i];
    d.assign(1, 0);
    for (int k = 1; k < n; k++) d.push_back(d.back() + len(pt(i, k) - pt(i, k - 1)));
    const RoomNode end[2] = {RoomNode::of(q.a), RoomNode::of(q.b)};
    bool inner[2] = {false, false};  // this end lies in the middle of the floor of a platform or a hall
    for (int e : {0, 1}) {
      const int p0 = e ? n - 1 : 0, to = e ? -1 : 1;
      if (stub[i] >> e & 1) continue;
      if (end[e].kind == RoomNode::PLATFORM) {
        inner[e] = onQuay(end[e].i, pt(i, p0));
        airy[i] |= RAIL_STN[end[e].i].air == 6;
        int k = 0;
        while (k + 2 < n && fabsf(T[p0 + to * (k + 1)].y - T[p0].y) < .05f) k++;
        const float a = T[p0 + to * k].y, b = T[p0 + to * (k + 1)].y, L = len(pt(i, p0 + to * k) - pt(i, p0 + to * (k + 1)));
        if (!inner[e] || fabsf(b - a) < .05f) continue;
        const float need = b < a ? 3.35f : std::max(0.f, over(end[e].i, pt(i, p0 + to * (k + 1)), q.hw) - 3), s = (e ? d.back() - d[n - 1 - k] : d[k]) + L * std::min(1.f, need / fabsf(b - a));
        pit[end[e].i] |= b < a;
        gap[i].push_back({b < a ? Gap::PIT : Gap::FREE, e ? d.back() - s : 0, e ? d.back() : s, a});
      } else if (end[e].kind == RoomNode::HALL && doorOf(ROOM_HALL[end[e].i], pt(i, p0), pt(i, p0 + to)).wall == 4) {
        const RoomHallRow &h = ROOM_HALL[end[e].i];
        inner[e] = true;
        float s = 0;  // up to the inner face of its wall, or to where a head passes under its floor
        for (; s < d.back(); s += .01f)
          if (const vec3 w = onWay(i, e ? d.back() - s : s); w.y < h.y - 3.35f) break;
          else if (const vec2 l = local(h, {w.x, w.z}); fabsf(l.x) > h.hl - HWALL || fabsf(l.y) > h.hw - HWALL) break;
        gap[i].push_back({Gap::WELL, e ? d.back() - s : 0, e ? d.back() : s, h.y});
      }
    }
    if (const Shaft *q = shaftOf(i)) gap[i].push_back({Gap::SHAFT, q->at - q->open, q->at + q->open, onWay(i, q->at).y});
    for (int k = 0; k + 1 < n; k++) {
      const vec2 a = pt(i, k), b = pt(i, k + 1);
      Cell c;
      c.L = std::max(.01f, len(b - a)), c.u = (b - a) * (1 / c.L), c.v = right(c.u), c.o = a, c.w = w, c.side = 3, c.seg = (short)k;
      c.y0 = T[k].y, c.y1 = T[k + 1].y;
      const float rise = fabsf(c.y1 - c.y0);
      bool flat_ = false;
      for (auto &b : belt) flat_ |= b.i == i && b.k == k;
      c.kind = rise < .011f ? flat_ ? RIDES : LEVEL : (q.flags & 1) && rise > 3 ? RIDES : STEPS;
      float more[2] = {0, 0};
      for (int e = 0; e < 2; e++)
        if (k == (e ? n - 2 : 0) && !inner[e] && end[e].kind != RoomNode::WAY && !(stub[i] >> e & 1)) {
          vec2 m;
          float at_;
          more[e] = plane(i, e, &m, &at_) ? std::max(.7f, w * slant(dot(m, c.u)) + .1f) : .7f;
        }
      const vec2 A = a - c.u * more[0], B = b + c.u * more[1];
      c.add(A - c.v * w), c.add(B - c.v * w), c.add(B + c.v * w), c.add(A + c.v * w);
      for (int e = 0; e < 2; e++) {
        vec2 m;
        float at_;
        if (more[e] > 0 && plane(i, e, &m, &at_)) c.cut(m, at_ - (end[e].kind == RoomNode::MOUTH ? .01f : 0));  // under the first step of the stairs to the street
      }
      o.push_back(c);
    }
    for (int k = 1; k + 1 < n; k++) {  // the outer side of every bend: three faces that all lie w from the corner
      const Cell a = o[k - 1], b = o[k];
      const float t = wrapPi(atan2f(b.u.y, b.u.x) - atan2f(a.u.y, a.u.x));
      const vec2 P = pt(i, k);
      if (fabsf(t) < .03f) {  // hardly one: both end at the same line across
        const vec2 m = norm(a.v + b.v) * (w / cosf(t * .5f));
        for (Cell *c : {&o[k - 1], &o[k]})
          for (int j = 0; j < c->n; j++)
            for (float s : {-1.f, 1.f})
              if (len(c->p[j] - (P + c->v * (w * s))) < .02f) c->p[j] = P + m * s;
        continue;
      }
      const float g = -sgn(t), r = w / cosf(t * .25f);
      const float f = atan2f(a.v.y * g, a.v.x * g);  // where the outer side of the first piece looks; it turns with the way
      auto on = [&](float turn, float R) { return P + dirOf(f + turn) * R; };
      const vec2 edge[4] = {on(0, w), on(t * .25f, r), on(t * .75f, r), on(t, w)};
      for (int j = 0; j < 3; j++) {
        Cell c;
        c.v = dirOf(f + t * (j * .5f)), c.u = {c.v.y, -c.v.x}, c.o = P, c.w = w, c.side = 1, c.kind = CORNER, c.seg = (short)k, c.y0 = c.y1 = T[k].y;
        const vec2 A = edge[j], B = edge[j + 1];
        c.add(P);
        if ((A.x - P.x) * (B.y - P.y) - (A.y - P.y) * (B.x - P.x) > 0) c.add(A), c.add(B); else c.add(B), c.add(A);
        o.push_back(c);
      }
    }
    for (int k = 1; k + 1 < n; k++) {  // On the inner side of a bend the square end of a level piece reaches into the next one. Where steps begin there it would lie over them, or its floor be missing: there it ends on the line that halves the corner
      const vec2 P = pt(i, k), m = norm(o[k - 1].u + o[k].u);
      const float t = fabsf(wrapPi(atan2f(o[k].u.y, o[k].u.x) - atan2f(o[k - 1].u.y, o[k - 1].u.x))), far = w * (t < PI / 2 ? sinf(t) : 1.f);
      if (t < .1f || t > 2.6f) continue;
      auto steps = [&](int j, int to) {
        for (float s = 0; j >= 0 && j + 1 < n && s < far; s += o[j].L, j += to)
          if (fabsf(o[j].y1 - o[j].y0) > .011f) return true;
        return false;
      };
      if (o[k - 1].kind == LEVEL && steps(k, 1)) o[k - 1].cut(m * -1.f, -dot(m, P)), o[k - 1].mitre = true;
      if (o[k].kind == LEVEL && steps(k - 1, -1)) o[k].cut(m, dot(m, P)), o[k].mitre = true;
    }
    for (auto &g : gap[i])
      for (auto &c : o) {
        const float s = d[c.seg];
        if (c.kind == CORNER ? s < g.s0 - .01f || s > g.s1 + .01f : s > g.s1 - .01f || s + c.L < g.s0 + .01f) continue;
        c.gap = (int8_t)g.kind, c.gy = g.y;
        c.g0 = c.kind == CORNER || g.s0 < s + .01f ? -9 : g.s0 - s, c.g1 = c.kind == CORNER || g.s1 > s + c.L - .01f ? c.L + 9 : g.s1 - s;
      }
  }
  static Door doorOf(const RoomHallRow &h, vec2 p, vec2 before) {  // which wall of the hall a way ends at. before: the point before its last
    const vec2 l = local(h, p);
    Door d{-1, 0, -1, 0, 0, 0, false, l, {0, 0}};
    if (h.kind && fabsf(l.x) < h.hl - 1 && fabsf(l.y) < h.hw - 1) {
      d.wall = 4, d.in = true;
      if (const vec2 e = l - local(h, before); len(e) > .01f) d.d = norm(e);
      return d;
    }
    const float gap[4] = {fabsf(l.x - h.hl), fabsf(l.x + h.hl), fabsf(l.y - h.hw), fabsf(l.y + h.hw)};
    for (int k = 1; k < 4; k++)
      if (gap[k] < gap[d.wall]) d.wall = k;
    d.at = d.wall < 2 ? l.y : l.x;
    d.in = d.wall == 1 || (d.wall > 1 && l.x < h.gate);
    const vec2 n = outOf(d.wall);
    d.p = d.wall < 2 ? vec2{n.x * h.hl, d.at} : vec2{d.at, n.y * h.hw}, d.d = n * -1.f;
    return d;
  }
  // Where a way ends in the side wall so close to the street that no room would be left behind the gates, they stand further in, and it has a walk of its own past them, behind glass.
  struct Aside {
    static constexpr float W = 2.3f;  // its width
    float s = 0, to = 0;              // on which side, 0: there is none; it reaches from the gates so far
  };
  std::vector<Aside> aside;
  bool inner(int i) const {  // a hall where only ways between the lines meet: nobody comes from the street, so it has no gates
    if (ROOM_HALL[i].kind) return false;
    for (auto &d : door[i])
      if (!d.in) return false;
    return true;
  }
  bool past(int i, const Door &d) const { return aside[i].s && d.wall > 1 && d.wall < 4 && d.in && outOf(d.wall).y * aside[i].s > 0 && d.at + d.hw > gate[i] - .9f; }  // does it end in such a walk?
  bool behind(int i, const Door &d) const { return aside[i].s && d.wall == 0 && d.at * aside[i].s > ROOM_HALL[i].hw - HWALL - Aside::W - .6f; }  // a door to the street right behind it
  vec2 pastEnd(int i) const { return {gate[i] - 1.f, aside[i].s * (ROOM_HALL[i].hw - HWALL - Aside::W * .5f)}; }  // where one comes out of that walk
  // Where one can walk through the gates of a hall. They stand in a row across it; what is left on both sides is fenced off.
  struct Gates {
    int n;
    float pitch, from, mid;  // mid: of the row, 0 in the middle of the hall
    float lane(int i) const { return from + pitch * i; }
    int nearest(float v) const { return std::max(0, std::min(n - 1, (int)lroundf((v - from) / pitch))); }
  };
  Gates gates(int i) const {
    const RoomHallRow &h = ROOM_HALL[i];
    const int n = std::max(2, std::min(6, (int)((h.hw - HWALL) * 2 / 1.75f)));
    const float mid = aside[i].s * -.5f * Aside::W;
    return {n, 1.2f, mid - (n - 1) * .6f, mid};
  }
  vec4 well(int i, const Door &d) const {  // the hole in the floor of a hall that its stairs come up through: from u to u, from v to v
    const RoomHallRow &h = ROOM_HALL[i];
    vec4 o{1e9f, -1e9f, 1e9f, -1e9f};
    const float w = cell[d.way][0].w;
    for (auto &g : gap[d.way])
      if (g.kind == Gap::WELL && (d.end ? g.s1 > run[d.way].back() - .01f : g.s0 < .01f))
        for (float s = g.s0;; s += .2f) {
          vec2 u;
          const vec3 p = onWay(d.way, std::min(s, g.s1), &u);
          for (float v : {-w, w}) {
            const vec2 l = local(h, vec2{p.x, p.z} + right(u) * v);
            o = {std::min(o.x, l.x), std::max(o.y, l.x), std::min(o.z, l.y), std::max(o.w, l.y)};
          }
          if (s >= g.s1) break;
        }
    const float U = h.hl - HWALL, V = h.hw - HWALL;
    return {std::max(o.x, -U), std::min(o.y, U), std::max(o.z, -V), std::min(o.w, V)};
  }
  int gatesIn(int i) const {  // the piece of a way that has gates in it: its longest level one
    if (!(ROOM_WAY[i].flags & 2)) return -1;
    int b = -1;
    for (int k = 0; k < (int)cell[i].size(); k++)
      if (cell[i][k].kind == LEVEL && cell[i][k].L > 3 && (b < 0 || cell[i][k].L > cell[i][b].L)) b = k;
    return b;
  }

  // Takes out what leads nowhere as long as some lines do not run: step by step every room from which fewer than two ways lead on.
  void prune() {
    hall.assign(NH, 0), way.assign(NW, 0), mouth.assign(NM, 0), open.assign(NG, 0);
    for (int i = 0; i < NS; i++)
      if (const int g = metroRooms().group[i]; g >= 0 && runs(i)) open[g] = 1;
    for (int i = 0; i < NH; i++) hall[i] = open[ROOM_HALL[i].group] && (!ROOM_HALL[i].kind || runs(ROOM_HALL[i].stn));
    for (int i = 0; i < NW; i++) way[i] = open[ROOM_WAY[i].group];
    for (int i = 0; i < NM; i++) mouth[i] = open[ROOM_MOUTH[i].group] && !(ROOM_MOUTH[i].no == 9 && !strcmp(ROOM_GROUP[ROOM_MOUTH[i].group].name, "Saint-Lazare"));  // Cour du Havre, closed for good
    for (bool more = true; more;) {
      more = false;
      std::vector<int> h(NH, 0), w(NW, 0);
      auto good = [&](int v) {
        const RoomNode e = RoomNode::of(v);
        return e.kind == RoomNode::HALL ? hall[e.i] : e.kind == RoomNode::WAY ? way[e.i] : e.kind == RoomNode::MOUTH ? mouth[e.i] : (uint8_t)runs(e.i);
      };
      for (int i = 0; i < NW; i++) {
        if (!way[i]) continue;
        for (int v : {ROOM_WAY[i].a, ROOM_WAY[i].b}) {
          const RoomNode e = RoomNode::of(v);
          w[i] += good(v);
          if (e.kind == RoomNode::HALL) h[e.i]++;
          if (e.kind == RoomNode::WAY) w[e.i]++;
        }
      }
      for (int i = 0; i < NM; i++) {
        const RoomMouthRow &m = ROOM_MOUTH[i];
        if (mouth[i] && (m.kind ? !hall[m.hall] : !way[m.way])) mouth[i] = 0, more = true;
        if (mouth[i] && m.kind) h[m.hall]++;
      }
      for (int i = 0; i < NH; i++)
        if (hall[i] && h[i] < 2) hall[i] = 0, more = true;
      for (int i = 0; i < NW; i++)
        if (way[i] && w[i] < 2) way[i] = 0, more = true;
    }
  }
  void islands() {  // and what does not hang together with any platform
    std::vector<int> up(3 * NW + 3 * NH + 3 * NM);
    for (size_t i = 0; i < up.size(); i++) up[i] = (int)i;
    std::function<int(int)> top = [&](int i) { return up[i] == i ? i : up[i] = top(up[i]); };
    std::vector<uint8_t> has(up.size(), 0);
    auto id = [&](const RoomNode &e) { return e.kind == RoomNode::HALL ? e.i : e.kind == RoomNode::WAY ? NH + e.i : NH + NW + e.i; };
    for (int pass = 0; pass < 2; pass++) {
      for (int i = 0; i < NW; i++)
        if (way[i])
          for (int v : {ROOM_WAY[i].a, ROOM_WAY[i].b})
            if (const RoomNode e = RoomNode::of(v); e.kind == RoomNode::PLATFORM) {
              if (pass && runs(e.i)) has[top(NH + i)] = 1;
            } else if (!pass && live(v)) up[top(id(e))] = top(NH + i);
      for (int i = 0; i < NM; i++)
        if (!pass && mouth[i]) up[top(NH + NW + i)] = top(ROOM_MOUTH[i].kind ? ROOM_MOUTH[i].hall : NH + ROOM_MOUTH[i].way);
    }
    for (int i = 0; i < NH; i++) hall[i] &= has[top(i)];
    for (int i = 0; i < NW; i++) way[i] &= has[top(NH + i)];
    for (int i = 0; i < NM; i++) mouth[i] &= has[top(NH + NW + i)];
  }
  bool live(int v) const {  // of a node as the tables count them
    const RoomNode e = RoomNode::of(v);
    return e.kind == RoomNode::HALL ? hall[e.i] : e.kind == RoomNode::WAY ? way[e.i] : e.kind == RoomNode::MOUTH ? mouth[e.i] : runs(e.i);
  }
  vec3 onWay(int i, float s, vec2 *u = nullptr) const {
    const auto &d = run[i];
    size_t k = std::upper_bound(d.begin(), d.end(), s) - d.begin();
    k = std::max<size_t>(1, std::min(k, d.size() - 1));
    const float t = sat((s - d[k - 1]) / std::max(1e-4f, d[k] - d[k - 1]));
    const RoomPoint &a = path[i][k - 1], &b = path[i][k];
    if (u) *u = norm(vec2{b.x - a.x, b.z - a.z});
    return {lerp(a.x, b.x, t), lerp(a.y, b.y, t), lerp(a.z, b.z, t)};
  }
  float along(int i, vec2 p, float *off = nullptr) const {  // how far along a way that is, and how far beside it
    float best = 1e9f, o = 0;
    for (size_t k = 1; k < run[i].size(); k++) {
      const vec2 a = pt(i, (int)k - 1), b = pt(i, (int)k), e = b - a;
      const float L = std::max(1e-4f, len(e)), t = clampf(dot(p - a, e) / L, 0, L), d = len(a + e * (t / L) - p);
      if (d < best) best = d, o = run[i][k - 1] + t;
    }
    if (off) *off = best;
    return o;
  }
  static vec3 street(const RoomMouthRow &m) {  // where one stands before the stairs, or before the door
    const vec2 p = m.kind ? world(m, std::max(1.f, DoorSteps(m).end + .35f), 0) : world(m, 3.6f, 0);
    return {p.x, m.kind ? terrainY(p.x, p.y) : m.y + CURB, p.y};
  }
  void link(Net &g, int a, int b, float L, int way_, int hall_) {
    g.out[a].push_back({b, L, way_, hall_});
    g.out[b].push_back({a, L, way_, hall_});
  }
  void weave(int gi) {  // the net of one name
    const RoomGroupRow &G = ROOM_GROUP[gi];
    Net &g = net[gi];
    if (!open[gi]) return;
    auto put = [&](const Spot &s) {
      g.spot.push_back(s);
      g.out.push_back({});
      return (int)g.spot.size() - 1;
    };
    std::map<int, int> quay_;  // spots on platforms
    std::vector<std::vector<int>> inHall(G.hall1 - G.hall0);
    std::vector<int> onto[2];
    for (int e : {0, 1}) onto[e].assign(G.way1 - G.way0, -1);
    std::vector<std::vector<int>> on(G.way1 - G.way0);
    for (int i = G.way0; i < G.way1; i++) {
      if (!way[i]) continue;
      auto &v = on[i - G.way0];
      auto spot = [&](float s) {
        Spot q;
        q.p = onWay(i, s), q.way = i, q.s = s;
        return put(q);
      };
      v.push_back(spot(stub[i] & 1 ? .8f : 0));  // not in the wall where it is walled up
      std::vector<float> at_;
      for (auto &j : join[i]) at_.push_back(j.s);
      std::sort(at_.begin(), at_.end());
      for (float s : at_)
        if (s - g.spot[v.back()].s > .05f) v.push_back(spot(s));
      v.push_back(spot(run[i].back() - (stub[i] & 2 ? .8f : 0)));
      for (size_t k = 1; k < v.size(); k++) link(g, v[k - 1], v[k], g.spot[v[k]].s - g.spot[v[k - 1]].s, i, -1);
      onto[0][i - G.way0] = v[0], onto[1][i - G.way0] = v.back();
    }
    for (int i = G.way0; i < G.way1; i++) {
      if (!way[i]) continue;
      for (int e : {0, 1}) {
        const int me = onto[e][i - G.way0], v = e ? ROOM_WAY[i].b : ROOM_WAY[i].a;
        const RoomNode q = RoomNode::of(v);
        if (!live(v)) continue;
        if (q.kind == RoomNode::HALL) {
          g.spot[me].hall = q.i;
          for (size_t k = 0; k < door[q.i].size(); k++)
            if (door[q.i][k].way == i && door[q.i][k].end == e) g.spot[me].door = (int)k;
          inHall[q.i - G.hall0].push_back(me);
        } else if (q.kind == RoomNode::WAY) {
          const float s = along(q.i, {g.spot[me].p.x, g.spot[me].p.z});
          int b = -1;
          for (int k : on[q.i - G.way0])
            if (b < 0 || fabsf(g.spot[k].s - s) < fabsf(g.spot[b].s - s)) b = k;
          link(g, me, b, 0, i, -1);
        } else if (q.kind == RoomNode::PLATFORM) {
          const int key = q.i * 4 + q.side + 1;
          if (!quay_.count(key)) {
            Spot s;
            s.p = {RAIL_STN[q.i].x, RAIL_STN[q.i].y, RAIL_STN[q.i].z}, s.stn = q.i, s.side = q.side;
            quay_[key] = put(s);
          }
          link(g, me, quay_[key], std::max(1.f, len(vec2{g.spot[me].p.x - RAIL_STN[q.i].x, g.spot[me].p.z - RAIL_STN[q.i].z})), -1, -1);
        }
      }
    }
    for (int i = G.mouth0; i < G.mouth1; i++) {
      if (!mouth[i]) continue;
      const RoomMouthRow &m = ROOM_MOUTH[i];
      Spot s;
      s.p = street(m), s.mouth = i;
      if (m.kind) {
        s.hall = m.hall;
        for (size_t k = 0; k < door[m.hall].size(); k++)
          if (door[m.hall][k].mouth == i) s.door = (int)k;
        inHall[m.hall - G.hall0].push_back(put(s));
      } else {
        const int me = put(s), w = m.way - G.way0;
        link(g, me, RoomNode::of(ROOM_WAY[m.way].a).kind == RoomNode::MOUTH ? onto[0][w] : onto[1][w], m.run + .7f, -1, -1);
      }
    }
    for (int h = G.hall0; h < G.hall1; h++) {
      auto &v = inHall[h - G.hall0];
      for (size_t a = 0; a < v.size(); a++)
        for (size_t b = 0; b < a; b++) {
          std::vector<vec3> p;
          through(h, g.spot[v[a]].door, g.spot[v[b]].door, p);
          float L = 0;
          for (size_t k = 1; k < p.size(); k++) L += len(flat(p[k] - p[k - 1]));
          link(g, v[a], v[b], L, -1, h);
        }
    }
    for (int i = 0; i < (int)g.spot.size(); i++)
      if (g.spot[i].mouth >= 0 || g.spot[i].stn >= 0) g.goal.push_back(i);
    g.next.resize(g.goal.size()), g.far.resize(g.goal.size());
    for (size_t k = 0; k < g.goal.size(); k++) search(g, g.goal[k], g.far[k], &g.next[k]);
  }
  static void search(const Net &g, int from, std::vector<float> &far_, std::vector<short> *next_) {  // nobody goes up to the street or along a platform to get somewhere else, if he can help it
    std::vector<std::pair<float, int>> q{{0.f, from}};
    far_.assign(g.spot.size(), 1e9f);
    if (next_) next_->assign(g.spot.size(), -1);
    far_[from] = 0;
    while (!q.empty()) {
      std::pop_heap(q.begin(), q.end(), std::greater<>());
      const auto [d, i] = q.back();
      q.pop_back();
      if (d > far_[i]) continue;
      const bool costs = i != from && (g.spot[i].mouth >= 0 || g.spot[i].stn >= 0);
      for (auto &e : g.out[i]) {
        const float f = d + e.len + (costs ? 400 : 0);
        if (f >= far_[e.to]) continue;
        far_[e.to] = f;
        if (next_)
          for (size_t k = 0; k < g.out[e.to].size(); k++)
            if (const Step &b = g.out[e.to][k]; b.to == i && b.way == e.way && b.hall == e.hall) (*next_)[e.to] = (short)k;
        q.push_back({f, e.to});
        std::push_heap(q.begin(), q.end(), std::greater<>());
      }
    }
  }
  // On foot across a hall from one door to another, through the gates if they lie between.
  void through(int h, int a, int b, std::vector<vec3> &o, float side = 0) const {
    const RoomHallRow &q = ROOM_HALL[h];
    vec4 pit{1, -1, 0, 0};  // stairs come up through its floor: one walks round them
    for (auto &d : door[h])
      if (d.wall == 4) pit = well(h, d), pit = {pit.x - .4f, pit.y + .4f, pit.z - .4f, pit.w + .4f};
    vec2 was{1e9f, 0};
    auto put = [&](vec2 l) {
      auto add = [&](vec2 l_) {
        const vec2 p = world(q, l_.x, l_.y);
        o.push_back({p.x, q.y, p.y});
      };
      if (pit.x < pit.y && was.x < 1e8f) {
        float t0 = 0, t1 = 1;
        const vec2 d = l - was;
        for (int k = 0; k < 2; k++) {
          const float s = k ? was.y : was.x, v = k ? d.y : d.x, lo = k ? pit.z : pit.x, hi = k ? pit.w : pit.y;
          if (fabsf(v) < 1e-5f) {
            if (s <= lo || s >= hi) t1 = -1;
          } else
            t0 = std::max(t0, std::min((lo - s) / v, (hi - s) / v)), t1 = std::min(t1, std::max((lo - s) / v, (hi - s) / v));
        }
        const bool from = was.x > pit.x && was.x < pit.y && was.y > pit.z && was.y < pit.w, to = l.x > pit.x && l.x < pit.y && l.y > pit.z && l.y < pit.w;
        if (t1 - t0 > .02f && !from && !to) {
          const float V = q.hw - HWALL - .35f, m = (was.y + l.y) * .5f - (pit.z + pit.w) * .5f;
          const float v = (m >= 0 && pit.w < V) || pit.z < -V ? std::min(V, pit.w + .05f) : std::max(-V, pit.z - .05f);
          const bool up = d.x > 0;
          add({up ? pit.x : pit.y, v}), add({up ? pit.y : pit.x, v});
        }
      }
      add(l), was = l;
    };
    if (a < 0 || b < 0) return;
    const Door &A = door[h][a], &B = door[h][b];
    const float off = A.wall == B.wall && A.wall < 4 ? 2.f : 1.3f;  // along one wall he keeps clear of the machines at it
    const vec2 p = doorAt(q, A, off), r = doorAt(q, B, off);
    put(doorAt(q, A, 0)), put(p);
    if (A.wall == 4 && B.wall == 4) return;
    if (past(h, A)) put(pastEnd(h));
    if (behind(h, A)) put({q.hl - HWALL - .95f, aside[h].s * (q.hw - HWALL - Aside::W - .9f)});
    if (A.in != B.in) {
      const Gates g = gates(h);
      const float G_ = gate[h], t = sat((G_ - p.x) / (fabsf(r.x - p.x) < .01f ? .01f : r.x - p.x)), v = g.lane(g.nearest(lerp(p.y, r.y, t) + side)), w = A.in ? 1.f : -1.f;
      put({G_ - w * 1.1f, v}), put({G_ + w * 1.1f, v});
    }
    if (past(h, B)) put(pastEnd(h));
    if (behind(h, B)) put({q.hl - HWALL - .95f, aside[h].s * (q.hw - HWALL - Aside::W - .9f)});
    put(r), put(doorAt(q, B, 0));
  }
  // Does the way from a spot to a goal go over a platform he does not stand on yet? Nobody is sent to the street like that: the exits that lie behind trains are told where one can walk to them.
  bool overPlatform(int gi, int from, int goal) const {
    const Net &g = net[gi];
    for (int i = from, n = 0; n < 300 && g.next[goal][i] >= 0; n++) {
      i = g.out[i][g.next[goal][i]].to;
      if (g.spot[i].stn >= 0) return true;
    }
    return false;
  }
  // The way on foot from a spot to one of the goals of its net: points and how one gets to each, 0 walking, 1 on stairs, 2 on an escalator, 3 through a gate. right_: people keep so far to the right.
  void walk(int gi, int from, int goal, std::vector<vec3> &o, std::vector<int> &kind, float right_ = 0) const {
    const Net &g = net[gi];
    auto put = [&](vec3 p, int k) {
      if (!o.empty() && len(p - o.back()) < .03f) return;
      o.push_back(p), kind.push_back(k);
    };
    for (int i = from, n = 0; n < 300; n++) {
      const Spot &a = g.spot[i];
      const int k = g.next[goal][i];
      if (k < 0) {
        if (a.mouth >= 0 || a.way >= 0) put(a.p, 0);
        for (size_t j = 1; j < o.size(); j++)  // off an escalator and onto one straight ahead: the rail between the two begins at the middle of the door
          if (kind[j] == 2) {
            if (j + 2 < o.size() && kind[j + 1] != 2 && len(o[j + 1] - o[j]) < .9f) o.erase(o.begin() + j + 1), kind.erase(kind.begin() + j + 1);
            if (j > 2 && kind[j - 1] != 2 && len(o[j - 1] - o[j - 2]) < .9f) o.erase(o.begin() + j - 2), kind.erase(kind.begin() + j - 2), j--;
          }
        return;
      }
      const Step &e = g.out[i][k];
      const Spot &b = g.spot[e.to];
      if (a.way >= 0 && b.stn >= 0)
        for (auto &p : landing(a.way, a.s > .01f)) put(p, 0);
      if (e.way >= 0 && a.way == e.way && b.way == e.way) {  // along a way
        const auto &d = run[e.way];
        const int g_ = gatesIn(e.way);
        const float w = b.s > a.s ? 1.f : -1.f, wide = inside(ROOM_WAY[e.way].hw);
        std::vector<float> s{a.s};
        for (size_t j = 0; j < d.size(); j++) {
          const size_t q = w > 0 ? j : d.size() - 1 - j;
          if ((d[q] - a.s) * w > .02f && (b.s - d[q]) * w > .02f) s.push_back(d[q]);
        }
        if (g_ >= 0) {
          const float m = d[cell[e.way][g_].seg] + cell[e.way][g_].L * .5f;
          if ((m - a.s) * w > 1.2f && (b.s - m) * w > 1.2f) s.push_back(m - 1.1f), s.push_back(m + 1.1f);
        }
        s.push_back(b.s);
        std::sort(s.begin(), s.end(), [&](float p, float q) { return (p - q) * w < 0; });
        for (size_t j = 0; j < s.size(); j++) {
          vec2 u, v;
          vec3 p = onWay(e.way, s[j], &u);
          const float mid = j ? (s[j] + s[j - 1]) * .5f : s[j];
          onWay(e.way, mid, &v);
          if (j && j + 1 < s.size()) u = norm(u + v);  // in a bend halfway between its two arms
          int kd = 0, seg = 0;
          while (seg + 2 < (int)d.size() && d[seg + 1] < mid) seg++;
          if (j) kd = cell[e.way][seg].kind == STEPS ? 1 : cell[e.way][seg].kind == RIDES ? 2 : 0;
          bool rides = kd == 2;
          if (j + 1 < s.size()) {  // or does one get on here?
            int q = 0;
            const float m2 = (s[j] + s[j + 1]) * .5f;
            while (q + 2 < (int)d.size() && d[q + 1] < m2) q++;
            rides |= cell[e.way][q].kind == RIDES;
          }
          const bool gate = g_ >= 0 && fabsf(s[j] - d[cell[e.way][g_].seg] - cell[e.way][g_].L * .5f) < 1.2f;
          const vec2 r = right(u) * w * (rides ? .70f : gate ? 0.f : std::min(right_, wide - .45f));
          p.x += r.x, p.z += r.y;
          put(p, kd);
        }
      } else if (e.hall >= 0) {
        std::vector<vec3> p;
        through(e.hall, a.door, b.door, p, right_);
        for (auto &q : p) put(q, 0);
        if (b.mouth >= 0) put(b.p, 0);
      } else if (a.stn >= 0 && i != from) {  // along a platform from one way to another
        auto side = [&](const Spot &s) { return s.way < 0 ? std::vector<vec3>() : landing(s.way, s.s > .01f); };
        const auto to = side(b);
        const vec2 p0{o.back().x, o.back().z}, p1 = to.empty() ? vec2{b.p.x, b.p.z} : vec2{to.back().x, to.back().z};
        for (vec2 p : beside(a.stn, p0, p1)) put({p.x, a.p.y, p.y}, 0);
        for (size_t j = to.size(); j-- > 0;) put(to[j], 0);
      } else if (a.mouth >= 0 || b.mouth >= 0) {  // the stairs of an opening
        const RoomMouthRow &m = ROOM_MOUTH[a.mouth >= 0 ? a.mouth : b.mouth];
        const float v = std::min(right_, .6f) * (a.mouth >= 0 ? -1 : 1);
        const vec2 t = world(m, 2.9f, v), f = world(m, 2.9f - m.run, v);
        const vec3 T{t.x, m.y + CURB, t.y}, F{f.x, m.floor, f.y};
        if (a.mouth >= 0) put(a.p, 0), put(T, 0), put(F, 1); else put(F, 0), put(T, 1), put(b.p, 0);
      }
      i = e.to;
    }
  }

  RoomGraph() {
    prune(), islands();
    path.resize(NW), cell.resize(NW), gap.resize(NW), airy.assign(NW, 0), pit.assign(NS, 0), gate.resize(NH), run.resize(NW), join.resize(NW), door.resize(NH), net.resize(NG), at.resize((size_t)GX_ * GZ_);
    for (int i = 0; i < NH; i++) gate[i] = ROOM_HALL[i].gate;
    aside.assign(NH, {});
    axis.resize(NS);
    for (int i = 0; i < NS; i++) axis[i].x = RAIL_STN[i].x, axis[i].z = RAIL_STN[i].z, axis[i].yaw = RAIL_STN[i].yaw, axis[i].y = RAIL_STN[i].y, axis[i].half = RAIL_STN[i].half;
    for (auto &l : RAIL_LINE)
      for (int k = l.part0; k < l.part1; k++)
        if (const RailPartRow &q = RAIL_PART[k]; !q.kind) {
          vec2 a, b;
          track(l, q.s0, &a), track(l, q.s1, &b);
          const float t = atan2f(turn(a, b), dot(a, b)) / (q.s1 - q.s0);  // as MetroStation::bend
          axis[q.flags].bend = fabsf(t) < 1e-6f ? 0 : t / (1 + t * q.gap0 * .5f);
        }
    stub.assign(NW, 0);
    for (int i = 0; i < NW; i++)
      if (way[i]) stub[i] = (live(ROOM_WAY[i].a) ? 0 : 1) | (live(ROOM_WAY[i].b) ? 0 : 2);
    for (int i = 0; i < NW; i++)
      if (way[i]) shape(i);
    for (int i = 0; i < NW; i++) {
      if (!way[i]) continue;
      for (int e : {0, 1}) {
        const int v = e ? ROOM_WAY[i].b : ROOM_WAY[i].a;
        if (!live(v)) continue;
        const RoomNode q = RoomNode::of(v);
        const vec2 p = last(i, e);
        if (q.kind == RoomNode::WAY) join[q.i].push_back({i, e, along(q.i, p)});
        if (q.kind == RoomNode::HALL) {
          Door d = doorOf(ROOM_HALL[q.i], p, pt(i, e ? (int)path[i].size() - 2 : 1));
          d.way = i, d.end = e, d.w = inside(ROOM_WAY[i].hw), d.hw = d.w;
          if (d.wall < 4) {  // a wide way may reach beyond the corner of the hall: the door is what lies inside
            const vec2 c = dirOf(ROOM_HALL[q.i].yaw), g = norm(p - pt(i, e ? (int)path[i].size() - 2 : 1)), l{dot(g, c), dot(g, right(c))};  // the way it comes, which may be aslant
            const float over_ = d.wall < 2 ? l.x : l.y, off = d.wall < 2 ? l.y : l.x;
            d.k = clampf(fabsf(over_), .5f, 1), d.at += off / d.k * HWALL, d.mid = d.at, d.hw = d.w / d.k;
            const float W = (d.wall < 2 ? ROOM_HALL[q.i].hw : ROOM_HALL[q.i].hl) - HWALL, lo = std::max(d.at - d.hw, -W), hi = std::min(d.at + d.hw, W);
            d.at = (lo + hi) * .5f, d.hw = (hi - lo) * .5f, (d.wall < 2 ? d.p.y : d.p.x) = d.at;
          }
          if (d.wall == 4) gate[q.i] = std::min(ROOM_HALL[q.i].hl - 2.6f, std::max(gate[q.i], well(q.i, d).y + 1.9f));  // beyond the hole
          door[q.i].push_back(d);
        }
      }
    }
    for (int i = 0; i < NM; i++)
      if (mouth[i] && ROOM_MOUTH[i].kind) {
        const vec2 at_{ROOM_MOUTH[i].x, ROOM_MOUTH[i].z};
        Door d = doorOf(ROOM_HALL[ROOM_MOUTH[i].hall], at_, at_);
        d.mouth = i, d.hw = .95f, d.in = false;
        door[ROOM_MOUTH[i].hall].push_back(d);
      }
    for (int i = 0; i < NH; i++) {  // room to walk between the gates and the wall towards the street, as far as the doors in the side walls let them move
      const RoomHallRow &h = ROOM_HALL[i];
      if (!hall[i] || h.kind) continue;
      const float U = h.hl - HWALL;
      if (inner(i)) {
        gate[i] = U + 50;
        continue;
      }
      float lo = -U + 3.2f, hi = U - 4.4f, side[2]{-1e9f, -1e9f};
      bool street[2]{};
      for (auto &d : door[i])
        if (d.wall == 4) lo = std::max(lo, well(i, d).y + 1.9f);
        else if (d.wall > 1 && d.in) side[d.wall - 2] = std::max(side[d.wall - 2], d.at + d.hw);
        else if (d.wall > 1) hi = std::min(hi, d.at - d.hw - .95f), street[d.wall - 2] = true;
      for (int k = 0; k < 2; k++) {  // one side may have a walk of its own
        const float other = std::max(lo, side[1 - k] + .95f), V = h.hw - HWALL, s = outOf(2 + k).y;
        if (std::max(other, side[k] + .95f) <= std::min(gate[i], U - 3.2f) || other > hi || street[k] || side[k] + .30f > U - .1f || lo > -U + 3.3f || h.hw < 6) continue;
        aside[i] = {s, side[k] + .30f}, lo = other;
        break;
      }
      if (!aside[i].s) lo = std::max({lo, side[0] + .95f, side[1] + .95f});
      if (gate[i] > hi) gate[i] = std::min(gate[i], std::max(lo, hi));
    }
    for (int g = 0; g < NG; g++) weave(g);
    house.resize((size_t)MetroRooms::NX * MetroRooms::NZ);
    for (int i = 0; i < NH; i++)
      if (const RoomHallRow &h = ROOM_HALL[i]; hall[i] && h.kind)
        for (int k = 0; k < 9; k++) {
          const float r = len(vec2{h.hl, h.hw}) + 8;  // less than a square, so that its corners tell
          if (const int c = MetroRooms::at(h.x + (k % 3 - 1) * r, h.z + (k / 3 - 1) * r); c >= 0 && (house[c].empty() || house[c].back() != i)) house[c].push_back((short)i);
        }
    auto put = [&](int v, vec2 lo, vec2 hi) {
      for (int b = std::max(0, (int)((lo.y + 4448) / C)); b <= std::min(GZ_ - 1, (int)((hi.y + 4448) / C)); b++)
        for (int a = std::max(0, (int)((lo.x + 5152) / C)); a <= std::min(GX_ - 1, (int)((hi.x + 5152) / C)); a++)
          if (auto &c = at[(size_t)b * GX_ + a]; c.empty() || std::find(c.begin(), c.end(), v) == c.end()) c.push_back(v);
    };
    for (int i = 0; i < NH; i++)
      if (hall[i]) {
        const float r = len(vec2{ROOM_HALL[i].hl, ROOM_HALL[i].hw});
        put(i, vec2{ROOM_HALL[i].x - r, ROOM_HALL[i].z - r}, vec2{ROOM_HALL[i].x + r, ROOM_HALL[i].z + r});
      }
    for (int i = 0; i < NW; i++)
      for (auto &c : cell[i]) {
        vec2 lo{1e9f, 1e9f}, hi{-1e9f, -1e9f};
        for (int k = 0; k < c.n; k++) lo = {std::min(lo.x, c.p[k].x), std::min(lo.y, c.p[k].y)}, hi = {std::max(hi.x, c.p[k].x), std::max(hi.y, c.p[k].y)};
        put(1000000 + i, lo, hi);
      }
    for (int i = 0; i < NM; i++)
      if (mouth[i] && !ROOM_MOUTH[i].kind) {
        const vec2 a = world(ROOM_MOUTH[i], 3, 0), b = world(ROOM_MOUTH[i], 2.9f - ROOM_MOUTH[i].run, 0);
        put(3000000 + i, vec2{std::min(a.x, b.x) - 1.5f, std::min(a.y, b.y) - 1.5f}, vec2{std::max(a.x, b.x) + 1.5f, std::max(a.y, b.y) + 1.5f});
      }
    for (int i = 0; i < NS; i++)
      if (runs(i)) {
        const RailStnRow &s = RAIL_STN[i];
        put(2000000 + i, vec2{s.x - s.half - 10, s.z - s.half - 10}, vec2{s.x + s.half + 10, s.z + s.half + 10});
      }
  }

  // ---- where somebody is ----
  struct Here {
    int kind = -1, i = -1, cell = -1;  // see RoomNode; which piece of a way
  };
  Here find(vec3 p) const {
    Here o;
    const int a = (int)((p.x + 5152) / C), b = (int)((p.z + 4448) / C);
    if (a < 0 || b < 0 || a >= GX_ || b >= GZ_) return o;
    float best = 2.6f, off = 1e9f;  // of two rooms one above the other the one whose floor is nearer below him
    const vec2 q{p.x, p.z};
    auto take = [&](float floor_, int kind, int i, int c, float more = 0) {
      const float d = p.y - floor_;
      if (d < -.9f || d > 3.4f + more) return;
      const float e = fabsf(d - .6f) + (d < -.2f ? 1.f : 0.f);
      if (e < best || o.kind < 0) best = e, o = {kind, i, c};
    };
    for (int v : at[(size_t)b * GX_ + a]) {
      const int i = v % 1000000;
      switch (v / 1000000) {
        case RoomNode::HALL: {
          const RoomHallRow &h = ROOM_HALL[i];
          const vec2 l = local(h, q);
          if (fabsf(l.x) < h.hl && fabsf(l.y) < h.hw) take(h.y, RoomNode::HALL, i, -1, 1);
          break;
        }
        case RoomNode::WAY:
          for (size_t k = 0; k < cell[i].size(); k++)
            if (cell[i][k].has(q, .1f)) take(cell[i][k].floor(q), RoomNode::WAY, i, (int)k);
          break;
        case RoomNode::PLATFORM: {
          const MetroStation &s = axis[i];
          const vec2 l = MetroMap::local(s, q.x, q.y);
          const float e = std::max(0.f, fabsf(l.y) - 6.9f) + fabsf(p.y - s.y) * .5f;  // of two halls side by side, or one above the other, the one between whose walls he is
          if (fabsf(l.x) < s.half + .5f && fabsf(l.y) < 11 && p.y > s.y - 2 && p.y < s.y + 5.5f && (o.kind < 0 || (o.kind == RoomNode::PLATFORM && e < off))) o = {RoomNode::PLATFORM, i, -1}, off = e;
          break;
        }
        default: {
          const RoomMouthRow &m = ROOM_MOUTH[i];
          const vec2 l = local(m, q);
          if (l.x < 2.9f && l.x > 2.9f - m.run && fabsf(l.y) < 1.4f) take(m.y - (2.9f - l.x) * (m.y - m.floor) / m.run, RoomNode::MOUTH, i, -1, 2);
        }
      }
    }
    return o;
  }
  bool holds(vec3 p) const {  // is there a room round this place, with its floor right below it or no lower than the top of a gate?
    const Here h = find(p);
    const vec2 q{p.x, p.z};
    if (h.kind == RoomNode::MOUTH) return fabsf(local(ROOM_MOUTH[h.i], q).y) < 1.1f;  // between its walls, not on them
    if (h.kind == RoomNode::PLATFORM) {  // between the outer walls of the hall
      const MetroStation &s = axis[h.i];
      return fabsf(MetroMap::local(s, p.x, p.z).y) < std::max({6.9f, s.gap * .5f + 2, modernReach(h.i)}) && p.y < s.y + 1.6f;
    }
    const float y = h.kind == RoomNode::HALL ? ROOM_HALL[h.i].y : h.kind == RoomNode::WAY ? cell[h.i][h.cell].floor(q) : 1e9f;
    return p.y > y - .6f && p.y < y + 1.5f;
  }
  bool below(std::initializer_list<vec2> p) const {  // may one walk below one of these places?
    for (vec2 q : p) {
      const int a = (int)((q.x + 5152) / C), b = (int)((q.y + 4448) / C);
      if (a < 0 || b < 0 || a >= GX_ || b >= GZ_) continue;
      for (int v : at[(size_t)b * GX_ + a])
        if (v / 1000000 != RoomNode::PLATFORM) return true;
    }
    return false;
  }
  int groupOf(const Here &h) const { return h.kind == RoomNode::HALL ? ROOM_HALL[h.i].group : h.kind == RoomNode::WAY ? ROOM_WAY[h.i].group : h.kind == RoomNode::MOUTH ? ROOM_MOUTH[h.i].group : h.kind == RoomNode::PLATFORM ? metroRooms().group[h.i] : -1; }
  int stationOf(const Here &h) const {  // the one whose name and line somebody there should read, -2 on the way from one line to another, -1 nowhere
    auto run_ = [&](int s) {  // a line that does not run has no say
      if (runs(s)) return s;
      for (int i = 0; i < NS; i++)
        if (metroRooms().group[i] == metroRooms().group[s] && runs(i)) return i;
      return -1;
    };
    if (h.kind == RoomNode::PLATFORM) return h.i;
    if (h.kind == RoomNode::HALL) return run_(ROOM_HALL[h.i].stn);
    if (h.kind == RoomNode::MOUTH) return ROOM_MOUTH[h.i].kind ? run_(ROOM_HALL[ROOM_MOUTH[h.i].hall].stn) : stationOf({RoomNode::WAY, ROOM_MOUTH[h.i].way, -1});
    if (h.kind != RoomNode::WAY) return -1;
    const RoomWayRow &w = ROOM_WAY[h.i];
    if (w.kind == ROOM_CHANGE) {
      int o = -1;  // where only one of the lines runs, the way belongs to that one
      for (int i = 0; i < NS; i++)
        if (metroRooms().group[i] == w.group && runs(i)) {
          if (o >= 0 && RAIL_STN[i].line != RAIL_STN[o].line) return -2;
          o = i;
        }
      return o < 0 ? -2 : o;
    }
    for (int v : {w.a, w.b})
      if (const RoomNode n = RoomNode::of(v); n.kind == RoomNode::PLATFORM) return run_(n.i);
    for (int v : {w.b, w.a})
      if (const RoomNode n = RoomNode::of(v); n.kind == RoomNode::HALL) return run_(ROOM_HALL[n.i].stn);
      else if (n.kind == RoomNode::WAY && n.i != h.i) return stationOf({RoomNode::WAY, n.i, -1});
    return -1;
  }

  // ---- how far everything is on foot ----
  struct Reach {  // metres on foot from somebody to rooms: only those of the station he is in, or whose openings he is near
    vec3 p{1e9f, 0, 0};
    bool in = false;
    std::vector<std::pair<int, float>> room;  // 1000000 * kind + number, sorted
    float of(int kind, int i) const {
      const int v = kind * 1000000 + i;
      auto k = std::lower_bound(room.begin(), room.end(), std::make_pair(v, -1.f));
      return k != room.end() && k->first == v ? k->second : 1e9f;
    }
  };
  void spread(const Net &g, std::vector<std::pair<int, float>> from, float most, Reach &o) const {
    std::vector<float> d(g.spot.size(), 1e9f);
    std::vector<std::pair<float, int>> q;
    for (auto &f : from)
      if (f.second < d[f.first]) d[f.first] = f.second, q.push_back({f.second, f.first});
    std::make_heap(q.begin(), q.end(), std::greater<>());
    auto room = [&](int v, float e) { o.room.push_back({v, e}); };
    while (!q.empty()) {
      std::pop_heap(q.begin(), q.end(), std::greater<>());
      const auto [e, i] = q.back();
      q.pop_back();
      if (e > d[i] || e > most) continue;
      const Spot &s = g.spot[i];
      if (s.way >= 0) room(1000000 + s.way, e);
      if (s.hall >= 0) room(s.hall, e);
      if (s.mouth >= 0) room(3000000 + s.mouth, e);
      if (s.stn >= 0) room(2000000 + s.stn, e);
      if (o.in && s.mouth >= 0) continue;
      for (auto &k : g.out[i]) {
        if (k.way >= 0) room(1000000 + k.way, e);
        if (k.hall >= 0) room(k.hall, e);
        if (k.way < 0 && k.hall < 0) {  // the stairs of an opening, or onto a platform: that begins right here, however long it is
          const Spot &t = g.spot[k.to];
          if (t.mouth >= 0) room(3000000 + t.mouth, e);
          if (t.stn >= 0) room(2000000 + t.stn, e);
        }
        if (const float f = e + k.len; f < d[k.to]) {
          d[k.to] = f;
          q.push_back({f, k.to});
          std::push_heap(q.begin(), q.end(), std::greater<>());
        }
      }
    }
  }
  static void tidy(Reach &o) {  // every room once, with the shortest way to it
    std::sort(o.room.begin(), o.room.end());
    o.room.erase(std::unique(o.room.begin(), o.room.end(), [](auto &a, auto &b) { return a.first == b.first; }), o.room.end());
  }
  void reach(vec3 p, bool in, float most, Reach &o) const {
    if (o.in == in && len(p - o.p) < 1.5f) return;
    o.p = p, o.in = in, o.room.clear();
    if (const Here h = find(p); in || overStairs(h)) {
      const int gi = groupOf(h);
      if (gi < 0) {  // in a tunnel: the ways that leave the platforms before and behind him
        for (int s = 0; s < NS; s++) {
          if (fabsf(RAIL_STN[s].x - p.x) + fabsf(RAIL_STN[s].z - p.z) > 260 || !runs(s) || metroRooms().group[s] < 0) continue;
          const Net &g = net[metroRooms().group[s]];
          std::vector<std::pair<int, float>> from;
          for (int i = 0; i < (int)g.spot.size(); i++)
            for (auto &e : g.out[i])
              if (g.spot[i].way >= 0 && g.spot[e.to].stn == s) from.push_back({i, len(vec2{g.spot[i].p.x - p.x, g.spot[i].p.z - p.z}) * .5f});
          spread(g, from, most, o);
        }
        tidy(o);
        return;
      }
      const Net &g = net[gi];
      std::vector<std::pair<int, float>> from;
      const vec2 q{p.x, p.z};
      for (int i = 0; i < (int)g.spot.size(); i++) {
        const Spot &s = g.spot[i];
        const float d = len(vec2{s.p.x, s.p.z} - q);
        if (h.kind == RoomNode::HALL ? s.hall == h.i : h.kind == RoomNode::WAY ? s.way == h.i : h.kind == RoomNode::MOUTH ? s.mouth == h.i || (s.way == ROOM_MOUTH[h.i].way && d < 14) : s.stn == h.i) from.push_back({i, h.kind == RoomNode::PLATFORM ? 0 : d});
        if (h.kind == RoomNode::PLATFORM && s.way >= 0)  // the ends of the ways on this platform
          for (auto &e : g.out[i])
            if (g.spot[e.to].stn == h.i) from.push_back({i, d * .5f});  // one looks far along a platform
      }
      o.room.push_back({h.kind * 1000000 + h.i, 0});
      spread(g, from, most, o);
    } else  // up on the street: what lies behind an opening, the further the nearer he stands to it
      for (int c = 0; c < 9; c++) {
        const int a = (int)((p.x + 5120) / MetroRooms::C) + c % 3 - 1, b = (int)((p.z + 4416) / MetroRooms::C) + c / 3 - 1;
        if (a < 0 || b < 0 || a >= MetroRooms::NX || b >= MetroRooms::NZ) continue;
        for (int m : metroRooms().cell[(size_t)b * MetroRooms::NX + a]) {
          if (!mouth[m]) continue;
          const vec3 s = street(ROOM_MOUTH[m]);
          const float d = std::max(0.f, len(vec2{s.x - p.x, s.z - p.z}) - 2);
          if (d > 45) continue;
          const Net &g = net[ROOM_MOUTH[m].group];
          for (int i = 0; i < (int)g.spot.size(); i++)
            if (g.spot[i].mouth == m) spread(g, {{i, d < 9 ? most - 55 : most - 24}}, most, o);
        }
      }
    tidy(o);
  }

  // ---- what is in sight ----
  // Seen from above every room is a set of convex pieces with holes between them. From the eye through one hole after the other, each narrows what can be seen;
  // whatever nothing is left of stays out of the picture. Heights are left out of it.
  struct Wedge {
    vec2 r, l;
    bool all;
  };
  struct Sight {
    vec3 eye{1e9f, 0, 0};
    std::vector<int> seen, lit, last;  // rooms in sight, and those beside them, whose lamps shine out of a door; last: what was in sight when he was last found in a room
    std::vector<int> trail;            // while it is worked out
    bool rails = true;                 // a platform or the tunnels are among it
    bool room = false;                 // is it known where he is?
    bool wide = true;                  // does he see more of the street than what the openings show?
    struct Out {
      vec2 at;
      Wedge w;
    };
    std::vector<Out> out;  // those openings, and what each shows
    bool has(int kind, int i) const { return std::binary_search(seen.begin(), seen.end(), kind * 1000000 + i); }
    bool shines(int kind, int i) const { return std::binary_search(lit.begin(), lit.end(), kind * 1000000 + i); }
  };
  static float turn(vec2 a, vec2 b) { return a.x * b.y - a.y * b.x; }
  static bool narrow(Wedge &w, vec2 e, vec2 a, vec2 b) {  // through the hole from a to b
    a = a - e, b = b - e;
    const vec2 d = b - a;
    const float L = std::max(.01f, len(d)), off = fabsf(turn(a, d)) / L, t = -dot(a, d) / L;
    if (off < .7f && t > -.7f && t < L + .7f) return true;  // he stands in it
    if (turn(a, b) < 0) std::swap(a, b);
    if (w.all) {
      w = {a, b, false};
      return true;
    }
    const vec2 m = norm(w.l) + norm(w.r);  // as angles from the middle of what he sees so far, which is less than half a turn
    auto turned = [](vec2 p, vec2 q) { return atan2f(turn(p, q), dot(p, q)); };
    const float half = turned(m, w.l), r = turned(m, a), l = r + turned(a, b);
    for (float full : {0.f, TAU})
      if (std::min(half, l - full) - std::max(-half, r - full) > 1e-4f) {
        if (r - full > -half) w.r = a;
        if (l - full < half) w.l = b;
        return true;
      }
    return false;
  }
  // v: the room. from: the way that led there, times two and one more for its far end, never back into that one; for ways: which piece of it he looks into, times four, and
  // the way on: 0 back, 1 both, 2 ahead.
  void look(Sight &o, vec2 e, int v, int from, Wedge w, int deep) const {
    o.seen.push_back(v);
    if (deep > 40 || o.seen.size() > 500) return;
    struct Trail {  // the rooms he looks through, one behind the other
      std::vector<int> &t;
      ~Trail() { t.pop_back(); }
    } trail{o.trail};
    o.trail.push_back(v);
    const int kind = v / 1000000, i = v % 1000000;
    auto on = [&](int to, int entry, vec2 a, vec2 b) {
      Wedge q = w;
      o.lit.push_back(to);
      if (len((a + b) * .5f - e) < 130 && narrow(q, e, a, b)) look(o, e, to, entry, q, deep + 1);
    };
    if (kind == RoomNode::HALL) {
      const RoomHallRow &h = ROOM_HALL[i];
      for (size_t k = 0; k < door[i].size(); k++) {
        const Door &d = door[i][k];
        if (d.mouth >= 0) o.seen.push_back(3000000 + d.mouth);
        if (d.way < 0 || d.way * 2 + d.end == from) continue;
        const vec2 m = doorAt(h, d, .1f), s = d.wall < 2 ? vec2{0, d.hw} : vec2{d.hw, 0};
        on(1000000 + d.way, d.end ? ((int)run[d.way].size() - 2) * 4 : 2, world(h, m.x - s.x, m.y - s.y), world(h, m.x + s.x, m.y + s.y));
      }
    } else if (kind == RoomNode::WAY)
      ahead(o, e, i, from / 4, from % 4 - 1, w, deep);
    else if (kind == RoomNode::PLATFORM) {
      const int g = metroRooms().group[i];
      if (g < 0) return;
      for (int k = ROOM_GROUP[g].way0; k < ROOM_GROUP[g].way1; k++)
        for (int e_ : {0, 1})
          if (const RoomNode n = RoomNode::of(e_ ? ROOM_WAY[k].b : ROOM_WAY[k].a); way[k] && n.kind == RoomNode::PLATFORM && n.i == i && k * 2 + e_ != from) {
            const Cell &c = cell[k][e_ ? run[k].size() - 2 : 0];
            const vec2 p = last(k, e_);
            on(1000000 + k, e_ ? c.seg * 4 : c.seg * 4 + 2, p - c.v * c.w, p + c.v * c.w);
          }
    }
  }
  void ahead(Sight &o, vec2 e, int i, int seg, int way_, Wedge w, int deep) const {  // in piece seg of way i. way_: 0 look on in both directions, else only in this one
    const int n = (int)run[i].size() - 1;
    const Cell &c = cell[i][seg];
    const float s0 = run[i][seg], s1 = run[i][seg + 1];
    if (int mate; shaftOf(i, &mate) && way[mate]) o.seen.push_back(1000000 + mate);  // across the shaft
    auto on = [&](int to, int entry, vec2 a, vec2 b) {
      Wedge q = w;
      o.lit.push_back(to);
      if (len((a + b) * .5f - e) < 130 && narrow(q, e, a, b)) look(o, e, to, entry, q, deep + 1);
    };
    for (auto &j : join[i])
      if (j.s > s0 - 2.2f && j.s < s1 + 2.2f) {
        const Cell &q = cell[j.way][j.end ? run[j.way].size() - 2 : 0];
        const vec2 p = last(j.way, j.end) + q.u * ((j.end ? -1 : 1) * c.w);
        if (std::find(o.trail.begin(), o.trail.end(), 1000000 + j.way) == o.trail.end()) on(1000000 + j.way, j.end ? q.seg * 4 : q.seg * 4 + 2, p - q.v * q.w, p + q.v * q.w);
        else o.lit.push_back(1000000 + j.way);
      }
    for (int d : {-1, 1}) {
      if (way_ && d != way_) continue;
      const vec2 p = pt(i, seg + (d > 0));
      if (d > 0 ? seg + 1 < n : seg > 0) {  // round the next bend
        const Cell &q = cell[i][seg + d];
        vec2 m = norm(c.v + q.v) * (c.w * (std::min(c.L, q.L) < 4 ? 2.6f : 1.45f));  // past a short piece he looks over the corner
        Wedge k = w;
        if (deep < 40 && len(p - e) < 130 && narrow(k, e, p - m, p + m)) ahead(o, e, i, seg + d, d, k, deep + 1);
        continue;
      }
      const RoomNode q = RoomNode::of(d > 0 ? ROOM_WAY[i].b : ROOM_WAY[i].a);
      const int v = q.kind * 1000000 + q.i;
      if (!live(d > 0 ? ROOM_WAY[i].b : ROOM_WAY[i].a)) continue;
      if (q.kind == RoomNode::WAY) {
        const float s = along(q.i, p);
        int k = 0;
        while (k + 2 < (int)run[q.i].size() && run[q.i][k + 1] < s) k++;
        const vec2 at_ = p - c.u * (d * cell[q.i][k].w);
        if (std::find(o.trail.begin(), o.trail.end(), v) == o.trail.end()) on(v, k * 4 + 1, at_ - c.v * c.w, at_ + c.v * c.w);
      } else
        on(v, i * 2 + (d > 0), p - c.v * c.w, p + c.v * c.w);
    }
  }
  bool overStairs(const Here &h) const {  // on a platform in the open, or on its stairs: at Bel-Air it lies so little below the street that his eyes are above it, and yet he looks down the stairs
    auto open_ = [&](int v) { return RoomNode::of(v).kind == RoomNode::PLATFORM && RAIL_STN[RoomNode::of(v).i].air && RAIL_STN[RoomNode::of(v).i].air != 6; };  // what hangs from a viaduct is always drawn
    return h.kind == RoomNode::WAY ? !airy[h.i] && (open_(ROOM_WAY[h.i].a) || open_(ROOM_WAY[h.i].b)) : h.kind == RoomNode::PLATFORM && RAIL_STN[h.i].air && RAIL_STN[h.i].air != 6;
  }
  void sight(vec3 eye, bool in, Sight &o) const {
    if (len(eye - o.eye) < .02f) return;
    o.eye = eye, o.rails = o.room = false, o.seen.clear(), o.lit.clear();
    const vec2 e{eye.x, eye.z};
    const Wedge all{{1, 0}, {1, 0}, true};
    const Here h = find(eye - vec3{0, 1.f, 0});
    if (in || overStairs(h)) {
      if (h.kind >= 0) {
        o.room = true;
        auto from = [&](int i, float more) {
          int was = -1;
          for (auto &c : cell[i])  // in a bend he stands in two pieces at once
            if (const int k = std::min((int)run[i].size() - 2, (int)c.seg); k != was && c.has(e, more) && fabsf(eye.y - 1.6f - c.floor(e)) < (i == h.i ? 9.f : .7f)) look(o, e, 1000000 + i, (was = k) * 4 + 1, all, 0);
          if (was < 0) return false;
          for (auto &j : join[i])  // and what is close by belongs to it in any case
            if (len(last(j.way, j.end) - e) < 6) o.seen.push_back(1000000 + j.way);
          for (int end : {0, 1})
            if (const int v = end ? ROOM_WAY[i].b : ROOM_WAY[i].a; live(v) && len(last(i, end) - e) < 6) o.seen.push_back(RoomNode::of(v).kind * 1000000 + RoomNode::of(v).i);
          return true;
        };
        bool sure = true;
        if (h.kind == RoomNode::WAY) {
          from(h.i, .15f);
          sure = fabsf(eye.y - 1.6f - cell[h.i][h.cell].floor(e)) < .7f;
          for (int v : at[(size_t)((eye.z + 4448) / C) * GX_ + (size_t)((eye.x + 5152) / C)])  // where ways touch, and in the corner of a bend, he may be in the one beside it
            if (v / 1000000 == RoomNode::WAY && v % 1000000 != h.i) sure |= from(v % 1000000, .6f);
        } else
          look(o, e, h.kind * 1000000 + h.i, -1, all, 0);
        if (h.kind == RoomNode::MOUTH) lookIn(o, e, h.i, true);
        if (sure)
          o.last = o.seen;
        else  // that way passes far below him: what he saw a moment ago is still there
          o.seen.insert(o.seen.end(), o.last.begin(), o.last.end());
      } else {  // in a tunnel: the platforms before and behind him; or the camera is caught in a wall, then what was there before
        o.seen = o.last, o.rails = true;
        for (int i = 0; i < NS; i++)
          if (const RailStnRow &s = RAIL_STN[i]; fabsf(s.x - e.x) + fabsf(s.z - e.y) < 260 && fabsf(s.y - eye.y) < 14 && runs(i)) look(o, e, RoomNode::PLATFORM * 1000000 + i, -1, all, 30);
      }
    }
    if (!in)
      for (int c = 0; c < 9; c++) {  // down the openings near him
        const int a = (int)((e.x + 5120) / MetroRooms::C) + c % 3 - 1, b = (int)((e.y + 4416) / MetroRooms::C) + c / 3 - 1;
        if (a < 0 || b < 0 || a >= MetroRooms::NX || b >= MetroRooms::NZ) continue;
        for (int m : metroRooms().cell[(size_t)b * MetroRooms::NX + a])
          if (mouth[m] && len(vec2{ROOM_MOUTH[m].x, ROOM_MOUTH[m].z} - e) < 26) lookIn(o, e, m, false);
      }
    for (int v : o.seen) o.lit.push_back(v), o.rails |= v / 1000000 == RoomNode::PLATFORM;
    for (auto *v : {&o.seen, &o.lit}) std::sort(v->begin(), v->end()), v->erase(std::unique(v->begin(), v->end()), v->end());
  }
  bool daylight(Sight &o, vec3 eye, vec3 fwd) const {  // can anything of the street be seen from a room below it, or the sun on its floor?
    const vec2 e{eye.x, eye.z}, f = norm(vec2{fwd.x, fwd.z} + vec2{1e-6f, 0});
    o.out.clear(), o.wide = true;
    for (int v : o.seen) {
      const int i = v % 1000000;
      switch (v / 1000000) {
        case RoomNode::HALL:
          if (ROOM_HALL[i].kind) return true;
          break;
        case RoomNode::WAY:
          if (airy[i]) return true;
          break;
        case RoomNode::PLATFORM:
          if (RAIL_STN[i].air) return true;
          break;
        default:
          if (const RoomMouthRow &m = ROOM_MOUTH[i]; dot(vec2{m.x, m.z} - e, f) > -10) {
            const float foot = 2.9f - m.run;
            if (m.kind || local(m, e).x > foot - 1.5f) return true;
            vec2 a = world(m, foot, -1.5f) - e, b = world(m, foot, 1.5f) - e;
            if (turn(a, b) < 0) std::swap(a, b);
            o.out.push_back({{m.x, m.z}, {a, b, false}});
          }
      }
    }
    o.wide = false;
    return !o.out.empty();
  }
  static bool shows(const Sight &o, float x0, float x1, float z0, float z1) {  // may something of this piece of the city be seen up the stairs, or throw its shadow on them?
    if (o.wide) return true;
    for (auto &q : o.out) {
      if (len(vec2{std::max({x0 - q.at.x, 0.f, q.at.x - x1}), std::max({z0 - q.at.y, 0.f, q.at.y - z1})}) < 60) return true;
      int right_ = 0, left_ = 0, back = 0;
      for (int k = 0; k < 4; k++) {
        const vec2 c = vec2{k & 1 ? x1 : x0, k & 2 ? z1 : z0} - vec2{o.eye.x, o.eye.z};
        right_ += turn(q.w.r, c) < 0, left_ += turn(q.w.l, c) > 0, back += dot(c, q.w.r + q.w.l) < 0;
      }
      if (right_ < 4 && left_ < 4 && back < 4) return true;
    }
    return false;
  }
  void lookIn(Sight &o, vec2 e, int m, bool on_) const {  // from the stairs of an opening, or from the street over them
    const RoomMouthRow &q = ROOM_MOUTH[m];
    if (q.kind) {
      o.seen.push_back(q.hall);
      for (auto &d : door[q.hall])
        if (d.way >= 0) o.lit.push_back(1000000 + d.way), o.seen.push_back(1000000 + d.way);
      return;
    }
    const vec2 l = local(q, e);
    if (!on_ && l.x < -2.9f) return;  // from behind one sees nothing but the parapet
    const vec2 a = world(q, 2.9f - q.run, -1.1f), b = world(q, 2.9f - q.run, 1.1f);
    Wedge w{{1, 0}, {1, 0}, true};
    const RoomNode n = RoomNode::of(ROOM_WAY[q.way].a);
    if (narrow(w, e, a, b)) look(o, e, 1000000 + q.way, n.kind == RoomNode::MOUTH ? 2 : ((int)run[q.way].size() - 2) * 4, w, on_ ? 0 : 36);
  }
};
static const RoomGraph &roomGraph() {
  static const RoomGraph g;
  return g;
}
// Is there an opening of a station whose trains run so near that nothing may stand here, or a hall on the street? Returns its number (halls count on from NM), or -1.
static int openingBy(vec2 p, float room) {
  if (NEW_YORK) return -1;
  const RoomGraph &g = roomGraph();
  if (const int c = MetroRooms::at(p.x, p.y); c >= 0)
    for (int i : g.house[c])
      if (const vec2 l = RoomGraph::local(ROOM_HALL[i], p); fabsf(l.x) < ROOM_HALL[i].hl + .3f + room && fabsf(l.y) < ROOM_HALL[i].hw + .3f + room) return RoomGraph::NM + i;
  for (int dj = -1; dj <= 1; dj++)
    for (int di = -1; di <= 1; di++) {
      const int c = MetroRooms::at(p.x + di * 8, p.y + dj * 8);
      if (c < 0 || (di && MetroRooms::at(p.x, p.y + dj * 8) == c) || (dj && MetroRooms::at(p.x + di * 8, p.y) == c)) continue;
      for (int m : metroRooms().cell[c]) {
        if (!g.mouth[m]) continue;
        const RoomMouthRow &q = ROOM_MOUTH[m];
        const vec2 l = RoomGraph::local(q, p);
        if (q.kind) {  // before a door
          if (l.x > 0 && l.x < 2.2f + std::max(0.f, room) && fabsf(l.y) < 1.1f + room) return m;
          continue;
        }
        const float more = q.wider > 0 ? 1.5f : 0, front = std::min(1.5f, room * 2);  // on the side where people pass, and before the first step
        if (l.x > -3.1f - room && l.x < 3.1f + room + std::max(0.f, front) && l.y > -1.3f - room - (q.side < 0 ? more : 0) && l.y < 1.3f + room + (q.side > 0 ? more : 0)) return m;
      }
    }
  return -1;
}
// Puts the rooms into the map of the metro: what has to be built, where the ground is hollow, where it is open, and what moves.
void MetroMap::rooms() {
  const RoomGraph &g = roomGraph();
  auto tile = [&](int kind, int i, vec2 lo, vec2 hi) { part.push_back({kind, i, 0, lo.x, hi.x, lo.y, hi.y, 0, 0}); };
#ifdef METRO_HOOKS  // tests, as long as the platform halls are not there: a plain floor in their place
  if (part.empty())
    for (int i = 0; i < RoomGraph::NS; i++)
      if (const RailStnRow &s = RAIL_STN[i]; RoomGraph::runs(i)) {
        tile(0, i, vec2{s.x - s.half - 9, s.z - s.half - 9}, vec2{s.x + s.half + 9, s.z + s.half + 9});
        const RailLineRow &l = RAIL_LINE[s.line];
        for (int k = l.part0; k < l.part1; k++)
          if (const RailPartRow &q = RAIL_PART[k]; q.kind == 0 && q.flags == i)
            for (float e = q.s0; e < q.s1 + 4; e += 4) {
              vec2 u;
              const vec2 a = RoomGraph::track(l, std::min(e, q.s1), &u);
              if (s.air != 6) stamp(a.x - 9, a.x + 9, a.y - 9, a.y + 9, 1);
            }
      }
#endif
  auto hollow_ = [&](vec2 a, vec2 b, float w) {  // along a line
    const float L = len(b - a);
    for (float s = 0;; s = std::min(L, s + 4)) {
      const vec2 p = L > .01f ? a + (b - a) * (s / L) : a;
      for (int k = 0; k < 9; k++)
        if (const int c = cell(p.x + (k % 3 - 1) * w, p.y + (k / 3 - 1) * w); c >= 0) mask[c] |= 1;
      if (s >= L) break;
    }
  };
  for (int i = 0; i < RoomGraph::NH; i++) {
    if (!g.hall[i]) continue;
    const RoomHallRow &h = ROOM_HALL[i];
    vec2 lo{1e9f, 1e9f}, hi{-1e9f, -1e9f};
    for (int k = 0; k < 4; k++) {
      const vec2 p = RoomGraph::world(h, k & 1 ? h.hl : -h.hl, k & 2 ? h.hw : -h.hw);
      lo = {std::min(lo.x, p.x), std::min(lo.y, p.y)}, hi = {std::max(hi.x, p.x), std::max(hi.y, p.y)};
    }
    tile(20, i, lo, hi);
    if (h.kind) {  // it stands on the street; where the viaduct is low its floor lies a little under it, and there the ground is open as over stairs
      float top = -1e9f;
      for (int k = 0; k < 9; k++)
        if (const vec2 p = RoomGraph::world(h, (k % 3 - 1) * h.hl, (k / 3 - 1) * h.hw); true) top = std::max(top, terrainY(p.x, p.y));
      if (h.y < top + .01f) {
        mouth.push_back({h.x - h.hl, h.x + h.hl, h.z - h.hw, h.z + h.hw, cosf(h.yaw), sinf(h.yaw)});
        for (float u = -h.hl; u <= h.hl; u += 2)
          for (float v = -h.hw; v <= h.hw; v += 2)
            if (const vec2 p = RoomGraph::world(h, u, v); cell(p.x, p.y) >= 0) mask[cell(p.x, p.y)] |= 3;
      } else
        for (auto &d : g.door[i])
          if (d.wall == 4) {  // only where stairs come up through it
            const vec4 w = g.well(i, d);
            const vec2 c = RoomGraph::world(h, (w.x + w.y) * .5f, (w.z + w.w) * .5f);
            mouth.push_back({c.x - (w.y - w.x) * .5f, c.x + (w.y - w.x) * .5f, c.y - (w.w - w.z) * .5f, c.y + (w.w - w.z) * .5f, cosf(h.yaw), sinf(h.yaw)});
            for (float u = w.x;; u = std::min(w.y, u + 2)) {
              for (float v = w.z;; v = std::min(w.w, v + 2)) {
                if (const vec2 p = RoomGraph::world(h, u, v); cell(p.x, p.y) >= 0) mask[cell(p.x, p.y)] |= 3;
                if (v >= w.w) break;
              }
              if (u >= w.y) break;
            }
          }
      continue;
    }
    for (float v = -h.hw; v < h.hw + 3.9f; v += 4) hollow_(RoomGraph::world(h, -h.hl, std::min(v, h.hw)), RoomGraph::world(h, h.hl, std::min(v, h.hw)), .5f);
  }
  for (int i = 0; i < RoomGraph::NW; i++) {
    if (!g.way[i]) continue;
    vec2 lo{1e9f, 1e9f}, hi{-1e9f, -1e9f};
    const auto &T = g.path[i];
    for (int k = 0; k < (int)T.size(); k++) {
      const vec2 p = g.pt(i, k);
      lo = {std::min(lo.x, p.x), std::min(lo.y, p.y)}, hi = {std::max(hi.x, p.x), std::max(hi.y, p.y)};
      if (k + 1 < (int)T.size() && std::min(T[k].y, T[k + 1].y) < terrainY(p.x, p.y) - .5f) hollow_(p, g.pt(i, k + 1), 2.4f);
    }
    const float wide = RoomGraph::shaftOf(i) ? 18.f : 2.2f;
    tile(21, i, lo - vec2{wide, wide}, hi + vec2{wide, wide});
    if (g.airy[i]) part.back().b = 1;
    for (auto &c : g.cell[i])
      if (c.kind == RoomGraph::RIDES) {
        const vec2 e = c.o + c.u * c.L;
        const vec3 a{c.o.x, c.y0, c.o.y}, b{e.x, c.y1, e.y}, foot = a.y < b.y ? a : b, head = a.y < b.y ? b : a;
        const vec2 r = RoomGraph::right(norm(vec2{head.x - foot.x, head.z - foot.z})) * .70f;
        const float y = fabsf(b.y - a.y) < .011f ? .09f : 0;  // the plates of a walkway lie level with the floor, the lowest step of an escalator below it
        for (float s : {1.f, -1.f}) moving.push_back({foot + vec3{r.x * s, y, r.y * s}, head + vec3{r.x * s, y, r.y * s}, s});  // one keeps to the right
      }
  }
  // Openings worth seeing although none of the trains behind them runs yet: what stands round the stairs is there, the stairs are boarded over.
  static const struct {
    const char *name;
    int no;
  } ROOM_SHOWN[] = {{"Palais Royal - Musee du Louvre", 5}};
  for (int i = 0; i < RoomGraph::NM; i++) {
    const RoomMouthRow &m = ROOM_MOUTH[i];
    const float c = cosf(m.yaw), s = sinf(m.yaw);
    if (!g.mouth[i]) {
      for (auto &q : ROOM_SHOWN)
        if (g.open[m.group] && !m.kind && m.no == q.no && !strcmp(ROOM_GROUP[m.group].name, q.name)) tile(22, i, vec2{m.x - 5, m.z - 5}, vec2{m.x + 5, m.z + 5}), shut.push_back({m.x - 2.9f, m.x + 2.9f, m.z - 1.1f, m.z + 1.1f, c, s});
      continue;
    }
    if (m.kind) {
      tile(22, i, vec2{m.x - 2, m.z - 2}, vec2{m.x + 2, m.z + 2});
      continue;
    }
    const vec2 f = RoomGraph::world(m, 2.9f - m.run, 0), t = RoomGraph::world(m, 3.2f, 0);
    tile(22, i, vec2{std::min(f.x, t.x) - 1.6f, std::min(f.y, t.y) - 1.6f}, vec2{std::max(f.x, t.x) + 1.6f, std::max(f.y, t.y) + 1.6f});
    hollow_(f, t, 1.6f);
    mouth.push_back({m.x - 2.9f, m.x + 2.9f, m.z - 1.1f, m.z + 1.1f, c, s});
    for (float u = -3; u < 3.1f; u += .5f)
      for (float v : {-1.2f, -.6f, 0.f, .6f, 1.2f})
        if (const vec2 p = RoomGraph::world(m, u, v); cell(p.x, p.y) >= 0) mask[cell(p.x, p.y)] |= 3;
  }
}
// The station whose hall, way or stairs somebody is in; -2: on the way between two lines, -1: in none of them.
int MetroMap::roomIs(vec3 p) const { return roomGraph().stationOf(roomGraph().find(p)); }
void MetroMap::changesHere(int i, std::vector<int> &lines) const {  // the other lines of the same station
  const auto &g = metroRooms().group;
  for (int j = 0; j < (int)stn.size(); j++)
    if (g[j] >= 0 && g[j] == g[i] && stn[j].line != stn[i].line && line[stn[j].line].trains && std::find(lines.begin(), lines.end(), stn[j].line) == lines.end()) lines.push_back(stn[j].line);
}
