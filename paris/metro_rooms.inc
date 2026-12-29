// ============================================================================
//  THE METRO OF PARIS: TICKET HALLS, WAYS, OPENINGS
//     Built from the rows of rooms.inc, each piece by itself. A way is a set of
//     convex pieces (see RoomGraph::Cell); where some of them meet, in a bend
//     or where another way comes in, each is cut by the others, so that walls,
//     floor and vault close without teeth. What the signs say comes from the net.
// ============================================================================
// What is written in the halls and ways and on the street: names with their accents, the exits with their numbers.
struct RoomSigns {
  inline static std::vector<vec4> name, exit, number;  // per group; per opening; 1 and up
  inline static vec4 out, tickets, closed;
  static constexpr unsigned BLUE = 0x16357f;
  static vec4 plain() {  // nothing but the blue of the pictures: a board painted plainly in the same blue is a shade lighter, and every word would stand in a darker field
    const float w = out.z - out.x, h = out.w - out.y;
    return {out.x + w * .012f, out.y + h * .3f, out.x + w * .02f, out.y + h * .4f};
  }
  static void paint() {
    auto &A = gAtlas;
    const RoomGraph &g = roomGraph();
    name.assign(RoomGraph::NG, {}), exit.assign(RoomGraph::NM, {}), number.clear();
    for (int i = 0; i < RoomGraph::NG; i++)
      if (g.open[i]) name[i] = A.add(400, 60, [&](Paint &p) { p.all(BLUE), p.text(ROOM_GROUP[i].sign, F_HELV, 42, 200, 30, 0xf4f6fa, 380); });
    for (int i = 0; i < RoomGraph::NM; i++)
      if (g.mouth[i] && *ROOM_MOUTH[i].name) exit[i] = A.add(300, 30, [&](Paint &p) {
        std::string t = ROOM_MOUTH[i].name;
        t[0] = (char)toupper((unsigned char)t[0]);  // three in the table begin with a small letter
        p.all(BLUE), p.text(t.c_str(), F_HELV, 25, 4, 15, 0xffffff, 292, -1);
      });
    for (int i = 0; i < 30; i++)
      number.push_back(A.add(40, 40, [&](Paint &p) {
        p.all(0xffffff);
        p.text(std::to_string(i + 1).c_str(), F_HELV, 32, 20, 20, BLUE, 36);
      }));
    out = A.add(150, 40, [&](Paint &p) { p.all(BLUE), p.text("EXIT", F_HELV, 36, 75, 20, 0xffffff, 140); });
    tickets = A.add(300, 48, [&](Paint &p) { p.all(BLUE), p.text("TICKETS", F_HELV, 40, 150, 24, 0xffffff, 280); });
    closed = A.add(300, 48, [&](Paint &p) { p.all(0xc41c22), p.text("NO ENTRY", F_HELV, 38, 150, 24, 0xffffff, 280); });
  }
};

#include "metro_halls.inc"
static HallPlan planHall(int i) {
  const RoomGraph &G = roomGraph();
  const RoomHallRow &h = ROOM_HALL[i];
  HallPlan o;
  const float GATE_ = G.gate[i];
  const float U = h.hl - RoomGraph::HWALL, V = h.hw - RoomGraph::HWALL;
  std::vector<vec2> a, b;  // the ways through it: first those by the nearest gate, then those of people who keep to one side and so take the next
  size_t main_ = 0;
  const int n = (int)G.door[i].size();
  for (float side : {0.f, -.7f, -.35f, .35f, .7f}) {
    if (side != 0 && !roomLooks().hall[i]) break;
    for (int p = 0; p < n; p++)
      for (int q = 0; q < p; q++) {
        if (side != 0 && G.door[i][p].in == G.door[i][q].in) continue;
        std::vector<vec3> w;
        G.through(i, p, q, w, side);
        for (size_t k = 1; k < w.size(); k++) a.push_back(RoomGraph::local(h, {w[k - 1].x, w[k - 1].z})), b.push_back(RoomGraph::local(h, {w[k].x, w[k].z}));
      }
    if (side == 0) main_ = a.size();
  }
  struct Box {
    float u0, u1, v0, v1;
  };
  std::vector<Box> taken;
  auto free_ = [&](Box q, float room, bool all = false) {
    if (q.u0 < -U - .02f || q.u1 > U + .02f || q.v0 < -V - .02f || q.v1 > V + .02f) return false;
    for (auto &t : taken)
      if (q.u0 < t.u1 && q.u1 > t.u0 && q.v0 < t.v1 && q.v1 > t.v0) return false;
    for (size_t k = 0, n_ = all ? a.size() : main_; k < n_; k++) {
      const int m = std::max(1, (int)(len(b[k] - a[k]) / .25f));
      for (int j = 0; j <= m; j++)
        if (const vec2 p = a[k] + (b[k] - a[k]) * ((float)j / m); p.x > q.u0 - room && p.x < q.u1 + room && p.y > q.v0 - room && p.y < q.v1 + room) return false;
    }
    return true;
  };
  auto boxOf = [&](int wall, float at, float L, float D) {
    const float x = L * .5f;
    return wall == 0 ? Box{U - D, U, at - x, at + x} : wall == 1 ? Box{-U, -U + D, at - x, at + x} : wall == 2 ? Box{at - x, at + x, V - D, V} : Box{at - x, at + x, -V, -V + D};
  };
  for (auto &d : G.door[i])
    if (d.wall < 4) taken.push_back(boxOf(d.wall, d.at, d.hw * 2 + .5f, 1.5f));
    else {
      const vec4 w = G.well(i, d);
      taken.push_back({w.x - .75f, w.y + .75f, w.z - .75f, w.w + .75f});  // one walks round it
    }
  const RoomGraph::Gates g = G.gates(i);
  const uint32_t seed = (uint32_t)i * 2654435761u >> 7;
  const float cab = (g.n - 1) * .6f + .6f + .13f;  // how far out the gates reach
  const bool inner = G.inner(i);
  const RoomGraph::Aside &by = G.aside[i];
  if (by.s) taken.push_back({GATE_ - 1.6f, by.to + .1f, by.s > 0 ? V - by.W - .1f : -V, by.s > 0 ? V : -V + by.W + .1f});
  if (!inner) taken.push_back({GATE_ - .8f, GATE_ + (U - GATE_ < 3.8f ? 2.6f : .8f), g.mid - cab, g.mid + cab});  // where the wall is near nothing stands in the way of who comes through
  // The ticket office stands in the row of the gates, at one of its ends, and looks to the street.
  bool office = false;
  for (int k = 0; k < 2 && !office && !inner; k++) {
    const int w = ((seed >> 3) + k) & 1 ? 1 : -1;
    const float wide = std::min(3.2f, V - w * g.mid - cab - .05f);
    if (wide <= 1.6f || w * by.s > 0) continue;
    const Box q{GATE_ - .85f, GATE_ + 1.05f, w > 0 ? V - wide : -V, w > 0 ? V : -V + wide};
    if (q.u1 > U || !free_(q, .40f)) continue;
    o.thing.push_back({'o', -1, w, GATE_ + .1f, wide, 1.9f, false});
    taken.push_back(q), office = true;
  }
  auto place = [&](char what, int kind, float L, int zone, std::vector<int> walls) {  // zone: 1 before the gates, 0 beyond them, -1 anywhere
    const float D = HallPlan::depth(what);
    if (inner && (what == 'o' || what == 'T' || what == 'm')) return true;  // tickets are sold where one comes in
    for (int wall : walls) {
      const float E = (wall < 2 ? V : U) - L * .5f - .1f;
      for (int k = 0;; k++) {  // from the middle outwards
        const float at = (k & 1 ? 1.f : -1.f) * ((k + 1) / 2) * .3f;
        if (fabsf(at) > E) {
          if (k * .15f > E + .3f) break;
          continue;
        }
        const float mid = wall == 0 ? U : wall == 1 ? -U : at;
        const bool in = mid < GATE_;
        if (zone >= 0 && in != (zone > 0)) continue;
        Box q = boxOf(wall, at, L, D);
        if (wall > 1 && q.u0 < GATE_ + .2f && q.u1 > GATE_ - .2f) continue;
        if (!free_(q, D > .3f ? .42f : .0f)) continue;
        o.thing.push_back({what, wall, kind, at, L, D, in});
        if (D < .3f) q = boxOf(wall, at, L + .3f, .3f);
        taken.push_back(q);
        return true;
      }
    }
    return false;
  };
  const int s0 = seed & 1 ? 2 : 3, s1 = 5 - s0;
  if (!office) office = place('o', 0, 3.2f, 0, {0, s0, s1});
  if (const RoomFace *q = roomLooks().hall[i]) {
    auto stand = [&](char what, int kind, float u, float v, float half, float room, float yaw) {  // free on the floor
      const Box b{u - half, u + half, v - half, v + half};
      if (!free_(b, room, what != 'x')) return false;
      o.thing.push_back({what, -2, kind, u, v, yaw, u < GATE_}), taken.push_back(b);
      return true;
    };
    if (!office) place('o', 0, 3.2f, -1, {0, s0, s1, 1});
    furnish(*q, seed, U, V, s0, s1, place, stand);
    for (size_t k = 0, n_ = o.thing.size(); k < n_; k++) {  // who waits his turn at the office and the machines
      const HallPlan::Thing t = o.thing[k];
      if ((t.what != 'o' && t.what != 'T') || (!t.in && U - GATE_ < 3.8f)) continue;  // no queue where there is hardly room to walk by
      const vec2 n = t.wall < 0 ? vec2{1, 0} : RoomGraph::outOf(t.wall) * -1.f, r = RoomGraph::right(n) * -1.f;
      const vec2 at = t.wall == -1 ? vec2{t.at + .95f, t.kind * (V - t.len * .5f)} : t.wall < 2 ? vec2{-n.x * U, t.at} : vec2{t.at, -n.y * V};
      for (int l = 0; l < (t.what == 'T' ? 2 : 1); l++)
        for (int j = 1; j < 1 + (q->busy + 1) / 2; j++) {
          const vec2 p = at + r * (t.what == 'T' ? (l ? .80f : -.80f) : t.len * .14f) + n * ((t.wall < 0 ? .60f : t.deep + .62f) - .27f + j * .95f);
          if (!stand('x', 2, p.x, p.y, .22f, .35f, atan2f(-n.y, -n.x))) break;
        }
    }
    return o;
  }
  int m = 0;
  for (int k = 0; k < 3; k++) m += place('m', 0, .95f, 0, {s0, 0, s1});
  if (!m) place('m', 0, .95f, -1, {0, s0, s1, 1});
  place('n', 0, 1.6f, 0, {0, s1, s0}) || place('n', 0, 1.6f, -1, {1, s0, s1});
  place('w', seed >> 5 & 3, 5.2f, 1, {1, s1, s0});
  const int shops = 1 + (seed >> 9 & 1);
  for (int k = 0; k < shops; k++) place('s', ((seed >> 11) + k * 2) % 5, 3.4f, -1, k ? std::vector<int>{s1, s0, 0} : std::vector<int>{s0, s1, 0, 1});
  if (seed >> 13 & 1) place('k', 0, 1.5f, 1, {s1, s0, 1});
  place('b', seed >> 15 & 7, 2.6f, -1, {s1, s0, 1, 0});
  for (int k = 0; k < 6; k++) place('p', (seed >> 17) + k * 3 & 7, 2.5f, -1, k & 1 ? std::vector<int>{s0, s1, 0, 1} : std::vector<int>{s1, 1, s0, 0});
  return o;
}
static const HallPlan &hallPlan(int i) {  // each when it is first asked for: all at once would be felt in the picture
  static std::vector<HallPlan> all(RoomGraph::NH);
  static std::vector<std::once_flag> once(RoomGraph::NH);
  std::call_once(once[i], [i] {
    if (roomGraph().hall[i]) all[i] = planHall(i);
  });
  return all[i];
}

struct RoomBuild : RoomPieces {
  typedef RoomGraph::Cell Cell;
  typedef std::vector<vec2> Shape;
  vec2 org{0, 0};  // tiles are counted from here
  using RoomPieces::RoomPieces;

  // ---- shapes on the plan ----
  static Shape cut(const Shape &s, vec2 n, float d) {  // keeps what lies beyond d along n
    Shape o;
    for (size_t i = 0; i < s.size(); i++) {
      const vec2 a = s[(i + s.size() - 1) % s.size()], b = s[i];
      const float e = dot(n, a) - d, f = dot(n, b) - d;
      if ((e >= 0) != (f >= 0)) o.push_back(a + (b - a) * (e / (e - f)));
      if (f >= 0) o.push_back(b);
    }
    return o;
  }
  static float size(const Shape &s) {
    float a = 0;
    for (size_t i = 1; i + 1 < s.size(); i++) a += RoomGraph::turn(s[i] - s[0], s[i + 1] - s[0]);
    return a * .5f;
  }
  static Shape shape(const Cell &c) { return Shape(c.p, c.p + c.n); }
  static Shape grown(const Shape &s, float by) {  // a hair larger all round: no light falls through where two pieces meet that were rounded each in its own way
    Shape a, o;
    for (vec2 p : s)
      if (a.empty() || (len(p - a.back()) > 1e-3f && len(p - a[0]) > 1e-3f)) a.push_back(p);
    const size_t n = a.size();
    if (n < 3) return s;
    for (size_t i = 0; i < n; i++) {
      const vec2 e = norm(RoomGraph::right(a[i] - a[(i + n - 1) % n])), g = norm(RoomGraph::right(a[(i + 1) % n] - a[i]));  // both look inside
      o.push_back(a[i] - (e + g) * (by / std::max(.5f, 1 + dot(e, g))));
    }
    return o;
  }
  static void minus(std::vector<Shape> &v, const Shape &h) {  // takes a convex shape out of all of them
    if (h.size() < 3 || size(h) < 4e-6f) return;
    vec2 lo{1e9f, 1e9f}, hi{-1e9f, -1e9f};
    for (vec2 p : h) lo = {std::min(lo.x, p.x), std::min(lo.y, p.y)}, hi = {std::max(hi.x, p.x), std::max(hi.y, p.y)};
    std::vector<Shape> o;
    for (auto &s : v) {
      vec2 a{1e9f, 1e9f}, b{-1e9f, -1e9f};
      for (vec2 p : s) a = {std::min(a.x, p.x), std::min(a.y, p.y)}, b = {std::max(b.x, p.x), std::max(b.y, p.y)};
      if (a.x > hi.x || b.x < lo.x || a.y > hi.y || b.y < lo.y) {
        o.push_back(s);
        continue;
      }
      Shape rest = s;
      for (size_t i = 0; i < h.size() && rest.size() > 2; i++) {
        const vec2 e = h[(i + 1) % h.size()] - h[i];
        if (len(e) < 1e-4f) continue;
        const vec2 n = norm(RoomGraph::right(e));  // looks inside
        const Shape out = cut(rest, n * -1.f, -dot(n, h[i]));
        if (out.size() > 2 && size(out) > 4e-6f) o.push_back(out);  // what is dropped is a pinhole: no more than two millimetres square
        rest = cut(rest, n, dot(n, h[i]));
      }
    }
    v.swap(o);
  }
  struct Span {
    float a, b;
  };
  static void minus(std::vector<Span> &v, vec2 o, vec2 u, const Shape &h) {  // of a line o + u t: what lies inside the shape is taken out
    float t0 = -1e9f, t1 = 1e9f, i0 = -1e9f, i1 = 1e9f;  // where it is in the shape, and where well inside: a line along its edge does not count
    for (size_t i = 0; i < h.size(); i++) {
      const vec2 e = h[(i + 1) % h.size()] - h[i];
      if (len(e) < 1e-4f) continue;
      const vec2 n = norm(RoomGraph::right(e));
      const float p = dot(n, o - h[i]), q = dot(n, u);
      if (fabsf(q) < 1e-6f) {
        if (p < .002f) return;
      } else if (q > 0) t0 = std::max(t0, -p / q), i0 = std::max(i0, (.002f - p) / q);
      else t1 = std::min(t1, -p / q), i1 = std::min(i1, (.002f - p) / q);
    }
    if (i1 - i0 < 1e-3f) return;
    std::vector<Span> w;
    for (auto &s : v) {
      if (t0 >= s.b || t1 <= s.a) {
        w.push_back(s);
        continue;
      }
      if (t0 - s.a > .004f) w.push_back({s.a, t0});
      if (s.b - t1 > .004f) w.push_back({t1, s.b});
    }
    v.swap(w);
  }

  // ---- faces ----
  void flat(const Shape &s, const std::function<float(vec2)> &y, float up, Finish f) {
    if (s.size() < 3 || size(s) < 4e-6f) return;
    m.st = f;
    uint32_t v0 = 0;
    for (size_t i = 0; i < s.size(); i++) {
      const uint32_t v = m.vert({s[i].x, y(s[i]), s[i].y}, {0, up, 0}, s[i] - org);
      if (!i) v0 = v;
    }
    for (uint32_t i = 1; i + 1 < s.size(); i++) up > 0 ? m.tri(v0, v0 + i + 1, v0 + i) : m.tri(v0, v0 + i, v0 + i + 1);
  }
  void poly(const std::vector<vec3> &p, vec3 n, Finish f, const std::vector<vec2> &uv) {  // convex, seen from the side of n
    if (p.size() < 3) return;
    m.st = f;
    vec3 c{0, 0, 0};
    for (size_t i = 1; i + 1 < p.size(); i++) c += cross(p[i] - p[0], p[i + 1] - p[0]);
    if (len(c) < 1e-5f) return;
    const bool back = dot(c, n) < 0;
    uint32_t v0 = 0;
    for (size_t i = 0; i < p.size(); i++) {
      const uint32_t v = m.vert(p[i], n, uv[i]);
      if (!i) v0 = v;
    }
    for (uint32_t i = 1; i + 1 < p.size(); i++) back ? m.tri(v0, v0 + i + 1, v0 + i) : m.tri(v0, v0 + i, v0 + i + 1);
  }
  // An upright face over the line from a to b, looking to n; its lower and upper edge may slope.
  void wall(vec2 a, vec2 b, vec2 n, float a0, float b0, float a1, float b1, Finish f, float s0 = 0, float base = 0) {
    const float L = len(b - a);
    poly({{a.x, a0, a.y}, {b.x, b0, b.y}, {b.x, b1, b.y}, {a.x, a1, a.y}}, {n.x, 0, n.y}, f, {{s0, a0 - base}, {s0 + L, b0 - base}, {s0 + L, b1 - base}, {s0, a1 - base}});
  }
  void box(vec2 o, vec2 u, float a, float b, float v0, float v1, float y0, float y1, int surf, bool thin = false) {  // a solid along u from a to b
    const vec2 c = o + u * ((a + b) * .5f) + RoomGraph::right(u) * ((v0 + v1) * .5f);
    k.solid(SOL_BOX, {c.x, 0, c.y}, {(b - a) * .5f, 0, fabsf(v1 - v0) * .5f}, atan2f(u.y, u.x), y0, y1, y1, surf, thin);
  }

