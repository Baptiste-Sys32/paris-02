// The first Lamborghini Countach, LP400 of 1974 to 1978 with the trough in its roof: narrow, no wing and no flares. How such a file is made up: see cars_table.inc.
#ifdef KIT_CAR
KIT_CAR(VK_COUNTACH2, "Lamborghini Countach (new)", VK_COUNTACH, "A COUNTACH", 2, false, 0, .5f, countachShape,
        {2.07f, .465f, 1.0f}, .60f, .325f, .255f, 1.12f, -1.33f, .77f, 1490, 280, 83, 1.29f, 1.18f, .62f, .39f, 0, 2, {.0f, .40f, -.38f}, {.10f, 0, -1.6f}, 115000)
#else
// Every measure is from seven photos of one car, whose cameras were found together (they agree to about 8 mm); wheelbase and tyres from the lists. The row is that of the
// older one to the last number, so that it drives like it.
static void countachInside(CarKit &kit, CarModel &o);
static CarShape countachShape() {
  CarShape c;
  typedef CarShape C;
  const C::Mm q{4120};
  const int TUB = CarKit::TUB, UPPER = CarKit::UPPER, ROOF = CarKit::ROOF, HOOD = CarKit::HOOD, DECK = CarKit::DECK;
  auto X = [&](float a) { return q.x(a); };
  c.plan = {{X(0), 0}, {X(3), .2f}, {X(18), .42f}, {X(42), .62f}, {X(66), .735f}, {X(95), .775f}, {X(200), .815f}, {X(322), .835f}, {X(450), .857f}, {X(700), .885f}, {X(938), .912f}, {X(1100), .918f}, {X(1450), .918f}, {X(2100), .92f}, {X(2620), .925f}, {X(2960), .936f}, {X(3400), .945f}, {X(3650), .935f}, {X(3850), .902f}, {X(4000), .862f}, {X(4085), .828f}, {X(4112), .806f}, {X(4124), .76f}, {X(4128), .6f}, {X(4129), .3f}, {X(4129), 0}};
  c.even = .10f;
  // the lines along it: underside, foot of the paint, crease over the sill, widest line, shoulder, edge under the glass, foot of the glass or edge of the lids
  auto rib = [&](float a, float z, C::Line p) { c.rib.push_back({{X(a), z}, p}); };
  rib(0, 0, {{.205f, .19f}, {.222f, .04f}, {.245f, .014f}, {.29f, .003f}, {.322f, 0}, {.336f, .018f}, {.347f, .034f}});
  rib(42, .62f, {{.2f, .16f}, {.228f, .036f}, {.247f, .012f}, {.29f, .003f}, {.322f, 0}, {.336f, .01f}, {.349f, .018f}});
  rib(80, .757f, {{.198f, .11f}, {.234f, .03f}, {.252f, .01f}, {.29f, 0}, {.322f, 0}, {.338f, .002f}, {.354f, .008f}});
  rib(200, .815f, {{.197f, .1f}, {.232f, .042f}, {.285f, .022f}, {.335f, .006f}, {.372f, 0}, {.405f, .008f}, {.434f, .038f}});
  rib(322, .835f, {{.197f, .1f}, {.236f, .046f}, {.31f, .02f}, {.385f, .004f}, {.43f, 0}, {.468f, .01f}, {.497f, .04f}});
  rib(550, .87f, {{.2f, .1f}, {.24f, .05f}, {.345f, .024f}, {.44f, .004f}, {.51f, 0}, {.575f, .014f}, {.618f, .058f}});
  rib(750, .89f, {{.212f, .1f}, {.246f, .052f}, {.355f, .024f}, {.47f, .003f}, {.565f, 0}, {.648f, .018f}, {.697f, .076f}});
  rib(938, .912f, {{.225f, .095f}, {.25f, .052f}, {.365f, .024f}, {.49f, 0}, {.6f, .006f}, {.7f, .028f}, {.748f, .092f}});
  rib(1050, .917f, {{.228f, .095f}, {.25f, .052f}, {.365f, .03f}, {.5f, 0}, {.62f, .01f}, {.708f, .036f}, {.762f, .13f}});
  rib(1160, .918f, {{.17f, .11f}, {.238f, .054f}, {.364f, .034f}, {.51f, 0}, {.63f, .009f}, {.716f, .036f}, {.752f, .072f}});
  rib(1640, .918f, {{.151f, .11f}, {.237f, .052f}, {.364f, .036f}, {.52f, 0}, {.64f, .008f}, {.724f, .032f}, {.757f, .062f}});
  rib(2100, .92f, {{.152f, .11f}, {.239f, .05f}, {.367f, .036f}, {.53f, 0}, {.65f, .006f}, {.752f, .034f}, {.784f, .064f}});
  rib(2620, .925f, {{.155f, .11f}, {.241f, .048f}, {.369f, .036f}, {.54f, 0}, {.672f, .006f}, {.79f, .036f}, {.828f, .068f}});
  rib(2830, .932f, {{.157f, .11f}, {.243f, .048f}, {.37f, .036f}, {.55f, 0}, {.69f, .008f}, {.806f, .04f}, {.845f, .076f}});
  rib(3100, .94f, {{.19f, .11f}, {.26f, .05f}, {.385f, .034f}, {.56f, 0}, {.705f, .01f}, {.815f, .044f}, {.857f, .086f}});
  rib(3400, .945f, {{.23f, .11f}, {.29f, .06f}, {.405f, .034f}, {.57f, 0}, {.715f, .014f}, {.822f, .054f}, {.866f, .098f}});
  rib(3650, .935f, {{.265f, .115f}, {.32f, .066f}, {.43f, .034f}, {.585f, 0}, {.715f, .014f}, {.82f, .054f}, {.856f, .098f}});
  rib(3850, .902f, {{.33f, .115f}, {.385f, .07f}, {.49f, .034f}, {.615f, 0}, {.715f, .008f}, {.796f, .044f}, {.824f, .082f}});
  rib(4000, .862f, {{.395f, .115f}, {.455f, .07f}, {.55f, .024f}, {.645f, 0}, {.712f, .002f}, {.77f, .022f}, {.79f, .052f}});
  rib(4112, .806f, {{.43f, .13f}, {.5f, .074f}, {.59f, .012f}, {.66f, 0}, {.715f, 0}, {.75f, .004f}, {.762f, .014f}});
  rib(4129, .3f, {{.43f, .17f}, {.502f, .08f}, {.592f, .01f}, {.66f, 0}, {.715f, 0}, {.752f, .003f}, {.764f, .014f}});
  rib(4129, 0, {{.43f, .17f}, {.502f, .08f}, {.592f, .01f}, {.66f, 0}, {.715f, 0}, {.752f, .003f}, {.764f, .014f}});
  c.fold = {1, 2}, c.foldFar = {2};
  c.arch[0] = {.44f, .30f, 0, .05f}, c.arch[1] = {.38f, .30f, 0, .05f};
  c.post = {{{X(862), .733f, 0}, {X(1790), 1.032f, 0}, .12f, true},
            {{X(880), .736f, .39f}, {X(1791), 1.031f, .25f}, .12f, true},
            {{X(930), .752f, .6f}, {X(1794), 1.025f, .39f}, .1f, true},
            {{X(1040), .762f, .787f}, {X(1802), 1.015f, .466f}, 0, false},
            {{X(1380), .755f, .85f}, {X(1980), 1.025f, .474f}, .4f, false},
            {{X(1720), .76f, .855f}, {X(2158), 1.032f, .48f}, .4f, false},
            {{X(2060), .782f, .856f}, {X(2336), 1.037f, .485f}, .4f, false},
            {{X(2430), .812f, .857f}, {X(2514), 1.037f, .489f}, .4f, false},
            {{X(2780), .84f, .856f}, {X(2692), 1.03f, .494f}, .4f, false},
            {{X(2790), .842f, .7f}, {X(2708), 1.03f, .44f}, .1f, true},
            {{X(2772), .838f, .43f}, {X(2716), 1.027f, .33f}, .05f, true},
            {{X(2762), .836f, .2f}, {X(2721), 1.014f, .16f}, .05f, true},
            {{X(2760), .836f, 0}, {X(2721), 1.012f, 0}, .05f, true}};
  c.side0 = 3, c.side1 = 8;
  c.bend = {{0, 0}, {.3f, .010f}, {.6f, .014f}, {.85f, .008f}, {1, 0}};
  c.crest = {{X(1790), 1.032f}, {X(1893), 1.05f}, {X(2100), 1.061f}, {X(2300), 1.064f}, {X(2500), 1.058f}, {X(2620), 1.046f}, {X(2721), 1.03f}};
  c.round = 5;
  c.bonnet = {{X(34), .347f}, {X(150), .407f}, {X(332), .487f}, {X(560), .581f}, {X(796), .68f}, {X(850), .703f}};
  c.corner = X(72), c.bonnetRound = 5;
  c.cowl = {{0, X(850)}, {.39f, X(868)}, {.6f, X(918)}, {.787f, X(1028)}};
  c.deck = {{X(2766), .83f}, {X(3100), .824f}, {X(3590), .816f}, {X(3860), .792f}, {X(4117), .762f}};
  c.cornerR = X(4108), c.deckRound = 9;
  c.deckFront = {{0, X(2766)}, {.43f, X(2778)}, {.7f, X(2797)}, {.856f, X(2790)}};
  // ---- finishes ----
  const Finish black = S(0x0a0b0c, M_PLAIN, .9f), dull = S(0x141517, M_PLAIN, .7f), rubber = S(0x101113, M_PLAIN, .45f), gloss = S(0x0a0b0c, M_PLAIN, .2f), paint = S(0xffffff, M_CARPAINT, .32f), clear = S(0xd4dade, M_PANE, .05f, 0, .02f), bowl = S(0xb9bec2, M_METAL, .34f, 0, .55f),
               ruby = S(0x5e0a10, M_PLAIN, .08f), red = S(0x9c1118, M_PLAIN, .10f), amber = S(0xb84210, M_PLAIN, .12f), orange = S(0xc4560e, M_PLAIN, .15f);
  // ---- moving parts: the doors swing up round a hinge in front ----
  c.cut.push_back({C::DOOR_F, C::SIDE, q.side({{1097, 757, 0}, {1449, 364, 8}, {2151, 367, 8}, {2329, 589, 0}, {2391, 704, 0}, {2421, 781, 0}, {2434, 898, 0}, {2447, 1034, 0}, {2300, 1034, -1}, {1960, 1022, -1}, {1812, 1012, 0}, {1500, 900, 0}}), 0, {}, {}, {}, 1, 0});
  c.swing[0] = c.swing[1] = C::SCISSOR, c.hinge = {X(1330), .60f, .84f};
  c.cut.push_back({C::BONNET, C::TOP, q.corner({{20, 0, -50, 0}, {20, 0, 455, 0}, {46, 0, 455, 0}, {796, 0, 331, 10}, {796, 0, -50, 0}}), 0, {}, {}, {}, 1, 0, HOOD | TUB});
  c.cut.push_back({C::GATE, C::TOP, q.corner({{3596, 0, -50, 0}, {3596, 0, 425, 10}, {4160, 0, 452, 0}, {4160, 0, -50, 0}}), 0, {}, {}, {}, 1, 0, DECK});
  c.cut.push_back({C::BUMP_F, C::CORNER_F, q.corner({{20, 334, -100, 0}, {20, 334, 0, 0}, {56, 334, 620, 0}, {95, 340, 757, 0}, {170, 330, 800, 0}, {260, 240, 820, 0}, {330, 205, 820, 0}, {330, 60, 820, 0}, {0, 60, -100, 0}}), 0, {}, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::BUMP_R, C::BACK, q.front({{-50, 300, 0}, {810, 300, 0}, {810, 505, 0}, {465, 505, 0}, {395, 520, 0}, {-50, 520, 0}}), 0, {}, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{601, 120, 0}, {585, 245, 0}, {580, 305, 0}, {585, 395, -1}, {625, 489, -1}, {685, 559, -1}, {766, 610, -1}, {853, 634, -1}, {940, 641, -1}, {1036, 624, -1}, {1124, 578, -1}, {1207, 502, -1}, {1268, 415, -1}, {1291, 347, -1}, {1303, 236, 0}, {1310, 120, 0}}), .48f, {}, {}, {}, 1, 0});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{2970, 120, 0}, {2964, 247, 0}, {2920, 358, 0}, {2911, 401, -1}, {2933, 438, -1}, {3025, 493, 0}, {3200, 583, 0}, {3340, 636, -1}, {3446, 660, -1}, {3542, 657, -1}, {3635, 621, -1}, {3705, 554, -1}, {3758, 472, -1}, {3771, 420, -1}, {3760, 392, -1}, {3688, 298, 0}, {3690, 120, 0}}), .44f, {}, {}, {}, 1, 0});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{595, 120, 0}, {590, 400, 0}, {760, 605, 0}, {1090, 600, 0}, {1285, 370, 0}, {1310, 120, 0}}), .48f, {}, {}, {}, 2, 0, 255, 2});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{2970, 120, 0}, {2915, 410, 0}, {3380, 645, 0}, {3600, 632, 0}, {3765, 440, 0}, {3690, 120, 0}}), .44f, {}, {}, {}, 2, 0, 255, 2});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1295, 60, 0}, {1295, 238, 0}, {2970, 243, 0}, {2970, 60, 0}}), 0, dull, {}, {}, 2, 0, TUB});  // the sill is black
  // ---- the face: a black slot right across it with two lamps and upright vents ----
  c.cut.push_back({C::LAYER, C::CORNER_F, q.corner({{20, 330, -100, 0}, {20, 330, 0, 0}, {52, 328, 600, 0}, {76, 327, 745, 8}, {90, 247, 740, 8}, {75, 238, 690, 0}, {50, 226, 480, 0}, {16, 226, 0, 0}, {16, 226, -100, 0}}), .012f, rubber, {}, {}, 2, 0, TUB});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 300, 0}, {735, 300, 0}, {735, 320, 0}, {-50, 322, 0}}), .018f, gloss, {}, {}, 0, 0, TUB});
  c.cut.push_back({C::LAMP, C::FRONT, q.front({{252, 234, 4}, {396, 234, 4}, {396, 302, 4}, {252, 302, 4}}), .045f, clear, bowl, S(0xd8dcdf, M_PLAIN, .3f), 1, 0, TUB});
  for (int i = 0; i < 11; i++) c.cut.push_back({C::LAYER, C::FRONT, q.front({{446.f + i * 27, 250, 5}, {459.f + i * 27, 250, 5}, {459.f + i * 27, 292, 5}, {446.f + i * 27, 292, 5}}), .004f, black, {}, {}, 0, 0, TUB});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{476, 184, 0}, {668, 196, 0}, {700, 226, 0}, {490, 212, 0}}), 0, black, {}, {}, 0, 0, TUB});
  // the lamps for turning behind ribbed glass, and the lids over the big ones
  c.cut.push_back({C::LAYER, C::TOP, q.corner({{180, 0, 450, 0}, {174, 0, 784, 0}, {330, 0, 806, 0}, {340, 0, 452, 0}}), 0, gloss, {}, {}, 1, 0, HOOD | TUB});
  c.cut.push_back({C::LAMP, C::TOP, q.corner({{188, 0, 462, 0}, {184, 0, 771, 0}, {319, 0, 793, 0}, {330, 0, 463, 0}}), .028f, clear, bowl, S(0xc9ced1, M_PLAIN, .3f), 1, 0, HOOD | TUB});
  c.cut.push_back({C::SEAM, C::TOP, q.corner({{368, 0, 458, 0}, {362, 0, 802, 0}, {505, 0, 818, 0}, {512, 0, 452, 0}}), 0, {}, {}, {}, 0, 0, HOOD | TUB});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{431, 414, 0}, {464, 414, 0}, {464, 443, 0}, {431, 443, 0}}), .012f, orange, {}, {}, 1, 0, TUB});
  // ---- the glass ----
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1185, 757, 0}, {1352, 752, 0}, {1640, 757, 0}, {2245, 789, 0}, {2374, 801, 0}, {2388, 1010, 0}, {2239, 1008, -1}, {1960, 1000, -1}, {1826, 992, 0}, {1560, 892, 0}}), .001f, gloss, {}, {}, 2, 0, UPPER});
  c.cut.push_back({C::PANE, C::SIDE, q.side({{1262, 766, 0}, {1532, 768, 0}, {1772, 968, 0}, {1500, 868, 0}}), -.004f, {}, {}, {}, 1, 0});
  c.cut.push_back({C::PANE, C::SIDE, q.side({{1602, 770, 0}, {2008, 787, 0}, {2358, 811, 0}, {2366, 898, 0}, {2250, 892, 0}, {1758, 870, 0}, {1716, 866, 0}}), -.004f, {}, {}, {}, 1, 0});
  c.cut.push_back({C::PANE, C::SIDE, q.side({{1784, 886, 0}, {2250, 908, 0}, {2368, 914, 0}, {2376, 998, 0}, {2100, 990, -1}, {1838, 980, 0}, {1790, 936, 0}}), -.004f, {}, {}, {}, 1, 0});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{2466, 818, 0}, {2822, 846, 0}, {2822, 1010, 0}, {2640, 1022, 0}, {2478, 1016, 0}}), 0, black, {}, {}, 2, 0, UPPER});
  c.cut.push_back({C::PANE, C::SIDE, q.side({{2482, 828, 0}, {2624, 838, 0}, {2632, 950, 0}, {2488, 1002, 0}}), -.004f, {}, {}, {}, 1, 0});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 738, 0}, {300, 738, 0}, {640, 764, 0}, {778, 775, 0}, {462, 1012, 0}, {-50, 1028, 0}}), 0, gloss, {}, {}, 2, 0, UPPER});
  c.cut.push_back({C::SCREEN, C::FRONT, q.front({{-50, 752, 0}, {300, 753, 0}, {620, 776, 0}, {728, 786, 0}, {446, 1000, 0}, {-50, 1016, 0}}), 0, {}, {}, {}, 1, 0, UPPER});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{-50, 820, 0}, {900, 820, 0}, {900, 1040, 0}, {-50, 1040, 0}}), 0, dull, {}, {}, 2, 0, UPPER});
  c.cut.push_back({C::SCREEN, C::BACK, q.front({{-50, 862, 0}, {262, 862, 10}, {262, 985, 10}, {-50, 985, 0}}), 0, {}, {}, {}, 1, 0, UPPER});
  // the trough in the roof, for the mirror of the first ones
  c.cut.push_back({C::LAYER, C::TOP, q.corner({{1800, 0, -50, 0}, {1800, 0, 145, 0}, {2290, 0, 178, 0}, {2700, 0, 320, 0}, {2700, 0, -50, 0}}), -.017f, paint, {}, {}, 0, 0, ROOF});
  // ---- the sides: the air intake that begins as a point in the door ----
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{2092, 641, -1}, {2099, 650, -1}, {2311, 682, 0}, {2471, 731, -1}, {2595, 740, 12}, {2620, 720, 8}, {2620, 558, 12}, {2507, 550, -1}, {2347, 595, -1}, {2188, 623, 0}, {2099, 632, -1}}), -.034f, black, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{2092, 641, 0}, {2471, 731, 0}, {2620, 735, 0}, {2620, 555, 0}, {2347, 595, 0}}), 0, black, {}, {}, 2, 0, TUB, 2});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{2286, 683, 0}, {2322, 688, 0}, {2322, 674, 0}, {2286, 671, 0}}), .010f, S(0xb9bdc0, M_METAL, .25f, 0, .85f), {}, {}, 0, 0, TUB});
  c.cut.push_back({C::SEAM, C::SIDE, q.side({{1300, 366, 0}, {1449, 366, 0}, {1449, 240, 0}, {1300, 236, 0}}), 0, {}, {}, {}, 0, 0, TUB});
  c.cut.push_back({C::SEAM, C::SIDE, q.side({{2151, 368, 0}, {2900, 371, 0}, {2964, 247, 0}, {2151, 241, 0}}), 0, {}, {}, {}, 0, 0, TUB});
  // ---- the back: a dark red face each side of a plain panel, with three lamps in it ----
  c.cut.push_back({C::LAYER, C::BACK, q.front({{800, 733, 0}, {786, 604, 0}, {462, 541, 0}, {388, 592, 0}, {388, 760, 0}, {480, 790, 0}, {800, 770, 0}}), -.004f, ruby, {}, {}, 2, 0, TUB});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{662, 632, 4}, {770, 632, 4}, {770, 717, 4}, {662, 717, 4}}), .003f, amber, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{538, 634, 4}, {645, 634, 4}, {645, 717, 4}, {538, 717, 4}}), .003f, red, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{414, 629, 5}, {526, 629, 5}, {526, 718, 5}, {414, 718, 5}}), .003f, S(0xc4c8ca, M_METAL, .3f, 0, .7f), {}, {}, 0, 0, TUB});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{420, 682, 0}, {520, 682, 0}, {520, 712, 0}, {420, 712, 0}}), .005f, S(0xb0141a, M_PLAIN, .1f), {}, {}, 0, 0, TUB});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{420, 635, 0}, {520, 635, 0}, {520, 679, 0}, {420, 679, 0}}), .005f, S(0xd6dadc, M_PLAIN, .15f), {}, {}, 1, 0, TUB});
  c.cut.push_back({C::SEAM, C::BACK, q.front({{-50, 593, 0}, {384, 593, 0}, {388, 752, 0}, {-50, 752, 0}}), 0, {}, {}, {}, 0, 0, TUB});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{-50, 300, 0}, {640, 300, 0}, {610, 460, 0}, {430, 512, 0}, {260, 525, 0}, {-50, 532, 0}}), 0, black, {}, {}, 2, 0, TUB});
  // the vents over the engine and the seams of its lid
  c.cut.push_back({C::LAYER, C::TOP, q.corner({{2800, 0, -50, 0}, {2800, 0, 405, 0}, {3440, 0, 428, 0}, {3440, 0, -50, 0}}), -.030f, black, {}, {}, 1, 0, DECK});
  c.glow.push_back({LT_TAIL, C::BACK, q.front({{424, 686, 0}, {516, 686, 0}, {516, 709, 0}, {424, 709, 0}}), 0xb01216, .05f});
  c.glow.push_back({LT_TAIL, C::BACK, q.front({{544, 640, 0}, {640, 640, 0}, {640, 711, 0}, {544, 711, 0}}), 0xb01216, .05f});
  c.glow.push_back({LT_BRAKE, C::BACK, q.front({{542, 638, 0}, {642, 638, 0}, {642, 713, 0}, {542, 713, 0}}), 0xff2214, .30f});
  c.glow.push_back({LT_IND_R, C::BACK, q.front({{666, 636, 0}, {766, 636, 0}, {766, 713, 0}, {666, 713, 0}}), 0xff9a1e, .30f});
  c.glow.push_back({LT_REV, C::BACK, q.front({{424, 638, 0}, {516, 638, 0}, {516, 676, 0}, {424, 676, 0}}), 0xf4f8ff, .25f});
  c.glow.push_back({LT_IND_R, C::FRONT, q.front({{600, 432, 0}, {725, 432, 0}, {741, 484, 0}, {608, 484, 0}}), 0xff9a1e, .30f});
  c.glow.push_back({LT_HEAD_R, C::FRONT, q.front({{260, 240, 0}, {388, 240, 0}, {388, 296, 0}, {260, 296, 0}}), 0xf4f2e8, .35f});
  c.headAt = {X(60), .268f, .324f}, c.tailAt = {X(4125), .675f, .60f};
  // ---- fitted to it ----
  c.mirror = {X(1300), .782f, .872f}, c.mirrorHalf = {.058f, .043f, .048f}, c.mirrorF = S(0x0d0e10, M_PLAIN, .35f);
  c.plateF = {.264f, .034f}, c.plateR = {.470f, .020f}, c.plateOnR = VP_BUMP_R;
  c.badgeF = {.392f, .002f}, c.badge = {.026f, .024f};
  c.aerial = {0, 0, 2};
  c.wiper = {{C::FRONT, {-.262f, .742f}, {.060f, .756f}, {.545f, .782f}}, {C::FRONT, {-.262f, .742f}, {-.02f, .762f}, {.30f, .762f}}};
  c.sizeF = {.988f, .988f, .84f}, c.sizeR = {1.009f, 1.009f, .90f}, c.tuck = .045f;
  C::Rim dish;  // a shallow silver dish with five nuts, round it a ring of fifteen small windows
  dish.rim = .60f, dish.kind = C::Rim::SPOKES, dish.n = 15, dish.in = dish.out = .13f, dish.dome = -.25f, dish.nuts = 0, dish.f = S(0xaeb2b6, M_METAL, .32f, 0, .75f), dish.cap = S(0xaeb2b6, M_METAL, .3f, 0, .75f), dish.capR = .12f;
  dish.face = [](Mesh &o, float rr, float h) {
    Pen k(&o);
    k.hy = 0;
    const vec3 z{0, 0, 1};
    const Finish silver = S(0xaeb2b6, M_METAL, .32f, 0, .75f);
    k.m.st = silver;
    k.turn({0, 0, 0}, z, {{rr - .004f, h * .90f}, {rr * .95f, h * .86f}, {rr * .90f, h * .60f}, {rr * .80f, h * .42f}}, 32);
    k.turn({0, 0, 0}, z, {{rr * .61f, h * .42f}, {rr * .59f, h * .50f}, {rr * .54f, h * .50f}, {rr * .50f, h * .44f}, {rr * .20f, h * .46f}, {rr * .17f, h * .56f}, {rr * .10f, h * .64f}, {.001f, h * .66f}}, 30);
    k.m.st = S(0x0c0d0e, M_PLAIN, .8f);
    k.turn({0, 0, 0}, z, {{rr * .81f, h * .34f}, {rr * .60f, h * .34f}}, 24);
    k.m.st = silver;
    for (int i = 0; i < 15; i++) {  // the bars between the windows
      const float a = TAU * i / 15;
      const vec3 u{cosf(a), sinf(a), 0}, v{-sinf(a), cosf(a), 0}, up{0, 0, h * .43f};
      k.m.quad(u * (rr * .59f) - v * (rr * .022f) + up, u * (rr * .82f) - v * (rr * .026f) + up, u * (rr * .82f) + v * (rr * .026f) + up, u * (rr * .59f) + v * (rr * .022f) + up);
    }
    k.m.st = S(0x55595d, M_METAL, .4f, 0, .6f);
    for (int i = 0; i < 5; i++) {
      const float a = TAU * (i + .25f) / 5;
      const vec3 p{cosf(a) * rr * .33f, sinf(a) * rr * .33f, h * .45f};
      k.m.cyl(p, p + vec3{0, 0, .012f}, .011f, .009f, 6);
    }
  };
  c.rims = {dish};
  // The wings behind the cab stand up on both sides of the engine: from the side a slope over the wheels, inwards a wall down to its lid. And on them the big air scoops.
  c.more = [](CarKit &k0, CarModel &o, int lod, Mesh *all) {
    if (!lod && !all) countachInside(k0, o);
    if (!lod && !all) {  // the tail lamps' patch also met the step at the foot of the windscreen, a red spot by night
      auto &t = o.lit[LT_TAIL];
      std::vector<uint32_t> keep;
      for (size_t i = 0; i + 2 < t.i.size(); i += 3)
        if (t.v[t.i[i]].p.x < 0) keep.insert(keep.end(), t.i.begin() + i, t.i.begin() + i + 3);
      t.i.assign(keep.begin(), keep.end());
    }
    for (auto &v : o.guts.v)  // the boot in front is no higher than the wedge over it
      if (vec3 p, n; v.p.x > .9f && k0.find(C::TOP, v.p.x, std::min(fabsf(v.p.z), .34f), p, n)) v.p.y = std::min(v.p.y, p.y - .03f);
    auto X = [](float a) { return C::Mm{4120}.x(a); };
    const Finish paint = S(0xffffff, M_CARPAINT, .32f), black = S(0x0a0b0c, M_PLAIN, .9f), dull = S(0x141517, M_PLAIN, .7f);
    struct Slice {
      float x;
      vec2 o, s, i, b;  // {z, y}: outer edge, the crease on top, its inner edge, foot of the wall
    };
    static const Slice W[] = {{2690, {.853f, .834f}, {.496f, 1.031f}, {.400f, 1.029f}, {.394f, .815f}}, {2830, {.856f, .847f}, {.500f, 1.013f}, {.408f, 1.012f}, {.402f, .815f}}, {3050, {.854f, .856f}, {.499f, .989f}, {.418f, .987f}, {.412f, .815f}},
                              {3270, {.850f, .864f}, {.496f, .962f}, {.426f, .960f}, {.420f, .812f}}, {3590, {.838f, .861f}, {.487f, .915f}, {.448f, .912f}, {.438f, .805f}}, {3860, {.818f, .824f}, {.482f, .862f}, {.460f, .858f}, {.452f, .785f}},
                              {4000, {.808f, .792f}, {.481f, .832f}, {.466f, .828f}, {.458f, .770f}}, {4112, {.794f, .764f}, {.480f, .808f}, {.471f, .804f}, {.464f, .756f}}};
    const int N = 8;
    auto mix = [](vec2 a, vec2 b, float t) { return a + (b - a) * t; };
    auto slice = [&](float x) {  // between two of them
      int i = 0;
      while (i + 2 < N && W[i + 1].x < x) i++;
      const float t = (x - W[i].x) / (W[i + 1].x - W[i].x);
      const Slice &a = W[i], &b = W[i + 1];
      return Slice{x, mix(a.o, b.o, t), mix(a.s, b.s, t), mix(a.i, b.i, t), mix(a.b, b.b, t)};
    };
    for (int side = -1; side < 2; side += 2) {
      Mesh &to = all ? *all : o.body;
      MB m(&to);
      auto P = [&](float x, vec2 q, float up = 0) { return vec3{X(x), q.y + up, q.x * side}; };
      auto quad = [&](vec3 a, vec3 b, vec3 c_, vec3 d) { side > 0 ? m.quad(a, b, c_, d) : m.quad(d, c_, b, a); };
      auto on = [&](float x, float t, float up = 0) { const Slice s = slice(x); return P(x, mix(s.o, s.s, t), up); };  // a place on the slope: t 0 outside, 1 at the crease
      const std::vector<float> xs = lod == 2 ? std::vector<float>{2690, 3270, 3590, 4112} : lod ? std::vector<float>{2690, 3270, 3590, 3860, 4112} : std::vector<float>{2690, 2760, 2830, 2940, 3050, 3160, 3270, 3380, 3480, 3590, 3680, 3770, 3860, 3930, 4000, 4060, 4112};
      const int across = lod ? 1 : 3;
      m.st = paint;
      for (size_t i = 0; i + 1 < xs.size(); i++) {
        const Slice a = slice(xs[i]), b = slice(xs[i + 1]);
        for (int k = 0; k < across; k++) quad(on(xs[i], (float)k / across), on(xs[i], (k + 1.f) / across), on(xs[i + 1], (k + 1.f) / across), on(xs[i + 1], (float)k / across));
        quad(P(xs[i], a.s), P(xs[i], a.i), P(xs[i + 1], b.i), P(xs[i + 1], b.s));
        quad(P(xs[i], a.i), P(xs[i], a.b), P(xs[i + 1], b.b), P(xs[i + 1], b.i));
      }
      const Slice e = slice(4112);
      quad(P(4112, e.o), P(4112, e.s), P(4112, e.i), P(4112, e.b));  // its end over the lamps
      // the vent over the wheel: a dark opening with thin blades across
      const vec2 v0{3548, 3912};
      auto V = [&](float t, float u, float up) { return on(lerp(v0.x, v0.y, t), lerp(.08f, .80f, u), up); };
      const float over = lod == 2 ? .030f : lod ? .014f : .003f;  // coarser slopes bulge through a patch that lies close
      m.st = black;
      for (int i = 0, n = lod ? 1 : 9; i < n; i++) quad(V((float)i / n, 0, over), V((float)i / n, 1, over), V((i + 1.f) / n, 1, over), V((i + 1.f) / n, 0, over));
      if (!lod) {
        m.st = dull;
        for (int i = 1; i < 9; i++) quad(V(i / 9.f - .030f, 0, .004f), V(i / 9.f - .030f, 1, .004f), V(i / 9.f, 1, .012f), V(i / 9.f, 0, .012f)), quad(V(i / 9.f, 0, .012f), V(i / 9.f, 1, .012f), V(i / 9.f + .004f, 1, .004f), V(i / 9.f + .004f, 0, .004f));
        m.st = S(0x0c0d0e, M_PLAIN, .8f);  // the seam along the crease
        for (size_t i = 0; i + 1 < xs.size(); i++) quad(on(xs[i], .992f, .0012f), on(xs[i], 1, .0012f), on(xs[i + 1], 1, .0012f), on(xs[i + 1], .992f, .0012f));
        // the netting in the inner wall
        auto I = [&](float x, float t) { const Slice s = slice(x); const vec2 r = mix(s.i, s.b, t); return P(x, {r.x - .004f, r.y}); };
        m.st = black;
        for (int i = 0; i < 9; i++) quad(I(2760 + i * 80, .16f + .01f * i), I(2760 + i * 80, .86f), I(2840 + i * 80, .86f), I(2840 + i * 80, .17f + .01f * i));  // one line above, or it looks like a saw
      }
      if (lod < 2) {  // the lamp for turning, amber under the clear glass beside the bright one
        MB a(all ? all : &o.body);
        a.st = S(0xd07018, M_PLAIN, .25f, .04f);
        auto A = [&](float x, float z) { vec3 p, n; k0.find(C::TOP, X(x), z, p, n); return vec3{p.x, p.y + (lod ? .006f : -.008f), z * side}; };
        const vec3 q[] = {A(204, .600f), A(204, .725f), A(306, .742f), A(306, .608f)};
        side > 0 ? a.quad(q[0], q[1], q[2], q[3]) : a.quad(q[3], q[2], q[1], q[0]);
      }
      // the scoop: a box that leans outwards with its mouth in front, running out behind
      const vec3 it0 = P(2833, {.521f, 1.030f}), ot0 = P(2816, {.848f, .950f}), ob0 = P(2822, {.868f, .846f}), ib0 = P(2838, {.512f, 1.004f}), it1 = P(3205, {.530f, .978f}), ot1 = P(3195, {.812f, .936f}), ob1 = P(3215, {.838f, .860f}), ib1 = P(3205, {.512f, .962f}),
                 ie = P(3258, {.522f, .958f}), oe = P(3262, {.800f, .872f});
      m.st = paint;
      quad(ot0, it0, it1, ot1), quad(ob0, ot0, ot1, ob1), quad(it0, ib0, ib1, it1), quad(ot1, it1, ie, oe);
      quad(ob1, ot1, oe, oe);
      quad(it1, ib1, ie, ie);
      const vec3 mid = (it0 + ot0 + ob0 + ib0) * .25f;
      auto shrink = [&](vec3 p, float back) { return lerp(p, mid, .10f) - vec3{back, 0, 0}; };
      quad(ot0, ob0, shrink(ob0, 0), shrink(ot0, 0)), quad(ob0, ib0, shrink(ib0, 0), shrink(ob0, 0)), quad(ib0, it0, shrink(it0, 0), shrink(ib0, 0)), quad(it0, ot0, shrink(ot0, 0), shrink(it0, 0));
      m.st = black;
      const float back = lod ? .01f : .07f;
      quad(shrink(ob0, back), shrink(ib0, back), shrink(it0, back), shrink(ot0, back));
      if (!lod) {
        quad(shrink(ot0, 0), shrink(ob0, 0), shrink(ob0, back), shrink(ot0, back)), quad(shrink(ob0, 0), shrink(ib0, 0), shrink(ib0, back), shrink(ob0, back)), quad(shrink(ib0, 0), shrink(it0, 0), shrink(it0, back), shrink(ib0, back)), quad(shrink(it0, 0), shrink(ot0, 0), shrink(ot0, back), shrink(it0, back));
        m.st = S(0x2a2c2f, M_PLAIN, .5f);
        for (float t : {.25f, .5f, .75f}) {  // blades in the mouth
          const vec3 a = lerp(shrink(ob0, .012f), shrink(ot0, .012f), t), b = lerp(shrink(ib0, .012f), shrink(it0, .012f), t), d{-.03f, .004f, 0}, y{0, .004f, 0};
          quad(a, b, b + y, a + y), quad(a + y, b + y, b + d + y, a + d + y);
        }
      }
    }
    if (lod == 1) {
      MB m(&o.body);
      m.st = S(0x45474a, M_METAL, .42f, 0, .5f);
      for (float z : {-.340f, -.252f, .252f, .340f}) m.cyl({X(3860), .345f, z}, {X(4110), .385f, z}, .038f, .038f, 6, true);
    }
    if (!lod) {
      MB m(&o.body);
      for (float x : {2850.f, 3010.f, 3170.f, 3330.f}) {  // the blades over the engine, in the colour of the car
        const vec3 a{X(x), .846f, 0}, b{X(x + 105), .828f, 0};
        const float z = lerp(.398f, .424f, (x - 2850) / 480);
        m.st = paint;
        m.quad(a - vec3{0, 0, z}, a + vec3{0, 0, z}, b + vec3{0, 0, z}, b - vec3{0, 0, z});
        m.quad(a - vec3{0, .014f, z}, a + vec3{0, -.014f, z}, a + vec3{0, 0, z}, a - vec3{0, 0, z});
      }
      m.st = S(0x45474a, M_METAL, .42f, 0, .5f);  // four pipes in two pairs under the lamps
      for (float s : {-1.f, 1.f})
        for (float z : {.252f, .340f}) {
          Pen k(&o.body);
          k.hy = 0;
          k.m.st = S(0x45474a, M_METAL, .42f, 0, .5f);
          k.turn({X(4040), .372f, z * s}, norm(vec3{-1, .18f, 0}), {{.040f, -.18f}, {.040f, .07f}, {.034f, .072f}, {.034f, -.02f}}, 14);
          k.m.st = S(0x050505, M_PLAIN, 1);
          k.turn({X(4040), .372f, z * s}, norm(vec3{-1, .18f, 0}), {{.034f, -.01f}, {.001f, -.01f}}, 14);
        }
    }
    if (!all) o.pivot[VP_TRUNK] = {X(3596), .806f, 0};
  };
  c.paints = {0xd42b22, 0xd42b22, 0x0176c8, 0xf6c52f, 0xeeeeea, 0x101114, 0x2f8f3a};
  c.engine = C::BEHIND, c.cylinders = 12;
  // ---- inside ----
  auto &i = c.cabin;
  i.helm = {.44f, .735f, -.335f}, i.helmR = .165f, i.helmTilt = .62f;
  i.floor = .20f, i.firewall = 1.00f;
  i.dash = {{1.05f, .715f}, {.90f, .735f}, {.745f, .752f}, {.665f, .748f}, {.655f, .69f}, {.665f, .63f}, {.69f, .57f}, {.76f, .48f}, {.88f, .42f}};
  i.brow = 2;
  i.dials = i.radio = i.vents = false, i.lever = C::Cabin::NO_LEVER;  // it has its own, see countachInside()
  i.belt = .76f;
  i.rear = {0, 0, 0};
  i.shelf = 0;
  i.spokes = 3;
  i.dashF = S(0x242424, M_CLOTH, .95f), i.dashLow = S(0x1a1b1c, M_PLAIN, .8f), i.seat = S(0x8a7452, M_PLAIN, .6f), i.seatMid = S(0x937d5a, M_PLAIN, .6f), i.door = S(0x8a7452, M_PLAIN, .65f), i.pillar = S(0x1c1d1e, M_PLAIN, .85f), i.roof = S(0x80704f, M_CLOTH, .95f), i.carpet = S(0x5c4d38, M_CLOTH, .95f);
  return c;
}
// Inside: a flat shelf of a dashboard in dark suede with a box over the instruments that has edges, not curves; a broad cream tunnel with the lever in its open steel gate
static void countachInside(CarKit &kit, CarModel &o) {
  Pen d(&o.body);
  MB &m = d.m;
  const auto &C = kit.c.cabin;
  const Finish suede = C.dashF, cream = C.seat, blk = S(0x111214, M_PLAIN, .5f), knob = S(0x1b1c1e, M_PLAIN, .35f), steel = S(0xb4b8bb, M_METAL, .3f, 0, .8f), mark = S(0xd6d8d4, M_PLAIN, .4f, .06f);
  m.st = S(0x1c1d1e, M_CLOTH, .9f);  // the wall behind the seats, up to the small window
  m.bbox({-.60f, C.floor, -.72f}, {-.57f, .85f, .72f});
  m.st = C.dashLow;
  for (float s : {-1.f, 1.f}) {  // beside the feet and in front of them, where the lining ends
    auto quad = [&](vec3 a, vec3 b, vec3 c, vec3 e) { s > 0 ? m.quad(a, b, c, e) : m.quad(e, c, b, a); };
    quad({.56f, C.floor, .705f * s}, {.655f, C.floor, .705f * s}, {.655f, .70f, .67f * s}, {.56f, .70f, .67f * s});
    quad({.655f, C.floor, .705f * s}, {.655f, C.floor, .45f * s}, {.655f, .70f, .45f * s}, {.655f, .70f, .67f * s});
    quad({.655f, C.floor, .455f * s}, {1.0f, C.floor, .455f * s}, {1.0f, .70f, .455f * s}, {.655f, .70f, .455f * s});
  }
  // the box over the instruments: {x, y} of its section, open towards the driver
  const float zs = -.335f, w = .245f;
  const vec2 lip{.548f, .838f}, back{.830f, .772f}, low{.600f, .640f}, foot{.640f, .600f}, in0{.590f, .822f}, in1{.618f, .672f};
  auto V = [&](vec2 q, float z) { return vec3{q.x, q.y, zs + z}; };
  m.st = suede;
  m.quad(V(lip, -w), V(lip, w), V(back, w + .02f), V(back, -w - .02f));
  for (float s : {-1.f, 1.f}) {  // its two sides
    const vec3 a = V(lip, w * s), b = V(back, (w + .02f) * s), c = V({.83f, .62f}, (w + .02f) * s), e = V(foot, w * s), f = V(low, w * s);
    s > 0 ? (m.quad(a, f, e, c), m.quad(a, c, c, b)) : (m.quad(c, e, f, a), m.quad(b, c, c, a));
    const vec3 p = V(lip, (w - .014f) * s), q = V(low, (w - .014f) * s), r = V(in1, (w - .014f) * s), t = V(in0, (w - .014f) * s);
    s > 0 ? m.quad(t, r, q, p) : m.quad(p, q, r, t);
    s > 0 ? m.quad(p, q, f, a) : m.quad(a, f, q, p);
  }
  m.quad(V({lip.x, lip.y - .012f}, -w), V({lip.x, lip.y - .012f}, w), V(lip, w), V(lip, -w));
  m.quad(V(in0, -w), V(in0, w), V({lip.x, lip.y - .012f}, w), V({lip.x, lip.y - .012f}, -w));
  m.quad(V(low, -w), V(low, w), V(in1, w), V(in1, -w));
  m.quad(V(foot, -w), V(foot, w), V(low, w), V(low, -w));
  // the silver plate with its eight dials
  const vec3 up = norm(V(in0, 0) - V(in1, 0)), out = norm(cross(vec3{0, 0, 1}, up)) * (cross(vec3{0, 0, 1}, up).x < 0 ? 1.f : -1.f), mid = (V(in0, 0) + V(in1, 0)) * .5f;
  m.X = mTrans(mid) * mQuat(qbasis({0, 0, 1}, up));
  const float e = dot(cross(vec3{0, 0, 1}, up), out);  // which way is towards the driver
  m.st = S(0x8d9194, M_METAL, .45f, 0, .5f);
  m.roundBox({0, 0, 0}, {w - .010f, .078f, .003f}, .003f);
  const struct { float x, y, r; } D[] = {{-.200f, -.012f, .023f}, {-.128f, .002f, .040f}, {-.062f, .024f, .022f}, {-.010f, .030f, .022f}, {.058f, .002f, .040f}, {.124f, .024f, .022f}, {.172f, .026f, .021f}, {.210f, .006f, .018f}};
  for (auto &q : D) {
    const vec3 p{q.x, q.y, 0}, n{0, 0, e};
    m.st = blk;
    m.cyl(p + n * .003f, p + n * .007f, q.r, q.r, 20);
    m.st = S(0x060708, M_PLAIN, .25f);
    m.cyl(p + n * .003f, p + n * .0075f, q.r * .90f, q.r * .90f, 18);
    m.st = mark;
    const int ticks = q.r > .03f ? 9 : 5;
    for (int i = 0; i < ticks; i++) {
      const float a = lerp(-2.2f, 2.2f, i / (ticks - 1.f));
      m.box(p + vec3{sinf(a), cosf(a), 0} * (q.r * .74f) + n * .0078f, {.0011f, .0011f, .0004f});
    }
    m.st = S(0xd8b23a, M_PLAIN, .4f, .10f);
    d.bar(p + n * .008f, p + vec3{-.7f, -.5f, 0} * (q.r * .66f) + n * .008f, .0014f, .0006f, n);
  }
  m.X = mat4();
  const uint32_t lights[] = {0x1e6a34, 0x24306e, 0x8c1c1c, 0x1e6a34, 0x8c1c1c, 0x8c1c1c};
  for (int i = 0; i < 6; i++) {  // a row of small lamps under it
    m.st = S(lights[i], M_PLAIN, .3f);
    m.box(V({.615f, .621f}, -.20f + i * .036f), {.004f, .008f, .014f});
  }
  // three round vents on the shelf in front of the windscreen
  for (float z : {-.52f, -.06f, .40f}) {
    const vec3 p{.93f, .748f, z}, n = norm(vec3{-.12f, 1, 0});
    m.st = steel;
    d.turn(p, n, {{.052f, -.012f}, {.052f, .006f}, {.045f, .008f}, {.043f, -.002f}}, 20);
    m.st = S(0x060707, M_PLAIN, .9f);
    m.cyl(p - n * .01f, p, .044f, .044f, 16);
    m.st = steel;
    for (int i = -2; i < 3; i++) m.box(p + vec3{i * .016f, .003f, 0}, {.002f, .002f, sqrtf(.043f * .043f - i * i * .000256f)});
  }
  // the lid of the glove box, its lock
  m.st = blk;
  m.box({.652f, .690f, .34f}, {.004f, .052f, .20f});
  m.st = suede;
  m.box({.649f, .690f, .34f}, {.004f, .050f, .198f});
  m.st = steel;
  m.cyl({.646f, .705f, .20f}, {.641f, .705f, .20f}, .010f, .009f, 12);
  // the tunnel: broad and high, up to the middle of the dashboard
  const CarShape::Line top = {{-.57f, .455f}, {-.10f, .478f}, {.24f, .490f}, {.34f, .500f}, {.42f, .540f}, {.60f, .665f}, {.66f, .690f}};
  const auto over = [&](float x) {
    size_t i = 0;
    while (i + 2 < top.size() && top[i + 1].x < x) i++;
    return lerp(top[i].y, top[i + 1].y, sat((x - top[i].x) / (top[i + 1].x - top[i].x)));
  };
  Cuts U;
  for (auto &p : top) U.push_back(p.x);
  d.hy = .35f;
  m.st = cream;
  d.grid(U, {-3, -2, -1.6f, -1.2f, -1, 1, 1.2f, 1.6f, 2, 3}, [&](float x, float v) {
    const float a = fabsf(v), y = over(x), hw = .128f, r = .030f, t = clampf(2 - a, 0, 1);
    return vec3{x, a > 2 ? lerp(y - r, C.floor, a - 2) : y - r + r * sinf(t * PI / 2), (a > 2 ? hw + .012f * (a - 2) : hw - r * (1 - cosf(t * PI / 2))) * sgn(v)};
  });
  const auto on = [&](float x, float h = 0) {
    const vec3 u = norm(vec3{.04f, over(x + .02f) - over(x - .02f), 0});
    return mTrans(vec3{x, over(x), 0} + vec3{-u.y, u.x, 0} * h) * mQuat(qbasis({0, 0, 1}, u));  // x to the right, y up the slope, z out of it
  };
  m.X = on(.51f);  // the slope: radio, switches for the air, a row of rockers
  m.st = blk;
  m.roundBox({0, 0, .002f}, {.100f, .092f, .004f}, .003f);
  m.st = knob;
  m.roundBox({0, .050f, .007f}, {.090f, .026f, .005f}, .003f);
  for (float z : {-.055f, 0.f, .055f}) m.cyl({z, -.010f, .004f}, {z, -.010f, .024f}, .013f, .011f, 12);
  for (int i = -2; i < 3; i++) m.box({i * .034f, -.058f, .008f}, {.013f, .014f, .004f});
  m.X = mat4();
  CarBuild::flag(m, on(.51f, .0126f) * mTrans({0, .050f, 0}), .164f, .042f, CarSigns::radio, .04f);
  // the gate: a round plate with its slots, the thin lever with a black knob
  m.X = on(.27f);
  m.st = blk;
  m.cyl({0, 0, 0}, {0, 0, .004f}, .066f, .066f, 24);
  m.st = steel;
  d.turn({0, 0, 0}, {0, 0, 1}, {{.068f, .001f}, {.067f, .007f}, {.061f, .007f}, {.060f, .004f}}, 24);
  for (float x : {-.030f, 0.f, .030f})
    for (float y : {-.024f, .024f}) m.box({x + .015f, y, .005f}, {.0095f, .018f, .0015f});
  m.X = mat4();
  const vec3 g{.268f, over(.27f), 0};
  m.st = steel;
  m.cyl(g, g + vec3{-.012f, .125f, 0}, .0055f, .0050f, 8);
  m.st = knob;
  m.ball(g + vec3{-.014f, .145f, 0}, {.021f, .028f, .021f}, 12, 8);
  m.X = on(.12f);  // the ashtray in its steel frame
  m.st = steel;
  m.roundBox({0, 0, .001f}, {.040f, .050f, .003f}, .002f);
  m.st = S(0x7d8184, M_METAL, .25f, 0, .8f);
  m.box({0, 0, .0045f}, {.033f, .043f, .001f});
  m.X = mat4();
}
#endif
