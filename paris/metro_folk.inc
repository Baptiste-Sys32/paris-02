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
    if (t.wall == -2) {  // somebody who waits: for a friend, for his turn
      if (t.what != 'x') continue;
      const int turn = (int)(now / (t.kind == 2 ? 31 : 67) + n * .37f);
      const float m = part(n * 8 + 3, turn);
      if (m > (t.kind == 2 ? .55f : .80f)) continue;
      const vec2 p = RoomGraph::world(h, t.at, t.len);
      const int hold = t.kind ? HD_NONE : m < .22f ? HD_TEXT : m < .32f ? HD_PAPER : HD_NONE;
      fn(vec3{p.x, h.y, p.y}, h.yaw + t.deep, hold, hold ? 1.f : 0.f, 'x' + (turn * 64 + n) * 256);
      continue;
    }
    const vec2 w = t.wall < 0 ? vec2{0, 0} : RoomGraph::outOf(t.wall), at = t.wall < 0 ? vec2{t.at, t.kind * (V - t.len * .5f)} : t.wall < 2 ? vec2{w.x * U, t.at} : vec2{t.at, w.y * V};
    const float out = h.yaw + (t.wall < 0 ? 0 : atan2f(-w.y, -w.x));  // from the wall into the hall
    const vec2 o = RoomGraph::world(h, at.x, at.y), z = RoomGraph::dirOf(out), x = RoomGraph::right(z) * -1.f;
    auto put = [&](float a, float b, bool in, int hold, float up, int who) { fn(vec3{o.x + x.x * a + z.x * b, h.y, o.y + x.y * a + z.y * b}, in ? out + PI : out, hold, up, who); };  // in: he looks at the wall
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
      if (vec3 q = N.spot[s].p; RoomGraph::ashore(S.stn, q)) p.push_back(q), k.push_back(0);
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
        if (vec3 q = N.spot[best].p; RoomGraph::ashore(S.stn, q)) p.push_back(q), k.push_back(0);
        p.push_back(off(best)), k.push_back(0);
      }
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
  if (vec3 q = o.p.back(); RoomGraph::ashore(stn, q)) o.to(q);
}
// Those who are on their way through halls and passages whatever the trains on one platform do, as many as the name is busy: from the street or another line to a platform, or back. Like all
// the others they follow from the clock alone; only their roads are kept. fn(who, road, seconds since he set out); back(road): the same road the other way round.
template <class Road> struct RoomCrowd {
  static constexpr double SLOT = 195;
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
      const int N = MANY[std::min<int>(5, roomLooks().group[g]->busy)] / (late ? 6 : 1);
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
          o->turn = turn, o->road = Road();
          Road r;
          r.pace = 1.15f + .4f * ((h >> 12 & 255) / 255.f);
          const int s = stn[(h >> 3) % stn.size()];
          const bool down = h >> 21 & 1;
          const MetroLine &l = gMetro.line[gMetro.stn[s].line];
          const int last = l.ends(s, 0) ? 1 : l.ends(s, 1) ? -1 : 0;  // the platform where trains only arrive: nobody goes there, and nobody comes from the other one
          roomRoad(s, last ? (down ? -last : last) : h >> 22 & 1 ? 1 : -1, h, r, down);
          if (r.p.size() < 2) continue;
          if (!down) r = back(r);  // now it begins at the platform
          const RailStnRow &q = RAIL_STN[s];  // and some steps along that
          const vec3 e = down ? r.p.back() : r.p[0];
          const vec2 u = RoomGraph::dirOf(q.yaw), v = RoomGraph::right(u), d{e.x - q.x, e.z - q.z};
          const float a = dot(d, u), b = dot(d, v), f = sgn(a) * std::max(0.f, std::min(fabsf(a), q.half) - 5 - 14 * ((h >> 5 & 127) / 127.f));
          const vec2 w = vec2{q.x, q.z} + u * f + v * (q.form == 1 ? clampf(b, -1.f, 1.f) : sgn(b) * clampf(fabsf(b), 4.2f, 5.2f));
          if (down) r.to({w.x, q.y, w.y}), o->road = r;
          else {
            Road z;
            z.pace = r.pace;
            z.to({w.x, q.y, w.y});
            for (size_t j = 0; j < r.p.size(); j++) z.to(r.p[j], r.k[j]);
            o->road = z;
          }
        }
        if (const double u = t - turn * SLOT; o->road.p.size() > 1 && u < o->road.time()) fn(h, o->road, (float)u);
      }
    }
  }
};