  // ---- signs ----
  struct Item {
    int line = -1, dir = 0;  // to trains of a line, 0 and 1 one direction, 2 both; or
    int mouth = -1;          // to an opening
    int stn = -1;
  };
  std::vector<Item> beyond(int spot, const std::function<bool(const RoomGraph::Step &)> &by) const {  // what one gets to from a spot by such steps
    const RoomGraph::Net &n = G.net[group];
    std::vector<Item> o;
    if (spot < 0) return o;
    for (size_t g = 0; g < n.goal.size(); g++) {
      const int k_ = n.next[g][spot];
      if (k_ < 0 || !by(n.out[spot][k_])) continue;
      const RoomGraph::Spot &t = n.spot[n.goal[g]];
      if (t.mouth >= 0) {
        if (G.overPlatform(group, spot, (int)g)) continue;
        Item q;
        q.mouth = t.mouth;
        o.push_back(q);
        continue;
      }
      const int l = RAIL_STN[t.stn].line, d = t.side > 0 ? 0 : t.side < 0 ? 1 : 2;
      bool have = false;
      for (auto &q : o)
        if (q.line == l && q.stn == t.stn) have = true, q.dir = q.dir == d ? d : 2;
      if (!have) {
        Item q;
        q.line = l, q.dir = d, q.stn = t.stn;
        o.push_back(q);
      }
    }
    std::stable_sort(o.begin(), o.end(), [](const Item &a, const Item &b) { return (a.line >= 0) != (b.line >= 0) ? a.line >= 0 : a.line >= 0 ? a.line < b.line : ROOM_MOUTH[a.mouth].no < ROOM_MOUTH[b.mouth].no; });
    return o;
  }
  void arrow(vec3 c, vec3 r, vec3 n, float s, int way, unsigned col) {  // way: 0 right, 1 left, 2 ahead (up), 3 back (down); r: to the right of who reads it
    const vec3 up{0, 1, 0}, x = way == 0 ? r : way == 1 ? r * -1.f : way == 2 ? up : up * -1.f, y = cross(n, x);
    auto q = [&](float a, float b) { return c + x * (a * s) + y * (b * s); };
    const std::vector<vec2> no(4);
    poly({q(1, 0), q(0, .8f), q(0, -.8f)}, n, S(col, M_PLAIN, .4f, .03f), no);
    poly({q(0, .28f), q(-1, .28f), q(-1, -.28f), q(0, -.28f)}, n, S(col, M_PLAIN, .4f, .03f), no);
  }
  struct Row {
    int arrow = -1;
    std::vector<Item> item;
    bool told = false;  // the great sign over the opening says already that this is the way out: only which exits there are
    bool brief = false;  // one line for all of it: numbers of lines, then EXIT and numbers of exits
  };
  struct Told {
    vec3 c;
    vec2 n;
    float w, h;
    std::vector<Row> row;
  };
  inline static std::vector<Told> *heard = nullptr;  // for the test that finds its way by the signs alone
  static void without(std::vector<Item> &v, int line) {  // nobody who comes from a line has to be told where it is
    v.erase(std::remove_if(v.begin(), v.end(), [&](const Item &q) { return q.line >= 0 && q.line == line; }), v.end());
  }
  // A board that says where ways lead. c: its middle, n: the way it faces; hung: with a back and two rods to the ceiling. Rows as high as `tall`.
  // door: it hangs before an opening, and whoever comes through sees its back.
  // vault: c lies on the floor of a way so wide from its middle to the walls; there it hangs as low as heads allow and is as big as fits under the vault.
  // twin: another one hangs back to back with it, so nothing stands on its own back.
  float board(vec3 c, vec2 n_, std::vector<Row> rows, float most, bool hung, float tall = .26f, float vault = 0, bool door = false, bool twin = false) {
    struct Line {
      int arrow;
      std::vector<std::pair<vec4, float>> pic;  // and how wide it is for its height
      bool blue;
      float w;
    };
    std::vector<Line> v;
    auto parts = [&](const Item &q) {  // does another arrow show the way to other trains of that line? Then its number alone says nothing
      int n = 0;
      for (auto &r : rows)
        for (auto &o : r.item) n += o.line == q.line;
      return n > 1 && q.dir < 2;
    };
    for (auto &r : rows) {
      std::vector<Item> l, x;
      for (auto q : r.item) {
        if (q.line >= 0 && q.dir == 2 && q.stn >= 0) q.dir = gMetro.line[q.line].only(q.stn);  // at the two stations of the loop of line 10 trains go one way only
        if (q.line < 0 && !x.empty() && ROOM_MOUTH[q.mouth].no == ROOM_MOUTH[x.back().mouth].no && !strcmp(ROOM_MOUTH[q.mouth].name, ROOM_MOUTH[x.back().mouth].name)) continue;  // two openings of one exit
        (q.line >= 0 ? l : x).push_back(q);
      }
      if (l.size() > 2 || (r.brief && !r.item.empty())) {  // many lines: only their numbers
        Line a{r.arrow, {}, l.empty(), 0};
        for (auto &q : l)
          if (parts(q)) a.pic.push_back({MetroSigns::bound(q.stn, q.dir), 4.8f});
          else a.pic.push_back({MetroSigns::disc[q.line], .92f});
        if (r.brief && !x.empty()) {
          if (!r.told) a.pic.push_back({RoomSigns::out, 3.1f});
          for (int last = 0, n = 0; auto &q : x)
            if (const int no = ROOM_MOUTH[q.mouth].no; no > 0 && no != last && n++ < 10) last = no, a.pic.push_back({RoomSigns::number[std::min(29, no - 1)], .82f});
          x.clear();
        }
        if (!a.pic.empty()) v.push_back(a);
      } else
        for (auto &q : l) {
          Line a{r.arrow, {}, false, 0};
          if (q.dir < 2) a.pic.push_back({MetroSigns::bound(q.stn, q.dir), 4.8f});
          else a.pic.push_back({MetroSigns::onward[q.line * 3 + (r.arrow == 0 ? 0 : r.arrow == 1 ? 1 : 2)], 5.8f}), a.arrow = -2;
          v.push_back(a);
        }
      if (x.empty()) continue;
      int named = 0;
      for (auto &q : x) named += ROOM_MOUTH[q.mouth].no > 0 && RoomSigns::exit[q.mouth].z > 0;
      if (x.size() <= 2 && named == (int)x.size())
        for (auto &q : x) {
          v.push_back({r.arrow, {{RoomSigns::number[std::min(29, ROOM_MOUTH[q.mouth].no - 1)], .82f}, {RoomSigns::exit[q.mouth], 6.6f}}, true, 0});
          if (!r.told) v.back().pic.insert(v.back().pic.begin(), {RoomSigns::out, 3.1f});
        }
      else {
        Line a{r.arrow, {}, true, 0};
        if (!r.told) a.pic.push_back({RoomSigns::out, 3.4f});
        int last = 0;  // two openings may share a number
        for (auto &q : x)
          if (const int no = ROOM_MOUTH[q.mouth].no; no > 0 && no != last && a.pic.size() < 9) last = no, a.pic.push_back({RoomSigns::number[std::min(29, no - 1)], .82f});
        if (!a.pic.empty()) v.push_back(a);
      }
    }
    if (v.empty()) return 0;
    const vec3 n{n_.x, 0, n_.y}, r = cross({0, 1, 0}, n);
    float W = 0;
    for (auto &a : v) {
      a.w = a.arrow >= 0 ? .95f : .1f;
      for (auto &p : a.pic) a.w += p.second + .12f;
      W = std::max(W, a.w * tall);
    }
    if (W > most) tall *= most / W, W = most;
    while (vault > 0 && tall > .1f && 2.15f + tall * 1.12f * v.size() > RoomGraph::vault(vault - W * .5f - .07f) - .08f) tall *= .95f, W *= .95f;
    const float H = tall * 1.12f * v.size();
    if (vault > 0) c.y += 2.15f + H * .5f;
    if (heard) heard->push_back({c, n_, W, H, rows});
    Dig d(k, c, atan2f(n.x, -n.z));  // its z is the way it faces
    d.m.X = mAt(c, atan2f(n.z, n.x));
    d.block({-.03f, -H * .5f - .03f, -W * .5f - .04f}, {hung ? .03f : .012f, H * .5f + .03f, W * .5f + .04f}, S(0x2c2f33, M_METAL, .4f, 0, .4f));
    if (hung)
      for (float s : {-1.f, 1.f}) d.block({-.012f, H * .5f, s * W * .4f - .012f}, {.012f, H * .5f + .6f, s * W * .4f + .012f}, S(0x2c2f33, M_METAL, .4f, 0, .4f), 12);
    if ((hung && !twin) || (door && !led())) {  // its back tells those who come the other way where they are; where led() is true another board hangs right before it
      const float h = std::min(H, W * .15f) * .5f, w = h * 2 * 400 / 60;
      const vec3 b = c - n * .034f, L = r * (W * .5f), U{0, H * .5f, 0};
      m.st = S(0xffffff, M_SIGN, .45f, .04f);
      m.quadUV(b + L - U, b - L - U, b - L + U, b + L + U, RoomSigns::plain());
      const vec3 A = b - n * .004f + r * (w * .5f) - vec3{0, h, 0};
      m.quadUV(A, A - r * w, A - r * w + vec3{0, h * 2, 0}, A + vec3{0, h * 2, 0}, RoomSigns::name[group]);
    }
    const vec3 o = c + n * (hung ? .034f : .016f);
    for (size_t i = 0; i < v.size(); i++) {
      const Line &a = v[i];
      const float y = H * .5f - tall * 1.12f * (i + .5f), h = tall * .5f;
      float x = -a.w * tall * .5f;
      const float w0 = a.blue || v.size() > 1 ? W * .5f : a.w * tall * .5f;
      auto P = [&](float p, float q, float up_) { return o + r * p + vec3{0, y + q, 0} + n * up_; };
      if (a.blue) {
        m.st = S(0xffffff, M_SIGN, .45f, .04f);
        m.quadUV(P(-w0, -h, 0), P(w0, -h, 0), P(w0, h, 0), P(-w0, h, 0), RoomSigns::plain());
      } else
        poly({P(-w0, -h, 0), P(w0, -h, 0), P(w0, h, 0), P(-w0, h, 0)}, n, S(0xf6f6f2, M_PLAIN, .45f, .03f), {{0, 0}, {1, 0}, {1, 1}, {0, 1}});
      if (a.arrow >= 0) {
        const float ax = a.arrow == 0 ? -x - tall * .45f : x + tall * .45f;
        arrow(P(ax, 0, .003f), r, n, tall * .32f, a.arrow, a.blue ? 0xffffff : RoomSigns::BLUE);
        if (a.arrow != 0) x += tall * .9f;
      } else
        x += tall * .05f;
      for (auto &p : a.pic) {
        const float w = p.second * tall, q = &p == &a.pic[0] || p.second < 1.1f ? .5f : .42f;
        m.st = S(0xffffff, M_SIGN, .45f, .04f);
        const vec3 A = P(x, -tall * q, .004f), B = P(x + w, -tall * q, .004f);
        m.quadUV(A, B, B + vec3{0, tall * q * 2, 0}, A + vec3{0, tall * q * 2, 0}, p.first);
        x += w + tall * .12f;
      }
    }
    return H;
  }
  // Names where so many ways meet that every fork in a hall, and long passages in their middle, tell where to go on.
  bool led() const {
    int halls = 0, line = -1;
    for (int i = ROOM_GROUP[group].hall0; i < ROOM_GROUP[group].hall1; i++) halls += G.hall[i];
    for (int i = 0; i < RoomGraph::NS; i++)
      if (metroRooms().group[i] == group && RoomGraph::runs(i)) {
        if (line >= 0 && line != RAIL_STN[i].line) return true;
        line = RAIL_STN[i].line;
      }
    return halls > 1;
  }
  static void order(std::vector<Row> &o) {  // too much for a board with a row for each: then one for each arrow
    size_t n = 0;
    for (auto &r : o) {
      const size_t l = std::count_if(r.item.begin(), r.item.end(), [](const Item &q) { return q.line >= 0; }), x = r.item.size() - l;
      n += (l > 2 ? 1 : l) + (x > 2 ? 1 : x);
      std::stable_sort(r.item.begin(), r.item.end(), [](const Item &a, const Item &b) { return (a.line >= 0) != (b.line >= 0) ? a.line >= 0 : a.line >= 0 ? a.line < b.line : ROOM_MOUTH[a.mouth].no < ROOM_MOUTH[b.mouth].no; });
    }
    if (n > 2)
      for (auto &r : o) r.brief = true;
  }
  // The rows of a board over the gates of a hall, for whom walks the way u through them: only what one gets to by going through, and where to turn behind them.
  std::vector<Row> past(int hall, vec2 at, vec2 u, bool trains) const {  // trains: to the trains, else away from them
    const RoomGraph::Net &n = G.net[group];
    const auto &door = G.door[hall];
    Row to[3];
    std::vector<int> here;  // lines whose platforms lie on this side: they are behind whoever reads it
    struct Goal {
      Item q;
      int a;
    };
    std::vector<Goal> all;
    for (size_t g = 0; g < n.goal.size(); g++) {
      const RoomGraph::Spot &t = n.spot[n.goal[g]];
      Item q;
      if (t.mouth >= 0) q.mouth = t.mouth;
      else q.line = RAIL_STN[t.stn].line, q.dir = t.side > 0 ? 0 : t.side < 0 ? 1 : 2, q.stn = t.stn;
      int a = -1;
      float best = 1e9f;
      for (int j = 0; j < (int)n.spot.size(); j++) {
        const RoomGraph::Spot &z = n.spot[j];
        if (z.hall != hall || z.door < 0 || door[z.door].in == trains) continue;
        const int k_ = n.next[g][j];
        if (k_ < 0 || (q.mouth >= 0 && G.overPlatform(group, j, (int)g))) continue;
        const auto &e = n.out[j][k_];
        if (e.hall != hall) {
          if (q.line >= 0) here.push_back(q.line);
          continue;
        }
        if (n.spot[e.to].door >= 0 && door[n.spot[e.to].door].in == trains && n.far[g][j] < best) {
          vec3 to_ = n.spot[e.to].p;
          if (G.past(hall, door[n.spot[e.to].door])) {
            const vec2 l = G.pastEnd(hall), w = RoomGraph::world(ROOM_HALL[hall], l.x, l.y);
            to_ = {w.x, to_.y, w.y};
          }
          best = n.far[g][j], a = turn(at, u, to_);
        }
      }
      if (a < 0 || (q.line >= 0 && q.dir < 2 && gMetro.line[q.line].ends(q.stn, q.dir))) continue;
      all.push_back({q, a});
    }
    for (auto &v : all) {
      if (v.q.line < 0 && trains) continue;
      if (v.q.line >= 0 && !trains && std::find(here.begin(), here.end(), v.q.line) != here.end()) continue;
      bool have = false;
      for (auto &e : to[v.a].item)
        if (v.q.line >= 0 && e.line == v.q.line) have = true, e.dir = e.dir == v.q.dir ? v.q.dir : 2;
      if (!have) to[v.a].item.push_back(v.q);
    }
    std::vector<Row> o;
    for (int a : {2, 1, 0})
      if (to[a].arrow = a; !to[a].item.empty()) o.push_back(to[a]);
    for (auto &r : o)
      for (auto &q : r.item) q = bound(q);
    order(o);
    return o;
  }
  static Item bound(Item q) {  // where the trains of a line end only its other end is worth a name on a board
    for (int e : {0, 1})
      if (q.line >= 0 && q.dir == 2 && gMetro.line[q.line].ends(q.stn, e) && !gMetro.line[q.line].ends(q.stn, 1 - e)) q.dir = 1 - e;
    return q;
  }
  // Where to turn for whom comes to a place in a hall, walking the way u: 0 right, 1 left, 2 straight on.
  // Where somebody is who crosses a hall from one door to another, so many metres on.
  vec3 pathAt(int hall, int a, int b, float L) const {
    std::vector<vec3> w;
    G.through(hall, a, b, w);
    if (w.empty()) return G.net[group].spot.empty() ? vec3{} : vec3{ROOM_HALL[hall].x, ROOM_HALL[hall].y, ROOM_HALL[hall].z};
    for (size_t i = 1; i < w.size(); i++) {
      const float l = len(w[i] - w[i - 1]);
      if (l >= L) return lerp(w[i - 1], w[i], L / l);
      L -= l;
    }
    return w.back();
  }
  static float bearing(vec2 at, vec2 u, vec3 to) {  // how far to the right of u
    const vec2 d{to.x - at.x, to.z - at.y};
    return atan2f(dot(d, RoomGraph::right(u)), dot(d, u));
  }
  // The arrows to two ways that leave from one place, never the same one for both.
  static vec2 apart(vec2 at, vec2 u, vec3 a, vec3 b) {
    int x = turn(at, u, a), y = turn(at, u, b);
    if (x == y) {
      const float p = bearing(at, u, a), q = bearing(at, u, b);
      if (x == 2) fabsf(p) > fabsf(q) ? x = p > q ? 0 : 1 : y = q > p ? 0 : 1;
      else fabsf(p) < fabsf(q) ? x = 2 : y = 2;
    }
    return {(float)x, (float)y};
  }
  static int turn(vec2 at, vec2 u, vec3 to) {
    const vec2 d{to.x - at.x, to.z - at.y};
    const float a = dot(d, u), b = dot(d, RoomGraph::right(u));
    return a > fabsf(b) * .9f ? 2 : b > 0 ? 0 : 1;
  }
  // The rows of a board at a door of a hall for whom comes in there. own: the line whose platform he comes from, -1 for none; street: he comes from there and wants no exit.
  std::vector<Row> leads(int hall, int spot, vec2 at, vec2 u, int own, bool street) const {
    const RoomGraph::Net &n = G.net[group];
    Row to[3], out[3];
    std::vector<Row> o;
    for (size_t g = 0; spot >= 0 && g < n.goal.size(); g++) {
      const int k_ = n.next[g][spot];
      if (k_ < 0 || n.out[spot][k_].hall != hall) continue;
      const RoomGraph::Spot &t = n.spot[n.goal[g]];
      const RoomGraph::Spot &z = n.spot[n.out[spot][k_].to];
      vec3 aim = z.p;
      if (z.door >= 0 && n.spot[spot].door >= 0) aim = pathAt(hall, n.spot[spot].door, z.door, 4);
      const int a = turn(at, u, aim);
      Item q;
      if (t.mouth >= 0) {
        if (!G.overPlatform(group, spot, (int)g)) q.mouth = t.mouth, out[a].item.push_back(q);
        continue;
      }
      q.line = RAIL_STN[t.stn].line, q.dir = t.side > 0 ? 0 : t.side < 0 ? 1 : 2, q.stn = t.stn;
      if (q.line == own || (q.dir < 2 && gMetro.line[q.line].ends(q.stn, q.dir))) continue;  // nobody gets in where trains end
      bool have = false;
      for (auto &e : to[a].item)
        if (e.line == q.line) have = true, e.dir = e.dir == q.dir ? q.dir : 2;
      if (!have) to[a].item.push_back(q);
    }
    for (int a : {2, 1, 0}) {
      to[a].arrow = a;
      if (!street) to[a].item.insert(to[a].item.end(), out[a].item.begin(), out[a].item.end());
      if (!to[a].item.empty()) o.push_back(to[a]);
    }
    order(o);
    return o;
  }
  int spotOn(int way, float s) const {  // the spot of the net on a way nearest to s
    const auto &v = G.net[group].spot;
    int b = -1;
    for (int i = 0; i < (int)v.size(); i++)
      if (v[i].way == way && v[i].stn < 0 && (b < 0 || fabsf(v[i].s - s) < fabsf(v[b].s - s))) b = i;
    return b;
  }

  // ---- small things ----
  void lamp(vec3 p, float r, float k_ = .8f) { k.lights.push_back({p, NEON * k_, r, {0, 0, 0}, 0}); }
  void framed(vec2 c, vec2 n, float y, float w, float h, vec4 uv, float em) {  // a picture on a wall
    Dig d = frame(c, y, atan2f(n.y, n.x));
    d.block({-.02f, -h * .5f - .05f, -w * .5f - .05f}, {.035f, h * .5f + .05f, w * .5f + .05f}, S(0x2c2f33, M_METAL, .4f, 0, .4f), 1);
    d.sign({.042f, 0, 0}, w, h, {1, 0, 0}, uv, em);
  }
  void cabinets(Dig &d, float u, float pitch, float from, int n, float ends, bool plain = true) {  // a row of gates across u: between its cabinets one walks; the flaps are folded away. ends: the row is fenced up to here; plain: else gateArt draws them
    const Finish steel = S(0xc2c6c8, M_PLAIN, .32f), dark = S(0x2a2c30, M_PLAIN, .3f);
    for (int i = 0; i <= n; i++) {
      const float v = from + (i - .5f) * pitch;
      if (!plain) {
        d.hard({u - .75f, 0, v - .13f}, {u + .75f, 1.02f, v + .13f}, SF_METAL, true);
        continue;
      }
      d.both({u - .75f, 0, v - .13f}, {u + .75f, 1.02f, v + .13f}, steel, SF_METAL, true);
      d.block({u - .74f, 1.02f, v - .11f}, {u + .74f, 1.05f, v + .11f}, dark);
      d.block({u - .55f, 1.05f, v - .07f}, {u - .25f, 1.13f, v + .07f}, dark, 4);  // where the ticket goes in, from either side
      d.block({u + .25f, 1.05f, v - .07f}, {u + .55f, 1.13f, v + .07f}, dark, 4);
      d.m.st = S(0x40ff80, M_GLOW, .4f, .05f);
      d.m.box({u + .757f, .82f, v}, {.004f, .035f, .035f});
      d.m.box({u - .757f, .82f, v}, {.004f, .035f, .035f});
    }
    if (ends <= 0) return;
    for (float w : {-1.f, 1.f}) {  // glass in steel frames
      const float a = fabsf(from - pitch * .5f) + .13f;
      if (ends - a < .1f) continue;
      const int c = std::max(1, (int)((ends - a) / 1.3f));
      for (int i = 0; i <= c; i++) {
        const float v = w * lerp(a, ends, (float)i / c);
        d.block({u - .025f, 0, v - .025f}, {u + .025f, 1.32f, v + .025f}, steel);
      }
      d.block({u - .03f, 1.28f, w * a}, {u + .03f, 1.34f, w * ends}, steel);
      d.block({u - .02f, .06f, w * a}, {u + .02f, .12f, w * ends}, steel);
      d.g.st = S(0xb8ccca, M_PANE, .1f, 0, .05f);
      d.g.bbox({u - .008f, .12f, std::min(w * a, w * ends)}, {u + .008f, 1.28f, std::max(w * a, w * ends)}, 4 | 8);
      d.hard({u - .05f, 0, w * a}, {u + .05f, 1.34f, w * ends}, SF_METAL, true);
    }
  }

