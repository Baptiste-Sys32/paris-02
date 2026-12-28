// The car kit. Included by gridlock.cpp after the older cars, whose pieces (engine, boot, axles) it uses; the models are in car_NAME.inc, see cars_table.inc.
//
// How a model is made. Its CarShape holds measures only: the outline from above, sections of the side at a few places of it, the lines of the roof, and what is cut
// into that skin, as outlines in the view in which it was measured: doors and windows from the side, lamps and grille from in front or from a corner.
// CarKit turns them into meshes. It lays a net of smooth surfaces over the car, fine or coarse as the distance asks, and cuts every outline through the net like a
// knife. So neighbours always share their edges, a shut line is a real gap with a lit edge on both sides, and one outline serves all distances.
//
// The frame: x ahead of the middle of the car, y up from the road, z to the right. The right half is made and mirrored; what is on one side only says so.

struct CarKit;
struct CarShape {
  typedef std::vector<vec2> Line;
  typedef std::vector<vec3> Line3;
  // ---- the skin ----
  Line plan;  // {x, z}: the widest outline from above, from the middle of the nose round the right side to the middle of the tail
  float even = 0;  // which way is inside of the plan: 0 at right angles to it; more: evened out over that many metres either way, for noses with sharp corners, where lines
                   // far inside would cross
  struct Rib {
    vec2 at;  // a place on the plan; the nearest one counts
    Line p;   // the section there from the underside up to where glass, bonnet or lid begin: {height, how far inside the plan}. All ribs have equally many points,
              // and a point means the same line along the car in each of them
  };
  std::vector<Rib> rib;
  std::vector<int> fold;  // points of the ribs at which the skin has an edge
  std::vector<int> foldFar;  // which of them the far version holds; empty: all
  float slack = 1;        // how much farther than usual the net may lie off the surface: for big cars full of curves
  std::vector<int> spare;        // lines along the car which only the near version has to hold, for sides made of many of them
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
  bool square = false;     // the roof goes straight across from side to side, for posts at very uneven steps: without it such a roof sags in the middle
  Line bonnet;             // {x, y}: its middle, from the nose to the cowl
  float corner, bonnetRound;  // x at which its front edge meets its side edge; as round
  Line cowl;                  // {z, x}: its rear edge, from the middle out
  // A car with a boot lid or a bed: its rear window ends at the front of that, and the posts behind side1 stand free like those of the windscreen. Without it (deck
  // empty) the rear window and the gate go down to the side: hatchbacks, estates, vans.
  Line deck;                 // {x, y}: the middle of the lid, from its front edge to the tail
  float cornerR, deckRound;  // as corner and bonnetRound
  Line deckFront;            // {z, x}: its front edge, from the middle out
  float gutter = .004f;      // how deep the joint before it lies
  bool chassis = false;      // a lorry, whose skin is that of the cab: what lies under it and behind it its own file makes
  float span = 1;            // how much longer than usual the edges of the net may be: for long flat sides
  struct Bed {
    float x0 = 0, x1 = 0, z = 0, floor = 0;  // of a pick-up: from (behind) to (ahead), half its width, height of its bottom. In place of the lid
    Finish f;
  } bed;
  bool steel = false;            // bare brushed steel: all that is paint in the lists below becomes that
  std::vector<unsigned> paints;  // what it was sold in; one listed twice is twice as common. Empty: the common ones, see Garage::paintFor
  // ---- what is cut into it, in this order ----
  enum What : uint8_t {
    DOOR_F, DOOR_R, BONNET, GATE, BUMP_F, BUMP_R,  // moving parts, with a gap round them
    SEAM,    // a gap only
    ARCH,    // a wheel opening. a: how far in the wheel house goes (z)
    LAYER,   // another finish. a: how far it stands out, below 0 how far it is sunk in
    PANE,    // glass in a side window or door, or from above in the roof. a: how far it is sunk in; f, if it is an M_PANE: tinted glass
    SCREEN,  // the windscreen; from behind, the rear window
    LAMP,    // a hollow behind a cover: f. a: how deep; less than 30 mm: a thin one that follows the skin, for bars of light that go round a corner
    NET,     // nothing but more corners there
    HOLE,    // a way through the skin, for doors that a model makes itself. a: how deep its frame is, f: what that is made of; none in the far version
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
  // The numbers of the descriptions as they stand there, in mm: x from the foremost point backwards. const C::Mm q{4600};  q.side({{1411, 941}, {1376, 794, -1}, ...})
  struct Mm {
    float length;
    float x(float a) const { return (length * .5f - a) * .001f; }
    Line line(std::initializer_list<vec2> q) const {  // {x, h}
      Line o;
      for (auto &p : q) o.push_back({x(p.x), p.y * .001f});
      return o;
    }
    Outline side(std::initializer_list<vec3> q) const {  // {x, h, radius}
      Outline o;
      for (auto &p : q) o.push_back({x(p.x), p.y * .001f, 0, p.z > 0 ? p.z * .001f : p.z});
      return o;
    }
    Outline front(std::initializer_list<vec3> q) const {  // {z, h, radius}, also from behind
      Outline o;
      for (auto &p : q) o.push_back({0, p.y * .001f, p.x * .001f, p.z > 0 ? p.z * .001f : p.z});
      return o;
    }
    Outline corner(std::initializer_list<vec4> q) const {  // {x, h, z, radius}
      Outline o;
      for (auto &p : q) o.push_back({x(p.x), p.y * .001f, p.z * .001f, p.w > 0 ? p.w * .001f : p.w});
      return o;
    }
  };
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
  static Outline oval(vec3 c, float w, float h, float square = 0, vec3 across = {1, 0, 0}, int n = 12) {
    Outline o;
    for (int i = 0; i < n; i++) {
      const float t = TAU * i / n, k = powf(powf(fabsf(cosf(t)), 2 + square * 4) + powf(fabsf(sinf(t)), 2 + square * 4), -1 / (2 + square * 4));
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
  struct Press {
    From from;
    Line p;       // seen from there: {x, y}, {z, y} or, from above, {x, z}
    float w, up;  // half its width; how far it stands out, below 0 a groove
    float soft = 1;  // 1 round, towards 0 with a flat top
  };  // a line pressed into the metal: on bonnets, along a side
  std::vector<Press> press;
  struct Bulb {
    vec3 at;  // the middle of its reflector on the skin
    vec2 r;   // half its width and height, seen from the corner
    float deep;
    int bulb;  // 0 clear, 1 orange, 2 a pale one that hardly shows before it burns, 3 the same behind red glass, where the whole bowl looks red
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
  vec3 headAt{0, 0, 0}, tailAt{0, 0, 0};  // where its beams come from, if that is no bulb: bars of light
  vec3 mirror, mirrorHalf;  // middle and half axes of the housing; none if these are 0
  bool mirrorFlat = false;  // a housing of today: flat below with a black tray and a sharp edge round it, its back falling to the front
  Finish mirrorF = S(0x1b1c1e, M_PLAIN, .55f);
  float mirrorArm = 1;       // how thick its foot is; below 1 a thin arm of the same metal as the housing, as on old cars
  vec2 plateF, plateR;      // number plates: height, and how far they stand off the skin
  vec2 badgeF, badgeR;      // and of the ovals above them
  vec2 badge = {.040f, .027f};  // half their width and height
  vec3 aerial;              // {x of its foot, its length, z of its foot}; none if z is over 1
  int plateOnR;             // the part the rear one is screwed to, -1: the body
  float plateRz = 0;        // how far to the right of the middle it is: vans have it on one of their two rear doors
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
  struct Grille {
    From from;
    Outline p;  // the opening, as it was cut
    enum Kind { SQUARES, DIAMONDS, SLATS, POSTS, BRICKS } kind;
    float pitch, w, off;  // from one bar to the next (BRICKS and SQUARES: and twice that across), half the width of a bar, how far off the skin: below 0 inside
    Finish f;
    float across = 2;  // width of a hole for one of height 1
  };  // a pattern of flat bars in an opening, or, close under the cover, the ribs of a tail lamp
  std::vector<Grille> grille;
  struct Slat {
    From from;
    Line p;           // {height, half its length}: the lowest, some between, the highest
    int n;
    float out, deep, thick;  // how far their middle stands off the skin, their depth and thickness
    float lean;       // 0: they lie flat, 1.57: along the skin
    Finish f;
    What on;
  };  // blades across: over the rear window of a DeLorean
  std::vector<Slat> slat;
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
  struct Wing {
    Line back;              // {z, x}: its rear edge from the middle out; none if empty
    Line top, deep;         // {z, height of that edge}, {z, from there to its front edge}, at the same places
    float thick = .014f, foot = .5f;  // z of the two struts under it
    Finish f, under, light; // light: a strip in its rear edge
    float to = 0;           // how far out that goes
    float board = 0;        // half the width of a black board that closes the gap below it
  } wing;  // a blade that stands free over the rear window, on the tailgate
  vec3 exhaust{0, 0, 0};  // the end of the pipe; none if x is 0
  float pipe = .018f;     // its radius
  std::vector<vec3> pipes;  // more of them
  // Wheels: up to three designs; one listed twice is twice as common
  struct Rim {
    int ws = -1;  // WS_*: one of the older designs as it is
    enum Kind { SPOKES, HOLES } kind = SPOKES;  // HOLES: a cap or a disc with openings
    int n = 5;
    float in = .20f, out = .22f;  // SPOKES: half the width at the hub and at the rim. HOLES: half the size of an opening, along the radius and across. All in rim radii
    float at = .70f;              // HOLES: where their middle lies
    float egg = 0;                // HOLES: 0 an oval, above 0 wider outside, below 0 wider inside
    float square = 2;             // HOLES: 2 an oval, 4 and more with corners
    float twist = 0, pair = 0;    // how far they lean round the wheel, in radians from the middle to the rim, openings too; SPOKES: the angle between the two of a pair
    float dome = 0;               // how far the middle stands out (above 0) or lies back, in half widths of the tyre
    float rim = .64f;             // its radius, in tyre radii: 15 inch with 65 % tyres .60, 17 inch with 45 % .72
    int nuts = 4;
    Finish f = S(0xb6bbc0, M_METAL, .26f, 0, .88f), cap = S(0x2a2c2f, M_PLAIN, .4f);  // cap: the small lid in the middle
    float capR = .14f;
    std::function<void(Mesh &, float, float)> face;  // near version: what a design needs that is neither spokes nor holes; it gets the radius of the rim and half the width of the tyre
    Finish disc = S(0x8a8c8e, M_METAL, .35f, 0, .8f);  // of the brake, seen between the spokes
  };
  std::vector<Rim> rims;
  vec3 sizeF{1, 1, 1}, sizeR{1, 1, 1};  // tyres that are not alike: radius, radius, width, by the ones in its row
  float tuck = 0;  // how far the wheels stand further in than its row says: the row also decides how it drives, and that must not change
  enum Swing { HINGE, GULL, SCISSOR, SLIDE };
  Swing swing[2] = {HINGE, HINGE};  // the front door on the left, on the right
  vec3 hinge{0, 0, 0};              // where the right one turns, if it is not found by itself (at the front edge; in the roof for GULL): SCISSOR needs it
  enum Engine { AHEAD, BEHIND, NO_ENGINE } engine = AHEAD;  // the last two: a boot under the bonnet
  int cylinders = 4;
  struct Cabin {
    vec3 helm;                  // middle of the steering wheel
    float helmR, helmTilt;      // its radius, how far it leans
    float floor, firewall;      // height of the carpet, x of the wall behind the pedals
    Line dash;                  // {x, y}: section of the dashboard from the windscreen down to the knees
    int brow;                   // the point of it that rises over the instruments
    bool plain = false;         // an electric car of today: it does not rise, a pale band and a slot for the air run across it, a wide console stands between the seats
    float belt;                 // the lining is plastic below this height at the pillars, cloth above
    vec3 rear;                  // the hip of who sits on the bench
    vec3 third{0, 0, 0};        // and on two seats behind that
    bool whole = false;         // backs and head rests of the seats are one piece, without rods
    float bench = 0;            // half its width; 0: from wall to wall. For cars whose sides lean in over its back
    float shelf, shelfX0, shelfX1;  // parcel shelf: height, from, to
    float wall = 0;             // x of a wall behind the seats: vans. None if it is 0
    int spokes = 3;             // of the steering wheel: 2, 3 or 4; 5: flat below, a pad in the middle and a silver V under it; 1: a thin one of wood with three bare spokes, for old cars; 6: a thin one with a single flat arm
    bool bare = false;          // an old plain car: no head rests, nothing between the seats, no arm rests on the doors, mirrors on a stem of its own
    vec4 screen{0, 0, 0, 0};    // {x, height of its middle, half its width, half its height}: a big display that stands before the dashboard
    float screenZ = 0;
    bool dials = true, radio = true, vents = true;
    bool heads = true;          // head rests on the front seats: old cars have none
    float ventCorners = 5;      // shape of the openings for air: 5 a box with round corners, 2 a circle
    bool own = false;           // no car at all inside: the kit makes the lining, everything else its own file (buses)
    enum Lever { STICK, AUTOMATIC, NO_LEVER } lever = STICK;
    Finish dashF, dashLow, seat, seatMid, door, pillar, roof, carpet, strip;  // strip: a band along the dashboard, none if it is black
  } cabin;
  std::vector<vec4> places;  // {hip, the way he faces: 0 ahead}: where passengers may sit, in buses
  std::function<void(CarKit &, CarModel &, int, Mesh *)> more;  // what no other car has: drawn by its own file, after everything else. version, and in the far one the mesh for all of it
};

struct CarKit {
  typedef std::function<vec3(float, float)> Surf;
  enum Part : uint8_t { TUB = 1, UPPER = 2, ROOF = 4, HOOD = 8, COWL = 16, DECK = 32, SHELF = 64 };  // which of the surfaces a piece came from
  static const int MAX = 16;
  // The three versions, near, street and far: tol, most and fine
  static constexpr float TOL[3] = {.0030f, .015f, .042f}, MOST[3] = {.16f, 1.1f, 9}, FINE[3] = {.0016f, .010f, .028f};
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
  std::vector<vec3> lid[2];        // the edge of the bonnet as the net has it, from the middle of the nose to the middle of the cowl and beyond; the same of the boot lid
  CarKit(const CarShape &shape, const VehSpec &spec, float tol_, float most_, float fine_) : c(shape), s(spec), tol(tol_ * (tol_ < .01f ? shape.slack : lerp(1.f, shape.slack, .2f))), most(most_ * shape.span), fine(fine_) { surfaces(); }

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
  struct End {
    CarShape::Line mid, edge;
    float round, um, u0, u1;  // um: the middle of nose or tail; u0, u1: the corners of the lid there and at the glass, all as places on the plan
  } end[2];  // the bonnet and the boot lid, both from the end of the car towards the glass
  bool deck() const { return !c.deck.empty(); }
  bool has(CarShape::What w) const {
    for (auto &k : c.cut)
      if (k.what == w) return true;
    return false;
  }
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
    if (const int w = (int)(c.even / L * N); w > 0) {
      std::vector<vec2> q(pn, pn + N + 1);
      for (int i = 0; i <= N; i++) {
        vec2 a{0, 0};
        for (int k = -w; k <= w; k++) {
          const int j = i + k;
          a = a + (j < 0 ? vec2{q[-j].x, -q[-j].y} : j > N ? vec2{q[2 * N - j].x, -q[2 * N - j].y} : q[j]) * (1 + cosf(PI * k / (w + 1)));
        }
        pn[i] = norm(a);
      }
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
    end[0] = {c.bonnet, c.cowl, c.bonnetRound, 0};
    if (deck()) end[1] = {{c.deck.rbegin(), c.deck.rend()}, c.deckFront, c.deckRound, L};
    for (int i = 0; i <= (int)deck(); i++) {
      End &e = end[i];
      const float x = i ? c.cornerR : c.corner;
      float w = 0;  // how wide the car is up to there: a corner is never near the middle, but the nose of an old car may be narrow altogether
      for (auto &q : c.plan)
        if (i ? q.x <= x : q.x >= x) w = std::max(w, fabsf(q.y));
      w = std::min(.3f, w * .8f);
      e.u0 = nearest({x, .7f}, [&](float a) { const vec3 t = tub(a, top()); return vec2{t.x, t.z > w ? .7f : 0.f}; });
      e.u1 = nearest({e.edge.back().y, e.edge.back().x}, [&](float a) { const vec3 t = tub(a, top()); return vec2{t.x, t.z}; });
      const vec3 on = tub(e.u1, top());  // the corner given is never quite on the skin: a gap would stand open there
      e.edge.back() = {on.z, on.x};
    }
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
        if (deck()) p.push_back(mir(c.post[n - 2].foot));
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
  // How far along the middle of the roof one has come where the side has come as far as q
  float abreast(float q) const {
    const float x0 = upper((float)c.side0, 1).x, x1 = upper((float)c.side1, 1).x, x = lerp(c.crest[0].x, c.crest.back().x, (upper(lerp((float)c.side0, (float)c.side1, q), 1).x - x0) / (x1 - x0));
    float lo = 0, hi = 1;
    for (int i = 0; i < 16; i++) {
      const float t = (lo + hi) / 2;
      (way(c.crest, t).x > x ? lo : hi) = t;
    }
    return (lo + hi) / 2;
  }
  vec3 roof(float a, float b) const {
    const float w0 = (float)c.side0, w1 = (float)c.side1;
    vec3 p = coons([&](float q) { return along(c.crest, c.square ? abreast(q) : q); }, [&](float q) { return upper(lerp(w0, w1, q), 1); }, [&](float q) { return upper(w0 * q, 1); }, [&](float q) { return upper(rear(q), 1); }, c.round, a, fabsf(b));
    p.z *= sgn(b);
    return p;
  }
  float rear(float q) const {  // the post at that share of the rear window, 0 in the middle, 1 at the corner
    return deck() ? lerp((float)c.post.size() - 1, (float)c.side1, q) : inverse(lerp(L, postU[c.side1], q));
  }
  // The bonnet (0) or the boot lid (1). a: 0 at the end of the car, 1 at the glass; b: 0 in the middle, 1 at the side
  vec3 cover(int which, float a, float b) const {
    const End &d = end[which];
    const vec3 e = tub(d.u1, top()), m0{d.mid.back().x, d.mid.back().y, 0};
    vec3 p = coons([&](float q) { return along(d.mid, q); }, [&](float q) { return tub(lerp(d.u0, d.u1, q), top()); }, [&](float q) { return tub(lerp(d.um, d.u0, q), top()); },
                   [&](float q) { const vec2 t = way(d.edge, q); return vec3{t.y, lerp(m0.y, e.y, powf(q, d.round)), t.x}; }, d.round, a, fabsf(b));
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
        if (q.sheet != COWL && q.sheet != SHELF) v.push_back({q.p[i], &q, i});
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
    const float tp = top(), uc = end[0].u0, uh = end[0].u1, ua = postU[c.side0], ub = postU[c.side1], ue = deck() ? end[1].u0 : ub, ud = end[1].u1;
    const auto round = [&](float u) { return (inverse(u) - c.side0) / (c.side1 - c.side0); };
    const Surf side = [&](float u, float v) { return tub(u, v); }, wall = [&](float u, float h) { return upper(inverse(u), h); }, front = [&](float w, float h) { return upper(w, h); };
    const Surf over = [&](float u, float b) { return roof(round(u), b); }, bonnet = [&](float u, float b) { return cover(0, (u - uc) / (uh - uc), b); };
    const auto trough = [&](int e, float t, float k) {  // between a lid and the glass; its end lies on the edge of the wing
      const float ug = e ? ub : ua, u1 = end[e].u1;
      const vec3 p = lerp(cover(e, 1, t), upper(e ? rear(t) : t * c.side0, 0), k), d = tub(lerp(u1, ug, k), tp) - lerp(tub(u1, tp), tub(ug, tp), k);
      return p + d * powf(t, 4) - vec3{0, (e ? c.gutter : .02f) * sinf(k * PI) * (1 - powf(t, 4)), 0};
    };
    const Surf boot = [&](float u, float b) { return cover(1, (u - ue) / (ud - ue), b); }, cowl = [&](float t, float k) { return trough(0, t, k); }, joint = [&](float t, float k) { return trough(1, t, k); };
    const std::vector<float> X = knots({0, 1}, deck() ? 18 : 17, [&](float x, int k) {  // across
      return k < 5 ? side(uc * x, tp * k / 4) : k < 10 ? side(lerp(L, ue, x), tp * (k - 5) / 4) : k < 12 ? front(rear(x), k - 10.5f) : k < 14 ? front(c.side0 * x, k - 12.5f) : k < 16 ? over(lerp(ua, ub, .3f + .4f * (k - 14)), x) : k < 17 ? bonnet((uc + uh) * .5f, x) : boot((ud + ue) * .5f, x);
    });
    std::vector<float> must{uc, uh, (uh + ua) * .5f, ua, ub}, U, V;
    if (deck()) must.insert(must.end(), {(ub + ud) * .5f, ud, ue});
    const bool far = tol > .02f;  // there only the corners are held, the rest falls where it falls
    for (int k = c.side0 + 1; k < c.side1; k++)
      if (!far) must.push_back(postU[k]);
    std::sort(must.begin(), must.end());
    const std::vector<float> M = knots(must, 9, [&](float u, int k) { return k < 7 ? side(u, tp * k / 6) : wall(deck() ? clampf(u, ua, ub) : std::max(u, ua), (k - 7) * .7f); });
    for (float x : X)
      if (x < 1) U.push_back(uc * x);
    U.insert(U.end(), M.begin(), M.end());
    for (size_t i = X.size() - 1; i-- > 0;) U.push_back(lerp(L, ue, X[i]));
    const std::vector<int> &hold = c.foldFar.empty() ? c.fold : c.foldFar;
    for (int k = 0; k <= (int)tp; k++)
      if ((!far && (tol < .01f || std::find(c.spare.begin(), c.spare.end(), k) == c.spare.end())) || !k || k == (int)tp || std::find(hold.begin(), hold.end(), k) != hold.end()) V.push_back((float)k);
    V = knots(V, 9, [&](float v, int k) { return side(L * (k + .5f) / 9, v); });
    const std::vector<float> H = knots({0, 1}, 8, [&](float h, int k) { return k ? wall(lerp(ua, deck() ? ub : L, (k - 1) / 6.f), h) : front(0, h); });
    std::vector<float> W, Wr, Us, Ur, Uh, Ud;
    for (float x : X) W.push_back(x * c.side0);
    for (float x : X) Wr.push_back(rear(x));
    for (float u : U) {
      if (u >= ua - 1e-4f && (!deck() || u <= ub + 1e-4f)) Us.push_back(u);
      if (deck() && u >= ud - 1e-4f && u <= ue + 1e-4f) Ud.push_back(u);
      if (u >= ua - 1e-4f && u <= ub + 1e-4f) Ur.push_back(u);
      if (u >= uc - 1e-4f && u <= uh + 1e-4f) Uh.push_back(u);
    }
    const auto mid = [](vec3 p) { return vec3{p.x * .5f, p.y - .3f, 0}; };
    // seen from the middle at its own height; high up from below, or the inner slope of a wing that stands over the lid beside it would be taken for its underside
    sheet(side, U, V, TUB, [](vec3 p) { return vec3{p.x * .75f, p.y - (p.y > .6f ? .3f : 0), 0}; }, c.fold);
    sheet(front, W, H, UPPER, mid);
    sheet(wall, Us, H, UPPER, mid);
    sheet(over, Ur, X, ROOF, [](vec3 p) { return vec3{p.x, 0, p.z}; });
    sheet(bonnet, Uh, X, HOOD, [](vec3 p) { return vec3{p.x - .4f, 0, p.z}; });
    sheet(cowl, X, {0, .5f, 1}, COWL, [](vec3 p) { return vec3{p.x, 0, p.z}; });
    if (deck()) {
      sheet(front, Wr, H, UPPER, mid);
      if (!c.bed.z) sheet(boot, Ud, X, DECK, [](vec3 p) { return vec3{p.x + .4f, 0, p.z}; });
      sheet(joint, X, {0, .5f, 1}, SHELF, [](vec3 p) { return vec3{p.x, 0, p.z}; });
    }
    blend();
    for (int e = 0; e <= (int)deck(); e++) {
      const Surf &f = e ? boot : bonnet;
      auto &o = lid[e];
      const float a = e ? ue : uc, b = e ? ud : uh;
      std::vector<float> s = e ? Ud : Uh;
      if (e) std::reverse(s.begin(), s.end());
      o.clear();
      for (float x : X)
        if (x < 1) o.push_back(f(a, x));
      for (float u : s) o.push_back(f(u, 1));
      for (size_t i = X.size() - 1; i-- > 0;) o.push_back(f(b, X[i]));
      o.push_back({o.back().x, 0, -.1f}), o.push_back({o[0].x, 0, -.1f});
    }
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
    int sheets = c_.sheets;
    if (c_.p.empty()) {  // the whole lid. Where another cut of the same part goes on over the edge of nose or tail there is no gap between the two
      const int e = c_.what == CarShape::GATE;
      bool on = false;
      for (auto &q : c.cut) on |= q.what == c_.what && !q.p.empty();
      const auto &d = lid[e];
      if (on) sheets &= e ? DECK : HOOD;
      for (size_t i = 0; i < d.size(); i++) {
        vec3 p = d[i];
        const vec3 w = tub(end[e].u0, top());
        if (on && (p.x - w.x) * (e ? -1 : 1) >= -1e-4f && p.y > 0) p.x = w.x + (e ? -.4f : .4f);
        if (on && i + 1 == d.size()) p.x = w.x + (e ? -.4f : .4f);
        k.p.push_back(flat(k.v, p));
        if (on && len(d[i] - w) < 1e-4f) k.p.back() = flat(k.v, w), k.p.insert(k.p.end() - 1, flat(k.v, w + vec3{e ? -.4f : .4f, 0, 0}));
      }
    } else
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
      if (hi.x < k.lo.x - EPS || lo.x > k.hi.x + EPS || hi.y < k.lo.y - EPS || lo.y > k.hi.y + EPS || dot(nn, k.v.d) < .16f * q.n || !(q.sheet & sheets)) {
        out.push_back(q);
        // the middle of a tailgate that is drawn from the side: seen along its face, but it goes with the rest
        if (c_.what == CarShape::GATE && c_.from == CarShape::SIDE && q.sheet & (TUB | UPPER) && fabsf(dot(nn, k.v.d)) < .16f * q.n) {
          bool all = true;
          for (int i = 0; i < q.n; i++) all &= within(k.p, flat(k.v, q.p[i]));
          if (all) take(out.back(), id);
        }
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
  void stitch(std::vector<Piece> &skin) const {
    std::vector<vec3> v;
    auto pressed = [&](const Piece &q) {  // the same where a line is pressed into the metal: without it dark slits open along the line
      for (auto &d : c.press)
        if (const View w = view(d.from); dot(q.m[0], w.d) > .1f)
          for (int i = 0; i < q.n; i++)
            for (size_t k = 0; k + 1 < d.p.size(); k++) {
              const vec2 e = d.p[k + 1] - d.p[k], a = flat(w, q.p[i]) - d.p[k];
              if (len(a - e * clampf(dot(a, e) / dot(e, e), 0, 1)) < d.w) return true;
            }
      return false;
    };
    for (auto &q : skin)
      if (q.by[0] || pressed(q))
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
    else if (k.what == CarShape::ARCH || k.what == CarShape::HOLE)
      a.part = GONE;
    else if (k.what != CarShape::SEAM && k.what != CarShape::NET)
      a.top = (int16_t)(id - 1), a.off += k.what == CarShape::LAMP ? 0 : k.a;
  }
  // Between those corners it lies in the middle of a lamp: a gap that was cut before the lamp, as that of a bonnet which reaches down on both sides of it, ends there
  bool inLamp(const Piece &q, int i, int j) const {
    if (q.top < 0 || blade[q.top].c->what != CarShape::LAMP) return false;
    const Blade &k = blade[q.top];
    return !onEdge(k, flat(k.v, (q.p[i] + q.p[j]) * .5f));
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
    if (across < 0 && (from == CarShape::FRONT || from == CarShape::BACK)) {  // on the left half, the mirror picture of the right one: the second wiper stands there
      const bool ok = find(from, -across, up, p, n);
      p.z = -p.z, n.z = -n.z;
      return ok;
    }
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
    if (best < -1e8f && across == 0 && from != CarShape::SIDE) {  // right on the seam of the two halves rounding can miss both: a hair beside it is as good
      const bool ok = find(from, .002f, up, p, n);
      p.z = 0;
      return ok;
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
    if (q.sheet == ROOF) return o.pane[VP_GLASS_R];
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
    auto hollow = [&](int top, vec3 p, vec3 n) {
      const CarShape::Cut &c = *blade[top].c;
      if (c.a < .03f) return p - n * c.a;
      const vec4 h = heart[top];
      const bool front = c.from == CarShape::FRONT || c.from == CarShape::CORNER_F;
      const vec3 m{p.x, h.y / h.w, h.z / h.w};
      return lerp(p, m, .10f) + vec3{front ? -c.a : c.a, front ? -c.a * .25f : 0, 0};  // under the slope of the bonnet
    };
    for (auto &q : skin) {
      if (q.part == GONE) continue;
      const CarShape::Cut *top = q.top >= 0 ? blade[q.top].c : nullptr;
      const bool own = top && top->f.mat == M_PANE;  // tinted
      Finish f = !top ? q.sheet == COWL ? S(0x141516, M_PLAIN, .8f) : paint : top->what == CarShape::PANE || top->what == CarShape::SCREEN ? (lod == 2 ? dark : own ? top->f : glass) : top->what == CarShape::LAMP && lod ? top->plain : top->f;
      const bool eye = top && top->what == CarShape::LAMP && (top->from == CarShape::FRONT || top->from == CarShape::CORNER_F);  // a headlamp comes off by itself
      Mesh &host = all ? *all : eye ? o.part[side > 0 ? VP_LAMP_R : VP_LAMP_L] : partOf(o, q.part, side);
      const bool pane = top && (top->what >= CarShape::PANE) && !(top->what == CarShape::LAMP && lod);
      Weld &w = on(all ? *all : pane ? paneOf(o, q, *top, side) : host), &h = on(host);
      vec3 p[MAX], n[MAX], out[MAX];
      for (int i = 0; i < q.n; i++) p[i] = q.p[i], n[i] = q.m[i], out[i] = {0, 0, 0};
      uint16_t at[8] = {};  // which corners lie on the outline
      for (int b = 0; b < 8 && q.by[b]; b++) {
        const Blade &k = blade[abs(q.by[b]) - 1];
        if (lod && k.c->what != CarShape::ARCH && k.c->what != CarShape::LAYER && k.c->what != CarShape::HOLE) continue;
        const float g = lod ? 0 : gap(k.c->what) * .5f;
        for (int i = 0; i < q.n; i++) {
          vec2 d;
          if (!onEdge(k, flat(k.v, q.p[i]), &d)) continue;
          at[b] |= (uint16_t)(1 << i);
          if (g <= 0 || inLamp(q, i, i)) continue;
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
      if (!lod)
        for (auto &d : c.press)  // lines pressed into the metal
          if (const View v = view(d.from); !pane && dot(q.m[0], v.d) > .1f)
            for (int i = 0; i < q.n; i++) {
              const vec2 a = flat(v, q.p[i]);
              float best = 1e9f;
              vec2 to{0, 0};
              for (size_t k = 0; k + 1 < d.p.size(); k++) {
                const vec2 e = d.p[k + 1] - d.p[k], w = a - d.p[k] - e * clampf(dot(a - d.p[k], e) / dot(e, e), 0, 1);
                if (const float l = len(w); l < best) best = l, to = w;
              }
              const float t = best / d.w;
              if (t >= 1) continue;
              const float s = std::max(.05f, d.soft), h = t < 1 - s ? 1 : powf(1 - powf((t - 1 + s) / s, 2), 2), z = t < 1 - s ? 0 : -4 * ((t - 1 + s) / s) * (1 - powf((t - 1 + s) / s, 2)) / s;
              p[i] += q.m[i] * (d.up * h);
              if (best > 1e-5f) n[i] = norm(n[i] - (v.a * to.x + v.b * to.y) * (d.up * z / d.w / best));
            }
      for (int i = 0; i < q.n; i++) p[i] = p[i] + out[i] + q.m[i] * q.off;
      poly(w, p, n, q.n, f);
      if (top && top->what == CarShape::LAMP && !lod) {
        vec3 fp[MAX];
        for (int i = 0; i < q.n; i++) fp[i] = hollow(q.top, p[i], n[i]);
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
            wall(h, p[i], p[j], hollow(q.top, p[i], n[i]), hollow(q.top, p[j], n[j]), a, b_, n[i], n[j], false);
          };
          if (what <= CarShape::SEAM) {
            if (inLamp(q, i, j)) continue;
            const Finish own = pane ? black : f;
            if (top && top->what == CarShape::LAMP)
              well();  // in place of the dark wall, which would show through the cover as a thick black rim
            else {
              // the turned-in edge is a dull dark flange: clear coat in a gap one pixel wide would sparkle in the sun
              const bool paint = own.mat == M_CARPAINT;
              const Finish rim = S(0x1a1b1c, M_PLAIN, .7f);
              wall(h, p[i], p[j], p[i] - n[i] * .017f, p[j] - n[j] * .017f, paint ? rim : dim(own, .40f), paint ? dim(rim, .3f) : dim(own, .04f), li, lj, true);
            }
            // the lip under the other side of the gap. None at the foot of the windscreen, where the metal bends up and it would stick out; round a bonnet it hangs lower, for the same reason
            const vec3 low{0, what == CarShape::BONNET ? .012f : 0, 0};
            const float up = k.c->from == CarShape::TOP && what != CarShape::BONNET ? 0.f : 1.f;  // nor does it climb under a boot lid: beside a steep tail it would come out as a black shard
            if (!inside && q.sheet != COWL) wall(h, p[i] - n[i] * .017f, p[j] - n[j] * .017f, p[i] - n[i] * .018f + vec3{li.x, std::min(li.y, up), li.z} * .012f - low, p[j] - n[j] * .018f + vec3{lj.x, std::min(lj.y, up), lj.z} * .012f - low, black, black, n[i], n[j], false);
          } else if (what == CarShape::ARCH) {
            if (inside) continue;
            const vec3 a1 = p[i] - vec3{0, 0, .022f}, b1 = p[j] - vec3{0, 0, .022f};
            if (!lod) wall(h, p[i], p[j], a1, b1, dim(f, .8f), dim(f, .5f), li, lj, true);
            Weld &z = on(all ? *all : o.body);
            wall(z, lod ? p[i] : a1, lod ? p[j] : b1, {p[i].x, p[i].y, k.c->a}, {p[j].x, p[j].y, k.c->a}, black, black, li, lj, false);
          } else if (what == CarShape::HOLE) {
            if (!inside) wall(h, p[i], p[j], p[i] - n[i] * k.c->a, p[j] - n[j] * k.c->a, k.c->f, dim(k.c->f, .6f), li, lj, false);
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
    // the half that is made may end a hair beside the middle
    if (!mirrored(f, across, up, p, n) && mirrored(f, across + .002f, up, p, n) && across == 0) p.z = 0;
    const vec3 u = norm(projPlane({0, 1, 0}, n));
    return mTrans(p + n * off) * mQuat(qbasis(cross(u, n), u));
  }
  // Words on the paint, a picture of the atlas that follows the skin. lo, hi: its corners as seen from there, {x, y} or {z, y}; lr: 1 the right side, -1 the left one
  void print(Mesh &d, CarShape::From f, vec2 lo, vec2 hi, vec4 uv, int lr = 1, float off = .004f, int nx = 8, int ny = 3) const {
    MB m(&d);
    m.st = S(0xffffff, M_SIGN, .4f);
    bool there = true;
    auto at = [&](float a, float b) {  // a: from left to right for whoever reads it
      const bool back = f == CarShape::FRONT || (f == CarShape::SIDE && lr < 0);
      const float x = lerp(back ? hi.x : lo.x, back ? lo.x : hi.x, a), s = f == CarShape::SIDE ? lr : sgn(x);
      vec3 p{0, 0, 0}, n{0, 0, 1};
      there &= find(f, f == CarShape::SIDE ? x : std::max(.002f, fabsf(x)), lerp(lo.y, hi.y, b), p, n);
      p = p + n * off;
      return vec3{p.x, p.y, f != CarShape::SIDE && fabsf(x) < .002f ? 0 : p.z * s};
    };
    for (int j = 0; j < ny; j++)
      for (int i = 0; i < nx; i++) {
        const float a0 = i / (float)nx, a1 = (i + 1) / (float)nx, b0 = j / (float)ny, b1 = (j + 1) / (float)ny;
        there = true;
        const vec3 p0 = at(a0, b0), p1 = at(a1, b0), p2 = at(a1, b1), p3 = at(a0, b1);
        if (there) m.quadUV(p0, p1, p2, p3, {lerp(uv.x, uv.z, a0), lerp(uv.y, uv.w, b0), lerp(uv.x, uv.z, a1), lerp(uv.y, uv.w, b1)});
      }
  }
  // What swings has its hinge at its front edge (doors), in the roof (doors that go up), at the windscreen (bonnet) or at the roof or the rear window (tailgate, lid).
  void hinges(CarModel &o) const {
    for (int e = 0; e < 2; e++) {
      const float y = .6f;
      float x = -9, z = 9;
      for (auto &k : c.cut) {
        if (k.what != (e ? CarShape::DOOR_R : CarShape::DOOR_F)) continue;
        const auto &q = k.p;
        for (size_t i = 0; i < q.size(); i++)
          if (const vec4 a = q[i], b = q[(i + 1) % q.size()]; k.from == CarShape::SIDE && (a.y > y) != (b.y > y)) x = std::max(x, a.x + (b.x - a.x) * (y - a.y) / (b.y - a.y));
        if (k.from == CarShape::TOP)
          for (auto &a : q) z = std::min(z, a.z);
      }
      vec3 h{0, 0, 0}, n;
      if (!e && len(c.hinge) > 0) h = c.hinge;
      else if (!e && c.swing[1] == CarShape::GULL && z < 9) find(CarShape::TOP, s.seat.x, z, h, n), h.y -= .015f;
      else if (x > -9 && find(CarShape::SIDE, x, y, h, n)) h.z -= .03f;
      if (len(h) > 0) o.pivot[e ? VP_DOOR_RL : VP_DOOR_FL] = {h.x, h.y, -h.z}, o.pivot[e ? VP_DOOR_RR : VP_DOOR_FR] = h;
    }
    o.pivot[VP_HOOD] = {c.bonnet.back().x, c.bonnet.back().y - .02f, 0};
    o.pivot[VP_TRUNK] = c.bed.z ? vec3{c.plan.back().x + .04f, c.bed.floor, 0} : deck() ? vec3{c.deck[0].x, c.deck[0].y - .02f, 0} : vec3{c.crest.back().x, c.crest.back().y - .02f, 0};
  }
  // How a front door stands open, about its hinge h. open: 0 to 1 the left one, below 0 the right one
  static mat4 doorAt(const CarShape &c, vec3 h, int side, float open) {
    const float t = fabsf(open);
    if (c.swing[side] == CarShape::SLIDE) return mTrans({-1.05f * smooth(.08f, 1, t), 0, (side ? .065f : -.065f) * smooth(0, .15f, t)});
    return mTrans(h) * mQuat(c.swing[side] == CarShape::GULL ? qaxis({1, 0, 0}, 1.32f * open) : c.swing[side] == CarShape::SCISSOR ? qaxis({0, 0, 1}, -1.18f * t) : qaxis({0, 1, 0}, -1.12f * open)) * mTrans(-h);
  }
  void build(CarModel &o, int lod, Mesh *all = nullptr) {
    lay();
    std::vector<CarShape::Cut> rings;
    if (!lod)
      for (auto &d : c.dish)
        for (float r : {1.f, .74f, .45f}) rings.push_back({CarShape::NET, CarShape::SIDE, CarShape::oval({d.at.x, d.at.y, 0}, d.r.x * r, d.r.y * r)});
    if (!lod)
      for (auto &d : c.press)
        for (float w : {1.f, std::max(.05f, 1 - d.soft * .55f)}) {  // two bands along the line, so that there are corners where it rises
          CarShape::Outline o;
          const int n = (int)d.p.size();
          const View v = view(d.from);
          for (int e = 1; e >= -1; e -= 2)
            for (int i = 0; i < n; i++) {
              const int k = e > 0 ? i : n - 1 - i;
              const vec2 t = norm(d.p[std::min(n - 1, k + 1)] - d.p[std::max(0, k - 1)]), p = d.p[k] + vec2{-t.y, t.x} * (d.w * w * e) + t * (k == 0 ? -d.w * w : k == n - 1 ? d.w * w : 0);
              const vec3 q = v.a * p.x + v.b * p.y;
              o.push_back({q.x, q.y, q.z, i && i + 1 < n ? -1.f : 0.f});
            }
          rings.push_back({CarShape::NET, d.from, o});
        }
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
    if (c.bed.z) tray(all ? *all : o.body, all ? *all : o.part[VP_TRUNK], lod);
    if (all) {
      wheels(*all);
      if (c.more) c.more(*this, o, lod, all);
      return bare(o, all);
    }
    fittings(o, lod);
    hinges(o);
    if (lod) {
      stage(o.body);
      if (c.more) c.more(*this, o, lod, nullptr);
      return bare(o, nullptr);
    }
    for (auto &g : c.glow)
      for (int side = 1; side >= -1; side -= 2) {
        int l = g.lit;
        if (side < 0) l = l == LT_HEAD_R ? LT_HEAD_L : l == LT_IND_R ? LT_IND_L : l;
        shine(g, side, o.lit[l]);
      }
    cabin(o);
    if (c.more) c.more(*this, o, lod, nullptr);
    bare(o, nullptr);
  }
  // Steel in place of paint: the colour of the car does not reach it, and the grain of the brush runs along the car
  void bare(CarModel &o, Mesh *all) const {
    if (!c.steel) return;
    const Finish st = S(0xb4b7b9, M_METAL, .44f, 0, .93f);
    const vec2 nose = c.bonnet.front(), cowl = c.bonnet.back();
    auto comb = [&](Mesh &m) {
      for (auto &v : m.v)
        if (v.m[0] == M_CARPAINT) {
          v.m[0] = M_METAL, v.m[1] = MB::b8(st.rough), v.m[3] = MB::b8(st.param);
          v.c[0] = (uint8_t)(v.c[0] * st.col.x), v.c[1] = (uint8_t)(v.c[1] * st.col.y), v.c[2] = (uint8_t)(v.c[2] * st.col.z);
          // Height and width count against each other, as the skin falls outwards: added up they would stand still on the shoulder of a wing, and the lines would fan out
          // there. What the bonnet falls towards the nose is taken off, or they would run across it.
          const float fall = (cowl.y - nose.y) * clampf((v.p.x - cowl.x) / (nose.x - cowl.x), 0.f, 1.f) * smooth(.35f, .85f, v.n.y);
          v.uv = {v.uv.x * .35f, (v.p.y + fall - fabsf(v.p.z) * .7f) * 110};  // fine: a third of it looked like corrugated iron from the driver's seat
        }
    };
    if (all) return comb(*all);
    comb(o.body);
    for (auto &p : o.part) comb(p);
  }
  // The open bed of a pick-up: its rails, its walls and its floor; gate: the inside of the tailgate
  void tray(Mesh &m, Mesh &gate, int lod) {
    MB b(&m);
    const auto &B = c.bed;
    const Finish f = B.f, in = S(B.f.col * .62f, B.f.mat, B.f.rough);
    const float ue = end[1].u0, ud = end[1].u1, tp = top();
    const int n = lod == 2 ? 1 : 6;
    for (float w : {-1.f, 1.f}) {
      b.st = f;
      for (int i = 0; i < n; i++) {
        const vec3 a = tub(lerp(ud, ue, (float)i / n), tp), d = tub(lerp(ud, ue, (i + 1.f) / n), tp);
        const vec3 a1{a.x, a.y + .012f, B.z}, d1{d.x, d.y + .012f, B.z};
        const auto Q = [&](vec3 p) { return vec3{p.x, p.y, p.z * w}; };
        w > 0 ? b.quad(Q(a), Q(d), Q(d1), Q(a1)) : b.quad(Q(a1), Q(d1), Q(d), Q(a));
        b.st = in;
        const vec3 a2{a.x, B.floor, B.z}, d2{d.x, B.floor, B.z};
        w > 0 ? b.quad(Q(a1), Q(d1), Q(d2), Q(a2)) : b.quad(Q(a2), Q(d2), Q(d1), Q(a1));
        b.st = f;
      }
    }
    const float yf = tub(ud, tp).y + .012f, yr = tub(ue, tp).y;
    b.st = in;
    b.quad({B.x1, B.floor, -B.z}, {B.x1, B.floor, B.z}, {B.x0, B.floor, B.z}, {B.x0, B.floor, -B.z});  // the floor
    b.quad({B.x1, B.floor, B.z}, {B.x1, B.floor, -B.z}, {B.x1, yf, -B.z}, {B.x1, yf, B.z});              // the wall behind the cab
    b.st = f;
    b.quad({B.x1, yf, B.z}, {B.x1, yf, -B.z}, {B.x1 + .10f, yf, -B.z}, {B.x1 + .10f, yf, B.z});
    if (lod < 2)
      for (float w : {-1.f, 1.f}) b.bbox({s.axR - .42f, B.floor, w > 0 ? B.z - .16f : -B.z}, {s.axR + .42f, B.floor + .16f, w > 0 ? B.z : -B.z + .16f});  // over the wheels
    MB t(&gate);
    t.st = f;
    const int g = lod ? 1 : 8;  // near in eight pieces, so that it bends with the skin: in one piece it came out through a dent
    for (int i = 0; i < g; i++) t.bbox({B.x0 - .05f, B.floor, lerp(-B.z, B.z, (float)i / g)}, {B.x0, yr + .008f, lerp(-B.z, B.z, (i + 1.f) / g)});
  }
  // The wheels of the far version
  void wheels(Mesh &m) {
    MB b(&m);
    for (int i = 0; i < 4; i++) {
      const float d = i & 1 ? 1.f : -1.f, z = d * (s.track + s.wheelW * .5f - c.tuck);
      const vec3 k = i < 2 ? c.sizeF : c.sizeR, h{i < 2 ? s.axF : s.axR, s.wheelR * k.x, z};
      b.st = S(0x17181a, M_PLAIN, .8f);
      b.cyl(h - vec3{0, 0, d * s.wheelW}, h, s.wheelR * k.x, s.wheelR * k.x, 10);
      b.st = S(0x8c9094, M_METAL, .4f, 0, .6f);
      if (!c.rims.empty() && c.rims[0].f.col.y < .3f) b.st = c.rims[0].f;  // black wheels stay black far away
      b.cyl(h, h + vec3{0, 0, d * .012f}, s.wheelR * .66f, s.wheelR * .60f, 8);
    }
  }
  // What one sees of the inside through the windows of the street version: seats, dashboard and shelf as blocks
  void stage(Mesh &m) {
    const auto &C = c.cabin;
    if (C.own) return;
    MB b(&m);
    const float y = s.seat.y;
    auto seat = [&](float x, float z, float w) {
      b.st = dim(C.seat, .8f);
      b.bbox({x - .08f, C.floor, z - w}, {x + .42f, y - .04f, z + w});
      b.bbox({x - .26f, y - .10f, z - w}, {x - .10f, y + .46f, z + w});
      if (C.whole) b.st = dim(C.seatMid, .85f);
      for (float q = -w + .25f; q < w && C.heads; q += .5f) b.bbox({x - .28f, y + (C.whole ? .44f : .48f), z + q - .13f}, {x - .18f, std::min(y + .66f, s.cy + s.half.y - .06f), z + q + .13f});  // under a low roof they are cut short
    };
    for (float z : {-1.f, 1.f}) seat(s.seat.x, fabsf(s.seat.z) * z, .25f);
    if (C.rear.y > 0) seat(C.rear.x, 0, .55f);
    b.st = dim(C.dashF, .8f);
    b.bbox({C.dash[4].x, C.dash.back().y, -.66f}, {C.dash[0].x, C.dash[1].y - .01f, .66f});
    if (C.shelf > 0) b.bbox({C.shelfX1, C.shelf - .03f, -.52f}, {C.shelfX0, C.shelf, .52f});
    if (C.wall != 0) {  // not wider than the van is at its head: it stood out of sides that lean inwards
      const float y1 = s.cy + s.half.y - .15f;
      vec3 p{0, 0, .83f}, n;
      find(CarShape::SIDE, C.wall, y1 - .03f, p, n);
      b.bbox({C.wall - .03f, C.floor, -std::min(.8f, p.z - .03f)}, {C.wall, y1, std::min(.8f, p.z - .03f)});
    }
  }
  // The inner walls of the wheel houses and the underside
  void houses(Mesh &m, int lod) {
    MB b(&m);
    b.st = black;
    for (auto &k : blade)
      if (k.c->what == CarShape::ARCH && k.c->far >= lod && k.c->first <= lod) {
        vec2 mid{0, 0};
        std::vector<vec2> q = k.p;
        for (auto &p : q) p.y = std::max(p.y, c.rib[0].p[0].x + .02f), mid = mid + p * (1.f / q.size());
        for (float z : {k.c->a, -k.c->a}) {
          const uint32_t v = b.vert({mid.x, mid.y, z}, {0, 0, sgn(z)}, {0, 0});
          for (auto &p : q) b.vert({p.x, p.y, z}, {0, 0, sgn(z)}, {0, 0});
          for (size_t i = 0; i < q.size(); i++) b.tri(v, v + 1 + (uint32_t)i, v + 1 + (uint32_t)((i + 1) % q.size()));
        }
      }
    if (c.chassis) return;
    const float y = (c.cabin.own ? s.cy - s.half.y : c.rib[0].p[0].x) + .015f, za = .47f;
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
      const vec3 a = q[i], d = q[i + 1], m0{a.x, std::max(y, a.y + .01f), 0}, m1{d.x, std::max(y, d.y + .01f), 0};
      if (fabsf(a.x - d.x) < 1e-4f) continue;
      b.quad(a, d, m1, m0);
      b.quad({a.x, a.y, -a.z}, m0, m1, {d.x, d.y, -d.z});
    }
    if (lod || c.cabin.own) return;
    b.st = S(0x2a2826, M_METAL, .6f, 0, .3f);
    b.cyl({s.axR, s.wheelR, -s.track + .06f}, {s.axR, s.wheelR, s.track - .06f}, .032f, .032f, 8);
    b.cyl({s.axF, s.wheelR, -s.track + .06f}, {s.axF, s.wheelR, s.track - .06f}, .020f, .020f, 8);
    b.st = S(0x3c3a38, M_METAL, .6f, 0, .25f);
    b.cyl({s.axF - .4f, y - .03f, .1f}, {s.axR + .45f, y - .03f, .1f}, .022f, .022f, 8);
    b.roundBox({s.axR - .34f, y + .055f, .26f}, {.07f, .032f, .15f}, .03f);
  }
  // ---- what is fitted to the skin ----
  // find() knows the right half only. Seen from in front or behind a place left of the middle is that on the right, mirrored: without this every wiper that lies
  // or turns on the left was missing
  bool mirrored(CarShape::From f, float across, float up, vec3 &p, vec3 &n) const {
    const bool left = across < 0 && (f == CarShape::FRONT || f == CarShape::BACK);
    if (!find(f, left ? -across : across, up, p, n)) return false;
    if (left) p.z = -p.z, n.z = -n.z;
    return true;
  }
  // Points on the skin from one place in a view to another, `off` above it
  std::vector<vec3> run(CarShape::From f, vec2 a, vec2 b, int n, float off) const {
    std::vector<vec3> r;
    for (int i = 0; i <= n; i++) {
      const vec2 q = a + (b - a) * ((float)i / n);
      vec3 p, m;
      if (mirrored(f, q.x, q.y, p, m)) r.push_back(p + m * off);
    }
    return r;
  }
  void fittings(CarModel &o, int lod) {
    const Finish trim = c.mirrorF, plastic = S(0x1b1c1e, M_PLAIN, .55f), rubber = S(0x0e0f10, M_PLAIN, .75f), chrome = S(0xced2d6, M_METAL, .16f, 0, .95f);
    for (int e = 0; e < 2; e++) {
      const bool r = e;
      o.plate[e] = place(r ? CarShape::BACK : CarShape::FRONT, r ? c.plateRz : 0, (r ? c.plateR : c.plateF).x, (r ? c.plateR : c.plateF).y);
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
      if (h.x <= 0) continue;
      Pen k(&o.part[side > 0 ? VP_DOOR_FR : VP_DOOR_FL]);
      k.m.st = trim;
      k.hy = m.y;
      // the housing: round in front, cut off flat behind, a little fuller towards the outside; that grows evenly, a jump in the middle would show as a notch
      auto shell = [&](float a, float t) {  // t: 0 the rim behind, 1 the tip in front
        const float ca = cosf(a), sa = sinf(a), q = powf(powf(fabsf(ca), 2.8f) + powf(fabsf(sa), 2.8f), -1 / 2.8f), g = t < 1 ? sqrtf(1 - t * t) : 0;
        return m + vec3{(t * 2 - 1) * h.x, sa * q * g * h.y * (.95f + .05f * ca * w), ca * q * g * h.z};
      };
      if (lod) {
        k.m.roundBox(m, {h.x * .8f, h.y * .9f, h.z * .95f}, .03f);
        continue;
      }
      auto wedge = [&](float a, float t) {
        const float ca = cosf(a), sa = sinf(a), q = powf(powf(fabsf(ca), 3.6f) + powf(fabsf(sa), 3.6f), -1 / 3.6f), y = sa > 0 ? sa * q * (1 - .14f * smooth(-.1f, -.9f, ca * w)) : sa * q * .74f;
        return m + vec3{(t * 2 - 1) * h.x, h.y * (-.36f + (y + .36f) * sqrtf(std::max(0.f, 1 - powf(t, 2.4f)))), ca * q * h.z * lerp(.74f, 1.f, sqrtf(std::max(0.f, 1 - t * t * t)))};
      };
      const vec3 mid = m + vec3{0, h.y * (c.mirrorFlat ? .12f : 0.f), 0};
      auto rim = [&](float a) { return c.mirrorFlat ? wedge(a, 0) : shell(a, 0); };
      const Cuts R = lin(0, TAU, c.mirrorFlat ? 32 : 20);
      if (c.mirrorFlat) {
        const Cuts T = {0, .25f, .50f, .70f, .85f, .95f, 1};
        k.grid(lin(-.70f, PI + .70f, 21), T, wedge);
        k.m.st = plastic;
        k.grid(lin(PI + .70f, TAU - .70f, 7), T, wedge);
      } else
        k.grid(R, {0, .22f, .45f, .66f, .83f, .95f, 1}, shell);
      k.m.st = black;
      k.grid(R, {0, 1}, [&](float a, float v) { return lerp(rim(a), mid + vec3{-h.x * .95f, 0, 0}, v * .12f) + vec3{v * .012f, 0, 0}; });
      k.m.st = S(0x9fb0bc, M_METAL, .03f, 0, 1);
      const vec3 g = rim(0);
      if (c.mirrorFlat)
        k.grid(R, {0, 1}, [&](float a, float v) { return vec3{g.x + .010f, 0, 0} + lerp(vec3{0, rim(a).y, rim(a).z}, vec3{0, mid.y, mid.z}, v < .5f ? .08f : 1.f); });
      else
        k.turnFlat({g.x + .010f, m.y, m.z}, {0, 0, h.z * .93f}, {0, h.y * .92f, 0}, 20);
      vec3 p, n;
      if (!c.cabin.bare && find(CarShape::SIDE, m.x + .03f, m.y - h.y * (c.mirrorFlat ? .9f : .55f), p, n)) {
        p.z *= w, n.z *= w;
        const float t = c.mirrorArm;
        k.m.st = t < 1 ? trim : plastic;
        const Finish f = k.m.st;
        const vec3 a = p - n * .01f, b = m + vec3{.02f, -h.y * (c.mirrorFlat ? .68f : .35f), -w * h.z * (c.mirrorFlat ? .5f : .75f)};
        const float low = c.mirrorFlat ? .55f : 1.f;
        Ring r[] = {{a, {.050f * t, 0, 0}, {0, .032f * t * low, 0}, f.col, f.mat, f.rough}, {lerp(a, b, .5f), {.036f * t, 0, 0}, {0, .026f * t * low, 0}, f.col, f.mat, f.rough}, {b, {.040f * t, 0, 0}, {0, .034f * t * low, 0}, f.col, f.mat, f.rough}};
        k.m.loft(r, 3, 12, false);
      }
    }
    if (!c.wing.back.empty() && lod < 2) {
      const auto &w = c.wing;
      Pen k(&partOf(o, LID, 1));
      const float e = w.back.back().x;
      auto at = [&](float z, float v) {  // v: round its section, 0 the lower rear edge, 1 the upper one, 2 on top, 3 the front edge, 4 below
        size_t i = 1;
        while (i + 1 < w.back.size() && fabsf(z) > w.back[i].x) i++;
        const float t = i - 1 + clampf((fabsf(z) - w.back[i - 1].x) / (w.back[i].x - w.back[i - 1].x), 0, 1), x = curve(w.back, t).y, y = curve(w.top, t).y, d = curve(w.deep, t).y;
        const vec3 P[6] = {{x + .004f, y - w.thick, z}, {x, y, z}, {x + d * .5f, y + .010f, z}, {x + d, y + .002f, z}, {x + d * .5f, y - w.thick * .7f, z}, {x + .004f, y - w.thick, z}};
        const float q = clampf(v, 0, 5);
        const int j = std::min((int)q, 4);
        return lerp(P[j], P[j + 1], q - j);  // without steps, or the net finds no slope there and its light is wrong
      };
      const Cuts Z = lod ? Cuts{-e, -e * .8f, 0, e * .8f, e} : cuts(-e, e, .12f);
      k.m.st = w.f;
      k.hy = -9;
      k.grid(Z, {1, 2, 3}, at);
      k.m.st = w.under;
      k.hy = 9;
      k.grid(Z, {3, 4, 5}, at);
      k.hy = w.top[0].y;
      k.grid(Z, {0, 1}, at);
      if (w.to > 0) {
        k.m.st = w.light;
        k.grid(cuts(-w.to, w.to, .1f), {0, 1}, [&](float z, float v) { return at(z, v) + vec3{-.002f, v < .5f ? .003f : -.003f, 0}; });
      }
      k.m.st = S(0x0c0d0f, M_PLAIN, .4f);
      if (w.board > 0)
        k.grid(lin(-w.board, w.board, lod ? 4 : 12), {0, 1}, [&](float z, float v) {
          vec3 p = at(z, 4), n;
          const vec3 a = p;
          find(CarShape::TOP, a.x, std::max(.01f, fabsf(z)), p, n);
          return vec3{a.x, lerp(p.y - .012f, a.y + .003f, v), z};
        });
      for (float q : {-w.foot, w.foot}) {
        vec3 p, n;
        const vec3 a = at(q, 4);
        if (find(CarShape::TOP, a.x, fabsf(q), p, n)) k.m.bbox({a.x - .030f, p.y - .01f, q - .008f}, {a.x + .026f, a.y + .004f, q + .008f});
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
        k.m.st = b.bulb == 3 ? S(0xc8323a, M_METAL, .34f, 0, .40f) : S(0xf2f4f6, M_METAL, front ? .12f : .34f, 0, .62f);
        k.grid(lin(0, TAU, 18), {.14f, .55f, .85f, 1}, [&](float a, float v) {
          const vec3 q = rim(a), w = lerp(p, q, v) - D * (dot(q - p, D) * (v - v * v));
          return vec3{w.x, w.y, w.z * side};
        });
        k.m.st = b.bulb == 1 ? S(0xf08a20, M_PLAIN, .10f, .05f) : b.bulb == 3 ? S(0xb03a30, M_PLAIN, .2f) : b.bulb ? S(0xd2c2a4, M_PLAIN, .2f) : S(0xf4f6f8, M_PLAIN, .06f);
        k.m.ball(vec3{p.x + D.x * .008f, p.y, (p.z + D.z * .008f) * side}, {.014f, .012f, .014f}, 6, 4);
      }
    if (!c.bulb.empty()) o.head = c.bulb[0].at;
    for (auto &b : c.bulb)
      if (b.at.x < 0) o.tail = b.at;
    if (c.headAt.x > 0) o.head = c.headAt;
    if (c.tailAt.x < 0) o.tail = c.tailAt;
    // ovals in place of a maker's sign
    for (int e = 0; e < 2; e++) {
      const vec2 b = e ? c.badgeR : c.badgeF;
      const float y = b.x;
      if (y <= 0) continue;
      Pen k(&o.part[e ? VP_TRUNK : y > c.bonnet[0].y + .015f ? VP_HOOD : VP_BUMP_F]);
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
    auto strip = [&](CarShape::From from, vec2 a, vec2 b, float w, float off, const Finish &f) {
      const vec2 d = b - a, e = vec2{-d.y, d.x} * (w / len(d));
      const int n = 1 + (int)(len(d) / .13f);
      const auto lo = run(from, a - e, b - e, n, off), hi = run(from, a + e, b + e, n, off);
      if (lo.size() != hi.size()) return;
      const vec3 v = view(from).d;
      for (int side = 1; side >= -1; side -= 2) {
        MB m(v.x > .1f ? &o.part[VP_BUMP_F] : v.x < -.1f ? &o.part[VP_BUMP_R] : from == CarShape::TOP && a.x > c.bonnet.back().x ? &o.part[VP_HOOD] : &o.body);  // on top or on a side it must not go with a lost bumper
        m.st = f;
        for (size_t i = 0; i + 1 < lo.size(); i++) {
          const vec3 p[4] = {lo[i], lo[i + 1], hi[i + 1], hi[i]};
          uint32_t k[4];
          for (int j = 0; j < 4; j++) k[j] = m.vert({p[j].x, p[j].y, p[j].z * side}, {v.x, .15f, 0}, {0, 0});
          m.tri(k[0], k[1], k[2]), m.tri(k[0], k[2], k[3]);
        }
      }
    };
    for (auto &q : c.bar) strip(q.from, q.a, q.b, q.w, q.off, q.f);
    for (auto &q : c.grille) {
      const auto area = chain(q.p, view(q.from));
      vec2 lo{1e9f, 1e9f}, hi{-1e9f, -1e9f};
      for (auto &p : area) lo = {std::min(lo.x, p.x), std::min(lo.y, p.y)}, hi = {std::max(hi.x, p.x), std::max(hi.y, p.y)};
      const bool front = q.from == CarShape::FRONT || q.from == CarShape::BACK;
      if (front) lo.x = std::max(lo.x, 0.f);
      auto line = [&](vec2 a, vec2 b, float off) {  // what of it lies in the opening
        std::vector<float> t{0, 1};
        for (size_t i = 0; i < area.size(); i++) {
          const vec2 p = area[i], e = area[(i + 1) % area.size()] - p, d = b - a, w = p - a;
          const float k = d.x * e.y - d.y * e.x;
          if (fabsf(k) < 1e-9f) continue;
          const float u = (w.x * e.y - w.y * e.x) / k, z = (w.x * d.y - w.y * d.x) / k;
          if (u > 0 && u < 1 && z >= 0 && z <= 1) t.push_back(u);
        }
        std::sort(t.begin(), t.end());
        for (size_t i = 0; i + 1 < t.size(); i++)
          if ((t[i + 1] - t[i]) * len(b - a) > .003f && within(area, a + (b - a) * ((t[i] + t[i + 1]) * .5f))) strip(q.from, a + (b - a) * t[i], a + (b - a) * t[i + 1], q.w, off, q.f);
      };
      const float P = q.pitch, A = P * q.across, x0 = floorf(lo.x / A) * A, y0 = floorf(lo.y / P) * P;
      if (q.kind == CarShape::Grille::DIAMONDS)
        for (int e = -1; e <= 1; e += 2)
          for (float s = floorf((lo.y - (hi.x - lo.x) / q.across) / P) * P; s < hi.y + (hi.x - lo.x) / q.across; s += P) line({lo.x, s + (e < 0 ? (hi.x - lo.x) / q.across : 0)}, {hi.x, s + (e > 0 ? (hi.x - lo.x) / q.across : 0)}, q.off + (e > 0 ? 0 : .0004f));
      else {
        if (q.kind != CarShape::Grille::POSTS)
          for (float y = y0 + P * .5f; y < hi.y; y += P) line({lo.x, y}, {hi.x, y}, q.off);
        if (q.kind == CarShape::Grille::SQUARES || q.kind == CarShape::Grille::POSTS)
          for (float x = x0 + A * .5f; x < hi.x; x += A) line({x, lo.y}, {x, hi.y}, q.off + .0004f);
        if (q.kind == CarShape::Grille::BRICKS) {
          int r = 0;
          for (float y = y0 - P * .5f; y < hi.y; y += P, r++)
            for (float x = x0 + A * (r & 1 ? .5f : 0); x < hi.x; x += A) line({x, y}, {x, y + P}, q.off + .0004f);
        }
      }
    }
    for (auto &q : c.slat)
      for (int i = 0; i < q.n; i++) {
        const vec2 at = way(q.p, q.n > 1 ? (float)i / (q.n - 1) : .5f);
        MB m(&partOf(o, q.on == CarShape::GATE ? LID : q.on == CarShape::BONNET ? HOOD_ : BODY, 1));
        m.st = q.f;
        const vec3 a{-sinf(q.lean) * 0 + cosf(q.lean) * (q.deep * .5f), sinf(q.lean) * (q.deep * .5f), 0}, b{-sinf(q.lean) * (q.thick * .5f), cosf(q.lean) * (q.thick * .5f), 0};
        std::vector<Ring> r;
        const int n = 7;
        const vec3 v = view(q.from).d;
        for (int k = 0; k < n; k++) {
          const float z = lerp(-1.f, 1.f, k / (n - 1.f)) * at.y;
          vec3 p, w;
          if (!find(q.from, q.from == CarShape::TOP ? at.x : fabsf(z), q.from == CarShape::TOP ? fabsf(z) : at.x, p, w)) continue;
          p.z = z;
          r.push_back({p + vec3{w.x, w.y, 0} * q.out + v * 0.f, a, b, q.f.col, q.f.mat, q.f.rough});
        }
        if (r.size() > 1) m.loft(r.data(), (int)r.size(), 4, true);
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
      const auto bl = run(w.from, w.a, w.b, 3, .014f), rb = run(w.from, w.a, w.b, 3, .004f);
      vec3 p, n;
      if (bl.size() < 3 || !mirrored(w.from, w.pivot.x, w.pivot.y, p, n)) continue;
      k.m.st = rubber;
      for (size_t i = 0; i + 1 < bl.size(); i++) k.bar(bl[i], bl[i + 1], .006f, .005f, n);
      for (size_t i = 0; i + 1 < rb.size(); i++) k.bar(rb[i], rb[i + 1], .003f, .006f, n);
      const vec3 m = bl[bl.size() / 2] + n * .008f;
      k.m.st = plastic;
      k.bar(p + n * .020f, lerp(p, m, .45f) + n * .030f, .014f, .008f, n);
      k.bar(lerp(p, m, .45f) + n * .030f, m, .009f, .006f, n);
      k.m.cyl(p - n * .01f, p + n * .030f, .020f, .015f, 8);
    }
    if (c.aerial.z < 1) {
      Pen k(&o.body);
      vec3 p, n;
      if (find(CarShape::TOP, c.aerial.x, fabsf(c.aerial.z), p, n)) {
        p.z *= sgn(c.aerial.z), n.z *= sgn(c.aerial.z);
        const vec3 up = norm(vec3{-.85f, 1, 0});
        k.m.st = rubber;
        k.m.cyl(p - n * .004f, p + up * .035f, .021f, .007f, 12);
        k.m.cyl(p + up * .03f, p + up * c.aerial.y, .0038f, .0024f, 6);
      }
    }
    auto pipes = c.pipes;
    if (c.exhaust.x != 0) pipes.push_back(c.exhaust);
    for (vec3 e : pipes) {
      Pen k(&o.part[VP_BUMP_R]);
      const float r = c.pipe;
      k.m.st = S(0x9a948a, M_METAL, .30f, 0, .8f);
      k.turn(e, {1, 0, 0}, {{r - .002f, .2f}, {r, .02f}, {r, 0}, {r + .003f, 0}, {r + .003f, .2f}}, 12);
      k.m.st = black;
      k.m.cyl(e + vec3{.03f, 0, 0}, e + vec3{.04f, 0, 0}, r, r, 10);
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
  static void chair(Mesh &d, vec3 hip, float w, float rec, Finish edge, Finish mid, bool rest, float len_ = .50f, float back = .60f, bool whole = false) {
    pad(d, mTrans({hip.x + .37f, hip.y - .185f, hip.z}) * mQuat(qmul(qaxis({0, 0, 1}, PI / 2 - .14f), quat())), w, len_, .15f, .045f, 0, edge, mid);
    const mat4 B = mTrans({hip.x - .13f, hip.y - .13f, hip.z}) * mQuat(qaxis({0, 0, 1}, rec));
    pad(d, B, w * .98f, back, .13f, .050f, whole ? .36f : .16f, edge, mid);
    if (!rest) return;
    if (whole) return pad(d, B * mTrans({.006f, back - .05f, 0}), w * .52f, .30f, .115f, 0, .40f, mid, mid);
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
      if (q.sheet & (HOOD | COWL | DECK | SHELF) || m.x > C.firewall + .12f || (q.sheet == TUB && m.y < C.floor - .06f) || (C.wall != 0 && m.x < C.wall - .1f) || (c.engine == CarShape::BEHIND && m.x < s.seat.x - .62f) || (deck() && q.sheet == TUB && m.x < (C.rear.y > 0 ? C.rear.x - (C.bench > 0 ? 1.15f : .55f) : s.seat.x - .55f))) continue;  // nobody sees the inside of a boot or behind the wall of a van
      if (q.sheet == TUB && q.part != LID && m.x < 0 && q.m[0].y + q.m[1].y + q.m[2].y > .9f && m.y < .5f * (s.cy + s.half.y)) continue;  // the ledge of a rear bumper: from inside it lies behind the floor of the boot
      t.push_back(q);
    }
    // A lamp that is no deeper than the lining lies in stays behind it: one beside the rear window would be seen from the seats
    auto through = [](const CarShape::Cut &k) { return k.what == CarShape::DOOR_F || k.what == CarShape::DOOR_R || k.what == CarShape::GATE || k.what == CarShape::PANE || k.what == CarShape::SCREEN || (((k.what == CarShape::LAMP && k.a > .018f) || k.what == CarShape::ARCH) && !k.first) || k.what == CarShape::HOLE; };
    for (auto &k : c.cut)
      if (through(k) && !k.lr) in.slice(k, t);
    const std::vector<Piece> both = t;
    const size_t keep = in.blade.size();
    for (int side = 1; side >= -1; side -= 2) {
      in.blade.resize(keep), t = both;
      for (auto &k : c.cut)
        if (through(k) && k.lr == side) in.slice(k, t);  // a window on one side only
      auto M = [&](vec3 p) { return vec3{p.x, p.y, p.z * side}; };
      for (auto &q : t) {
        if (q.part == GONE || q.top >= 0) continue;
        const Finish f = q.sheet == ROOF ? C.roof : q.sheet == UPPER ? C.pillar : q.part == FDOOR || q.part == RDOOR ? C.door : q.part == BODY && q.p[0].x < s.axR ? S(0x1a1b1d, M_PLAIN, .85f) : C.dashLow;  // the boot is dark: when a rear bumper is lost one sees its lining from outside
        Weld &w = on(partOf(o, q.part == NOSE || q.part == TAIL_ ? (int)BODY : q.part, side));
        vec3 p[MAX];
        uint32_t v[MAX];
        for (int i = 0; i < q.n; i++) {
          // towards the middle of the car, so that neighbours stay together at every edge
          p[i] = q.p[i] + norm(vec3{q.p[i].x * .92f - .02f, clampf(q.p[i].y, .56f * (s.cy + s.half.y), std::max(.56f * (s.cy + s.half.y), s.cy + s.half.y - .62f)), 0} - q.p[i]) * lerp(.050f, .028f, smooth(.80f, .95f, q.p[i].y));
          if ((q.part == BODY || q.part == LID) && q.sheet == TUB && q.p[i].y < .80f) p[i] -= q.m[i] * std::max(0.f, dot(p[i] - q.p[i], q.m[i]) + .035f);  // a bumper with a flat top: the way to the middle leads out through that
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
    if (C.own) return;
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
      const float zw = room(std::min(q.x, C.firewall - .02f), std::max(q.y, .45f)), z = a * zw, e = (z - zs) / br, up = !C.plain && fabsf(e) < 1 ? powf(1 - e * e, .7f) : 0, rise = std::max(0.f, 1 - fabsf(v - C.brow) / 1.6f), over = std::max(0.f, 1 - fabsf(v - C.brow) / .9f);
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
    if (C.dials) {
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
      if (C.ventCorners < 3) w = h = h * 1.06f;
      const vec3 p = front(z, v), q = front(z, v + .15f), up = norm(p - q);
      const vec3 nn = norm(cross(vec3{0, 0, 1}, up));
      m.st = silver;
      const vec3 f = nn.x < 0 ? nn : -nn;
      auto at = [&](float a, float b, float d) { return p + vec3{0, 0, a} + up * b + f * d; };
      auto ring = [&](float g, float d0, float g1, float d1) {
        k.grid(lin(0, TAU, 20), {0, 1}, [&](float t, float v2) {
          const float gg = v2 ? g1 : g, dd = v2 ? d1 : d0, cx = cosf(t), sx = sinf(t), e = powf(powf(fabsf(cx), C.ventCorners) + powf(fabsf(sx), C.ventCorners), -1 / C.ventCorners);
          return at(cx * e * w * gg, sx * e * h * gg, dd);
        });
      };
      ring(1.12f, .002f, 1.0f, .007f), ring(1.0f, .007f, .93f, .001f);
      m.st = S(0x060707, M_PLAIN, .9f);
      const uint32_t v0 = m.vert(at(0, 0, .001f), f, {0, 0});
      for (int i = 0; i <= 20; i++) {
        const float t = TAU * i / 20, cx = cosf(t), sx = sinf(t), e = powf(powf(fabsf(cx), C.ventCorners) + powf(fabsf(sx), C.ventCorners), -1 / C.ventCorners);
        m.vert(at(cx * e * w * .95f, sx * e * h * .95f, .001f), f, {0, 0});
      }
      for (int i = 0; i < 20; i++) m.tri(v0, v0 + 1 + i, v0 + 2 + i);
      m.st = dkp;
      for (int i = -1; i < 2; i++) k.bar(at(-w * (i && C.ventCorners < 3 ? .80f : .92f), i * h * .5f, .004f), at(w * (i && C.ventCorners < 3 ? .80f : .92f), i * h * .5f, .004f), .003f, .0015f, up);
    };
    const float vb = C.brow + 1.f;
    if (C.vents) vent(zc - .075f, vb, .062f, .036f), vent(zc + .075f, vb, .062f, .036f);
    if (C.vents) vent(-room(C.dash[C.brow].x, .85f) + .085f, vb, .052f, .034f), vent(room(C.dash[C.brow].x, .85f) - .085f, vb, .052f, .034f);
    if (C.screen.z > 0) {  // a big display that stands before the dashboard, with a map on it
      const vec4 q = C.screen;
      m.X = mTrans({q.x, q.y, C.screenZ}) * mQuat(qaxis({0, 0, 1}, -.14f));
      m.st = S(0x08090b, M_PLAIN, .08f);
      m.roundBox({0, 0, 0}, {.007f, q.w, q.z}, .006f);
      m.st = S(0x20303a, M_PLAIN, .1f, .10f);
      m.box({-.0074f, 0, 0}, {.0004f, q.w * .92f, q.z * .95f});
      m.st = S(0x3f6a78, M_PLAIN, .1f, .14f);
      m.box({-.0080f, -q.w * .15f, q.z * .28f}, {.0004f, q.w * .06f, q.z * .60f}), m.box({-.0080f, 0, q.z * .15f}, {.0004f, q.w * .85f, q.z * .025f});
      m.st = S(0xc8d2d6, M_PLAIN, .1f, .12f);
      m.box({-.0080f, q.w * .55f, -q.z * .68f}, {.0004f, q.w * .12f, q.z * .14f});
      m.X = mat4();
    }
    if (C.radio) {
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
    if (C.plain) {
      auto over = [&](float v0, float v1, float up, Finish f) {
        m.st = f;
        k.grid(lin(-zr, zr, 22), {v0, (v0 + v1) * .5f, v1}, [&](float z, float v) {
          z *= .98f / zr;  // from wall to wall at its own height: wider it came through the doors
          const vec3 p = dash(z, v), q = dash(z, v + .1f), r = dash(z + .02f, v), n = norm(cross(q - p, r - p));
          return p + (n.x < 0 ? n : -n) * up;
        });
      };
      over(vb - .85f, vb - .05f, .003f, C.strip);
      over(vb + .02f, vb + .34f, .002f, S(0x050607, M_PLAIN, .6f));
    } else if (C.strip.col.x > 0)
      for (float q : {-1.f, 1.f}) along(q > 0 ? .155f : -zr, q > 0 ? zr : zs - br - .005f, vb + .62f, vb + 1.0f, .003f, C.strip);
    for (float v : {vb + 1.15f, vb + 2.6f}) along(.165f, zr - .05f, v, v + .05f, .0015f, dkp);
    if (!C.plain) along(.33f, .41f, vb + 1.25f, vb + 1.55f, .008f, dkp);
    // ---- floor, tunnel, lever, pedals
    const float xr = C.rear.x - .20f;
    m.st = C.carpet;
    for (int i = 0; i < 8; i++) {  // in eight pieces, so that a dent in the sill bends it too: in one piece it came out through the metal
      const float x0 = xr, x1 = s.axF - c.arch[0].r - .01f;
      const float cw = C.bare ? .60f : .70f;
      m.bbox({lerp(x0, x1, i / 8.f), C.floor - .02f, -cw}, {lerp(x0, x1, (i + 1) / 8.f), C.floor, cw});
    }
    m.bbox({s.axF - c.arch[0].r - .02f, C.floor - .02f, -.47f}, {C.firewall, C.floor, .47f});
    m.st = black;
    const float wf = C.bare ? room(C.firewall, C.dash[0].y - .05f) + .02f : .62f;
    m.bbox({C.firewall - .01f, C.floor, -wf}, {C.firewall, C.dash[0].y - .03f, wf});
    m.st = C.carpet;
    k.grid({xr + .1f, C.helm.x - .1f, C.firewall}, {-1, -.8f, -.35f, .35f, .8f, 1}, [&](float x, float a) { return vec3{x, C.floor + .13f * smooth(1, .7f, fabsf(a)), a * .13f}; });
    m.st = C.dashLow;
    if (!C.bare) m.roundBox({C.helm.x + .02f, C.floor + .145f, 0}, {.24f, .045f, .085f}, .03f), m.roundBox({s.seat.x - .02f, C.floor + .15f, 0}, {.17f, .040f, .060f}, .03f);
    if (C.plain) {  // the console: a slope with a place for two telephones below the display, a lid with a bright edge, an arm rest
      const float x0 = s.seat.x - .30f, x1 = C.helm.x - .10f, x2 = C.dash[C.brow + 1].x + .02f, y0 = C.floor + .275f, y1 = C.dash.back().y + .02f;
      m.st = C.dashF;
      m.roundBox({(x0 + s.seat.x + .14f) * .5f, (C.floor + y0) * .5f + .012f, 0}, {(s.seat.x + .14f - x0) * .5f, (y0 - C.floor) * .5f + .012f, .115f}, .03f);
      m.bbox({s.seat.x + .10f, C.floor, -.108f}, {x1, y0, .108f});
      const vec3 up = norm(vec3{-(y1 - y0), x2 - x1, 0});
      m.quad({x1, y0, .118f}, {x2, y1, .118f}, {x2, y1, -.118f}, {x1, y0, -.118f});
      for (float q : {-1.f, 1.f}) q > 0 ? m.quad({x1, C.floor, .118f}, {x2, C.floor, .118f}, {x2, y1, .118f}, {x1, y0, .118f}) : m.quad({x2, C.floor, -.118f}, {x1, C.floor, -.118f}, {x1, y0, -.118f}, {x2, y1, -.118f});
      m.st = S(0x2e3033, M_CLOTH, .95f);
      const vec3 a = vec3{x1, y0, 0} + up * .003f, b = vec3{x2, y1, 0} + up * .003f;
      for (float q : {-1.f, 1.f}) {
        const vec3 z0{0, 0, q > 0 ? .008f : -.098f}, z1{0, 0, q > 0 ? .098f : -.008f}, p0 = lerp(a, b, .12f), p1 = lerp(a, b, .90f);
        m.quad(p0 + z1, p1 + z1, p1 + z0, p0 + z0);
      }
      m.st = silver;
      m.bbox({x1 - .150f, y0, -.095f}, {x1 - .144f, y0 + .003f, .095f});
    }
    if (C.lever != CarShape::Cabin::NO_LEVER) {
      const vec3 g{C.helm.x - .04f, C.floor + .19f, 0};
      const bool stick = C.lever == CarShape::Cabin::STICK;
      m.st = S(0x151617, stick ? M_CLOTH : M_PLAIN, stick ? .8f : .4f);
      if (stick)
        k.turn(g, {0, 1, 0}, {{.052f, 0}, {.044f, .018f}, {.034f, .034f}, {.020f, .060f}, {.011f, .085f}}, 14);
      else
        m.roundBox(g + vec3{0, .004f, 0}, {.085f, .010f, .042f}, .008f);
      m.st = dkp;
      m.cyl(g + vec3{0, stick ? .07f : 0, 0}, g + vec3{-.018f, stick ? .165f : .105f, 0}, .008f, .007f, 8);
      m.st = S(0x1a1b1c, M_PLAIN, .35f);
      if (stick)
        m.ball(g + vec3{-.022f, .185f, 0}, {.022f, .030f, .022f}, 12, 8);
      else
        m.roundBox(g + vec3{-.020f, .115f, 0}, {.022f, .024f, .020f}, .012f);
    }
    m.st = dkp;
    if (!C.bare) m.cyl({s.seat.x + .10f, C.floor + .19f, .012f}, {s.seat.x - .10f, C.floor + .215f, .012f}, .011f, .013f, 8);
    for (int i = C.lever == CarShape::Cabin::STICK ? 0 : 1; i < 3; i++) m.box({C.firewall - .13f + .01f * (i == 2), C.floor + .11f, zs + (i - 1) * .095f + .02f}, {.010f, .038f, i == 2 ? .022f : .032f});
    // ---- column with its stalks
    const vec3 ax = norm(vec3{cosf(C.helmTilt), -sinf(C.helmTilt), 0});
    m.st = C.dashLow;
    m.cyl(C.helm + ax * .035f, C.helm + ax * .30f, .040f, .055f, 12);
    m.st = dkp;
    for (float q : {-1.f, 1.f}) k.bar(C.helm + ax * .06f + vec3{0, 0, q * .03f}, C.helm + ax * .035f + vec3{0, .015f, q * .155f}, .009f, .006f);
    // ---- seats
    for (float q : {-1.f, 1.f}) {
      const vec3 h{s.seat.x, s.seat.y, zs * q};
      chair(o.body, h, .245f, .34f, C.seat, C.seatMid, C.heads && !C.bare, .50f, .60f, C.whole);
      m.st = dkp;
      m.bbox({h.x - .14f, C.floor, h.z - .20f}, {h.x + .30f, h.y - .23f, h.z + .20f});
      m.bbox({h.x - .06f, C.floor + .02f, q * .078f - .013f}, {h.x - .02f, h.y + .015f, q * .078f + .013f});  // where the belt clicks in
      m.st = S(0xb02a1c, M_PLAIN, .45f);
      m.bbox({h.x - .058f, h.y + .015f, q * .078f - .011f}, {h.x - .022f, h.y + .022f, q * .078f + .011f});
    }
    if (C.rear.y > 0) {
      const float w = C.bench > 0 ? C.bench : room(C.rear.x, C.rear.y + .2f) - .03f;
      for (float q : {-1.f, 1.f}) chair(o.body, {C.rear.x, C.rear.y, q * w * .5f}, w * .5f, .36f, C.seat, C.seatMid, !C.bare, .47f, .55f, C.whole);
      m.st = S(0x1a1b1d, M_CLOTH, .95f);
      m.bbox({C.rear.x - .10f, C.floor, -w}, {C.rear.x + .32f, C.rear.y - .24f, w});
    }
    if (C.third.y > 0)
      for (float q : {-.27f, .27f}) {  // seen only from outside, through the glass: a back and a head rest
        const mat4 B = mTrans({C.third.x - .10f, C.third.y - .34f, q}) * mQuat(qaxis({0, 0, 1}, .14f));
        pad(o.body, B, .23f, .88f, .11f, 0, .30f, C.seat, C.seatMid);
        pad(o.body, B * mTrans({.004f, .84f, 0}), .125f, .20f, .10f, 0, .26f, C.seatMid, C.seatMid);
      }
    if (C.shelf > 0) {
      m.st = S(0x25272a, M_CLOTH, .95f);
      k.grid(lin(-1, 1, 6), {C.shelfX0, C.shelfX1}, [&](float a, float x) { return vec3{x, C.shelf, a * (room(x, C.shelf) + .01f)}; });
      if (deck()) {  // the wall to the boot, no wider than the shelf on top of it: sides that lean in would let its corners through
        const float w = std::min(room(C.shelfX0, .7f), room(C.shelfX0, C.shelf) + .01f);
        m.bbox({C.shelfX0 - .02f, C.floor, -w}, {C.shelfX0, C.shelf, w});
      }
      else m.bbox({C.shelfX0 + .04f, C.floor + .12f, -.60f}, {C.shelfX1, C.floor + .14f, .60f});
    }
    if (C.wall != 0) {  // vans: a wall behind the seats, with a door in it
      const float y1 = s.cy + s.half.y - .12f, w = std::min(room(C.wall, lerp(C.floor, y1, .4f)), room(C.wall, y1 - .05f)) + .02f;  // tall ones lean inwards
      m.st = C.pillar;
      m.bbox({C.wall - .03f, C.floor, -w}, {C.wall, y1, w});
      m.st = dkp;
      for (float z : {-.36f, .36f}) m.bbox({C.wall, C.floor + .05f, z - .008f}, {C.wall + .006f, y1 - .15f, z + .008f});
      m.st = silver;
      m.roundBox({C.wall + .02f, C.floor + 1.0f, .28f}, {.012f, .06f, .010f}, .008f);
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
      for (int e = 0; e < (has(CarShape::DOOR_R) ? 2 : 1); e++) {
        Pen d(&partOf(o, e ? RDOOR : FDOOR, side));
        const float x = e ? C.rear.x + .22f : s.seat.x + .22f, y = s.seat.y + .10f, w = (float)side;
        const vec3 p{x, y, (room(x, y) - .055f) * w};
        d.m.st = C.dashLow;
        if (!C.bare) d.m.roundBox(p + vec3{0, 0, w * .012f}, {e ? .16f : .22f, .026f, .040f}, .022f);
        d.m.st = dkp;
        d.m.roundBox(p + vec3{.05f, .028f, w * .010f}, {.065f, .006f, .022f}, .005f);
        d.m.st = silver;
        d.m.roundBox({x + (e ? .10f : .20f), y + .125f, (room(x + .15f, y + .12f) - .012f) * w}, {.045f, .012f, .008f}, .006f);
        const vec3 q{x + (e ? -.02f : .16f), C.floor + .16f, (room(x + .1f, C.floor + .16f) - .022f) * w};
        d.m.st = dkp;
        d.m.cyl(q, q - vec3{0, 0, w * .012f}, .078f, .070f, 18);
        if (C.plain) continue;  // no winder
        const vec3 r{x + .02f, y - .085f, (room(x, y - .085f) - .02f) * w};
        d.m.cyl(r, r - vec3{0, 0, w * .02f}, .020f, .016f, 10);
        d.bar(r - vec3{0, 0, w * .022f}, r + vec3{-.075f, .015f, -w * .026f}, .010f, .005f, {0, 0, 1});
        d.m.ball(r + vec3{-.078f, .015f, -w * .038f}, {.012f, .012f, .014f}, 8, 6);
      }
    // ---- under the bonnet and in the boot, seen when a lid has gone
    CarBuild old(VK_COMPACT, 0, CarBuild::defOf(VK_COMPACT), o);
    const float y0 = c.rib[0].p[0].x + .10f, x0 = C.firewall + .06f, x1 = c.corner - .02f, yt = C.plain ? std::min(C.dash[0].y - .14f, c.bonnet[0].y - .03f) : C.dash[0].y - .14f, xt = c.plan.back().x + (C.plain ? .27f : .16f);  // plain: a low nose and a tail drawn in below its edge, the boxes end under them
    c.engine == CarShape::AHEAD ? old.engineBay(x0, x1, .50f, y0, yt, c.cylinders, 0x2a2c2e) : old.boot(x0, x1, .48f, y0, yt);
    const float yr = deck() ? c.deck.back().y - .10f : c.crest.back().y - .3f;
    if (c.engine == CarShape::BEHIND) old.engineBay(xt, xt + .75f, .50f, y0, yr, c.cylinders, 0x2a2c2e);
    else if (deck() && !c.bed.z) old.boot(xt, std::max(xt + .5f, C.rear.y > 0 ? C.rear.x - .40f : s.axR + .35f), .50f, y0 + .06f, yr);
  }
  // The steering wheel, in the measures of the common one: its rim has the radius 1, x runs along the column away from the driver
  static void helm(Mesh &o, int spokes = 3) {
    Pen k(&o);
    MB &m = k.m;
    if (spokes == 5) {
      auto ring = [](float a) {  // round above, flat below
        const float c = cosf(a), s = sinf(a), n = s < 0 ? 2.9f : 2.f, q = powf(powf(fabsf(c), n) + powf(fabsf(s), n), -1 / n);
        return vec3{0, s * q * (s < 0 ? .90f : 1.f), c * q};
      };
      m.st = S(0x1b1c1e, M_PLAIN, .5f);
      k.hy = 0;
      k.grid(lin(0, TAU, 36), lin(0, TAU, 8), [&](float a, float t) {
        const vec3 e = ring(a);
        return e * (1 + cosf(t) * .085f) + vec3{sinf(t) * .095f, 0, 0};
      });
      m.st = S(0x222427, M_PLAIN, .55f);
      auto pad = [&](float a, float v) {  // wider above
        const float c = cosf(a), s = sinf(a), q = powf(powf(fabsf(c), 4.f) + powf(fabsf(s), 4.f), -.25f), g = v < 1.5f ? 1.f : v < 2.5f ? .86f : 0;
        return vec3{v < .5f ? .16f : v < 1.5f ? 0 : -.05f, s * q * .30f * g - .01f, c * q * (.33f + .07f * s) * g};
      };
      k.grid(lin(0, TAU, 28), {0, 1, 2, 3}, pad);
      for (float w : {-1.f, 1.f}) {  // two arms with a silver edge, dark keys and a roller
        auto P = [&](float z, float y, float x) { return vec3{x, y, z * w}; };
        auto quad = [&](vec3 a, vec3 b, vec3 c_, vec3 d) { w > 0 ? m.quad(d, c_, b, a) : m.quad(a, b, c_, d); };
        m.st = S(0x9da2a7, M_METAL, .35f, 0, .7f);
        quad(P(.34f, .15f, -.005f), P(.96f, .11f, -.005f), P(.95f, -.10f, -.005f), P(.34f, -.08f, -.005f));
        m.st = S(0x101113, M_PLAIN, .3f);
        quad(P(.34f, .125f, -.012f), P(.95f, .085f, -.012f), P(.94f, -.10f, -.012f), P(.34f, -.08f, -.012f));
        m.st = S(0x55595d, M_METAL, .4f, 0, .5f);
        m.cyl(P(.60f, .02f, -.04f), P(.60f, .02f, .02f), .055f, .055f, 10);
        m.st = S(0xb4b9be, M_METAL, .3f, 0, .8f);
        quad(P(.255f, -.26f, -.020f), P(.325f, -.26f, -.020f), P(.185f, -.86f, .0f), P(.125f, -.86f, .0f));
      }
      m.st = S(0x17181a, M_PLAIN, .5f);
      m.quad({0, -.86f, .13f}, {0, -.86f, -.13f}, {-.01f, -.25f, -.26f}, {-.01f, -.25f, .26f});
      return;
    }
    k.hy = 0;
    if (spokes == 1) {
      m.st = S(0x7a4a22, M_PLAIN, .25f);
      k.grid(lin(0, TAU, 40), lin(0, TAU, 8), [&](float a, float t) {
        const vec3 e{0, cosf(a), sinf(a)};
        return e * (1 + cosf(t) * .056f) + vec3{sinf(t) * .060f, 0, 0};
      });
      m.st = S(0x17181a, M_PLAIN, .4f);
      k.turn({.16f, 0, 0}, {-1, 0, 0}, {{.30f, 0}, {.27f, .10f}, {.24f, .16f}, {.17f, .19f}, {.001f, .195f}}, 24);
      m.st = S(0x9a9ea2, M_METAL, .25f, 0, .8f);
      k.turn({-.030f, 0, 0}, {-1, 0, 0}, {{.15f, 0}, {.14f, .012f}, {.001f, .014f}}, 20);
      m.st = S(0x2a2c2e, M_METAL, .4f, 0, .5f);
      for (float a : {.18f, PI - .18f, -PI / 2}) {
        const vec3 e{0, sinf(a), cosf(a)}, t{0, cosf(a), -sinf(a)};
        k.grid({0, .5f, 1}, {-1, 1}, [&](float r, float w) { return e * lerp(.20f, .97f, r) + t * (w * lerp(.115f, .062f, r)) + vec3{lerp(.06f, .0f, r), 0, 0}; });
      }
      return;
    }
    m.st = S(0x131415, M_PLAIN, .5f);
    k.grid(lin(0, TAU, 32), lin(0, TAU, 8), [&](float a, float t) {
      const vec3 e{0, cosf(a), sinf(a)};
      return e * (1 + cosf(t) * .078f) + vec3{sinf(t) * .085f, 0, 0};
    });
    if (spokes == 6) {  // one flat arm that comes up from the column and spreads into the rim
      m.st = S(0x3b3e41, M_PLAIN, .5f);
      k.grid({0, .35f, .7f, 1}, {-1, 1}, [&](float r, float w) { return vec3{lerp(.10f, .0f, r), -.02f - r * .95f, w * lerp(.13f, .10f, r)}; });
      k.turn({.12f, 0, 0}, {-1, 0, 0}, {{.16f, 0}, {.15f, .05f}, {.10f, .08f}, {.001f, .085f}}, 14);
      return;
    }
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
    for (float a : spokes == 2 ? std::vector<float>{-.05f, PI + .05f} : spokes == 4 ? std::vector<float>{.12f, PI - .12f, -.85f, -PI + .85f} : std::vector<float>{.10f, PI - .10f, -PI / 2}) {
      const vec3 e{0, sinf(a), cosf(a)}, t{0, cosf(a), -sinf(a)};
      const bool low = a < -.1f;
      k.grid({0, .4f, .75f, 1}, {-1, -.55f, .55f, 1}, [&](float r, float w) {
        const float wide = lerp(low ? .12f : .17f, low ? .075f : .11f, smooth(0, 1, r));
        return e * lerp(.26f, .97f, r) + t * (w * wide) + vec3{lerp(.05f, .0f, r) + (fabsf(w) > .6f ? .035f : 0), 0, 0};
      });
    }
  }
  // ---- wheels ----
  // The steel wheel of buses and lorries: a bowl round a dark hub, nuts on a ring, holes at its edge. deep: the outer one of a pair, whose disc lies far in.
  // A heavy car has two designs: the first is for the front wheels, the second for the rear ones (Garage::draw)
  static CarShape::Rim heavy(Finish f, float rim, int nuts = 10, bool deep = false) {
    CarShape::Rim d;
    d.n = 0, d.dome = deep ? -1.1f : 0, d.rim = rim, d.f = f;
    if (deep) d.face = [f, nuts](Mesh &o, float r, float h) {
      Pen k(&o);
      k.hy = 0;
      k.m.st = f;
      k.turn({0, 0, 0}, {0, 0, 1}, {{r - .012f, h * .80f}, {r * .93f, h * .55f}, {r * .88f, -h * .25f}, {r * .78f, -h * .42f}, {r * .38f, -h * .42f}}, 28);
      k.m.st = S(0x24262a, M_PLAIN, .6f);
      k.turn({0, 0, 0}, {0, 0, 1}, {{r * .38f, -h * .44f}, {r * .34f, h * .30f}, {r * .27f, h * .48f}, {.001f, h * .50f}}, 18);
      for (int i = 0; i < nuts * 2; i++) {  // nuts and holes by turns
        const float a = TAU * i / (nuts * 2), q = i & 1 ? .68f : .52f;
        const vec3 p{cosf(a) * r * q, sinf(a) * r * q, -h * .42f};
        k.m.st = i & 1 ? S(0x101112, M_PLAIN, .8f) : S(0x7f8486, M_METAL, .4f, 0, .6f);
        i & 1 ? k.m.cyl(p, p + vec3{0, 0, .005f}, .026f, .026f, 8) : k.m.cyl(p, p + vec3{0, 0, .030f}, .016f, .014f, 6);
      }
    };
    else d.face = [f, nuts](Mesh &o, float r, float h) {
      Pen k(&o);
      k.hy = 0;
      k.m.st = f;
      k.turn({0, 0, 0}, {0, 0, 1}, {{r - .012f, h * .80f}, {r * .86f, h * .30f}, {r * .74f, h * .22f}, {r * .62f, h * .52f}, {r * .40f, h * .58f}}, 28);
      k.m.st = S(0x1c1e20, M_PLAIN, .6f);
      k.turn({0, 0, 0}, {0, 0, 1}, {{r * .40f, h * .56f}, {r * .37f, h * .92f}, {r * .28f, h * 1.02f}, {.001f, h * 1.04f}}, 18);
      k.m.st = S(0x7f8486, M_METAL, .4f, 0, .6f);
      for (int i = 0; i < nuts; i++) {
        const float a = TAU * i / nuts;
        const vec3 p{cosf(a) * r * .53f, sinf(a) * r * .53f, h * .54f};
        k.m.cyl(p, p + vec3{0, 0, .030f}, .016f, .014f, 6);
      }
      k.m.st = S(0x17181a, M_PLAIN, .8f);
      for (int i = 0; i < nuts; i++) {
        const float a = TAU * (i + .5f) / nuts;
        const vec3 p{cosf(a) * r * .80f, sinf(a) * r * .80f, h * .27f};
        k.m.cyl(p, p + vec3{0, 0, .006f}, .024f, .024f, 8);
      }
    };
    return d;
  }
  static int rims(const CarShape &c) { return std::min(3, (int)c.rims.size()); }
  // One of the designs of a model, centred on the hub, its face towards +z. lod: as in buildWheel, 0 near, 1 street, 2 near but turning too fast to see the spokes
  static void rim(Mesh &o, const VehSpec &s, const CarShape &c, int i, int lod) {
    wheel(o, s, c, i, lod);
    if (c.tuck != 0)
      for (auto &v : o.v) v.p.z -= c.tuck;
  }
  static void wheel(Mesh &o, const VehSpec &s, const CarShape &c, int i, int lod) {
    const CarShape::Rim d = i < (int)c.rims.size() ? c.rims[i] : CarShape::Rim{WS_COVER};
    const float R = s.wheelR, h = s.wheelW * .5f;
    if (d.ws >= 0) return buildWheel(o, R, s.wheelW, d.ws, lod);
    const float rr = R * d.rim;
    const bool mid = lod == 1;
    Pen k(&o);
    k.hy = 0;
    MB &m = k.m;
    auto turn = [&](const Tab &p, int n) { k.turn({0, 0, 0}, {0, 0, 1}, p, n); };
    const int seg = mid ? 14 : 40;
    const Finish dk = S(0x0b0c0d, M_PLAIN, .95f);
    m.st = S(0x18181a, M_RUBBER, .9f);
    auto at = [&](float q) { return lerp(rr, R, q); };
    if (mid)
      turn({{rr, -h * .86f}, {at(.9f), -h * .95f}, {R, -h * .6f}, {R, h * .6f}, {at(.9f), h * .95f}, {at(.3f), h}, {rr, h * .86f}}, seg);
    else
      turn({{rr, -h * .86f}, {at(.4f), -h * 1.02f}, {at(.88f), -h * .95f}, {R, -h * .64f}, {R, -h * .33f}, {R * .985f, -h * .30f}, {R * .985f, h * .30f}, {R, h * .33f}, {R, h * .64f}, {at(.96f), h * .86f}, {at(.84f), h * .98f}, {at(.40f), h * 1.02f}, {at(.10f), h * .95f}, {rr, h * .86f}}, seg);
    auto face = [&](float q) { return h * (.80f + d.dome * (1 - q * q)); };  // height of the disc at that share of the rim's radius
    const bool holes = d.kind == CarShape::Rim::HOLES;
    // an opening from in front: the edge of it at the angle t round its own middle
    auto edge = [&](float a, float t, float g) {
      const float ct = cosf(t), st = sinf(t), e = powf(powf(fabsf(ct), d.square) + powf(fabsf(st), d.square), -1 / d.square), r = d.at + ct * e * d.in * g, w = st * e * d.out * g * (1 + d.egg * ct);
      const float b = a + w / std::max(.2f, r) + d.twist * (r - d.at);
      return vec3{cosf(b) * rr * r, sinf(b) * rr * r, face(r)};
    };
    if (mid) {
      m.st = d.f;
      turn({{rr, h * .86f}, {rr * .90f, face(.9f)}, {rr * .35f, face(.35f)}, {.0005f, face(0)}}, seg);
      m.st = dk;
      const bool two = !holes && d.pair > 0;
      for (int i = 0; i < d.n * (two ? 2 : 1); i++) {
        const float a = TAU * (two ? i / 2 : i) / d.n;
        const vec3 up{0, 0, .004f}, n{0, 0, 1};
        if (holes) {
          uint32_t v[4];
          for (int j = 0; j < 4; j++) v[j] = m.vert(edge(a, PI * .25f + j * PI * .5f, 1.05f) + up, n, {0, 0});
          m.tri(v[0], v[1], v[2]), m.tri(v[0], v[2], v[3]);
        } else {  // the gap between two spokes
          const bool within = two && i & 1;  // between the two of a pair, or between two pairs
          const float b = within ? a : a + PI / d.n, w = std::max(.04f, (within ? d.pair * .5f : PI / d.n - (two ? d.pair * .5f : 0)) - d.out * 1.1f), t = d.twist;
          auto P = [&](float r, float q) { return vec3{cosf(q) * rr * r, sinf(q) * rr * r, face(r)} + up; };
          const uint32_t v = m.vert(P(.86f, b - w + t), n, {0, 0});
          m.vert(P(.86f, b + w + t), n, {0, 0}), m.vert(P(.36f, b + t * .3f), n, {0, 0});
          m.tri(v, v + 1, v + 2);
        }
      }
      return;
    }
    m.st = d.f;
    turn({{rr, h * .86f}, {rr + .004f, h * .92f}, {rr - .005f, h * .93f}, {rr - .014f, h * .82f}, {rr - .02f, -h * .3f}}, 32);
    auto hub = [&] {
      m.st = d.cap;
      const float z = face(0) + .006f, r = rr * d.capR;
      turn({{r, z - .03f}, {r, z}, {r * .9f, z + .004f}, {.001f, z + .006f}}, 14);
      m.st = S(0xb4b8bc, M_METAL, .2f, 0, .9f);
      if (d.nuts && !holes)
        for (int i = 0; i < d.nuts; i++) {
          const float a = TAU * (i + .5f) / d.nuts, q = d.capR + .09f;
          const vec3 p{cosf(a) * rr * q, sinf(a) * rr * q, face(q) - .010f};
          m.cyl(p, p + vec3{0, 0, .016f}, .010f, .008f, 6);
        }
    };
    if (lod == 2) {
      m.st = S(d.f.col * (holes ? .8f : .55f), d.f.mat, .5f, 0, d.f.param * .7f);
      turn({{rr - .010f, face(.95f)}, {rr * .8f, face(.8f)}, {rr * .4f, face(.4f)}, {.001f, face(0)}}, 24);
      return hub();
    }
    if (holes) {
      m.st = d.f;
      turn({{rr - .010f, h * .84f}, {rr * .90f, face(.9f)}, {rr * .70f, face(.7f)}, {rr * .45f, face(.45f)}, {rr * .22f, face(.22f)}, {.001f, face(0)}}, 36);
      for (int i = 0; i < d.n; i++) {
        const float a = TAU * i / d.n;
        // a rim round the opening in the light, and its dark bottom a little over the disc: nobody sees that it is not deep
        const Finish lit = S(d.f.col * .55f, d.f.mat, .6f, 0, d.f.param * .5f);
        m.st = lit;
        k.grid(lin(0, TAU, 12), {0, 1}, [&](float t, float v) { return edge(a, -t, v ? .88f : 1.f) + vec3{0, 0, .0022f}; });
        m.st = dk;
        const uint32_t v = m.vert(edge(a, 0, 0) + vec3{0, 0, .003f}, {0, 0, 1}, {0, 0});
        for (int j = 0; j <= 12; j++) m.vert(edge(a, TAU * j / 12, .89f) + vec3{0, 0, .0028f}, {0, 0, 1}, {0, 0});
        for (int j = 0; j < 12; j++) m.tri(v, v + 1 + j, v + 2 + j);
      }
      if (d.nuts) {
        m.st = dk;
        for (int i = 0; i < d.nuts; i++) {
          const float a = TAU * (i + .5f) / d.nuts, q = d.capR + .11f;
          const vec3 p{cosf(a) * rr * q, sinf(a) * rr * q, face(q)};
          m.cyl(p, p + vec3{0, 0, .004f}, .011f, .010f, 6);
        }
      }
      return hub();
    }
    m.st = dk;
    turn({{rr - .02f, -h * .15f}, {.001f, -h * .15f}}, 16);
    m.st = d.disc;
    turn({{rr * .80f, h * .02f}, {rr * .80f, h * .10f}, {rr * .35f, h * .10f}}, 20);
    if (d.face) return d.face(o, rr, h);
    m.st = d.f;
    for (int i = 0; i < d.n * (d.pair > 0 ? 2 : 1); i++) {
      const float a = d.pair > 0 ? TAU * (i / 2) / d.n + (i & 1 ? .5f : -.5f) * d.pair : TAU * i / d.n;
      k.grid({0, .35f, .7f, 1}, {-1, -.62f, .62f, 1}, [&](float t, float w) {
        const float q = lerp(d.capR, .985f, t), z = face(q) - (fabsf(w) > .63f ? .028f : 0), b = a + d.twist * t;
        const vec3 e{cosf(b), sinf(b), 0}, f{-sinf(b), cosf(b), 0};
        return e * (rr * q) + f * (rr * lerp(d.in, d.out, t) * w) + vec3{0, 0, z};
      });
    }
    turn({{rr * (d.capR + .14f), face(.3f) - .030f}, {rr * (d.capR + .13f), face(.3f) - .006f}, {rr * d.capR, face(.15f)}, {.001f, face(0)}}, 20);
    hub();
  }
};
