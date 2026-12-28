// ============================================================================
//  THE METRO OF PARIS: ITS ROOMS
//     Ticket halls, stairs, corridors and the ways down from the street, laid
//     beforehand by rooms.py; the table stands in rooms.inc. For every name on
//     the map there is one group of rooms, and all of them hang together.
//     Heights are floors. Measures are outside ones: walls stand inside them.
// ============================================================================
struct RoomPoint {
  float x, z, y;
};
struct RoomHallRow {
  short group, stn;       // its line, by the number of the station in RAIL_STN
  unsigned char kind;     // 0 below ground, 1 on the street below a viaduct, 2 a small house on the street beside a cutting
  signed char end;        // the end of the platforms it stands at: 0 near, 1 far, 2 neither
  float x, z, yaw, hl, hw, y;  // middle, heading (away from the platforms), half length along it, half width, floor
  float gate;             // the gates stand across it here, along the heading from the middle: ways to the platforms and to other lines leave the hall before them, ways to the street beyond
  float head;             // room for its ceiling: 3 m, or up to the viaduct
};
enum { ROOM_STAIR, ROOM_CHANGE, ROOM_STREET };
struct RoomWayRow {  // a passage along its middle line; between two points with different floors run steps, or an escalator where `lift` says so
  short group;
  unsigned char kind;     // ROOM_STAIR from a platform, ROOM_CHANGE between lines, ROOM_STREET to an opening
  unsigned char flags;    // 1 it climbs so far that an escalator belongs there, 2 it leads from the street to within the gates, so gates stand in it, 4 a passage from one platform to the other below the tracks
  int a, b;               // what it leads from and to, see RoomNode
  float hw;               // half width
  int p0, p1;             // ROOM_PT
};
struct RoomMouthRow {
  short group;
  unsigned char kind;     // 0 an opening of 5.8 by 2.2 m in the pavement, 1 a door of a hall on the street
  unsigned char no;       // the number on its sign, 0 for none
  float x, z, yaw;        // middle; the way one comes up and out
  float y, floor, run;    // street where one steps out, foot of the stairs, how far from the upper edge of the opening to the foot in plan
  short way, hall;        // the way at its foot, or the hall whose door it is; else -1
  signed char side;       // where people walk past it: 1 on the right of the yaw, -1 on the left
  float wider;            // so much wider the pavement has to be made for it, 0 for most
  const char *name;       // what its sign says, with accents
};
struct RoomGroupRow {
  const char *name, *sign;
  int hall0, hall1, way0, way1, mouth0, mouth1;
};
struct RoomOutline {
  int p0, p1;             // ROOM_EDGE, a closed outline
  unsigned char kind;     // 0 no houses here: a line runs in the open; 1 pavement here
};
struct RoomMoveRow {      // things of the street that stand where an opening is
  float x, z;
  short mouth;
  char what;              // t tree, b bench or bin, k kiosk, column or toilet
};
#include "rooms.inc"

// The ground that the open stretches of the lines in use need where houses would stand.
static std::vector<std::vector<vec2>> railGround() {
  std::vector<std::vector<vec2>> o;
  for (auto &q : ROOM_OUTLINE) {
    if (q.kind) continue;
    std::vector<vec2> p(ROOM_EDGE + q.p0, ROOM_EDGE + q.p1);
    bool runs = false;
    for (auto &l : RAIL_LINE)
      for (int i = l.bit0; i < l.bit1 && !runs && railOpen(l.name); i++) {
        const RailBitRow &b = RAIL_BIT[i];
        for (float s = 0; s < b.L && !runs; s += 8) {
          const float e = b.a + b.k * s * .5f;
          runs = Paris::inside(p, {b.x + cosf(e) * s, b.z + sinf(e) * s});
        }
      }
    if (runs) o.push_back(p);
  }
  for (int i = 0; i < (int)(sizeof ROOM_HALL / sizeof *ROOM_HALL); i++) {  // and where steps lead down from the door of a hall on the street, the houses leave room for them and for whoever comes down
    const RoomHallRow &h = ROOM_HALL[i];
    if (!h.kind || !railOpen(RAIL_LINE[RAIL_STN[h.stn].line].name)) continue;
    float more[4] = {0, 0, 0, 0};  // ahead, right, back, left
    bool any = false;
    for (auto &m : ROOM_MOUTH)
      if (const int n = (int)ceilf(fabsf(m.y + CURB - m.floor) / .17f); m.kind && m.hall == i && n > 2) more[(int)lroundf((m.yaw - h.yaw) / (PI / 2) + 8) & 3] = .05f + n * .3f + 1.25f, any = true;
    if (!any) continue;
    const vec2 u{cosf(h.yaw), sinf(h.yaw)}, v{-u.y, u.x}, c{h.x, h.z};
    const float a = h.hl + more[0], b = h.hw + more[1], d = -h.hl - more[2], e = -h.hw - more[3];
    o.push_back({c + u * d + v * e, c + u * a + v * e, c + u * a + v * b, c + u * d + v * b});
  }
  return o;
}

