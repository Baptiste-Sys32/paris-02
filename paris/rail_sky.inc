// A hall on a viaduct that comes out of a hillside and crosses a street before its far end (Passy): from the hill to the street and behind the street it stands on walls of stone, and one wide arch
// leads over the roadway and its pavements. All of it along and across the hall, from its middle.
struct HallArch {
  static constexpr float V = 7.42f, WALK = 2.4f;  // the outer face of the walls; so much pavement on either side of the roadway stays free
  int stn = -1;
  float from = 0, to = 0;      // where the walls come out of the hill, and where they end: at the ticket hall
  float a[2] = {}, b[2] = {};  // the opening, on the left face and on the right one: the street may cross at an angle
  vec2 o, u, v;

  float open0(float w) const { return lerp(a[0], a[1], (w / V + 1) * .5f); }
  float open1(float w) const { return lerp(b[0], b[1], (w / V + 1) * .5f); }
  float wallBy(vec2 p) const {  // metres to its walls, 0 inside; what lies under the arch counts as open
    const vec2 l{dot(p - o, u), dot(p - o, v)};
    const float w = clampf(l.y, -V, V), side = std::max(0.f, fabsf(l.y) - V - .25f), x0 = open0(w), x1 = open1(w);
    return std::min(len(vec2{std::max({from - l.x, l.x - x0, 0.f}), side}), len(vec2{std::max({x1 - l.x, l.x - to, 0.f}), side}));
  }
};
static const std::vector<HallArch> &hallArches() {
  static const std::vector<HallArch> all = [] {
    std::vector<HallArch> r;
    for (int i = 0; i < (int)gMetro.stn.size(); i++) {
      const MetroStation &s = gMetro.stn[i];
      if (s.air != 6 || s.bend != 0) continue;
      auto at = [&](float x, float w) { return MetroMap::place(s, x, w); };
      auto land = [&](float x, float w) { const vec2 p = at(x, w); return terrainY(p.x, p.y) - s.y; };
      if (land(-s.half, 0) < 1 || land(s.half, 0) > -4.5f) continue;
      HallArch h;
      h.stn = i, h.o = at(0, 0), h.u = at(1, 0) - h.o, h.v = at(0, 1) - h.o, h.from = -s.half;
      for (float x = -s.half; x < s.half && std::min(land(x, -h.V), land(x, h.V)) > .7f; x += .5f) h.from = x;
      bool ok = true;
      for (int e = 0; e < 2; e++) {
        float lo = 1e9f, hi = -1e9f;
        for (float x = h.from; x < s.half; x += .1f)
          if (const vec2 p = at(x, e ? h.V : -h.V); paris().zone(p.x, p.y) == Paris::ROAD) lo = std::min(lo, x), hi = x;
        h.a[e] = lo - h.WALK, h.b[e] = hi + h.WALK, ok &= hi > lo && hi - lo < 16 && h.a[e] > h.from + 3 && h.b[e] < s.half - 2;
      }
      if (!ok) continue;
      h.to = s.half + .9f;
      for (float x = s.half; x < s.half + 6; x += .1f)
        if (const vec2 p = at(x, 0); openingBy(p, -.3f) >= RoomGraph::NM) {
          h.to = x;
          break;
        }
      r.push_back(h);
    }
    return r;
  }();
  return all;
}
static bool walled(vec2 p, float room) {  // do such walls stand there, or so near?
  for (auto &h : hallArches())
    if (len(p - h.o) < 60 && h.wallBy(p) < room) return true;
  return false;
}

// ---- the stretches in the open, by where they pass ----
// What stands in the street keeps clear of them: trees, kiosks, lamps on the bridges.
struct RailSky {
  struct Bit {
    vec2 a, b;    // the middle of the way
    float r;      // so much room to either side
    bool low;     // it lies in the ground, or hardly over it
    bool deep;    // so far below the street that crowns may reach over it
  };
  static constexpr float C = 32;
  std::vector<Bit> bit;
  std::unordered_map<int, std::vector<int>> in;
  static int key(float x, float z) { return (int)floorf((x - MAP_X0) / C) + 8 + ((int)floorf((z - MAP_Z0) / C) + 8) * 4096; }
  RailSky() {
    for (auto &p : gMetro.part) {
      if (p.kind >= 20 || !railAir(p.b)) continue;
      const RailPartRow &q = RAIL_PART[p.b];
      const MetroLine &l = gMetro.line[p.kind ? p.a : gMetro.stn[p.a].line];
      const int m = std::max(1, (int)ceilf((q.s1 - q.s0) / 10));
      for (int j = 0; j < m; j++) {
        const WayCut a = wayCut(l.tr, q, (float)j / m), b = wayCut(l.tr, q, (j + 1.f) / m);
        const int n = (int)bit.size();
        bit.push_back({{a.p.x, a.p.z}, {b.p.x, b.p.z}, q.kind ? a.g * .5f + 2.6f : 7.6f, q.kind == 9 || terrainY(a.p.x, a.p.z) > a.p.y - 3.4f, terrainY(a.p.x, a.p.z) > a.p.y + 1.5f});
        for (float z = std::min(a.p.z, b.p.z) - 12; z < std::max(a.p.z, b.p.z) + 12 + C; z += C)
          for (float x = std::min(a.p.x, b.p.x) - 12; x < std::max(a.p.x, b.p.x) + 12 + C; x += C)
            if (auto &v = in[key(std::min(x, std::max(a.p.x, b.p.x) + 12), std::min(z, std::max(a.p.z, b.p.z) + 12))]; v.empty() || v.back() != n) v.push_back(n);
      }
    }
  }
  float off(vec2 p, bool *low = nullptr, bool *deep = nullptr) const {  // metres from its outer edge, below 0 inside; 9 when there is none so near
    float best = 9;
    if (const auto c = in.find(key(p.x, p.y)); c != in.end())
      for (int i : c->second) {
        const Bit &q = bit[i];
        const vec2 e = q.b - q.a;
        const float d = len(p - q.a - e * sat(dot(p - q.a, e) / std::max(.01f, dot(e, e)))) - q.r;
        if (d >= best) continue;
        best = d;
        if (low) *low = q.low;
        if (deep) *deep = q.deep;
      }
    return best;
  }
};
static const RailSky &railSky() {
  static const RailSky s;
  return s;
}
