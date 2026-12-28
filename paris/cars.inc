// The car kit. Included by gridlock.cpp after the older cars, whose pieces (engine, boot, axles) it uses; the rows of the models are in cars_table.inc.
//
// How a model is made. Its CarShape holds measures only: the outline from above, sections of the side at a few places of it, the lines of the roof, and what is cut
// into that skin, as outlines in the view in which it was measured: doors and windows from the side, lamps and grille from in front or from a corner.
// CarKit turns them into meshes. It lays a net of smooth surfaces over the car, fine or coarse as the distance asks, and cuts every outline through the net like a
// knife. So neighbours always share their edges, a shut line is a real gap with a lit edge on both sides, and one outline serves all distances.
//
// The frame: x ahead of the middle of the car, y up from the road, z to the right. The right half is made and mirrored; what is on one side only says so.

struct CarShape {
  typedef std::vector<vec2> Line;
  typedef std::vector<vec3> Line3;
  // ---- the skin ----
  Line plan;  // {x, z}: the widest outline from above, from the middle of the nose round the right side to the middle of the tail
  struct Rib {
    vec2 at;  // a place on the plan; the nearest one counts
    Line p;   // the section there from the underside up to where glass, bonnet or lid begin: {height, how far inside the plan}. All ribs have equally many points,
              // and a point means the same line along the car in each of them
  };
  std::vector<Rib> rib;
  std::vector<int> fold;  // points of the ribs at which the skin has an edge
  struct Arch {
    float r, y, out, wide;  // of the wheel opening: radius, height of its middle, how far its lip stands out and over what width
  } arch[2];
  struct Post {  // from there up to the edge of the roof: a line from foot to head, and `bow` times the common curve outside it
    vec3 foot, head;
    float bow;
    bool free;  // its foot is where it says; else on the upper edge of the side
  };
  std::vector<Post> post;  // from the middle of the windscreen round to the middle of the rear window
  int side0, side1;        // the posts at the front and at the rear corner of the roof
  Line bend;               // {share of the height, metres outside}: the common curve
  Line crest;              // {x, y}: the middle of the roof
  float round;             // how the roof falls to its edges: 2 like a barrel, more: flat with round edges
  Line bonnet;             // {x, y}: its middle, from the nose to the cowl
  float corner, bonnetRound;  // x at which its front edge meets its side edge; as round
  Line cowl;                  // {z, x}: its rear edge, from the middle out
  // ---- what is cut into it, in this order ----
  enum What : uint8_t {
    DOOR_F, DOOR_R, BONNET, GATE, BUMP_F, BUMP_R,  // moving parts, with a gap round them
    SEAM,    // a gap only
    ARCH,    // a wheel opening. a: how far in the wheel house goes (z)
    LAYER,   // another finish. a: how far it stands out, below 0 how far it is sunk in
    PANE,    // glass in a side window or door. a: how far it is sunk in
    SCREEN,  // the windscreen; from behind, the rear window
    LAMP,    // a hollow behind a cover: f. a: how deep
    NET,     // nothing but more corners there
  };
  enum From : uint8_t { SIDE, FRONT, BACK, TOP, CORNER_F, CORNER_B };  // the view in which the outline lies: corner: from 45 degrees
  typedef std::vector<vec4> Outline;  // {x, y, z, radius}: corners; a radius below 0: a point on a smooth curve. The coordinate that the view does not show does not matter
  struct Cut {
    What what;
    From from;
    Outline p;
    float a = 0;
    Finish f, floor, plain;  // floor: the bottom of a lamp; plain: what a lamp looks like from the distance
    int far = 1;       // the coarsest version that still has it: 0 near, 1 street, 2 far
    int lr = 0;        // 1 only on the right, -1 only on the left
    int sheets = 255;  // which of the surfaces it goes through, see CarKit::Part
    int first = 0;     // the finest version that has it: what only the coarse ones have stands in for finer things
  };
  std::vector<Cut> cut;
  static Outline side(std::initializer_list<vec3> q) {  // {x, y, radius}
    Outline o;
    for (auto &p : q) o.push_back({p.x, p.y, 0, p.z});
    return o;
  }
  static Outline front(std::initializer_list<vec3> q) {  // {z, y, radius}
    Outline o;
    for (auto &p : q) o.push_back({0, p.y, p.x, p.z});
    return o;
  }
  static Outline oval(vec3 c, float w, float h, float square = 0, vec3 across = {1, 0, 0}) {
    Outline o;
    for (int i = 0; i < 12; i++) {
      const float t = TAU * i / 12, k = powf(powf(fabsf(cosf(t)), 2 + square * 4) + powf(fabsf(sinf(t)), 2 + square * 4), -1 / (2 + square * 4));
      const vec3 p = c + across * (cosf(t) * k * w) + vec3{0, sinf(t) * k * h, 0};
      o.push_back({p.x, p.y, p.z, -1});
    }
    return o;
  }
  struct Dish {
    vec2 at, r;
    float deep;
  };  // a hollow for the fingers behind a door handle: middle and half axes seen from the side
  std::vector<Dish> dish;
  struct Bulb {
    vec3 at;  // the middle of its reflector on the skin
    vec2 r;   // half its width and height, seen from the corner
    float deep;
    int bulb;  // 0 clear, 1 orange, 2 a pale one that hardly shows before it burns
    vec2 tail;  // how far it is drawn out to a point: {to the outside, up}
  };  // reflectors, whose rims lie right behind the cover
  std::vector<Bulb> bulb;
  struct Glow {
    int lit;  // LT_*, on the right side
    From from;
    Outline p;
    unsigned col;
    float e;
  };  // what lights up: patches of the skin
  std::vector<Glow> glow;
  vec3 mirror, mirrorHalf;  // middle and half axes of the housing
  vec2 plateF, plateR;      // number plates: height, and how far they stand off the skin
  vec2 badgeF, badgeR;      // and of the ovals above them
  vec2 badge = {.040f, .027f};  // half their width and height
  vec3 aerial;              // its foot; w: none if z is over 1
  int plateOnR;             // the part the rear one is screwed to
  struct Wiper {
    From from;
    vec2 pivot, a, b;
  };  // where its axle stands and its blade lies, seen from in front or behind
  std::vector<Wiper> wiper;
  struct Bar {
    From from;
    vec2 a, b;
    float w, off;
    Finish f;
  };  // a flat bar along the skin, w: half its width; below 0 `off` is how deep it lies
  std::vector<Bar> bar;
  struct Stud {
    vec3 at, half;
    Finish f;
    What on;
  };  // a small block on top of the skin, on both sides: washer jets
  std::vector<Stud> stud;
  struct Lip {
    From from;
    Line at;            // where it leaves the skin, from the middle out
    float out, thick;   // how far it stands off, how thick it is at the skin
    Finish f, mid;      // mid: of its face in the middle, up to `to`
    float to;
    What on;            // the part it is fixed to
  };  // a spoiler
  std::vector<Lip> lip;
  vec3 exhaust;  // the end of the pipe
  std::vector<int> wheels;  // WS_*: the designs it comes with
  struct Cabin {
    vec3 helm;                  // middle of the steering wheel
    float helmR, helmTilt;      // its radius, how far it leans
    float floor, firewall;      // height of the carpet, x of the wall behind the pedals
    Line dash;                  // {x, y}: section of the dashboard from the windscreen down to the knees
    int brow;                   // the point of it that rises over the instruments
    float belt;                 // the lining is plastic below this height at the pillars, cloth above
    vec3 rear;                  // the hip of who sits on the bench
    float shelf, shelfX0, shelfX1;  // parcel shelf: height, from, to
    Finish dashF, dashLow, seat, seatMid, door, pillar, roof, carpet, strip;  // strip: a band along the dashboard, none if it is black
  } cabin;
};

struct CarKit {
  typedef std::function<vec3(float, float)> Surf;
  enum Part : uint8_t { TUB = 1, UPPER = 2, ROOF = 4, HOOD = 8, COWL = 16 };  // which of the surfaces a piece came from
  static const int MAX = 16;
  struct Piece {                                                              // a flat piece of the skin, convex
    uint8_t n = 0, sheet = 0, part = 0, near = 0;
    int16_t top = -1, by[8] = {};  // top: the last cut that gave it a finish; by: the cuts it borders on, counted from 1, below 0 if it lies outside
    float off = 0;                 // how far it stands out
    vec3 p[MAX], m[MAX];
  };
  const CarShape &c;
  const VehSpec &s;
  float tol, most, fine;  // how far the net may lie off the surface, its longest edge, how far an outline may be simplified
  std::vector<Piece> skin, whole;  // whole: before the knife, for finding places on it
  std::vector<vec3> lid;           // the edge of the bonnet as the net has it, from the middle of the nose to the middle of the cowl and beyond
  CarKit(const CarShape &shape, const VehSpec &spec, float tol_, float most_, float fine_) : c(shape), s(spec), tol(tol_), most(most_), fine(fine_) { surfaces(); }

  // ---- the surfaces ----
  static float herm(float a, float b, float ta, float tb, float u) {
    const float u2 = u * u, u3 = u2 * u;
    return a * (2 * u3 - 3 * u2 + 1) + ta * (u3 - 2 * u2 + u) + b * (3 * u2 - 2 * u3) + tb * (u3 - u2);
  }
  // A smooth curve through points, by the length of the way between them; stop[i]: an edge there, nothing smooth across it. at: 0 at the first point, 1 at the second and so on
  template <class V>
  static V curve(const std::vector<V> &p, float at, const std::vector<int> &stop = {}) {
    const int n = (int)p.size(), i = std::max(0, std::min(n - 2, (int)at));
    const float u = at - i;
    auto L = [&](int k) { return std::max(1e-5f, len(p[k + 1] - p[k])); };
    auto sharp = [&](int k) { return k <= 0 || k >= n - 1 || std::find(stop.begin(), stop.end(), k) != stop.end(); };
    auto tan = [&](int k) {  // per metre
      const V a = (p[k] - p[k ? k - 1 : 0]) * (1 / L(std::max(0, k - 1))), b = (p[std::min(n - 1, k + 1)] - p[k]) * (1 / L(std::min(n - 2, k)));
      if (sharp(k)) return k == i ? b : a;
      const float la = L(k - 1), lb = L(k);
      return (a * lb + b * la) * (1 / (la + lb));
    };
    const float h = L(i), u2 = u * u, u3 = u2 * u;
    return p[i] * (2 * u3 - 3 * u2 + 1) + tan(i) * (h * (u3 - 2 * u2 + u)) + p[i + 1] * (3 * u2 - 2 * u3) + tan(i + 1) * (h * (u3 - u2));
  }
  static float len(vec2 a) { return ::len(a); }
  static float len(vec3 a) { return ::len(a); }

