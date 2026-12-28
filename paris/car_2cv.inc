// Citroen 2CV 6 Charleston of 1980, beside the older shape of the game (VK_2CV), whose driving, sound and places it has. How such a file is made up: see cars_table.inc.
#ifdef KIT_CAR
KIT_CAR(VK_2CVN, "Citroen 2CV (new)", VK_2CV, "A 2CV", 4, false, 0, .5f, duckShape,
        {1.915f, .72f, .74f}, .88f, .299f, .125f, 1.245f, -1.155f, .63f, 585, 24, 32, .94f, .84f, .64f, .50f, 1, 4, {.0f, .62f, -.29f}, {.15f, 0, -1.35f}, 5500)
#else
// Length, axles and tyres from the maker's list; the rest off seven photos whose cameras were found. Mm: from the front of the bumper, as measured.
// What is bolted on to the shell: the four wings, lamps in pods, both bumpers, bright strips, and a dashboard that is only a shelf.
static void duckParts(CarKit &k, CarModel &o, int lod, Mesh *all) {
  typedef std::vector<vec3> Way;
  const CarShape::Mm q{3830};
  const Finish jet = S(0x0b0c0e, M_PLAIN, .16f), black = S(0x0a0b0c, M_PLAIN, .9f), rubber = S(0x141517, M_PLAIN, .6f), bright = S(0xc3c8cc, M_METAL, .20f, 0, .9f), grey = S(0x9c9ea4, M_METAL, .42f, 0, .5f), white = S(0xd9d9d4, M_PLAIN, .3f), amber = S(0xe07a12, M_PLAIN, .12f, .05f), red = S(0xa81418, M_PLAIN, .14f);
  Mesh &body = all ? *all : o.body;
  const auto P = [&](float x, float h, float z) { return vec3{q.x(x), h * .001f, z * .001f}; };
  const auto way = [&](std::initializer_list<vec3> l) {
    Way w;
    for (auto &p : l) w.push_back(P(p.x, p.y, p.z));
    return w;
  };
  const auto along = [](const Way &w, float u) { return CarKit::curve(w, u * (w.size() - 1)); };
  // everything stands on both sides: f draws the right one, which goes into r, and its mirror picture into l
  const auto both = [](Mesh &r, Mesh &l, const std::function<void(Pen &)> &f) {
    Mesh t;
    Pen b(&t);
    f(b);
    for (int side = 0; side < 2; side++) {
      Mesh &d = side ? l : r;
      const uint32_t v0 = (uint32_t)d.v.size();
      for (Vtx v : t.v) {
        if (side) v.p.z = -v.p.z, v.n.z = -v.n.z;
        d.v.push_back(v);
      }
      for (size_t i = 0; i + 2 < t.i.size(); i += 3) d.i.insert(d.i.end(), {v0 + t.i[i], v0 + t.i[i + (side ? 2 : 1)], v0 + t.i[i + (side ? 1 : 2)]});
    }
  };
  // ---- the front wings: lines along each of them from its foot behind the bumper over the wheel to its foot before the door, from the lip of the opening to the bonnet
  {
    const Way line[] = {way({{404, 385, 700}, {432, 510, 700}, {508, 605, 700}, {616, 668, 700}, {735, 681, 700}, {850, 645, 700}, {948, 566, 700}, {1016, 476, 700}, {1052, 423, 700}}),
                        way({{388, 372, 738}, {413, 507, 738}, {496, 617, 738}, {612, 684, 738}, {735, 697, 738}, {858, 657, 738}, {962, 572, 738}, {1031, 476, 738}, {1070, 415, 738}}),
                        way({{322, 362, 726}, {338, 505, 732}, {420, 642, 734}, {540, 728, 734}, {700, 756, 734}, {860, 712, 734}, {990, 605, 734}, {1090, 485, 734}, {1172, 372, 730}}),
                        way({{254, 356, 640}, {262, 505, 652}, {345, 670, 662}, {480, 768, 670}, {690, 792, 676}, {870, 744, 678}, {1010, 632, 680}, {1118, 500, 684}, {1212, 362, 690}}),
                        way({{206, 352, 500}, {222, 512, 512}, {290, 676, 520}, {420, 782, 545}, {660, 808, 575}, {860, 764, 596}, {1012, 652, 612}, {1130, 512, 632}, {1240, 350, 662}}),
                        way({{152, 352, 280}, {190, 538, 306}, {262, 655, 322}, {400, 762, 348}, {660, 792, 408}, {850, 748, 456}, {1005, 662, 498}, {1130, 520, 530}, {1262, 340, 640}})};
    const auto wing = [&](float u, float v) {
      std::vector<vec3> a;
      for (auto &l : line) a.push_back(along(l, u));
      return along(a, v);
    };
    both(body, body, [&](Pen &b) {
      b.hy = .4f;
      b.m.st = jet;
      if (lod == 2)
        b.grid({0, .25f, .5f, .75f, 1}, {.2f, .6f, 1}, wing);
      else
        b.grid(lin(0, 1, lod ? 8 : 26), lod ? Cuts{.2f, .45f, .72f, 1} : Cuts{0, .1f, .2f, .27f, .36f, .46f, .58f, .7f, .84f, 1}, wing);
      if (lod) return;
      b.m.st = black;
      b.in = true;
      b.grid(lin(0, 1, 12), {.2f, .4f, .7f, 1}, [&](float u, float v) { return wing(u, v) + (vec3{q.x(730), .30f, .50f} - wing(u, v)) * .02f; });
      b.in = false;
      // the rubber flap at its hind foot
      b.m.st = rubber;
      b.m.quad(P(1064, 410, 738), P(1150, 158, 742), P(1240, 162, 742), P(1256, 345, 728));
      b.m.quad(P(1256, 345, 726), P(1240, 162, 740), P(1150, 158, 740), P(1064, 410, 736));
      b.m.quad(P(1150, 160, 600), P(1150, 160, 738), P(1080, 400, 736), P(1080, 400, 560));
      b.m.quad(P(1090, 400, 560), P(1090, 400, 736), P(1160, 160, 738), P(1160, 160, 600));
    });
  }
  // ---- the hind wings: bolted to the body along a line, from there they swell out and hang down over half the wheel
  {
    const Way edge = way({{2693, 408, 652}, {2706, 547, 645}, {2756, 740, 630}, {2866, 858, 612}, {3037, 905, 598}, {3219, 885, 588}, {3402, 790, 580}, {3587, 633, 556}, {3700, 520, 530}, {3738, 470, 512}});
    const Tab wide = {{0, 654}, {.04f, 695}, {.12f, 730}, {.28f, 742}, {.62f, 742}, {.80f, 716}, {.92f, 640}, {1, 520}};
    const auto wing = [&](float u, float v) {  // v: 0 on the body, 1 at the lower edge
      const vec3 e = along(edge, u), f{lerp(q.x(2693), q.x(3738), u), .001f * lerp(lerp(408, 440, smooth(0, .2f, u)), 474, smooth(.6f, 1, u)), 0};
      const float r = 1 - v, z = lerp(e.z, spl(wide, u) * .001f, powf(std::max(0.f, 1 - r * r * r), .55f));
      return vec3{lerp(e.x, f.x, v), lerp(e.y, f.y, v), z};
    };
    both(body, body, [&](Pen &b) {
      b.hy = .4f;
      b.m.st = jet;
      if (lod == 2)
        b.grid({0, .2f, .45f, .75f, 1}, {0, .25f, 1}, wing);
      else if (lod)
        b.grid(lin(0, 1, 9), {0, .1f, .35f, 1}, wing);
      else {
        b.grid(lin(0, 1, 26), {0, .03f, .08f, .15f, .25f, .4f, .65f, 1}, wing);
        b.grid(lin(0, 1, 26), {0, 1}, [&](float u, float v) { return wing(u, 1) + vec3{0, .001f, -.030f * v}; });
        b.m.st = black;
        b.in = true;
        b.grid(lin(0, 1, 12), {.3f, 1}, [&](float u, float v) { return wing(u, v) - vec3{0, 0, .008f}; });
        b.in = false;
      }
    });
    if (!lod) {  // the filler cap, on the right side only
      MB m(&body);
      const vec3 a = P(3421, 759, 600), n = norm(vec3{-.40f, .50f, .77f});
      m.st = rubber;
      m.cyl(a - n * .03f, a + n * .018f, .045f, .043f, 16);
      m.cyl(a + n * .018f, a + n * .026f, .030f, .026f, 12);
    }
  }
  // ---- the lamps in their pods beside the bonnet
  both(body, body, [&](Pen &b) {
    const vec3 a = P(222, 749, 455);
    const int n = lod == 2 ? 6 : lod ? 8 : 20;
    b.hy = 0;
    b.m.st = S(0xffffff, M_CARPAINT, .32f);
    lod ? b.turn(a, {-1, 0, 0}, {{.080f, 0}, {.074f, .075f}, {.001f, .165f}}, n) : b.turn(a, {-1, 0, 0}, {{.079f, .004f}, {.080f, .020f}, {.077f, .060f}, {.066f, .105f}, {.044f, .140f}, {.018f, .158f}, {.001f, .162f}}, n);
    b.m.st = lod ? S(0xb9c0c4, M_METAL, .15f, 0, .6f) : bright;
    if (lod)
      b.turnFlat(a, {0, 0, .076f}, {0, .076f, 0}, n);
    else {
      b.turn(a, {-1, 0, 0}, {{.074f, .002f}, {.075f, -.006f}, {.081f, -.004f}, {.083f, .006f}, {.079f, .010f}}, n);
      b.m.st = black;  // the bar that carries both, through the bonnet
      b.m.cyl(P(305, 672, 250), P(305, 672, 470), .013f, .013f, 8);
      b.m.cyl(P(305, 672, 452), P(300, 700, 455), .020f, .016f, 8);
    }
  });
  if (!lod) {
    both(o.part[VP_LAMP_R], o.part[VP_LAMP_L], [&](Pen &b) {
      b.hy = 0;
      b.in = true;
      b.m.st = S(0xf2f4f6, M_METAL, .12f, 0, .62f);
      b.turn(P(224, 749, 455), {-1, 0, 0}, {{.001f, .060f}, {.040f, .050f}, {.066f, .024f}, {.074f, 0}}, 18);
      b.in = false;
      b.m.st = S(0xf4f6f8, M_PLAIN, .06f);
      b.m.ball(P(262, 749, 455), {.014f, .013f, .013f}, 8, 5);
    });
    both(o.pane[VP_LAMP_R], o.pane[VP_LAMP_L], [&](Pen &b) {
      b.hy = 0;
      b.m.st = S(0xaab2b6, M_PANE, .05f, 0, .16f);
      b.turn(P(219, 749, 455), {1, 0, 0}, {{.075f, 0}, {.050f, .008f}, {.001f, .012f}}, 18);
    });
  }
  if (lod < 2) {
    both(o.lit[LT_HEAD_R], o.lit[LT_HEAD_L], [&](Pen &b) { b.m.st = S(0xfff0c8, M_GLOW, .5f, .50f), b.turnFlat(P(206, 749, 455), {0, 0, .072f}, {0, .072f, 0}, 12); });
    both(o.lit[LT_IND_R], o.lit[LT_IND_L], [&](Pen &b) { b.m.st = S(0xff9a1e, M_GLOW, .5f, .34f), b.turnFlat(P(190, 492, 550), {0, 0, .034f}, {0, .034f, 0}, 8), b.turnFlat(P(3785, 543, 428), {0, 0, -.042f}, {0, .026f, 0}, 4); });
  }
  both(o.part[VP_BUMP_F].v.empty() && all ? *all : body, body, [&](Pen &b) {  // the turn signals in front
    if (lod == 2) return;
    b.hy = 0;
    const vec3 a = P(228, 492, 550), n = norm(vec3{1, .06f, .22f});
    if (!lod) b.m.st = rubber, b.turn(a - n * .03f, n, {{.052f, 0}, {.050f, .034f}, {.040f, .038f}}, 16);
    b.m.st = amber;
    lod ? b.turn(a, n, {{.040f, 0}, {.001f, .03f}}, 6) : b.turn(a, n, {{.040f, 0}, {.039f, .014f}, {.028f, .030f}, {.012f, .037f}, {.001f, .038f}}, 14);
  });
  // ---- the lamps behind: a block in four fields on a rubber foot
  both(body, body, [&](Pen &b) {
    if (lod == 2) {
      b.m.st = red;
      b.m.bbox(P(3782, 512, 293), P(3750, 640, 472), 2);
      return;
    }
    if (!lod) b.m.st = rubber, b.m.roundBox(P(3742, 576, 382), {.022f, .070f, .096f}, .012f);
    b.m.st = red;
    b.m.bbox(P(3783, 577, 293), P(3752, 640, 472), 2);
    b.m.bbox(P(3783, 512, lod ? 293 : 304), P(3752, 576, 384), 2);
    b.m.st = amber;
    b.m.bbox(P(3783, 512, 385), P(3752, 576, 472), 2);
    if (lod) return;
    b.m.st = S(0xc9d0d4, M_PLAIN, .1f);
    b.m.bbox(P(3780, 512, 293), P(3752, 576, 303), 2);
    b.m.st = S(0x5c0b0e, M_PLAIN, .2f);
    for (int i = 0; i < 5; i++) b.m.bbox(P(3784, 584 + i * 10, 297), P(3783, 586 + i * 10, 468), 2);
  });
  if (lod < 2) {
    both(o.lit[LT_TAIL], o.lit[LT_TAIL], [&](Pen &b) { b.m.st = S(0xd81418, M_GLOW, .5f, .16f), b.m.bbox(P(3787, 520, 300), P(3786, 632, 380)), b.m.bbox(P(3787, 584, 380), P(3786, 632, 466)); });
    both(o.lit[LT_BRAKE], o.lit[LT_BRAKE], [&](Pen &b) { b.m.st = S(0xff2214, M_GLOW, .5f, .40f), b.m.bbox(P(3789, 584, 300), P(3788, 632, 466)); });
  }
  // ---- the bumpers: a black band between two grey edges, bent back at the ends, in front with two tall guards
  for (int e = 0; e < 2; e++) {
    Mesh &d = all ? *all : o.part[e ? VP_BUMP_R : VP_BUMP_F];
    const float s = e ? -1.f : 1.f;
    const Way w = e ? way({{3830, 452, 0}, {3830, 452, 200}, {3827, 451, 400}, {3816, 449, 520}, {3798, 446, 600}, {3776, 443, 634}}) : way({{24, 330, 0}, {24, 330, 200}, {30, 332, 350}, {52, 340, 500}, {80, 348, 620}, {106, 352, 715}});
    const Cuts U = lod == 2 ? Cuts{0, .6f, 1} : lod ? Cuts{0, .4f, .7f, 1} : lin(0, 1, 14);
    both(d, d, [&](Pen &b) {
      const auto at = [&](float u, vec2 r) {
        const vec3 p = along(w, u), t = norm(along(w, std::min(1.f, u + .02f)) - along(w, std::max(0.f, u - .02f))), n = norm(vec3{t.z * s, 0, -t.x * s}) * s;
        return p + (n.x * s < 0 ? -n : n) * r.x + vec3{0, r.y, 0};
      };
      const auto part = [&](Finish f, const Way &r) { b.m.st = f, b.grid(U, lin(0, r.size() - 1.f, (int)r.size() - 1), [&](float u, float v) { const vec3 a = r[(int)(v + .5f)]; return at(u, {a.x, a.y}); }); };
      b.hy = 0;
      if (lod) {
        part(grey, {{.012f, .050f, 0}, {.012f, -.050f, 0}});
        if (lod < 2) part(jet, {{.015f, .020f, 0}, {.015f, -.020f, 0}});
      } else {
        const auto face = [&](Finish f, std::initializer_list<vec2> l) {  // one flat strip after the other, so that the edges stay sharp
          const std::vector<vec2> r(l);
          b.m.st = f;
          for (size_t i = 0; i + 1 < r.size(); i++) {
            const vec2 g = r[i + 1] - r[i];
            for (size_t j = 0; j + 1 < U.size(); j++) {
              vec3 p[4] = {at(U[j], r[i]), at(U[j + 1], r[i]), at(U[j + 1], r[i + 1]), at(U[j], r[i + 1])};
              const vec3 want = (at(U[j], r[i] + vec2{-g.y, g.x}) - p[0]) * -1.f;
              if (dot(cross(p[1] - p[0], p[2] - p[0]), want) < 0) std::swap(p[1], p[3]);
              b.m.quad(p[0], p[1], p[2], p[3]);
            }
          }
        };
        if (e) {
          face(grey, {{-.022f, .050f}, {.006f, .052f}, {.013f, .044f}, {.013f, .024f}, {.002f, .020f}});
          face(jet, {{.002f, .020f}, {.002f, -.020f}});
          face(grey, {{.002f, -.020f}, {.013f, -.024f}, {.013f, -.044f}, {.006f, -.052f}, {-.022f, -.050f}});
        } else {  // the front one is a broad shelf with a lip
          face(grey, {{-.085f, .060f}, {-.010f, .042f}, {.006f, .034f}, {.009f, .024f}, {.002f, .020f}});
          face(jet, {{.002f, .020f}, {.002f, -.026f}});
          face(grey, {{.002f, -.026f}, {.010f, -.030f}, {.010f, -.046f}, {.002f, -.052f}, {-.022f, -.050f}});
        }
        face(black, {{-.022f, -.050f}, {e ? -.022f : -.085f, e ? .050f : .060f}});
      }
      if (!e && lod < 2) {
        b.m.st = grey;
        const vec3 a = P(8, 271, 324), c = P(62, 491, 370);
        const vec3 g[4] = {{a.x - .030f, a.y, a.z}, {a.x - .030f, a.y, c.z}, {c.x, a.y, c.z}, {c.x, a.y, a.z}}, h[4] = {{a.x - .040f, c.y + .012f, a.z}, {a.x - .040f, c.y + .012f, c.z}, {c.x + .012f, c.y - .004f, c.z}, {c.x + .012f, c.y - .004f, a.z}};
        CarBuild::taper(b.m, g, h);
        b.m.st = rubber;
        const vec3 g1[4] = {{a.x - .012f, a.y + .008f, a.z + .003f}, {a.x - .012f, a.y + .008f, c.z - .003f}, {a.x - .031f, a.y, c.z}, {a.x - .031f, a.y, a.z}}, h1[4] = {{a.x - .008f, c.y - .06f, a.z + .003f}, {a.x - .008f, c.y - .06f, c.z - .003f}, {a.x - .041f, c.y + .010f, c.z}, {a.x - .041f, c.y + .010f, a.z}};
        CarBuild::taper(b.m, g1, h1);
      }
    });
  }
  if (lod == 2) return;
  // ---- lines on the skin
  const auto skin = [&](float x, float h, float off) {
    vec3 p{q.x(x), h * .001f, .6f}, n{0, 0, 1};
    k.find(CarShape::SIDE, q.x(x), h * .001f, p, n);
    return p + n * off;
  };
  const auto line = [&](Mesh &r, Mesh &l, std::initializer_list<vec2> pts, float w, int n, Finish f, float off = .0025f) {
    const std::vector<vec2> c(pts);
    both(r, l, [&](Pen &b) {
      b.m.st = f;
      b.hy = -9;
      b.grid(lin(0, 1, n), {-1, 1}, [&](float u, float v) {
        const float a = clampf(u, 0, 1) * (c.size() - 1);
        const vec2 p = CarKit::curve(c, a), t = CarKit::curve(c, std::min(c.size() - 1.f, a + .05f)) - CarKit::curve(c, std::max(0.f, a - .05f));
        const vec2 e = norm(vec2{-t.y, t.x}) * (w * v);
        return skin(p.x + e.x, p.y + e.y, off);
      });
      for (auto &v : b.m.out->v) v.n = v.n.z < 0 ? -v.n : v.n;
      for (size_t i = 0; i + 2 < b.m.out->i.size(); i += 3) {
        const Vtx *v = b.m.out->v.data();
        uint32_t *t = &b.m.out->i[i];
        if (cross(v[t[1]].p - v[t[0]].p, v[t[2]].p - v[t[0]].p).z < 0) std::swap(t[1], t[2]);
      }
    });
  };
  Mesh &fr = o.part[VP_DOOR_FR], &fl = o.part[VP_DOOR_FL], &rr = o.part[VP_DOOR_RR], &rl = o.part[VP_DOOR_RL];
  const int m = lod ? 1 : 3;
  line(body, body, {{2745, 952}, {2806, 962}, {3004, 950}, {3193, 900}, {3345, 830}, {3497, 713}, {3632, 577}, {3700, 500}}, lod ? 6 : 4.5f, m * 6, bright);
  line(body, body, {{1290, 337}, {1700, 356}, {2200, 379}, {2654, 401}}, 15, m * 2, bright, .006f);
  line(body, body, {{967, 686}, {1047, 635}, {1153, 576}, {1252, 556}}, 9, m * 3, white);
  line(fr, fl, {{1276, 552}, {1327, 545}, {1548, 508}, {1807, 487}, {2084, 478}}, lod ? 7 : 5.5f, m * 3, white);
  line(rr, rl, {{2106, 478}, {2274, 503}, {2426, 556}, {2558, 636}, {2652, 753}, {2727, 896}, {2744, 935}}, lod ? 7 : 5.5f, m * 6, white);
  if (lod) return;
  line(body, body, {{1254, 350}, {1248, 600}, {1247, 800}, {1269, 897}, {1338, 995}, {1434, 1141}, {1551, 1287}, {1688, 1387}, {1862, 1440}, {2070, 1478}, {2273, 1481}, {2464, 1449}, {2619, 1377}, {2734, 1265}, {2793, 1131}, {2799, 1020}, {2795, 966}}, 5, 48, bright, .004f);
  line(fr, fl, {{1316, 927}, {1700, 938}, {2080, 948}}, 3.5f, 8, bright);
  line(rr, rl, {{2106, 948}, {2450, 957}, {2764, 967}}, 3.5f, 8, bright);
  // ---- handles, hinges of the lid, its latch
  for (int e = 0; e < 2; e++)
    both(e ? rr : fr, e ? rl : fl, [&](Pen &b) {
      const vec3 a = e ? skin(2722, 945, 0) : skin(2006, 918, 0);
      b.m.st = bright;
      b.m.cyl(a - vec3{0, 0, .004f}, a + vec3{0, 0, .012f}, .024f, .020f, 14);
      b.m.cyl(a, a + vec3{0, 0, .040f}, .009f, .009f, 8);
      b.m.roundBox(a + vec3{-.030f, .002f, .040f}, {.046f, .009f, .007f}, .005f);
    });
  both(fr, fl, [&](Pen &b) {  // the thin stem of the mirror
    b.m.st = bright;
    b.m.cyl(skin(1356, 1000, -.005f), P(1368, 1070, 745), .006f, .005f, 6, false);
  });
  both(body, body, [&](Pen &b) {  // the strip over the hinge of the boot lid, and the one below the windscreen
    b.hy = 0;
    b.m.st = bright;
    vec3 h[6], n;
    for (int i = 0; i < 6; i++) h[i] = P(3372, 1112, 480), k.find(CarShape::BACK, i * .0955f, 1.112f, h[i], n), h[i] += n * .004f;
    for (int i = 0; i < 5; i++) b.m.cyl(h[i], h[i + 1], .009f, .009f, 8, false);
    b.m.cyl(h[5] - vec3{0, 0, .004f}, h[5] + vec3{0, 0, .014f}, .013f, .013f, 8);
    const Way w = way({{1250, 1046, 0}, {1258, 1046, 260}, {1282, 1044, 440}, {1300, 1042, 512}});
    for (int i = 0; i < 6; i++) b.m.cyl(along(w, i / 6.f), along(w, (i + 1) / 6.f), .007f, .007f, 6, false);
  });
  {
    MB t(&o.part[VP_TRUNK]);
    const vec3 a = P(3718, 712, 0), n = norm(vec3{-.93f, .36f, 0});
    t.st = bright;
    t.cyl(a - n * .01f, a + n * .012f, .024f, .022f, 14);
    t.cyl(a, a + n * .032f, .010f, .010f, 8);
    t.roundBox(a + n * .034f, {.007f, .010f, .055f}, .006f);
  }
  {  // the silencer under the left sill and its pipe
    MB t(&body);
    t.st = S(0x4a4b4d, M_METAL, .6f, 0, .3f);
    t.cyl(P(1500, 285, -470), P(2254, 300, -470), .042f, .042f, 10);
    t.tube({P(2254, 300, -470), P(2700, 310, -500), P(3300, 330, -528), P(3705, 335, -528)}, .017f, 7);
  }
  for (auto &v : o.guts.v)
    if (v.p.x > .4f) v.p.z *= .66f;  // a narrow engine for a narrow bonnet
  // ---- inside: the shelf that is the dashboard with the box of instruments on it, the gear lever that comes out of it, a black tray below
  Pen b(&body);
  const auto &C = k.c.cabin;
  const vec3 g{C.dash[2].x + .035f, 1.022f, C.helm.z};
  b.m.st = S(0x1c1d1f, M_PLAIN, .5f);
  b.m.roundBox(g, {.050f, .046f, .105f}, .012f);
  b.m.st = bright;
  b.m.box(g - vec3{.0505f, 0, 0}, {.0015f, .040f, .098f});
  b.m.st = S(0x0d0e10, M_PLAIN, .3f);
  b.m.box(g - vec3{.0525f, 0, 0}, {.0015f, .034f, .092f});
  b.m.st = S(0xc8ccc8, M_PLAIN, .4f);
  for (int i = 0; i < 9; i++) {  // the scale of the speed in a half round
    const float a = PI * (.08f + i * .105f);
    b.m.box(g + vec3{-.0545f, sinf(a) * .036f - .018f, cosf(a) * .052f}, {.0008f, .0035f, .0016f});
  }
  b.m.st = S(0xd05a20, M_PLAIN, .4f);
  b.m.quad(g + vec3{-.0555f, -.020f, -.002f}, g + vec3{-.0555f, .010f, -.036f}, g + vec3{-.0555f, .013f, -.034f}, g + vec3{-.0555f, -.016f, .002f});
  b.m.st = S(0x2a2b2d, M_PLAIN, .5f);
  for (float z : {-.150f, .150f}) b.m.roundBox(g + vec3{-.030f, -.014f, z}, {.022f, .022f, .034f}, .008f);
  b.m.st = S(0x8a8d90, M_METAL, .35f, 0, .6f);
  const vec3 r{C.dash[3].x + .02f, .930f, -.045f};
  b.m.cyl(r, r + vec3{-.150f, .010f, 0}, .0065f, .0065f, 8, false);
  b.m.cyl(r + vec3{-.150f, .010f, 0}, r + vec3{-.170f, -.028f, 0}, .0065f, .0065f, 8, false);
  b.m.st = S(0x121314, M_PLAIN, .3f);
  b.m.ball(r + vec3{-.172f, -.045f, 0}, {.021f, .023f, .021f}, 12, 8);
  b.m.st = S(0x1c1d1f, M_PLAIN, .8f);
  b.m.bbox({C.dash[4].x + .02f, .775f, .02f}, {C.dash[4].x + .20f, .785f, .50f});
  b.m.bbox({C.dash[4].x + .02f, .775f, .02f}, {C.dash[4].x + .026f, .815f, .50f});
}
static CarShape duckShape() {
  typedef CarShape C;
  CarShape c;
  const C::Mm q{3830};
  // The shell is the narrow bonnet and the cabin; the wings are bolted on to it in duckParts. 9 lines along it: underside, foot of the doors, five up the door, two at the foot of the glass and edge of the bonnet.
  auto rib = [&](float x, float z, C::Line p) { c.rib.push_back({{q.x(x), z * .001f}, p}); };
  c.plan = q.line({{138, 0}, {139, 150}, {146, 228}, {175, 268}, {230, 300}, {344, 332}, {500, 374}, {670, 412}, {850, 455}, {1000, 495}, {1140, 533}, {1215, 567}, {1270, 628}, {1330, 660}, {1420, 669}, {1700, 671}, {2090, 671}, {2500, 668}, {2760, 662}, {3000, 652}, {3200, 632}, {3400, 602}, {3560, 570}, {3680, 540}, {3735, 505}, {3758, 440}, {3768, 250}, {3770, 0}});
  rib(138, 0, {{0.395f, 0.012f}, {0.425f, 0.002f}, {0.480f, 0}, {0.560f, 0}, {0.605f, 0}, {0.630f, 0.007f}, {0.638f, 0.012f}, {0.642f, 0.015f}, {0.645f, 0.017f}});
  rib(139, 150, {{0.395f, 0.014f}, {0.425f, 0.002f}, {0.480f, 0.001f}, {0.560f, 0.001f}, {0.605f, 0.001f}, {0.631f, 0.006f}, {0.639f, 0.012f}, {0.643f, 0.015f}, {0.646f, 0.017f}});
  rib(146, 228, {{0.393f, 0.019f}, {0.425f, 0.002f}, {0.480f, 0.001f}, {0.560f, 0.001f}, {0.605f, 0.002f}, {0.632f, 0.006f}, {0.640f, 0.012f}, {0.644f, 0.016f}, {0.648f, 0.018f}});
  rib(175, 268, {{0.386f, 0.030f}, {0.423f, 0.003f}, {0.480f, 0.001f}, {0.564f, 0.002f}, {0.611f, 0.004f}, {0.647f, 0.016f}, {0.655f, 0.020f}, {0.660f, 0.023f}, {0.664f, 0.026f}});
  rib(230, 300, {{0.382f, 0.029f}, {0.421f, 0.003f}, {0.480f, 0.001f}, {0.572f, 0.002f}, {0.625f, 0.008f}, {0.676f, 0.018f}, {0.687f, 0.022f}, {0.694f, 0.025f}, {0.698f, 0.029f}});
  rib(344, 332, {{0.379f, 0.022f}, {0.417f, 0.003f}, {0.480f, 0.001f}, {0.583f, 0.003f}, {0.680f, 0.010f}, {0.731f, 0.014f}, {0.753f, 0.016f}, {0.764f, 0.020f}, {0.777f, 0.026f}});
  rib(500, 374, {{0.375f, 0.014f}, {0.414f, 0.003f}, {0.480f, 0.001f}, {0.594f, 0.004f}, {0.711f, 0.010f}, {0.773f, 0.017f}, {0.796f, 0.021f}, {0.808f, 0.024f}, {0.831f, 0.027f}});
  rib(670, 412, {{0.368f, 0.014f}, {0.410f, 0.003f}, {0.480f, 0.001f}, {0.600f, 0.005f}, {0.725f, 0.010f}, {0.801f, 0.021f}, {0.827f, 0.025f}, {0.841f, 0.027f}, {0.856f, 0.035f}});
  rib(1000, 495, {{0.350f, 0.016f}, {0.390f, 0.003f}, {0.470f, 0.001f}, {0.590f, 0.005f}, {0.725f, 0.010f}, {0.820f, 0.022f}, {0.866f, 0.024f}, {0.891f, 0.028f}, {0.917f, 0.036f}});
  rib(1215, 567, {{0.330f, 0.018f}, {0.362f, 0.004f}, {0.454f, 0.002f}, {0.574f, 0.008f}, {0.706f, 0.015f}, {0.820f, 0.026f}, {0.886f, 0.028f}, {0.937f, 0.029f}, {0.997f, 0.070f}});
  rib(1270, 628, {{0.325f, 0.018f}, {0.356f, 0.004f}, {0.450f, 0.002f}, {0.570f, 0.010f}, {0.700f, 0.018f}, {0.820f, 0.034f}, {0.896f, 0.046f}, {0.952f, 0.055f}, {1.012f, 0.089f}});
  rib(1330, 660, {{0.325f, 0.018f}, {0.356f, 0.004f}, {0.450f, 0.002f}, {0.570f, 0.011f}, {0.700f, 0.019f}, {0.820f, 0.038f}, {0.903f, 0.054f}, {0.957f, 0.063f}, {1.002f, 0.080f}});
  rib(1420, 669, {{0.327f, 0.018f}, {0.358f, 0.004f}, {0.453f, 0.003f}, {0.572f, 0.012f}, {0.701f, 0.020f}, {0.822f, 0.041f}, {0.910f, 0.058f}, {0.960f, 0.067f}, {0.998f, 0.083f}});
  rib(2090, 671, {{0.370f, 0.018f}, {0.402f, 0.002f}, {0.490f, 0.012f}, {0.600f, 0.019f}, {0.720f, 0.027f}, {0.850f, 0.051f}, {0.944f, 0.072f}, {0.975f, 0.078f}, {1.004f, 0.083f}});
  rib(2650, 665, {{0.395f, 0.018f}, {0.430f, 0.002f}, {0.500f, 0.012f}, {0.610f, 0.018f}, {0.730f, 0.027f}, {0.860f, 0.048f}, {0.960f, 0.070f}, {0.992f, 0.076f}, {1.022f, 0.080f}});
  rib(3000, 652, {{0.398f, 0.019f}, {0.437f, 0.003f}, {0.506f, 0.011f}, {0.608f, 0.017f}, {0.738f, 0.028f}, {0.854f, 0.046f}, {0.944f, 0.066f}, {0.979f, 0.075f}, {1.012f, 0.081f}});
  rib(3200, 632, {{0.400f, 0.020f}, {0.439f, 0.004f}, {0.509f, 0.009f}, {0.605f, 0.016f}, {0.740f, 0.028f}, {0.838f, 0.044f}, {0.912f, 0.062f}, {0.944f, 0.073f}, {0.963f, 0.080f}});
  rib(3400, 602, {{0.404f, 0.020f}, {0.440f, 0.004f}, {0.510f, 0.008f}, {0.600f, 0.015f}, {0.705f, 0.024f}, {0.775f, 0.038f}, {0.826f, 0.055f}, {0.850f, 0.068f}, {0.866f, 0.077f}});
  rib(3560, 570, {{0.408f, 0.020f}, {0.440f, 0.004f}, {0.510f, 0.007f}, {0.586f, 0.014f}, {0.643f, 0.020f}, {0.686f, 0.034f}, {0.720f, 0.049f}, {0.743f, 0.060f}, {0.759f, 0.069f}});
  rib(3680, 540, {{0.410f, 0.020f}, {0.440f, 0.004f}, {0.509f, 0.007f}, {0.575f, 0.014f}, {0.608f, 0.021f}, {0.630f, 0.031f}, {0.647f, 0.043f}, {0.662f, 0.052f}, {0.674f, 0.058f}});
  rib(3735, 505, {{0.410f, 0.020f}, {0.440f, 0.004f}, {0.508f, 0.007f}, {0.575f, 0.014f}, {0.601f, 0.019f}, {0.620f, 0.025f}, {0.632f, 0.030f}, {0.643f, 0.034f}, {0.653f, 0.040f}});
  rib(3758, 440, {{0.410f, 0.020f}, {0.440f, 0.004f}, {0.508f, 0.006f}, {0.575f, 0.014f}, {0.600f, 0.006f}, {0.618f, 0.013f}, {0.630f, 0.017f}, {0.640f, 0.020f}, {0.650f, 0.024f}});
  rib(3770, 0, {{0.410f, 0.013f}, {0.440f, 0.002f}, {0.500f, 0.005f}, {0.575f, 0.013f}, {0.600f, 0.016f}, {0.618f, 0.022f}, {0.630f, 0.025f}, {0.640f, 0.028f}, {0.650f, 0.031f}});
  c.even = .10f;
  c.arch[0] = {.345f, .299f, 0, .01f};
  c.arch[1] = {.345f, .299f, 0, .01f};
  auto post = [&](float x0, float h0, float z0, float x1, float h1, float z1, float bow, bool free) { c.post.push_back({{q.x(x0), h0 * .001f, z0 * .001f}, {q.x(x1), h1 * .001f, z1 * .001f}, bow, free}); };
  post(1262, 1045, 0, 1520, 1400, 0, 0, true);
  post(1276, 1042, 300, 1526, 1396, 300, 0, true);
  post(1310, 1020, 518, 1546, 1376, 474, 0, false);
  post(1420, 998, 586, 1660, 1424, 505, .3f, false);
  post(1700, 998, 588, 1850, 1462, 518, .3f, false);
  post(2090, 1004, 588, 2080, 1486, 524, .3f, false);
  post(2480, 1016, 588, 2400, 1490, 522, .3f, false);
  post(2790, 1020, 584, 2650, 1470, 512, .3f, false);
  post(3040, 1008, 565, 2850, 1436, 500, .3f, false);
  post(3300, 918, 535, 2980, 1408, 484, .5f, false);
  post(3540, 780, 505, 3040, 1398, 466, .75f, false);
  post(3712, 652, 478, 3066, 1394, 446, 1, false);
  post(3739, 650, 300, 3078, 1428, 300, 1, false);
  post(3739, 650, 0, 3080, 1436, 0, 1, false);
  c.side0 = 2, c.side1 = 11;
  // of the boot lid, which is rounder than the rear window over it
  c.bend = {{0, 0}, {.15f, .044f}, {.32f, .064f}, {.48f, .066f}, {.60f, .046f}, {.70f, .026f}, {.94f, .002f}, {1, 0}};
  c.crest = q.line({{1520, 1400}, {1560, 1416}, {1696, 1465}, {1845, 1505}, {1964, 1533}, {2135, 1574}, {2310, 1596}, {2468, 1597}, {2606, 1585}, {2763, 1553}, {2901, 1511}, {3019, 1463}, {3080, 1436}});
  c.round = 3.4f, c.square = true;
  c.bonnet = q.line({{155, 645}, {178, 690}, {228, 752}, {287, 808}, {331, 852}, {410, 898}, {528, 939}, {724, 976}, {920, 1000}, {1116, 1017}, {1224, 1023}});
  c.corner = q.x(222);
  c.bonnetRound = 2.6f;
  c.cowl = {{0, q.x(1224)}, {.30f, q.x(1226)}, {.45f, q.x(1229)}, {.53f, q.x(1234)}};
  c.press = {{C::TOP, {{q.x(1212), .070f}, {q.x(900), .064f}, {q.x(600), .054f}, {q.x(400), .044f}, {q.x(290), .036f}, {q.x(205), .030f}}, .024f, .006f}, {C::TOP, {{q.x(1212), .205f}, {q.x(900), .188f}, {q.x(600), .156f}, {q.x(400), .126f}, {q.x(290), .104f}, {q.x(205), .088f}}, .026f, .006f}, {C::TOP, {{q.x(1212), .345f}, {q.x(900), .314f}, {q.x(600), .258f}, {q.x(420), .212f}, {q.x(300), .172f}, {q.x(215), .146f}}, .026f, .006f},
             {C::BACK, {{.052f, 1.09f}, {.052f, .90f}, {.052f, .74f}}, .013f, .006f}};
  // ---- finishes ----
  const Finish paint = S(0xffffff, M_CARPAINT, .32f), jet = S(0x0b0c0e, M_PLAIN, .16f), black = S(0x0a0b0c, M_PLAIN, .9f), rubber = S(0x141517, M_PLAIN, .55f), cloth = S(0x17181a, M_PLAIN, .72f), bright = S(0xc3c8cc, M_METAL, .20f, 0, .9f);
  const int TUB = CarKit::TUB, UPPER = CarKit::UPPER, ROOF = CarKit::ROOF;
  auto cut = [&](C::What w, C::From f, C::Outline p, float a = 0, Finish top = {}, int far = 1, int sheets = 255) { c.cut.push_back({w, f, p, a, top, {}, {}, far, 0, sheets}); };
  // ---- moving parts ----
  cut(C::DOOR_F, C::SIDE, q.side({{1270, 364, 0}, {1262, 600, -1}, {1262, 796, -1}, {1283, 891, -1}, {1351, 987, -1}, {1447, 1131, -1}, {1562, 1275, -1}, {1695, 1372, -1}, {1865, 1424, -1}, {2070, 1462, 0}, {2096, 408, 0}}));
  cut(C::DOOR_R, C::SIDE, q.side({{2096, 408, 0}, {2070, 1462, 0}, {2269, 1465, -1}, {2457, 1434, -1}, {2607, 1365, -1}, {2719, 1258, -1}, {2777, 1129, -1}, {2787, 980, -1}, {2750, 782, -1}, {2700, 590, -1}, {2648, 435, 0}}));
  cut(C::BONNET, C::TOP, {});
  // two colours: black roof, hind quarters and sills, the doors, the bonnet and the boot lid red. Everything behind the rear door and over both doors
  cut(C::LAYER, C::SIDE, q.side({{1515, 1330, 0}, {1550, 1285, 0}, {1688, 1385, -1}, {1862, 1438, -1}, {2070, 1476, 0}, {2273, 1479, -1}, {2464, 1447, -1}, {2618, 1375, -1}, {2732, 1264, -1}, {2791, 1131, -1}, {2801, 978, -1}, {2764, 779, -1}, {2714, 590, -1}, {2662, 432, 0}, {2662, 200, 0}, {3950, 200, 0}, {3950, 1700, 0}, {1500, 1700, 0}}), 0, jet, 2, TUB | UPPER);
  // below the white line that sweeps down from the front wing and up again behind
  cut(C::LAYER, C::SIDE, q.side({{940, 700, 0}, {1047, 630, -1}, {1153, 574, -1}, {1327, 536, -1}, {1548, 500, -1}, {1807, 479, -1}, {2098, 470, -1}, {2274, 495, -1}, {2426, 548, -1}, {2558, 628, -1}, {2652, 745, -1}, {2712, 860, -1}, {2742, 943, 0}, {2790, 943, 0}, {2790, 200, 0}, {900, 200, 0}, {900, 700, 0}}), 0, jet, 2, TUB);
  // under the wings nothing is red
  cut(C::LAYER, C::SIDE, q.side({{170, 300, 0}, {190, 530, 0}, {262, 648, 0}, {400, 755, -1}, {530, 783, -1}, {660, 785, -1}, {760, 772, -1}, {850, 741, -1}, {1005, 652, 0}, {1005, 200, 0}, {170, 200, 0}}), 0, black, 2, TUB);
  // the hollow in the flank under the edge of the bonnet, where the heater draws its air
  cut(C::LAYER, C::SIDE, q.side({{1140, 925, 10}, {1040, 902, 0}, {860, 868, 0}, {520, 806, 0}, {700, 806, 0}, {900, 822, 0}, {970, 838, -1}, {1020, 868, -1}, {1070, 905, -1}}), -.020f, paint, 0, TUB);
  // the roof is a black cloth that is rolled back from the header
  cut(C::LAYER, C::TOP, C::Outline{{q.x(1500), 0, -.05f, 0}, {q.x(1500), 0, .60f, 0}, {q.x(3110), 0, .60f, 0}, {q.x(3110), 0, -.05f, 0}}, 0, cloth, 2, ROOF);
  cut(C::LAYER, C::TOP, C::Outline{{q.x(2800), 0, -.05f, 0}, {q.x(2800), 0, .80f, 0}, {q.x(3900), 0, .80f, 0}, {q.x(3900), 0, -.05f, 0}}, 0, jet, 2, TUB | UPPER);
  cut(C::LAYER, C::TOP, C::Outline{{q.x(1100), 0, -.05f, 0}, {q.x(1100), 0, .80f, 0}, {q.x(1500), 0, .80f, 0}, {q.x(1500), 0, -.05f, 0}}, 0, paint, 2, CarKit::COWL);
  // the tail: black round the boot lid
  cut(C::LAYER, C::BACK, q.front({{-50, 300, 0}, {700, 300, 0}, {700, 1115, 0}, {-50, 1115, 0}}), 0, jet, 2, TUB | UPPER);
  cut(C::GATE, C::BACK, q.front({{-50, 652, 0}, {474, 652, 8}, {477, 1106, 0}, {-50, 1106, 0}}), 0, {}, 1, UPPER);
  cut(C::LAYER, C::BACK, q.front({{-50, 652, 0}, {474, 652, 8}, {477, 1106, 0}, {-50, 1106, 0}}), 0, paint, 2, UPPER);
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{2745, 100, 0}, {2738, 299, -1}, {2770, 450, -1}, {2850, 565, -1}, {2960, 625, -1}, {3070, 642, -1}, {3180, 625, -1}, {3290, 565, -1}, {3370, 450, -1}, {3402, 299, -1}, {3395, 100, 0}}), .42f, {}, {}, {}, 2});
  // ---- the glass ----
  cut(C::LAYER, C::FRONT, q.front({{-50, 1354, 0}, {455, 1348, 40}, {500, 1050, 26}, {380, 1050, 0}, {-50, 1053, 0}}), 0, rubber, 1, UPPER);
  cut(C::SCREEN, C::FRONT, q.front({{-50, 1340, 0}, {442, 1334, 34}, {484, 1066, 24}, {-50, 1068, 0}}), 0, {}, 1, UPPER);
  // the lower half of the front window folds up: a bright bar between the two
  cut(C::PANE, C::SIDE, q.side({{1473, 1009, 14}, {1500, 1099, 0}, {1577, 1205, 0}, {2022, 1205, 0}, {2020, 997, 14}, {1509, 987, 14}}), -.004f);
  cut(C::PANE, C::SIDE, q.side({{1590, 1222, 0}, {1679, 1305, -1}, {1809, 1371, -1}, {1921, 1397, 0}, {2023, 1397, 14}, {2022, 1222, 0}}), -.004f);
  cut(C::PANE, C::SIDE, q.side({{2118, 1000, 14}, {2120, 1366, -1}, {2144, 1400, -1}, {2289, 1400, -1}, {2462, 1368, -1}, {2598, 1289, -1}, {2686, 1190, -1}, {2731, 1089, -1}, {2716, 1029, 16}}), -.004f);
  cut(C::PANE, C::SIDE, q.side({{2710, 1349, -1}, {2738, 1405, -1}, {2785, 1420, -1}, {2917, 1392, -1}, {3068, 1295, -1}, {3163, 1205, -1}, {3206, 1113, -1}, {3194, 1040, -1}, {3147, 1019, -1}, {2882, 1020, -1}, {2844, 1037, -1}, {2785, 1202, -1}}), -.006f);
  cut(C::LAYER, C::BACK, q.front({{-50, 1406, 0}, {386, 1406, 60}, {440, 1156, 62}, {-50, 1156, 0}}), 0, rubber, 1, UPPER);
  cut(C::SCREEN, C::BACK, q.front({{-50, 1390, 0}, {372, 1390, 52}, {420, 1173, 54}, {-50, 1173, 0}}), 0, {}, 1, UPPER);
  // ---- the nose ----
  cut(C::LAYER, C::FRONT, q.front({{-50, 626, 0}, {137, 625, 0}, {212, 618, 0}, {236, 602, -1}, {243, 585, -1}, {236, 440, -1}, {212, 420, -1}, {137, 428, 0}, {-50, 430, 0}}), .004f, bright, 1, 255);
  cut(C::LAYER, C::FRONT, q.front({{-50, 610, 0}, {137, 609, 0}, {205, 603, 0}, {226, 585, 0}, {220, 446, 0}, {205, 437, 0}, {-50, 446, 0}}), -.012f, black, 1, 255);
  c.grille.push_back({C::FRONT, q.front({{-50, 610, 0}, {137, 609, 0}, {205, 603, 0}, {226, 585, 0}, {220, 446, 0}, {205, 437, 0}, {-50, 446, 0}}), C::Grille::SLATS, .034f, .0058f, .002f, S(0xb9bdbf, M_PLAIN, .3f)});
  // ---- fitted to it ----
  c.mirror = {q.x(1372), 1.075f, .760f}, c.mirrorHalf = {.030f, .048f, .078f}, c.mirrorF = S(0xb8bcc0, M_METAL, .25f, 0, .85f);
  c.plateF = {.438f, .086f}, c.plateR = {.586f, .012f}, c.plateOnR = VP_BUMP_R;
  c.badgeF = {0, 0}, c.badgeR = {0, 0};
  c.aerial = {0, 0, 9};
  c.wiper = {{C::FRONT, {.27f, 1.040f}, {.25f, 1.085f}, {.02f, 1.165f}}, {C::FRONT, {-.13f, 1.040f}, {-.15f, 1.085f}, {-.38f, 1.165f}}};
  c.headAt = {q.x(219), .749f, .455f};
  c.tailAt = {q.x(3785), .575f, .39f};
  c.cylinders = 2;
  {
    C::Rim w;  // a red dish with a bright domed cap that has a small knob in the middle
    w.rim = .70f, w.f = S(0x4a0c14, M_PLAIN, .25f), w.cap = bright, w.capR = .46f, w.n = 0, w.nuts = 0;
    w.face = [w](Mesh &o, float rr, float h) {
      Pen k(&o);
      k.hy = 0;
      k.m.st = w.f;
      k.turn({0, 0, 0}, {0, 0, 1}, {{rr, h * .74f}, {rr * .97f, h * .86f}, {rr * .92f, h * .80f}, {rr * .86f, h * .50f}, {rr * .80f, h * .40f}, {rr * .72f, h * .46f}, {rr * .60f, h * .62f}, {rr * .48f, h * .68f}, {rr * .30f, h * .68f}}, 28);
      k.m.st = w.cap;
      k.turn({0, 0, 0}, {0, 0, 1}, {{rr * .50f, h * .66f}, {rr * .50f, h * .76f}, {rr * .46f, h * .86f}, {rr * .32f, h * 1.00f}, {rr * .16f, h * 1.08f}, {.001f, h * 1.10f}}, 24);
      k.turn({0, 0, h * 1.08f}, {0, 0, 1}, {{rr * .06f, 0}, {rr * .055f, .010f}, {.001f, .013f}}, 10);
    };
    c.rims = {w};
  }
  // ---- inside ----
  auto &i = c.cabin;
  i.helm = {.400f, .890f, -.29f}, i.helmR = .205f, i.helmTilt = .62f, i.spokes = 1;
  i.bare = true;
  i.floor = .395f, i.firewall = .60f;
  i.dash = {{.60f, 1.000f}, {.575f, 1.000f}, {.545f, .990f}, {.535f, .965f}, {.55f, .925f}, {.575f, .910f}, {.59f, .900f}};
  i.brow = 2;
  i.belt = .985f;
  i.rear = {-.82f, .64f, 0};
  i.shelf = 0, i.shelfX0 = -1.2f, i.shelfX1 = -1.5f;
  i.dashF = S(0x1a1b1d, M_PLAIN, .7f), i.dashLow = S(0x1c1d1f, M_PLAIN, .75f), i.seat = S(0x3a3a3b, M_CLOTH, .95f), i.seatMid = S(0x55555a, M_CLOTH, .95f), i.door = S(0x1b1c1e, M_PLAIN, .8f), i.pillar = S(0x4a0d14, M_PLAIN, .35f), i.roof = S(0xa89f8c, M_CLOTH, .95f),
  i.carpet = S(0x1b1c1d, M_PLAIN, .9f), i.strip = {}, i.strip.col = {0, 0, 0};
  i.lever = C::Cabin::NO_LEVER, i.vents = i.radio = i.dials = false;
  c.more = duckParts;
  c.paints = {0x64101b, 0x64101b, 0x5a0e18};
  return c;
}
#endif
