// ============================================================================
//  PARIS: WHERE PEOPLE WALK
//     A line along every pavement between kerb and houses, the crossings at the
//     junctions, the decks of the bridges, the paths of the parks and the
//     streets without cars.
// ============================================================================
inline void WalkNet::build() {
  const Paris &P = paris();
  City::Hash wall;  // the building lines
  for (int k = 0; k < (int)P.front.size(); k++)
    for (size_t i = 0, n = P.front[k].p.size(); i < n; i++) wall.add(P.front[k].p[i], P.front[k].p[(i + 1) % n]);
  for (auto *v : {&city().fence, &city().gwall})  // and the railings and walls
    for (auto &t : *v)
      for (auto &e : t) wall.add(e.a, e.b);
  for (auto &q : gMetro.pit)
    if (!q.room) wall.add(q.p[0], q.p[1]), wall.add(q.p[2], q.p[3]), wall.add(q.p[1], q.p[2]);  // and the walls of the cuttings of the metro
  auto blocked = [&](vec2 a, vec2 b) {  // does a building line lie between them?
    bool hit = false;
    const vec2 m = (a + b) * .5f;
    for (float L = len(b - a), t = 0; !hit && t <= L; t += 2.5f) hit = siteAt(a + (b - a) * (t / std::max(L, .01f)), true) >= 0;  // or a landmark?
    if (hit) return true;
    wall.near(m, len(b - a) * .5f + 1, [&](const City::Hash::L &l) {
      auto turn = [](vec2 p, vec2 q, vec2 r) { return (q.x - p.x) * (r.y - p.y) - (q.y - p.y) * (r.x - p.x); };
      if ((turn(a, b, l.a) > 0) != (turn(a, b, l.b) > 0) && (turn(l.a, l.b, a) > 0) != (turn(l.a, l.b, b) > 0)) hit = true;
    });
    return hit;
  };
  auto depth = [&](vec2 p, vec2 in) {  // how far it is from the kerb to the houses
    float d = 6;
    const vec2 q = p + in * 6.f;
    wall.near((p + q) * .5f, 4, [&](const City::Hash::L &l) {
      const vec2 e = l.b - l.a, w = l.a - p;
      const float D = in.x * e.y - in.y * e.x;
      if (fabsf(D) < 1e-5f) return;
      const float t = (w.x * e.y - w.y * e.x) / D, u = (w.x * in.y - w.y * in.x) / D;
      if (t > .1f && t < d && u >= -.01f && u <= 1.01f) d = t;
    });
    return d;
  };
  auto on = [&](vec2 p, float lift = CURB) { return vec3{p.x, P.land(p.x, p.y) + lift, p.y}; };
  std::vector<std::vector<int>> ring(P.pad.size());  // the links of each pavement, one of each pair
  for (int k = 0; k < (int)P.pad.size(); k++) {
    const auto &o = P.pad[k].p;
    if (o.size() < 3 || fabsf(Paris::size(o)) < 60) continue;
    struct Stop {
      vec2 p;
      float in, d;
    };
    std::vector<Stop> st;
    const size_t n = o.size();
    for (size_t i = 0; i < n; i++) {  // along the kerb, a point every few metres
      const vec2 a = o[i], b = o[(i + 1) % n], e = b - a;
      const float L = len(e);
      if (L < .3f) continue;
      const vec2 u = e * (1 / L), in{-u.y, u.x};
      const int m = std::max(1, (int)(L / 9));
      for (int j = 0; j < m; j++) {
        const vec2 p = a + e * ((j + .5f) / m);
        const float d = walled(p, 12) ? std::min(depth(p, in), HallArch::WALK - .1f) : depth(p, in), w = clampf(d * .52f, .7f, 2.6f);  // under a station that spans the street, and shortly before it, nearer to the kerb
        st.push_back({p + in * w, w, d});
      }
    }
    auto good = [&](vec2 p) { return P.zone(p.x, p.y) == k; };
    // Leaves out what does not bend, and every point that fell off the pavement.
    std::vector<Stop> q;
    for (auto &s : st)
      if (good(s.p) && (q.empty() || len(q.back().p - s.p) > 1.6f)) q.push_back(s);
    std::vector<Stop> r;
    for (size_t i = 0; i < q.size(); i++) {
      if (!r.empty() && i + 1 < q.size()) {
        const vec2 a = r.back().p, c = q[i + 1].p, e = c - a;
        const float L = len(e);
        float off = 0;
        for (size_t j = i; j > 0 && len(q[j].p - a) > .01f && j + 12 > i; j--) off = std::max(off, fabsf((q[j].p.x - a.x) * e.y - (q[j].p.y - a.y) * e.x) / std::max(.1f, L));
        if (L < 42 && L > .5f && off < .22f && dot(q[i].p - a, e) > 0 && !walled(q[i].p, 24)) continue;  // where the street dips under a station all of them stay, so that nobody walks on air
      }
      r.push_back(q[i]);
    }
    if (r.size() < 3) continue;
    std::vector<int> id;
    for (auto &s : r) id.push_back(add(on(s.p)));
    for (size_t i = 0; i < r.size(); i++) {
      const Stop &a = r[i], &b = r[(i + 1) % r.size()];
      const float L = len(b.p - a.p);
      if (L < .4f || L > 60) continue;
      bool ok = !blocked(a.p, b.p);
      for (float s = 1; s < L && ok; s += 1.5f) ok = good(a.p + (b.p - a.p) * (s / L));
      if (!ok) continue;
      const float in = std::min(a.in, b.in), w = std::min(a.d, b.d);
      if (const int l = join(id[i], id[(i + 1) % r.size()], SIDE, -std::max(0.f, in - .7f), std::max(.06f, std::min(w - in - .5f, 2.2f))); l >= 0) ring[k].push_back(l);
    }
  }
  auto meet = [&](vec2 p, float most) {  // a node on the nearest pavement line of the block at p
    const int k = P.zone(p.x, p.y);
    if (k < 0 || k >= (int)ring.size()) return -1;
    int b = -1;
    float bd = most;
    for (int i : ring[k]) {
      const Link &l = link[i];
      const vec2 a{l.p.x, l.p.z}, u{l.d.x, l.d.z};
      const float s = clampf(dot(p - a, u), 0, l.len), d = len(p - a - u * s);
      if (d < bd) bd = d, b = i;
    }
    if (b < 0) return -1;
    const size_t was = link.size();
    const int m = split(b, on(p));
    if (link.size() > was) ring[k].push_back((int)was);
    return m;
  };
  // crossings
  for (int i = 0; i < (int)P.street.size(); i++)
    for (int e = 0; e < 2; e++) {
      if (!RoadMap::zebra(i, e)) continue;
      const Paris::Street &q = P.street[i];
      const float s = q.cut[e] + (RoadMap::ZEB0 + RoadMap::ZEB1) * .5f;
      vec2 d;
      const vec2 c = q.at(e ? q.len() - s : s, &d), n{-d.y, d.x};
      const int a = meet(c + n * (q.hw + .7f), 6), b = meet(c - n * (q.hw + .7f), 6), nd = e ? q.b : q.a;
      if (a < 0 || b < 0 || a == b) continue;
      const int l = join(a, b, CROSS, -1.1f, 1.1f);
      if (l < 0) continue;
      for (int j : {l, l + 1}) link[j].nd = P.node[nd].signal ? nd : -1, link[j].ph = gMap.arm(nd, i * 2 + e);
    }
  // nobody walks through the shelter of a bus stop: they keep to the side of the houses there
  for (auto &v : parisStops())
    for (auto &h : v)
      for (auto &l : link) {
        if (l.kind != SIDE || l.rev < 0 || len(l.p - h.p) > l.len + 5) continue;
        for (float u : {-2.9f, 0.f, 2.3f}) {
          const vec3 f = yawDir(h.yaw), in = side(f), r = h.p + f * u + in * .95f - l.p;  // in: to the houses
          const float s = dot(r, l.d), w = dot(r, side(l.d));
          if (s < -.5f || s > l.len + .5f || fabsf(w) > 4) continue;
          if (dot(side(l.d), in) > 0) l.lo = std::max(l.lo, w + .3f), l.hi = std::max(l.hi, l.lo + .1f);
          else l.hi = std::min(l.hi, w - .3f), l.lo = std::min(l.lo, l.hi - .1f);
          link[l.rev].lo = -l.hi, link[l.rev].hi = -l.lo;
        }
      }
  // bridges
  for (auto &b : P.span) {
    const Paris::Street &q = P.street[b.street];
    if (q.sw < .9f) continue;
    for (float g : {1.f, -1.f}) {
      int last = -1;
      const int m = std::max(1, (int)ceilf((b.s1 - b.s0) / 22));
      const float w = std::max(0.f, q.sw * .5f - .45f);
      for (int j = 0; j <= m; j++) {
        const float s = lerp(b.s0 + .6f, b.s1 - .6f, (float)j / m);
        vec2 d;
        const vec2 c = q.at(s, &d), p = c + vec2{-d.y, d.x} * (g * (q.hw + q.sw * .5f));
        const int n = add({p.x, b.y(s) + CURB, p.y});
        if (last >= 0) join(last, n, DECK, -w, w);
        if (!j || j == m) {
          const float t = j ? b.s1 + 2 : b.s0 - 2;
          const vec2 h = q.at(t), z = (t < 0 || t > q.len() ? c + d * (j ? 2.6f : -2.6f) : h) + vec2{-d.y, d.x} * (g * (q.hw + q.sw * .5f));
          if (const int a = meet(z, 9); a >= 0) join(n, a, DECK, 0, 0);
        }
        last = n;
      }
    }
  }
  // The great gardens, of which the plan shows no paths: their main walks, in the frame of the landmark. Each was walked from end to end.
  struct Alley {
    int site;
    std::vector<vec2> p;
  };
  static const Alley ALLEY[] = {
      {Site::TUILERIES, {{0, 352}, {0, 300}, {0, 256}, {-46, 240}, {-46, 182}, {0, 162}, {0, 60}, {0, -125}, {0, -165}, {-27, -184}, {-28, -236}, {0, -256}, {0, -335}}},
      {Site::TUILERIES, {{9, 300}, {46, 240}, {46, 182}, {9, 162}, {9, -160}, {34, -184}, {34, -238}, {9, -256}}},
      {Site::TUILERIES, {{-15, 150}, {-15, -125}}},
      {Site::TUILERIES, {{-108, -125}, {-15, -125}, {0, -125}, {108, -125}}},
      {Site::TUILERIES, {{-108, -125}, {-108, 60}, {0, 60}, {75, 60}}},
      {Site::TUILERIES, {{75, 60}, {100, 60}, {100, -125}}},
      {Site::LUXEMBOURG, {{31, 72}, {31, 166}, {31, 290}, {0, 303}, {-17, 330}, {-17, 440}}},
      {Site::LUXEMBOURG, {{-31, 72}, {-31, 166}, {-31, 290}, {0, 303}, {17, 330}, {17, 440}}},
      {Site::LUXEMBOURG, {{-31, 72}, {0, 70}, {31, 72}, {84, 74}, {88, 40}, {84, -40}, {84, -72}}},
      {Site::LUXEMBOURG, {{31, 166}, {93, 166}, {130, 170}, {150, 160}, {205, 105}, {222, 98}}},
      {Site::LUXEMBOURG, {{31, 290}, {110, 230}, {130, 170}}},
      {Site::LUXEMBOURG, {{88, 40}, {84, 62}, {160, 66}}},
      {Site::LUXEMBOURG, {{-31, 290}, {-110, 300}, {-190, 300}, {-250, 300}, {-330, 300}}},
      {Site::LUXEMBOURG, {{-31, 166}, {-93, 166}, {-190, 166}}},
      {Site::LUXEMBOURG, {{-260, 90}, {-190, 60}, {-190, 166}, {-190, 300}, {-190, 420}}},
      {Site::LOUVRE, {{-2.5f, 200}, {-3, 232}, {-10, 300}, {-18, 372}}},
      {Site::LOUVRE, {{3.6f, 215}, {3.6f, 232}, {-3, 290}, {-12, 372}}},
  };
  std::vector<Paris::Walk> walks = P.walk;
  for (auto &q : ALLEY) {
    Paris::Walk w{};
    w.park = true;
    for (vec2 l : q.p) w.p.push_back(sites()[q.site].world(l));
    walks.push_back(w);
  }
  // paths and streets without cars; where two begin at one point they share it
  std::map<std::pair<int, int>, int> spot;
  std::vector<std::pair<int, vec2>> ends;
  for (auto &w : walks) {
    int last = -1;
    vec2 was{};
    for (size_t i = 0; i < w.p.size(); i++) {
      std::vector<vec2> pts;
      if (i) {
        const float L = len(w.p[i] - w.p[i - 1]);
        const vec2 h = (w.p[i] + w.p[i - 1]) * .5f;
        const bool hump = fabsf(P.land(h.x, h.y) - (P.land(w.p[i].x, w.p[i].y) + P.land(w.p[i - 1].x, w.p[i - 1].y)) * .5f) > .2f;
        for (int j = 1, m = (int)(L / (hump ? 8 : 30)); j <= m; j++) pts.push_back(w.p[i - 1] + (w.p[i] - w.p[i - 1]) * ((float)j / (m + 1)));
      }
      pts.push_back(w.p[i]);
      for (vec2 p : pts) {
        const int z = P.zone(p.x, p.y);
        if (z < 0 || z >= (int)ring.size()) {
          if (last >= 0 && z == Paris::ROAD) ends.push_back({last, was});
          last = -1;
          continue;
        }
        if (siteAt(p, true) >= 0) {  // a landmark stands on it
          if (last >= 0) ends.push_back({last, was});
          last = -1;
          continue;
        }
        int &n = spot.try_emplace({(int)lrintf(p.x * 5), (int)lrintf(p.y * 5)}, -1).first->second;
        const bool fresh = n < 0;
        if (fresh) n = add(on(p, w.park ? CURB + .02f : CURB));
        if (last >= 0 && !blocked(was, p) && P.zone((p.x + was.x) * .5f, (p.y + was.y) * .5f) == z) w.steps ? join(last, n, PATH, .45f, 1.2f) : join(last, n, PATH, -.8f, .8f);  // a handrail stands in the middle of the stairs
        else if (last < 0) ends.push_back({n, p});
        last = n, was = p;
      }
    }
    if (last >= 0) ends.push_back({last, was});
  }
  for (auto &e : ends)
    if (node[e.first].out.size() < 2)
      if (const int a = meet(e.second, 14); a >= 0 && a != e.first && !blocked(e.second, {node[a].p.x, node[a].p.z})) join(e.first, a, PATH, -.6f, .6f);
  aroundOpenings();
  for (int i = 0; i < (int)link.size(); i++) {  // the ways round openings and halls may have come to lie over a line in a cutting: nobody walks out there
    Link &l = link[i];
    if (l.rev <= i || l.kind == DECK) continue;
    bool by = false, over = false;
    for (float s = 0; s < l.len + 4 && !by; s += 4)
      for (int k = 0; k < 4 && !by; k++) by = gMetro.bits(l.p.x + l.d.x * s + (k & 1 ? 3 : -3), l.p.z + l.d.z * s + (k & 2 ? 3 : -3)) & 16 || walled({l.p.x + l.d.x * s, l.p.z + l.d.z * s}, 4);
    for (float s = 0; by && !over && s < l.len + .4f; s += .4f) {
      const vec3 p = l.p + l.d * std::min(s, l.len), r = side(l.d);
      auto pit = [&](float w) { return gMetro.dugOut(p.x + r.x * w, p.z + r.z * w, false) || walled({p.x + r.x * w, p.z + r.z * w}, .35f); };
      over = pit(clampf(0, l.lo, l.hi));
      while (l.hi > std::max(0.f, l.lo) && pit(l.hi + .2f)) l.hi = std::max({0.f, l.lo, l.hi - .2f});
      while (l.lo < std::min(0.f, l.hi) && pit(l.lo - .2f)) l.lo = std::min({0.f, l.hi, l.lo + .2f});
    }
    if (!by) continue;
    const int j = l.rev;
    link[j].lo = -l.hi, link[j].hi = -l.lo;
    if (!over) continue;
    for (int k : {i, j}) {
      auto &v = node[link[k].a].out;
      v.erase(std::remove(v.begin(), v.end(), k), v.end());
    }
    link[i].rev = link[j].rev = -1;
  }
  // Beside an open station some of them now end before its wall: nobody walks into such a corner, where people would only gather.
  auto dead = [&](int n) {
    if (node[n].out.size() != 1) return false;
    const vec3 p = node[n].p;
    for (int k = 0; k < 8; k++)
      for (float r : {3.f, 6.f})
        if (gMetro.dugOut(p.x + r * cosf(TAU * k / 8), p.z + r * sinf(TAU * k / 8), false)) return true;
    return walled({p.x, p.z}, 6);
  };
  for (int n = 0; n < (int)node.size(); n++)
    for (int at = n; dead(at);) {
      const int i = node[at].out[0], j = link[i].rev, to = link[i].b;
      node[at].out.clear();
      auto &v = node[to].out;
      v.erase(std::remove(v.begin(), v.end(), j), v.end());
      link[i].rev = link[j].rev = -1;
      at = to;
    }
  cell.assign((size_t)CX * CZ, {});
  for (int i = 0; i < (int)link.size(); i++)
    if (link[i].rev > i) {
      int last = -1;
      const Link &l = link[i];
      for (float s = 0;; s += 10) {
        const int c = cellOf(l.p + l.d * std::min(s, l.len));
        if (c != last) cell[c].push_back(i);
        last = c;
        if (s >= l.len) break;
      }
    }
}
// The stairs to the metro take up part of a pavement: whoever would walk over them passes beside them, on the side that has more room.
inline void WalkNet::aroundOpenings() {
  const Paris &P = paris();
  const RoomGraph &G = roomGraph();
  auto on = [&](vec2 p) { return vec3{p.x, P.land(p.x, p.y) + CURB, p.y}; };
  std::map<int, std::vector<int>> by;             // the links by squares of CELL metres
  auto file = [&](int i) {
    const Link &l = link[i];
    int last = -1;
    for (float s = 0;; s += 10) {
      const int c = cellOf(l.p + l.d * std::min(s, l.len));
      if (c != last) by[c].push_back(i);
      last = c;
      if (s >= l.len) break;
    }
  };
  for (int i = 0; i < (int)link.size(); i++)
    if (link[i].rev > i) file(i);
  for (int turn = 0; turn < 2 * (RoomGraph::NM + RoomGraph::NH); turn++) {  // all of them twice: the way round one may lead over the next
    const int m = turn % (RoomGraph::NM + RoomGraph::NH);
    RoomMouthRow q = ROOM_MOUTH[std::min(m, RoomGraph::NM - 1)];
    float HU = 3.07f, HV = 1.27f;  // half of what they take up, parapets included
    if (m >= RoomGraph::NM) {      // a ticket hall that stands on the street is in the way as well
      const RoomHallRow &h = ROOM_HALL[m - RoomGraph::NM];
      if (!G.hall[m - RoomGraph::NM] || !h.kind) continue;
      q.x = h.x, q.z = h.z, q.yaw = h.yaw, q.side = 1, q.wider = 0, HU = h.hl + .3f, HV = h.hw + .3f;
    } else if (!G.mouth[m] || q.kind)
      continue;
    else if (roomLooks().mouth[m].style == MS_BAY)  // its walls are thicker than a parapet
      HU = 3.4f, HV = roomLooks().mouth[m].more & MF_SLIM ? 1.27f : 1.9f;
    std::vector<int> near;
    for (int k = 0; k < 9; k++)
      if (const auto it = by.find(cellOf(vec3{q.x + (k % 3 - 1) * 12.f, 0, q.z + (k / 3 - 1) * 12.f})); it != by.end()) near.insert(near.end(), it->second.begin(), it->second.end());
    std::sort(near.begin(), near.end()), near.erase(std::unique(near.begin(), near.end()), near.end());
    const float pass = q.side < 0 ? -1.f : 1.f;
    auto away = [&](vec3 p) { return RoomGraph::local(q, {p.x, p.z}); };
    auto room = [&](vec2 l, vec2 to) {  // how far beside l there is still paving
      float r = 0;
      for (float k = .5f; k < 2.6f; r = k, k += .5f)
        if (const vec2 g = RoomGraph::world(q, l.x + to.x * k, l.y + to.y * k); P.zone(g.x, g.y) < 0 || openingBy(g, .3f) >= 0) break;
      return r;
    };
    auto widen = [&](int j, vec2 to, float r) {  // so far to that side one may stray, or people who meet there would stand before each other
      Link &l = link[j];
      const vec2 g = RoomGraph::world(q, to.x, to.y) - vec2{q.x, q.z}, s{side(l.d).x, side(l.d).z};
      (dot(g, s) > 0 ? l.hi : l.lo) = dot(g, s) > 0 ? std::max(l.hi, r) : std::min(l.lo, -r);
      link[l.rev].lo = -l.hi, link[l.rev].hi = -l.lo;
    };
    // ends that lie on it move over to that side
    std::vector<int> moved;
    for (int i : near)
      for (int n : {link[i].a, link[i].b}) {
        vec2 l = away(node[n].p);
        if (fabsf(l.x) > HU + .5f || fabsf(l.y) > HV + .4f) continue;
        l.y = pass * (HV + .65f);
        node[n].p = on(RoomGraph::world(q, l.x, l.y)), moved.push_back(n);
      }
    for (int n : moved)
      for (int i : node[n].out)
        for (int j : {i, link[i].rev}) {
          Link &l = link[j];
          const vec3 e = node[l.b].p - node[l.a].p;
          l.p = node[l.a].p, l.len = std::max(.1f, len(e)), l.d = e / l.len;
          l.lo = std::max(l.lo, -.3f), l.hi = std::min(l.hi, .3f);
          if (j != i) widen(i, {0, pass}, std::min(1.2f, room(away(node[n].p), {0, pass})));
        }
    for (int i : near) {
      Link &l = link[i];
      if (l.rev < 0) continue;
      const vec2 a = away(l.p), b = away(l.p + l.d * l.len), d = b - a;
      float t0 = 0, t1 = 1;
      auto cut_ = [&](float p, float v, float h) {
        if (fabsf(v) < 1e-5f) {
          if (fabsf(p) > h) t1 = -1;
          return;
        }
        const float x = (-h - p) / v, y = (h - p) / v;
        t0 = std::max(t0, std::min(x, y)), t1 = std::min(t1, std::max(x, y));
      };
      cut_(a.x, d.x, HU + .3f), cut_(a.y, d.y, HV + .3f);
      if (t1 > t0) {  // straight across it: round its corners instead
        const vec2 in = a + d * t0, out = a + d * t1;
        float best = 1e9f;
        std::vector<vec2> way;
        for (float w : {pass, -pass}) {
          const float U = HU + .7f, V = w * (HV + .7f);
          const float u0 = in.x < out.x || (in.x == out.x && in.x < 0) ? -U : U;
          std::vector<vec2> r;
          if (fabsf(d.x) > fabsf(d.y)) r = {{u0, V}, {-u0, V}};
          else {  // it comes from the side: round the nearer end
            const float e = w * (in.x + out.x > 0 ? U : -U) * pass;
            r = {{e, in.y > 0 ? fabsf(V) : -fabsf(V)}, {e, in.y > 0 ? -fabsf(V) : fabsf(V)}};
          }
          bool ok = true;
          for (vec2 c : r) {
            const vec2 g = RoomGraph::world(q, c.x, c.y);
            ok &= P.zone(g.x, g.y) >= 0 || q.wider > 0;
          }
          const float L = len(r[0] - a) + len(r[1] - r[0]) + len(b - r[1]) + (ok ? 0 : 1000) + (w == pass ? 0 : 6);
          if (L < best) best = L, way = r;
        }
        const int A = l.a, B = l.b, kind = l.kind, j = l.rev;
        for (auto [n, k] : {std::pair<int, int>{A, i}, {B, j}}) {
          auto &v = node[n].out;
          v.erase(std::remove(v.begin(), v.end(), k), v.end());
        }
        link[i].rev = link[j].rev = -1;
        if (best > 900) continue;  // no room at either side
        const int c = add(on(RoomGraph::world(q, way[0].x, way[0].y))), e = add(on(RoomGraph::world(q, way[1].x, way[1].y)));
        const vec2 along = norm(way[1] - way[0]), to = dot(way[0], vec2{-along.y, along.x}) > 0 ? vec2{-along.y, along.x} : vec2{along.y, -along.x};
        const float free_ = std::min({room(way[0], to), room((way[0] + way[1]) * .5f, to), room(way[1], to)});
        auto turn_ = [&](vec2 p, vec2 to_, int from, int at) {  // from a place close beside it one more corner may be in between
          auto over = [&](vec2 u, vec2 v) {
            for (float x = .02f; x < 1; x += .02f)
              if (const vec2 g = u + (v - u) * x; fabsf(g.x) < HU + .1f && fabsf(g.y) < HV + .1f) return true;
            return false;
          };
          if (over(p, to_))
            for (vec2 k : {vec2{to_.x, -to_.y}, vec2{-to_.x, to_.y}})
              if (const vec2 g = RoomGraph::world(q, k.x, k.y); !over(p, k) && P.zone(g.x, g.y) >= 0) {
                const int n = add(on(g));
                if (const int j_ = join(n, at, kind, -.25f, .25f); j_ >= 0) file(j_);
                at = n;
                break;
              }
          return std::pair<int, int>{from, at};
        };
        for (auto [x, y] : {turn_(a, way[0], A, c), std::pair<int, int>{c, e}, turn_(b, way[1], B, e)})
          if (const int k = join(x, y, kind, -.25f, .25f); k >= 0) widen(k, to, x == c ? free_ : std::min(free_, 1.f)), file(k);
        continue;
      }
      // beside it: nobody strays over it
      for (float u : {-HU - .2f, HU + .2f, 0.f})
        for (float v : {-HV - .2f, HV + .2f, 0.f}) {
          const vec2 p = RoomGraph::world(q, u, v);
          const vec3 r = vec3{p.x, l.p.y, p.y} - l.p;
          const float s = dot(r, l.d), w = dot(r, side(l.d));
          if (s < -1 || s > l.len + 1) continue;
          if (w > 0) l.hi = std::max(l.lo, std::min(l.hi, w - .2f));
          else l.lo = std::min(l.hi, std::max(l.lo, w + .2f));
          link[l.rev].lo = -l.hi, link[l.rev].hi = -l.lo;
        }
    }
  }
}
