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
    if (NEW_YORK) return;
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
