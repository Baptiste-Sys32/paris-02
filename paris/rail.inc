// ============================================================================
//  THE METRO OF PARIS: WHERE IT RUNS
//     Everything is laid beforehand by metro.py and stands in metro.inc. A line
//     is one closed track, as in section 4b: out, round, back, round. Lines
//     that go on beyond the map turn back near its edge, below ground.
// ============================================================================
struct RailBitRow {
  float x, z, a, L, k;
};  // L metres from (x, z) along heading a, turning k radians a metre
struct RailLevRow {
  float s, y;
};  // height of the rail head at a distance along the ring
struct RailStopRow {
  short stn, side;
  float s;
};  // side: 1 when the platform is on the right of the train, -1 on the left
struct RailPartRow {
  unsigned char kind;
  float s0, s1, gap0, gap1;
  int flags;
  float o0, o1;
};  // a piece of the way, see MetroPart: from s0 to s1 along the ring, with the other track gap0 .. gap1 to its left. That track runs there from o0 back to o1, straight across from s0 and s1; -1: this track is alone.
    // flags: for kind 0 the station, else 1 a bridge over water, 2 through the station hall of Austerlitz, 4 level with the ground and not in a cutting
struct RailStnRow {
  const char *name;
  short line;
  float x, z, yaw, y, half, gap;  // middle of the platforms, heading of the first direction, height of the platforms, half their length, how far the tracks lie apart
  unsigned char form, look;       // form: 0 a platform on either side, 1 one between the tracks, 2 two tracks but a platform only on the right of the first direction, 3 one track with the platform on its right; look: see StationLook
  float land;                     // height of the street above it
  const char *sign;               // the name with its accents, for signs that can show them
  unsigned char ends, air;        // ends where a ticket hall fits over the running tunnel: 1 the far one, 2 the near one. air: 0 below ground, 6 on a viaduct, 9 in a cutting or level with the ground
};
struct RailLineRow {  // every: seconds from one train to the next
  const char *name;
  unsigned col, ink;
  int kind, cars;
  float vmax, bend;
  int every, gates, bit0, bit1, lev0, lev1, stop0, stop1, part0, part1;
};
#include "metro.inc"
#include "metro_modern.inc"

#ifdef METRO_ALL  // for tests: every line runs
static bool gRailAll = true;
#else
static bool gRailAll = false;
#endif
// The lines that have their stations. The others are only drawn on the transport map: no train runs there, and nothing of them is built.
static const char *const RAIL_OPEN[] = {"1", "3", "3bis", "4", "6", "8", "9", "10", "11", "14"};
static bool railOpen(const char *name) {
  for (const char *n : RAIL_OPEN)
    if (!strcmp(n, name)) return true;
  return gRailAll;
}
static constexpr int RAIL_PARTS = (int)(sizeof RAIL_PART / sizeof *RAIL_PART);

// A piece of the way cut across: the middle between its two tracks (or its only one) at the height of the rail heads, the way to the right, and how far apart the tracks lie.
struct WayCut {
  float s;
  vec3 p, r;
  float g;
  vec3 ahead() const { return {r.z, 0, -r.x}; }
};
static WayCut wayCut(const RailPath &t, const RailPartRow &q, float u) {  // u: from 0 at its beginning to 1 at its end
  float a;
  const float s = lerp(q.s0, q.s1, u);
  const vec3 p = t.at(s, &a), r{-sinf(a), 0, cosf(a)};
  const float g = q.kind == 0 ? q.gap0 : q.kind == 2 || q.o0 < 0 ? 0 : -dot(flat(t.at(lerp(q.o0, q.o1, u)) - p), r);
  return {s, p - r * (g * .5f), r, g};
}
// The piece a line has at a place on its ring, whichever of its two tracks that is: a row of RAIL_PART, or -1.
static int railRow(const RailLineRow &l, const RailPath &t, float s) {
  const float all = t.total;
  s = t.wrap(s);
  auto in = [&](float a, float b) { return (s >= a && s < b) || (s + all >= a && s + all < b) || (s - all >= a && s - all < b); };
  for (int i = l.part0; i < l.part1; i++)
    if (const RailPartRow &q = RAIL_PART[i]; in(q.s0, q.s1) || (q.o0 >= 0 && in(std::min(q.o0, q.o1), std::max(q.o0, q.o1)))) return i;
  return -1;
}
static constexpr float RAIL_LOW = -.36f;  // the bed under the rail heads
static bool railAir(int row) { return row >= 0 && (RAIL_PART[row].kind == 6 || RAIL_PART[row].kind == 9 || (RAIL_PART[row].kind == 0 && RAIL_STN[RAIL_PART[row].flags].air)); }  // does it lie in the open?
static float railRoom(const RailPartRow &q, float g, bool wide) {  // from the middle to the outer side of all that belongs to a piece
  return q.kind == 0 ? (wide ? 9.9f : !strcmp(RAIL_STN[q.flags].name, "Porte de Champerret") || (RAIL_STN[q.flags].line == 12 && !strcmp(RAIL_STN[q.flags].name, "Chatelet")) || (RAIL_STN[q.flags].line == 9 && (!strcmp(RAIL_STN[q.flags].name, "Balard") || !strcmp(RAIL_STN[q.flags].name, "Lourmel") || !strcmp(RAIL_STN[q.flags].name, "Porte de Charenton"))) ? 10.9f : std::max(7.5f, modernReach(q.flags) + .6f)) : q.kind == 6 ? g * .5f + 3.2f : g * .5f + (wide ? 2.6f : 2.f) + (q.kind == 9 ? .6f : 0);
}