// Ends of ways: a hall, another way (joined at the first or last point), a platform of a station, an opening.
struct RoomNode {
  enum Kind { HALL, WAY, PLATFORM, MOUTH } kind;
  int i, side;            // side, for platforms: 1 on the right of the first direction, -1 on the left, 0 between the tracks
  static RoomNode of(int v) {
    const int k = v / 100000, w = v % 100000;
    return k == 2 ? RoomNode{PLATFORM, w / 4, w % 4 - 1} : RoomNode{(Kind)k, w, 0};
  }
};
// The steps before a door on the street: how far the pavement a metre outside lies above the floor of the hall, and where it is reached.
struct DoorSteps {
  float g = 0, end = 0;  // 0: no steps
  int n = 0;
  explicit DoorSteps(const RoomMouthRow &m) {
    g = terrainY(m.x + cosf(m.yaw), m.z + sinf(m.yaw)) - m.floor;
    if (fabsf(g) > .02f) n = std::max(1, (int)ceilf(fabsf(g) / .17f)), end = .05f + n * .3f;
  }
};
// Halls on the street and the stairs that end there: where the land slopes and lies higher than their floors it is taken away, or one would walk through it knee-deep.
static void roomPits(MetroMap &m) {
  auto dig = [&](vec2 o, float yaw, float u0, float u1, float w) {
    const vec2 u{cosf(yaw), sinf(yaw)}, v{-u.y, u.x};
    MetroMap::Pit q{{o + u * u0 - v * w, o + u * u1 - v * w, o + u * u1 + v * w, o + u * u0 + v * w}};
    q.room = true;
    m.addPit(q);
  };
  auto runs = [](int stn) { return railOpen(RAIL_LINE[RAIL_STN[stn].line].name); };
  for (auto &h : ROOM_HALL) {
    if (!h.kind || !runs(h.stn)) continue;
    const float c = cosf(h.yaw), s = sinf(h.yaw), hl = h.hl - .1f, hw = h.hw - .1f;
    bool high = false;
    for (int i = -6; i <= 6; i++)
      for (int j = -6; j <= 6; j++) {
        const float a = hl * i / 6, b = hw * j / 6;
        high |= terrainY(h.x + c * a - s * b, h.z + s * a + c * b) > h.y + .02f;
      }
    if (high) dig({h.x, h.z}, h.yaw, -hl, hl, hw);
  }
  for (auto &q : ROOM_MOUTH)
    if (q.kind && runs(ROOM_HALL[q.hall].stn))
      if (const DoorSteps d(q); d.g > .02f) dig({q.x, q.z}, q.yaw, -.2f, d.end, .95f);
  for (auto &w : ROOM_WAY) {
    bool air = false, street = false;
    for (int v : {w.a, w.b}) {
      const RoomNode n = RoomNode::of(v);
      air |= n.kind == RoomNode::PLATFORM && RAIL_STN[n.i].air == 6 && runs(n.i), street |= n.kind == RoomNode::HALL && ROOM_HALL[n.i].kind;
    }
    if (!air || !street) continue;
    for (int j = w.p0; j + 1 < w.p1; j++) {
      const RoomPoint &a = ROOM_PT[j], &b = ROOM_PT[j + 1];
      const vec2 A{a.x, a.z}, e = vec2{b.x, b.z} - A;
      const float L = len(e), hw = w.hw - .05f, yaw = atan2f(e.y, e.x);
      if (L < .05f) continue;
      const vec2 u = e * (1 / L), v{-u.y, u.x};
      float lo = 1e9f, hi = -1e9f;
      const int n = std::max(1, (int)ceilf(L / .25f));
      for (int i = 0; i <= n; i++)
        for (float x : {-hw, 0.f, hw})
          if (const vec2 p = A + e * ((float)i / n) + v * x; terrainY(p.x, p.y) > lerp(a.y, b.y, (float)i / n) + .02f) lo = std::min(lo, L * i / n), hi = std::max(hi, L * i / n);
      if (hi >= lo) dig(A, yaw, std::max(-.1f, lo - .3f), std::min(L + .1f, hi + .3f), hw);
    }
  }
}
struct MetroRooms {
  static constexpr float C = 64;
  static const int NX = 160, NZ = 138;
  std::vector<std::vector<short>> cell{(size_t)NX * NZ};  // openings by place, so that nobody has to look through all of them
  std::vector<short> group;                               // of each station
  static int at(float x, float z) {
    const int i = (int)floorf((x + 5120) / C), j = (int)floorf((z + 4416) / C);
    return i < 0 || j < 0 || i >= NX || j >= NZ ? -1 : j * NX + i;
  }
  MetroRooms() : group(sizeof RAIL_STN / sizeof *RAIL_STN, -1) {
    for (int m = 0; m < (int)(sizeof ROOM_MOUTH / sizeof *ROOM_MOUTH); m++)
      if (const int c = at(ROOM_MOUTH[m].x, ROOM_MOUTH[m].z); c >= 0) cell[c].push_back((short)m);
    for (auto &h : ROOM_HALL) group[h.stn] = h.group;
    for (auto &w : ROOM_WAY)
      for (int v : {w.a, w.b})
        if (const RoomNode n = RoomNode::of(v); n.kind == RoomNode::PLATFORM) group[n.i] = w.group;
  }
  // Is there an opening so near that nothing may stand here? `room`: metres kept free round its parapet, 1.2 where people walk.
  int mouthBy(float x, float z, float room) const {
    for (int dj = -1; dj <= 1; dj++)
      for (int di = -1; di <= 1; di++) {
        const int c = at(x + di * 8, z + dj * 8);
        if (c < 0 || (di && at(x, z + dj * 8) == c) || (dj && at(x + di * 8, z) == c)) continue;
        for (int m : cell[c]) {
          const RoomMouthRow &q = ROOM_MOUTH[m];
          if (q.kind) continue;
          const float dx = x - q.x, dz = z - q.z, u = dx * cosf(q.yaw) + dz * sinf(q.yaw), v = dz * cosf(q.yaw) - dx * sinf(q.yaw);
          if (fabsf(u) < 3.1f + room && fabsf(v) < 1.3f + room) return m;
        }
      }
    return -1;
  }
};
static const MetroRooms &metroRooms() {
  static const MetroRooms r;
  return r;
}