  static const int N = 400;
  vec2 pl[N + 1], pn[N + 1];  // the plan in equal steps, and which way is out
  float L = 0;
  std::vector<float> ribU;
  std::vector<Tab> rowY, rowI;  // of every point of the ribs: height and depth along the plan
  std::vector<float> postU;
  float u0 = 0, u1 = 0;  // the corners of the bonnet, as places on the plan
  void surfaces() {
    std::vector<vec2> f, ends = c.plan;  // beyond both ends the plan goes on mirrored, so that nose and tail are round
    ends.insert(ends.begin(), {c.plan[1].x, -c.plan[1].y});
    ends.push_back({c.plan[c.plan.size() - 2].x, -c.plan[c.plan.size() - 2].y});
    for (size_t i = 1; i + 2 < ends.size(); i++)
      for (int k = 0; k < 24; k++) f.push_back(curve(ends, i + k / 24.f));
    f.push_back(c.plan.back());
    std::vector<float> d{0};
    for (size_t i = 1; i < f.size(); i++) d.push_back(d.back() + len(f[i] - f[i - 1]));
    L = d.back();
    size_t j = 1;
    for (int i = 0; i <= N; i++) {
      const float u = L * i / N;
      while (j + 1 < f.size() && d[j] < u) j++;
      pl[i] = f[j - 1] + (f[j] - f[j - 1]) * sat((u - d[j - 1]) / (d[j] - d[j - 1]));
    }
    for (int i = 0; i <= N; i++) {
      const vec2 t = norm((i < N ? pl[i + 1] : vec2{pl[N - 1].x, -pl[N - 1].y}) - (i ? pl[i - 1] : vec2{pl[1].x, -pl[1].y}));
      pn[i] = {t.y, -t.x};
    }
    const int K = (int)c.rib[0].p.size();
    rowY.resize(K), rowI.resize(K);
    for (auto &r : c.rib) {
      const float u = nearest(r.at, [&](float q) { return on(pl, q); });
      ribU.push_back(u);
      for (int k = 0; k < K; k++) rowY[k].push_back({u, r.p[k].x}), rowI[k].push_back({u, r.p[k].y});
    }
    for (size_t i = 0; i < c.post.size(); i++) {
      const auto &q = c.post[i];
      postU.push_back(q.free ? -1 : nearest(vec2{q.foot.x, q.foot.z}, [&](float a) { const vec3 t = tub(a, K - 1.f); return vec2{t.x, t.z}; }));
    }
    u0 = nearest({c.corner, .7f}, [&](float a) { const vec3 t = tub(a, top()); return vec2{t.x, t.z > .3f ? .7f : 0.f}; });
    u1 = nearest({c.cowl.back().y, c.cowl.back().x}, [&](float a) { const vec3 t = tub(a, top()); return vec2{t.x, t.z}; });
  }
  template <class F>
  float nearest(vec2 a, F f) const {
    float b = 0, bd = 1e9f;
    for (int i = 0; i <= N; i++)
      if (const float d = len(f(L * i / N) - a); d < bd) bd = d, b = L * i / N;
    return b;
  }
  vec2 on(const vec2 *a, float u) const {
    if (u < 0 || u > L) {
      const vec2 q = on(a, clampf(u < 0 ? -u : 2 * L - u, 0, L));
      return {q.x, -q.y};
    }
    const float f = u / L * N;
    const int i = std::min(N - 1, (int)f);
    return a[i] * (1 - (f - i)) + a[i + 1] * (f - i);
  }
  // The side, all the way round from nose to tail. u: metres along the plan; v: 0 at the first point of the ribs, 1 at the second and so on.
  vec3 tub(float u, float v) const {
    const float q = u < 0 ? -u : u > L ? 2 * L - u : u;
    static thread_local std::vector<vec2> sec;
    sec.clear();
    for (size_t k = 0; k < rowY.size(); k++) sec.push_back({spl(rowY[k], q), spl(rowI[k], q)});
    const vec2 a = curve(sec, v, c.fold), o = on(pl, u), n = on(pn, u);
    float in = a.y;
    for (int e = 0; e < 2; e++) {  // the lips of the wheel openings
      const auto &w = c.arch[e];
      const float ax = e ? s.axR : s.axF, r = ::len(vec2{o.x - ax, a.x - w.y}) - w.r;
      if (fabsf(o.x - ax) < w.r + w.wide * 3 && a.x > .1f) in -= w.out * expf(-powf(std::max(r, 0.f) / w.wide, 2)) * smooth(w.y - .12f, w.y + .10f, a.x) * smooth(.3f, .8f, fabsf(n.y));
    }
    return {o.x - n.x * in, a.x, o.y - n.y * in};
  }
  float top() const { return (float)rowY.size() - 1; }
  // From there to the edge of the roof. w: 0 at the first post, 1 at the second and so on; h: 0 foot, 1 head.
  vec3 upper(float w, float h) const {
    static thread_local std::vector<vec3> ft, hd;
    ft.clear(), hd.clear();
    auto mir = [](vec3 a) { return vec3{a.x, a.y, -a.z}; };
    const int n = (int)c.post.size();
    float bow;
    {
      Tab t;
      for (int i = 0; i < n; i++) t.push_back({(float)i, c.post[i].bow});
      bow = spl(t, w);
    }
    auto foot = [&](float a) -> vec3 {
      const float q = a < 0 ? -a : a > n - 1 ? 2 * (n - 1) - a : a;
      const int i = std::min(n - 2, (int)q);
      vec3 r;
      if (!c.post[i].free && !c.post[i + 1].free) {
        Tab t;
        for (int k = 0; k < n; k++)
          if (postU[k] >= 0) t.push_back({(float)k, postU[k]});
        r = tub(spl(t, q), top());
      } else {
        std::vector<vec3> p{mir(c.post[1].foot)};
        for (int k = 0; k < n; k++) p.push_back(postU[k] < 0 ? c.post[k].foot : tub(postU[k], top()));
        r = curve(p, q + 1);
      }
      return a == q ? r : mir(r);
    };
    auto head = [&](float a) -> vec3 {
      const float q = a < 0 ? -a : a > n - 1 ? 2 * (n - 1) - a : a;
      std::vector<vec3> p{mir(c.post[1].head)};
      for (auto &k : c.post) p.push_back(k.head);
      p.push_back(mir(c.post[n - 2].head));
      const vec3 r = curve(p, q + 1);
      return a == q ? r : mir(r);
    };
    auto mid = [&](float a) { return lerp(foot(a), head(a), .5f); };
    const vec3 t = mid(w + .03f) - mid(w - .03f), out = norm(vec3{t.z, 0, -t.x}) * (t.z > 0 || t.x < 0 ? 1.f : 1.f);
    return lerp(foot(w), head(w), h) + out * (spl(c.bend, h) * bow);
  }
  // The four edges of a lid and how it falls from its middle line to its side edge. a: along the car, b: 0 in the middle, 1 at the side.
  static vec3 coons(const std::function<vec3(float)> &mid, const std::function<vec3(float)> &side, const std::function<vec3(float)> &front, const std::function<vec3(float)> &rear, float round, float a, float b) {
    const float k = powf(b, round), t = fabsf(b);
    auto along = [&](float q) { const vec3 m = mid(q), e = side(q); return vec3{lerp(m.x, e.x, t), lerp(m.y, e.y, k), lerp(m.z, e.z, t)}; };
    return along(a) + (front(t) - along(0)) * (1 - a) + (rear(t) - along(1)) * a;
  }
  static vec3 along(const CarShape::Line &q, float t) {  // t: 0 to 1 by the length of the way
    const vec2 p = way(q, t);
    return {p.x, p.y, 0};
  }
  static vec2 way(const CarShape::Line &q, float t) {
    float l = 0;
    for (size_t i = 1; i < q.size(); i++) l += ::len(q[i] - q[i - 1]);
    float d = t * l;
    for (size_t i = 1; i < q.size(); i++) {
      const float e = ::len(q[i] - q[i - 1]);
      if (d <= e || i + 1 == q.size()) return curve(q, i - 1 + clampf(d / e, 0, 1));
      d -= e;
    }
    return q.back();
  }
  vec3 roof(float a, float b) const {
    const float w0 = (float)c.side0, w1 = (float)c.side1;
    vec3 p = coons([&](float q) { return along(c.crest, q); }, [&](float q) { return upper(lerp(w0, w1, q), 1); }, [&](float q) { return upper(w0 * q, 1); }, [&](float q) { return upper(inverse(lerp(L, postU[c.side1], q)), 1); }, c.round, a, fabsf(b));
    p.z *= sgn(b);
    return p;
  }
  vec3 hood(float a, float b) const {
    const vec3 e = tub(u1, top()), m0{c.bonnet.back().x, c.bonnet.back().y, 0};
    vec3 p = coons([&](float q) { return along(c.bonnet, q); }, [&](float q) { return tub(lerp(u0, u1, q), top()); }, [&](float q) { return tub(u0 * q, top()); },
                   [&](float q) { const vec2 t = way(c.cowl, q); return vec3{t.y, lerp(m0.y, e.y, powf(q, c.bonnetRound)), t.x}; }, c.bonnetRound, a, fabsf(b));
    p.z *= sgn(b);
    return p;
  }

  // ---- the net ----
  // Where lines must cross a surface between the places in `must`, as few as keep the net within tol of it. f(x, k): the point at x on the k-th line across.
  std::vector<float> knots(std::vector<float> must, int lines, const std::function<vec3(float, int)> &f) const {
    auto good = [&](float a, float b) {
      for (int k = 0; k < lines; k++) {
        const vec3 p = f(a, k), d = f(b, k) - p;
        const float e = std::max(1e-9f, dot(d, d));
        if (e > most * most) return false;
        for (float t : {.25f, .5f, .75f}) {
          const vec3 r = f(lerp(a, b, t), k) - p;
          if (len(r - d * clampf(dot(r, d) / e, 0, 1)) > tol) return false;
        }
      }
      return true;
    };
    std::vector<float> o{must[0]};
    for (size_t i = 0; i + 1 < must.size(); i++) {
      std::vector<float> w{must[i]};
      while (!good(w.back(), must[i + 1]) && w.size() < 60) {
        float a = w.back(), lo = 0, hi = must[i + 1] - a;
        for (int k = 0; k < 9; k++) (good(a, a + (lo + hi) * .5f) ? lo : hi) = (lo + hi) * .5f;
        w.push_back(a + std::max(lo, (must[i + 1] - must[i]) / 60));
      }
      // the last step is what was left over: spread that among all of them
      const float over = w.size() > 1 ? (must[i + 1] - w.back()) / (w.back() - w[w.size() - 2]) : 1;
      for (size_t k = 1; k < w.size(); k++) o.push_back(w[k] - (over < .5f ? (w[k] - w[k - 1]) * (.5f - over) * k / w.size() : 0));
      o.push_back(must[i + 1]);
    }
    return o;
  }
  // Lays a surface as pieces. from: a point which the outside looks away from; fold: values of v at which the shading breaks
  void sheet(const Surf &f, const std::vector<float> &U, const std::vector<float> &V, Part part, const std::function<vec3(vec3)> &from, const std::vector<int> &fold = {}) {
    const int nu = (int)U.size(), nv = (int)V.size();
    std::vector<vec3> P(nu * nv), up(nu * nv), dn(nu * nv);
    const float eu = (U.back() - U[0]) * 2e-3f, ev = (V.back() - V[0]) * 2e-3f;
    for (int j = 0; j < nv; j++)
      for (int i = 0; i < nu; i++) {
        const int k = j * nu + i;
        P[k] = f(U[i], V[j]);
        auto nor = [&](float v0, float v1) {
          const float a = i ? eu : 0, b = i + 1 < nu ? eu : 0;
          vec3 n = cross(f(U[i] + b, V[j]) - f(U[i] - a, V[j]), f(U[i], v1) - f(U[i], v0));
          if (len(n) < 1e-10f) {
            const float w = clampf(U[i], U[0] + eu * 8, U.back() - eu * 8);
            n = cross(f(w + eu, V[j]) - f(w - eu, V[j]), f(w, v1) - f(w, v0));
          }
          n = norm(n);
          return dot(n, P[k] - from(P[k])) < 0 ? -n : n;
        };
        const bool edge = std::any_of(fold.begin(), fold.end(), [&](int q) { return fabsf(q - V[j]) < 1e-3f; });
        up[k] = nor(edge || !j ? V[j] : V[j] - ev, j + 1 < nv ? V[j] + ev : V[j]);
        dn[k] = edge ? nor(V[j] - ev, V[j]) : up[k];
      }
    for (int j = 0; j + 1 < nv; j++)
      for (int i = 0; i + 1 < nu; i++) {
        const int a = j * nu + i, b = a + 1, d = a + nu, e = d + 1;
        auto tri = [&](int x, int y, int z) {
          const vec3 n = cross(P[y] - P[x], P[z] - P[x]);
          if (len(n) < 1e-9f) return;
          Piece q;
          q.n = 3, q.sheet = part;
          auto nn = [&](int k) { return k >= (j + 1) * nu ? dn[k] : up[k]; };
          if (dot(n, nn(x) + nn(y) + nn(z)) < 0) std::swap(y, z);
          const int k[3] = {x, y, z};
          for (int t = 0; t < 3; t++) q.p[t] = P[k[t]], q.m[t] = nn(k[t]);
          skin.push_back(q);
        };
        if (len(P[a] - P[e]) > len(P[b] - P[d]))
          tri(a, b, d), tri(b, e, d);
        else
          tri(a, b, e), tri(a, e, d);
      }
  }
  // The surfaces meet corner to corner, because their lines are the same: those along the car go on from the side over the roof and the bonnet, and those of the nose go
  // on over the bonnet, the windscreen, the roof and the rear window.
  // Where two sheets meet almost flat the light must not show it: their corners there share one direction
  void blend() {
    struct At {
      vec3 p;
      Piece *q;
      int i;
    };
    std::vector<At> v;
    for (auto &q : skin)
      for (int i = 0; i < q.n; i++)
        if (q.sheet != COWL) v.push_back({q.p[i], &q, i});
    std::sort(v.begin(), v.end(), [](const At &a, const At &b) { return a.p.x < b.p.x; });
    std::vector<vec3> n(v.size());
    for (size_t a = 0; a < v.size(); a++) {
      const vec3 m = v[a].q->m[v[a].i];
      vec3 other{0, 0, 0};
      for (int d = -1; d <= 1; d += 2)
        for (size_t b = a + d; b < v.size() && fabsf(v[b].p.x - v[a].p.x) < 1e-3f; b += d)
          if (const vec3 w = v[b].q->m[v[b].i]; v[b].q->sheet != v[a].q->sheet && len(v[b].p - v[a].p) < 1e-3f && dot(w, m) > .80f) other = w;
      n[a] = norm(m + other);
    }
    for (size_t a = 0; a < v.size(); a++) v[a].q->m[v[a].i] = n[a];
  }
  void lay() {
    skin.clear();
    const float tp = top(), uc = u0, uh = u1, ua = postU[c.side0], ub = postU[c.side1];
    const auto round = [&](float u) { return (inverse(u) - c.side0) / (c.side1 - c.side0); };
    const Surf side = [&](float u, float v) { return tub(u, v); }, wall = [&](float u, float h) { return upper(inverse(u), h); }, front = [&](float w, float h) { return upper(w, h); };
    const Surf over = [&](float u, float b) { return roof(round(u), b); }, bonnet = [&](float u, float b) { return hood((u - uc) / (uh - uc), b); };
    const Surf cowl = [&](float t, float k) {  // the trough before the windscreen; its end lies on the edge of the wing
      const vec3 p = lerp(hood(1, t), upper(t * c.side0, 0), k), e = tub(lerp(uh, ua, k), tp) - lerp(tub(uh, tp), tub(ua, tp), k);
      return p + e * powf(t, 4) - vec3{0, .02f * sinf(k * PI) * (1 - powf(t, 4)), 0};
    };
    const std::vector<float> X = knots({0, 1}, 17, [&](float x, int k) {  // across
      return k < 5 ? side(uc * x, tp * k / 4) : k < 10 ? side(lerp(L, ub, x), tp * (k - 5) / 4) : k < 12 ? wall(lerp(L, ub, x), k - 10.5f) : k < 14 ? front(c.side0 * x, k - 12.5f) : k < 16 ? over(lerp(ua, ub, .3f + .4f * (k - 14)), x) : bonnet((uc + uh) * .5f, x);
    });
    std::vector<float> must{uc, uh, (uh + ua) * .5f, ua, ub}, U, V;
    const bool far = tol > .02f;  // there only the corners are held, the rest falls where it falls
    for (int k = c.side0 + 1; k < c.side1; k++)
      if (!far) must.push_back(postU[k]);
    std::sort(must.begin(), must.end());
    const std::vector<float> M = knots(must, 9, [&](float u, int k) { return k < 7 ? side(u, tp * k / 6) : wall(std::max(u, ua), (k - 7) * .7f); });
    for (float x : X)
      if (x < 1) U.push_back(uc * x);
    U.insert(U.end(), M.begin(), M.end());
    for (size_t i = X.size() - 1; i-- > 0;) U.push_back(lerp(L, ub, X[i]));
    for (int k = 0; k <= (int)tp; k++)
      if (!far || !k || k == (int)tp || std::find(c.fold.begin(), c.fold.end(), k) != c.fold.end()) V.push_back((float)k);
    V = knots(V, 9, [&](float v, int k) { return side(L * (k + .5f) / 9, v); });
    const std::vector<float> H = knots({0, 1}, 8, [&](float h, int k) { return k ? wall(lerp(ua, L, (k - 1) / 6.f), h) : front(0, h); });
    std::vector<float> W, Us, Ur, Uh;
    for (float x : X) W.push_back(x * c.side0);
    for (float u : U) {
      if (u >= ua - 1e-4f) Us.push_back(u);
      if (u >= ua - 1e-4f && u <= ub + 1e-4f) Ur.push_back(u);
      if (u >= uc - 1e-4f && u <= uh + 1e-4f) Uh.push_back(u);
    }
    const auto mid = [](vec3 p) { return vec3{p.x * .5f, p.y - .3f, 0}; };
    sheet(side, U, V, TUB, [](vec3 p) { return vec3{p.x * .75f, p.y, 0}; }, c.fold);
    sheet(front, W, H, UPPER, mid);
    sheet(wall, Us, H, UPPER, mid);
    sheet(over, Ur, X, ROOF, [](vec3 p) { return vec3{p.x, 0, p.z}; });
    sheet(bonnet, Uh, X, HOOD, [](vec3 p) { return vec3{p.x - .4f, 0, p.z}; });
    sheet(cowl, X, {0, .5f, 1}, COWL, [](vec3 p) { return vec3{p.x, 0, p.z}; });
    blend();
    lid.clear();
    for (float x : X)
      if (x < 1) lid.push_back(bonnet(uc, x));
    for (float u : Uh) lid.push_back(bonnet(u, 1));
    for (size_t i = X.size() - 1; i-- > 0;) lid.push_back(bonnet(uh, X[i]));
    lid.push_back({lid.back().x, 0, -.1f}), lid.push_back({lid[0].x, 0, -.1f});
    whole = skin;
  }
  float inverse(float u) const {  // the post above a place on the plan
    float a = 0, b = (float)c.post.size() - 1;
    Tab t;
    for (size_t k = 0; k < postU.size(); k++)
      if (postU[k] >= 0) t.push_back({(float)k, postU[k]});
    a = t[0].x;
    for (int i = 0; i < 24; i++) {
      const float m = (a + b) * .5f;
      (spl(t, m) < u ? a : b) = m;
    }
    return (a + b) * .5f;
  }

