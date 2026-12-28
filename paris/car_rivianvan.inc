// The electric parcel van of Rivian, short body, dark blue-grey fleet dress with the sign of the made-up firm of the older one. How such a file is made up: see cars_table.inc.
#ifdef KIT_CAR
KIT_CAR(VK_EDV2, "Rivian Delivery Van (new)", VK_EDV, "A PARCEL VAN", 2, false, 0, .5f, rivianvanShape,
        {3.15f, 1.205f, 1.15f}, 1.545f, .38f, .24f, 2.20f, -1.79f, .985f, 3300, 130, 34, .88f, .84f, .54f, .85f, 0, 3, {1.52f, 1.16f, -.53f}, {1.45f, 0, -1.83f}, 52000)
#else
// Wheelbase, length and height from the maker's list; the rest from five photos whose cameras were found together (they agree to about 15 mm). The row is that of the
// older one to the last number, so that it drives like it; the body lies 53 mm further ahead over the same axles, because the real one has the longer nose.
static CarShape rivianvanShape() {
  CarShape c;
  typedef CarShape C;
  const C::Mm q{6416};  // the nose lies 3.208 ahead of the middle of the row
  const int TUB = CarKit::TUB, UPPER = CarKit::UPPER, ROOF = CarKit::ROOF;
  auto X = [&](float a) { return q.x(a); };
  c.plan = {{X(0), 0}, {X(2), .390f}, {X(12), .643f}, {X(36), .799f}, {X(85), .902f}, {X(160), .956f}, {X(280), .987f}, {X(500), 1.029f}, {X(800), 1.063f}, {X(1050), 1.073f}, {X(1600), 1.075f}, {X(3200), 1.075f},
            {X(4800), 1.075f}, {X(5700), 1.075f}, {X(6000), 1.068f}, {X(6130), 1.048f}, {X(6220), 1.004f}, {X(6278), .921f}, {X(6300), .799f}, {X(6305), .487f}, {X(6305), 0}};
  c.even = .22f;
  // the lines along it: underside, sill, crease of the skirt, upper edge of the black, foot of the paint, waist, foot of the glass
  c.rib = {{{X(0), 0}, {{.225f, .13f}, {.300f, .030f}, {.460f, 0}, {.716f, .006f}, {.734f, .034f}, {.950f, .046f}, {1.112f, .072f}}},
           {{X(12), .643f}, {{.225f, .13f}, {.300f, .030f}, {.460f, 0}, {.716f, .006f}, {.734f, .034f}, {.950f, .046f}, {1.114f, .072f}}},
           {{X(85), .902f}, {{.228f, .12f}, {.300f, .028f}, {.460f, 0}, {.717f, .005f}, {.736f, .028f}, {.950f, .040f}, {1.122f, .072f}}},
           {{X(280), .987f}, {{.230f, .10f}, {.300f, .024f}, {.480f, 0}, {.724f, .004f}, {.744f, .026f}, {.980f, .038f}, {1.215f, .085f}}},
           {{X(500), 1.029f}, {{.235f, .09f}, {.300f, .022f}, {.520f, .001f}, {.738f, .003f}, {.758f, .024f}, {1.040f, .050f}, {1.330f, .105f}}},
           {{X(800), 1.063f}, {{.240f, .08f}, {.310f, .020f}, {.545f, .002f}, {.756f, .002f}, {.776f, .023f}, {1.060f, .042f}, {1.335f, .084f}}},
           {{X(1300), 1.074f}, {{.250f, .07f}, {.320f, .018f}, {.560f, .002f}, {.762f, .002f}, {.782f, .023f}, {1.060f, .036f}, {1.335f, .058f}}},
           {{X(2400), 1.075f}, {{.300f, .06f}, {.345f, .017f}, {.560f, .002f}, {.764f, .002f}, {.784f, .023f}, {1.060f, .034f}, {1.335f, .046f}}},
           {{X(5600), 1.075f}, {{.300f, .06f}, {.345f, .017f}, {.560f, .002f}, {.764f, .002f}, {.784f, .023f}, {1.060f, .034f}, {1.335f, .046f}}},
           {{X(5950), 1.071f}, {{.310f, .06f}, {.355f, .015f}, {.560f, .002f}, {.764f, .003f}, {.790f, .018f}, {1.060f, .030f}, {1.335f, .042f}}},
           {{X(6130), 1.048f}, {{.330f, .06f}, {.375f, .010f}, {.560f, 0}, {.764f, .008f}, {.790f, .012f}, {1.060f, .024f}, {1.335f, .034f}}},
           {{X(6278), .921f}, {{.345f, .05f}, {.385f, .012f}, {.500f, .008f}, {.764f, .011f}, {.790f, .0115f}, {1.060f, .016f}, {1.335f, .024f}}},
           {{X(6305), 0}, {{.345f, .05f}, {.385f, .012f}, {.480f, .008f}, {.764f, .010f}, {.790f, .0102f}, {1.060f, .013f}, {1.335f, .020f}}}};
  c.fold = {2, 3, 4};
  c.foldFar = {4};
  c.arch[0] = {.455f, .385f, .014f, .06f};
  c.arch[1] = {.30f, .25f, 0, .05f};
  c.post = {{{X(432), 1.312f, 0}, {X(1290), 2.492f, 0}, .25f, true},     {{X(440), 1.314f, .409f}, {X(1300), 2.484f, .439f}, .25f, true},  {{X(478), 1.322f, .741f}, {X(1335), 2.462f, .780f}, .22f, true},
            {{X(545), 1.335f, .926f}, {X(1400), 2.434f, .963f}, 0, false}, {{X(1000), 1.335f, 1.004f}, {X(1900), 2.580f, .965f}, 0, false}, {{X(1900), 1.335f, 1.024f}, {X(2450), 2.600f, .965f}, 0, false},
            {{X(2700), 1.335f, 1.024f}, {X(3080), 2.600f, .965f}, 0, false}, {{X(3700), 1.335f, 1.024f}, {X(3710), 2.600f, .965f}, 0, false}, {{X(4350), 1.335f, 1.024f}, {X(4340), 2.600f, .965f}, 0, false},
            {{X(5000), 1.335f, 1.024f}, {X(4970), 2.600f, .965f}, 0, false}, {{X(5650), 1.335f, 1.024f}, {X(5600), 2.600f, .965f}, 0, false}, {{X(6205), 1.335f, .985f}, {X(6195), 2.600f, .946f}, 0, false},
            {{X(6262), 1.335f, .877f}, {X(6250), 2.690f, .858f}, 0, false}, {{X(6274), 1.335f, .702f}, {X(6260), 2.800f, .702f}, 0, false},  {{X(6277), 1.335f, .351f}, {X(6265), 2.848f, .370f}, 0, false}, {{X(6277), 1.335f, 0}, {X(6266), 2.854f, 0}, 0, false}};
  c.side0 = 3, c.side1 = 11;
  c.bend = {{0, 0}, {.3f, .02f}, {.6f, .03f}, {.85f, .02f}, {1, 0}};
  c.crest = {{X(1290), 2.492f}, {X(1400), 2.588f}, {X(1569), 2.722f}, {X(1757), 2.816f}, {X(1960), 2.876f}, {X(2250), 2.910f}, {X(2900), 2.917f}, {X(4500), 2.917f}, {X(5900), 2.910f}, {X(6200), 2.880f}, {X(6266), 2.854f}};
  c.round = 5;
  c.bonnet = {{X(74), 1.116f}, {X(104), 1.156f}, {X(200), 1.216f}, {X(320), 1.268f}, {X(418), 1.300f}};
  c.corner = X(112);
  c.bonnetRound = 3.2f;
  c.cowl = {{0, X(418)}, {.42f, X(426)}, {.74f, X(464)}, {.926f, X(530)}};

  // ---- finishes ----
  const Finish black = S(0x0a0b0c, M_PLAIN, .9f), clad = S(0x2b2e32, M_PLAIN, .68f), gloss = S(0x07080a, M_PLAIN, .08f), dull = S(0x17191b, M_PLAIN, .75f), blue = S(0x1f6fb4, M_PLAIN, .42f), clear = S(0xc8d2d6, M_PANE, .05f, 0, .02f),
               ruby = S(0xa81219, M_PLAIN, .10f), amber = S(0xc8640f, M_PLAIN, .12f);
  // ---- moving parts ----
  // the driver's door takes its piece of the black skirt along
  c.cut.push_back({C::DOOR_F, C::SIDE, q.side({{1213, 640, 0}, {1213, 1462, 0}, {1551, 2396, 0}, {1566, 2448, -1}, {1596, 2492, -1}, {1654, 2526, -1}, {1745, 2539, 0}, {2362, 2539, 0}, {2362, 776, 0}, {2384, 560, 0}, {2402, 200, 0}, {1500, 200, 0}, {1420, 560, 0}, {1330, 640, 0}})});
  c.cut.push_back({C::BONNET, C::TOP, {}});
  c.cut.push_back({C::BUMP_F, C::CORNER_F, q.corner({{60, 725, -100, 0}, {60, 725, 0, 0}, {66, 725, 624, 0}, {90, 725, 809, 0}, {150, 726, 921, 0}, {280, 734, 963, 0}, {500, 750, 1008, 0}, {600, 755, 1024, 0}, {600, 60, 1024, 0}, {60, 60, -100, 0}}), 0, {}, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::BUMP_R, C::CORNER_B, q.corner({{5495, 60, 1075, 0}, {5495, 775, 1072, 0}, {5760, 775, 1072, 0}, {5850, 782, 1070, -1}, {5907, 802, 1065, -1}, {5975, 864, 1056, -1}, {6018, 948, 1046, -1}, {6036, 1080, 1035, -1}, {6037, 1125, 1035, 0}, {6272, 1125, 905, 0}, {6276, 1125, 803, 0}, {6300, 480, 780, 0}, {6305, 472, 741, 0}, {6305, 472, -100, 0}, {6305, 60, -100, 0}}), 0, {}, {}, {}, 1, 0, TUB});
  // the wheel openings: round in front, flat on top behind
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{528, 50, 0}, {530, 406, -1}, {540, 548, -1}, {578, 668, -1}, {666, 780, -1}, {780, 848, -1}, {936, 875, -1}, {1095, 864, -1}, {1231, 820, -1}, {1344, 714, -1}, {1411, 607, -1}, {1456, 466, -1}, {1480, 300, -1}, {1486, 50, 0}}), .60f, {}, {}, {}, 2});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{4570, 50, 0}, {4576, 440, 0}, {4606, 516, -1}, {4690, 543, 0}, {5340, 543, 0}, {5410, 516, -1}, {5470, 420, -1}, {5520, 300, -1}, {5530, 50, 0}}), .60f, {}, {}, {}, 2});
  // ---- the black skirt ----
  c.cut.push_back({C::LAYER, C::CORNER_F, q.corner({{60, 725, -100, 0}, {60, 725, 0, 0}, {66, 725, 624, 0}, {90, 725, 809, 0}, {150, 726, 921, 0}, {280, 734, 963, 0}, {500, 750, 1008, 0}, {600, 755, 1024, 0}, {600, 60, 1024, 0}, {60, 60, -100, 0}}), 0, clad, {}, {}, 2, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{470, 100, 0}, {470, 752, 0}, {539, 768, -1}, {600, 812, -1}, {710, 900, -1}, {824, 950, -1}, {983, 970, -1}, {1141, 953, -1}, {1277, 905, -1}, {1390, 812, -1}, {1450, 780, -1}, {1500, 775, 0}, {5760, 775, 0}, {5850, 782, -1}, {5907, 802, -1}, {5975, 864, -1}, {6018, 948, -1}, {6036, 1080, -1}, {6037, 1200, 0}, {6150, 1200, 0}, {6150, 100, 0}}), 0, clad, {}, {}, 2, 0, TUB});
  // ---- the glass round the cab ----
  c.cut.push_back({C::LAYER, C::FRONT, C::front({{-.05f, 1.300f, 0}, {.926f, 1.300f, 0}, {.975f, 2.30f, 0}, {.963f, 2.440f, .02f}, {.780f, 2.459f, -1}, {.45f, 2.478f, -1}, {-.05f, 2.486f, 0}}), 0, gloss, {}, {}, 2, 0, UPPER});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{540, 1300, 0}, {560, 1344, 0}, {779, 1384, -1}, {1213, 1460, 0}, {1509, 1528, -1}, {1783, 1586, -1}, {1967, 1634, -1}, {2105, 1681, -1}, {2186, 1750, -1}, {2208, 1880, -1}, {2211, 2324, -1}, {2191, 2407, -1}, {2134, 2453, -1}, {2042, 2473, -1}, {1563, 2474, 0}, {1300, 2468, 0}, {1000, 2200, 0}}), 0, gloss, {}, {}, 2, 0, UPPER});
  c.cut.push_back({C::SCREEN, C::FRONT, C::front({{-.05f, 1.385f, 0}, {.52f, 1.385f, -1}, {.780f, 1.392f, .06f}, {.840f, 2.312f, .07f}, {.45f, 2.374f, -1}, {-.05f, 2.382f, 0}}), 0, {}, {}, {}, 1, 0, UPPER});
  c.cut.push_back({C::PANE, C::SIDE, q.side({{868, 1436, .02f}, {1186, 1492, .01f}, {1196, 1600, 0}, {1384, 2112, .03f}, {1040, 1700, 0}}), -.003f, {}, {}, {}, 1});
  c.cut.push_back({C::PANE, C::SIDE, q.side({{1444, 1560, .03f}, {1783, 1624, -1}, {1967, 1674, -1}, {2090, 1722, -1}, {2156, 1788, -1}, {2178, 1890, -1}, {2180, 2208, .03f}, {1566, 2208, .02f}, {1450, 1860, -1}}), -.004f, {}, {}, {}, 1});
  // ---- the face: one gloss black panel with two rings of light ----
  c.cut.push_back({C::LAYER, C::FRONT, C::front({{-.05f, .784f, 0}, {.70f, .784f, 0}, {.775f, .800f, -1}, {.826f, .856f, -1}, {.844f, .938f, -1}, {.826f, 1.020f, -1}, {.775f, 1.072f, -1}, {.70f, 1.088f, 0}, {-.05f, 1.092f, 0}}), -.004f, gloss, {}, {}, 2, 0, TUB});
  const vec3 lamp{X(48), .938f, .682f};
  auto ring = [&](float r) { return C::oval(lamp, r, r, 0, {0, 0, 1}, 20); };
  const Finish led = S(0xeef2f5, M_PLAIN, .12f, .10f);
  c.cut.push_back({C::LAMP, C::FRONT, ring(.126f), .034f, clear, S(0x15171a, M_PLAIN, .25f), led, 2, 0, TUB});
  c.cut.push_back({C::LAYER, C::FRONT, ring(.072f), 0, S(0x4a5055, M_METAL, .2f, 0, .5f), {}, {}, 1, 0, TUB, 1});
  // the slot with its honeycomb, and the blank panel under it
  c.cut.push_back({C::LAYER, C::FRONT, C::front({{-.05f, .729f, 0}, {.612f, .729f, 0}, {.585f, .636f, .01f}, {-.05f, .636f, 0}}), -.030f, black, {}, {}, 1, 0, TUB});
  c.grille.push_back({C::FRONT, C::front({{-.05f, .722f, 0}, {.606f, .722f, 0}, {.582f, .640f, 0}, {-.05f, .640f, 0}}), C::Grille::BRICKS, .034f, .0042f, -.010f, S(0x222528, M_PLAIN, .5f), 1.25f});
  c.cut.push_back({C::LAYER, C::FRONT, C::front({{-.05f, .612f, 0}, {.66f, .614f, 0}, {.690f, .652f, .01f}, {.795f, .652f, .035f}, {.812f, .560f, -1}, {.790f, .455f, -1}, {.700f, .405f, -1}, {.455f, .402f, .008f}, {.435f, .418f, .008f}, {-.05f, .418f, 0}}), -.010f, S(0x33363a, M_PLAIN, .7f), {}, {}, 0, 0, TUB});
  for (vec2 p : {vec2{.752f, .592f}, vec2{.290f, .510f}}) c.cut.push_back({C::LAYER, C::FRONT, C::oval({0, p.y, p.x}, .017f, .017f, 0, {0, 0, 1}, 8), .004f, dull, {}, {}, 0, 0, TUB});
  // ---- the sides ----
  c.cut.push_back({C::LAYER, C::SIDE, C::oval({X(345), .572f, 0}, .058f, .021f, .5f), .006f, amber, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, C::oval({X(2497), .612f, 0}, .066f, .019f, .5f), .005f, amber, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, C::oval({X(5640), .606f, 0}, .062f, .020f, .5f), .005f, S(0x8a1015, M_PLAIN, .12f), {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, C::oval({X(2396), 1.245f, 0}, .034f, .104f, .5f), -.018f, black, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::SEAM, C::SIDE, C::oval({X(440), .902f, 0}, .104f, .100f, .7f), 0, {}, {}, {}, 0, -1, TUB});
  c.cut.push_back({C::SEAM, C::SIDE, q.side({{2362, 776, 0}, {3476, 776, 0}, {3476, 2539, 0}, {2362, 2539, 0}}), 0, {}, {}, {}, 0});
  c.cut.push_back({C::SEAM, C::SIDE, q.side({{3476, 776, 0}, {4950, 776, 0}, {4950, 2539, 0}, {3476, 2539, 0}}), 0, {}, {}, {}, 0});
  c.cut.push_back({C::SEAM, C::SIDE, q.side({{4950, 776, 0}, {5760, 776, 0}, {5850, 783, -1}, {5907, 803, -1}, {5975, 865, -1}, {6018, 949, -1}, {6036, 1081, -1}, {6037, 1200, 0}, {6037, 2539, 0}, {4950, 2539, 0}}), 0, {}, {}, {}, 0});
  for (vec2 p : {vec2{2362, 3476}, vec2{4950, 6037}}) c.cut.push_back({C::SEAM, C::TOP, {{X(p.x), 0, -.1f, 0}, {X(p.x), 0, 1.2f, 0}, {X(p.y), 0, 1.2f, 0}, {X(p.y), 0, -.1f, 0}}, 0, {}, {}, {}, 0, 0, ROOF});
  // ---- the back: a dark frame that stands far out, a band of light over its edge and down its corners, and deep in it the blue shutter ----
  c.cut.push_back({C::LAYER, C::CORNER_B, q.corner({{6037, 60, 1053, 0}, {6037, 1335, 1024, 0}, {6037, 2000, 1004, 0}, {6037, 3000, 965, 0}, {6400, 3000, -100, 0}, {6400, 60, -100, 0}}), 0, clad, {}, {}, 2, 0, TUB | UPPER});
  c.cut.push_back({C::LAYER, C::TOP, {{X(6060), 0, -.1f, 0}, {X(6060), 0, 1.2f, 0}, {X(6400), 0, 1.2f, 0}, {X(6400), 0, -.1f, 0}}, 0, clad, {}, {}, 2, 0, ROOF});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{6037, 1110, 0}, {6037, 2700, 0}, {6170, 2700, 0}, {6170, 1110, 0}}), 0, S(0x2a0a0d, M_PLAIN, .08f), {}, {}, 1, 0, UPPER | TUB});  // smoked glass round the lamp
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{6091, 1490, 0}, {6097, 2100, 0}, {6115, 2540, 0}, {6123, 2800, 0}, {6190, 2800, 0}, {6175, 2540, 0}, {6145, 1490, 0}}), .003f, ruby, {}, {}, 2, 0, UPPER | TUB});
  c.cut.push_back({C::LAYER, C::TOP, {{X(6123), 0, 1.2f, 0}, {X(6190), 0, 1.2f, 0}, {X(6205), 0, .84f, -1}, {X(6206), 0, .70f, 0}, {X(6206), 0, -.1f, 0}, {X(6120), 0, -.1f, 0}, {X(6120), 0, .72f, 0}, {X(6124), 0, .84f, -1}}, .003f, ruby, {}, {}, 2, 0, ROOF});
  c.cut.push_back({C::LAYER, C::CORNER_B, q.corner({{6066, 1462, 1019, 0}, {6200, 1462, 985, 0}, {6205, 1165, 990, .01f}, {6062, 1150, 1024, .02f}}), .003f, ruby, {}, {}, 1, 0, UPPER | TUB});
  auto box = [&](float z, float y0, float y1, float r) { return C::front({{-.05f, y0, 0}, {z, y0, r}, {z, y1, r}, {-.05f, y1, 0}}); };
  c.cut.push_back({C::LAYER, C::BACK, C::front({{-.05f, .478f, 0}, {.751f, .478f, .03f}, {.780f, .700f, -1}, {.792f, 1.6f, -1}, {.780f, 2.55f, 0}, {.760f, 2.630f, -1}, {.682f, 2.695f, -1}, {.45f, 2.708f, 0}, {-.05f, 2.708f, 0}}), -.20f, dull, {}, {}, 1, 0, TUB | UPPER});
  c.cut.push_back({C::LAYER, C::BACK, C::front({{-.05f, .690f, 0}, {.746f, .690f, 0}, {.746f, 2.625f, .11f}, {-.05f, 2.625f, 0}}), .05f, blue, {}, {}, 1, 0, TUB | UPPER});
  c.cut.push_back({C::LAYER, C::BACK, box(.644f, .690f, 2.535f, .05f), -.055f, blue, {}, {}, 1, 0, TUB | UPPER});
  c.cut.push_back({C::LAYER, C::BACK, C::front({{-.05f, .690f, 0}, {.746f, .690f, 0}, {.760f, 2.63f, 0}, {-.05f, 2.66f, 0}}), 0, blue, {}, {}, 2, 0, TUB | UPPER, 2});
  for (float y : {.882f, 1.176f, 1.528f, 1.886f, 2.247f}) c.cut.push_back({C::LAYER, C::BACK, C::front({{-.05f, y - .004f, 0}, {.660f, y - .004f, 0}, {.660f, y + .004f, 0}, {-.05f, y + .004f, 0}}), 0, S(0x0c2c4a, M_PLAIN, .7f), {}, {}, 0, 0, TUB | UPPER});
  c.cut.push_back({C::LAYER, C::BACK, box(.058f, .985f, 1.035f, .015f), -.012f, S(0x0c2c4a, M_PLAIN, .6f), {}, {}, 0, 0, TUB | UPPER});
  c.cut.push_back({C::LAYER, C::BACK, C::front({{.815f, 1.150f, .02f}, {.935f, 1.150f, .02f}, {.935f, 1.760f, .02f}, {.815f, 1.760f, .02f}}), -.090f, black, {}, {}, 1, 0, TUB | UPPER});  // the pocket of the grab bar
  c.cut.push_back({C::LAYER, C::BACK, C::front({{-.05f, .446f, 0}, {.722f, .446f, .006f}, {.722f, .468f, .006f}, {-.05f, .468f, 0}}), .003f, S(0x62b8d6, M_PLAIN, .4f, .04f), {}, {}, 1, 0, TUB});  // the lit lip of the step
  // ---- lights ----
  c.glow.push_back({LT_HEAD_R, C::FRONT, ring(.070f), 0xf6f9ff, .55f});
  c.glow.push_back({LT_TAIL, C::SIDE, q.side({{6095, 1492, 0}, {6101, 2100, 0}, {6119, 2540, 0}, {6127, 2700, 0}, {6187, 2700, 0}, {6171, 2540, 0}, {6141, 1492, 0}}), 0xb01216, .02f});
  c.glow.push_back({LT_TAIL, C::TOP, {{X(6204), 0, .70f, 0}, {X(6204), 0, -.1f, 0}, {X(6124), 0, -.1f, 0}, {X(6124), 0, .72f, 0}}, 0xb01216, .02f});
  c.glow.push_back({LT_BRAKE, C::CORNER_B, q.corner({{6070, 1452, 1019, 0}, {6120, 1452, 1006, 0}, {6120, 1206, 1010, 0}, {6200, 1206, 989, 0}, {6200, 1170, 990, 0}, {6068, 1158, 1024, 0}}), 0xff2214, .30f});
  c.glow.push_back({LT_IND_R, C::CORNER_B, q.corner({{6128, 1450, 1004, 0}, {6196, 1450, 985, 0}, {6196, 1330, 987, 0}, {6128, 1330, 1006, 0}}), 0xff9a1e, .30f});
  c.glow.push_back({LT_REV, C::CORNER_B, q.corner({{6128, 1318, 1006, 0}, {6196, 1318, 987, 0}, {6196, 1220, 988, 0}, {6128, 1220, 1008, 0}}), 0xf4f8ff, .25f});
  c.glow.push_back({LT_IND_R, C::SIDE, C::oval({X(2497), .612f, 0}, .060f, .015f, .5f), 0xff9a1e, .25f});
  c.headAt = lamp, c.tailAt = {X(6150), 1.40f, 1.0f};
  // ---- fitted to it ----
  c.mirror = {X(1330), 1.600f, 1.165f}, c.mirrorHalf = {.075f, .170f, .088f}, c.mirrorF = S(0x0c0d0f, M_PLAIN, .18f);
  c.plateF = {.515f, -.002f}, c.plateR = {.590f, .012f}, c.plateOnR = VP_BUMP_R;
  c.aerial = {0, 0, 2};
  c.wiper = {{C::FRONT, {-.12f, 1.325f}, {-.66f, 1.372f}, {.10f, 1.352f}}, {C::FRONT, {.62f, 1.330f}, {-.04f, 1.368f}, {.60f, 1.362f}}};
  for (vec2 p : {vec2{1410, .001f}, vec2{1412, .165f}, vec2{1416, .255f}, vec2{1475, .800f}}) c.stud.push_back({{X(p.x), .006f, p.y}, {.022f, .009f, .013f}, S(0xb8641a, M_PLAIN, .15f), C::ARCH});
  C::Rim steel;  // a stamped steel wheel, black, with a deep dish and its nuts in the open
  steel.rim = .575f, steel.f = S(0x191b1d, M_PLAIN, .45f), steel.cap = S(0x101113, M_PLAIN, .5f), steel.kind = C::Rim::SPOKES, steel.n = 0, steel.dome = -.5f;
  steel.face = [](Mesh &o, float rr, float h) {
    Pen k(&o);
    k.hy = 0;
    const vec3 z{0, 0, 1};
    k.m.st = S(0x191b1d, M_PLAIN, .45f);
    k.turn({0, 0, 0}, z, {{rr - .006f, h * .88f}, {rr * .92f, h * .80f}, {rr * .88f, h * .55f}, {rr * .80f, h * .46f}, {rr * .74f, h * .10f}, {rr * .52f, h * .02f}, {rr * .47f, h * .30f}, {rr * .43f, h * .40f}, {rr * .20f, h * .42f}, {rr * .19f, h * .30f}}, 30);
    k.m.st = S(0x0d0e10, M_PLAIN, .5f);
    k.turn({0, 0, 0}, z, {{rr * .20f, h * .30f}, {rr * .19f, h * .47f}, {rr * .15f, h * .52f}, {.001f, h * .53f}}, 14);
    k.m.st = S(0xb9bdc0, M_METAL, .28f, 0, .85f);
    for (int i = 0; i < 6; i++) {
      const float a = TAU * (i + .25f) / 6;
      const vec3 p{cosf(a) * rr * .325f, sinf(a) * rr * .325f, h * .40f};
      k.m.cyl(p, p + vec3{0, 0, .022f}, .013f, .010f, 6);
    }
  };
  c.rims = {steel};
  c.more = [lamp](CarKit &kit, CarModel &o, int lod, Mesh *all) {
    MB g(all ? all : &o.body);  // the sign of the firm it drives for, as on the older one
    g.st = S(0xffffff, M_SIGN, .4f);
    const vec4 uv = CarSigns::parcel;
    const int rows = lod ? 1 : 4;
    for (float w : {1.f, -1.f})
      for (int i = 0; i < rows; i++) {
        auto P = [&](float a, float b) {
          vec3 q{0, 0, 0}, n;
          const float x = lerp(-2.32f, .02f, w > 0 ? a : 1 - a), y = lerp(1.44f, 2.36f, b);
          kit.find(CarShape::SIDE, x, y, q, n);
          return vec3{x, y, (q.z + (lod == 2 ? .045f : lod ? .012f : .005f)) * w};
        };
        const float b0 = (float)i / rows, b1 = (i + 1.f) / rows;
        g.quadUV(P(0, b0), P(1, b0), P(1, b1), P(0, b1), {uv.x, lerp(uv.y, uv.w, b0), uv.z, lerp(uv.y, uv.w, b1)});
      }
    if (!lod)  // its mirrors are upright boxes with round corners, the kit makes eggs: squares the housing and its glass
      for (int w : {1, -1})
        for (auto &v : o.part[w > 0 ? VP_DOOR_FR : VP_DOOR_FL].v) {
          const vec3 c = kit.c.mirror, h = kit.c.mirrorHalf, d{(v.p.x - c.x) / h.x, (v.p.y - c.y) / h.y, (v.p.z * w - c.z) / h.z};
          auto size = [&](float e) { return powf(powf(fabsf(d.y), e) + powf(fabsf(d.z), e), 1 / e); };
          const float g = size(2.8f);
          if (fabsf(d.x) > 1.03f || g > 1.02f || g < .01f) continue;
          const float e = (1 - powf(1 - std::min(1.f, g), 1.7f)) / size(7);
          v.p.y = c.y + d.y * e * h.y, v.p.z = (c.z + d.z * e * h.z) * w;
          if (v.n.x > -.5f && d.x > -.98f) v.n = norm(vec3{v.n.x * .8f, sgn(d.y) * powf(fabsf(d.y) / g, 4) * .9f, sgn(d.z) * powf(fabsf(d.z) / g, 4) * .9f * w});
        }
    if (all)
      for (auto &v : all->v)
        if (v.m[0] == M_METAL && v.c[0] > 60) v.m[0] = M_PLAIN, v.c[0] = v.c[1] = v.c[2] = 26;  // black wheels from far off too
    if (lod) return;
    if (!all) {  // the lining of the sides leaves a gap before the wall behind the seats, daylight came through: a sheet behind it, out to the skin
      MB m(&o.body);
      m.st = S(0x34383c, M_PLAIN, .85f);
      const float x = kit.c.cabin.wall - .045f;
      for (float s : {-1.f, 1.f})
        for (int i = 0; i < 8; i++) {
          auto P = [&](float z, float y, float ahead = 0) { vec3 p, n; if (z > .9f) kit.find(CarShape::SIDE, x + ahead, y, p, n), z = p.z - .007f; return vec3{x + ahead, y, z * s}; };
          const float y0 = lerp(.95f, 2.50f, i / 8.f), y1 = lerp(.95f, 2.50f, (i + 1) / 8.f);
          s > 0 ? m.quad(P(1, y0), P(.70f, y0), P(.70f, y1), P(1, y1)) : m.quad(P(.70f, y0), P(1, y0), P(1, y1), P(.70f, y1));
          s > 0 ? m.quad(P(1, y0, .13f), P(1, y0), P(1, y1), P(1, y1, .13f)) : m.quad(P(1, y0), P(1, y0, .13f), P(1, y1, .13f), P(1, y1));
        }
    }
    if (!all) {  // and the corners of the foot well, where the back of the orange side lamps shone in
      MB m(&o.body);
      m.st = S(0x0d0e10, M_PLAIN, .9f);
      const float x = kit.c.cabin.firewall + .01f;
      for (float s : {-1.f, 1.f})
        for (int i = 0; i < 3; i++) {
          const float y0 = .50f + i * .24f, y1 = y0 + .24f;
          auto P = [&](float y) { vec3 p, n; kit.find(CarShape::SIDE, x, y, p, n); return vec3{x, y, (p.z - .012f) * s}; };
          const vec3 a{x, y0, .60f * s}, b{x, y1, .60f * s};
          s < 0 ? m.quad(a, P(y0), P(y1), b) : m.quad(P(y0), a, b, P(y1));
        }
    }
    for (int side = -1; side < 2; side += 2) {  // the ring of light behind the cover, parted right and left by a thin bar, and the projector in its middle
      Pen k(&o.part[side > 0 ? VP_LAMP_R : VP_LAMP_L]);
      k.hy = 0;
      const vec3 at{lamp.x - .012f, lamp.y, lamp.z * side}, ax{1, 0, 0};
      auto rings = [&](Pen &p, float r0, float r1, float up, float gap) {
        for (float h : {0.f, PI}) p.grid(lin(h + gap, h + PI - gap, 16), {0, 1}, [&](float a, float v) { const float r = lerp(r1, r0, v); return at + vec3{up, sinf(a) * r, cosf(a) * r}; });
      };
      k.m.st = S(0xeef2f5, M_PLAIN, .12f, .10f);
      rings(k, .080f, .114f, 0, .07f);
      k.m.st = S(0x9aa0a5, M_METAL, .18f, 0, .8f);
      k.turn(at, ax, {{.078f, .002f}, {.070f, -.004f}, {.062f, -.022f}, {.030f, -.026f}}, 20);
      k.m.st = S(0xdfe6ea, M_PLAIN, .05f);
      k.m.ball(at + vec3{-.020f, 0, 0}, {.012f, .030f, .030f}, 12, 6);
      k.m.st = S(0x202326, M_PLAIN, .3f);
      k.m.box(at + vec3{-.004f, 0, 0}, {.004f, .0035f, .078f});
      for (int l : {side > 0 ? LT_HEAD_R : LT_HEAD_L, side > 0 ? LT_IND_R : LT_IND_L}) {
        Pen g(&o.lit[l]);
        g.hy = 0;
        g.m.st = l == LT_IND_R || l == LT_IND_L ? S(0xff9a1e, M_GLOW, .5f, .35f) : S(0xf4f8ff, M_GLOW, .5f, .36f);
        rings(g, .082f, .112f, l == LT_IND_R || l == LT_IND_L ? .017f : .015f, .08f);
      }
    }
    // the driver's small display behind the wheel, the open bin and the switch under the big one, the grab handles and the light of the shutter's blue bars
    MB m(&o.body);
    m.X = mTrans({2.29f, 1.445f, -.53f}) * mQuat(qaxis({0, 0, 1}, -.18f));
    m.st = S(0x08090b, M_PLAIN, .1f), m.roundBox({0, 0, 0}, {.010f, .055f, .135f}, .008f);
    m.st = S(0x24343c, M_PLAIN, .1f, .10f), m.box({-.0104f, 0, 0}, {.0004f, .046f, .124f});
    m.st = S(0xc8d2d6, M_PLAIN, .1f, .14f), m.box({-.0110f, .006f, 0}, {.0004f, .018f, .022f}), m.box({-.0110f, -.026f, .075f}, {.0004f, .006f, .030f});
    m.X = mat4();
    m.st = S(0x0b0c0d, M_PLAIN, .8f), m.bbox({2.262f, 1.165f, -.15f}, {2.30f, 1.285f, .15f});
    m.st = S(0x34373a, M_PLAIN, .7f), m.bbox({2.235f, 1.150f, -.165f}, {2.30f, 1.166f, .165f}), m.bbox({2.245f, 1.285f, -.165f}, {2.30f, 1.297f, .165f});
    m.st = S(0xb8261c, M_PLAIN, .4f), m.box({2.243f, 1.291f, 0}, {.003f, .004f, .012f});
    m.st = S(0x0d0e0f, M_PLAIN, .9f);
    for (float z : {-1.f, 1.f}) m.box({2.60f, 1.06f, z * .74f}, {.012f, .20f, .19f}), m.box({2.66f, .72f, z * .66f}, {.012f, .28f, .20f});  // beside the wall behind the pedals
    m.st = S(0x2a7fc0, M_PLAIN, .4f);
    for (float z : {-.845f, .845f}) m.tube({{-2.985f, 1.19f, z}, {-3.012f, 1.23f, z}, {-3.012f, 1.69f, z}, {-2.985f, 1.73f, z}}, .013f, 8);
  };
  c.tuck = .035f;
  c.paints = {0x34495a};
  c.swing[1] = C::SLIDE;
  c.engine = C::NO_ENGINE;
  // ---- inside ----
  auto &i = c.cabin;
  i.helm = {2.02f, 1.62f, -.53f}, i.helmR = .20f, i.helmTilt = .62f;
  i.floor = .56f, i.firewall = 2.62f;
  i.dash = {{2.62f, 1.335f}, {2.46f, 1.352f}, {2.33f, 1.345f}, {2.28f, 1.310f}, {2.28f, 1.24f}, {2.30f, 1.14f}, {2.34f, 1.04f}, {2.44f, .94f}, {2.58f, .84f}};
  i.brow = 2;
  i.belt = 1.35f;
  i.rear = {.86f, 0, 0};
  i.shelf = 0;
  i.wall = .66f;
  i.dials = i.radio = i.vents = false, i.lever = C::Cabin::NO_LEVER;
  i.strip = S(0x000000), i.screen = {2.262f, 1.445f, .165f, .105f};
  i.dashF = S(0x24272a, M_PLAIN, .8f), i.dashLow = S(0x34373a, M_PLAIN, .8f), i.seat = S(0x1d2023, M_CLOTH, .9f), i.seatMid = S(0x2b2f33, M_CLOTH, .9f), i.door = S(0x2f3337, M_PLAIN, .8f), i.pillar = S(0x4b5055, M_PLAIN, .85f), i.roof = S(0x55595c, M_PLAIN, .9f),
  i.carpet = S(0x15171a, M_PLAIN, .85f);
  return c;
}
#endif
