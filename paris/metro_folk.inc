// ============================================================================
//  THE METRO OF PARIS: PEOPLE IN ITS HALLS AND WAYS
// ============================================================================
// Who stands in a ticket hall: the clerk in his office, those who sell and who buy, who studies the plan, who plays. fn(place, way he looks, what he holds, how far up, who: a letter and more).
template <class F> static void hallFolk(int i, double now, const F &fn) {
  const RoomHallRow &h = ROOM_HALL[i];
  const float U = h.hl - RoomGraph::HWALL, V = h.hw - RoomGraph::HWALL;
  auto part = [&](int a, int b) {
    uint32_t x = ((uint32_t)i * 73856093u) ^ ((uint32_t)a * 19349663u) ^ ((uint32_t)b * 83492791u);
    x = (x ^ x >> 15) * 0x85EBCA6Bu;
    return ((x ^ x >> 13) >> 8 & 65535) / 65536.f;
  };
  int n = 0;
  for (auto &t : hallPlan(i).thing) {
    n++;
    const vec2 w = t.wall < 0 ? vec2{0, 0} : RoomGraph::outOf(t.wall), at = t.wall < 0 ? vec2{t.at, t.kind * (V - t.len * .5f)} : t.wall < 2 ? vec2{w.x * U, t.at} : vec2{t.at, w.y * V};
    const float out = h.yaw + (t.wall < 0 ? 0 : atan2f(-w.y, -w.x));  // from the wall into the hall
    const vec2 o = RoomGraph::world(h, at.x, at.y), z = RoomGraph::dirOf(out), x = RoomGraph::right(z) * -1.f;
    auto put = [&](float a, float b, bool in, int hold, float up, int who) { fn(vec3{o.x + x.x * a + z.x * b, h.y, o.y + x.y * a + z.y * b}, in ? out + PI : out, hold, up, who); };  // in: he looks at the wall
    const int turn = (int)(now / 43 + n * .37f);
    const float m = part(n * 8 + 1, turn);
    if (t.what == 'o') {
      const float z1 = t.wall < 0 ? .95f : t.deep;
      put(t.len * .14f, z1 - .55f, false, HD_NONE, 0, 'o');
      if (m < .5f) put(t.len * .14f, z1 + .60f, true, HD_NONE, 0, 'c' + turn * 256);
    } else if (t.what == 's') {
      if (t.kind != 3) put(t.kind == 2 ? t.len * .5f - .52f : -t.len * .5f + 1.95f, .34f, false, HD_NONE, 0, 's');
      if (m < .45f) put(1.2f * m, 1.85f, true, m < .15f && t.kind == 4 ? HD_EAT : HD_NONE, m < .15f, 'b' + turn * 256);
    } else if (t.what == 'k') {
      put(0, .85f, false, HD_NOD, 1, 'k');
      for (int j = 0; j < 2; j++)
        if (const float q = part(n * 8 + 2 + j, turn); q < .6f) put(-.55f + j * 1.1f + q * .3f, 2.6f + .4f * q, true, q < .3f ? HD_NOD : HD_NONE, q < .3f, 'l' + j * 65536 + turn * 256);
    } else if (t.what == 'n' && m < .4f) put(m - .2f, .75f, true, HD_NONE, 0, 'n' + turn * 256);
    else if (t.what == 'm' && m < .3f) put(0, 1.05f, true, HD_NONE, 0, 'm' + turn * 256);
  }
}
// Passengers: on foot from the street, or from the train of another line, to a platform (side: 1 on the right, -1 on the left), or the other way round if not `down`. Road: see Riders.
// Laid out from the platform's end or the street's, whichever way he goes, he keeps to the right of the passages.
template <class Road> static void roomRoad(int stn, int side, uint32_t h, Road &o, bool down) {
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
    if (d > 380 || s.stn == stn) continue;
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
  auto off = [&](int j) {  // a spot on the platform of another line where he came from or goes to
    const RailStnRow &q = RAIL_STN[S.stn];
    const RoomGraph::Spot &e = N.spot[j];
    const vec2 u = RoomGraph::dirOf(q.yaw), r = RoomGraph::right(u), d = vec2{e.p.x - q.x, e.p.z - q.z};
    const float a = dot(d, u), b = dot(d, r), g = sgn(a) * std::max(0.f, std::min(fabsf(a), q.half) - 6 - 14 * part(2));
    const vec2 w = vec2{q.x, q.z} + u * g + r * (S.side ? S.side * std::min(5.2f, fabsf(b)) : 0.f);
    return vec3{w.x, q.y, w.y};
  };
  const float keep = .2f + .6f * part(3);
  if (down) {
    int s = N.goal[to];
    if (S.stn >= 0) {
      if (N.next[at][s] < 0) return;
      s = N.out[s][N.next[at][s]].to;
      p.push_back(off(s)), k.push_back(0);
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
      if (best >= 0) p.push_back(off(best)), k.push_back(0);
    }
  }
  if (S.mouth >= 0 && !p.empty()) {  // a few steps along the pavement
    const RoomMouthRow &m = ROOM_MOUTH[S.mouth];
    const float v = (part(4) - .5f) * 1.4f, w = m.side < 0 ? -1.f : 1.f;
    for (vec2 q : {vec2{9.5f, v}, vec2{4.2f, w * (2.4f + part(5))}, vec2{7.f, v}}) {
      const vec2 g = RoomGraph::world(m, q.x, q.y);
      if (!m.kind && paris().zone(g.x, g.y) < 0) continue;
      const vec3 e{g.x, terrainY(g.x, g.y), g.y};
      if (down) p.insert(p.begin(), e), k.insert(k.begin(), 0);
      else p.push_back(e), k.push_back(0);
      break;
    }
  }
  if (p.size() < 2) return;
  // nobody needs more than so many seconds: of longer ways only the end by the platform is walked
  float L = 0;
  const float most = 165 * 1.2f;
  if (down) {
    size_t i = p.size() - 1;
    while (i > 0 && (L += len(p[i] - p[i - 1])) < most) i--;
    for (size_t j = i; j < p.size(); j++) o.to(p[j], j > i ? k[j] : 0);
  } else {
    size_t i = 0;
    while (i + 1 < p.size() && (L += len(p[i + 1] - p[i])) < most) i++;
    for (size_t j = i + 1; j-- > 0;) o.to(p[j], j < i ? k[j + 1] : 0);  // told from its end: see Riders::turned
  }
}