  // ---- the knife ----
  struct View {
    vec3 a, b, d;
  };  // across, up, towards the eye
  static View view(CarShape::From f) {
    const float h = sqrtf(.5f);
    switch (f) {
      case CarShape::SIDE: return {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
      case CarShape::FRONT: return {{0, 0, 1}, {0, 1, 0}, {1, 0, 0}};
      case CarShape::BACK: return {{0, 0, 1}, {0, 1, 0}, {-1, 0, 0}};
      case CarShape::TOP: return {{1, 0, 0}, {0, 0, 1}, {0, 1, 0}};
      case CarShape::CORNER_F: return {{-h, 0, h}, {0, 1, 0}, {h, 0, h}};
      default: return {{h, 0, h}, {0, 1, 0}, {-h, 0, h}};
    }
  }
  struct Blade {
    const CarShape::Cut *c;
    View v;
    std::vector<vec2> p;  // closed
    vec2 lo, hi;
  };
  std::vector<Blade> blade;
  static constexpr float EPS = 3e-5f;
  static vec2 flat(const View &v, vec3 p) { return {dot(v.a, p), dot(v.b, p)}; }
  // The outline as a chain of short straight pieces: curves through the smooth points, round corners, nothing finer than the net.
  std::vector<vec2> chain(const CarShape::Outline &q, const View &v) const {
    const int n = (int)q.size();
    std::vector<vec2> p;
    for (auto &a : q) p.push_back(flat(v, {a.x, a.y, a.z}));
    struct Node {
      vec2 p;
      float r;
      bool fix;
    };
    std::vector<Node> o;
    for (int i = 0; i < n; i++) {
      const int j = (i + 1) % n;
      const bool sa = q[i].w < 0, sb = q[j].w < 0;
      o.push_back({p[i], std::max(0.f, q[i].w), !sa});
      if (!sa && !sb) continue;
      auto at = [&](int k) { return p[(k % n + n) % n]; };
      auto L = [&](int k) { return std::max(1e-5f, len(at(k + 1) - at(k))); };
      auto tan = [&](int k, bool smooth_) { return smooth_ ? ((at(k) - at(k - 1)) * (L(k) / L(k - 1)) + (at(k + 1) - at(k)) * (L(k - 1) / L(k))) * (1 / (L(k) + L(k - 1))) : vec2{0, 0}; };
      const float h = L(i);
      vec2 ta = tan(i, sa), tb = tan(i + 1, sb);
      if (!sa) ta = (p[j] - p[i]) * (1.5f / h) - tb * .5f;  // a curve runs out freely into a corner
      if (!sb) tb = (p[j] - p[i]) * (1.5f / h) - ta * .5f;
      for (int k = 1; k < 8; k++) {
        const float u = k / 8.f, u2 = u * u, u3 = u2 * u;
        o.push_back({p[i] * (2 * u3 - 3 * u2 + 1) + ta * (h * (u3 - 2 * u2 + u)) + p[j] * (3 * u2 - 2 * u3) + tb * (h * (u3 - u2)), 0, false});
      }
    }
    // corners
    std::vector<Node> w;
    const int m = (int)o.size();
    for (int i = 0; i < m; i++) {
      const Node &c0 = o[i];
      if (c0.r <= fine) {
        w.push_back(c0);
        continue;
      }
      auto away = [&](int dir) {  // the point r along the chain on either side
        float d = c0.r;
        vec2 a = c0.p;
        for (int k = 1; k < m; k++) {
          const vec2 b = o[((i + dir * k) % m + m) % m].p;
          const float l = len(b - a);
          if (l >= d) return a + (b - a) * (d / l);
          d -= l, a = b;
        }
        return a;
      };
      const vec2 a = away(-1), b = away(1);
      while (!w.empty() && len(w.back().p - c0.p) < c0.r - 1e-5f && !w.back().fix) w.pop_back();
      for (int k = 0; k <= 6; k++) {
        const float u = k / 6.f;
        w.push_back({a * ((1 - u) * (1 - u)) + c0.p * (2 * u * (1 - u)) + b * (u * u), 0, k == 0 || k == 6});
      }
      int skip = 0;
      while (i + 1 + skip < m && !o[i + 1 + skip].fix && len(o[i + 1 + skip].p - c0.p) < c0.r - 1e-5f) skip++;
      i += skip;
    }
    // leave out what the tolerance does not need, between fixed points
    const int z = (int)w.size();
    int s0 = 0;
    while (s0 < z && !w[s0].fix) s0++;
    if (s0 == z) s0 = 0, w[0].fix = w[z / 4].fix = w[z / 2].fix = w[z * 3 / 4].fix = true;
    std::vector<vec2> r;
    std::function<void(int, int)> thin = [&](int a, int b) {  // keeps a, may keep what is between, never b
      const vec2 A = w[a % z].p, B = w[b % z].p, d = B - A;
      const float l = std::max(1e-9f, dot(d, d));
      float worst = fine;
      int k = -1;
      for (int i = a + 1; i < b; i++) {
        const vec2 e = w[i % z].p - A;
        const float x = len(e - d * clampf(dot(e, d) / l, 0, 1));
        if (x > worst) worst = x, k = i;
      }
      if (k < 0) {
        r.push_back(A);
        return;
      }
      thin(a, k), thin(k, b);
    };
    for (int a = s0; a < s0 + z;) {
      int b = a + 1;
      while (!w[b % z].fix) b++;
      thin(a, b);
      a = b;
    }
    std::vector<vec2> t;
    for (auto &a : r)
      if (t.empty() || len(a - t.back()) > 1e-4f) t.push_back(a);
    return t;
  }
  static bool within(const std::vector<vec2> &p, vec2 a) {
    bool in = false;
    for (size_t i = 0, j = p.size() - 1; i < p.size(); j = i++)
      if ((p[i].y > a.y) != (p[j].y > a.y) && a.x < (p[j].x - p[i].x) * (a.y - p[i].y) / (p[j].y - p[i].y) + p[i].x) in = !in;
    return in;
  }
  static void halve(const Piece &a, const float *d, Piece &in, Piece &out) {
    in = out = a;
    in.n = out.n = 0;
    auto add = [](Piece &q, vec3 p, vec3 m) {
      if (q.n && len(q.p[q.n - 1] - p) < 2e-6f) return;
      if (q.n < MAX) q.p[q.n] = p, q.m[q.n++] = m;
    };
    for (int i = 0; i < a.n; i++) {
      const int j = (i + 1) % a.n;
      if (d[i] >= -EPS) add(in, a.p[i], a.m[i]);
      if (d[i] <= EPS) add(out, a.p[i], a.m[i]);
      if ((d[i] > EPS && d[j] < -EPS) || (d[i] < -EPS && d[j] > EPS)) {
        const int lo = d[i] < d[j] ? i : j, hi = lo == i ? j : i;  // the same way round for both neighbours
        const float t = d[lo] / (d[lo] - d[hi]);
        const vec3 p = a.p[lo] + (a.p[hi] - a.p[lo]) * t, m = norm(a.m[lo] + (a.m[hi] - a.m[lo]) * t);
        add(in, p, m), add(out, p, m);
      }
    }
    for (Piece *q : {&in, &out}) {
      while (q->n > 1 && len(q->p[q->n - 1] - q->p[0]) < 2e-6f) q->n--;
      if (q->n < 3) q->n = 0;
    }
  }
  static void note(Piece &a, int id) {  // id: from 1, below 0 for outside
    for (auto &b : a.by)
      if (!b) {
        b = (int16_t)id;
        return;
      }
  }
  void slice(const CarShape::Cut &c_, std::vector<Piece> &skin) {
    blade.push_back({&c_, view(c_.from), {}, {1e9f, 1e9f}, {-1e9f, -1e9f}});
    Blade &k = blade.back();
    const int id = (int)blade.size();
    if (c_.p.empty())
      for (auto &p : lid) k.p.push_back(flat(k.v, p));
    else
      k.p = chain(c_.p, k.v);
    for (auto &p : k.p) k.lo = {std::min(k.lo.x, p.x), std::min(k.lo.y, p.y)}, k.hi = {std::max(k.hi.x, p.x), std::max(k.hi.y, p.y)};
    std::vector<Piece> out, st;
    out.reserve(skin.size() + 256);
    const int ns = (int)k.p.size();
    for (auto &q : skin) {
      vec3 nn{0, 0, 0};
      vec2 lo{1e9f, 1e9f}, hi{-1e9f, -1e9f};
      for (int i = 0; i < q.n; i++) {
        const vec2 a = flat(k.v, q.p[i]);
        lo = {std::min(lo.x, a.x), std::min(lo.y, a.y)}, hi = {std::max(hi.x, a.x), std::max(hi.y, a.y)}, nn += q.m[i];
      }
      if (hi.x < k.lo.x - EPS || lo.x > k.hi.x + EPS || hi.y < k.lo.y - EPS || lo.y > k.hi.y + EPS || dot(nn, k.v.d) < .16f * q.n || !(q.sheet & c_.sheets)) {
        out.push_back(q);
        continue;
      }
      st.clear();
      st.push_back(q);
      while (!st.empty()) {
        Piece a = st.back();
        st.pop_back();
        vec2 f[MAX];
        float area = 0;
        for (int i = 0; i < a.n; i++) f[i] = flat(k.v, a.p[i]);
        for (int i = 0; i < a.n; i++) area += f[i].x * f[(i + 1) % a.n].y - f[(i + 1) % a.n].x * f[i].y;
        const float turn = area < 0 ? -1.f : 1.f;
        bool done = true;
        for (int s = 0; s < ns && done; s++) {
          const vec2 A = k.p[s], B = k.p[(s + 1) % ns], e = B - A;
          const float l = len(e);
          const vec2 u = e * (1 / l);
          float d[MAX], mn = 0, mx = 0;
          for (int i = 0; i < a.n; i++) d[i] = u.x * (f[i].y - A.y) - u.y * (f[i].x - A.x), mn = std::min(mn, d[i]), mx = std::max(mx, d[i]);
          if (mx <= EPS || mn >= -EPS) continue;
          float t0 = 0, t1 = l;  // the stretch of this edge inside the piece
          for (int i = 0; i < a.n && t0 < t1; i++) {
            const vec2 p = f[i], g = f[(i + 1) % a.n] - p;
            const float gl = len(g);
            if (gl < 1e-7f) continue;
            const float w0 = turn * (g.x * (A.y - p.y) - g.y * (A.x - p.x)) / gl, w1 = turn * (g.x * u.y - g.y * u.x) / gl;  // how far inside this side of the piece
            if (fabsf(w1) < 1e-6f) {
              if (w0 < EPS) t1 = t0 - 1;
            } else if (w1 > 0)
              t0 = std::max(t0, (EPS * .5f - w0) / w1);
            else
              t1 = std::min(t1, (EPS * .5f - w0) / w1);
          }
          if (t1 - t0 < EPS * 2) continue;
          Piece x, y;
          halve(a, d, x, y);
          if (!x.n || !y.n) continue;
          st.push_back(x), st.push_back(y);
          done = false;
        }
        if (!done) continue;
        vec2 m{0, 0};
        for (int i = 0; i < a.n; i++) m = m + f[i] * (1.f / a.n);
        const bool in = within(k.p, m);
        // corners of the outline on an edge of the piece become corners of it too
        for (int i = 0; i < a.n && a.n < MAX; i++) {
          const vec2 p = f[i], g = f[(i + 1) % a.n] - p;
          const float gl = len(g);
          float first = 1 - EPS * 2 / gl;
          int hit = -1;
          for (int s = 0; s < ns; s++) {
            const vec2 e = k.p[s] - p;
            const float t = dot(e, g) / (gl * gl);
            if (t > EPS * 2 / gl && t < first && fabsf(e.x * g.y - e.y * g.x) < EPS * 2 * gl) first = t, hit = s;
          }
          if (hit < 0) continue;
          const int n = (i + 1) % a.n;
          const vec3 np = a.p[i] + (a.p[n] - a.p[i]) * first, nm = norm(a.m[i] + (a.m[n] - a.m[i]) * first);
          for (int j = a.n; j > i + 1; j--) a.p[j] = a.p[j - 1], a.m[j] = a.m[j - 1], f[j] = f[j - 1];
          a.p[i + 1] = np, a.m[i + 1] = nm, f[i + 1] = flat(k.v, np), a.n++;
        }
        if (c_.what != CarShape::NET && std::any_of(f, f + a.n, [&](vec2 p) { return onEdge(k, p); })) note(a, in ? id : -id);
        if (in) take(a, id);
        out.push_back(a);
      }
    }
    skin.swap(out);
  }
  // Where a corner of one piece lies on the edge of another, that one gets a corner there too: the edges of gaps move, and the pieces beside them must follow.
  static void stitch(std::vector<Piece> &skin) {
    std::vector<vec3> v;
    for (auto &q : skin)
      if (q.by[0])
        for (int i = 0; i < q.n; i++) v.push_back(q.p[i]);
    std::sort(v.begin(), v.end(), [](vec3 a, vec3 b) { return a.x < b.x; });
    for (auto &q : skin)
      for (int i = 0; i < q.n && q.n < MAX; i++) {
        const int j = (i + 1) % q.n;
        const vec3 a = q.p[i], d = q.p[j] - a;
        const float l = len(d), x0 = std::min(a.x, q.p[j].x) - 3e-5f, x1 = std::max(a.x, q.p[j].x) + 3e-5f;
        float first = l - 6e-5f;
        for (auto it = std::lower_bound(v.begin(), v.end(), x0, [](vec3 p, float x) { return p.x < x; }); it != v.end() && it->x < x1; ++it) {
          const vec3 e = *it - a;
          const float t = dot(e, d) / l;
          if (t > 6e-5f && t < first && len(e - d * (t / l)) < 3e-5f) first = t;
        }
        if (first >= l - 6e-5f) continue;
        const vec3 np = a + d * (first / l), nm = norm(q.m[i] + (q.m[j] - q.m[i]) * (first / l));
        for (int k = q.n; k > i + 1; k--) q.p[k] = q.p[k - 1], q.m[k] = q.m[k - 1];
        q.p[i + 1] = np, q.m[i + 1] = nm, q.n++;
      }
  }
  // The body and what comes off it, as numbers of `part`
  enum { BODY, HOOD_, LID, FDOOR, RDOOR, NOSE, TAIL_, GONE };
  void take(Piece &a, int id) const {
    const CarShape::Cut &k = *blade[id - 1].c;
    static const uint8_t part[] = {FDOOR, RDOOR, HOOD_, LID, NOSE, TAIL_};
    if (k.what <= CarShape::BUMP_R)
      a.part = part[k.what];
    else if (k.what == CarShape::ARCH)
      a.part = GONE;
    else if (k.what != CarShape::SEAM && k.what != CarShape::NET)
      a.top = (int16_t)(id - 1), a.off += k.what == CarShape::LAMP ? 0 : k.a;
  }
  static float gap(CarShape::What w) { return w <= CarShape::SEAM ? .0042f : 0; }
  bool onEdge(const Blade &k, vec2 a, vec2 *dir = nullptr) const {
    const int n = (int)k.p.size();
    vec2 d{0, 0};
    bool hit = false;
    for (int i = 0; i < n; i++) {
      const vec2 A = k.p[i], e = k.p[(i + 1) % n] - A;
      const float l = len(e), t = clampf(dot(a - A, e) / (l * l), 0, 1);
      if (len(a - A - e * t) < EPS * 4) hit = true, d = d + e * (1 / l);
    }
    if (dir && hit) *dir = len(d) > 1e-4f ? d * (1 / len(d)) : d;
    return hit;
  }
  // Where a place in a view lies on the skin, and which way is out there. False if the car is not there.
  bool find(CarShape::From from, float across, float up, vec3 &p, vec3 &n) const {
    const View v = view(from);
    float best = -1e9f;
    for (auto &q : whole) {
      if (dot(q.m[0], v.d) <= 0) continue;
      const vec2 a = flat(v, q.p[0]), b = flat(v, q.p[1]), c_ = flat(v, q.p[2]);
      if (across < std::min({a.x, b.x, c_.x}) || across > std::max({a.x, b.x, c_.x}) || up < std::min({a.y, b.y, c_.y}) || up > std::max({a.y, b.y, c_.y})) continue;
      const float ar = (b.x - a.x) * (c_.y - a.y) - (c_.x - a.x) * (b.y - a.y);
      if (fabsf(ar) < 1e-10f) continue;
      const float w1 = ((across - a.x) * (c_.y - a.y) - (c_.x - a.x) * (up - a.y)) / ar, w2 = ((b.x - a.x) * (up - a.y) - (across - a.x) * (b.y - a.y)) / ar;
      if (w1 < -1e-4f || w2 < -1e-4f || w1 + w2 > 1.0001f) continue;
      const vec3 h = q.p[0] * (1 - w1 - w2) + q.p[1] * w1 + q.p[2] * w2;
      if (dot(h, v.d) > best) best = dot(h, v.d), p = h, n = norm(q.m[0] * (1 - w1 - w2) + q.m[1] * w1 + q.m[2] * w2);
    }
    return best > -1e8f;
  }

  // ---- meshes ----
  struct Weld {  // corners that agree in everything are one
    Mesh *m;
    std::unordered_map<uint64_t, uint32_t> at;
    uint32_t vert(vec3 p, vec3 n, const Finish &f, vec2 uv) {
      uint64_t h = 1469598103934665603ull;
      auto mix = [&](int64_t v) { h = (h ^ (uint64_t)v) * 1099511628211ull, h ^= h >> 29; };
      for (float a : {p.x, p.y, p.z}) mix(llroundf(a * 2e4f));
      for (float a : {n.x, n.y, n.z}) mix(llroundf(a * 60));
      for (float a : {f.col.x, f.col.y, f.col.z, f.rough, f.param, f.emis}) mix(llroundf(a * 255));
      mix(f.mat);
      const auto it = at.find(h);
      if (it != at.end()) return it->second;
      MB b(m);
      b.st = f;
      return at[h] = b.vert(p, n, uv);
    }
  };
  std::vector<std::unique_ptr<Weld>> weld;
  Weld &on(Mesh &m) {
    for (auto &w : weld)
      if (w->m == &m) return *w;
    weld.push_back(std::make_unique<Weld>());
    weld.back()->m = &m;
    return *weld.back();
  }
  static Mesh &partOf(CarModel &o, int part, int side) {
    switch (part) {
      case HOOD_: return o.part[VP_HOOD];
      case LID: return o.part[VP_TRUNK];
      case FDOOR: return o.part[side > 0 ? VP_DOOR_FR : VP_DOOR_FL];
      case RDOOR: return o.part[side > 0 ? VP_DOOR_RR : VP_DOOR_RL];
      case NOSE: return o.part[VP_BUMP_F];
      case TAIL_: return o.part[VP_BUMP_R];
      default: return o.body;
    }
  }
  static Mesh &paneOf(CarModel &o, const Piece &q, const CarShape::Cut &c, int side) {
    if (c.what == CarShape::SCREEN) return o.pane[c.from == CarShape::FRONT ? VP_GLASS_F : VP_GLASS_R];
    if (c.what == CarShape::LAMP) return o.pane[c.from == CarShape::FRONT || c.from == CarShape::CORNER_F ? (side > 0 ? VP_LAMP_R : VP_LAMP_L) : VP_BUMP_R];
    if (q.part == FDOOR) return o.dpane[side > 0 ? 1 : 0];
    if (q.part == RDOOR) return o.dpane[side > 0 ? 3 : 2];
    return o.pane[side > 0 ? VP_GLASS_RT : VP_GLASS_L];
  }
  const Finish paint = S(0xffffff, M_CARPAINT, .32f), black = S(0x08090a, M_PLAIN, .95f);
  static Finish dim(Finish f, float k) {
    f.col = f.col * k;
    if (f.mat == M_PANE) f.mat = M_PLAIN;
    return f;
  }
  // One side of the car. all: everything into this one mesh (the far version)
  void emit(const std::vector<Piece> &skin, int side, CarModel &o, int lod, Mesh *all = nullptr) {
    const Finish glass = S(0x4c5a56, M_PANE, .08f, 0, .14f), dark = S(0x10161a, M_METAL, .07f, 0, .30f);
    auto M = [&](vec3 p) { return vec3{p.x, p.y, p.z * side}; };
    auto poly = [&](Weld &w, const vec3 *p, const vec3 *n, int c, const Finish &f, bool turn = false) {
      uint32_t v[MAX];
      for (int i = 0; i < c; i++) v[i] = w.vert(M(p[i]), M(n[i]), f, {fabsf(n[i].x) > .7f ? p[i].z : p[i].x, p[i].y});
      for (int i = 1; i + 1 < c; i++)
        if (len(cross(p[i] - p[0], p[i + 1] - p[0])) > 1e-9f) (side > 0) != turn ? w.m->i.insert(w.m->i.end(), {v[0], v[i], v[i + 1]}) : w.m->i.insert(w.m->i.end(), {v[0], v[i + 1], v[i]});
    };
    std::vector<float> turn;
    for (auto &k : blade) {
      float a = 0;
      for (size_t i = 0; i < k.p.size(); i++) a += k.p[i].x * k.p[(i + 1) % k.p.size()].y - k.p[(i + 1) % k.p.size()].x * k.p[i].y;
      turn.push_back(a > 0 ? 1.f : -1.f);
    }
    std::unordered_map<int, vec4> heart;  // the middle of each lamp
    for (auto &q : skin)
      if (q.top >= 0 && blade[q.top].c->what == CarShape::LAMP) {
        const float a = len(cross(q.p[1] - q.p[0], q.p[2] - q.p[0]));
        const vec3 m = (q.p[0] + q.p[1] + q.p[2]) * (a / 3);
        vec4 &h = heart[q.top];
        h = {h.x + m.x, h.y + m.y, h.z + m.z, h.w + a};
      }
    auto hollow = [&](int top, vec3 p) {
      const CarShape::Cut &c = *blade[top].c;
      const vec4 h = heart[top];
      const bool front = c.from == CarShape::FRONT || c.from == CarShape::CORNER_F;
      const vec3 m{p.x, h.y / h.w, h.z / h.w};
      return lerp(p, m, .10f) + vec3{front ? -c.a : c.a, front ? -c.a * .25f : 0, 0};  // under the slope of the bonnet
    };
    for (auto &q : skin) {
      if (q.part == GONE) continue;
      const CarShape::Cut *top = q.top >= 0 ? blade[q.top].c : nullptr;
      Finish f = !top ? q.sheet == COWL ? S(0x141516, M_PLAIN, .8f) : paint : top->what == CarShape::PANE || top->what == CarShape::SCREEN ? (lod == 2 ? dark : glass) : top->what == CarShape::LAMP && lod ? top->plain : top->f;
      const bool eye = top && top->what == CarShape::LAMP && (top->from == CarShape::FRONT || top->from == CarShape::CORNER_F);  // a headlamp comes off by itself
      Mesh &host = all ? *all : eye ? o.part[side > 0 ? VP_LAMP_R : VP_LAMP_L] : partOf(o, q.part, side);
      const bool pane = top && (top->what >= CarShape::PANE) && !(top->what == CarShape::LAMP && lod);
      Weld &w = on(all ? *all : pane ? paneOf(o, q, *top, side) : host), &h = on(host);
      vec3 p[MAX], n[MAX], out[MAX];
      for (int i = 0; i < q.n; i++) p[i] = q.p[i], n[i] = q.m[i], out[i] = {0, 0, 0};
      uint16_t at[8] = {};  // which corners lie on the outline
      for (int b = 0; b < 8 && q.by[b]; b++) {
        const Blade &k = blade[abs(q.by[b]) - 1];
        if (lod && k.c->what != CarShape::ARCH && k.c->what != CarShape::LAYER) continue;
        const float g = lod ? 0 : gap(k.c->what) * .5f;
        for (int i = 0; i < q.n; i++) {
          vec2 d;
          if (!onEdge(k, flat(k.v, q.p[i]), &d)) continue;
          at[b] |= (uint16_t)(1 << i);
          if (g <= 0) continue;
          const float dn = dot(k.v.d, q.m[i]);
          const vec3 t = k.v.a * d.x + k.v.b * d.y + k.v.d * (-(dot(k.v.a, q.m[i]) * d.x + dot(k.v.b, q.m[i]) * d.y) / std::max(.05f, dn));
          const vec3 l = norm(cross(t, q.m[i])) * (turn[abs(q.by[b]) - 1] * (q.by[b] > 0 ? -1.f : 1.f) * (dot(cross(k.v.a, k.v.b), k.v.d) > 0 ? 1.f : -1.f));  // away from the gap
          out[i] += l * std::max(0.f, g - dot(out[i], l));
        }
      }
      for (auto &d : c.dish)  // hollows behind the handles
        if (!lod && !top && q.sheet == TUB)
          for (int i = 0; i < q.n; i++) {
            const float ex = (p[i].x - d.at.x) / d.r.x, ey = (p[i].y - d.at.y) / d.r.y, e = ex * ex + ey * ey;
            if (e >= 1) continue;
            const float s_ = d.deep * 4 * (1 - e);
            p[i] -= q.m[i] * (d.deep * (1 - e) * (1 - e));
            n[i] = norm(n[i] - vec3{s_ * ex / d.r.x, s_ * ey / d.r.y, 0});
          }
      for (int i = 0; i < q.n; i++) p[i] = p[i] + out[i] + q.m[i] * q.off;
      poly(w, p, n, q.n, f);
      if (top && top->what == CarShape::LAMP && !lod) {
        vec3 fp[MAX];
        for (int i = 0; i < q.n; i++) fp[i] = hollow(q.top, p[i]);
        poly(h, fp, n, q.n, top->floor);
      }
      // the sides of gaps, steps and hollows
      for (int b = 0; b < 8 && q.by[b]; b++) {
        if (!at[b]) continue;
        const Blade &k = blade[abs(q.by[b]) - 1];
        const bool inside = q.by[b] > 0;
        const auto what = k.c->what;
        if (lod && what != CarShape::ARCH && (lod == 2 || fabsf(k.c->a) < .02f)) continue;
        for (int i = 0; i < q.n; i++) {
          const int j = (i + 1) % q.n;
          if (!(at[b] >> i & 1) || !(at[b] >> j & 1) || !onEdge(k, flat(k.v, (q.p[i] + q.p[j]) * .5f))) continue;
          const vec3 e = p[j] - p[i];
          const vec3 li = norm(cross(e, q.m[i])), lj = norm(cross(e, q.m[j]));  // out of the piece
          auto wall = [&](Weld &t, vec3 a0, vec3 b0, vec3 a1, vec3 b1, Finish f0, Finish f1, vec3 na, vec3 nb, bool round) {
            const vec3 v[4] = {a0, a1, b1, b0};
            const uint32_t i0 = t.vert(M(v[0]), M(round ? norm(na + n[i]) : na), f0, {0, 0}), i1 = t.vert(M(v[1]), M(na), f1, {0, 0}), i2 = t.vert(M(v[2]), M(nb), f1, {0, 0}), i3 = t.vert(M(v[3]), M(round ? norm(nb + n[j]) : nb), f0, {0, 0});
            if (side > 0)
              t.m->i.insert(t.m->i.end(), {i0, i1, i2, i0, i2, i3});
            else
              t.m->i.insert(t.m->i.end(), {i0, i2, i1, i0, i3, i2});
          };
          // the wall of a lamp, lit like its bottom, or the side under the bonnet would be black. It is dull: a mirror there would show the sky as a blue band
          auto well = [&] {
            Finish a = dim(top->floor, .55f), b_ = dim(top->floor, .85f);
            a.mat = b_.mat = M_PLAIN, a.rough = b_.rough = .6f, a.param = b_.param = 0;
            wall(h, p[i], p[j], hollow(q.top, p[i]), hollow(q.top, p[j]), a, b_, n[i], n[j], false);
          };
          if (what <= CarShape::SEAM) {
            const Finish own = pane ? black : f;
            if (top && top->what == CarShape::LAMP)
              well();  // in place of the dark wall, which would show through the cover as a thick black rim
            else {
              // the turned-in edge is a dull dark flange: clear coat in a gap one pixel wide would sparkle in the sun
              const bool paint = own.mat == M_CARPAINT;
              const Finish rim = S(0x1a1b1c, M_PLAIN, .7f);
              wall(h, p[i], p[j], p[i] - n[i] * .017f, p[j] - n[j] * .017f, paint ? rim : dim(own, .40f), paint ? dim(rim, .3f) : dim(own, .04f), li, lj, true);
            }
            if (!inside) wall(h, p[i] - n[i] * .017f, p[j] - n[j] * .017f, p[i] - n[i] * .018f + li * .012f, p[j] - n[j] * .018f + lj * .012f, black, black, n[i], n[j], false);
          } else if (what == CarShape::ARCH) {
            if (inside) continue;
            const vec3 a1 = p[i] - vec3{0, 0, .022f}, b1 = p[j] - vec3{0, 0, .022f};
            if (!lod) wall(h, p[i], p[j], a1, b1, dim(f, .8f), dim(f, .5f), li, lj, true);
            Weld &z = on(all ? *all : o.body);
            wall(z, lod ? p[i] : a1, lod ? p[j] : b1, {p[i].x, p[i].y, k.c->a}, {p[j].x, p[j].y, k.c->a}, black, black, li, lj, false);
          } else if (what == CarShape::LAMP) {
            if (inside && q.top == abs(q.by[b]) - 1) well();
          } else if ((what == CarShape::LAYER || what == CarShape::PANE) && k.c->a != 0 && inside == (k.c->a > 0)) {
            const float d = fabsf(k.c->a) + (inside ? .010f : 0);
            const bool deep = k.c->a < -.025f;  // no light gets in there
            wall(h, p[i], p[j], p[i] - q.m[i] * d, p[j] - q.m[j] * d, deep ? black : dim(f, inside ? 1.f : .75f), deep ? black : dim(f, .5f), li, lj, inside);
          }
        }
      }
    }
  }
  // A patch of the skin that lights up
  void shine(const CarShape::Glow &g, int side, Mesh &m) {
    CarShape::Cut q{CarShape::LAYER, g.from, g.p, .006f, S(g.col, M_GLOW, .5f, g.e)};
    std::vector<Piece> t = whole;
    const size_t keep = blade.size();
    slice(q, t);
    t.erase(std::remove_if(t.begin(), t.end(), [](const Piece &a) { return a.top < 0; }), t.end());
    CarModel none;
    emit(t, side, none, 2, &m);
    blade.resize(keep);
  }
  // A frame on the skin: x to the right of somebody who looks at it, z out
  mat4 place(CarShape::From f, float across, float up, float off = 0) const {
    vec3 p{0, 0, 0}, n{0, 0, 1};
    find(f, across, up, p, n);
    const vec3 u = norm(projPlane({0, 1, 0}, n));
    return mTrans(p + n * off) * mQuat(qbasis(cross(u, n), u));
  }
  // What swings has its hinge at its front edge (doors), at the windscreen (bonnet) or at the roof (tailgate).
  void hinges(CarModel &o) const {
    for (int e = 0; e < 2; e++) {
      if (c.cut[e].what != (e ? CarShape::DOOR_R : CarShape::DOOR_F)) continue;
      const auto &q = c.cut[e].p;
      const float y = .6f;
      float x = -9;
      for (size_t i = 0; i < q.size(); i++)
        if (const vec4 a = q[i], b = q[(i + 1) % q.size()]; (a.y > y) != (b.y > y)) x = std::max(x, a.x + (b.x - a.x) * (y - a.y) / (b.y - a.y));
      if (vec3 p, n; find(CarShape::SIDE, x, y, p, n)) {
        o.pivot[e ? VP_DOOR_RL : VP_DOOR_FL] = {x, y, .03f - p.z};
        o.pivot[e ? VP_DOOR_RR : VP_DOOR_FR] = {x, y, p.z - .03f};
      }
    }
    o.pivot[VP_HOOD] = {c.bonnet.back().x, c.bonnet.back().y - .02f, 0};
    o.pivot[VP_TRUNK] = {c.crest.back().x, c.crest.back().y - .02f, 0};
  }
  void build(CarModel &o, int lod, Mesh *all = nullptr) {
    lay();
    std::vector<CarShape::Cut> rings;
    if (!lod)
      for (auto &d : c.dish)
        for (float r : {1.f, .74f, .45f}) rings.push_back({CarShape::NET, CarShape::SIDE, CarShape::oval({d.at.x, d.at.y, 0}, d.r.x * r, d.r.y * r)});
    for (auto &q : rings) slice(q, skin);
    for (auto &q : c.cut)
      if (q.far >= lod && q.first <= lod && !q.lr) slice(q, skin);
    const size_t keep = blade.size();
    for (int side = 1; side >= -1; side -= 2) {
      std::vector<Piece> t = skin;
      for (auto &q : c.cut)
        if (q.far >= lod && q.first <= lod && q.lr == side) slice(q, t);
      if (!lod) stitch(t);
      emit(t, side, o, lod, all);
      blade.resize(keep);
    }
    houses(all ? *all : o.body, lod);
    if (all) return wheels(*all);
    fittings(o, lod);
    hinges(o);
    if (lod) return stage(o.body);
    for (auto &g : c.glow)
      for (int side = 1; side >= -1; side -= 2) {
        int l = g.lit;
        if (side < 0) l = l == LT_HEAD_R ? LT_HEAD_L : l == LT_IND_R ? LT_IND_L : l;
        shine(g, side, o.lit[l]);
      }
    cabin(o);
  }
  // The wheels of the far version
  void wheels(Mesh &m) {
    MB b(&m);
    for (int i = 0; i < 4; i++) {
      const float d = i & 1 ? 1.f : -1.f, z = d * (s.track + s.wheelW * .5f);
      const vec3 h{i < 2 ? s.axF : s.axR, s.wheelR, z};
      b.st = S(0x17181a, M_PLAIN, .8f);
      b.cyl(h - vec3{0, 0, d * s.wheelW}, h, s.wheelR, s.wheelR, 10);
      b.st = S(0x8c9094, M_METAL, .4f, 0, .6f);
      b.cyl(h, h + vec3{0, 0, d * .012f}, s.wheelR * .66f, s.wheelR * .60f, 8);
    }
  }
  // What one sees of the inside through the windows of the street version: seats, dashboard and shelf as blocks
  void stage(Mesh &m) {
    const auto &C = c.cabin;
    MB b(&m);
    const float y = s.seat.y;
    auto seat = [&](float x, float z, float w) {
      b.st = dim(C.seat, .8f);
      b.bbox({x - .08f, C.floor, z - w}, {x + .42f, y - .04f, z + w});
      b.bbox({x - .26f, y - .10f, z - w}, {x - .10f, y + .46f, z + w});
      for (float q = -w + .25f; q < w; q += .5f) b.bbox({x - .28f, y + .48f, z + q - .13f}, {x - .18f, y + .66f, z + q + .13f});
    };
    for (float z : {-1.f, 1.f}) seat(s.seat.x, fabsf(s.seat.z) * z, .25f);
    seat(C.rear.x, 0, .55f);
    b.st = dim(C.dashF, .8f);
    b.bbox({C.dash[4].x, C.dash.back().y, -.66f}, {C.dash[0].x, C.dash[1].y - .01f, .66f});
    b.bbox({C.shelfX1, C.shelf - .03f, -.52f}, {C.shelfX0, C.shelf, .52f});
  }
  // The inner walls of the wheel houses and the underside
  void houses(Mesh &m, int lod) {
    MB b(&m);
    b.st = black;
    for (auto &k : blade)
      if (k.c->what == CarShape::ARCH) {
        vec2 mid{0, 0};
        std::vector<vec2> q = k.p;
        for (auto &p : q) p.y = std::max(p.y, c.rib[0].p[0].x + .02f), mid = mid + p * (1.f / q.size());
        for (float z : {k.c->a, -k.c->a}) {
          const uint32_t v = b.vert({mid.x, mid.y, z}, {0, 0, sgn(z)}, {0, 0});
          for (auto &p : q) b.vert({p.x, p.y, z}, {0, 0, sgn(z)}, {0, 0});
          for (size_t i = 0; i < q.size(); i++) b.tri(v, v + 1 + (uint32_t)i, v + 1 + (uint32_t)((i + 1) % q.size()));
        }
      }
    const float y = c.rib[0].p[0].x + .015f, za = .47f;
    auto low = [&](float u) {
      const vec3 p = tub(u, 0);
      return p + vec3{0, .004f, 0};
    };
    auto well = [&](float u) {  // over a wheel
      const float x = low(u).x;
      return fabsf(x - s.axF) < c.arch[0].r || fabsf(x - s.axR) < c.arch[1].r;
    };
    std::vector<vec3> q;  // the edge of the skin from below, wheels left out
    const int n = lod == 2 ? 10 : 24;
    for (int i = 0; i <= n; i++) {
      float u = L * i / n;
      if (i && well(u) != well(L * (i - 1) / n)) {
        float a = L * (i - 1) / n, b_ = u;
        const bool in = well(a);
        for (int k = 0; k < 12; k++) (well((a + b_) * .5f) == in ? a : b_) = (a + b_) * .5f;
        const vec3 p = low(a), w{p.x, p.y, za};
        q.push_back(in ? w : p), q.push_back(in ? p : w);
      }
      const vec3 p = low(u);
      q.push_back(well(u) ? vec3{p.x, p.y, za} : p);
    }
    for (size_t i = 0; i + 1 < q.size(); i++) {
      const vec3 a = q[i], d = q[i + 1], m0{a.x, y, 0}, m1{d.x, y, 0};
      if (fabsf(a.x - d.x) < 1e-4f) continue;
      b.quad(a, d, m1, m0);
      b.quad({a.x, a.y, -a.z}, m0, m1, {d.x, d.y, -d.z});
    }
    if (lod) return;
    b.st = S(0x2a2826, M_METAL, .6f, 0, .3f);
    b.cyl({s.axR, s.wheelR, -s.track + .06f}, {s.axR, s.wheelR, s.track - .06f}, .032f, .032f, 8);
    b.cyl({s.axF, s.wheelR, -s.track + .06f}, {s.axF, s.wheelR, s.track - .06f}, .020f, .020f, 8);
    b.st = S(0x3c3a38, M_METAL, .6f, 0, .25f);
    b.cyl({s.axF - .4f, y - .03f, .1f}, {s.axR + .45f, y - .03f, .1f}, .022f, .022f, 8);
    b.roundBox({s.axR - .34f, y + .055f, .26f}, {.07f, .032f, .15f}, .03f);
  }
  // ---- what is fitted to the skin ----
  // Points on the skin from one place in a view to another, `off` above it
  std::vector<vec3> run(CarShape::From f, vec2 a, vec2 b, int n, float off) const {
    std::vector<vec3> r;
    for (int i = 0; i <= n; i++) {
      const vec2 q = a + (b - a) * ((float)i / n);
      vec3 p, m;
      if (find(f, q.x, q.y, p, m)) r.push_back(p + m * off);
    }
    return r;
  }
  void fittings(CarModel &o, int lod) {
    const Finish trim = S(0x1b1c1e, M_PLAIN, .55f), rubber = S(0x0e0f10, M_PLAIN, .75f), chrome = S(0xced2d6, M_METAL, .16f, 0, .95f);
    for (int e = 0; e < 2; e++) {
      const bool r = e;
      o.plate[e] = place(r ? CarShape::BACK : CarShape::FRONT, 0, (r ? c.plateR : c.plateF).x, (r ? c.plateR : c.plateF).y);
      o.plateOn[e] = r ? c.plateOnR : VP_BUMP_F;
    }
    o.helm = c.cabin.helm, o.helmR = c.cabin.helmR, o.helmTilt = c.cabin.helmTilt, o.floorY = c.cabin.floor;
    {
      vec3 p{0, 1.4f, 0}, n;
      find(CarShape::TOP, s.seat.x - .1f, fabsf(s.seat.z), p, n);
      o.roofY = p.y - .04f;
    }
    for (int side = 1; side >= -1; side -= 2) {
      const float w = (float)side;
      const vec3 m{c.mirror.x, c.mirror.y, c.mirror.z * w}, h = c.mirrorHalf;
      Pen k(&o.part[side > 0 ? VP_DOOR_FR : VP_DOOR_FL]);
      k.m.st = trim;
      k.hy = m.y;
      // the housing: round in front, cut off flat behind, a little fuller towards the outside
      auto shell = [&](float a, float t) {  // t: 0 the rim behind, 1 the tip in front
        const float ca = cosf(a), sa = sinf(a), q = powf(powf(fabsf(ca), 2.8f) + powf(fabsf(sa), 2.8f), -1 / 2.8f), g = t < 1 ? sqrtf(1 - t * t) : 0;
        return m + vec3{(t * 2 - 1) * h.x, sa * q * g * h.y * (1 - .10f * (ca * w < 0)), ca * q * g * h.z};
      };
      if (lod) {
        k.m.roundBox(m, {h.x * .8f, h.y * .9f, h.z * .95f}, .03f);
        continue;
      }
      k.grid(lin(0, TAU, 20), {0, .22f, .45f, .66f, .83f, .95f, 1}, shell);
      k.m.st = black;
      k.grid(lin(0, TAU, 20), {0, 1}, [&](float a, float v) { return lerp(shell(a, 0), m + vec3{-h.x * .95f, 0, 0}, v * .12f) + vec3{v * .012f, 0, 0}; });
      k.m.st = S(0x9fb0bc, M_METAL, .03f, 0, 1);
      const vec3 g = shell(0, 0);
      k.turnFlat({g.x + .010f, m.y, m.z}, {0, 0, h.z * .93f}, {0, h.y * .92f, 0}, 20);
      vec3 p, n;
      if (find(CarShape::SIDE, m.x + .03f, m.y - h.y * .55f, p, n)) {
        p.z *= w, n.z *= w;
        k.m.st = trim;
        const Finish f = k.m.st;
        const vec3 a = p - n * .01f, b = m + vec3{.02f, -h.y * .35f, -w * h.z * .75f};
        Ring r[] = {{a, {.050f, 0, 0}, {0, .032f, 0}, f.col, f.mat, f.rough}, {lerp(a, b, .5f), {.036f, 0, 0}, {0, .026f, 0}, f.col, f.mat, f.rough}, {b, {.040f, 0, 0}, {0, .034f, 0}, f.col, f.mat, f.rough}};
        k.m.loft(r, 3, 12, false);
      }
    }
    if (lod) return;
    for (int side = 1; side >= -1; side -= 2)
      for (auto &b : c.bulb) {
        const bool front = b.at.x > 0;
        const float d = front ? 1.f : -1.f, tl = ::len(b.tail);
        const vec2 t = tl > 0 ? b.tail * (1 / tl) : vec2{0, 0};
        auto rim = [&](float a) {
          const vec2 e{cosf(a), sinf(a)}, q = vec2{e.x * b.r.x, e.y * b.r.y} + b.tail * powf(std::max(0.f, dot(e, t)), 4);
          vec3 p = b.at + vec3{-d * .7071f, 0, .7071f} * q.x + vec3{0, q.y, 0}, n;
          const auto from = front ? CarShape::CORNER_F : CarShape::CORNER_B;
          const vec2 w = flat(view(from), p);
          if (find(from, w.x, w.y, p, n)) p -= n * .008f;
          return p;
        };
        const vec3 D{d * .7071f, 0, .7071f};
        float x = 9;  // the bottom of the bowl lies behind every point of the rim
        for (int i = 0; i < 12; i++) x = std::min(x, dot(rim(TAU * i / 12), D));
        const vec3 p = b.at + D * (x - b.deep * .5f - dot(b.at, D));
        Pen k(front ? &o.part[side > 0 ? VP_LAMP_R : VP_LAMP_L] : &o.body);
        k.m.st = S(0xf2f4f6, M_METAL, front ? .12f : .34f, 0, .62f);
        k.grid(lin(0, TAU, 18), {.14f, .55f, .85f, 1}, [&](float a, float v) {
          const vec3 q = rim(a), w = lerp(p, q, v) - D * (dot(q - p, D) * (v - v * v));
          return vec3{w.x, w.y, w.z * side};
        });
        k.m.st = b.bulb == 1 ? S(0xf08a20, M_PLAIN, .10f, .05f) : b.bulb ? S(0xd2c2a4, M_PLAIN, .2f) : S(0xf4f6f8, M_PLAIN, .06f);
        k.m.ball(vec3{p.x + D.x * .008f, p.y, (p.z + D.z * .008f) * side}, {.014f, .012f, .014f}, 6, 4);
      }
    if (!c.bulb.empty()) o.head = c.bulb[0].at;
    for (auto &b : c.bulb)
      if (b.at.x < 0) o.tail = b.at;
    // ovals in place of a maker's sign
    for (int e = 0; e < 2; e++) {
      const vec2 b = e ? c.badgeR : c.badgeF;
      const float y = b.x;
      if (y <= 0) continue;
      Pen k(&o.part[e ? VP_TRUNK : VP_BUMP_F]);
      k.m.X = place(e ? CarShape::BACK : CarShape::FRONT, 0, y, b.y);
      k.hy = 0;
      k.m.st = chrome;
      k.grid(lin(0, TAU, 24), {0, 1, 2, 3}, [&](float a, float v) {
        static const vec2 q[] = {{1.05f, -.004f}, {1, .005f}, {.88f, .005f}, {.80f, .001f}};
        const vec2 r = q[(int)std::min(3.f, v + .5f)];
        return vec3{cosf(a) * c.badge.x * r.x, sinf(a) * c.badge.y * r.x, r.y};
      });
      k.m.st = S(0x23262a, M_METAL, .25f, 0, .5f);
      k.turnFlat({0, 0, .002f}, {c.badge.x * .85f, 0, 0}, {0, c.badge.y * .85f, 0}, 20);
      k.m.st = chrome;
      const bool tall = c.badge.y > c.badge.x;
      k.m.roundBox({0, 0, .004f}, {tall ? .0045f : c.badge.x * .43f, tall ? c.badge.y * .5f : .0035f, .002f}, .0015f);
    }
    for (auto &q : c.bar) {
      const vec2 d = q.b - q.a, e = vec2{-d.y, d.x} * (q.w / len(d));
      const int n = 1 + (int)(len(d) / .13f);
      const auto lo = run(q.from, q.a - e, q.b - e, n, q.off), hi = run(q.from, q.a + e, q.b + e, n, q.off);
      if (lo.size() != hi.size()) continue;
      const vec3 v = view(q.from).d;
      for (int side = 1; side >= -1; side -= 2) {
        MB m(&o.part[v.x > 0 ? VP_BUMP_F : VP_BUMP_R]);
        m.st = q.f;
        for (size_t i = 0; i + 1 < lo.size(); i++) {
          const vec3 p[4] = {lo[i], lo[i + 1], hi[i + 1], hi[i]};
          uint32_t k[4];
          for (int j = 0; j < 4; j++) k[j] = m.vert({p[j].x, p[j].y, p[j].z * side}, {v.x, .15f, 0}, {0, 0});
          m.tri(k[0], k[1], k[2]), m.tri(k[0], k[2], k[3]);
        }
      }
    }
    for (auto &q : c.stud)
      for (float side : {-1.f, 1.f}) {
        vec3 p, n;
        if (!find(CarShape::TOP, q.at.x, q.at.z, p, n)) continue;
        MB m(&partOf(o, q.on == CarShape::BONNET ? HOOD_ : BODY, 1));
        m.st = q.f;
        m.X = mTrans({p.x, p.y + q.at.y, p.z * side}) * mQuat(qaxis({0, 0, 1}, -atan2f(n.x, n.y)));
        m.roundBox({0, 0, 0}, q.half, q.half.y * .8f);
      }
    for (auto &l : c.lip) {
      Pen k(&partOf(o, l.on == CarShape::GATE ? LID : l.on == CarShape::BUMP_F ? NOSE : l.on == CarShape::BUMP_R ? TAIL_ : BODY, 1));
      k.hy = l.at[0].y - .01f;
      const float d = l.from == CarShape::FRONT ? 1.f : -1.f;
      auto at = [&](float a, float v) {  // a: -1 to 1 across; v: along its section, from the skin above over the edge to the skin below
        const vec2 q = way(l.at, fabsf(a));
        vec3 p, n;
        const float e = 1 - powf(fabsf(a), 4), up = v < .5f ? l.thick : v < 1.5f ? l.thick * .72f : v < 2.5f ? .003f : 0, out = v < .5f || v > 2.5f ? -.004f : l.out * e * (v < 1.5f ? .86f : 1);
        find(l.from, q.x, q.y + up * lerp(.6f, 1.f, e), p, n);
        return vec3{p.x + d * out, p.y, p.z * sgn(a)};
      };
      const float e = l.to / l.at.back().x;
      for (int i = 0; i < 3; i++) {  // over it, its face, below it
        k.m.st = l.f;
        const Cuts V{(float)i, i + 1.f};
        k.grid(cuts(-1, -e, .09f), V, [&](float a, float v) { return at(a, v); });
        k.grid(cuts(e, 1, .09f), V, [&](float a, float v) { return at(a, v); });
        if (i == 1) k.m.st = l.mid;
        k.grid(cuts(-e, e, .16f), V, [&](float a, float v) { return at(a, v); });
      }
    }
    for (auto &w : c.wiper) {
      Pen k(w.from == CarShape::FRONT ? &o.body : &o.part[VP_TRUNK]);
      const auto bl = run(w.from, w.a, w.b, 4, .014f), rb = run(w.from, w.a, w.b, 4, .004f);
      vec3 p, n;
      if (bl.size() < 3 || !find(w.from, w.pivot.x, w.pivot.y, p, n)) continue;
      k.m.st = rubber;
      for (size_t i = 0; i + 1 < bl.size(); i++) k.bar(bl[i], bl[i + 1], .006f, .005f, n);
      for (size_t i = 0; i + 1 < rb.size(); i++) k.bar(rb[i], rb[i + 1], .003f, .006f, n);
      const vec3 m = bl[bl.size() / 2] + n * .008f;
      k.m.st = trim;
      k.bar(p + n * .020f, lerp(p, m, .45f) + n * .030f, .014f, .008f, n);
      k.bar(lerp(p, m, .45f) + n * .030f, m, .009f, .006f, n);
      k.m.cyl(p - n * .01f, p + n * .030f, .020f, .015f, 12);
    }
    if (c.aerial.z < 1) {
      Pen k(&o.body);
      vec3 p, n;
      if (find(CarShape::TOP, c.aerial.x, 0, p, n)) {
        const vec3 up = norm(vec3{-.85f, 1, 0});
        k.m.st = rubber;
        k.m.cyl(p - n * .004f, p + up * .035f, .021f, .007f, 12);
        k.m.cyl(p + up * .03f, p + up * c.aerial.y, .0038f, .0024f, 6);
      }
    }
    {
      Pen k(&o.part[VP_BUMP_R]);
      k.m.st = S(0x9a948a, M_METAL, .30f, 0, .8f);
      k.turn(c.exhaust, {1, 0, 0}, {{.016f, .2f}, {.018f, .02f}, {.018f, 0}, {.021f, 0}, {.021f, .2f}}, 12);
      k.m.st = black;
      k.m.cyl(c.exhaust + vec3{.03f, 0, 0}, c.exhaust + vec3{.04f, 0, 0}, .018f, .018f, 10);
    }
  }

  // ---- inside ----
  // A cushion: x out of its face, y along it, z across. It is fuller at the sides, which are of another cloth, and round at every edge.
  static void pad(Mesh &d, const mat4 &X, float w, float h, float thick, float side, float slim, Finish edge, Finish mid) {
    Pen k(&d);
    k.m.X = X;
    k.hy = h * .5f;
    auto face = [&](float u, float v, float dir) {
      const float a = fabsf(u), b = fabsf(2 * v - 1), r = powf(std::max(0.f, 1 - powf(a, 7)), .5f) * powf(std::max(0.f, 1 - powf(b, 9)), .5f), W = w * (1 - slim * smooth(.45f, 1.f, v));
      const float up = dir > 0 ? side * smooth(.50f, .82f, a) * smooth(1.05f, .7f, b) : 0;
      return vec3{dir * r * thick * .5f + up * r, v * h, u * W};
    };
    const Cuts U = {-1, -.97f, -.84f, -.56f, -.28f, 0, .28f, .56f, .84f, .97f, 1}, V = {0, .025f, .14f, .38f, .62f, .86f, .975f, 1};
    const Cuts Um(U.begin() + 3, U.end() - 3), Ul(U.begin(), U.begin() + 4), Ur(U.end() - 4, U.end());
    k.m.st = mid;
    k.grid(Um, V, [&](float u, float v) { return face(u, v, 1); });
    k.m.st = edge;
    k.grid(Ul, V, [&](float u, float v) { return face(u, v, 1); });
    k.grid(Ur, V, [&](float u, float v) { return face(u, v, 1); });
    k.grid({-1, -.97f, -.8f, .8f, .97f, 1}, {0, .025f, .14f, .86f, .975f, 1}, [&](float u, float v) { return face(u, v, -1); });
  }
  static void chair(Mesh &d, vec3 hip, float w, float rec, Finish edge, Finish mid, bool rest, float len_ = .50f, float back = .60f) {
    pad(d, mTrans({hip.x + .37f, hip.y - .185f, hip.z}) * mQuat(qmul(qaxis({0, 0, 1}, PI / 2 - .14f), quat())), w, len_, .15f, .045f, 0, edge, mid);
    const mat4 B = mTrans({hip.x - .13f, hip.y - .13f, hip.z}) * mQuat(qaxis({0, 0, 1}, rec));
    pad(d, B, w * .98f, back, .13f, .050f, .16f, edge, mid);
    if (!rest) return;
    pad(d, B * mTrans({.010f, back + .035f, 0}), .13f, .17f, .10f, 0, .12f, edge, edge);
    MB m(&d);
    m.X = B;
    m.st = S(0xb8bcc0, M_METAL, .25f, 0, .8f);
    for (float z : {-.05f, .05f}) m.cyl({.005f, back - .03f, z}, {.005f, back + .06f, z}, .0055f, .0055f, 6, false);
  }
  // The inside of the shell: a coarser net with the same windows and doors cut into it, turned over and moved in.
  void lining(CarModel &o) {
    const auto &C = c.cabin;
    CarKit in(c, s, .010f, .22f, .004f);  // pieces this short bend with the metal: in longer ones the lining came through a badly dented door
    in.lay();
    std::vector<Piece> t;
    for (auto &q : in.skin) {
      vec3 m{0, 0, 0};
      for (int i = 0; i < 3; i++) m += q.p[i] / 3;
      if (q.sheet & (HOOD | COWL) || m.x > C.firewall + .12f || (q.sheet == TUB && m.y < C.floor - .06f)) continue;
      t.push_back(q);
    }
    for (auto &k : c.cut)
      if (k.what == CarShape::DOOR_F || k.what == CarShape::DOOR_R || k.what == CarShape::GATE || k.what == CarShape::PANE || k.what == CarShape::SCREEN || (k.what == CarShape::LAMP && !k.first) || k.what == CarShape::ARCH) in.slice(k, t);
    for (int side = 1; side >= -1; side -= 2) {
      auto M = [&](vec3 p) { return vec3{p.x, p.y, p.z * side}; };
      for (auto &q : t) {
        if (q.part == GONE || q.top >= 0) continue;
        const Finish f = q.sheet == ROOF ? C.roof : q.sheet == UPPER ? C.pillar : q.part == FDOOR || q.part == RDOOR ? C.door : C.dashLow;
        Weld &w = on(partOf(o, q.part == NOSE || q.part == TAIL_ ? (int)BODY : q.part, side));
        vec3 p[MAX];
        uint32_t v[MAX];
        for (int i = 0; i < q.n; i++) {
          // towards the middle of the car, so that neighbours stay together at every edge
          p[i] = q.p[i] + norm(vec3{q.p[i].x * .92f - .02f, .80f, 0} - q.p[i]) * lerp(.050f, .028f, smooth(.80f, .95f, q.p[i].y));
          v[i] = w.vert(M(p[i]), M(-q.m[i]), f, {p[i].x, p[i].y});
        }
        for (int i = 1; i + 1 < q.n; i++) side > 0 ? w.m->i.insert(w.m->i.end(), {v[0], v[i + 1], v[i]}) : w.m->i.insert(w.m->i.end(), {v[0], v[i], v[i + 1]});
        for (int b = 0; b < 8 && q.by[b]; b++) {  // the reveal of a window, and the edge of a door
          const Blade &k = in.blade[abs(q.by[b]) - 1];
          if (k.c->what == CarShape::ARCH) continue;
          const Finish e = k.c->what <= CarShape::BUMP_R ? dim(f, .5f) : S(0x101112, M_PLAIN, .7f);
          for (int i = 0; i < q.n; i++) {
            const int j = (i + 1) % q.n;
            if (!in.onEdge(k, flat(k.v, q.p[i])) || !in.onEdge(k, flat(k.v, q.p[j])) || !in.onEdge(k, flat(k.v, (q.p[i] + q.p[j]) * .5f))) continue;
            const vec3 l = norm(cross(q.p[j] - q.p[i], q.m[i]));
            const uint32_t a0 = w.vert(M(p[i]), M(l), e, {0, 0}), b0 = w.vert(M(p[j]), M(l), e, {0, 0}), a1 = w.vert(M(q.p[i] - q.m[i] * .008f), M(l), e, {0, 0}), b1 = w.vert(M(q.p[j] - q.m[j] * .008f), M(l), e, {0, 0});
            side > 0 ? w.m->i.insert(w.m->i.end(), {a1, a0, b0, a1, b0, b1}) : w.m->i.insert(w.m->i.end(), {a1, b0, a0, a1, b1, b0});
          }
        }
      }
    }
  }
  void cabin(CarModel &o) {
    const auto &C = c.cabin;
    lining(o);
    const Finish dkp = S(0x101112, M_PLAIN, .6f), chrome = S(0xced2d6, M_METAL, .2f, 0, .9f), silver = S(0x8f959a, M_METAL, .42f, 0, .55f);
    Pen k(&o.body);
    MB &m = k.m;
    // how wide the room is at a place: to the skin, less the lining
    auto room = [&](float x, float y) {
      vec3 p, n;
      return find(CarShape::SIDE, x, y, p, n) ? p.z - .055f : .6f;
    };
    // ---- the dashboard
    const float zs = s.seat.z, br = .205f;
    const int nd = (int)C.dash.size();
    auto dash = [&](float a, float v) {  // a: -1 to 1 across
      const vec2 q = curve(C.dash, clampf(v, 0, nd - 1.f));
      const float zw = room(std::min(q.x, C.firewall - .02f), std::max(q.y, .45f)), z = a * zw, e = (z - zs) / br, up = fabsf(e) < 1 ? powf(1 - e * e, .7f) : 0, rise = std::max(0.f, 1 - fabsf(v - C.brow) / 1.6f), over = std::max(0.f, 1 - fabsf(v - C.brow) / .9f);
      return vec3{q.x + .05f * a * a * smooth(C.brow - 1.f, C.brow + 1.f, v) - .080f * up * over, q.y + .058f * up * rise, z};
    };
    Cuts A;
    for (float z : {-1.f, -.93f, -.84f, -.76f, -.68f, -.60f, -.52f, -.44f, -.36f, -.28f, -.20f, -.1f, 0.f, .1f, .2f, .35f, .5f, .65f, .8f, .93f, 1.f}) A.push_back(z);
    k.in = false;
    k.hy = .5f;
    m.st = C.dashF;
    k.grid(A, cuts(0, C.brow + .5f, .34f), dash);
    m.st = C.dashLow;
    k.grid(A, cuts(C.brow + .5f, nd - 1.f, .5f), dash);
    // from its front edge to the foot of the windscreen
    m.st = C.dashF;
    k.grid(lin(-1, 1, 12), {0, 1}, [&](float a, float v) {
      if (v == 0) return dash(a, 0);
      vec3 p{C.dash[0].x + .1f, C.dash[0].y, 0}, n;
      const float w = std::min((float)c.side0, fabsf(a) * c.side0);
      p = upper(w, .02f);
      return vec3{p.x - .03f, p.y - .008f, p.z * .95f * sgn(a)};
    });
    // instruments under the hood
    {
      const vec2 f = curve(C.dash, C.brow + 1.35f);
      const vec3 q{f.x - .006f, f.y + .022f, zs}, up = norm(vec3{.16f, 1, 0});
      const mat4 X = mTrans(q) * mQuat(qbasis({0, 0, 1}, up));
      m.X = X;
      m.st = S(0x0c0d0e, M_PLAIN, .5f);
      m.roundBox({0, 0, -.004f}, {.170f, .050f, .006f}, .005f);
      m.X = mat4();
      CarBuild::flag(m, X * mTrans({0, 0, .0035f}), .29f, .082f, CarSigns::dials, .05f);
    }
    // the middle: air, radio, heater
    const float zc = .0f;
    auto front = [&](float z, float v) { return dash(z / room(curve(C.dash, v).x, std::max(.45f, curve(C.dash, v).y)), v); };
    auto vent = [&](float z, float v, float w, float h) {
      const vec3 p = front(z, v), q = front(z, v + .15f), up = norm(p - q);
      const vec3 nn = norm(cross(vec3{0, 0, 1}, up));
      m.st = silver;
      const vec3 f = nn.x < 0 ? nn : -nn;
      auto at = [&](float a, float b, float d) { return p + vec3{0, 0, a} + up * b + f * d; };
      auto ring = [&](float g, float d0, float g1, float d1) {
        k.grid(lin(0, TAU, 20), {0, 1}, [&](float t, float v2) {
          const float gg = v2 ? g1 : g, dd = v2 ? d1 : d0, cx = cosf(t), sx = sinf(t), e = powf(powf(fabsf(cx), 5) + powf(fabsf(sx), 5), -.2f);
          return at(cx * e * w * gg, sx * e * h * gg, dd);
        });
      };
      ring(1.12f, .002f, 1.0f, .007f), ring(1.0f, .007f, .93f, .001f);
      m.st = S(0x060707, M_PLAIN, .9f);
      const uint32_t v0 = m.vert(at(0, 0, .001f), f, {0, 0});
      for (int i = 0; i <= 20; i++) {
        const float t = TAU * i / 20, cx = cosf(t), sx = sinf(t), e = powf(powf(fabsf(cx), 5) + powf(fabsf(sx), 5), -.2f);
        m.vert(at(cx * e * w * .95f, sx * e * h * .95f, .001f), f, {0, 0});
      }
      for (int i = 0; i < 20; i++) m.tri(v0, v0 + 1 + i, v0 + 2 + i);
      m.st = dkp;
      for (int i = -1; i < 2; i++) k.bar(at(-w * .92f, i * h * .5f, .004f), at(w * .92f, i * h * .5f, .004f), .003f, .0015f, up);
    };
    const float vb = C.brow + 1.f;
    vent(zc - .075f, vb, .062f, .036f), vent(zc + .075f, vb, .062f, .036f);
    vent(-room(C.dash[C.brow].x, .85f) + .085f, vb, .052f, .034f), vent(room(C.dash[C.brow].x, .85f) - .085f, vb, .052f, .034f);
    {
      const vec3 p = front(zc, vb + .95f), q = front(zc, vb + 1.05f), up = norm(p - q);
      vec3 f = norm(cross(vec3{0, 0, 1}, up));
      if (f.x > 0) f = -f;
      const mat4 X = mTrans(p + f * .004f) * mQuat(qbasis({0, 0, 1}, up));
      m.X = X;
      m.st = dkp;
      m.roundBox({0, 0, 0}, {.118f, .060f, .010f}, .008f);
      m.X = mat4();
      CarBuild::flag(m, mTrans(p + f * .0155f) * mQuat(qbasis({0, 0, 1}, up)), .200f, .100f, CarSigns::radio, .04f);
      const vec3 h = front(zc, vb + 1.75f);
      m.st = C.dashLow;
      for (float z : {-.07f, 0.f, .07f}) {
        m.st = dkp;
        m.cyl(h + vec3{.01f, 0, z}, h + vec3{0, 0, z} + f * .022f, .023f, .020f, 14);
        m.st = silver;
        m.box(h + vec3{0, .008f, z} + f * .023f, {.0012f, .010f, .0016f});
      }
    }
    // a band along both sides of the dashboard, and the lid of the glove box under it
    auto along = [&](float z0, float z1, float v0, float v1, float up, Finish f) {
      m.st = f;
      k.grid(lin(z0, z1, 6), {v0, v1}, [&](float z, float v) {
        const vec3 p = front(z, v), q = front(z, v + .1f), r = front(z + .02f, v);
        const vec3 n = norm(cross(q - p, r - p));
        return p + (n.x < 0 ? n : -n) * up;
      });
    };
    const float zr = room(C.dash[C.brow].x, .80f) - .015f;
    if (C.strip.col.x > 0)
      for (float q : {-1.f, 1.f}) along(q > 0 ? .155f : -zr, q > 0 ? zr : zs - br - .005f, vb + .62f, vb + 1.0f, .003f, C.strip);
    for (float v : {vb + 1.15f, vb + 2.6f}) along(.165f, zr - .05f, v, v + .05f, .0015f, dkp);
    along(.33f, .41f, vb + 1.25f, vb + 1.55f, .008f, dkp);
    // ---- floor, tunnel, lever, pedals
    const float xr = C.rear.x - .20f;
    m.st = C.carpet;
    for (int i = 0; i < 8; i++) {  // in eight pieces, so that a dent in the sill bends it too: in one piece it came out through the metal
      const float x0 = xr, x1 = s.axF - c.arch[0].r - .01f;
      m.bbox({lerp(x0, x1, i / 8.f), C.floor - .02f, -.70f}, {lerp(x0, x1, (i + 1) / 8.f), C.floor, .70f});
    }
    m.bbox({s.axF - c.arch[0].r - .02f, C.floor - .02f, -.47f}, {C.firewall, C.floor, .47f});
    m.st = black;
    m.bbox({C.firewall - .01f, C.floor, -.62f}, {C.firewall, C.dash[0].y - .03f, .62f});
    m.st = C.carpet;
    k.grid({xr + .1f, C.helm.x - .1f, C.firewall}, {-1, -.8f, -.35f, .35f, .8f, 1}, [&](float x, float a) { return vec3{x, C.floor + .13f * smooth(1, .7f, fabsf(a)), a * .13f}; });
    m.st = C.dashLow;
    m.roundBox({C.helm.x + .02f, C.floor + .145f, 0}, {.24f, .045f, .085f}, .03f);
    m.roundBox({s.seat.x - .02f, C.floor + .15f, 0}, {.17f, .040f, .060f}, .03f);
    const vec3 g{C.helm.x - .04f, C.floor + .19f, 0};
    m.st = S(0x151617, M_CLOTH, .8f);
    k.turn(g, {0, 1, 0}, {{.052f, 0}, {.044f, .018f}, {.034f, .034f}, {.020f, .060f}, {.011f, .085f}}, 14);
    m.st = dkp;
    m.cyl(g + vec3{0, .07f, 0}, g + vec3{-.018f, .165f, 0}, .008f, .007f, 8);
    m.st = S(0x1a1b1c, M_PLAIN, .35f);
    m.ball(g + vec3{-.022f, .185f, 0}, {.022f, .030f, .022f}, 12, 8);
    m.st = dkp;
    m.cyl({s.seat.x + .10f, C.floor + .19f, .012f}, {s.seat.x - .10f, C.floor + .215f, .012f}, .011f, .013f, 8);
    for (int i = 0; i < 3; i++) m.box({C.firewall - .13f + .01f * (i == 2), C.floor + .11f, zs + (i - 1) * .095f + .02f}, {.010f, .038f, i == 2 ? .022f : .032f});
    // ---- column with its stalks
    const vec3 ax = norm(vec3{cosf(C.helmTilt), -sinf(C.helmTilt), 0});
    m.st = C.dashLow;
    m.cyl(C.helm + ax * .035f, C.helm + ax * .30f, .040f, .055f, 12);
    m.st = dkp;
    for (float q : {-1.f, 1.f}) k.bar(C.helm + ax * .06f + vec3{0, 0, q * .03f}, C.helm + ax * .035f + vec3{0, .015f, q * .155f}, .009f, .006f);
    // ---- seats
    for (float q : {-1.f, 1.f}) {
      const vec3 h{s.seat.x, s.seat.y, zs * q};
      chair(o.body, h, .245f, .34f, C.seat, C.seatMid, true);
      m.st = dkp;
      m.bbox({h.x - .14f, C.floor, h.z - .20f}, {h.x + .30f, h.y - .23f, h.z + .20f});
      m.bbox({h.x - .06f, C.floor + .02f, q * .078f - .013f}, {h.x - .02f, h.y + .015f, q * .078f + .013f});  // where the belt clicks in
      m.st = S(0xb02a1c, M_PLAIN, .45f);
      m.bbox({h.x - .058f, h.y + .015f, q * .078f - .011f}, {h.x - .022f, h.y + .022f, q * .078f + .011f});
    }
    if (C.rear.y > 0) {
      const float w = room(C.rear.x, C.rear.y + .2f) - .03f;
      for (float q : {-1.f, 1.f}) chair(o.body, {C.rear.x, C.rear.y, q * w * .5f}, w * .5f, .36f, C.seat, C.seatMid, true, .47f, .55f);
      m.st = S(0x1a1b1d, M_CLOTH, .95f);
      m.bbox({C.rear.x - .10f, C.floor, -w}, {C.rear.x + .32f, C.rear.y - .24f, w});
    }
    if (C.shelf > 0) {
      m.st = S(0x25272a, M_CLOTH, .95f);
      k.grid(lin(-1, 1, 6), {C.shelfX0, C.shelfX1}, [&](float a, float x) { return vec3{x, C.shelf, a * (room(x, C.shelf) + .01f)}; });
      m.bbox({C.shelfX0 + .04f, C.floor + .12f, -.60f}, {C.shelfX1, C.floor + .14f, .60f});
    }
    // ---- mirror and visors
    {
      const vec3 p = upper(0, .86f);
      m.st = dkp;
      m.roundBox({p.x - .085f, p.y - .045f, -.01f}, {.014f, .032f, .115f}, .012f);
      m.cyl({p.x - .07f, p.y - .03f, 0}, {p.x - .02f, p.y, 0}, .010f, .012f, 8);
      m.st = S(0x9fb0bc, M_METAL, .03f, 0, 1);
      m.box({p.x - .1005f, p.y - .045f, -.01f}, {.001f, .026f, .104f});
      m.st = C.roof;
      for (float q : {-1.f, 1.f}) {
        const vec3 v = upper(1.05f, .93f);
        m.X = mTrans({v.x - .12f, v.y - .030f, q * .33f}) * mQuat(qaxis({0, 0, 1}, -.12f));
        m.roundBox({0, 0, 0}, {.075f, .009f, .19f}, .008f);
        m.X = mat4();
      }
    }
    // ---- door cards: arm rest with a pull, winder, loudspeaker
    for (int side = 1; side >= -1; side -= 2)
      for (int e = 0; e < (c.cut[1].what == CarShape::DOOR_R ? 2 : 1); e++) {
        Pen d(&partOf(o, e ? RDOOR : FDOOR, side));
        const float x = e ? C.rear.x + .22f : s.seat.x + .22f, y = s.seat.y + .10f, w = (float)side;
        const vec3 p{x, y, (room(x, y) - .055f) * w};
        d.m.st = C.dashLow;
        d.m.roundBox(p + vec3{0, 0, w * .012f}, {e ? .16f : .22f, .026f, .040f}, .022f);
        d.m.st = dkp;
        d.m.roundBox(p + vec3{.05f, .028f, w * .010f}, {.065f, .006f, .022f}, .005f);
        d.m.st = silver;
        d.m.roundBox({x + (e ? .10f : .20f), y + .125f, (room(x + .15f, y + .12f) - .012f) * w}, {.045f, .012f, .008f}, .006f);
        const vec3 q{x + (e ? -.02f : .16f), C.floor + .16f, (room(x + .1f, C.floor + .16f) - .022f) * w};
        d.m.st = dkp;
        d.m.cyl(q, q - vec3{0, 0, w * .012f}, .078f, .070f, 18);
        const vec3 r{x + .02f, y - .085f, (room(x, y - .085f) - .02f) * w};
        d.m.cyl(r, r - vec3{0, 0, w * .02f}, .020f, .016f, 10);
        d.bar(r - vec3{0, 0, w * .022f}, r + vec3{-.075f, .015f, -w * .026f}, .010f, .005f, {0, 0, 1});
        d.m.ball(r + vec3{-.078f, .015f, -w * .038f}, {.012f, .012f, .014f}, 8, 6);
      }
    // ---- under the bonnet and in the boot, seen when a lid has gone
    CarBuild old(VK_COMPACT, 0, CarBuild::defOf(VK_COMPACT), o);
    old.engineBay(C.firewall + .06f, c.corner - .02f, .50f, c.rib[0].p[0].x + .10f, C.dash[0].y - .14f, 4, 0x2a2c2e);
  }
  // The steering wheel, in the measures of the common one: its rim has the radius 1, x runs along the column away from the driver
  static void helm(Mesh &o) {
    Pen k(&o);
    MB &m = k.m;
    m.st = S(0x131415, M_PLAIN, .5f);
    k.hy = 0;
    k.grid(lin(0, TAU, 32), lin(0, TAU, 8), [&](float a, float t) {
      const vec3 e{0, cosf(a), sinf(a)};
      return e * (1 + cosf(t) * .078f) + vec3{sinf(t) * .085f, 0, 0};
    });
    // the pad in the middle, wider above, and three spokes that grow out of it
    auto pad_ = [&](float a, float v) {
      const float ca = cosf(a), sa = sinf(a), q = powf(powf(fabsf(ca), 3.2f) + powf(fabsf(sa), 3.2f), -1 / 3.2f), g = v < 1 ? 1.f : v < 2 ? .86f : 0;
      const float y = sa * q * .36f * g - .02f, z = ca * q * (.43f + .10f * sa) * g;
      return vec3{v < .5f ? .20f : v < 1.5f ? .02f : -.035f, y, z};
    };
    m.st = S(0x1a1b1d, M_PLAIN, .6f);
    k.grid(lin(0, TAU, 28), {0, 1, 2, 3}, [&](float a, float v) { return pad_(a, v < .5f ? 0.f : v < 1.5f ? 1.f - 1e-4f : v < 2.5f ? 1.5f : 2.f); });
    m.st = S(0x55595d, M_METAL, .4f, 0, .4f);
    k.turnFlat({-.040f, 0, 0}, {0, 0, .085f}, {0, .058f, 0}, 16);
    k.grid(lin(0, TAU, 24), {.215f, .235f}, [&](float a, float r) { return vec3{-.036f, sinf(a) * r, cosf(a) * r}; });
    m.st = S(0x5a5e62, M_METAL, .5f, 0, .25f);
    for (float a : {.10f, PI - .10f, -PI / 2}) {
      const vec3 e{0, sinf(a), cosf(a)}, t{0, cosf(a), -sinf(a)};
      const bool low = a < 0;
      k.grid({0, .4f, .75f, 1}, {-1, -.55f, .55f, 1}, [&](float r, float w) {
        const float wide = lerp(low ? .12f : .17f, low ? .075f : .11f, smooth(0, 1, r));
        return e * lerp(.26f, .97f, r) + t * (w * wide) + vec3{lerp(.05f, .0f, r) + (fabsf(w) > .6f ? .035f : 0), 0, 0};
      });
    }
  }
};