static void roomPits(MetroMap &m);  // see paris/rooms_load.inc
void MetroMap::paris() {
  for (auto &w : RAIL_STN) {
    MetroStation s{w.name, w.line, w.x, w.z, w.yaw, w.y, w.half, {MetroStation::NONE, MetroStation::NONE}, w.look};
    s.land = w.land;
    s.gap = w.gap;
    s.island = w.form == 1;
    s.form = w.form;
    s.air = w.air;
    s.sign = w.sign;
    stn.push_back(s);
  }
  for (auto &w : RAIL_LINE) {
    MetroLine l{w.name, w.col, w.ink, rollingOf(w.kind), w.vmax, w.bend, 0, {}, {}, {}, 0};
    l.car.cars = w.cars;
    if (!strcmp(w.name, "4")) l.mates = 3, l.mate = MP14, l.mate.cars = w.cars, l.mate.look = 1, l.twins = 3, l.twin = MP89, l.twin.cars = w.cars;  // a third of its trains are MP 14, a third MP 89 and a third MP 05
    if (!strcmp(w.name, "6")) l.mates = 5, l.mate = MP89C, l.mate.cars = w.cars, l.mate.look = 1;  // some are white and blue by now, most still jade
    if (!strcmp(w.name, "9")) l.car.look = 1;                                 // silver, with green doors
    if (w.kind == CK_MF67) l.car.look = !strcmp(w.name, "3bis") ? 2 : !strcmp(w.name, "10") ? 3 : !strcmp(w.name, "12") ? 4 : 0;  // see paris/train_mf67.inc
    if (!strcmp(w.name, "10")) l.mates = 4, l.mate = MF19, l.mate.cars = w.cars, l.twins = 5, l.twin = l.car, l.twin.look = 5;  // one train in four there is new, one in five has a face of jade
    if (w.kind == CK_MF77) l.car.look = !strcmp(w.name, "13") ? 3 : !strcmp(w.name, "7") ? 1 : 0;  // see paris/train_mf77.inc
    if (!strcmp(w.name, "8")) l.mates = 4, l.mate = l.car, l.mate.look = 2;                       // one train in four there still waits for its refit: white and jade
    if (!strcmp(w.name, "7bis")) l.car.look = 1;  // see paris/train_mf19.inc
    l.gates = w.gates;
    for (int i = w.bit0; i < w.bit1; i++) {
      const RailBitRow &b = RAIL_BIT[i];
      l.tr.bit.push_back({l.tr.total, b.L, b.x, b.z, b.a, b.k});
      l.tr.total += b.L;
    }
    for (int i = w.lev0; i < w.lev1; i++) l.tr.lev.push_back({RAIL_LEV[i].s, RAIL_LEV[i].y});
    for (int i = w.stop0; i < w.stop1; i++) l.stop.push_back({RAIL_STOP[i].stn, RAIL_STOP[i].side, RAIL_STOP[i].s});
    for (int i = w.part0; i < w.part1; i++) {  // platforms are straight or lie on one steady arc; there the ends of the cars swing out and their middle swings in, so the platforms keep away
      const RailPartRow &q = RAIL_PART[i];
      if (q.kind) continue;
      MetroStation &s = stn[q.flags];
      const float k = l.tr.find(l.tr.wrap((q.s0 + q.s1) * .5f)).k, in = l.car.L * .33f, end = std::max(l.car.L * .5f, l.car.nose);
      s.bend = fabsf(k) < 1e-6f ? 0 : k / (1 + k * s.gap * .5f);
      s.rim = std::max(l.rim(), l.car.out + .06f) + std::max(in * in, end * end - in * in) * .5f * fabsf(k);
    }
    const bool open = railOpen(w.name);
    settle(l, open);
    if (l.round > 0) l.trains = std::max(1, std::min(99, (int)lround(l.round / w.every)));  // 99: see MetroNow::key
    if (!strcmp(w.name, "3") && l.trains > 3) l.mates = (l.trains + 1) / 2, l.mate = l.car, l.mate.look = 1;  // two trains there have a face of jade
    line.push_back(l);
    if (!open) continue;
    for (int i = w.part0; i < w.part1; i++) {
      const RailPartRow &q = RAIL_PART[i];
      const int n = (int)line.size() - 1;
      MetroPart p{q.kind, q.kind ? n : q.flags, i, 1e9f, -1e9f, 1e9f, -1e9f, q.s0, q.s1};
      const int m = std::max(1, (int)ceilf((q.s1 - q.s0) / 4));
      const bool high = q.kind == 6 || (q.kind == 0 && stn[q.flags].air == 6);  // the ground below it stays what it is, but where it has to dive under a quay
      for (int j = 0; j <= m; j++) {
        const WayCut c = wayCut(l.tr, q, (float)j / m);
        const float r = railRoom(q, c.g, l.wide());
        p.x0 = std::min(p.x0, c.p.x - r), p.x1 = std::max(p.x1, c.p.x + r), p.z0 = std::min(p.z0, c.p.z - r), p.z1 = std::max(p.z1, c.p.z + r);
        if (!high || terrainY(c.p.x, c.p.z) > c.p.y + 1.9f) stamp(c.p.x - r, c.p.x + r, c.p.z - r, c.p.z + r, high || q.kind == 9 || (!q.kind && stn[q.flags].air) ? 1 | 8 : 1);
      }
      part.push_back(p);
      if (railAir(i)) {  // where the land is higher than the bed of the track or the platforms there is none
        const int k = std::max(1, (int)ceilf((q.s1 - q.s0) / 4));
        const float top = q.kind ? RAIL_LOW + .1f : .72f, r = q.kind == 9 ? 2.4f : q.kind ? 2.5f : stn[q.flags].air == 9 && stn[q.flags].bend != 0 ? 7.32f : 7.05f;  // on a bend (Bastille) as far as under the parapet, or the paving shows through the wall
        auto high = [&](const WayCut &c, float w) {
          const vec3 a = c.p + c.r * (w * (q.kind ? c.g * .5f + r : r)), b = c.p;
          return terrainY(a.x, a.z) > c.p.y + top || terrainY(b.x, b.z) > c.p.y + RAIL_LOW + .1f;
        };
        std::vector<char> lid(k, 0);
        if (!q.kind && stn[q.flags].air == 9) {  // a street that crosses it stays, on a bridge as broad as the street with its pavements
          const Paris &P = ::paris();
          for (int j = 0; j < k; j++)
            for (float f : {0.f, .5f, 1.f})
              for (float w = -1; w < 1.1f && !lid[j]; w += .25f) {
                const WayCut c = wayCut(l.tr, q, (j + f) / k);
                const vec2 p{c.p.x + c.r.x * w * r, c.p.z + c.r.z * w * r};
                if (P.land(p.x, p.y) - c.p.y < 5) continue;  // no room for one above the trains: there the station lies beside the street
                for (auto &o : P.street) {
                  if (fabsf(o.p[0].x - p.x) > o.len() + 20 || fabsf(o.p[0].y - p.y) > o.len() + 20) continue;
                  lid[j] |= Paris::toLine(o.p, p) < o.hw + std::min(o.sw, 3.f);
                }
              }
          int j0 = 0, j1 = k;
          while (j0 < k && !lid[j0]) j0++;
          while (j1 > j0 && !lid[j1 - 1]) j1--;
          if (j0 < j1) {  // no narrow slit is left at an end
            if (j0 * 4 < 9) j0 = 0;
            if ((k - j1) * 4 < 9) j1 = k;
            for (int j = j0; j < j1; j++) lid[j] = 1;
            const float H = stn[q.flags].half;
            stn[q.flags].lid[0] = H * (2.f * j0 / k - 1), stn[q.flags].lid[1] = H * (2.f * j1 / k - 1);
          }
        }
        for (int j = 0; j < k; j++) {
          if (lid[j]) continue;
          const WayCut a = wayCut(l.tr, q, (float)j / k), b = wayCut(l.tr, q, (j + 1.f) / k);
          if (!high(a, -1) && !high(a, 1) && !high(b, -1) && !high(b, 1)) continue;
          auto at = [&](const WayCut &c, float w) { const vec3 o = c.p + c.r * (w * (q.kind ? c.g * .5f + r : r)); return vec2{o.x, o.z}; };
          addPit({{at(a, -1), at(b, -1), at(b, 1), at(a, 1)}});
        }
      }
      if (q.kind != 8) continue;
      for (int e = 0; e < 2; e++)
        if (railAir(railRow(w, l.tr, e ? q.s1 + .3f : q.s0 - .3f))) {
          const WayCut c = wayCut(l.tr, q, (float)e);
          const vec3 a = c.ahead() * (e ? 1.f : -1.f);
          portal.push_back({c.p, a.x < 0 ? -1.f : 1.f, {a.x, a.z}});
        }
    }
  }
  for (auto &l : line)  // into a cutting one looks from the street as well, however deep it is: Bastille. settle() did not know them yet
    if (l.trains)
      for (auto &g : l.leg) {
        const float more = l.length() * .5f, L = g.ds * (g.v.size() - 1) + more;
        for (float s = -more; s < L && !g.air; s += 8) {
          const vec3 p = l.tr.at(g.s0 + s);
          g.air = dugOut(p.x, p.z, false);
        }
      }
  roomPits(*this);
}
