// The police car of Paris: the Citroen Xsara (car_xsara.inc) in white with a red band between two thin blue ones, the word POLICE over both doors and a lamp bar. It has all the
// duties of the older police car, see policeCar(). Its engine is the strongest there was for this body: a patrol car must keep up.
#if __has_include("car_xsara.inc")
#ifdef KIT_CAR
KIT_CAR(VK_POLICE_XSARA, "Police Car", VK_POLICE, "A POLICE CAR", 5, true, 0, .70f, policeXsaraShape,
        {2.094f, .610f, .8525f}, .80f, .293f, .185f, 1.214f, -1.326f, .719f, 1210, 123, 61, 1.10f, 1.05f, .64f, .49f, 1, 5, {.01f, .54f, -.35f}, {.32f, 0, -1.45f}, 16000)
#else
// A field on the skin, seen from f: its corners as whoever stands there sees them, lower left, lower right, upper right, upper left; {x, y} from the side, {z, y} from in front
// or behind, {z, x} from above. Without a picture (uv.x < 0) it has the finish s. side: 1 the right one, -1 the left one
static void onSkin(const CarKit &k, Mesh &d, Finish s, CarShape::From f, const vec2 (&c)[4], int nx, int ny, float off, vec4 uv = {-1, 0, 0, 0}, float side = 1) {
  typedef CarShape C;
  MB m(&d);
  m.st = s;
  for (int j = 0; j < ny; j++)
    for (int i = 0; i < nx; i++) {
      vec3 p[4], n{0, 0, 0};
      bool there = true;
      const float a[2] = {i / (float)nx, (i + 1) / (float)nx}, b[2] = {j / (float)ny, (j + 1) / (float)ny};
      for (int e = 0; e < 4; e++) {
        const float u = a[e == 1 || e == 2], v = b[e > 1];
        const vec2 q = (c[0] * (1 - u) + c[1] * u) * (1 - v) + (c[3] * (1 - u) + c[2] * u) * v;
        const float z = f == C::SIDE ? side : q.x < 0 ? -1.f : 1.f;
        vec3 w;
        there &= f == C::SIDE ? k.find(f, q.x, q.y, p[e], w) : f == C::TOP ? k.find(f, q.y, std::max(.002f, fabsf(q.x)), p[e], w) : k.find(f, std::max(.002f, fabsf(q.x)), q.y, p[e], w);
        p[e] = p[e] + w * off;
        p[e].z *= z, w.z *= z;
        n = n + w;
      }
      if (!there) continue;
      if (uv.x >= 0)
        m.quadUV(p[0], p[1], p[2], p[3], {lerp(uv.x, uv.z, a[0]), lerp(uv.y, uv.w, b[0]), lerp(uv.x, uv.z, a[1]), lerp(uv.y, uv.w, b[1])});
      else
        dot(cross(p[1] - p[0], p[3] - p[0]), n) > 0 ? m.quad(p[0], p[1], p[2], p[3]) : m.quad(p[3], p[2], p[1], p[0]);
    }
}
static CarShape policeXsaraShape() {
  typedef CarShape C;
  CarShape c = xsaraShape();
  const C::Mm q{4188};
  c.slack = 1.35f;  // the bands and the bar need the room
  c.paints = {0xf1f2f0};
  c.mirrorF = S(0x1b1c1e, M_PLAIN, .55f);
  c.rims = {c.rims[0]};
  // the plain model that the police bought: the raised bands of both bumpers and the strips on the doors are black, not painted
  for (auto &t : c.cut)
    if (t.what == C::LAYER && (t.a == .007f || t.a == .013f)) t.f = S(0x1e1f21, M_PLAIN, .50f);
  c.more = [q](CarKit &k, CarModel &o, int lod, Mesh *all) {
    const Finish blue = S(0x2b4fa3, M_PLAIN, .32f), rouge = S(0xc4202f, M_PLAIN, .32f), word = S(0xffffff, M_SIGN, .4f);
    Mesh &body = all ? *all : o.body, &hood = all ? *all : o.part[VP_HOOD], &hatch = all ? *all : o.part[VP_TRUNK];
    const float off = lod > 1 ? .020f : lod ? .010f : .004f;
    // on which piece of the side a place lies: before the doors, on one of them, behind them. The gaps lean, so it depends on the height
    auto gaps = [](float h) { return std::array<float, 3>{1274, 2319, 3300 + (h - 600) * .44f}; };
    auto piece = [&](float x, float h, bool left) -> Mesh & {
      const auto g = gaps(h);
      return all || x < g[0] || x > g[2] ? body : o.part[x < g[1] ? (left ? VP_DOOR_FL : VP_DOOR_FR) : left ? VP_DOOR_RL : VP_DOOR_RR];
    };
    // a band along the side through {x, upper edge, lower edge}, in one piece less at every gap
    auto along = [&](const std::vector<vec3> &l, Finish s) {
      for (size_t i = 0; i + 1 < l.size(); i++) {
        std::vector<float> cut{l[i].x};
        if (!all)
          for (float g : gaps((l[i].y + l[i].z) * .5f))
            if (g > l[i].x + 6 && g < l[i + 1].x - 6) cut.push_back(g - 3), cut.push_back(g + 3);
        cut.push_back(l[i + 1].x);
        for (size_t j = 0; j + 1 < cut.size(); j += 2) {
          auto at = [&](float x) { return lerp(l[i], l[i + 1], (x - l[i].x) / (l[i + 1].x - l[i].x)); };
          const vec3 a = at(cut[j]), b = at(cut[j + 1]);
          for (int e : {1, -1})
            onSkin(k, piece((a.x + b.x) * .5f, (a.y + a.z) * .5f, e < 0), s, C::SIDE, {{q.x(b.x), b.z * .001f}, {q.x(a.x), a.z * .001f}, {q.x(a.x), a.y * .001f}, {q.x(b.x), b.y * .001f}}, std::max(1, (int)((b.x - a.x) / (lod ? 260 : a.x > 3300 || a.x < 1200 ? 80 : 200))), 1, off + (lod == 1 && a.x > 3200) * .014f, {-1, 0, 0, 0}, (float)e);
        }
      }
    };
    if (lod > 1) {  // from far off one red band, and the word as a blue field
      along({{1000, 714, 650}, {1800, 730, 650}}, rouge), along({{2900, 756, 676}, {3300, 766, 690}, {3740, 772, 694}}, rouge);
    } else {
      along({{700, 762, 748}, {900, 789, 770}, {1274, 796, 777}, {1820, 807, 787}}, blue), along({{2880, 835, 817}, {3360, 851, 833}, {3790, 847, 833}}, blue);
      along({{860, 698, 692}, {1140, 697, 664}, {1274, 698, 646}, {1820, 717, 664}}, rouge), along({{2880, 740, 688}, {3360, 756, 705}, {3780, 758, 703}}, rouge);  // a point over the front wheel
      along({{1190, 571, 553}, {1274, 573, 555}, {1820, 604, 583}}, blue), along({{2880, 617, 598}, {3290, 625, 607}}, blue), along({{3720, 640, 628}, {3810, 640, 628}}, blue);
    }
    // the word, which climbs to the rear with the bands and runs across the gap between the doors
    const vec4 w = CarSigns::police;
    for (int e : {1, -1})
      for (int i = 0; i < (all ? 1 : 2); i++) {
        const float a = all ? 1840 : i ? 2322 : 1840, b = all || i ? 2860 : 2316;  // front end, rear end
        auto foot = [](float x) { return lerp(582.f, 637.f, (x - 1840) / 1020); };
        auto head = [](float x) { return lerp(772.f, 809.f, (x - 1840) / 1020); };
        const float l = e > 0 ? b : a, r = e > 0 ? a : b;  // left and right for the reader
        auto u = [&](float x) { return lerp(w.x, w.z, e > 0 ? (2860 - x) / 1020 : (x - 1840) / 1020); };
        onSkin(k, piece((a + b) * .5f, 700, e < 0), word, C::SIDE, {{q.x(l), foot(l) * .001f}, {q.x(r), foot(r) * .001f}, {q.x(r), head(r) * .001f}, {q.x(l), head(l) * .001f}}, lod > 1 ? 1 : lod ? 2 : 5, lod ? 1 : 3, off + .001f, {u(l), w.y, u(r), w.w}, (float)e);
        if (i || all || lod > 1) continue;
        // the handle of the front door stands out of the skin, so the part of the word that crosses it is painted on it once more
        const float hl = e > 0 ? 2246 : 2066, hr = e > 0 ? 2066 : 2246, lo = 732, hi = 772;
        auto v = [&](float x, float h) { return lerp(w.y, w.w, (h - foot(x)) / (head(x) - foot(x))); };
        onSkin(k, o.part[e < 0 ? VP_DOOR_FL : VP_DOOR_FR], word, C::SIDE, {{q.x(hl), lo * .001f}, {q.x(hr), lo * .001f}, {q.x(hr), hi * .001f}, {q.x(hl), hi * .001f}}, 2, 1, .0145f, {u(hl), v(2156, lo), u(hr), v(2156, hi)}, (float)e);
      }
    // the tail
    if (lod < 2) {
      for (float s : {1.f, -1.f}) {
        const int n = lod ? 1 : 2;
        onSkin(k, hatch, blue, C::BACK, {{.355f * s, .845f}, {.545f * s, .845f}, {.545f * s, .861f}, {.355f * s, .861f}}, n, 1, off);
        onSkin(k, hatch, rouge, C::BACK, {{.325f * s, .719f}, {.475f * s, .719f}, {.505f * s, .775f}, {.350f * s, .775f}}, n * 2, 1, off);
        if (!lod) onSkin(k, body, blue, C::BACK, {{.490f * s, .634f}, {.690f * s, .634f}, {.690f * s, .650f}, {.490f * s, .650f}}, 3, 1, off);
      }
      onSkin(k, hatch, blue, C::BACK, {{-.455f, .636f}, {.455f, .636f}, {.455f, .652f}, {-.455f, .652f}}, lod ? 2 : 6, 1, off);
      onSkin(k, hatch, S(0xc9ccd0, M_PLAIN, .4f), C::BACK, {{.060f, .874f}, {.375f, .874f}, {.375f, .949f}, {.060f, .949f}}, lod ? 1 : 3, 1, off);
      onSkin(k, hatch, word, C::BACK, {{.074f, .888f}, {.361f, .888f}, {.361f, .935f}, {.074f, .935f}}, lod ? 1 : 3, 1, off + .002f, w);
      // the bonnet: the word in mirror writing for whoever has it behind him, a thin line before it and along both edges, a red field with a plain shield. {z, x} from above, and
      // whoever stands before the car has its right side on the left
      const int nx = lod ? 2 : 6;
      auto X = [&](float x) { return q.x(x); };
      onSkin(k, hood, word, C::TOP, {{.350f, X(276)}, {-.350f, X(276)}, {-.350f, X(410)}, {.350f, X(410)}}, nx, lod ? 1 : 3, off, {w.z, w.y, w.x, w.w});
      onSkin(k, hood, blue, C::TOP, {{.350f, X(236)}, {-.350f, X(236)}, {-.350f, X(256)}, {.350f, X(256)}}, nx, 1, off);
      onSkin(k, hood, rouge, C::TOP, {{.125f, X(445)}, {-.125f, X(445)}, {-.165f, X(625)}, {.165f, X(625)}}, lod ? 2 : 4, lod ? 1 : 3, off);
      if (!lod) onSkin(k, hood, S(0xb4b8bd, M_PLAIN, .4f), C::TOP, {{.030f, X(480)}, {-.030f, X(480)}, {-.045f, X(585)}, {.045f, X(585)}}, 2, 2, off + .002f);
      for (float s : {1.f, -1.f}) onSkin(k, hood, blue, C::TOP, {{.632f * s, X(520)}, {.612f * s, X(520)}, {.640f * s, X(1080)}, {.660f * s, X(1080)}}, 1, lod ? 2 : 5, off);
    }
    // the bar: a white field with the word in the middle, orange beside it with a turning lamp in each, a blue lamp at both ends; on a black rail and two feet
    vec3 p{0, 0, 0}, n;
    const float x = q.x(2450);
    if (!k.find(C::TOP, x, .02f, p, n)) return;
    MB m(&body);
    const float y = 1.545f, hy = .055f, hx = lod ? .125f : .145f;
    if (lod > 1) {
      m.st = S(0xe9ebec, M_PLAIN, .3f), m.box({x, y, 0}, {hx, hy, .40f}), m.box({x, 1.445f, 0}, {.05f, .05f, .45f});
      m.st = S(0x1e3ab0, M_PLAIN, .1f);
      for (float s : {1.f, -1.f}) m.box({x, y, .485f * s}, {hx, hy, .085f});
      return;
    }
    m.st = S(0x17181a, M_PLAIN, .5f);
    m.box({x, 1.480f, 0}, {hx - .03f, .012f, .555f});
    m.st = S(0x8c9094, M_PLAIN, .5f);
    for (float s : {1.f, -1.f}) m.box({x, 1.425f, .470f * s}, {.045f, .055f, .018f});
    auto part = [&](float z, float hz, unsigned col, float gloss) {
      m.st = S(col, M_PLAIN, gloss);
      lod ? m.box({x, y, z}, {hx, hy, hz}) : m.roundBox({x, y, z}, {hx, hy, hz}, .030f);
    };
    part(0, .135f, 0xf1f2ef, .35f);
    for (float s : {1.f, -1.f}) {
      part(.270f * s, .134f, 0xb4641e, .10f), part(.485f * s, .080f, 0x1e2c8c, .08f);
      if (lod) continue;
      m.st = S(0xe39a3c, M_PLAIN, .12f);  // the turning lamp shows through as a paler round
      for (int e : {1, -1}) m.cyl({x + e * (hx - .004f), y, .270f * s}, {x + e * (hx + .0015f), y, .270f * s}, .040f, .038f, 12);
      MB l(&o.lit[s > 0 ? LT_BLUE : LT_RED]);
      l.st = S(0x2850ff, M_GLOW, .4f, .6f);
      l.roundBox({x, y, .485f * s}, {hx + .003f, hy + .003f, .083f}, .030f);
    }
    m.st = word;
    for (int e : {1, -1}) m.quadUV({x + e * (hx + .003f), y - .0425f, .1225f * e}, {x + e * (hx + .003f), y - .0425f, -.1225f * e}, {x + e * (hx + .003f), y + .0425f, -.1225f * e}, {x + e * (hx + .003f), y + .0425f, .1225f * e}, w);
    if (lod) return;
    if (k.find(C::TOP, q.x(3300), .15f, p, n)) m.st = S(0x141517, M_PLAIN, .5f), m.cyl({p.x, p.y - .01f, -.15f}, {p.x - .05f, p.y + .30f, -.15f}, .004f, .0025f, 5);
    // the radio with its hand microphone
    const vec3 r{k.c.cabin.dash[3].x - .030f, k.c.cabin.dash[4].y - .035f, .115f};
    m.st = S(0x1a1b1d, M_PLAIN, .6f);
    m.box(r, {.030f, .026f, .080f}), m.box(r + vec3{-.045f, -.010f, .055f}, {.014f, .034f, .020f});
    m.st = S(0x38e070, M_GLOW, .4f, .4f), m.box(r + vec3{-.0305f, .008f, -.030f}, {.0008f, .006f, .028f});
  };
  return c;
}
#endif
#endif
