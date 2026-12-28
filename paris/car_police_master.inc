// The van of the Paris police: the long and high Master (car_master2.inc) with dark windows, in white with a red and two blue bands. Duties, siren and radio are those of
// the police car, see policeCar().
#ifdef KIT_CAR
KIT_CAR(VK_POLICE_VAN, "Police Van", VK_POLICE, "A POLICE VAN", 2, false, 0, .30f, policeMasterShape,
        {2.695f, 1.080f, .985f}, 1.380f, .328f, .205f, 1.796f, -1.781f, .832f, 2150, 84, 41, .90f, .86f, .56f, .85f, 1, 6, {.91f, 1.07f, -.52f}, {1.05f, 0, -1.65f}, 22000)
#else
static CarShape policeMasterShape() {
  CarShape c = masterBody(MASTER_HIGH);
  const CarShape::Mm q{4890}, Q{5390};
  longerVan(c, q.x(2720), .5f, .25f);
  c.paints = {0xf0f1ef};
  c.more = [Q](CarKit &k, CarModel &o, int lod, Mesh *all) {
    typedef CarShape C;
    Mesh &body = all ? *all : o.body;
    const Finish blue = S(0x2b4fa3, M_PLAIN, .35f), rouge = S(0xc4202f, M_PLAIN, .35f);
    const float d0 = Q.x(958), d1 = Q.x(2088), step = lod > 1 ? 9 : lod ? .4f : .15f;
    // the bands, which stop for the word on the sliding door
    if (lod < 2) {
      ribbon(k, o, all, C::SIDE, Q.line({{620, 979}, {700, 990}, {956, 1022}, {1500, 1041}, {2086, 1052}}), .011f, blue, d0, d1, step);
      ribbon(k, o, all, C::SIDE, Q.line({{960, 807}, {1500, 805}, {2086, 804}}), .011f, blue, d0, d1, step);
      ribbon(k, o, all, C::SIDE, Q.line({{3370, 1064}, {4600, 1074}, {5150, 1074}}), .011f, blue, 9, 9, step);
      ribbon(k, o, all, C::SIDE, Q.line({{3370, 876}, {4300, 879}}), .011f, blue, 9, 9, step);
      ribbon(k, o, all, C::SIDE, Q.line({{4680, 879}, {5150, 879}}), .011f, blue, 9, 9, step);
    }
    ribbon(k, o, all, C::SIDE, lod > 1 ? Q.line({{610, 895}, {2086, 925}}) : Q.line({{610, 890}, {956, 926}, {1500, 925}, {2086, 925}}), .035f, rouge, d0, d1, step, .020f * !!lod);
    ribbon(k, o, all, C::SIDE, lod > 1 ? Q.line({{3370, 995}, {4400, 995}, {5150, 995}}) : Q.line({{3370, 995}, {4400, 995}, {4960, 995}, {5060, 995}, {5150, 995}}), .035f, rouge, 9, 9, step);
    for (int lr : {1, -1}) k.print(body, C::SIDE, {Q.x(3290), .858f}, {Q.x(2150), 1.095f}, CarSigns::police, lr, .024f - .018f * !lod, lod > 1 ? 1 : lod ? 2 : 6, 1);
    const vec4 w = CarSigns::police;
    if (lod < 2) k.print(all ? *all : o.part[VP_HOOD], C::FRONT, {-.30f, 1.06f}, {.30f, 1.16f}, {w.z, w.y, w.x, w.w}, 1, .004f, lod ? 2 : 6, lod ? 1 : 3);  // in mirror writing: for whoever has it behind him
    if (lod < 2) {
      k.print(body, C::BACK, {.335f, 1.150f}, {.755f, 1.250f}, w, 1, .004f, lod ? 1 : 4, 1);
      // red and white up both rear edges, leaning inwards with them: a straight strip would stand off the van at its head
      MB e(&body);
      e.st = S(0xffffff, M_SIGN, .4f);
      const vec4 u = CarSigns::slanted[1];
      for (float s : {-1.f, 1.f}) {
        const int rows = lod ? 2 : 6;
        auto at = [&](int j, bool out) {
          const float a = j / (float)rows;
          vec3 p{0, 0, 0}, n{-1, 0, 0};
          k.find(C::BACK, out ? lerp(.862f, .800f, a) : lerp(.808f, .758f, a), lerp(1.44f, 2.04f, a), p, n);
          p = p + n * (lod ? .016f : .006f);
          return vec3{p.x, p.y, p.z * s};
        };
        for (int j = 0; j < rows; j++) e.quadUV(at(j, s < 0), at(j, s > 0), at(j + 1, s > 0), at(j + 1, s < 0), {u.x, lerp(u.y, u.w, j / (float)rows), u.z, lerp(u.y, u.w, (j + 1) / (float)rows)});
      }
    }
    // the lit sign on the cap, the blue lamp behind it, the white knob of the radio; behind a white box with orange lamps and a blue one at each end
    vec3 p{0, 0, 0}, n;
    MB m(&body);
    if (k.find(C::FRONT, .02f, 2.125f, p, n)) {
      const float x = p.x + .012f, h = 2.205f;
      m.st = S(0x2b4fa3, M_PLAIN, .4f);
      if (lod < 2) m.box({x - .10f, h, 0}, {.10f + .03f * !!lod, .094f, .268f});
      m.st = S(0xf4f5f2, M_PLAIN, .4f);
      m.quad({x + .002f + .03f * !!lod, h - .083f, .257f}, {x + .002f + .03f * !!lod, h - .083f, -.257f}, {x + .002f + .03f * !!lod, h + .083f, -.257f}, {x + .002f + .03f * !!lod, h + .083f, .257f});  // white: blue letters on the blue box could not be read
      m.st = S(0xffffff, M_SIGN, .4f);
      m.quadUV({x + .005f + .03f * !!lod, h - .062f, .235f}, {x + .005f + .03f * !!lod, h - .062f, -.235f}, {x + .005f + .03f * !!lod, h + .062f, -.235f}, {x + .005f + .03f * !!lod, h + .062f, .235f}, w);
    }
    if (k.find(C::TOP, Q.x(1800), .02f, p, n)) dome(body, lod ? nullptr : &o.lit[LT_BLUE], {Q.x(1800), p.y, 0}, .080f, .170f, lod);
    if (lod < 2 && k.find(C::TOP, Q.x(1800), .48f, p, n)) m.st = S(0xe8eaea, M_PLAIN, .3f), m.cyl({p.x, p.y - .01f, -.48f}, {p.x, p.y + .09f, -.48f}, .050f, .042f, lod ? 6 : 14);
    if (k.find(C::TOP, Q.x(4930), .02f, p, n)) {
      const vec3 b{Q.x(4930), p.y + .055f, 0};
      m.st = S(0xe8eaea, M_PLAIN, .35f);
      if (lod < 2) m.box(b, {.060f, .075f, .525f});
      if (lod < 2) {
        m.st = S(0xd86a10, M_PLAIN, .12f);
        for (int i = -2; i <= 2; i++) m.cyl(b + vec3{-.058f, 0, i * .2f}, b + vec3{-.072f, 0, i * .2f}, .045f, .040f, lod ? 6 : 14);
      }
      if (lod > 1) m.st = S(0x1a3cc0, M_PLAIN, .08f), m.box(b, {.05f, .06f, .62f});  // so far off the row of lamps is one blue bar
      for (float s : {-1.f, 1.f})
        if (lod < 2) dome(body, lod ? nullptr : &o.lit[LT_RED], b + vec3{0, -.02f, .60f * s}, .055f, .150f, lod);
    }
    highParts(k, o, lod, all, Q, 500);
    if (!lod) masterParts(k, o, 1.75f, 2.36f);
  };
  return c;
}
#endif
