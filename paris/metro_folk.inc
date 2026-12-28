// ============================================================================
//  THE METRO OF PARIS: PEOPLE IN ITS HALLS AND WAYS
// ============================================================================
// ---- on foot along a platform ----
// What one walks round there, in the frame of the station: stairs that go down through the platform, with the walls round their hole, stairs that climb from it, and on an island the
// rows of seats and the boards with the name.
struct QuayBox {
  float u0, u1, v0, v1;
};
static const std::vector<QuayBox> &quayBoxes(int stn) {
  static std::vector<std::vector<QuayBox>> all(gMetro.stn.size());
  static std::vector<uint8_t> known(gMetro.stn.size(), 0);
  auto &o = all[stn];
  if (known[stn]) return o;
  known[stn] = 1;
  const MetroStation &s = gMetro.stn[stn];
  auto &doors = hallDoors(stn);
  for (auto &d : doors)
    if (const bool down = d.kind == HallDoor::DOWN; down || d.kind == HallDoor::UP) {
      const float w = down ? .12f : 0, end = d.u1 + sgn(d.u1 - d.u0) * w;
      o.push_back({std::min(d.u0, end), std::max(d.u0, end), d.v0 - w, d.v1 + w});
    }
  const HallLook *k = hallLook(stn);
  const bool twin = k && k->vault == 'T';
  if (const ModernHall *q = modernHall(stn); q && k)
    for (vec4 b : HallModern::blocks(*q, s.half)) o.push_back({b.x, b.y, b.z, b.w});
  if (k && strchr(k->has, 'j'))  // the pillars under a low deck
    for (float u : HallDress::pillars9(s.half))
      for (float g : {-1.f, 1.f}) o.push_back({u - .18f, u + .18f, g * (s.edge() + PILLAR9) - .18f, g * (s.edge() + PILLAR9) + .18f});
  if (k && strchr(k->has, '7'))  // the gates on the platform
    for (vec2 g : HallDress::GATES) o.push_back({QUAY_GATE - .75f, QUAY_GATE + .75f, g.x, g.y});
  if (k && strchr(k->has, 'J')) {  // the wall at the edge, and what is closed off behind the other one
    const float a = s.half - QUAY_SHIFT;
    o.push_back({-s.half, -a, -s.edge() - .60f, -s.edge() + .1f}), o.push_back({a - .15f, s.half, s.edge() - .1f, 7.2f});
  }
  const bool wide = k && k->vault == 'W';  // seats down the middle of the platform on the left
  if (!s.island && !twin && !wide) return o;
  const float L = k ? (k->row - 1) * hallPitch(*k) * .5f + .32f : 1.2f, P = std::max((twin ? 2.94f : k ? k->pw : 0) * .5f + .12f, 1.42f) + .06f;
  const auto rows = hallSet(stn).row;
  const float across = k && strchr(k->has, 'L') ? HallShape::FAR_SEAT : 5.62f;
  for (float g : twin ? std::vector<float>{across, -across} : std::vector<float>{wide ? -ISLE_MID : 0}) {
    const float D = wide || (k && (k->seat == 'b' || strchr(k->has, 'L'))) ? .55f : .3f;  // long benches and the seats of the wide hall stand back to back
    for (float u : rows) o.push_back({u - L, u + L, g - D, g + D});
    if (k)
      for (float u : {-1.f, 0.f, 1.f}) {
        const float x = u * (twin ? 16.8f : 15.5f);
        bool hole = false;
        for (auto &d : doors) hole |= (d.kind == HallDoor::DOWN || d.kind == HallDoor::UP) && std::max(d.u0, d.u1) > x - 2 && std::min(d.u0, d.u1) < x + 2;
        if (!hole) o.push_back({x - P, x + P, g - .06f, g + .06f});
      }
  }
  return o;
}
struct Quay {
  static constexpr float BODY = .34f, RIM = .30f;  // so far from all that, and from the edge
  const MetroStation &s;
  const std::vector<QuayBox> &box;
  Quay(const MetroStation &s_) : s(s_), box(quayBoxes((int)(&s_ - gMetro.stn.data()))) {}
  static vec2 span(const MetroStation &s, float v) {  // between which of its v one walks on the platform where v is
    const ModernHall *q = modernHall((int)(&s - gMetro.stn.data()));  // there one also walks between the columns and the wall, to the benches
    const float E = s.edge() - (s.island ? RIM : -RIM), g = s.form >= 2 || v > 0 ? 1.f : -1.f, W = std::max(q ? (g > 0 ? q->right : q->left) - .45f : 6.5f, E + 1);
    return s.island ? vec2{-E, E} : g > 0 ? vec2{E, W} : vec2{-W, -E};
  }
  bool in(const QuayBox &b, vec2 q) const { return q.x > b.u0 - BODY && q.x < b.u1 + BODY && q.y > b.v0 - BODY && q.y < b.v1 + BODY; }
  bool shut(vec2 q) const {  // nobody can get out of a train there: a hole reaches up to the edge
    for (auto &b : box)
      if (q.x > b.u0 - .25f && q.x < b.u1 + .25f && q.y > b.v0 && q.y < b.v1) return true;
    return false;
  }
  vec2 clear(vec2 q) const {  // a place to stand: beside what is there on the side of the edge, or where that leaves no room before or behind it
    for (auto &b : box)
      if (in(b, q)) {
        const vec2 r = span(s, q.y);
        const bool up = s.island ? q.y > 0 : q.y < 0;
        if (up ? r.y - b.v1 > .1f : b.v0 - r.x > .1f) q.y = clampf(up ? b.v1 + BODY : b.v0 - BODY, r.x, r.y);
        else q.x = q.x * 2 < b.u0 + b.u1 ? b.u0 - BODY : b.u1 + BODY;
      }
    return q;
  }
  void round(vec2 p, vec2 q, std::vector<vec2> &o) const {  // from p to q
    for (int n = 0; n < 8; n++) {
      const QuayBox *hit = nullptr;
      float first = 2;
      const vec2 d = q - p;
      for (auto &b : box) {
        float t0 = 0, t1 = 1;
        for (int k = 0; k < 2; k++) {
          const float a = k ? p.y : p.x, e = k ? d.y : d.x, lo = (k ? b.v0 : b.u0) - BODY + .03f, hi = (k ? b.v1 : b.u1) + BODY - .03f;
          if (fabsf(e) < 1e-4f) {
            if (a <= lo || a >= hi) t1 = -1;
          } else
            t0 = std::max(t0, std::min((lo - a) / e, (hi - a) / e)), t1 = std::min(t1, std::max((lo - a) / e, (hi - a) / e));
        }
        if ((t1 - t0) * len(d) > .05f && t0 < first) first = t0, hit = &b;
      }
      if (!hit) break;
      const QuayBox &b = *hit;
      const vec2 r = span(s, p.y);
      const float g = d.x < 0 ? -1.f : 1.f, near_ = g > 0 ? b.u0 - BODY : b.u1 + BODY, far_ = g > 0 ? b.u1 + BODY : b.u0 - BODY, mid = (b.v0 + b.v1) * .5f;
      const float a = std::max(b.v0 - BODY, r.x), e = std::min(b.v1 + BODY, r.y);  // the lanes on either side of it, if there is room
      const bool low = b.v0 - r.x > .1f, high = r.y - b.v1 > .1f, here = (near_ - p.x) * g < -.01f, there = (q.x - far_) * g < 0;
      if (!low && !high) break;
      const bool up = !low || (high && (here ? p.y >= mid : there ? q.y >= mid : fabsf(p.y - e) + fabsf(q.y - e) < fabsf(p.y - a) + fabsf(q.y - a)));
      const float v = up ? e : a;
      const size_t was = o.size();
      auto put = [&](float u, float v_) {
        if (const vec2 x{u, v_}; len(x - p) > .02f) o.push_back(x), p = x;
      };
      put(here ? p.x : near_, v);
      if (!there) put(far_, v);
      else if (low && high && here && (q.y >= mid) != up) put(fabsf(p.x - near_) + fabsf(q.x - near_) < fabsf(p.x - far_) + fabsf(q.x - far_) ? near_ : far_, v);
      else put(q.x, v);
      if (o.size() == was) break;
    }
    o.push_back(q);
  }
  // On from where a road ends to the place u, v; in a bend by steps, or the edge would come between.
  template <class Road> void go(float u, float v, Road &o) const {
    vec2 p{u, v};
    std::vector<vec2> way;
    if (o.p.empty()) way.push_back(p);
    else p = MetroMap::local(s, o.p.back().x, o.p.back().z), round(p, {u, v}, way);
    for (vec2 q : way) {
      const int n = s.bend == 0 ? 1 : std::max(1, (int)ceilf(fabsf(q.x - p.x) / 8));
      for (int i = 1; i <= n; i++) {
        const vec2 e = p + (q - p) * ((float)i / n), g = MetroMap::place(s, e.x, e.y);
        o.to({g.x, s.y, g.y});
      }
      p = q;
    }
  }
  // On from where a road comes out on the platform, so many metres towards its middle. in: 0 to 1, how far from the edge; side: 0 the one where he is.
  template <class Road> void leave(float far_, float in, float side, Road &o) const {
    const vec2 e = MetroMap::local(s, o.p.back().x, o.p.back().z);
    const float lane = hallSet((int)(&s - gMetro.stn.data())).lane, v = s.ashore(side ? side : e.y ? e.y : in - .5f, lane > 0 ? lane + .35f * (in - .5f) : 1.5f + in);
    const vec2 q = clear({sgn(e.x) * std::max(0.f, std::min(fabsf(e.x), s.half) - far_), v});
    if (s.island) go(e.x, v, o);  // out from between the seats and the stairs first
    go(q.x, q.y, o);
  }
  static void keep(vec3 was, vec3 &p) {  // whoever is pushed aside on a platform is not pushed over its edge
    const auto h = roomGraph().find(was);
    if (h.kind != RoomNode::PLATFORM || !RoomGraph::runs(h.i)) return;
    const MetroStation &s = gMetro.stn[h.i];
    const vec2 a = MetroMap::local(s, was.x, was.z), b = MetroMap::local(s, p.x, p.z);
    if (fabsf(s.y - was.y) > .4f || fabsf(a.x) > s.half || s.onTrack(a.y, 0) || !s.onTrack(b.y, .15f)) return;
    const vec2 g = MetroMap::place(s, b.x, s.ashore(a.y, std::min(.15f, fabsf(fabsf(a.y) - s.edge()))));
    p.x = g.x, p.z = g.y;
  }
};
// Who stands in a ticket hall: the clerk in his office, those who sell and who buy, who studies the plan, who plays. fn(place, way he looks, what he holds, how far up, who: a letter and more).
template <class F> static void hallFolk(int i, double now, const F &fn) {
  const RoomHallRow &h = ROOM_HALL[i];
  const float U = h.hl - RoomGraph::HWALL, V = h.hw - RoomGraph::HWALL;
  auto part = [&](int a, int b) {
    uint32_t x = ((uint32_t)i * 73856093u) ^ ((uint32_t)a * 19349663u) ^ ((uint32_t)b * 83492791u);
    x = (x ^ x >> 15) * 0x85EBCA6Bu;
    return ((x ^ x >> 13) >> 8 & 65535) / 65536.f;
  };
  vec3 there[40];
  int some = 0;
  auto say = [&](vec3 p, float yaw, int hold, float up, int who) {  // nobody stands in somebody else
    for (int k = 0; k < some; k++)
      if (len(flat(p - there[k])) < .80f) return;
    for (auto &t : hallPlan(i).thing)  // nor in a pier
      if (t.wall == -2 && t.what != 'x') {
        const vec2 q = RoomGraph::world(h, t.at, t.len);
        if (len(vec2{p.x - q.x, p.z - q.y}) < .70f) return;
      }
    if (some < 40) there[some++] = p;
    fn(p, yaw, hold, up, who);
  };
  int n = 0;
  for (auto &t : hallPlan(i).thing) {
    n++;
    if (t.wall == -2) {  // somebody who waits: for a friend, for his turn
      if (t.what != 'x') continue;
      const int turn = (int)(now / (t.kind == 2 ? 31 : 67) + n * .37f);
      const float m = part(n * 8 + 3, turn);
      if (m > (t.kind == 2 ? .55f : .80f)) continue;
      const vec2 p = RoomGraph::world(h, t.at, t.len);
      const int hold = t.kind ? HD_NONE : m < .22f ? HD_TEXT : m < .32f ? HD_PAPER : HD_NONE;
      say(vec3{p.x, h.y, p.y}, h.yaw + t.deep, hold, hold ? 1.f : 0.f, 'x' + (turn * 64 + n) * 256);
      continue;
    }
    const vec2 w = t.wall < 0 ? vec2{0, 0} : RoomGraph::outOf(t.wall), at = t.wall < 0 ? vec2{t.at, t.kind * (V - t.len * .5f)} : t.wall < 2 ? vec2{w.x * U, t.at} : vec2{t.at, w.y * V};
    const float out = h.yaw + (t.wall < 0 ? 0 : atan2f(-w.y, -w.x));  // from the wall into the hall
    const vec2 o = RoomGraph::world(h, at.x, at.y), z = RoomGraph::dirOf(out), x = RoomGraph::right(z) * -1.f;
    auto put = [&](float a, float b, bool in, int hold, float up, int who) { say(vec3{o.x + x.x * a + z.x * b, h.y, o.y + x.y * a + z.y * b}, in ? out + PI : out, hold, up, who); };  // in: he looks at the wall
    const int turn = (int)(now / 43 + n * .37f);
    const float m = part(n * 8 + 1, turn);
    if (t.what == 'o') {
      const float z1 = t.wall < 0 ? .95f : t.deep;
      put(t.len * .14f, z1 - (roomLooks().hall[i] ? .98f : .55f), false, HD_NONE, 0, 'o');
      if (m < .5f) put(t.len * .14f, z1 + .60f, true, HD_NONE, 0, 'c' + turn * 256);
    } else if (t.what == 's') {
      if (t.kind != 3) put(t.kind == 2 ? t.len * .5f - .52f : -t.len * .5f + 1.95f, .34f, false, HD_NONE, 0, 's' + n * 256);
      if (m < .45f) put(1.2f * m, 1.85f, true, m < .15f && t.kind == 4 ? HD_EAT : HD_NONE, m < .15f, 'b' + (turn * 64 + n) * 256);
    } else if (t.what == 'k') {
      put(0, .85f, false, HD_NOD, 1, 'k');
      for (int j = 0; j < 2; j++)
        if (const float q = part(n * 8 + 2 + j, turn); q < .6f) put(-.55f + j * 1.1f + q * .3f, 2.6f + .4f * q, true, q < .3f ? HD_NOD : HD_NONE, q < .3f, 'l' + j * 65536 + turn * 256);
    } else if (t.what == 'T') {
      for (int j = 0; j < 2; j++)
        if (const float q = part(n * 8 + 4 + j, turn); q < .5f) put(j ? .80f : -.80f, t.deep + .45f, true, HD_NONE, 0, 'm' + (turn * 128 + n * 2 + j) * 256);
    } else if (t.what == 'q' && m < .5f) put(m < .25f ? -.6f : .6f, .80f, true, HD_NONE, 0, 'n' + (turn * 64 + n) * 256);
    else if (t.what == 'n' && m < .4f) put(m - .2f, .75f, true, HD_NONE, 0, 'n' + (turn * 64 + n) * 256);
    else if (t.what == 'm' && m < .3f) put(0, 1.05f, true, HD_NONE, 0, 'm' + (turn * 64 + n) * 256);  // with n, or two who stand at the same moment before the same kind of thing are twins
  }
}
// Passengers: on foot from the street, or from the train of another line, to a platform (side: 1 on the right, -1 on the left), or the other way round if not `down`. Road: see Riders.
// Laid out from the platform's end or the street's, whichever way he goes, he keeps to the right of the passages.
// only: -1 anywhere, -2 the street, or else the platforms of that station, but not the side `never`. Those two walk the whole way, if it is no longer than 260 m.
template <class Road> static void roomRoad(int stn, int side, uint32_t h, Road &o, bool down, int only = -1, int never = 0) {
  const RoomGraph &G = roomGraph();
  const int gi = metroRooms().group[stn];
  if (gi < 0 || !G.open[gi]) return;
  const RoomGraph::Net &N = G.net[gi];
  auto part = [&](int k) { return ((h * 2654435761u + k * 0x9E3779B1u) >> 9 & 4095) / 4096.f; };
  int at = -1;
  for (int k = 0; k < (int)N.goal.size(); k++)
    if (const RoomGraph::Spot &s = N.spot[N.goal[k]]; s.stn == stn && (at < 0 || s.side == side)) at = k;
  if (at < 0) return;
  std::vector<std::pair<int, float>> from;  // the openings, the near ones rather, and the other lines
  float all = 0;
  for (int k = 0; k < (int)N.goal.size(); k++) {
    const RoomGraph::Spot &s = N.spot[N.goal[k]];
    const float d = N.far[at][N.goal[k]];
    if (d > (only == -1 ? 380 : 260) || s.stn == stn || (only == -2 && s.mouth < 0) || (only >= 0 && (s.stn != only || (never && s.side == never)))) continue;
    all += (s.mouth >= 0 ? 1.f : .22f) / (1 + d * d / 6400);
    from.push_back({k, all});
  }
  if (from.empty()) return;
  int to = from.back().first;
  const float pick = part(1) * all;
  for (auto &f : from)
    if (pick < f.second) {
      to = f.first;
      break;
    }
  const RoomGraph::Spot &S = N.spot[N.goal[to]];
  std::vector<vec3> p;
  std::vector<int> k;
  auto along = [&](int j) {  // from the end of a way on the platform of another line, where he came from or goes to, some way along that
    const MetroStation &q = gMetro.stn[S.stn];
    struct {
      std::vector<vec3> p;
      void to(vec3 x) { p.push_back(x); }
    } o;
    vec3 e = N.spot[j].p;
    o.to(e);
    if (RoomGraph::ashore(S.stn, e)) o.to(e);
    else
      for (vec3 x : G.landing(N.spot[j].way, N.spot[j].s > .01f)) o.to(x);
    Quay(q).leave(6 + 14 * part(2), part(6), (float)S.side, o);
    return o.p;
  };
  const float keep = .2f + .6f * part(3);
  if (down) {
    int s = N.goal[to];
    if (S.stn >= 0) {
      if (N.next[at][s] < 0) return;
      s = N.out[s][N.next[at][s]].to;
      const auto a = along(s);
      for (size_t j = a.size(); j-- > 1;) p.push_back(a[j]), k.push_back(0);
    }
    G.walk(gi, s, at, p, k, keep);
  } else {
    const int s = N.goal[at];
    if (N.next[to][s] < 0) return;
    const int e0 = N.out[s][N.next[to][s]].to;
    const auto off_ = G.landing(N.spot[e0].way, N.spot[e0].s > .01f);
    for (size_t j = off_.size(); j-- > 0;) p.push_back(off_[j]), k.push_back(0);
    G.walk(gi, e0, to, p, k, keep);
    if (S.stn >= 0 && !p.empty()) {
      int e = N.goal[to], best = -1;
      for (auto &x : N.out[e])
        if (best < 0 || len(N.spot[x.to].p - p.back()) < len(N.spot[best].p - p.back())) best = x.to;
      if (best >= 0) {
        const auto a = along(best);
        size_t j = 0;  // the way ends with the first of these
        for (size_t i = 0; i < a.size(); i++)
          if (len(a[i] - p.back()) < .05f) j = i;
        while (++j < a.size()) p.push_back(a[j]), k.push_back(0);
      }
    }
  }
  if (S.mouth >= 0 && !p.empty()) {  // a few steps along the pavement
    const RoomMouthRow &m = ROOM_MOUTH[S.mouth];
    const float v = (part(4) - .5f) * 1.4f, w = m.side < 0 ? -1.f : 1.f;
    const vec3 door = p[down ? 0 : p.size() - 1];
    for (vec2 q : {vec2{9.5f, v}, vec2{4.2f, w * (2.4f + part(5))}, vec2{7.f, v}, vec2{4.2f, -w * (2.4f + part(5))}, vec2{5.f, v}}) {
      const vec2 g = RoomGraph::world(m, q.x, q.y), g0{door.x, door.z};
      if (!m.kind && paris().zone(g.x, g.y) < 0) continue;
      bool pit = false;  // a line in a cutting beside it
      for (int i = 1; i <= 6; i++) pit |= gMetro.dugOut(g0.x + (g.x - g0.x) * i / 6, g0.y + (g.y - g0.y) * i / 6, false);
      if (pit) continue;
      const vec3 e{g.x, terrainY(g.x, g.y), g.y}, r = norm(flat(e - door)), out{-r.z * .3f, .7f, r.x * .3f}, in{r.z * .3f, .7f, -r.x * .3f}, mid{0, .7f, 0}, a = lerp(door, e, .15f);
      if (!NEW_YORK && !(W.clear(a + out, e + out) && W.clear(a + mid, e + mid) && W.clear(a + in, e + in))) continue;  // the corner of a house, a kiosk, a lamp
      if (down) k[0] = 3, p.insert(p.begin(), e), k.insert(k.begin(), 0);
      else p.push_back(e), k.push_back(3);
      break;
    }
  }
  if (p.size() < 2) return;
  // nobody needs more than so many seconds: of longer ways only the end by the platform is walked
  float L = 0;
  const float most = only == -1 ? 165 * 1.2f : 1e9f;
  if (down) {
    size_t i = p.size() - 1;
    while (i > 0 && (L += len(p[i] - p[i - 1])) < most) i--;
    for (size_t j = i; j < p.size(); j++) o.to(p[j], j > i ? k[j] : 0);
  } else {
    size_t i = 0;
    while (i + 1 < p.size() && (L += len(p[i + 1] - p[i])) < most) i++;
    for (size_t j = i + 1; j-- > 0;) o.to(p[j], j < i ? k[j + 1] : 0);  // told from its end: see Riders::turned
  }
  if (vec3 q = o.p.back(); RoomGraph::ashore(stn, q)) o.to(q);
}
// Those who are on their way through halls and passages whatever the trains on one platform do, as many as the name is busy: from the street or another line to a platform, or back. Like all
// the others they follow from the clock alone; only their roads are kept. fn(who, road, seconds since he set out); back(road): the same road the other way round.
// They come from the street, stand on a platform for a moment and go up again, one in three by way of a platform of another line: so nobody vanishes or appears before one's eyes.
template <class Road> struct RoomCrowd {
  static constexpr double SLOT = 540;
  struct One {
    int group, n;
    long long turn;
    Road road;
  };
  std::vector<One> one;
  static uint32_t mix(uint32_t a, uint32_t b, uint32_t c) {
    a = (a ^ (b * 0x9E3779B1u)) * 0x85EBCA6Bu;
    a = ((a ^ a >> 15) ^ (c * 0xC2B2AE35u)) * 0x27D4EB2Fu;
    return a ^ a >> 13;
  }
  template <class B> static Road lay(const std::vector<int> &stn, uint32_t h, const B &back) {  // stn: the platforms of the name he is at
    const float pace = 1.15f + .4f * ((h >> 12 & 255) / 255.f);
    auto sideOf = [&](int s, bool any) {  // where trains only arrive nobody goes
      const MetroLine &l = gMetro.line[gMetro.stn[s].line];
      const int last = l.ends(s, 0) ? 1 : l.ends(s, 1) ? -1 : 0;
      return last ? -last : any ? 1 : -1;
    };
    auto on = [](Road &r, const Road &q) {  // goes on along q, which begins on the same platform
      for (size_t j = 0; j < q.p.size(); j++) r.to(q.p[j], q.k[j]);
    };
    const float far_ = 5 + 14 * ((h >> 5 & 127) / 127.f), in = (h >> 15 & 63) / 63.f, wait = 5 + 20 * ((h >> 24 & 63) / 63.f);
    auto visit = [&](bool change) {
      Road r, x;
      r.pace = x.pace = pace;
      int s = stn[(h >> 3) % stn.size()], side = sideOf(s, h >> 22 & 1);
      roomRoad(s, side, h, r, true, -2);
      if (r.p.size() < 2) return Road{};
      Quay(gMetro.stn[s]).leave(far_, in, 0, r);
      if (change) {
        const int z = stn[((h >> 3) + 1 + (h >> 10) % (stn.size() - 1)) % stn.size()];
        roomRoad(s, side, h * 5 + 1, x, false, z, -sideOf(z, true) * (sideOf(z, true) == sideOf(z, false)));
        if (x.p.size() < 2) return Road{};
        x = back(x);
        const vec2 a = MetroMap::local(gMetro.stn[s], x.p[0].x, x.p[0].z);
        r.rest(wait * .5f), Quay(gMetro.stn[s]).go(a.x, a.y, r), on(r, x);
        s = z, side = MetroMap::local(gMetro.stn[z], r.p.back().x, r.p.back().z).y < 0 ? -1 : 1, x = Road{}, x.pace = pace;
      }
      roomRoad(s, side, h * 9 + 5, x, false, -2);
      if (x.p.size() < 2) return Road{};
      x = back(x);
      const vec2 a = MetroMap::local(gMetro.stn[s], x.p[0].x, x.p[0].z);
      r.rest(wait), Quay(gMetro.stn[s]).go(a.x, a.y, r), on(r, x);
      return r;
    };
    if (stn.size() > 1 && (h >> 18 & 7) < 3)
      if (Road r = visit(true); r.p.size() > 1 && r.time() < SLOT) return r;
    Road r = visit(false);
    return r.p.size() > 1 && r.time() < SLOT ? r : Road{};
  }
  template <class F, class B> void around(double now, bool late, const F &fn, const B &back) {
    std::vector<int> near_;
    for (auto &r : W.roomWalk.room)
      if (const int k = r.first / 1000000, i = r.first % 1000000; k < 2 && r.second < 90)
        if (const int g = k ? ROOM_WAY[i].group : ROOM_HALL[i].group; roomLooks().group[g] && std::find(near_.begin(), near_.end(), g) == near_.end()) near_.push_back(g);
    one.erase(std::remove_if(one.begin(), one.end(), [&](const One &o) { return std::find(near_.begin(), near_.end(), o.group) == near_.end(); }), one.end());
    int made = 0;
    for (int g : near_) {
      static const int MANY[6] = {3, 8, 16, 28, 44, 64};
      std::vector<int> stn;
      for (int s = 0; s < RoomGraph::NS; s++)
        if (metroRooms().group[s] == g && RoomGraph::runs(s)) stn.push_back(s);
      if (stn.empty()) continue;
      const int N = std::max(1, MANY[std::min<int>(5, roomLooks().group[g]->busy)] * 5 / 4 / (late ? 6 : 1));
      for (int n = 0; n < N; n++) {
        const double t = now + SLOT * n / N;
        const long long turn = (long long)floor(t / SLOT);
        One *o = nullptr;
        for (auto &q : one)
          if (q.group == g && q.n == n) o = &q;
        const uint32_t h = mix(g * 256 + n, (uint32_t)turn, 4711);
        if (!o || o->turn != turn) {
          if (made++ > 1) continue;  // two in a picture at most, or one would feel it
          if (!o) one.push_back({g, n, turn, {}}), o = &one.back();
          o->turn = turn, o->road = lay(stn, h, back);
        }
        if (const double u = t - turn * SLOT; o->road.p.size() > 1 && u < o->road.time()) fn(h, o->road, (float)u);
      }
    }
  }
};
