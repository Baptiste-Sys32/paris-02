// The lorry that brings the goods to the shops of Paris: twelve tonnes, the short cab of car_fire_engine.inc and a white box with the names of firms that do not exist
#ifdef KIT_CAR
KIT_CAR(VK_LORRY, "Box Lorry", VK_TRUCK, "A DELIVERY LORRY", 2, false, 0, 1, lorryShape,
        {4.125f, 1.70f, 1.255f}, 1.92f, .485f, .285f, 2.725f, -1.795f, .945f, 7600, 170, 29, .86f, .78f, .58f, 1.05f, 0, 6, {2.99f, 1.70f, -.56f}, {3.66f, 0, -1.95f}, 42000)
#else
static CarShape lorryShape() {
  typedef CarShape C;
  CarShape c = midlumCab(false);
  const C::Mm q{8250};
  c.paints = {0xecedec, 0xecedec, 0xecedec, 0x1f3f8f, 0xe4e2da};
  c.tailAt = {q.x(8200), .80f, .90f};
  c.more = [q](CarKit &k, CarModel &o, int lod, Mesh *all) {
    Mesh &body = all ? *all : o.body;
    LorryFit f(&body, lod);
    MB &m = f.m;
    const Finish white = S(0xecedea, M_PLAIN, .32f), alu = S(0xb9bdc1, M_METAL, .38f, 0, .6f), black = S(0x131416, M_PLAIN, .7f), seam = S(0xc3c5c3, M_PLAIN, .5f), dark = S(0x26282b, M_PLAIN, .7f), orange = S(0xd8720c, M_PLAIN, .10f), paint = S(0xffffff, M_CARPAINT, .32f);
    f.frame(5920, 8180, true);
    f.mirrors(), f.steps(), f.shell(0);
    f.guard(1400, 560, 700, 1090, 2.05f, 3.25f), f.guard(5920, 540, 640, 1215, .28f, 2.92f);
    if (lod < 2) f.block(1745, 1800, 250, 330, 1000, 2850, black), f.block(1745, 1860, -420, -260, 1000, 2300, black);  // the pipe for the air and a box behind the cab
    if (!lod) f.two(480, 600, 1115, 1240, 2640, 2650, black);
    // ---- the box
    const float W = 1255, X0 = 2030, X1 = 8180, H0 = 1050, H1 = 3490;
    for (int e : {-1, 1}) f.face(e, X0, X1, H0, H1, W, white, 780);
    f.face(2, -W, W, H0, H1, X0, white, 900), f.face(0, -W, W, H0, H1, X1, white, 900);
    f.block(X0, X1, -W, W, H1 - 4, H1, S(0xd6d8d6, M_PLAIN, .5f), 63 & ~4);
    f.block(X0, X1, -W, W, H0, H0 + 4, black, 63 & ~8);
    for (float x : {2300.f, 3400.f, 4500.f, 5600.f, 6700.f, 7800.f})
      if (lod < 2) f.block(x, x + 70, -W + 20, W - 20, H0 - 90, H0, dark);
    // silver edges all round
    const float up = lod ? 14.f : 5.f;
    for (int e : {-1, 1}) {
      f.face(e, X0, X1, H0 - 40, H0 + 70, W + up, alu, 1600), f.face(e, X0, X1, H1 - 80, H1 + 6, W + up, alu, 1600);
      if (lod < 2) f.face(e, X0, X0 + 75, H0 + 70, H1 - 80, W + up, alu, 1600), f.face(e, X1 - 75, X1, H0 + 70, H1 - 80, W + up, alu, 1600);
      if (lod) continue;
      for (float x : {2680.f, 3850.f, 4550.f, 6170.f, 7230.f}) {
        f.face(e, x - 5, x + 5, H0 + 70, H1 - 80, W + 1.5f, seam, 2000);
        m.st = alu;
        for (float h = H0 + 130; h < H1 - 100; h += 120)
          for (float s : {-22.f, 22.f}) {
            const vec3 p{q.x(x + s), h * .001f, (W + 1) * .001f * e};
            m.box(p, {.007f, .007f, .003f});
          }
      }
    }
    for (int i : {0, 2}) {  // front and back
      const float x = i ? X0 - up : X1 + up;
      f.face(i, -W, W, H1 - 80, H1 + 6, x, alu, 3000), f.face(i, -W, W, H0 - 40, H0 + 70, x, alu, 3000);
      if (lod < 2)
        for (float e : {-1.f, 1.f}) f.face(i, std::min(e * W, e * (W - 75)), std::max(e * W, e * (W - 75)), H0 + 70, H1 - 80, x, alu, 3000);
    }
    // the door in its right side, on top of the firm's sheet
    const float on = W + 19;
    if (lod < 2) {
      for (float x : {4650.f, 5355.f, 6050.f}) f.face(1, x, x + 36, 1170, 3420, on, alu, 3000);
      f.face(1, 4650, 6086, 1170, 1206, on, alu, 3000), f.face(1, 4650, 6086, 3384, 3420, on, alu, 3000);
      if (!lod) f.block(5310, 5350, 1255, 1292, 1530, 1670, black), f.block(5395, 5435, 1255, 1292, 1530, 1670, black), f.block(4760, 4930, 1255, 1277, 1490, 1590, alu);
    }
    // the two doors at the back: lock bars with their cams, hinges
    if (lod < 2) {
      f.face(0, -7, 7, H0 + 70, H1 - 80, X1 + up + 1, black, 3000);
      for (float e : {-1.f, 1.f}) {
        const float z = 250 * e;
        m.st = alu;
        if (lod) f.block(X1 + 12, X1 + 40, z - 14, z + 14, H0 + 20, H1 - 30, alu);
        else {
          m.cyl({q.x(X1 + 30), (H0 + 10) * .001f, z * .001f}, {q.x(X1 + 30), (H1 - 20) * .001f, z * .001f}, .015f, .015f, 8);
          for (float h : {1100.f, 2250.f, 3400.f}) f.block(X1 + 4, X1 + 48, z - 34, z + 34, h - 26, h + 26, black);
          f.block(X1 + 30, X1 + 52, std::min(z, z + 190 * e), std::max(z, z + 190 * e), 1486, 1514, alu), f.block(X1 + 6, X1 + 40, z + 170 * e - 18, z + 170 * e + 18, 1470, 1530, black);
          for (float h : {1400.f, 2300.f, 3200.f}) f.block(X1 + 5, X1 + 20, std::min(e * 960, e * 1250), std::max(e * 960, e * 1250), h - 28, h + 28, alu), f.block(X1 + 4, X1 + 36, e * 1236 - 16, e * 1236 + 16, h - 50, h + 50, alu);
        }
      }
    }
    // ---- what is below it: buffer, rails that keep cyclists out, markers, flaps
    f.block(8140, 8236, -1150, 1150, 560, 660, alu);
    if (lod < 2) f.two(8060, 8150, 480, 560, 580, 960, dark);
    for (int e : {-1, 1}) {
      f.block(2150, 5230, 1205 * e, 1238 * e, 560, 660, alu), f.block(6665, 7815, 1205 * e, 1238 * e, 560, 660, alu);
      if (lod > 1) continue;
      for (float x : {2500.f, 3520.f, 4900.f, 6900.f, 7600.f}) f.block(x, x + 50, 1190 * e, 1206 * e, 560, 1050, black);
      if (lod) continue;
      for (float x : {2300.f, 4500.f, 5230.f, 6900.f}) f.block(x - 45, x + 45, 1236 * e, 1262 * e, 975, 1012, orange);
      f.block(6560, 6568, 700 * e, 1190 * e, 260, 720, black);
    }
    f.tail(o, all, 8176, 700, 1100, 735, 865, black);
    // ---- the cap over the cab that leads the wind over the box
    {
      const vec2 s[] = {{560, 2915}, {760, 3060}, {1220, 3360}, {1560, 3540}, {1800, 3620}, {1900, 3600}, {1915, 3300}, {1915, 2990}};
      const float w0[] = {620, 700, 800, 860, 890, 885, 885, 885};
      auto P = [&](int i, float z, float dh = 0) { return vec3{q.x(s[i].x), (s[i].y + dh) * .001f, z * .001f}; };
      m.st = paint;
      for (int i = 0; i < 7; i++) {
        const int n = lod ? 1 : 4;
        for (int j = 0; j < n; j++) {
          const float a = lerp(-1, 1, j / (float)n), b = lerp(-1, 1, (j + 1) / (float)n);
          auto bulge = [&](int r, float t) { return P(r, w0[r] * .93f * t, 34 * (1 - t * t) * (r < 5)); };
          m.quad(bulge(i, b), bulge(i, a), bulge(i + 1, a), bulge(i + 1, b));
        }
        for (float e : {-1.f, 1.f}) {  // a slanted edge, then the side down to the roof
          const vec3 a = P(i, w0[i] * .93f * e), b = P(i + 1, w0[i + 1] * .93f * e), c1 = P(i, w0[i] * e, i == 0 ? -20 : -55), d = P(i + 1, w0[i + 1] * e, -55);
          e > 0 ? m.quad(b, a, c1, d) : m.quad(a, b, d, c1);
          if (i > 4) continue;
          const float foot = 2905;
          const vec3 e1{c1.x, std::min(c1.y, foot * .001f), c1.z}, e2{d.x, std::min(d.y, foot * .001f), d.z};
          e > 0 ? m.quad(d, c1, e1, e2) : m.quad(c1, d, e2, e1);
        }
      }
    }
    if (!lod) f.face(0, 380, 880, 1190, 1356, X1 + 8, S(0xffffff, M_SIGN, .5f), 2000, CarSigns::truckRear);
    // ---- the firms: a sheet over each side of the box, for every version of it
    if (!all && !lod)
      for (int v = 0; v < 4; v++) {
        for (int e : {-1, 1}) f.face(e, X0 + 77, X1 - 77, H0 + 72, H1 - 82, W + 17, S(0xffffff, M_SIGN, .4f), 780, CarSigns::truck[v], &o.livery[v]);
      }
    if (!all) o.plate[1] = mTrans({q.x(8240), .61f, 0}) * mQuat(qbasis({0, 0, 1}, {0, 1, 0})), o.plateOn[1] = -1;
  };
  return c;
}
#endif