  // ---- a way ----
  struct Face {  // a piece of its walls: from a along u, seen from the side of n
    vec2 a, u, n;
    float L;
    const Cell *c;
  };
  std::vector<Face> face;
  bool wallAt(vec2 p, vec2 n, float half) const {  // is there a wall here, so far to both sides?
    for (auto &f : face)
      if (const float s = dot(p - f.a, f.u); dot(n, f.n) > .9f && fabsf(dot(p - f.a, f.n)) < .3f && s > half && s < f.L - half) return true;
    return false;
  }
  vec2 across(int i, const RoomGraph::Join &j, vec2 *off = nullptr) const {  // the wall over against the end of another way
    const vec3 p = G.onWay(i, j.s);
    const Cell &c = G.cell[j.way][j.end ? G.run[j.way].size() - 2 : 0];
    const vec2 o = c.u * (j.end ? -1.f : 1.f);  // the way it leaves
    if (off) *off = o;
    vec2 u;
    G.onWay(i, j.s, &u);
    const vec2 n = RoomGraph::right(u) * sgn(dot(o, RoomGraph::right(u)));
    return vec2{p.x, p.z} - o * ((RoomGraph::inside(ROOM_WAY[i].hw) - .02f) / std::max(.5f, dot(o, n)));
  }
  static constexpr int ARC = 5;  // strips from the wall to the top of the vault
  static float strip(int j) { return RoomGraph::ROUND * (1 - cosf(j * PI * .5f / ARC)); }  // so far from the wall they begin
  static float shell(float d) {  // the vault as it is built, flat from strip to strip. What closes it off has to follow this, or slits open between the two
    for (int j = 0; j < ARC; j++)
      if (const float a = strip(j), b = strip(j + 1); d < b) return lerp(RoomGraph::vault(a), RoomGraph::vault(b), sat((d - a) / (b - a)));
    return RoomGraph::CROWN;
  }
  static std::vector<float> across(float w, float from, float to) {  // the corners of a vault with walls w from its middle, between two places
    std::vector<float> v{from, to};
    for (int j = 0; j <= ARC; j++)
      for (float s : {-1.f, 1.f})
        if (const float x = s * (w - strip(j)); x > from + 1e-3f && x < to - 1e-3f) v.push_back(x);
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end(), [](float a, float b) { return b - a < 1e-3f; }), v.end());
    return v;
  }
  static constexpr float LAP = .004f;  // so far a wall goes on behind the floor and the vault: far from the middle of the town a float is no finer than a quarter of a millimetre
  void way(int i) {
    const RoomWayRow &q = ROOM_WAY[i];
    const auto &own = G.cell[i];
    const int segs = (int)G.run[i].size() - 1;
    const RoomNode end[2] = {RoomNode::of(q.a), RoomNode::of(q.b)};
    org = G.pt(i, 0), wayNow = i;
    std::vector<const Cell *> host, all;  // pieces of ways this one ends at; and of those that end at it as well
    for (int e : {0, 1})
      if (end[e].kind == RoomNode::WAY && G.live(e ? q.b : q.a))
        for (auto &c : G.cell[end[e].i]) host.push_back(&c);
    for (auto &c : own) all.push_back(&c);
    for (auto *c : host) all.push_back(c);
    for (auto &j : G.join[i])
      for (auto &c : G.cell[j.way]) all.push_back(&c);
    auto level = [&](const Cell &a, const Cell &b) {  // of another way only what lies at the very same height opens a wall: one that passes a metre lower is another room
      const bool mine = &b >= own.data() && &b < own.data() + own.size();
      const float most = mine ? 1.2f : .35f;
      if (std::min(fabsf(a.y0 - b.y0), std::min(fabsf(a.y1 - b.y1), fabsf(a.y0 - b.y1))) >= most) return false;
      if (a.y0 == a.y1 && b.y0 == b.y1) return true;
      Shape both = shape(a);  // stairs may end at that height and still pass far below or above it here
      for (int j = 0; j < b.n && both.size() > 2; j++)
        if (const vec2 e = b.p[(j + 1) % b.n] - b.p[j]; len(e) > 1e-4f) both = cut(both, norm(RoomGraph::right(e)), dot(norm(RoomGraph::right(e)), b.p[j]));
      if (both.size() < 3) return true;
      float near_ = 1e9f;
      for (vec2 p : both) near_ = std::min(near_, fabsf(a.floor(p) - b.floor(p)));
      return near_ < most;
    };
    const float w = own[0].w;
    // A single step in a bend: the floors before and behind it cover each other on its inner side. One treads on the higher of them, so that one is seen there, and its edge has a face.
    // Only at the stations of 8, 9 and 10 that have no row in the table of looks yet: the others stay as they were.
    bool mend = false;
    for (int s = 0; s < RoomGraph::NS && !look.row; s++)
      if (metroRooms().group[s] == q.group)
        for (const char *l : {"8", "9", "10"}) mend |= !strcmp(RAIL_LINE[RAIL_STN[s].line].name, l);
    auto plain = [](const Cell &c) { return c.kind == RoomGraph::LEVEL || c.kind == RoomGraph::CORNER; };
    auto over = [&](const Cell &a, const Cell &b) { return mend && plain(a) && plain(b) && a.y0 > b.y0 + .02f && a.y0 < b.y0 + .36f; };
    // floor
    for (size_t c = 0; c < own.size(); c++) {
      const Cell &a = own[c];
      if (a.kind == RoomGraph::STEPS) steps(a);
      if (a.kind == RoomGraph::RIDES) rides(a);
      if (a.kind == RoomGraph::STEPS || a.kind == RoomGraph::RIDES)  // stairs that begin right at a hall: the floor through its wall
        for (int e : {0, 1})
          if (end[e].kind == RoomNode::HALL && !(G.stub[i] >> e & 1) && a.seg == (e ? segs - 1 : 0)) {
            const vec2 n = a.u * (e ? 1.f : -1.f);
            flat(cut(shape(a), n, dot(n, G.last(i, e))), [&](vec2) { return e ? a.y1 : a.y0; }, 1, look.floor);
          }
      if (a.kind != RoomGraph::LEVEL && a.kind != RoomGraph::CORNER) continue;
      std::vector<Shape> v{shape(a)};
      std::vector<const Cell *> below;
      for (size_t b = 0; b < own.size(); b++) {
        if (over(a, own[b])) below.push_back(&own[b]);
        else if (plain(own[b]) && (b < c || over(own[b], a))) minus(v, shape(own[b]));
      }
      if (!below.empty()) edge(a, below, v);
      for (auto *b : host)
        if (level(a, *b)) minus(v, shape(*b));
      const bool there = a.gap >= 0 && fabsf(a.gy - a.y0) < .02f && a.g1 - a.g0 > a.L - .05f;  // it lies on the floor of a platform or of a hall
      for (auto &s : v)
        if (!there) flat(grown(s, .002f), [&](vec2) { return a.y0; }, 1, look.floor);
      if (a.kind == RoomGraph::LEVEL) {
        float lo = 1e9f, hi = -1e9f;
        for (int j = 0; j < a.n; j++) lo = std::min(lo, dot(a.p[j] - a.o, a.u)), hi = std::max(hi, dot(a.p[j] - a.o, a.u));
        if (a.mitre) k.solidPoly(Poly(a.p, a.p + a.n), a.y0 - .35f, a.y0, SF_CONCRETE);  // cut off before steps
        else box(a.o, a.u, lo, hi, -w - .1f, w + .1f, a.y0 - .35f, a.y0, SF_CONCRETE);
        roof(a, lo, hi);
      }
    }
    for (int j = 1; j < segs; j++) {  // the outer side of a bend
      Shape s{G.pt(i, j)};
      for (auto &c : own)
        if (c.kind == RoomGraph::CORNER && c.seg == j) {
          const vec2 a = c.p[1], b = c.p[2];
          s.push_back(a), s.push_back(b);
        }
      if (s.size() < 7) continue;
      const bool turned = RoomGraph::turn(own[j - 1].u, own[j].u) > 0;  // else the outer side is on the right, and its corners were laid the other way round
      Poly p{s[0]};
      if (turned) p.insert(p.end(), {s[1], s[2], s[4], s[6]});
      else p.insert(p.end(), {s[2], s[1], s[3], s[5]});
      Poly r;
      for (vec2 a : p) {
        bool have = false;
        for (vec2 b : r) have |= len(a - b) < .004f;
        if (!have) r.push_back(a);
      }
      if (r.size() < 3) continue;
      std::sort(r.begin() + 1, r.end(), [&](vec2 a, vec2 b) { return RoomGraph::turn(a - r[0], b - r[0]) > 0; });
      const float y = G.path[i][j].y;
      k.solidPoly(r, y - .35f, y, SF_CONCRETE);
      bool open_ = false;
      for (auto &c : own) open_ |= c.kind == RoomGraph::CORNER && c.seg == j && c.gap >= 0;
      if (!open_) k.solidPoly(r, y + RoomGraph::CROWN, y + 2.95f, SF_BRICK);
    }
    for (auto &a : own) vault(a, all, level);
    // walls, and on them what hangs there
    face.clear();
    for (auto &a : own)
      for (int s : {1, 2}) {
        if (!(a.side & s)) continue;
        const vec2 out = a.v * (s == 1 ? 1.f : -1.f), o = a.o + out * a.w;
        float lo = 1e9f, hi = -1e9f;
        for (int j = 0; j < a.n; j++)
          if (fabsf(dot(a.p[j] - o, out)) < .003f) lo = std::min(lo, dot(a.p[j] - o, a.u)), hi = std::max(hi, dot(a.p[j] - o, a.u));
        std::vector<Span> v;
        if (hi - lo > .004f) v.push_back({lo, hi});
        for (auto *b : all)
          if (b != &a && level(a, *b)) minus(v, o, a.u, shape(*b));
        v.erase(std::remove_if(v.begin(), v.end(), [&](const Span &t) { return t.b - t.a < .05f && t.a > lo + .004f && t.b < hi - .004f; }), v.end());  // a splinter between two openings
        for (auto &t : v) {
          side(a, o, out, t);
          face.push_back({o + a.u * t.a, a.u, out * -1.f, t.b - t.a, &a});
        }
      }
    int n = i;
    float light = 1e9f;
    for (int j = 0; j < segs; j++) {
      const Cell &c = own[j];
      lamps(c, light);
    }
    for (auto &f : face) {  // posters where a wall is long enough
      if ((f.c->kind != RoomGraph::LEVEL && (f.c->kind != RoomGraph::RIDES || f.c->y0 != f.c->y1)) || f.L < 3.4f) continue;
      const int c = (int)(f.L / 6.2f + .4f);
      for (int j = 0; j < c; j++, n++) {
        const vec2 p = f.a + f.u * (f.L * (j + .5f) / c);
        const float y = f.c->y0 + 1.02f;
        bool sign_ = false;
        for (auto &j : G.join[i]) sign_ |= len(p - across(i, j)) < 2.7f;
        if (sign_) continue;
        if (n % 3 == 1)
          for (int z = -1; z < 2; z++) framed(p + f.u * (z * .94f), f.n, y, .80f, 1.20f, Posters::uprightAt(i, n + z + 1), .10f);
        else framed(p, f.n, y, 1.60f, 1.20f, Posters::wideAt(i + 1000, n), .12f);
      }
    }
    if (const int g = G.gatesIn(i); g >= 0) {
      const Cell &c = own[g];
      Dig d = frame(c.o, c.y0, atan2f(c.u.y, c.u.x));
      cabinets(d, c.L * .5f, 1.15f, -1.15f, 3, 0);
    }
    for (int e : {0, 1}) close(i, e, end[e]);
    for (int e : {0, 1})  // a sill of stone in the doors of halls and platforms, where two floors meet
      if (end[e].kind == RoomNode::HALL || end[e].kind == RoomNode::PLATFORM) {
        vec2 m;
        float at_;
        if (!G.plane(i, e, &m, &at_)) continue;
        const Cell &c = own[e ? segs - 1 : 0];
        const vec2 p = G.last(i, e), t = RoomGraph::right(m);
        const float s = (at_ - dot(m, p)) / dot(m, c.u), L = c.w / std::max(.5f, fabsf(dot(t, c.v))), y = G.path[i][e ? segs : 0].y + .003f;
        const vec2 o = p + c.u * s;
        flat({o - t * L + m * .08f, o + t * L + m * .08f, o + t * L - m * .08f, o - t * L - m * .08f}, [&](vec2) { return y; }, 1, look.step);
      }
    for (auto &g : G.gap[i]) {  // where its vault begins
      const bool near = g.s0 < .01f;
      const float s = near ? g.s1 : g.s0;
      if (s < .05f || s > G.run[i].back() - .05f) continue;
      vec2 u;
      const vec3 p = G.onWay(i, near ? s + .002f : s - .002f, &u);
      if (g.kind == RoomGraph::Gap::SHAFT) continue;
      if (g.kind == RoomGraph::Gap::FREE) ring({p.x, p.z}, p.y, u * (near ? -1.f : 1.f), w, q.hw, 3.0f);
      else if (g.y - p.y > RoomGraph::SPRING) ring({p.x, p.z}, p.y, u * (near ? -1.f : 1.f), w, w, g.y - p.y);
    }
    if (G.airy[i]) outside(i);
    if (int mate; const RoomGraph::Shaft *q = RoomGraph::shaftOf(i, &mate)) {
      if (mate > i) drum(*q, i, mate);
    }
    wayBoards(i);
  }
  void side(const Cell &a, vec2 o, vec2 out, Span t, bool cut_ = false) {  // a piece of wall
    if (a.gap >= 0 && !cut_) {
      if (t.a < a.g0 - .004f) side(a, o, out, {t.a, std::min(t.b, a.g0)}, true);
      if (t.b > a.g1 + .004f) side(a, o, out, {std::max(t.a, a.g1), t.b}, true);
      const Span in{std::max(t.a, a.g0), std::min(t.b, a.g1)};
      if (in.b - in.a > .004f) low(a, o, out, in);
      return;
    }
    const vec2 p = o + a.u * (t.a - .0015f), q = o + a.u * (t.b + .0015f), n = out * -1.f;  // a little over its ends, so that no light falls through where two walls meet
    const bool sloped = a.kind == RoomGraph::STEPS || a.kind == RoomGraph::RIDES;
    const float ya = a.line(p), yb = a.line(q), low = sloped ? .4f : LAP, s0 = dot(p - org, a.u);
    wall(p, q, n, ya - low, yb - low, ya + RoomGraph::SPRING + LAP, yb + RoomGraph::SPRING + LAP, look.tile, s0, ya);
    const vec2 e = n * .008f;
    wall(p + e, q + e, n, ya - low, yb - low, ya + .15f, yb + .15f, look.skirt, s0, ya);
    if (!look.row) {
      wall(p + e, q + e, n, ya + 1.70f, yb + 1.70f, ya + 1.79f, yb + 1.79f, look.frieze, s0, ya);
      wall(p + e, q + e, n, ya + 1.815f, yb + 1.815f, ya + 1.845f, yb + 1.845f, look.line, s0, ya);
    } else
      bandOn(p + e, q + e, n, ya + 1.70f, yb + 1.70f, sloped);
    // the solid wall stands behind it; on stairs in short pieces, since other rooms may lie above and below
    const int c = sloped ? std::max(1, (int)ceilf((t.b - t.a) / 1.1f)) : 1;
    for (int j = 0; j < c; j++) {
      const float s = lerp(t.a, t.b, (float)j / c), r = lerp(t.a, t.b, (j + 1.f) / c), y0 = a.line(o + a.u * s), y1 = a.line(o + a.u * r);
      const float d = dot(out, RoomGraph::right(a.u));
      box(o, a.u, s, r, 0, d * .25f, std::min(y0, y1) - .3f, std::max(y0, y1) + 2.7f, SF_BRICK);
    }
    if (!sloped) return;
    m.st = HALL_PIPE;  // a rail to hold on to
    const vec2 h = n * .075f;
    if (a.kind == RoomGraph::STEPS && t.b - t.a > .9f) {
      const vec3 A{p.x + h.x, ya + .92f, p.y + h.y}, B{q.x + h.x, yb + .92f, q.y + h.y};
      m.tube({A, B}, .021f, 6);
      for (float f = .4f; f < t.b - t.a; f += 1.5f) {
        const vec3 r = lerp(A, B, f / (t.b - t.a));
        m.cyl(r, r - vec3{h.x, .05f, h.y}, .012f, .012f, 5, false);
      }
    }
  }
  // The band of the ways of a name with a row: two courses of tiles in its colour, or a pattern; and fields of mosaic between it and the lowest course where they have those.
  void bandOn(vec2 p, vec2 q, vec2 n, float ya, float yb, bool sloped) {
    const vec2 u = norm(q - p);
    const float L = len(q - p), s0 = dot(p - org, u);
    if (!look.patterned()) wall(p, q, n, ya, yb, ya + .15f, yb + .15f, look.frieze, s0, ya);
    else {
      const int c = std::max(1, (int)roundf(L / 1.2f));
      const bool turn = dot(cross(vec3{u.x, 0, u.y}, vec3{0, 1, 0}), vec3{n.x, 0, n.y}) < 0;
      m.st = S(0xffffff, M_SIGN, .3f);
      for (int j = 0; j < c; j++) {
        const float s = (float)(turn ? j + 1 : j) / c, r = (float)(turn ? j : j + 1) / c;
        const vec2 a = lerp2(p, q, s), b = lerp2(p, q, r);
        const float h = lerp(ya, yb, s), g = lerp(ya, yb, r);
        m.quadUV({a.x, h, a.y}, {b.x, g, b.y}, {b.x, g + .15f, b.y}, {a.x, h + .15f, a.y}, look.pattern());
      }
    }
    if (!look.has('q') || sloped) return;
    const float P = 3.2f;
    for (float f = ceilf((s0 - 1.7f) / P) * P; f < s0 + L; f += P) {  // counted along the way, so that both of its walls have them in the same places
      const float a = std::max(f, s0), b = std::min(f + 1.7f, s0 + L);
      if (b - a < .3f) continue;
      const bool deep = ((int)lroundf(f / P) & 1) == 0;
      wall(p + u * (a - s0), p + u * (b - s0), n, ya - 1.40f, ya - 1.40f, ya - .10f, ya - .10f, tiles(TI_MOSAIC, deep ? 0x24336a : 0xd9d6cc, .2f), a, ya);
    }
  }
  static vec2 lerp2(vec2 a, vec2 b, float t) { return a + (b - a) * t; }
  void low(const Cell &a, vec2 o, vec2 out, Span t) {  // the same where there is no vault: up to the floor it comes up through, or only a rail
    const vec2 p = o + a.u * t.a, q = o + a.u * t.b, n = out * -1.f;
    const float ya = a.line(p), yb = a.line(q), d = dot(out, RoomGraph::right(a.u));
    const bool free_ = a.gap == RoomGraph::Gap::FREE;
    if (a.gap == RoomGraph::Gap::SHAFT) {  // a bridge: a cheek of riveted steel on each side, a rail on it, panes above that nobody climbs over
      const Finish plate = S(0x59615f, M_METAL, .55f, 0, .3f);
      const vec2 e = out * .05f;
      wall(p + e, q + e, out, ya - .62f, yb - .62f, ya + .90f, yb + .90f, plate);
      flat({p, q, q + e, p + e}, [&](vec2 g) { return a.line(g) + .90f; }, 1, plate);
      const vec2 g = p - out * (a.w * 2) - e, h_ = q - out * (a.w * 2) - e;
      if (d > 0) flat({p + e, q + e, h_, g}, [&](vec2 x) { return a.line(x) - .62f; }, -1, plate);
      const int n_ = std::max(1, (int)roundf((t.b - t.a) / 1.3f));
      for (int j = 0; j < n_; j++) {
        const vec2 A = p + (q - p) * ((j + .03f) / n_) + e * .5f, B = p + (q - p) * ((j + .97f) / n_) + e * .5f;
        MB pane(&k.glass);
        pane.st = S(0xb8ccca, M_PANE, .1f, 0, .05f);
        for (float f : {-1.f, 1.f}) {
          const vec3 c[4] = {{A.x, a.line(A) + .90f, A.y}, {B.x, a.line(B) + .90f, B.y}, {B.x, a.line(B) + 1.55f, B.y}, {A.x, a.line(A) + 1.55f, A.y}};
          f > 0 ? pane.quad(c[0], c[1], c[2], c[3]) : pane.quad(c[1], c[0], c[3], c[2]);
        }
      }
      m.st = HALL_PIPE, m.tube({{p.x + e.x * .5f, ya + 1.57f, p.y + e.y * .5f}, {q.x + e.x * .5f, yb + 1.57f, q.y + e.y * .5f}}, .024f, 6);
      const int c = std::max(1, (int)ceilf((t.b - t.a) / 1.1f));
      for (int j = 0; j < c; j++) {
        const float s = lerp(t.a, t.b, (float)j / c), r = lerp(t.a, t.b, (j + 1.f) / c), y0 = a.line(o + a.u * s), y1 = a.line(o + a.u * r);
        box(o, a.u, s, r, 0, d * .12f, std::min(y0, y1) - .3f, std::max(y0, y1) + 2.5f, SF_METAL);
      }
      return;
    }
    if (free_) wall(p, q, out, a.gy, a.gy, ya, yb, look.tile);
    else {
      wall(p, q, n, ya - .4f, yb - .4f, std::max(ya, a.gy), std::max(yb, a.gy), look.tile, dot(p - org, a.u), ya);
      const vec2 e = out * .13f;
      flat({p, q, q + e, p + e}, [&](vec2) { return a.gy - .004f; }, 1, look.step), flat({p + e, q + e, q, p}, [&](vec2) { return a.gy - .004f; }, 1, look.step);
    }
    const int c = std::max(1, (int)ceilf((t.b - t.a) / 1.1f));
    for (int j = 0; j < c; j++) {
      const float s = lerp(t.a, t.b, (float)j / c), r = lerp(t.a, t.b, (j + 1.f) / c), y0 = a.line(o + a.u * s), y1 = a.line(o + a.u * r);
      if (free_) box(o, a.u, s, r, 0, d * .06f, std::min(y0, y1) - .3f, std::max(y0, y1) + .95f, SF_METAL, true);
      else box(o, a.u, s, r, 0, d * .12f, std::min(y0, y1) - .3f, a.gy - .01f, SF_BRICK);
    }
    if (a.kind == RoomGraph::LEVEL || a.kind == RoomGraph::CORNER) return;
    m.st = HALL_PIPE;
    const vec2 h = n * .075f;
    const vec3 A{p.x + h.x, ya + .92f, p.y + h.y}, B{q.x + h.x, yb + .92f, q.y + h.y};
    m.tube({A, B}, .021f, 6);
    if (free_)
      for (int j = 0; j <= c; j++) {
        const vec3 e = lerp(A, B, (float)j / c);
        m.cyl(e, e - vec3{0, .95f, 0}, .016f, .016f, 6, false);
      }
  }
  // The shaft that ways i and j cross: a drum of riveted plates with a rib on every course. Where a flight comes through its wall the tube round it stands out into the drum.
  void drum(const RoomGraph::Shaft &q, int i, int j) {
    const Finish plate = S(0x8f9a94, M_METAL, .6f, 0, .22f), rib = S(0x4c5654, M_METAL, .5f, 0, .3f), dark = S(0x232629, M_PLAIN, .8f), tube = S(0x6d7774, M_METAL, .55f, 0, .3f);
    vec2 u;
    const vec3 p0 = G.onWay(i, q.at, &u), p1 = G.onWay(j, q.at);
    const vec2 c = vec2{p0.x + p1.x, p0.z + p1.z} * .5f, r = RoomGraph::right(u);
    const int way[2] = {i, j};
    const float mid[2] = {dot(vec2{p0.x, p0.z} - c, r), dot(vec2{p1.x, p1.z} - c, r)}, wide = 1.74f, under = -.62f, over = 3.0f;
    auto at = [&](float x, float y, float v) { const vec2 g = c + u * x + r * v; return vec3{g.x, y, g.y}; };
    auto high = [&](int f, float x) { return G.onWay(way[f], q.at + x).y; };
    // the wall in upright strips, cut where the edges of the tubes are
    std::vector<float> t;
    const int N = 44;
    for (int k_ = 0; k_ < N; k_++) t.push_back(TAU * k_ / N);
    for (float m_ : mid)
      for (float e : {-wide, wide}) {
        const float a = asinf(clampf((m_ + e) / q.b, -1, 1));
        t.push_back(a < 0 ? a + TAU : a), t.push_back(PI - a);
      }
    std::sort(t.begin(), t.end()), t.push_back(t[0] + TAU);
    const float row = (q.y1 - q.y0) / 8;
    for (size_t k_ = 0; k_ + 1 < t.size(); k_++) {
      const float a = t[k_], b = t[k_ + 1];
      if (b - a < 1e-4f) continue;
      const vec2 A{cosf(a) * q.a, sinf(a) * q.b}, B{cosf(b) * q.a, sinf(b) * q.b}, n = norm(u * (cosf((a + b) * .5f) / q.a) + r * (sinf((a + b) * .5f) / q.b)) * -1.f;
      int f = -1;
      for (int w = 0; w < 2; w++)
        if (fabsf((A.y + B.y) * .5f - mid[w]) < wide) f = w;
      const vec2 wa = c + u * A.x + r * A.y, wb = c + u * B.x + r * B.y;
      const float ya = f < 0 ? 0 : high(f, A.x), yb = f < 0 ? 0 : high(f, B.x);
      if (f < 0) wall(wa, wb, n, q.y0, q.y0, q.y1, q.y1, plate);
      else wall(wa, wb, n, q.y0, q.y0, ya + under, yb + under, plate), wall(wa, wb, n, ya + over, yb + over, q.y1, q.y1, plate);
      for (int l = 0; l <= 8; l++) {  // the ribs, with two rows of rivets
        const float y = std::min(q.y0 + row * l, q.y1 - .15f);
        if (f >= 0 && y + .3f > std::min(ya, yb) + under && y - .3f < std::max(ya, yb) + over) continue;
        const vec2 e = n * .05f, wc = wa + e, wd = wb + e;
        const bool turn = dot(cross(vec3{wd.x - wc.x, 0, wd.y - wc.y}, vec3{0, 1, 0}), vec3{n.x, 0, n.y}) < 0;
        const vec2 g = turn ? wd : wc, h = turn ? wc : wd;
        vec4 uv = RoomArt::rivets;
        uv.z = lerp(uv.x, uv.z, sat(len(h - g) / 1.4f));
        m.st = S(rib.col, M_SIGN, .55f), m.quadUV({g.x, y - .14f, g.y}, {h.x, y - .14f, h.y}, {h.x, y + .14f, h.y}, {g.x, y + .14f, g.y}, uv);
        for (float s : {-1.f, 1.f}) poly({{wa.x, y + s * .14f, wa.y}, {wb.x, y + s * .14f, wb.y}, {wd.x, y + s * .14f, wd.y}, {wc.x, y + s * .14f, wc.y}}, {0, s, 0}, rib, {{0, 0}, {1, 0}, {1, .1f}, {0, .1f}});
      }
      if (k_ % 4 == 0 && f < 0) {  // an upright one now and then
        const vec2 e = n * .07f, s = norm(wb - wa) * .07f;
        wall(wa + e - s, wa + e + s, n, q.y0, q.y0, q.y1, q.y1, rib);
        for (float w : {-1.f, 1.f}) wall(wa + s * w, wa + s * w + e, s * (w / .07f), q.y0, q.y0, q.y1, q.y1, rib);
      }
      const vec2 mA = c, tri[3] = {mA, wa, wb};
      flat({tri[0], tri[1], tri[2]}, [&](vec2) { return q.y0; }, 1, dark), flat({tri[0], tri[1], tri[2]}, [&](vec2) { return q.y1; }, -1, S(0xc9cdc9, M_PLAIN, .6f));
    }
    for (int f = 0; f < 2; f++)  // the tubes, seen from outside, and what closes them in front round the vault
      for (float s : {-1.f, 1.f}) {
        const float x0 = s * q.open, x1 = s * (q.a + .1f), y0 = high(f, x0), y1 = high(f, x1), v = mid[f];
        for (float e : {-1.f, 1.f}) wall(c + u * x0 + r * (v + e * wide), c + u * x1 + r * (v + e * wide), r * e, y0 + under, y1 + under, y0 + over, y1 + over, tube);
        for (float e : {under, over}) poly({at(x0, y0 + e, v - wide), at(x1, y1 + e, v - wide), at(x1, y1 + e, v + wide), at(x0, y0 + e, v + wide)}, {0, e < 0 ? -1.f : 1.f, 0}, tube, {{0, 0}, {1, 0}, {1, 1}, {0, 1}});
        const vec2 g = c + u * x0 + r * v;
        ring(g, y0, u * -s, G.cell[way[f]][0].w, wide, over);
        wall(g - r * wide, g + r * wide, u * -s, y0 + under, y0 + under, y0, y0, tube);
        Dig d = frame(g, y0, atan2f(-u.y * s, -u.x * s));
        const Finish edge = S(0xd8a21c, M_PLAIN, .5f);  // a yellow line round the mouth
        for (float e : {-1.f, 1.f}) d.block({0, 0, e * (wide - .10f)}, {.05f, over, e * wide}, edge, 1);
        d.block({0, over - .10f, -wide}, {.05f, over, wide}, edge, 1);
      }
    // beams under the top, three great globes, lamps on brackets further down, and on the floor what pumps the water out
    Dig d = frame(c, 0, atan2f(u.y, u.x));
    for (int l = -2; l <= 2; l++) {
      const float x = l * q.a * .36f, v = q.b * sqrtf(std::max(0.f, 1 - x * x / (q.a * q.a)));
      d.block({x - .14f, q.y1 - .42f, -v}, {x + .14f, q.y1, v}, rib, 8);
    }
    for (int l = 0; l < 3; l++) {
      const float t_ = TAU * l / 3 + .5f;
      const vec3 g{cosf(t_) * .62f, q.y1 - 1.55f, sinf(t_) * .62f};
      d.m.st = rib, rod(d.m, {{0, q.y1 - .4f, 0}, {0, q.y1 - .95f, 0}, {g.x * .8f, q.y1 - 1.02f, g.z * .8f}, g + vec3{0, .2f, 0}}, .035f, .025f, 6);
      d.m.st = S(0xfff3dc, M_GLOW, .4f, .15f), d.m.ball(g, {.27f, .27f, .27f}, 14, 9);
    }
    d.lamp({0, q.y1 - 2.0f, 0}, NEON * 1.7f, 13);
    for (int l = 0; l < 4; l++) {
      const float s = l & 1 ? 1.f : -1.f, y = lerp(q.y0, q.y1, l < 2 ? .585f : .28f), x = l < 2 ? 0 : s * 2.f;
      const float v = s * q.b * sqrtf(1 - x * x / (q.a * q.a));
      d.block({x - .03f, y + .1f, v}, {x + .03f, y + .16f, v - s * .45f}, rib), d.m.st = S(0xfff3dc, M_GLOW, .4f, .15f), d.m.ball({x, y - .08f, v - s * .42f}, {.17f, .17f, .17f}, 10, 7);
      d.lamp({x, y - .3f, v - s * 1.3f}, NEON * 1.2f, 10);
    }
    for (float x : {-2.6f, 2.4f}) d.block({x - .8f, q.y0, -.5f}, {x + .8f, q.y0 + 1.1f, .5f}, S(0x3f6b5a, M_METAL, .5f), 4), d.m.st = rib, d.m.cyl({x, q.y0 + 1.1f, 0}, {x, q.y0 + 1.5f, 0}, .28f, .28f, 10);
    d.m.st = rib, rod(d.m, {{2.4f, q.y0 + 1.4f, .3f}, {2.4f, q.y0 + 1.4f, q.b * .8f}, {2.4f, q.y1 - .5f, q.b * .88f}}, .11f, .11f, 8);
    d.hard({-q.a, q.y0 - .3f, -q.b}, {q.a, q.y0, q.b}, SF_CONCRETE);
  }
  // Round the vault of a way where it ends in a plane: up to W beside its middle and H over its floor. n: the way that plane looks, k_: longer across when it stands aslant
  void ring(vec2 p, float y, vec2 n, float w, float W, float H, float k_ = 1) {
    const vec2 t = RoomGraph::right(n);
    auto P = [&](float v, float h) {
      const vec2 g = p + t * v - n * .01f;
      return vec3{g.x, y + h, g.y};
    };
    const float a = w * k_;
    for (float s : {-1.f, 1.f}) {
      if (W > a + .004f) poly({P(s * a, 0), P(s * W, 0), P(s * W, H), P(s * a, H)}, {n.x, 0, n.y}, look.tile, {{0, 0}, {W - a, 0}, {W - a, H}, {0, H}});
      const auto c = across(w, 0, w);
      for (size_t j = 0; j + 1 < c.size(); j++) {
        const float v0 = c[j] * k_, v1 = c[j + 1] * k_, h0 = shell(w - c[j]), h1 = shell(w - c[j + 1]);
        if (std::min(h0, h1) < H) poly({P(s * v0, h0), P(s * v1, h1), P(s * v1, H), P(s * v0, H)}, {n.x, 0, n.y}, look.tile, {{v0, h0}, {v1, h1}, {v1, H}, {v0, H}});
      }
    }
  }
  void roof(const Cell &a, float lo, float hi) {  // solid over a level piece, lower along the walls as the vault is
    if (a.gap >= 0) lo > a.g0 - .01f ? lo = std::max(lo, a.g1) : hi = std::min(hi, a.g0);
    if (hi - lo < .02f) return;
    box(a.o, a.u, lo, hi, -a.w - .1f, a.w + .1f, a.y0 + RoomGraph::CROWN, a.y0 + 2.95f, SF_BRICK);
  }
  static std::vector<Shape> roofed(const Cell &a) {  // what of it lies under its own vault
    if (a.gap < 0) return {shape(a)};
    std::vector<Shape> o;
    for (const Shape &s : {cut(shape(a), a.u * -1.f, -dot(a.u, a.o) - a.g0), cut(shape(a), a.u, dot(a.u, a.o) + a.g1)})
      if (s.size() > 2 && size(s) > 1e-4f) o.push_back(s);
    return o;
  }
  template <class Lv>
  void vault(const Cell &a, const std::vector<const Cell *> &all, const Lv &level) {
    const float R_ = RoomGraph::ROUND;
    float arc[ARC + 1], ds[ARC + 1];
    for (int j = 0; j <= ARC; j++) ds[j] = strip(j), arc[j] = j ? arc[j - 1] + len(vec2{ds[j] - ds[j - 1], RoomGraph::vault(ds[j]) - RoomGraph::vault(ds[j - 1])}) : RoomGraph::SPRING;
    for (float s : {1.f, -1.f}) {
      if (a.kind == RoomGraph::CORNER && s < 0) continue;
      const vec2 v = a.v * s;
      for (const Shape &whole : roofed(a)) {
      const Shape half = cut(whole, v, dot(v, a.o));
      for (int j = 0; j <= ARC; j++) {
        const float d0 = ds[j], d1 = j < ARC ? ds[j + 1] : a.w;
        if (j == ARC && a.w - R_ < .004f) continue;
        Shape p = cut(cut(half, v, dot(v, a.o) + a.w - d1), v * -1.f, -dot(v, a.o) - a.w + d0);
        if (p.size() < 3) continue;
        std::vector<Shape> o{p};
        for (auto *b : all) {  // wherever another vault is higher, that one is seen
          if (b == &a || !level(a, *b)) continue;
          for (float t : {1.f, -1.f}) {
            if (b->kind == RoomGraph::CORNER && t < 0) continue;
            const vec2 x = b->v * t;
            for (const Shape &w : roofed(*b)) {
              Shape h = cut(w, x, dot(x, b->o));
              h = cut(h, v - x, a.w - b->w + dot(v, a.o) - dot(x, b->o));  // farther from its wall than from this one
              minus(o, h);
            }
          }
        }
        for (auto &h : o) {
          float reach_ = 0;
          for (vec2 q : h) reach_ = std::max(reach_, len(q - h[0]));
          if (size(h) < std::max(4e-6f, reach_ * .0004f)) continue;  // thinner than a hair
          h = grown(h, .0008f);
          m.st = look.tile;
          uint32_t v0 = 0;
          for (size_t c = 0; c < h.size(); c++) {
            float d = clampf(a.w - dot(h[c] - a.o, v), 0, a.w);
            for (float e : {d0, d1})  // a corner of a strip: at the very same height for both pieces that meet there, for near the wall half a millimetre across is two in height
              if (fabsf(d - e) < .0012f) d = e;
            const float t = 1 - sat(d / R_), e = sqrtf(std::max(0.f, 1 - t * t));
            const vec3 nn = norm(vec3{-v.x * t / R_, -std::max(e, .05f) / (RoomGraph::CROWN - RoomGraph::SPRING), -v.y * t / R_});
            const float f = j < ARC ? sat((d - d0) / std::max(1e-4f, d1 - d0)) : 0;
            const uint32_t x = m.vert({h[c].x, a.line(h[c]) + (j < ARC ? lerp(RoomGraph::vault(d0), RoomGraph::vault(d1), f) : RoomGraph::CROWN), h[c].y}, nn, {dot(h[c] - org, a.u), (j < ARC ? lerp(arc[j], arc[j + 1], f) : arc[ARC] + d - R_)});
            if (!c) v0 = x;
          }
          for (uint32_t c = 1; c + 1 < h.size(); c++) m.tri(v0, v0 + c, v0 + c + 1);
        }
      }
      }
    }
    if (a.kind == RoomGraph::STEPS || a.kind == RoomGraph::RIDES) {  // solid over the stairs, in short pieces
      const int c = std::max(1, (int)ceilf(a.L / 1.1f));
      for (int j = 0; j < c; j++) {
        const float s = a.L * j / c, r = a.L * (j + 1) / c, y0 = lerp(a.y0, a.y1, s / a.L), y1 = lerp(a.y0, a.y1, r / a.L);
        if (a.gap >= 0 && r > a.g0 && s < a.g1) continue;
        box(a.o, a.u, s, r, -a.w - .1f, a.w + .1f, std::max(y0, y1) + 2.55f, std::max(y0, y1) + 2.75f, SF_BRICK);
      }
      for (float e : {0.f, a.L}) {  // where it meets a level piece in a bend the two vaults do not quite touch: something to see behind the slit
        if (a.gap >= 0 && e > a.g0 - .7f && e < a.g1 + .7f) continue;
        const vec2 p = a.o + a.u * e;
        const float y = lerp(a.y0, a.y1, e / a.L) + RoomGraph::CROWN + .28f;
        Shape s{p - a.u * .6f - a.v * a.w, p + a.u * .6f - a.v * a.w, p + a.u * .6f + a.v * a.w, p - a.u * .6f + a.v * a.w};
        flat(s, [&](vec2) { return y; }, -1, HALL_CEIL);
      }
    }
  }
  void flight(Dig &d, float u0, float u1, float v0, float v1, float y0, float y1, int n) {  // a few steps at a time: a flight is solid down to its foot, and others may pass below
    const int c = std::max(1, (n + 2) / 4);
    for (int j = 0; j < c; j++) {
      const float a = (float)(n * j / c) / n, b = (float)(n * (j + 1) / c) / n;
      d.flight(lerp(u0, u1, a), lerp(u0, u1, b), v0, v1, lerp(y0, y1, a), lerp(y0, y1, b), n * (j + 1) / c - n * j / c, look.step, HALL_NOSE);
    }
  }
  static int stepsFor(float rise) { return std::max(1, (int)ceilf(fabsf(rise) / .17f - .02f)); }  // none higher than 17 cm
  void steps(const Cell &a) {
    const float rise = a.y1 - a.y0;
    const int n = stepsFor(rise);
    Dig d = frame(a.o, a.y0, atan2f(a.u.y, a.u.x));
    if (rise > 0) flight(d, 0, a.L, -a.w, a.w, 0, rise, n);
    else flight(d, a.L, 0, -a.w, a.w, rise, 0, n);
    if (look.row) studs(a, rise);
    if (a.w > 1.5f && fabsf(rise) > 1.2f) {  // a wide one has a rail down its middle
      const vec3 A{0, .92f, 0}, B{a.L, rise + .92f, 0}, e = norm(B - A);
      d.m.st = HALL_PIPE;
      d.m.tube({A - e * .1f - vec3{0, .35f, 0}, A, B, B + e * .1f - vec3{0, .35f, 0}}, .021f, 6);
      const int c = std::max(1, (int)(a.L / 1.6f));
      for (int j = 0; j <= c; j++) {
        const vec3 p = lerp(A, B, (j + .02f) / (c + .04f));
        d.m.cyl(p, p - vec3{0, 1.0f, 0}, .018f, .018f, 6, false);
      }
      for (int j = 0; j < c * 2; j++) {
        const float s = a.L * j / (c * 2), r = a.L * (j + 1) / (c * 2), y0 = rise * j / (c * 2), y1 = rise * (j + 1) / (c * 2);
        d.hard({s, std::min(y0, y1) - .1f, -.03f}, {r, std::max(y0, y1) + .92f, .03f}, SF_METAL, true);
      }
    }
  }
  void studs(const Cell &a, float rise) {  // for the soles, on the level floor above stairs
    const vec2 end = rise > 0 ? a.o + a.u * a.L : a.o, u = rise > 0 ? a.u : a.u * -1.f, v = RoomGraph::right(u);
    const float y = std::max(a.y0, a.y1) + .007f;
    bool room = false;
    for (const auto &c : G.cell[wayNow]) room |= c.kind == RoomGraph::LEVEL && fabsf(c.y0 - y) < .03f && c.has(end + u * .85f, -.05f) && c.has(end + u * .05f, .02f);
    if (!room) return;
    const int n = std::max(1, (int)roundf(a.w * 2 / 1.2f));
    m.st = S(0xffffff, M_SIGN, .6f);
    for (int j = 0; j < n; j++) {
      const float v0 = lerp(-a.w + .05f, a.w - .05f, (float)j / n), v1 = lerp(-a.w + .05f, a.w - .05f, (j + 1.f) / n);
      auto P = [&](float s, float w) { const vec2 p = end + u * s + v * w; return vec3{p.x, y, p.y}; };
      m.quadUV(P(.34f, v0), P(.34f, v1), P(.76f, v1), P(.76f, v0), RoomArt::studs);
    }
  }
  int wayNow = -1;
  void rides(const Cell &a) {  // two escalators side by side; the steps move, see MetroArt
    const bool up = a.y1 > a.y0;
    const vec2 u = up ? a.u : a.u * -1.f, foot = up ? a.o : a.o + a.u * a.L, r = RoomGraph::right(u);
    const float lo = std::min(a.y0, a.y1), H = fabsf(a.y1 - a.y0);
    Dig d = frame(foot - r * 5.5f, lo, atan2f(u.y, u.x));
    const float half = 1.38f;
    escalators(d, 1, 1, 5.5f - half, 5.5f + half, {0, 0, 0}, {a.L, H, 0});
    if (a.w - half > .05f)  // a broad way: the rest is a slope of steel plate at the height of the rails
      for (float s : {-1.f, 1.f}) {
        const float v0 = 5.5f + s * half, v1 = 5.5f + s * a.w;
        const Finish steel = S(0xaeb3b6, M_METAL, .3f, 0, .8f);
        d.face({0, .84f, v0}, {a.L, H + .84f, v0}, {a.L, H + .84f, v1}, {0, .84f, v1}, {0, 1, 0}, steel);
        d.across(v0, v1, 0, -.3f, .84f, -1, steel);
        d.across(v0, v1, a.L, H - .3f, H + .84f, 1, steel);
        const int n = (int)ceilf(a.L / 2);
        for (int i = 0; i < n; i++) k.slope(xform(d.m.X, {a.L * i / n, H * i / n, (v0 + v1) * .5f}), xform(d.m.X, {a.L * (i + 1) / n, H * (i + 1) / n, (v0 + v1) * .5f}), fabsf(v1 - v0) * .5f, .3f, .84f, SF_METAL, true);
      }
  }
  void lamps(const Cell &a, float &since) {  // light strips under the top of the vault; since: metres from the last lamp
    const float y = RoomGraph::CROWN - .05f, tilt = (a.y1 - a.y0) / a.L;
    if (a.L < 1.1f) {
      since += a.L;
      return;
    }
    const int n = std::max(1, (int)(a.L / 2.9f + .3f));
    Dig d = frame(a.o, 0, atan2f(a.u.y, a.u.x));
    const bool lines = look.row && (look.row->top == HT_LINES || look.row->lamp == HL_LONG), round = look.row && (look.row->top == HT_BAYS || look.row->lamp == HL_PAIRS);  // as in the hall
    if (lines && a.gap < 0 && a.w > 1.4f)  // two lines of light that run on through the whole passage
      for (float w : {-1.f, 1.f}) {
        const float v = w * (a.w - .82f), h = shell(.82f) - .055f;
        auto P = [&](float s, float dv, float dy) { return vec3{s, a.y0 + tilt * s + h + dy, v + dv}; };
        std::vector<Span> on = {{0, a.L}};
        for (int to : {ROOM_WAY[wayNow].a, ROOM_WAY[wayNow].b})  // not on into the passage this one ends at
          if (const RoomNode q = RoomNode::of(to); q.kind == RoomNode::WAY)
            for (auto &c : G.cell[q.i]) minus(on, a.o + a.v * v, a.u, shape(c));
        for (auto &t : on) {
          d.face(P(t.a, -.035f, 0), P(t.b, -.035f, 0), P(t.b, .035f, 0), P(t.a, .035f, 0), {0, -1, 0}, S(0xffffff, M_GLOW, .4f, .12f));
          for (float e : {-1.f, 1.f}) d.face(P(t.a, e * .035f, 0), P(t.b, e * .035f, 0), P(t.b, e * .035f, .10f), P(t.a, e * .035f, .10f), {0, 0, e}, S(0xd9dbd8, M_PLAIN, .5f));
        }
      }
    const bool portal = look.has('Y') && a.L > 25 && fabsf(a.y1 - a.y0) < .011f;  // in a long passage only every third one, broad, of steel, with a line of light on its inner side
    if ((portal || (look.has('T') && a.kind == RoomGraph::LEVEL)) && a.gap < 0 && a.w > 1.4f)  // arches in the colour of the girders of the hall, between the lamps
      for (int i = 1; i < n; i++) {
        if (portal && i % 3 != 2) continue;
        const float s = a.L * i / n;
        bool free_ = true;  // not where another passage comes in
        auto off = [&](int w) {
          for (auto &c : G.cell[w])
            for (float e : {-a.w, 0.f, a.w}) free_ &= !c.has(a.o + a.u * s + a.v * e, .30f);
        };
        for (auto &j : G.join[wayNow]) off(j.way);
        for (int to : {ROOM_WAY[wayNow].a, ROOM_WAY[wayNow].b})
          if (const RoomNode q = RoomNode::of(to); q.kind == RoomNode::WAY) off(q.i);
        if (!free_) continue;
        const Finish iron = portal ? S(0xb4b9bb, M_METAL, .38f, 0, .5f) : S(look.row->beam, M_PLAIN, .55f);
        const float b = portal ? .30f : look.row->top == HT_BEAMS ? .09f : .14f, in = .075f, low = RoomGraph::SPRING - .06f;  // half its width, how far it stands out, its feet: right above the band
        std::vector<vec2> q{{-a.w, low}};
        for (float v : across(a.w, -a.w, a.w)) q.push_back({v, shell(a.w - fabsf(v))});
        q.push_back({a.w, low});
        std::vector<vec2> r = q;  // its inner side
        for (vec2 &g : r) g = {g.x * (1 - in / a.w), g.y > low ? std::max(low, g.y - in * sat((g.y - RoomGraph::SPRING) * 2.2f)) : low};
        auto P = [&](vec2 g, float e) { return vec3{s + e, a.y0 + g.y, g.x}; };
        for (size_t k = 0; k + 1 < q.size(); k++) {
          const vec2 t = r[k + 1] - r[k];
          if (len(t) < .004f) continue;
          const vec2 nn = norm(vec2{t.y, -t.x});
          d.face(P(r[k], -b), P(r[k], b), P(r[k + 1], b), P(r[k + 1], -b), {0, nn.y, nn.x}, iron);
          if (const vec2 g = nn * .006f; portal) d.face(P(r[k] + g, -.05f), P(r[k] + g, .05f), P(r[k + 1] + g, .05f), P(r[k + 1] + g, -.05f), {0, nn.y, nn.x}, S(rgb(look.row->light), M_GLOW, .4f, .11f));
          for (float e : {-1.f, 1.f}) d.face(P(q[k], e * b), P(r[k], e * b), P(r[k + 1], e * b), P(q[k + 1], e * b), {e, 0, 0}, iron);
        }
        for (float e : {-1.f, 1.f}) d.block({s - b - .02f, a.y0 + low - .07f, e * a.w - (e > 0 ? in + .03f : 0)}, {s + b + .02f, a.y0 + low, e * a.w + (e > 0 ? 0 : in + .03f)}, iron);
      }
    for (int i = 0; i < n; i++) {
      const float s = a.L * (i + .5f) / n, l = std::min(.62f, a.L * .4f);
      if (a.gap >= 0 && s + l > a.g0 && s - l < a.g1) continue;
      auto P = [&](float e, float v, float h) { return vec3{s + e * l, a.y0 + tilt * (s + e * l) + y + h, v}; };
      const Finish tray = S(0xd9dbd8, M_PLAIN, .5f), glow = S(0xffffff, M_GLOW, .4f, .12f);
      if (round) {
        const vec3 c = P(0, 0, -.02f);
        d.m.st = tray, turned(d.m, c, {{.22f, 0}, {.25f, .02f}, {.24f, .09f}}, 10), disc(d.m, c + vec3{0, .002f, 0}, .22f, 10, S(rgb(0xfff6e8), M_GLOW, .4f, .13f));
      } else if (!lines || a.gap >= 0 || a.w <= 1.4f) {
      d.face(P(-1.05f, -.11f, .0f), P(1.05f, -.11f, .0f), P(1.05f, .11f, .0f), P(-1.05f, .11f, .0f), {0, -1, 0}, tray);
      for (float w : {-1.f, 1.f}) d.face(P(-1.05f, w * .11f, .0f), P(1.05f, w * .11f, .0f), P(1.05f, w * .11f, .06f), P(-1.05f, w * .11f, .06f), {0, 0, w}, tray);
      d.face(P(-1, -.06f, -.006f), P(1, -.06f, -.006f), P(1, .06f, -.006f), P(-1, .06f, -.006f), {0, -1, 0}, glow);
      }
      const float at = since + s;
      if (at > 6.4f) {
        const vec2 p = a.o + a.u * s;
        k.lights.push_back({{p.x, a.y0 + tilt * s + y - .45f, p.y}, NEON * look.light * .95f, 9.5f, {0, 0, 0}, 0});
        since = -s;
      }
    }
    since += a.L;
  }
  void edge(const Cell &a, const std::vector<const Cell *> &below, std::vector<Shape> &v) {  // the floor of a piece of a way where a lower one goes on beside it, see way()
    std::vector<Shape> same, low;  // what lies as high as it, and what lies lower
    std::vector<float> foot;
    for (auto *b : below) low.push_back(shape(*b)), foot.push_back(b->y0);
    for (auto &c : G.cell[wayNow]) {
      const float hi = std::max(c.y0, c.y1), rise = fabsf(c.y1 - c.y0);
      if (&c == &a || fabsf(hi - a.y0) > .02f || (c.kind == RoomGraph::STEPS && rise > .36f) || c.kind == RoomGraph::RIDES) continue;
      if (c.kind != RoomGraph::STEPS) {
        same.push_back(shape(c));
        continue;
      }
      const vec2 up = c.u * (c.y1 > c.y0 ? 1.f : -1.f);  // the steps between them: the highest tread is as high as the floor and has its own face
      const float at = dot(up, c.y1 > c.y0 ? c.o : c.o + c.u * c.L) + c.L * (1 - 1.f / stepsFor(rise));
      same.push_back(cut(shape(c), up, at)), low.push_back(cut(shape(c), up * -1.f, -at)), foot.push_back(std::min(c.y0, c.y1));
      minus(v, same.back());
    }
    for (int j = 0; j < a.n; j++) {
      const vec2 A = a.p[j], d = a.p[(j + 1) % a.n] - A;
      const float L = len(d);
      if (L < .01f) continue;
      const vec2 u = d * (1 / L), n = RoomGraph::right(u) * -1.f, o = A + n * .004f;  // n looks out of it
      for (size_t b = 0; b < low.size(); b++) {
        if (low[b].size() < 3) continue;
        std::vector<Span> off{{0, L}}, on;
        minus(off, o, u, low[b]);
        float at = 0;
        for (auto &s : off) {
          if (s.a - at > .004f) on.push_back({at, s.a});
          at = s.b;
        }
        if (L - at > .004f) on.push_back({at, L});
        for (auto &c : same)
          if (c.size() > 2) minus(on, o, u, c);
        for (auto &s : on) wall(A + u * s.a, A + u * s.b, n, foot[b] - LAP, foot[b] - LAP, a.y0, a.y0, look.step);
      }
    }
  }
  void close(int i, int e, RoomNode to) {  // the end of a way
    const auto &own = G.cell[i];
    const Cell &c = own[e ? G.run[i].size() - 2 : 0];
    const vec2 p = G.last(i, e), u = c.u * (e ? 1.f : -1.f), r = c.v;
    const float y = e ? c.y1 : c.y0;
    if (G.stub[i] >> e & 1) {  // walled up: what it led to belongs to a line that does not run
      const vec2 n = u * -1.f, a = p - r * c.w, b = p + r * c.w, k_ = n * .008f;
      std::vector<vec3> q{{b.x, y - LAP, b.y}, {a.x, y - LAP, a.y}};
      std::vector<vec2> uv{{c.w * 2, 0}, {0, 0}};
      for (float v : across(c.w, -c.w, c.w)) {
        const vec2 g = p + r * v;
        q.push_back({g.x, y + shell(c.w - fabsf(v)) + LAP, g.y}), uv.push_back({v + c.w, shell(c.w - fabsf(v))});
      }
      poly(q, {n.x, 0, n.y}, look.tile, uv);
      wall(a + k_, b + k_, n, y - LAP, y - LAP, y + .15f, y + .15f, look.skirt, 0, y);
      if (look.row) bandOn(a + k_, b + k_, n, y + 1.70f, y + 1.70f, false);
      else wall(a + k_, b + k_, n, y + 1.70f, y + 1.70f, y + 1.79f, y + 1.79f, look.frieze, 0, y), wall(a + k_, b + k_, n, y + 1.815f, y + 1.815f, y + 1.845f, y + 1.845f, look.line, 0, y);
      box(p, u, 0, .25f, -c.w - .2f, c.w + .2f, y - .3f, y + 2.9f, SF_BRICK);
      return;
    }
    if (to.kind == RoomNode::MOUTH) {  // the wall round the foot of the stairs that come down from the street. They may come aslant: then the way is cut aslant too
      const vec2 n = RoomGraph::dirOf(ROOM_MOUTH[to.i].yaw), t = RoomGraph::right(n);
      const float W = 1.1f, W_ = W - .012f, top = 2.5f - LAP, k_ = std::max(.5f, fabsf(dot(t, r))), O = c.w / k_;
      for (float s : {-1.f, 1.f}) {
        const vec2 p_ = p - n * .002f, a = p_ + t * (s * W_), b = p_ + t * (s * O);  // a little over the corner of the side wall, so that no slit opens there, and before the face of the first step
        std::vector<vec3> q{{a.x, y - LAP, a.y}, {b.x, y - LAP, b.y}};
        std::vector<vec2> uv{{W_, 0}, {O, 0}};
        const auto x = across(c.w, W_ * k_, c.w);
        for (size_t j = x.size(); j-- > 0;) {
          const vec2 g = p_ + t * (s * x[j] / k_);
          q.push_back({g.x, y + shell(c.w - x[j]), g.y}), uv.push_back({x[j] / k_, shell(c.w - x[j])});
        }
        poly(q, {-n.x, 0, -n.y}, look.tile, uv);
        box(p, n, 0, .25f, s * W, s * (O + .2f), y - .3f, y + 2.9f, SF_BRICK);
      }
      std::vector<vec3> q;
      std::vector<vec2> uv;
      for (float v : across(c.w, -W * k_, W * k_)) {
        const vec2 g = p + t * (v / k_);
        q.push_back({g.x, y + shell(c.w - fabsf(v)), g.y}), uv.push_back({v / k_, shell(c.w - fabsf(v))});
      }
      const vec2 a = p + t * W, b = p - t * W;
      q.push_back({a.x, y + top, a.y}), uv.push_back({W, top}), q.push_back({b.x, y + top, b.y}), uv.push_back({-W, top});
      poly(q, {-n.x, 0, -n.y}, look.tile, uv);
      return;
    }
    if (to.kind == RoomNode::HALL) {  // what of it lies beyond a corner of the hall ends at a wall
      const RoomHallRow &h = ROOM_HALL[to.i];
      const vec2 l = RoomGraph::local(h, p);
      for (auto &d : G.door[to.i]) {
        if (d.way != i || d.end != e || d.wall == 4) continue;
        const bool x = d.wall < 2;  // it is an end of the hall
        const vec2 n = RoomGraph::outOf(d.wall), o{h.x, h.z}, hu = RoomGraph::dirOf(h.yaw);
        const float D = (x ? h.hl : h.hw) - RoomGraph::HWALL, W = (x ? h.hw : h.hl) - RoomGraph::HWALL, a = x ? l.y : l.x, g = sgn(a), far = g * d.mid + c.w / d.k + .1f, s = x ? n.x : n.y;
        if (far < W + .11f) continue;
        auto P = [&](float v, float y_) {
          const vec2 q = x ? RoomGraph::world(h, s * D, g * v) : RoomGraph::world(h, g * v, s * D);
          return vec3{q.x, y + y_, q.y};
        };
        poly({P(W, -.1f), P(far, -.1f), P(far, RoomGraph::CROWN), P(W, RoomGraph::CROWN)}, (x ? vec3{hu.x, 0, hu.y} : vec3{RoomGraph::right(hu).x, 0, RoomGraph::right(hu).y}) * s, look.tile, {{0, -.1f}, {far - W, -.1f}, {far - W, RoomGraph::CROWN}, {0, RoomGraph::CROWN}});
        const float A = std::min(s * D, s * (D - .25f)), B = std::max(s * D, s * (D - .25f)), V0 = std::min(g * W, g * (far + .1f)), V1 = std::max(g * W, g * (far + .1f));
        x ? box(o, hu, A, B, V0, V1, y - .3f, y + 2.9f, SF_BRICK) : box(o, hu, V0, V1, A, B, y - .3f, y + 2.9f, SF_BRICK);
      }
      return;
    }
    if (to.kind != RoomNode::PLATFORM) return;
    if (!G.gap[i].empty() && (e ? G.gap[i].back().s1 > G.run[i].back() - .01f : G.gap[i][0].s0 < .01f)) return;  // stairs on the platform itself
    // towards the platform: what is left between the vault and the hole in the wall of its hall
    const vec2 n = RoomGraph::quay(to.i, p);  // away from the platform
    ring(p, y, n * -1.f, c.w, std::max(ROOM_WAY[i].hw, c.w / std::max(.5f, fabsf(dot(RoomGraph::right(n), r)))), 3.0f, 1 / std::max(.5f, fabsf(dot(RoomGraph::right(n), r))));
  }
  // The outside of a way that hangs from a viaduct.
  void outside(int i) {
    const Finish wall_ = S(0xcdb98d, M_BRICK, .85f), iron = S(0x66716a, M_METAL, .5f, 0, .3f), pane = S(0x74898b, M_PLAIN, .07f);  // brick below, a band of panes in iron above
    for (const Cell &a : G.cell[i]) {
      const float w = a.w + .2f, lo = -.42f, hi = 2.98f;
      std::vector<Span> v{{0, a.L}};
      if (a.kind == RoomGraph::CORNER) {
        float x0 = 1e9f, x1 = -1e9f;
        for (int j = 1; j < a.n; j++) x0 = std::min(x0, dot(a.p[j] - a.o, a.u)), x1 = std::max(x1, dot(a.p[j] - a.o, a.u));
        v = {{x0 * w / a.w, x1 * w / a.w}};
      }
      if (a.gap >= 0) v = {{v[0].a, std::min(v[0].b, a.g0)}, {std::max(v[0].a, a.g0), std::min(v[0].b, a.g1)}, {std::max(v[0].a, a.g1), v[0].b}};
      for (size_t j = 0; j < v.size(); j++) {
        const Span t = v[j];
        if (t.b - t.a < .004f) continue;
        const bool open_ = a.gap >= 0 && j == 1;
        const vec2 p = a.o + a.u * t.a, q = a.o + a.u * t.b;
        const float ya = a.line(p), yb = a.line(q), ta = open_ ? std::max(ya + lo, a.gy - .33f) : ya + hi, tb = open_ ? std::max(yb + lo, a.gy - .33f) : yb + hi;
        for (float s : {1.f, -1.f}) {
          if (a.kind == RoomGraph::CORNER && s < 0) continue;
          const vec2 e = a.v * (s * w);
          wall(p + e, q + e, a.v * s, ya + lo, yb + lo, ta, tb, wall_, t.a, ya);
          wall(p + e * 1.02f, q + e * 1.02f, a.v * s, ya + lo - .05f, yb + lo - .05f, ya + lo + .3f, yb + lo + .3f, iron);
          if (open_) continue;
          wall(p + e * 1.02f, q + e * 1.02f, a.v * s, ta - .25f, tb - .25f, ta + .05f, tb + .05f, iron);
          wall(p + e * 1.008f, q + e * 1.008f, a.v * s, ya + 1.20f, yb + 1.20f, ta - .25f, tb - .25f, pane);
          for (float y : {1.14f, 1.95f}) wall(p + e * 1.015f, q + e * 1.015f, a.v * s, ya + y, yb + y, ya + y + .08f, yb + y + .08f, iron);
          for (float x = .7f; x < t.b - t.a - .1f; x += 1.3f) {  // the uprights between them
            const vec2 m0 = p + a.u * x, m1 = m0 + a.u * .06f;
            wall(m0 + e * 1.013f, m1 + e * 1.013f, a.v * s, a.line(m0) + 1.2f, a.line(m1) + 1.2f, a.line(m0) + hi - .25f, a.line(m1) + hi - .25f, iron);
          }
        }
        const float in = a.kind == RoomGraph::CORNER ? 0.f : -w;
        const Shape s{p + a.v * in, q + a.v * in, q + a.v * w, p + a.v * w};
        flat(s, [&](vec2 x) { return a.line(x) + lo; }, -1, S(0x66716a, M_PLAIN, .85f, 0, .5f));  // painted: a sheet this large must not mirror the street
        if (!open_) flat(s, [&](vec2 x) { return a.line(x) + hi; }, 1, iron);
      }
    }
  }
  void wayBoards(int i) {
    const RoomWayRow &q = ROOM_WAY[i];
    const auto &d = G.run[i];
    const RoomNode end[2] = {RoomNode::of(q.a), RoomNode::of(q.b)};
    struct Hung {
      float s, to;
      std::vector<Item> item;
    };
    std::vector<Hung> near_;
    auto hang = [&](float s, float to, std::vector<Row> rows, bool twin = false) {  // over the way at s, to be read by who comes along it in the direction `to`
      vec2 u;
      Hung h{clampf(s, .25f, d.back() - .25f), to, {}};
      for (auto &r : rows) h.item.insert(h.item.end(), r.item.begin(), r.item.end());
      if (h.item.empty()) return;
      for (auto &o : near_) {
        if (fabsf(o.s - h.s) > .9f) continue;
        if (o.to != to) {  // back to back, each on the side of who reads it
          if ((o.s - h.s) * to < .07f || fabsf(o.s - h.s) > .12f) h.s = o.s - to * .09f, twin = true;
          if (h.s < .2f || h.s > d.back() - .2f) return;  // no room for both: who comes the other way has just read what lies here
          continue;
        }
        bool more = false;
        for (auto &q : h.item) more |= std::none_of(o.item.begin(), o.item.end(), [&](const Item &e) { return e.line == q.line && e.mouth == q.mouth; });
        if (!more) return;  // it says the same
        h.s = o.s - to * 1.3f;
      }
      s = h.s, near_.push_back(h);
      const vec3 p = G.onWay(i, clampf(s, .25f, d.back() - .25f), &u);
      board(p, u * -to, rows, 2.5f, true, .24f, RoomGraph::inside(q.hw), false, twin);
    };
    auto fork = [&](const RoomGraph::Join &j, float to) { return j.s - to * (G.cell[j.way][j.end ? G.run[j.way].size() - 2 : 0].w + .75f); };  // where the board before it hangs
    for (auto &j : G.join[i]) {  // where another way leaves
      const int at = spotOn(i, j.s);
      vec2 u;
      const vec3 p = G.onWay(i, j.s, &u);
      const Cell &c = G.cell[j.way][j.end ? G.run[j.way].size() - 2 : 0];
      const vec2 off = c.u * (j.end ? -1.f : 1.f);  // the way it leaves
      const bool rt = dot(off, RoomGraph::right(u)) > 0;
      const auto there = beyond(at, [&](const RoomGraph::Step &s) { return s.way == j.way; });
      const auto &net = G.net[group];
      const float Lj = G.run[j.way].back();
      const vec3 aside_ = G.onWay(j.way, j.end ? std::max(0.f, Lj - 3.5f) : std::min(Lj, 3.5f));
      for (float to : {1.f, -1.f}) {
        auto on = beyond(at, [&](const RoomGraph::Step &s) { return s.way == i && (net.spot[s.to].s - j.s) * to > .01f; }), off_ = there;
        if (const RoomNode from = end[to > 0 ? 0 : 1]; from.kind == RoomNode::PLATFORM) {
          bool lone = true;  // does everybody who comes along here come from that platform?
          for (auto &o : G.join[i]) lone &= &o == &j || (j.s - o.s) * to < 0;
          if (lone) without(on, RAIL_STN[from.i].line), without(off_, RAIL_STN[from.i].line);
        }
        float s = fork(j, to);
        bool twin = false;
        for (auto &o : G.join[i])  // the back of one that is read the other way must not hang before this one, nor show round its edges: then both share a place half-way
          if (const float t = fork(o, -to), e = (t - s) * to; &o != &j && !twin && e > -3.5f && e < .6f) twin = true, s = (s + t) * .5f - to * .04f;
        vec2 us;  // as it hangs, before a bend perhaps
        const vec3 ps = G.onWay(i, clampf(s, .25f, d.back() - .25f), &us);
        const vec2 ar = apart({ps.x, ps.z}, us * to, G.onWay(i, clampf(j.s + to * 3.5f, 0, d.back())), aside_);
        std::vector<Row> rows{{(int)ar.x, on}, {(int)ar.y, off_}};
        order(rows);
        hang(s, to, rows, twin);
      }
      // and for who comes out of it, on the wall across
      const auto a = beyond(at, [&](const RoomGraph::Step &s) { return s.way == i && net.spot[s.to].s > j.s + .01f; }), b = beyond(at, [&](const RoomGraph::Step &s) { return s.way == i && net.spot[s.to].s < j.s - .01f; });
      const vec2 f = across(i, j), n = RoomGraph::right(u) * (rt ? 1.f : -1.f);
      const vec2 ar = apart({p.x, p.z}, off * -1.f, G.onWay(i, std::min(d.back(), j.s + 3.5f)), G.onWay(i, std::max(0.f, j.s - 3.5f)));
      std::vector<Row> rows{{(int)ar.x, a}, {(int)ar.y, b}};
      if (const RoomNode from = RoomNode::of(j.end ? ROOM_WAY[j.way].a : ROOM_WAY[j.way].b); from.kind == RoomNode::PLATFORM && G.join[j.way].empty())
        for (auto &r : rows) without(r.item, RAIL_STN[from.i].line);
      order(rows);
      if (wallAt(f, n, 1.2f)) board({f.x, p.y + 1.28f, f.y}, n, rows, 2.4f, false, .24f);
      else board(p, off, rows, 2.4f, true, .24f, RoomGraph::inside(q.hw));  // no wall there
    }
    for (int e : {0, 1}) {
      const float to = e ? -1.f : 1.f, s = e ? d.back() : 0;
      const int at = spotOn(i, s);
      if (G.stub[i] >> e & 1) continue;
      if (end[e].kind == RoomNode::PLATFORM) {
        auto on = beyond(at, [&](const RoomGraph::Step &t) { return t.way >= 0; });
        without(on, RAIL_STN[end[e].i].line);
        bool told = false;
        const HallLook *look = hallLook(end[e].i);
        if (!gMetro.stn[end[e].i].air || (look && (look->vault == 'G' || look->vault == 'A')))  // there WayKit puts up the great sign; an open hall without such a roof has none
          for (auto &t : hallDoors(end[e].i)) told |= t.way == i && (t.kind == HallDoor::NEAR || t.kind == HallDoor::FAR_) && t.y < 1;
        hang(s + to * .30f, to, {{2, on, told}});
      }
      if (end[e].kind == RoomNode::MOUTH) {
        const auto on = beyond(at, [&](const RoomGraph::Step &t) { return t.way >= 0; });
        std::vector<Item> l, x;
        for (auto &t : on)
          if (t.line >= 0) l.push_back(t);
        Item t;
        t.mouth = end[e].i;
        hang(s + to * 1.4f, to, {{2, l}});
        bool told = false;  // the board where another way leaves hangs right before this one and says the same
        for (auto &j : G.join[i]) told |= fabsf(j.s - s) < 4.5f;
        if (!told) hang(s + to * 1.5f, -to, {{2, {t}}});
      }
      if (end[e].kind == RoomNode::HALL && led()) {  // he is about to step into a hall with several doors
        vec2 u;
        const vec3 p = G.onWay(i, s, &u);
        const RoomNode from = end[1 - e];
        if (const auto r = leads(end[e].i, at, {p.x, p.z}, u * -to, from.kind == RoomNode::PLATFORM ? RAIL_STN[from.i].line : -1, q.kind == 2); !r.empty()) hang(s + to * .45f, -to, r);
      }
    }
    if (led() && q.kind == 1 && d.back() > 60)  // a long passage: twice on the way that one is still right
      for (float to : {1.f, -1.f}) {
        std::vector<Item> l;
        for (auto &t : beyond(spotOn(i, to > 0 ? 0 : d.back()), [&](const RoomGraph::Step &t) { return t.way == i; }))
          if (t.line >= 0) l.push_back(bound(t));
        for (float f : {.36f, .70f}) {
          const float s = to > 0 ? d.back() * f : d.back() * (1 - f);
          for (float o : {0.f, 3.f, -3.f, 6.f, -6.f, 9.f, -9.f}) {  // not over stairs
            bool level = true;
            for (float x : {-1.5f, 0.f, 1.5f}) level &= fabsf(G.onWay(i, clampf(s + o + x, 0, d.back())).y - G.onWay(i, clampf(s + o, 0, d.back())).y) < .02f;
            if (!level) continue;
            if (!l.empty()) hang(s + o, to, {{2, l}});
            break;
          }
        }
      }
  }

  // ---- a ticket hall ----
  float drop() const {  // how far its ceiling hangs down along the walls
    switch (look.row ? look.row->top : HT_PLAIN) {
      case HT_RIBS: return .40f;
      case HT_BAYS: return .35f;
      case HT_SHEETS: return .29f;
      case HT_BEAMS: return look.has('H') ? .32f : .24f;
      case HT_VAULT: case HT_SMALL: case HT_BARREL: case HT_DOMES: case HT_CROSS: return .28f;
      case HT_FLAT: case HT_RINGS: case HT_LINES: return .19f;
      default: return .09f;
    }
  }
  void hallOf(int i) {
    const RoomHallRow &h = ROOM_HALL[i];
    const HallPlan &plan = hallPlan(i);
    const float GATE_ = G.gate[i];
    const float U = h.hl - RoomGraph::HWALL, V = h.hw - RoomGraph::HWALL, H = RoomGraph::topOf(h);
    Dig d = frame({h.x, h.z}, h.y, h.yaw);
    const vec2 o{h.x, h.z}, u = RoomGraph::dirOf(h.yaw);
    const Finish ceil_ = HALL_CEIL, beam = S(0xe4dfd2, M_PLAIN, .55f), dark = S(0x4a4d52, M_PLAIN, .45f);
    const RoomGraph::Door *pit = nullptr;  // stairs that come up through its floor
    for (auto &q : G.door[i])
      if (q.wall == 4) pit = &q;
    if (!pit) d.deck(-U, U, -V, V, 0, look.floor), box(o, u, -h.hl, h.hl, -h.hw, h.hw, h.y - .38f, h.y, SF_CONCRETE);
    else {
      std::vector<Shape> v{{RoomGraph::world(h, -U, -V), RoomGraph::world(h, U, -V), RoomGraph::world(h, U, V), RoomGraph::world(h, -U, V)}};
      const vec4 w = G.well(i, *pit);
      minus(v, {RoomGraph::world(h, w.x, w.z), RoomGraph::world(h, w.y, w.z), RoomGraph::world(h, w.y, w.w), RoomGraph::world(h, w.x, w.w)});
      for (auto &s : v) flat(s, [&](vec2) { return h.y; }, 1, look.floor);
      auto slab = [&](float a, float b, float v0, float v1) {
        if (b - a > .02f && v1 - v0 > .02f) box(o, u, a, b, v0, v1, h.y - .38f, h.y, SF_CONCRETE);
      };
      slab(-h.hl, w.x, -h.hw, h.hw), slab(w.y, h.hl, -h.hw, h.hw), slab(w.x, w.y, -h.hw, w.z), slab(w.x, w.y, w.w, h.hw);
      const Finish iron = S(0x3f6152, M_METAL, .45f, 0, .3f);
      const float open_ = pit->d.x;  // where one steps out of it there is no rail
      auto rail_ = [&](vec3 a, vec3 b) {
        d.m.st = iron;
        for (float y : {.12f, .55f, 1.02f}) d.m.tube({a + vec3{0, y, 0}, b + vec3{0, y, 0}}, y > 1 ? .026f : .016f, 6);
        const int n = std::max(1, (int)(len(b - a) / 1.2f));
        for (int j = 0; j <= n; j++) d.m.cyl(lerp(a, b, (float)j / n), lerp(a, b, (float)j / n) + vec3{0, 1.04f, 0}, .022f, .022f, 7, true);
        d.hard({std::min(a.x, b.x) - .03f, 0, std::min(a.z, b.z) - .03f}, {std::max(a.x, b.x) + .03f, 1.04f, std::max(a.z, b.z) + .03f}, SF_METAL, true);
      };
      if (w.z > -V + .3f) rail_({w.x, 0, w.z - .04f}, {w.y, 0, w.z - .04f});
      if (w.w < V - .3f) rail_({w.x, 0, w.w + .04f}, {w.y, 0, w.w + .04f});
      if (const float x = open_ > 0 ? w.x - .04f : w.y + .04f; fabsf(x) < U - .3f) rail_({x, 0, w.z}, {x, 0, w.w});
    }
    const bool dressed = look.row && !h.kind;  // a row in the table says how; halls on the street keep their plain ceilings
    piers.clear();
    if (dressed && look.has('E'))
      for (auto &t : plan.thing)
        if (t.what == 'd') piers.push_back({t.at, t.len, .32f});
    if (dressed) ceiling(d, U, V);
    else d.deck(-U, U, -V, V, H, ceil_, -1);
    box(o, u, -h.hl, h.hl, -h.hw, h.hw, h.y + H, h.y + H + .28f, SF_BRICK);
    // walls with the holes where ways end
    for (int w = 0; w < 4; w++) {
      const vec2 n = RoomGraph::outOf(w);
      const float L = w < 2 ? V : U, D = w < 2 ? U : V;
      std::vector<const RoomGraph::Door *> hole;
      for (auto &q : G.door[i])
        if (q.wall == w) hole.push_back(&q);
      std::sort(hole.begin(), hole.end(), [](auto *a, auto *b) { return a->at < b->at; });
      auto P = [&](float t, float y, float in = 0) { return w < 2 ? vec3{n.x * (D - in), y, t} : vec3{t, y, n.y * (D - in)}; };
      const vec3 to{-n.x, 0, -n.y};
      auto stretch = [&](float a, float b) {
        if (b - a < .005f) return;
        d.face(P(a, -LAP), P(b, -LAP), P(b, H + LAP), P(a, H + LAP), to, look.tile);
        auto band = [&](float y0, float y1, Finish f) { d.face(P(a, y0, .010f), P(b, y0, .010f), P(b, y1, .010f), P(a, y1, .010f), to, f); };
        band(0, .16f, look.row ? look.skirt : S(0x5a5650, M_PLAIN, .5f));
        if (!look.row) band(.92f, 1.04f, look.frieze), band(1.07f, 1.10f, look.line);
        else if (look.patterned()) {
          const int n_ = std::max(1, (int)roundf((b - a) / 1.2f));
          for (int j = 0; j < n_; j++) {
            const vec3 p = P(lerp(a, b, (float)j / n_), .92f, .010f), q = P(lerp(a, b, (j + 1.f) / n_), .92f, .010f);
            const bool turn = dot(cross(q - p, vec3{0, 1, 0}), to) < 0;
            d.m.st = S(0xffffff, M_SIGN, .3f);
            d.m.quadUV(turn ? q : p, turn ? p : q, (turn ? p : q) + vec3{0, .15f, 0}, (turn ? q : p) + vec3{0, .15f, 0}, look.pattern());
          }
        } else band(.92f, 1.07f, look.frieze);
        const vec3 p = P(a, -.3f), q = P(b, H + .1f, -RoomGraph::HWALL);
        d.hard(p, q, SF_BRICK);
      };
      float from = -L;
      for (auto *q : hole) {
        stretch(from, q->at - q->hw);
        from = q->at + q->hw;
        if (q->mouth >= 0) {  // a door to the street
          d.face(P(q->at - q->hw, 2.3f), P(from, 2.3f), P(from, H), P(q->at - q->hw, H), to, look.tile);
          d.hard(P(q->at - q->hw, 2.3f), P(from, H, -RoomGraph::HWALL), SF_BRICK);
          continue;
        }
        const auto x = across(q->w, (q->at - q->hw - q->mid) * q->k, (q->at + q->hw - q->mid) * q->k);
        for (size_t j = 0; j + 1 < x.size(); j++) {  // over the vault of the way
          const float a = q->mid + x[j] / q->k, b = q->mid + x[j + 1] / q->k;
          d.face(P(a, shell(q->w - fabsf(x[j]))), P(b, shell(q->w - fabsf(x[j + 1]))), P(b, H + LAP), P(a, H + LAP), to, look.tile);
        }
        for (float s : {-1.f, 1.f}) {  // a frame in the colour of the line round it
          const float a = q->at + s * q->hw, b = q->at + s * (q->hw + .09f);
          d.face(P(a, 0, .014f), P(b, 0, .014f), P(b, 1.9f, .014f), P(a, 1.9f, .014f), to, look.frieze);
        }
      }
      stretch(from, L);
      for (auto *q : hole) {  // over every door where it leads
        if (q->way < 0) continue;
        const int at = [&] {
          const auto &s = G.net[group].spot;
          for (int j = 0; j < (int)s.size(); j++)
            if (s[j].hall == i && s[j].way == q->way && s[j].door == (int)(q - &G.door[i][0])) return j;
          return -1;
        }();
        const auto &net = G.net[group];
        std::vector<Item> it;
        for (auto &t : beyond(at, [&](const RoomGraph::Step &s) { return s.hall < 0; })) {
          bool used = false;  // does anybody in the hall go through this door to get there?
          for (size_t g = 0; g < net.goal.size() && !used; g++) {
            const RoomGraph::Spot &z = net.spot[net.goal[g]];
            if (t.mouth >= 0 ? z.mouth != t.mouth : z.stn != t.stn) continue;
            for (int j = 0; j < (int)net.spot.size() && !used; j++)
              if (j != at && net.spot[j].hall == i && net.next[g][j] >= 0) used = net.out[j][net.next[g][j]].to == at;
          }
          if (used) it.push_back(t);
        }
        std::vector<Row> rows{{2, it}};
        order(rows);
        const size_t l = std::count_if(it.begin(), it.end(), [](const Item &t) { return t.line >= 0; }), x_ = it.size() - l, n_ = rows[0].brief ? 1 : (l > 2 ? 1 : l) + (x_ > 2 ? 1 : x_);
        const float tall = n_ > 1 ? .20f : .26f;
        const float hem = !look.row || h.kind ? .14f : drop();
        const bool ribs = look.row && look.row->top == HT_RIBS, duct = ribs && w > 1 && n.y * (group & 1 ? 1.f : -1.f) > 0;  // deep beams; on one side a duct along the wall: there it hangs before that
        const vec3 c = P(q->at, std::min(2.42f, H - hem - n_ * tall * .56f - .04f), duct ? .70f : .03f);
        const vec3 W = xform(d.m.X, c), f = xdir(d.m.X, to);
        board(W, {f.x, f.z}, rows, q->hw * 2 + 1.1f, false, tall, 0, true);
      }
    }
    if (pit) {  // a board over the stairs that come up through the floor
      const auto &s = G.net[group].spot;
      for (int j = 0; j < (int)s.size(); j++)
        if (s[j].hall == i && s[j].way == pit->way) {
          const vec2 c = RoomGraph::world(h, pit->p.x + pit->d.x * .15f, pit->p.y + pit->d.y * .15f), f = u * pit->d.x + RoomGraph::right(u) * pit->d.y;
          std::vector<Item> it;
          for (auto &q : beyond(j, [&](const RoomGraph::Step &t) { return t.hall < 0; }))
            if (q.line >= 0) it.push_back(q);
          board({c.x, h.y + H - .55f, c.y}, f, {{3, it}}, 2.6f, true, .24f);
        }
    }
    if (h.kind) shell(i, d);
    // ceiling: beams, and light strips between them
    if (!dressed) {
    const int nb = std::max(2, (int)roundf(U * 2 / 3.9f));
    for (int j = 0; j <= nb; j++) {
      const float x = lerp(-U + .11f, U - .11f, (float)j / nb);
      d.block({x - .11f, H - .13f, -V}, {x + .11f, H, V}, beam, 8);
    }
    for (float v : {-V * .33f, V * .33f}) d.block({-U, H - .10f, v - .08f}, {U, H, v + .08f}, beam, 8);
    for (int j = 0; j < nb; j++)
      for (int l = -1; l < 2; l++) {
        const float x = lerp(-U, U, (j + .5f) / nb), v = l * V * .66f;
        d.block({x - .75f, H - .10f, v - .15f}, {x + .75f, H - .02f, v + .15f}, S(0xf2f2ee, M_PLAIN, .5f), 8);
        d.m.st = S(0xffffff, M_GLOW, .4f, .12f);
        d.m.box({x, H - .105f, v}, {.70f, .006f, .11f}, 8);
      }
    }
    for (int j = 0; j < (h.hl > 5 ? 2 : 1); j++)
      for (float v : {-V * .5f, V * .5f}) d.lamp({h.hl > 5 ? (j ? .5f : -.5f) * U : 0, H - .6f, v}, NEON * look.light * .95f, 9.5f);
    // a border on the floor
    if (look.row) {
      const vec4 w = pit ? G.well(i, *pit) : vec4{};
      field(d, U, V, G.inner(i) ? 0 : GATE_, pit ? &w : nullptr, plan);
    } else for (float s : {-1.f, 1.f}) {
      d.deck(-U + .5f, U - .5f, s * (V - .72f), s * (V - .58f), .004f, dark), d.deck(-U + .7f, U - .7f, s * (V - .84f), s * (V - .78f), .004f, look.line);
      d.deck(s * (U - .72f), s * (U - .58f), -V + .72f, V - .72f, .004f, dark), d.deck(s * (U - .84f), s * (U - .78f), -V + .84f, V - .84f, .004f, look.line);
    }
    // the gates
    const RoomGraph::Gates g = G.gates(i);
    float office = 0;
    int side_ = 0;
    for (auto &t : plan.thing)
      if (t.what == 'o' && t.wall < 0) office = t.len, side_ = t.kind;
    if (!G.inner(i)) {
      Dig e = d;
      cabinets(e, GATE_, g.pitch, g.from, g.n, 0, !look.row);
      if (look.row) gateArt(e, GATE_, g.pitch, g.from, g.n);
      if (look.has('X') || look.has('I')) {
        std::vector<float> lane;
        for (int j = 0; j < g.n; j++) lane.push_back(g.lane(j));
        overGates(e, GATE_, lane, U, V);
      }
      const float fence = look.has('g') ? 2.20f : 1.34f;  // glass beside them, in one place up to over the heads
      const Finish steel = S(0xb4b8ba, M_METAL, .35f, 0, .6f);
      const RoomGraph::Aside &by = G.aside[i];
      if (by.s) {  // the walk past them, behind glass: along it, and across its end towards the street
        const float v = by.s * (V - by.W);
        auto pane = [&](vec3 a, vec3 b) {
          const vec3 lo{std::min(a.x, b.x), 0, std::min(a.z, b.z)}, hi{std::max(a.x, b.x), 0, std::max(a.z, b.z)};
          d.block(lo + vec3{-.03f, 1.90f, -.03f}, hi + vec3{.03f, 1.96f, .03f}, steel), d.block(lo + vec3{-.02f, .06f, -.02f}, hi + vec3{.02f, .12f, .02f}, steel);
          const int c = std::max(1, (int)(len(b - a) / 1.3f));
          for (int j = 0; j <= c; j++) {
            const vec3 p = lerp(a, b, (float)j / c);
            d.block(p + vec3{-.025f, 0, -.025f}, p + vec3{.025f, 1.94f, .025f}, steel);
          }
          d.g.st = S(0xb8ccca, M_PANE, .1f, 0, .05f);
          d.g.bbox(lo + vec3{-.008f, .12f, -.008f}, hi + vec3{.008f, 1.90f, .008f}, 4 | 8);
          d.hard(lo + vec3{-.05f, 0, -.05f}, hi + vec3{.05f, 1.96f, .05f}, SF_METAL, true);
        };
        pane({GATE_, 0, v}, {by.to, 0, v}), pane({by.to, 0, v}, {by.to, 0, by.s * V});
      }
      for (float s : {-1.f, 1.f}) {
        const float a_ = s * g.mid + (g.n - 1) * .6f + g.pitch * .5f + .13f, b = by.s * s > 0 ? V - by.W : side_ == (int)s ? V - office : V;
        if (b - a_ < .06f) continue;
        const float a = look.row && (side_ ? side_ != (int)s : s > 0) ? wayOut(e, GATE_, s, a_, b) : a_;
        d.block({GATE_ - .03f, fence - .06f, s * a}, {GATE_ + .03f, fence, s * b}, steel);
        d.block({GATE_ - .02f, .06f, s * a}, {GATE_ + .02f, .12f, s * b}, steel);
        const int c = std::max(1, (int)((b - a) / 1.3f));
        for (int j = 0; j <= c; j++) d.block({GATE_ - .025f, 0, s * lerp(a, b, (float)j / c) - .025f}, {GATE_ + .025f, fence - .02f, s * lerp(a, b, (float)j / c) + .025f}, steel);
        if (look.row && !look.has('g')) {
          d.m.st = S(0xffffff, M_SIGN, .7f);
          for (int j = 0; j < c; j++) d.m.quadUV({GATE_, .12f, s * lerp(a, b, (float)j / c)}, {GATE_, .12f, s * lerp(a, b, (j + 1.f) / c)}, {GATE_, fence - .06f, s * lerp(a, b, (j + 1.f) / c)}, {GATE_, fence - .06f, s * lerp(a, b, (float)j / c)}, RoomArt::reeds);
        } else {
          d.g.st = S(0xb8ccca, M_PANE, .1f, 0, .05f);
          d.g.bbox({GATE_ - .008f, .12f, std::min(s * a, s * b)}, {GATE_ + .008f, fence - .06f, std::max(s * a, s * b)}, 4 | 8);
        }
        d.hard({GATE_ - .05f, 0, s * a}, {GATE_ + .05f, fence, s * b}, SF_METAL, true);
      }
    }
    if (!G.inner(i)) {  // over the gates: the lines for who comes from the street, the way out for who comes from the trains
      const vec2 c = RoomGraph::world(h, GATE_, g.mid), by = RoomGraph::right(u) * (look.row ? 1.25f : clampf(V - 1.9f, 0, 1.25f));  // side by side: one hides the name on the back of the other otherwise
      for (bool trains : {true, false}) {
        const float f = trains ? 1.f : -1.f;
        const auto rows = past(i, c, u * -f, trains);
        if (rows.empty()) continue;  // behind these gates everything is still shut (Concorde, the hall of line 12)
        const float hem = look.row ? drop() : .10f, tall = std::min(rows.size() > 2 ? .19f : .26f, (H - hem - 1.85f) / (rows.size() * 1.12f));  // below what hangs from the ceiling, and still over the heads
        board({c.x + (u.x * .05f + by.x) * f, h.y + H - std::max(.36f, hem + .02f + rows.size() * tall * .56f), c.y + (u.y * .05f + by.y) * f}, u * f, rows, 3.4f, true, tall);
      }
    }
    hung = 0;
    for (auto &t : plan.thing) {
      const size_t n = k.lights.size();
      thing(h, i, t);
      if (look.row && t.what == 's' && k.lights.size() > n + 1) k.lights.resize(n + 1);  // one lamp a stall: with three of them in a hall every one more is felt in the time a picture takes
    }
  }
  int hung = 0;  // posters in this hall so far
  void thing(const RoomHallRow &h, int i, const HallPlan::Thing &t) {
    const float U = h.hl - RoomGraph::HWALL, V = h.hw - RoomGraph::HWALL;
    if (t.wall == -2) {  // free on the floor
      Dig e = frame(RoomGraph::world(h, t.at, t.len), h.y, h.yaw);
      if (t.what != 'x') RoomPieces::thing(h, i, t, e);
      return;
    }
    const vec2 n = t.wall < 0 ? vec2{0, 0} : RoomGraph::outOf(t.wall);
    // its own frame: x along the wall to the right of who looks at it, z out of the wall towards him
    const vec2 at = t.wall < 0 ? vec2{t.at, t.kind * (V - t.len * .5f)} : t.wall < 2 ? vec2{n.x * U, t.at} : vec2{t.at, n.y * V}, W = RoomGraph::world(h, at.x, at.y);
    const float out = h.yaw + (t.wall < 0 ? 0 : atan2f(-n.y, -n.x));
    Dig e = frame(W, h.y, out - PI * .5f);
    const Finish steel = S(0xb4b8ba, M_METAL, .35f, 0, .6f), blue = S(0x24344e, M_PLAIN, .4f), dark = S(0x2c2f33, M_METAL, .4f, 0, .4f);
    if (look.row && RoomPieces::thing(h, i, t, e)) return;
    switch (t.what) {
      case 'o': {  // the ticket office: a counter behind glass, light inside, a clerk (see Riders)
        const float L = t.len * .5f, z0 = t.wall < 0 ? -.95f : 0, z1 = t.wall < 0 ? .95f : t.deep, top = 2.45f;
        const Finish body = S(0xe6dfcc, M_PLAIN, .45f), pale = S(0xe9e4d6, M_PLAIN, .6f), wood = S(0x9a6c40, M_WOOD, .5f, 0, 1);
        e.block({-L, 0, z1 - .08f}, {L, .98f, z1}, body, 4);
        e.block({-L - .005f, .16f, z1 - .1f}, {L + .005f, .34f, z1 + .006f}, look.frieze), e.block({-L - .005f, .38f, z1 - .1f}, {L + .005f, .41f, z1 + .006f}, look.line), e.block({-L, 0, z1 - .1f}, {L, .1f, z1 + .012f}, dark);
        e.block({-L, .98f, z1 - .30f}, {L, 1.03f, z1 + .16f}, S(0xe9e2d0, M_STONE, .3f));
        e.block({-L, 2.05f, z1 - .08f}, {L, top, z1}, body);
        for (float s : {-1.f, 1.f}) {
          e.block({s * L, 0, z0}, {s * (L - .07f), top, z1}, body);
          e.block({s * (L - .03f), .98f, z1 - .06f}, {s * (L - .12f), 2.05f, z1 - .02f}, steel);
        }
        e.block({-.03f, .98f, z1 - .06f}, {.03f, 2.05f, z1 - .02f}, steel);
        e.block({-L, top, z0}, {L, top + .05f, z1 + .05f}, dark);
        if (t.wall < 0) e.block({-L, 0, z0}, {L, top, z0 + .07f}, body), e.block({-L - .005f, .92f, z0 - .006f}, {L + .005f, 1.04f, z0 + .1f}, look.frieze);  // its back, towards the trains
        e.deck(-L + .07f, L - .07f, z0 + .07f, z1 - .08f, .01f, pale);
        e.along(-L + .07f, L - .07f, z0 + .075f, 0, top, 1, pale);
        for (float s : {-1.f, 1.f}) e.across(z0 + .07f, z1 - .08f, s * (L - .072f), 0, top, -s, pale);
        for (int j = 0; j < 3; j++) e.block({-L + .2f, 1.1f + j * .4f, z0 + .08f}, {L - .2f, 1.13f + j * .4f, z0 + .32f}, wood);
        Rng r(i * 31 + 7);
        for (int j = 0; j < 14; j++) {  // folders and boxes on the shelves
          const float x = r.r(-L + .3f, L - .3f), y = 1.13f + r.i(3) * .4f;
          e.block({x - .05f - r.f() * .06f, y, z0 + .1f}, {x + .05f, y + r.r(.16f, .32f), z0 + .3f}, S(Kit::hex(vec3{r.r(.2f, .7f), r.r(.2f, .6f), r.r(.2f, .5f)}), M_PLAIN, .6f));
        }
        e.block({-L * .5f - .26f, 1.03f, z1 - .55f}, {-L * .5f + .16f, 1.38f, z1 - .33f}, dark);  // the till
        e.m.st = S(0x9fd0ff, M_GLOW, .4f, .05f);
        e.m.bbox({-L * .5f - .23f, 1.07f, z1 - .56f}, {-L * .5f + .13f, 1.35f, z1 - .552f});
        e.g.st = S(0xb8ccca, M_PANE, .1f, 0, .05f);
        e.g.bbox({-L + .12f, 1.16f, z1 - .045f}, {L - .12f, 2.05f, z1 - .035f}, 4 | 8);
        e.m.st = S(0xffffff, M_GLOW, .4f, .14f);
        e.m.bbox({-L + .3f, top - .05f, -.1f}, {L - .3f, top - .03f, .1f});
        e.lamp({0, 2.0f, z1 - .9f}, NEON * .7f, 4);
        e.sign({0, 2.25f, z1 + .012f}, 1.9f, .30f, {0, 0, 1}, RoomSigns::tickets, .12f);
        e.hard({-L, 0, z0}, {L, top, z1 + .1f}, SF_METAL);
        break;
      }
      case 'm':
        e.both({-.42f, 0, .02f}, {.42f, 1.9f, .60f}, blue, SF_METAL);
        e.sign({0, 1.15f, .612f}, .78f, 1.3f, {0, 0, 1}, MetroSigns::tick, .04f);
        break;
      case 'n':
        e.block({-.80f, .72f, 0}, {.80f, 2.30f, .03f}, dark);
        e.sign({0, 1.51f, .04f}, 1.5f, 1.5f, {0, 0, 1}, MetroSigns::plan, .03f);
        break;
      case 'w': {
        e.block({-2.68f, .50f, 0}, {2.68f, 2.08f, .03f}, dark);
        const bool old = false;  // the picture over the block party hung there
        if (t.kind == 9) {
          e.block({-2.75f, .36f, 0}, {2.75f, 2.37f, .045f}, dark), e.sign({0, 1.365f, .05f}, 5.4f, 1.98f, {0, 0, 1}, RoomArt::splinters, .05f);
          e.block({-2.5f, 0, .10f}, {2.5f, .10f, .24f}, dark), e.deck(-2.45f, 2.45f, .12f, .22f, .102f, S(0xfff0d8, M_GLOW, .4f, .12f));
          e.lamp({0, .7f, 1.0f}, NEON * .5f, 4);
          break;
        }
        e.sign({0, 1.29f, .04f}, 5.2f, 1.46f, {0, 0, 1}, old ? Kit::tMural : MetroSigns::wallArt[t.kind % 3], .03f);
        break;
      }
      case 'b':
        e.both({-1.2f, .40f, .06f}, {1.2f, .46f, .50f}, S(0x9a6c40, M_WOOD, .5f, 0, 1), SF_WOOD, true);
        for (float x : {-.9f, 0.f, .9f}) e.block({x - .03f, 0, .10f}, {x + .03f, .40f, .45f}, S(0x2a2c30, M_METAL, .4f));
        // fallthrough: a poster over it
      case 'p': {
        const vec2 q = W;
        const vec2 f = RoomGraph::dirOf(out);
        if (t.kind & 1) framed(q, f, h.y + 1.52f, 2.0f, 1.5f, Posters::wideAt(i + 3000, hung++), .12f);
        else
          for (float s : {-.55f, .55f}) framed(q + RoomGraph::right(f) * s, f, h.y + 1.52f, .98f, 1.47f, Posters::uprightAt(i + 3000, hung++), .12f);
        break;
      }
      case 's': {  // the shops think of a hall 14 m wide with its floor 4.6 m under the frame
        const vec2 c = RoomGraph::world(h, at.x + n.x * -Dug::HALL_V, at.y + n.y * -Dug::HALL_V);
        // along the wall u grows to the right of who looks from the wall into the hall
        Dig s = frame(c, h.y - Dug::HALL, out - PI * .5f);
        hallShop(s, gMetro.stn[h.stn], {0, -1, t.kind, -t.len * .5f, t.len * .5f});
        break;
      }
      case 'k': {
        const vec2 c = RoomGraph::world(h, at.x + n.x * -Dug::HALL_V, at.y + n.y * -Dug::HALL_V);
        Dig s = frame(c, h.y - Dug::HALL, out - PI * .5f);
        hallKeys(s, 1, -1, 0);
        break;
      }
    }
  }
  void shell(int i, Dig &d) {  // the outside of a hall that stands on the street
    const RoomHallRow &h = ROOM_HALL[i];
    const float H = h.kind == 1 ? h.head : 3.9f;
    const Finish stone = S(0xc4b89e, M_STONE, .85f, 0, .5f), dark = S(0x3c423f, M_METAL, .5f, 0, .3f);
    for (int w = 0; w < 4; w++) {
      const vec2 n = RoomGraph::outOf(w);
      const float L = w < 2 ? h.hw : h.hl, D = w < 2 ? h.hl : h.hw;
      auto P = [&](float t, float y, float more = 0) { return w < 2 ? vec3{n.x * (D + more), y, t} : vec3{t, y, n.y * (D + more)}; };
      const vec3 to{n.x, 0, n.y};
      std::vector<Span> v{{-L, L}};
      for (auto &q : G.door[i])
        if (q.wall == w) {
          const float at_ = q.mouth >= 0 ? q.at : q.mid, hw = q.mouth >= 0 ? q.hw : q.w / q.k + .02f;
          std::vector<Span> o;
          for (auto &s : v) {
            if (at_ - hw > s.a) o.push_back({s.a, std::min(s.b, at_ - hw)});
            if (at_ + hw < s.b) o.push_back({std::max(s.a, at_ + hw), s.b});
          }
          v.swap(o);
          if (q.mouth < 0) {  // a way that comes down from the platforms goes on through this wall: only what is under and over it is left
            d.face(P(at_ - hw, -.9f), P(at_ + hw, -.9f), P(at_ + hw, -.02f), P(at_ - hw, -.02f), to, stone);
            const auto x = across(q.w, -q.w, q.w);
            for (size_t j = 0; j + 1 < x.size(); j++) {
              const float a = at_ + x[j] * (hw / q.w), b = at_ + x[j + 1] * (hw / q.w), ya = this->shell(q.w - fabsf(x[j])) + .02f, yb = this->shell(q.w - fabsf(x[j + 1])) + .02f;
              if (H > std::max(ya, yb)) d.face(P(a, ya), P(b, yb), P(b, H), P(a, H), to, stone);
            }
            continue;
          }
          d.face(P(q.at - q.hw, 2.3f), P(q.at + q.hw, 2.3f), P(q.at + q.hw, H), P(q.at - q.hw, H), to, stone);
          for (float s : {-1.f, 1.f}) d.face(P(q.at + s * q.hw, 0), P(q.at + s * q.hw, 0, -RoomGraph::HWALL), P(q.at + s * q.hw, 2.3f, -RoomGraph::HWALL), P(q.at + s * q.hw, 2.3f), w < 2 ? vec3{0, 0, -s} : vec3{-s, 0, 0}, stone);
          d.face(P(q.at - q.hw, 2.3f), P(q.at + q.hw, 2.3f), P(q.at + q.hw, 2.3f, -RoomGraph::HWALL), P(q.at - q.hw, 2.3f, -RoomGraph::HWALL), {0, -1, 0}, stone);
        }
      for (auto &s : v) d.face(P(s.a, -.9f), P(s.b, -.9f), P(s.b, H), P(s.a, H), to, stone);
      auto band = [&](float a, float b, float y, Finish f) { d.face(P(a < .01f - L ? a - .06f : a, y, .06f), P(b > L - .01f ? b + .06f : b, y, .06f), P(b > L - .01f ? b + .06f : b, y + .25f, .06f), P(a < .01f - L ? a - .06f : a, y + .25f, .06f), to, f); };
      band(-L, L, H - .25f, dark);
      for (auto &s : v) band(s.a, s.b, 0, S(0xa89c84, M_STONE, .85f, 0, .5f));  // the foot of the wall ends at its doors
    }
    if (const MetroStation &s = gMetro.stn[h.stn]; h.kind == 1 && fabsf(MetroMap::local(s, h.x, h.z).x) > s.half + h.hl - 1)  // it reaches out from under the platforms: from the trains and the hill one looks down on it
      d.deck(-h.hl, h.hl, -h.hw, h.hw, H - .02f, S(0x6a6d70, M_METAL, .75f, 0, .3f));
    if (h.kind == 2) {  // a flat roof with a rim
      d.deck(-h.hl - .3f, h.hl + .3f, -h.hw - .3f, h.hw + .3f, H, S(0x6a6d70, M_METAL, .6f, 0, .3f));
      d.block({-h.hl - .35f, H - .22f, -h.hw - .35f}, {h.hl + .35f, H - .01f, h.hw + .35f}, dark);
    }
  }

  // ---- an opening ----
  void mouthOf(int i) {
    const RoomMouthRow &q = ROOM_MOUTH[i];
    if (q.kind) return doorOf(i);
    if (!G.mouth[i]) return shutOf(i);
    const float top = q.y + CURB, A = 2.9f, W = 1.1f, F = A - q.run, y1 = 0;  // from here on heights count from the pavement where one steps out
    const float foot = q.floor - top, sl = -foot / q.run, lip = -A, under = -.50f;
    const vec2 o{q.x, q.z};
    Dig d = frame(o, top, q.yaw);
    const Finish tile = look.tile, step = look.step, stone = S(0xb3aca0, M_STONE, .8f, 0, .3f), iron = S(0x2f4a3a, M_METAL, .45f);
    flight(d, F, A, -W, W, foot, 0, stepsFor(foot));
    auto at = [&](float u) { return -(A - u) * sl; };  // the line of the stairs
    float low = 0;  // the pavement round it may lie a little lower than its upper end
    for (int j = 0; j <= 6; j++)
      for (float v : {-1.35f, 1.35f})
        if (const vec2 p = RoomGraph::world(q, lerp(-A - .1f, A, j / 6.f), v); true) low = std::min(low, terrainY(p.x, p.y) - top);
    for (float s : {-1.f, 1.f}) {  // the side walls: down to the steps, up to the pavement, or behind the lip to the ceiling
      const vec3 to{0, 0, -s};
      d.face({F, foot - .1f, s * W}, {lip, at(lip) - .3f, s * W}, {lip, under, s * W}, {F, foot + 2.5f, s * W}, to, tile);
      d.face({lip, at(lip) - .3f, s * W}, {A, -.3f, s * W}, {A, y1, s * W}, {lip, y1, s * W}, to, tile);
      const Finish band = look.frieze;
      d.face({F, foot + 1.70f, s * (W - .008f)}, {lip, at(lip) + 1.70f, s * (W - .008f)}, {lip, at(lip) + 1.79f, s * (W - .008f)}, {F, foot + 1.79f, s * (W - .008f)}, to, band);
      const int n = 5;
      for (int j = 0; j < n; j++) {  // solid from the street down; under the pavement only as high as the stairs need
        const float a = lerp(F, lip, (float)j / n), b = lerp(F, lip, (j + 1.f) / n);
        d.hard({a, at(a) - .3f, s * W}, {b, std::min(-.1f, at(b) + 2.7f), s * (W + .28f)}, SF_BRICK);
      }
      for (int j = 0; j < n; j++) {
        const float a = lerp(lip, A, (float)j / n), b = lerp(lip, A, (j + 1.f) / n);
        d.hard({a, at(a) - .3f, s * W}, {b, low - .01f, s * (W + .28f)}, SF_BRICK);
      }
      const vec3 a{F + .1f, foot + .95f, s * (W - .07f)}, b{A - .1f, .90f, s * (W - .07f)};
      d.m.st = HALL_PIPE;
      d.m.tube({a - vec3{.3f, 0, 0}, a, b, b + vec3{.25f, 0, 0}}, .024f, 7);
      for (float f = .05f; f < 1; f += .15f) {
        const vec3 r = lerp(a, b, f);
        d.m.cyl(r, r + vec3{0, -.05f, s * .07f}, .012f, .012f, 5, false);
      }
    }
    d.face({F, foot + 2.5f, -W}, {lip, under, -W}, {lip, under, W}, {F, foot + 2.5f, W}, {0, -1, 0}, HALL_CEIL);
    d.across(-W, W, lip, under, y1, 1, tile);
    for (int j = 0; j < 4; j++) {
      const float a = lerp(F, lip, j / 4.f), b = lerp(F, lip, (j + 1) / 4.f);
      d.hard({a, lerp(foot + 2.5f, under, (j + 1) / 4.f), -W}, {b, -.18f, W}, SF_BRICK);
    }
    {
      const vec3 p{lerp(F, lip, .5f), lerp(foot + 2.5f, under, .5f) - .04f, 0};
      d.m.st = S(0xffffff, M_GLOW, .4f, .12f);
      d.m.box(p, {.45f, .02f, .09f}, 8);
      d.lamp(p - vec3{0, .45f, 0}, NEON * .85f, 7);
    }
    if (q.wider > 0) apron(q);
    street_(i, d, low);
  }
  void shutOf(int i) {  // no stairs yet: plates of steel over the place where they will be, and a gate before it
    const RoomMouthRow &q = ROOM_MOUTH[i];
    const float top = q.y + CURB, A = 2.9f, W = 1.1f;
    Dig d = frame({q.x, q.z}, top, q.yaw);
    float low = 0, high = 0;
    for (int j = 0; j <= 6; j++)
      for (float v : {-1.35f, 0.f, 1.35f})
        if (const vec2 p = RoomGraph::world(q, lerp(-A - .1f, A, j / 6.f), v); true) low = std::min(low, terrainY(p.x, p.y) - top), high = std::max(high, terrainY(p.x, p.y) - top);
    const Finish plate = S(0x7f8487, M_METAL, .5f, 0, .5f), steel = S(0xb4b8ba, M_METAL, .35f, 0, .6f);
    for (int j = 0; j < 5; j++) d.block({lerp(-A, A, j / 5.f) + .008f, low - .1f, -W}, {lerp(-A, A, (j + 1) / 5.f) - .008f, high + .055f, W}, plate, 8);
    d.hard({-A, low - .1f, -W}, {A, high + .055f, W}, SF_METAL);
    for (float s : {-1.f, 1.f}) d.block({A - .11f, 0, s * (W - .02f)}, {A - .05f, 1.05f, s * (W - .08f)}, steel, 4), sheetOf(d, {A - .08f, 0, 0}, {A - .08f, 0, s * (W - .06f)}, {1, 0, 0}, .14f, .98f, .004f, RoomArt::reeds);
    d.block({A - .10f, .98f, -W + .06f}, {A - .06f, 1.03f, W - .06f}, steel);
    d.block({A - .06f, .52f, -.62f}, {A - .03f, .80f, .62f}, S(0xf4f4f0, M_PLAIN, .4f));
    d.sign({A - .026f, .66f, 0}, 1.2f, .24f, {1, 0, 0}, RoomArt::soon, .03f);
    d.hard({A - .12f, 0, -W}, {A - .03f, 1.05f, W}, SF_METAL, true);
    street_(i, d, low);
  }
  void apron(const RoomMouthRow &q) {  // here the pavement is too narrow and was made wider: a slab with a kerb round it
    const float s = q.side > 0 ? 1.f : -1.f;
    const float v0 = s > 0 ? -1.9f : -2.8f, v1 = s > 0 ? 2.8f : 1.9f, u0 = -3.7f, u1 = 4.8f;
    std::vector<Shape> v{{RoomGraph::world(q, u0, v0), RoomGraph::world(q, u1, v0), RoomGraph::world(q, u1, v1), RoomGraph::world(q, u0, v1)}};
    minus(v, {RoomGraph::world(q, -2.9f, -1.1f), RoomGraph::world(q, 2.9f, -1.1f), RoomGraph::world(q, 2.9f, 1.1f), RoomGraph::world(q, -2.9f, 1.1f)});
    org = {0, 0};
    auto y = [&](vec2 p) { return paris().land(p.x, p.y) + CURB + .006f; };
    for (auto &s_ : v) {
      flat(s_, y, 1, S(0xa39d92, M_SIDEWALK, .88f));
      float a = 0;
      for (vec2 p : s_) a += y(p) / s_.size();
      if (s_.size() < 7) k.solidPoly(Poly(s_.begin(), s_.end()), a - .5f, a, SF_CONCRETE);
    }
    const vec2 c[4] = {{u0, v0}, {u1, v0}, {u1, v1}, {u0, v1}};
    for (int j = 0; j < 4; j++) {
      const vec2 a = RoomGraph::world(q, c[j].x, c[j].y), b = RoomGraph::world(q, c[(j + 1) & 3].x, c[(j + 1) & 3].y), n = norm(RoomGraph::right(b - a)) * -1.f;
      wall(a, b, n, y(a) - CURB - .1f, y(b) - CURB - .1f, y(a), y(b), S(0x9a948b, M_STONE, .7f, 0, .9f));
    }
  }
  void street_(int i, Dig &d, float low) {  // what stands on the pavement round the stairs
    const RoomMouthRow &q = ROOM_MOUTH[i];
    const float A = 2.9f, W = 1.1f, t = .17f;
    const Finish stone = S(0xb3aca0, M_STONE, .8f, 0, .3f), cap = S(0xc7c1b4, M_STONE, .75f, 0, .3f), iron = S(0x2f4a3a, M_METAL, .45f);
    MB &b = d.m;
    const std::vector<int> l = linesOf();
    if (const bool dressed = street(i, d, low); dressed) return overStairs(i, d);
    if ((group * 37 + 11) % 5 == 0) {  // one of the entrances of 1900
      ironEntrance(d, [&](float u, float y, float v) { return vec3{A - u, y, v}; }, 0, A * 2, -W, W, 0, RoomSigns::name[group]);
      d.block({-A - t, low - .3f, -W - t}, {-A, .02f, W + t}, stone, 4);
      for (float s : {-1.f, 1.f}) d.block({-A, low - .3f, s * W}, {A, .02f, s * (W + t)}, stone, 4);
    } else {
      // a stone parapet on three sides with an iron railing on it
      auto run = [&](vec3 p, vec3 r) {
        d.block({p.x, low - .3f, p.z}, {r.x, .42f, r.z}, stone, 4);
        d.block({std::min(p.x, r.x) - .025f, .42f, std::min(p.z, r.z) - .025f}, {std::max(p.x, r.x) + .025f, .48f, std::max(p.z, r.z) + .025f}, cap);
        d.hard({p.x, low - .3f, p.z}, {r.x, 1.02f, r.z}, SF_CONCRETE, true);
        const bool along = fabsf(r.x - p.x) > fabsf(r.z - p.z);
        const vec3 a = along ? vec3{std::min(p.x, r.x), 0, (p.z + r.z) * .5f} : vec3{(p.x + r.x) * .5f, 0, std::min(p.z, r.z)}, e = along ? vec3{1, 0, 0} : vec3{0, 0, 1};
        const float L = along ? fabsf(r.x - p.x) : fabsf(r.z - p.z);
        b.st = iron;
        for (float y : {.56f, 1.02f}) b.tube({a + vec3{0, y, 0}, a + e * L + vec3{0, y, 0}}, y > 1 ? .026f : .016f, 6);
        const int n = std::max(1, (int)(L / .145f));
        for (int j = 0; j <= n; j++) {
          const vec3 c = a + e * (L * j / n);
          const bool post = j % 10 == 0 || j == n;
          b.cyl(c + vec3{0, .46f, 0}, c + vec3{0, post ? 1.08f : 1.02f, 0}, post ? .024f : .010f, post ? .024f : .010f, post ? 7 : 4, post);
        }
      };
      run({-A - t, 0, -W - t}, {A, 0, -W});
      run({-A - t, 0, W}, {A, 0, W + t});
      run({-A - t, 0, -W}, {-A, 0, W});
      for (float s : {-1.f, 1.f}) {  // its two ends
        d.block({A - .02f, low - .3f, s * W}, {A + .26f, 1.0f, s * (W + .22f)}, stone, 4);
        d.block({A - .05f, 1.0f, s * W}, {A + .29f, 1.07f, s * (W + .25f)}, cap);
        d.hard({A - .02f, low - .3f, s * W}, {A + .26f, 1.07f, s * (W + .22f)}, SF_CONCRETE, true);
      }
      // the tall lamp that says METRO, on the side where nobody walks past
      const float s = q.side > 0 ? -1.f : 1.f;
      const vec3 p{A + .12f, 1.07f, s * (W + .11f)};
      b.st = iron;
      b.cyl(p, p + vec3{0, .35f, 0}, .10f, .07f, 12), b.cyl(p + vec3{0, .35f, 0}, p + vec3{0, 2.45f, 0}, .055f, .042f, 10), b.cyl(p + vec3{0, 2.45f, 0}, p + vec3{0, 2.51f, 0}, .13f, .13f, 12);
      b.st = S(0xfff0d2, M_GLOW, .4f, .14f);
      b.ball(p + vec3{0, 2.76f, 0}, {.26f, .26f, .26f}, 16, 10);
      const vec3 c = p + vec3{0, 1.98f, 0};
      d.block(c - vec3{.045f, .19f, .56f}, c + vec3{.045f, .19f, .56f}, S(0x7a1418, M_METAL, .4f));
      const int n = std::min(6, (int)l.size());
      d.block(c + vec3{-.03f, -.24f - .30f * ((n + 1) / 2), -.32f}, c + vec3{.03f, -.22f, .32f}, S(0xf4f4f0, M_PLAIN, .4f));
      for (float f : {-1.f, 1.f}) {
        d.sign(c + vec3{f * .05f, 0, 0}, 1.10f, .33f, {f, 0, 0}, MetroSigns::metro, .10f);
        for (int j = 0; j < n; j++) d.sign(c + vec3{f * .034f, -.38f - .30f * (j / 2), (n - (j & ~1) > 1 ? (j & 1 ? .15f : -.15f) * -f : 0)}, .27f, .27f, {f, 0, 0}, MetroSigns::disc[l[j]], .06f);
      }
      d.hard(p - vec3{.08f, 0, .08f}, p + vec3{.08f, 2.4f, .08f}, SF_METAL, true);
      k.lights.push_back({xform(b.X, p + vec3{0, 2.5f, 0}), vec3{1.5f, 1.25f, .85f}, 9, {0, 0, 0}, 0});
    }
    // name and lines on the back and on both sides, and which exit this is
    auto name = [&](vec3 c, vec3 to, float most) {
      const vec3 r = cross({0, 1, 0}, to);
      const float s = std::min(1.f, most / (1.86f + l.size() * .24f)), w = 1.7f * s, D = .24f * s, W_ = w + l.size() * D + .08f;
      const vec3 a = c - r * (W_ * .5f + .04f) - vec3{0, .16f * s, 0}, e = c + r * (W_ * .5f + .04f) + vec3{0, .16f * s, 0};
      d.block(a - to * .02f, e + to * .004f, S(RoomSigns::BLUE, M_PLAIN, .4f));
      d.sign(c + to * .007f, W_ + .08f, .32f * s, to, RoomSigns::plain(), .03f);
      d.sign(c - r * (W_ * .5f - w * .5f) + to * .010f, w, w * 60 / 400, to, RoomSigns::name[group], .03f);
      for (size_t j = 0; j < l.size(); j++) d.sign(c + r * (-W_ * .5f + w + .08f + D * (j + .5f)) + to * .010f, D * .92f, D * .92f, to, MetroSigns::disc[l[j]], .03f);
    };
    const bool old = (group * 37 + 11) % 5 == 0;
    name({-A - t - .035f, .76f, 0}, {-1, 0, 0}, 2.3f);
    for (float s : {-1.f, 1.f}) name({-.6f, old ? 1.35f : .76f, s * (W + t + .035f)}, {0, 0, s}, 4);
    overStairs(i, d);
  }
  void overStairs(int i, Dig &d) {
    if (!G.mouth[i]) return;
    const RoomMouthRow &q = ROOM_MOUTH[i];
    const float A = 2.9f;
    if (look.row)  // round lamps in the lintel
      for (int j = 0; j < 4; j++) {
        const float v = (j - 1.5f) * .5f;
        d.m.st = S(0xfff3dc, M_GLOW, .4f, .14f);
        for (int n = 1; n < 7; n++) {
          auto c = [&](int k_) { return vec3{-A + .006f, -.455f + cosf(TAU * k_ / 8) * .036f, v + sinf(TAU * k_ / 8) * .036f}; };
          d.face(c(0), c(n), c(n + 1), c(0), {1, 0, 0}, d.m.st);
        }
      }
    if (q.no > 0 && RoomSigns::name[group].z > 0) {  // over the lip, for who goes down: the station, as the name of the exit there reads like that of another one ("3 Pere Lachaise" at Gambetta)
      d.block({-A + .0f, -.40f, -1.0f}, {-A + .03f, -.08f, 1.0f}, S(RoomSigns::BLUE, M_PLAIN, .4f));
      d.sign({-A + .033f, -.24f, 0}, 2, .32f, {1, 0, 0}, RoomSigns::plain(), .04f);
      d.sign({-A + .036f, -.24f, 0}, 1.9f, .285f, {1, 0, 0}, RoomSigns::name[group], .04f);
    }
  }
  void doorOf(int i) {  // a door of a hall on the street
    const RoomMouthRow &q = ROOM_MOUTH[i];
    const float fl = q.floor;
    Dig d = frame({q.x, q.z}, fl, q.yaw);
    const Finish iron = S(0x2f4a3a, M_METAL, .45f);
    d.deck(-.3f, .02f, -.95f, .95f, .004f, look.floor);
    d.hard({-.3f, -.4f, -.95f}, {.05f, 0, .95f}, SF_CONCRETE);
    if (const DoorSteps t(q); t.n) {  // a step or two down or up to the pavement
      if (t.g > 0) {
        d.flight(.05f, t.end, -.95f, .95f, 0, t.g, t.n, look.step, HALL_NOSE);
        for (float s : {-1.f, 1.f}) {  // up through the land: what one sees of it on either side
          auto y = [&](float u) {
            const vec2 p = RoomGraph::world(q, u, s * .95f);
            return std::max(0.f, terrainY(p.x, p.y) - fl) + .01f;
          };
          d.face({-.2f, -.1f, s * .95f}, {t.end, -.1f, s * .95f}, {t.end, y(t.end), s * .95f}, {-.2f, y(0), s * .95f}, {0, 0, -s}, S(0xb3aca0, M_STONE, .8f, 0, .3f));
        }
      } else d.flight(t.end, .05f, -.95f, .95f, t.g, 0, t.n, look.step, HALL_NOSE);
    }
    for (float s : {-1.f, 1.f}) {  // two leaves that stand open
      d.both({-1.0f, 0, s * .97f}, {-.12f, 2.2f, s * 1.02f}, iron, SF_METAL, true);
      d.block({.0f, 0, s * .95f}, {.06f, 2.36f, s * 1.05f}, iron);
    }
    d.block({.0f, 2.28f, -1.05f}, {.08f, 2.40f, 1.05f}, iron);
    d.block({.02f, 2.46f, -.62f}, {.10f, 2.84f, .62f}, S(0x7a1418, M_METAL, .4f));
    d.sign({.106f, 2.65f, 0}, 1.10f, .33f, {1, 0, 0}, MetroSigns::metro, .10f);
    d.block({.02f, 2.86f, -1.0f}, {.06f, 3.18f, 1.0f}, S(RoomSigns::BLUE, M_PLAIN, .4f));
    d.sign({.066f, 3.02f, 0}, 1.9f, .285f, {1, 0, 0}, RoomSigns::name[group], .05f);
    d.lamp({.7f, 2.5f, 0}, vec3{1.3f, 1.1f, .8f}, 7);
  }
  // From afar: only the parapet, or the house.
  void far_(int kind, int i) {
    if (kind == 21) return outside(i);
    if (kind == 20) {
      const RoomHallRow &h = ROOM_HALL[i];
      Dig d = frame({h.x, h.z}, h.y, h.yaw);
      if (h.kind) d.block({-h.hl, -.9f, -h.hw}, {h.hl, h.kind == 1 ? h.head : 3.9f, h.hw}, S(0xc4b89e, M_STONE, .85f, 0, .5f), 4);
      return;
    }
    const RoomMouthRow &q = ROOM_MOUTH[i];
    if (q.kind) return;
    Dig d = frame({q.x, q.z}, q.y + CURB, q.yaw);
    if (farStreet(i, d)) return;
    const Finish stone = S(0x8d8a80, M_STONE, .8f, 0, .3f), dark = S(0x26282a, M_PLAIN, .9f);
    d.block({-3.07f, -.6f, -1.27f}, {-2.9f, .75f, 1.27f}, stone, 4);
    for (float s : {-1.f, 1.f}) d.block({-2.9f, -.6f, s * 1.1f}, {2.9f, .75f, s * 1.27f}, stone, 4);
    d.face({-2.9f, -.02f, -1.1f}, {2.9f, -.02f, -1.1f}, {2.9f, -.02f, 1.1f}, {-2.9f, -.02f, 1.1f}, {0, 1, 0}, dark);
    const float s = q.side > 0 ? -1.f : 1.f;
    d.block({2.97f, .7f, s * 1.21f - .05f}, {3.07f, 3.6f, s * 1.21f + .05f}, S(0x2f4a3a, M_METAL, .45f));
    d.block({2.97f, 2.86f, s * 1.21f - .56f}, {3.07f, 3.24f, s * 1.21f + .56f}, S(0x9c1a20, M_METAL, .4f));
    d.m.st = S(0xfff0d2, M_GLOW, .4f, .14f);
    d.m.box({3.02f, 3.83f, s * 1.21f}, {.2f, .22f, .2f});
  }
};
static void metroRoom(Kit &k, const MetroPart &q, bool fine) {
  RoomBuild b(k, q.kind == 20 ? ROOM_HALL[q.a].group : q.kind == 21 ? ROOM_WAY[q.a].group : ROOM_MOUTH[q.a].group, q.kind == 20 ? q.a : -1);
  if (!fine) return b.far_(q.kind, q.a);
  if (q.kind == 20) b.hallOf(q.a);
  if (q.kind == 21) b.way(q.a);
  if (q.kind == 22) b.mouthOf(q.a);
}
#ifdef METRO_HOOKS  // see MetroMap::rooms()
static void testQuay(Kit &k, int stn) {
  const RailStnRow &s = RAIL_STN[stn];
  const RailLineRow &l = RAIL_LINE[s.line];
  MB m = k.mb();
  for (int i = l.part0; i < l.part1; i++) {
    const RailPartRow &q = RAIL_PART[i];
    if (q.kind || q.flags != stn) continue;
    const int n = (int)ceilf((q.s1 - q.s0) / 4);
    for (int j = 0; j < n; j++) {
      vec2 u, v;
      const vec2 a = RoomGraph::track(l, lerp(q.s0, q.s1, (float)j / n), &u), b = RoomGraph::track(l, lerp(q.s0, q.s1, (j + 1.f) / n), &v);
      const vec2 r = RoomGraph::right(u), r1 = RoomGraph::right(v), A = a - r * (q.gap0 * .5f), B = b - r1 * (q.gap0 * .5f);  // the middle between the tracks
      const vec2 p[4] = {A - r * 7.7f - u * (j ? 0.f : .3f), B - r1 * 7.7f + v * (j + 1 < n ? 0.f : .3f), B + r1 * 7.7f + v * (j + 1 < n ? 0.f : .3f), A + r * 7.7f - u * (j ? 0.f : .3f)};
      m.st = HALL_FLOOR;
      m.quad({p[0].x, s.y, p[0].y}, {p[3].x, s.y, p[3].y}, {p[2].x, s.y, p[2].y}, {p[1].x, s.y, p[1].y});
      k.solidPoly({p[0], p[1], p[2], p[3]}, s.y - .4f, s.y, SF_CONCRETE);
      const vec2 c = (A + B) * .5f;
      if (j % 2) k.lights.push_back({{c.x, s.y + 4, c.y}, NEON, 12, {0, 0, 0}, 0});
    }
  }
}
#endif
