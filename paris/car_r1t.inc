// The electric pick-up of Rivian from 2022, four doors, on twenty inch wheels with coarse tyres. How such a file is made up: see cars_table.inc.
#ifdef KIT_CAR
KIT_CAR(VK_R1T2, "Rivian R1T (new)", VK_R1T, "A RIVIAN", 5, false, 0, .5f, r1tShape,
        {2.755f, .77f, 1.03f}, 1.13f, .42f, .28f, 1.90f, -1.55f, .87f, 3130, 520, 51, 1.02f, .98f, .58f, .58f, .5f, 5, {.56f, .86f, -.43f}, {.67f, 0, -1.65f}, 71000)
#else
// Length, width and wheelbase from the maker's list; the rest from five photos whose cameras were found together (they agree to about 15 mm). In them it stands with its
// air springs raised; here it rides 60 mm lower, which is the height of the list. The row is that of the older one to the last number, so that it drives like it.
static CarShape r1tShape() {
  CarShape c;
  typedef CarShape C;
  const C::Mm q{5790};  // the nose lies 2.895 ahead of the middle of the row, the tail 2.619 behind it
  const int TUB = CarKit::TUB, UPPER = CarKit::UPPER, ROOF = CarKit::ROOF;
  auto X = [&](float a) { return q.x(a); };
  c.plan = {{X(0), 0}, {X(2), .152f}, {X(11), .304f}, {X(38), .466f}, {X(92), .648f}, {X(194), .789f}, {X(350), .893f}, {X(446), .942f}, {X(577), .981f}, {X(768), .998f}, {X(999), 1}, {X(1515), .998f}, {X(2018), 1}, {X(3330), 1}, {X(3930), .99f}, {X(4336), .985f}, {X(4739), .986f}, {X(4991), .98f}, {X(5243), .921f}, {X(5376), .861f}, {X(5460), .796f}, {X(5497), .715f}, {X(5511), .606f}, {X(5514), .379f}, {X(5514), 0}};
  c.even = .20f;
  // the lines along it: underside, foot of the sill, its crease, foot of the paint, lower door, widest line, shoulder, foot of the glass or edge of bonnet and bed
  auto rib = [&](float a, float z, C::Line p) { c.rib.push_back({{X(a), z}, p}); };
  rib(0, 0, {{.352f, .15f}, {.44f, .07f}, {.537f, .006f}, {.64f, .028f}, {.748f, .075f}, {.92f, .088f}, {1, .115f}, {1.086f, .114f}});
  rib(38, .466f, {{.345f, .15f}, {.435f, .07f}, {.53f, .008f}, {.64f, .022f}, {.748f, .045f}, {.92f, .06f}, {1, .082f}, {1.088f, .082f}});
  rib(92, .648f, {{.335f, .16f}, {.42f, .07f}, {.505f, .004f}, {.63f, .008f}, {.748f, .02f}, {.92f, .032f}, {1, .045f}, {1.095f, .05f}});
  rib(194, .789f, {{.34f, .14f}, {.42f, .06f}, {.515f, .008f}, {.63f, 0}, {.748f, .008f}, {.92f, .012f}, {1.002f, .018f}, {1.102f, .024f}});
  rib(350, .893f, {{.35f, .12f}, {.43f, .05f}, {.54f, .01f}, {.64f, 0}, {.748f, .002f}, {.92f, .003f}, {1.01f, .004f}, {1.11f, .012f}});
  rib(577, .981f, {{.37f, .09f}, {.43f, .04f}, {.54f, .01f}, {.66f, 0}, {.79f, 0}, {.94f, .004f}, {1.055f, .014f}, {1.172f, .084f}});
  rib(999, 1, {{.37f, .09f}, {.44f, .04f}, {.56f, .01f}, {.68f, 0}, {.82f, 0}, {.98f, .008f}, {1.1f, .045f}, {1.226f, .15f}});
  rib(1466, .998f, {{.37f, .06f}, {.41f, .03f}, {.5f, .005f}, {.585f, .006f}, {.79f, 0}, {.99f, .004f}, {1.18f, .032f}, {1.292f, .155f}});
  rib(1736, 1, {{.37f, .055f}, {.407f, .026f}, {.5f, .003f}, {.588f, .012f}, {.79f, .002f}, {.99f, 0}, {1.195f, .038f}, {1.316f, .085f}});
  rib(2722, 1, {{.37f, .05f}, {.405f, .025f}, {.5f, .003f}, {.595f, .012f}, {.79f, .002f}, {.99f, 0}, {1.21f, .052f}, {1.325f, .075f}});
  rib(3450, 1, {{.372f, .05f}, {.408f, .025f}, {.51f, .003f}, {.61f, .012f}, {.795f, .002f}, {.995f, 0}, {1.21f, .056f}, {1.332f, .09f}});
  rib(3859, 1.001f, {{.374f, .05f}, {.412f, .025f}, {.525f, .003f}, {.63f, .012f}, {.8f, .002f}, {1.025f, 0}, {1.24f, .072f}, {1.38f, .185f}});
  rib(4386, 1.004f, {{.38f, .06f}, {.43f, .03f}, {.55f, .006f}, {.68f, .002f}, {.82f, 0}, {1.03f, 0}, {1.26f, .07f}, {1.386f, .16f}});
  rib(4739, 1.006f, {{.39f, .06f}, {.44f, .03f}, {.56f, .008f}, {.685f, .004f}, {.83f, 0}, {1.03f, .002f}, {1.26f, .075f}, {1.388f, .162f}});
  rib(4991, .98f, {{.445f, .055f}, {.485f, .028f}, {.58f, .008f}, {.69f, .036f}, {.84f, .014f}, {1.035f, .012f}, {1.26f, .072f}, {1.388f, .152f}});
  rib(5219, .934f, {{.5f, .06f}, {.54f, .03f}, {.64f, .004f}, {.725f, .018f}, {.89f, .024f}, {1.04f, .03f}, {1.258f, .048f}, {1.386f, .105f}});
  rib(5460, .796f, {{.54f, .06f}, {.58f, .03f}, {.64f, 0}, {.74f, .006f}, {.845f, .02f}, {1.1f, .03f}, {1.24f, .045f}, {1.385f, .07f}});
  rib(5511, .606f, {{.57f, .06f}, {.595f, .03f}, {.64f, .004f}, {.72f, .008f}, {.848f, .008f}, {1.105f, .032f}, {1.23f, .05f}, {1.39f, .072f}});
  rib(5514, 0, {{.575f, .1f}, {.6f, .04f}, {.64f, .008f}, {.72f, .01f}, {.848f, .008f}, {1.105f, .035f}, {1.23f, .054f}, {1.392f, .074f}});
  c.fold = {2, 3}, c.foldFar = {3};
  c.arch[0] = {.525f, .415f, .012f, .065f}, c.arch[1] = {.525f, .43f, .012f, .065f};
  c.post = {{{X(1352), 1.302f, 0}, {X(2090), 1.788f, 0}, .35f, true},
            {{X(1372), 1.302f, .45f}, {X(2108), 1.792f, .36f}, .35f, true},
            {{X(1440), 1.302f, .72f}, {X(2165), 1.802f, .56f}, .3f, true},
            {{X(1535), 1.303f, .84f}, {X(2244), 1.81f, .672f}, 0, false},
            {{X(1897), 1.316f, .93f}, {X(2529), 1.792f, .712f}, 1, false},
            {{X(2400), 1.32f, .93f}, {X(2790), 1.79f, .722f}, 1, false},
            {{X(2844), 1.325f, .93f}, {X(3051), 1.79f, .724f}, 1, false},
            {{X(3249), 1.33f, .93f}, {X(3313), 1.79f, .72f}, 1, false},
            {{X(3589), 1.35f, .9f}, {X(3571), 1.792f, .706f}, 1, false},
            {{X(3829), 1.378f, .825f}, {X(3819), 1.798f, .672f}, .6f, false},
            {{X(3888), 1.39f, .69f}, {X(3845), 1.808f, .59f}, .5f, true},
            {{X(3908), 1.393f, .35f}, {X(3865), 1.818f, .33f}, .5f, true},
            {{X(3912), 1.393f, 0}, {X(3871), 1.822f, 0}, .5f, true}};
  c.side0 = 3, c.side1 = 9;
  c.bend = {{0, 0}, {.3f, .012f}, {.6f, .018f}, {.85f, .012f}, {1, 0}};
  c.crest = {{X(2090), 1.788f}, {X(2209), 1.828f}, {X(2428), 1.844f}, {X(3009), 1.854f}, {X(3380), 1.852f}, {X(3679), 1.84f}, {X(3871), 1.822f}};
  c.round = 4;
  c.bonnet = {{X(163), 1.092f}, {X(214), 1.152f}, {X(301), 1.202f}, {X(517), 1.254f}, {X(1029), 1.294f}, {X(1352), 1.304f}};
  c.corner = X(345), c.bonnetRound = 3.4f;
  c.cowl = {{0, X(1322)}, {.45f, X(1343)}, {.72f, X(1410)}, {.832f, X(1512)}};
  c.deck = {{X(3930), 1.398f}, {X(4600), 1.404f}, {X(5420), 1.396f}};
  c.cornerR = X(5345), c.deckRound = 6;
  c.deckFront = {{0, X(3930)}, {.60f, X(3914)}, {.82f, X(3868)}};
  c.bed = {X(5362), X(3955), .680f, .80f, S(0x1b1d1f, M_PLAIN, .75f)};
  // ---- finishes ----
  const Finish black = S(0x0a0b0c, M_PLAIN, .9f), clad = S(0x25282b, M_PLAIN, .62f), gloss = S(0x07080a, M_PLAIN, .08f), dull = S(0x17191b, M_PLAIN, .75f), silver = S(0xa3a6a6, M_METAL, .38f, 0, .55f), clear = S(0xd4dade, M_PANE, .05f, 0, .02f),
               white = S(0xe9edf0, M_PLAIN, .16f, .10f), ruby = S(0xa81219, M_PLAIN, .10f), amber = S(0xc8640f, M_PLAIN, .12f);
  // ---- moving parts ----
  c.cut.push_back({C::DOOR_F, C::SIDE, q.side({{1571, 500, 30}, {1572, 568, 0}, {1577, 940, 0}, {1584, 1268, 0}, {1619, 1312, 0}, {1917, 1530, 0}, {2259, 1746, 40}, {2501, 1764, -1}, {2749, 1769, 0}, {2704, 1316, -1}, {2694, 940, -1}, {2686, 500, 0}}), 0, {}, {}, {}, 1, 0});
  c.cut.push_back({C::DOOR_R, C::SIDE, q.side({{2686, 500, 0}, {2694, 940, -1}, {2704, 1316, -1}, {2749, 1769, 0}, {3279, 1760, -1}, {3589, 1740, 45}, {3661, 1483, -1}, {3667, 1216, -1}, {3589, 1070, 60}, {3323, 613, 0}, {3254, 500, 30}}), 0, {}, {}, {}, 1, 0});
  c.cut.push_back({C::BONNET, C::TOP, {}, 0, {}, {}, {}, 1, 0});
  c.cut.push_back({C::BUMP_F, C::CORNER_F, q.corner({{82, 748, -101, 0}, {82, 748, 0, 0}, {87, 748, 466, 0}, {114, 746, 648, 0}, {202, 737, 789, 0}, {353, 740, 893, 0}, {446, 773, 942, 0}, {577, 778, 981, 0}, {658, 778, 993, 0}, {658, 0, 993, 0}, {65, 0, -101, 0}}), 0, {}, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::BUMP_R, C::CORNER_B, q.corner({{4920, 685, 980, 0}, {4967, 692, 934, 0}, {5110, 708, 920, 0}, {5240, 732, 875, 0}, {5370, 772, 810, 0}, {5450, 808, 760, 0}, {5490, 845, 700, 0}, {5500, 851, 650, 0}, {5505, 851, 350, 0}, {5505, 851, -100, 0}, {5514, 240, -100, 0}, {4920, 240, 980, 0}}), 0, {}, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::GATE, C::BACK, q.front({{-54, 852, 0}, {712, 852, 0}, {712, 1484, 0}, {-54, 1484, 0}}), 0, {}, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{495, 140, 0}, {509, 361, 0}, {569, 646, 0}, {622, 783, 0}, {710, 889, 45}, {832, 930, 0}, {1234, 938, 0}, {1337, 895, -1}, {1418, 763, -1}, {1512, 552, -1}, {1539, 364, 0}, {1545, 140, 0}}), .55f, {}, {}, {}, 1, 0});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{497, 140, 0}, {698, 915, 0}, {1337, 915, 0}, {1545, 140, 0}}), .55f, {}, {}, {}, 2, 0, 255, 2});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{3961, 140, 0}, {3997, 577, 0}, {4046, 783, -1}, {4129, 910, 45}, {4250, 968, -1}, {4680, 973, -1}, {4767, 916, 45}, {4858, 743, -1}, {4913, 582, 0}, {4946, 478, 0}, {4956, 140, 0}}), .31f, {}, {}, {}, 1, 0});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{3961, 140, 0}, {4144, 950, 0}, {4759, 950, 0}, {4956, 140, 0}}), .31f, {}, {}, {}, 2, 0, 255, 2});
  // ---- the dark parts below ----
  c.cut.push_back({C::LAYER, C::CORNER_F, q.corner({{82, 748, -101, 0}, {82, 748, 0, 0}, {87, 748, 466, 0}, {114, 746, 648, 0}, {202, 737, 789, 0}, {353, 740, 893, 0}, {446, 773, 942, 0}, {577, 778, 981, 0}, {658, 778, 993, 0}, {658, 0, 993, 0}, {65, 0, -101, 0}}), 0, clad, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::CORNER_B, q.corner({{4920, 685, 980, 0}, {4967, 692, 934, 0}, {5110, 708, 920, 0}, {5240, 732, 875, 0}, {5370, 772, 810, 0}, {5450, 808, 760, 0}, {5490, 845, 700, 0}, {5500, 851, 650, 0}, {5505, 851, 350, 0}, {5505, 851, -100, 0}, {5514, 240, -100, 0}, {4920, 240, 980, 0}}), 0, clad, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::CORNER_F, q.corner({{82, 748, -101, 0}, {92, 746, 547, 0}, {446, 773, 942, 0}, {658, 778, 993, 0}, {658, 0, 993, 0}, {65, 0, -101, 0}}), 0, clad, {}, {}, 2, 0, TUB, 2});
  c.cut.push_back({C::LAYER, C::CORNER_B, q.corner({{4920, 685, 980, 0}, {5490, 851, 700, 0}, {5505, 851, -100, 0}, {5514, 240, -100, 0}, {4920, 240, 980, 0}}), 0, clad, {}, {}, 2, 0, TUB, 2});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{557, 0, 0}, {557, 782, 0}, {584, 783, 0}, {681, 900, 60}, {808, 967, 60}, {1010, 989, -1}, {1233, 983, -1}, {1347, 929, 60}, {1428, 807, -1}, {1500, 630, 25}, {1558, 568, 0}, {3323, 613, 0}, {3880, 620, 20}, {3915, 632, 20}, {3996, 829, -1}, {4091, 967, 60}, {4237, 1019, -1}, {4679, 1030, -1}, {4790, 974, 60}, {4881, 836, -1}, {4947, 702, 0}, {5001, 690, 0}, {5001, 0, 0}}), .003f, clad, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{557, 0, 0}, {557, 782, 0}, {758, 975, 0}, {1307, 975, 0}, {1515, 590, 0}, {3890, 620, 0}, {4113, 1005, 0}, {4769, 1010, 0}, {5001, 680, 0}, {5001, 0, 0}}), 0, clad, {}, {}, 2, 0, TUB, 2});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1560, 540, 8}, {1560, 562, 8}, {3880, 616, 8}, {3900, 594, 8}}), .006f, S(0x3b3f42, M_PLAIN, .5f), {}, {}, 0, 0, TUB});  // the lip over the sill
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{581, 782, 0}, {621, 782, 0}, {658, 840, -1}, {702, 888, -1}, {686, 908, -1}, {629, 854, -1}}), .006f, amber, {}, {}, 1, 0, TUB});
  // ---- the glass ----
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1625, 1306, 0}, {2712, 1308, 0}, {3247, 1308, -1}, {3420, 1340, -1}, {3529, 1416, -1}, {3577, 1520, -1}, {3585, 1630, -1}, {3569, 1752, 40}, {3279, 1766, -1}, {2749, 1772, 0}, {2320, 1766, 40}, {2263, 1750, -1}, {1917, 1528, 0}}), .001f, gloss, {}, {}, 1, 0, UPPER | TUB});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1625, 1306, 0}, {3450, 1310, 0}, {3589, 1766, 0}, {2279, 1760, 0}}), 0, gloss, {}, {}, 2, 0, UPPER | TUB, 2});
  c.cut.push_back({C::PANE, C::SIDE, q.side({{1716, 1332, 15}, {2630, 1332, 20}, {2674, 1744, 20}, {2330, 1742, 30}, {2249, 1722, -1}, {1977, 1544, 0}}), -.004f, {}, {}, {}, 1, 0});
  c.cut.push_back({C::PANE, C::SIDE, q.side({{2745, 1332, 20}, {3229, 1334, -1}, {3370, 1354, -1}, {3470, 1416, -1}, {3529, 1506, -1}, {3541, 1620, -1}, {3529, 1724, 30}, {3229, 1742, -1}, {2791, 1748, 20}}), -.004f, {}, {}, {}, 1, 0});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 1280, 0}, {840, 1280, 0}, {672, 1820, 0}, {-50, 1820, 0}}), 0, gloss, {}, {}, 2, 0, UPPER});
  c.cut.push_back({C::SCREEN, C::FRONT, q.front({{-50, 1332, 0}, {500, 1336, -1}, {785, 1344, 70}, {643, 1784, 50}, {400, 1794, -1}, {-50, 1796, 0}}), 0, {}, {}, {}, 1, 0, UPPER});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{-50, 1340, 0}, {815, 1340, 0}, {672, 1798, 10}, {600, 1824, -1}, {-50, 1836, 0}}), 0, gloss, {}, {}, 2, 0, UPPER});
  c.cut.push_back({C::SCREEN, C::BACK, q.front({{-50, 1410, 0}, {752, 1410, 25}, {630, 1736, 45}, {-50, 1742, 0}}), 0, S(0x14181b, M_PANE, .05f, 0, .50f), {}, {}, 1, 0, UPPER});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{28, 1800, 0}, {415, 1792, 0}, {415, 1806, 0}, {28, 1814, 0}}), .004f, ruby, {}, {}, 0, 0, UPPER | ROOF});
  // the hatch of the tunnel behind the cab
  c.cut.push_back({C::SEAM, C::SIDE, q.side({{3670, 1217, 0}, {3910, 1213, -1}, {3991, 1184, -1}, {4063, 1126, -1}, {4151, 1026, 0}, {4091, 967, 0}, {3996, 829, 0}, {3915, 632, 0}, {3880, 618, 0}, {3326, 612, 0}, {3591, 1070, 60}, {3668, 1210, 0}}), 0, {}, {}, {}, 0, 0, TUB});
  // ---- the face: a white bar of light right across it, with two upright rings standing in it ----
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 983, 0}, {545, 983, 0}, {545, 1086, 0}, {-50, 1086, 0}}), 0, gloss, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::CORNER_F, q.corner({{148, 986, 698, 0}, {265, 990, 839, 0}, {462, 996, 959, 0}, {495, 1020, 959, 20}, {537, 1106, 958, 0}, {376, 1106, 896, 0}, {174, 1104, 698, 0}}), 0, gloss, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAMP, C::FRONT, q.front({{-50, 1002, 0}, {528, 1002, 8}, {528, 1072, 8}, {-50, 1072, 0}}), .014f, clear, white, white, 2, 0, TUB});
  c.cut.push_back({C::LAMP, C::CORNER_F, q.corner({{152, 1004, 717, 8}, {265, 1007, 839, -1}, {452, 1012, 955, 10}, {519, 1092, 955, 8}, {345, 1087, 888, -1}, {160, 1076, 714, 8}}), .014f, clear, white, white, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::CORNER_F, q.corner({{152, 1004, 717, 0}, {452, 1012, 955, 0}, {519, 1092, 955, 0}, {160, 1076, 714, 0}}), 0, white, {}, {}, 2, 0, TUB, 2});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{716, 1037, -1}, {698, 1091, -1}, {652, 1124, -1}, {596, 1124, -1}, {550, 1091, -1}, {532, 1037, -1}, {532, 887, -1}, {550, 833, -1}, {596, 800, -1}, {652, 800, -1}, {698, 833, -1}, {716, 887, -1}}), .004f, gloss, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAMP, C::FRONT, q.front({{706, 1037, -1}, {690, 1085, -1}, {649, 1115, -1}, {599, 1115, -1}, {558, 1085, -1}, {542, 1037, -1}, {542, 887, -1}, {558, 839, -1}, {599, 809, -1}, {649, 809, -1}, {690, 839, -1}, {706, 887, -1}}), .040f, clear, S(0x111315, M_PLAIN, .25f), white, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{550, 810, 0}, {698, 810, 0}, {698, 1114, 0}, {550, 1114, 0}}), 0, white, {}, {}, 2, 0, TUB, 2});
  // under it the slot with its bricks, fog lamps, black hollows and the bright plate that guards the chin
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 651, 0}, {556, 655, 8}, {598, 740, 8}, {-50, 740, 0}}), -.034f, black, {}, {}, 1, 0, TUB});
  c.grille.push_back({C::FRONT, q.front({{-50, 653, 0}, {552, 657, 0}, {592, 737, 0}, {-50, 737, 0}}), C::Grille::BRICKS, .036f, .005f, -.010f, S(0x222528, M_PLAIN, .5f), 1.7f});
  c.cut.push_back({C::LAYER, C::CORNER_F, q.corner({{103, 662, 648, 0}, {356, 660, 893, 20}, {359, 590, 890, 40}, {335, 556, 880, -1}, {245, 522, 824, -1}, {131, 506, 699, 0}, {94, 506, 648, 0}, {94, 640, 648, 0}}), -.045f, S(0x0b0c0e, M_PLAIN, .22f), {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::CORNER_F, q.corner({{131, 682, 636, 0}, {380, 682, 900, 20}, {380, 740, 900, 20}, {120, 742, 636, 0}}), 0, gloss, {}, {}, 0, 0, TUB});
  c.cut.push_back({C::LAMP, C::CORNER_F, q.corner({{128, 692, 656, 8}, {345, 696, 880, 8}, {347, 732, 882, 10}, {122, 734, 656, 8}}), .040f, clear, S(0x9aa0a4, M_METAL, .3f, 0, .7f), S(0xb4babd, M_PLAIN, .3f), 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 540, 0}, {330, 540, 0}, {405, 506, 0}, {640, 506, 0}, {640, 636, 0}, {-50, 644, 0}}), -.004f, S(0x1c1e21, M_PLAIN, .5f), {}, {}, 0, 0, TUB});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{375, 528, 18}, {612, 522, 18}, {612, 626, 18}, {395, 632, 18}}), -.022f, dull, {}, {}, 0, 0, TUB});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 240, 0}, {470, 240, 0}, {560, 332, 0}, {655, 337, 0}, {640, 502, 0}, {405, 502, 20}, {323, 537, 20}, {-50, 537, 0}}), .003f, silver, {}, {}, 1, 0, TUB});
  for (vec2 p : {vec2{.334f, .595f}, vec2{.716f, .58f}}) c.cut.push_back({C::LAYER, C::FRONT, C::oval({0, p.y, p.x}, .014f, .014f, 0, {0, 0, 1}, 8), .003f, dull, {}, {}, 0, 0, TUB});
  c.press.push_back({C::FRONT, {{-.05f, .865f}, {.46f, .865f}}, .030f, -.007f});  // the panel under the bar is hollow
  // ---- the sides ----
  c.cut.push_back({C::SEAM, C::SIDE, q.side({{2384, 1164, 18}, {2600, 1134, 18}, {2600, 1174, 18}, {2384, 1204, 18}}), 0, {}, {}, {}, 0, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{2574, 1139, 12}, {2597, 1137, 12}, {2597, 1172, 12}, {2574, 1174, 12}}), -.012f, black, {}, {}, 0, 0, TUB});
  c.cut.push_back({C::SEAM, C::SIDE, q.side({{3315, 1184, 18}, {3529, 1154, 18}, {3529, 1194, 18}, {3315, 1224, 18}}), 0, {}, {}, {}, 0, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{3503, 1159, 12}, {3526, 1157, 12}, {3526, 1192, 12}, {3503, 1194, 12}}), -.012f, black, {}, {}, 0, 0, TUB});
  // ---- the back: the same bar in red over tailgate and corners ----
  c.cut.push_back({C::LAYER, C::BACK, q.front({{-50, 1161, 0}, {722, 1161, 0}, {722, 1288, 0}, {-50, 1288, 0}}), 0, gloss, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::CORNER_B, q.corner({{5230, 1152, 850, 12}, {5212, 1268, 842, 12}, {5370, 1280, 785, 0}, {5484, 1288, 718, 0}, {5495, 1161, 730, 0}, {5380, 1154, 800, 0}}), 0, gloss, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAMP, C::BACK, q.front({{-50, 1194, 0}, {706, 1194, 0}, {706, 1250, 0}, {-50, 1250, 0}}), .012f, ruby, S(0xd0202a, M_PLAIN, .2f), ruby, 2, 0, TUB});
  c.cut.push_back({C::LAMP, C::CORNER_B, q.corner({{5262, 1176, 842, 8}, {5254, 1248, 830, 8}, {5370, 1250, 785, 0}, {5480, 1250, 728, 0}, {5490, 1194, 732, 0}, {5380, 1182, 797, 0}}), .012f, ruby, S(0xd0202a, M_PLAIN, .2f), ruby, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::CORNER_B, q.corner({{5262, 1176, 842, 0}, {5254, 1248, 830, 0}, {5480, 1250, 728, 0}, {5490, 1194, 732, 0}}), 0, ruby, {}, {}, 2, 0, TUB, 2});
  c.press.push_back({C::BACK, {{-.05f, 1.105f}, {.60f, 1.105f}}, .022f, .008f});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{-54, 597, 0}, {260, 597, 0}, {325, 758, 10}, {-54, 764, 0}}), -.030f, dull, {}, {}, 0, 0, TUB});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{-54, 608, 0}, {257, 615, 10}, {382, 716, 16}, {642, 718, 14}, {723, 695, 28}, {730, 650, -1}, {723, 594, 16}, {663, 594, 10}, {613, 652, 16}, {446, 648, 16}, {368, 571, 10}, {-54, 567, 0}}), .006f, silver, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{431, 597, 8}, {613, 604, 8}, {606, 637, 8}, {446, 633, 8}}), -.006f, ruby, {}, {}, 0, 0, TUB});
  for (float z : {.352f, .690f}) c.cut.push_back({C::LAYER, C::BACK, C::oval({0, .79f, z}, .014f, .014f, 0, {0, 0, 1}, 8), .003f, dull, {}, {}, 0, 0, TUB});
  // ---- lights ----
  c.glow.push_back({LT_HEAD_R, C::FRONT, q.front({{-50, 1006, 0}, {524, 1006, 0}, {524, 1068, 0}, {-50, 1068, 0}}), 0xf4f8ff, .28f});
  c.glow.push_back({LT_HEAD_R, C::CORNER_F, q.corner({{155, 1008, 717, 0}, {265, 1011, 839, 0}, {450, 1016, 956, 0}, {515, 1088, 955, 0}, {345, 1083, 888, 0}, {161, 1072, 714, 0}}), 0xf4f8ff, .28f});
  c.glow.push_back({LT_IND_R, C::CORNER_F, q.corner({{155, 1008, 717, 0}, {265, 1011, 839, 0}, {450, 1016, 956, 0}, {515, 1088, 955, 0}, {345, 1083, 888, 0}, {161, 1072, 714, 0}}), 0xff9a1e, .30f});
  c.glow.push_back({LT_TAIL, C::BACK, q.front({{-50, 1198, 0}, {702, 1198, 0}, {702, 1246, 0}, {-50, 1246, 0}}), 0xb01216, .05f});
  c.glow.push_back({LT_TAIL, C::CORNER_B, q.corner({{5340, 1186, 810, 0}, {5335, 1244, 800, 0}, {5476, 1246, 728, 0}, {5484, 1198, 732, 0}}), 0xb01216, .05f});
  c.glow.push_back({LT_BRAKE, C::BACK, q.front({{-50, 1196, 0}, {704, 1196, 0}, {704, 1248, 0}, {-50, 1248, 0}}), 0xff2214, .30f});
  c.glow.push_back({LT_BRAKE, C::CORNER_B, q.corner({{5340, 1202, 808, 0}, {5335, 1246, 800, 0}, {5476, 1248, 728, 0}, {5484, 1213, 732, 0}}), 0xff2214, .30f});
  c.glow.push_back({LT_BRAKE, C::BACK, q.front({{30, 1802, 0}, {413, 1794, 0}, {413, 1804, 0}, {30, 1812, 0}}), 0xff2214, .30f});
  c.glow.push_back({LT_IND_R, C::CORNER_B, q.corner({{5264, 1178, 842, 0}, {5257, 1246, 830, 0}, {5330, 1246, 803, 0}, {5336, 1182, 812, 0}}), 0xff9a1e, .30f});
  c.glow.push_back({LT_REV, C::CORNER_B, q.corner({{5340, 1184, 810, 0}, {5338, 1199, 808, 0}, {5482, 1210, 732, 0}, {5486, 1196, 732, 0}}), 0xf4f8ff, .25f});
  c.headAt = {X(150), .962f, .624f}, c.tailAt = {X(5440), 1.202f, .74f};
  // ---- fitted to it ----
  c.mirror = {X(1930), 1.38f, 1.060f}, c.mirrorHalf = {.075f, .082f, .125f}, c.mirrorF = S(0xffffff, M_CARPAINT, .32f);
  c.plateF = {.592f, .012f}, c.plateR = {.705f, -.020f}, c.plateOnR = VP_BUMP_R;
  c.aerial = {0, 0, 2};
  c.lip.push_back({C::BACK, {{0, 1.812f}, {.35f, 1.808f}, {.60f, 1.796f}}, .045f, .018f, S(0x101214, M_PLAIN, .3f), S(0x101214, M_PLAIN, .3f), 0, C::ARCH});
  c.wiper = {{C::FRONT, {-.10f, 1.312f}, {-.70f, 1.338f}, {.02f, 1.326f}}, {C::FRONT, {.62f, 1.316f}, {-.02f, 1.336f}, {.60f, 1.332f}}};
  C::Rim loop;  // five spokes, each a bright loop round a dark opening
  loop.rim = .625f, loop.f = S(0x74787b, M_METAL, .45f, 0, .5f), loop.cap = S(0x1a1c1e, M_PLAIN, .45f), loop.kind = C::Rim::SPOKES, loop.n = 5, loop.in = loop.out = .11f, loop.dome = -.60f, loop.nuts = 0, loop.capR = .10f;
  loop.face = [](Mesh &o, float rr, float h) {
    Pen k(&o);
    k.hy = 0;
    MB &m = k.m;
    m.st = S(0x101112, M_PLAIN, .7f);
    k.turn({0, 0, 0}, {0, 0, 1}, {{rr * .96f, h * .78f}, {rr * .80f, h * .62f}, {rr * .55f, h * .42f}, {rr * .30f, h * .30f}}, 30);
    m.st = S(0x232629, M_PLAIN, .45f);
    k.turn({0, 0, 0}, {0, 0, 1}, {{rr * .33f, h * .30f}, {rr * .30f, h * .62f}, {rr * .22f, h * .70f}, {.001f, h * .70f}}, 20);
    m.st = S(0x1a1c1e, M_PLAIN, .4f);
    m.cyl({0, 0, h * .70f}, {0, 0, h * .76f}, rr * .10f, rr * .095f, 14);
    m.st = S(0x8e9295, M_METAL, .3f, 0, .7f);
    for (int i = 0; i < 5; i++) {
      const vec3 p{cosf(TAU * i / 5) * rr * .19f, sinf(TAU * i / 5) * rr * .19f, h * .70f};
      m.cyl(p, p + vec3{0, 0, .014f}, .011f, .009f, 6);
    }
    for (int i = 0; i < 5; i++) {
      const float a = TAU * (i + .5f) / 5;
      const vec3 u{cosf(a), sinf(a), 0}, v{-sinf(a), cosf(a), 0};
      auto P = [&](float r, float s, float up) { return u * (r * rr) + v * (s * rr) + vec3{0, 0, h * up}; };
      // the loop from one end at the hub round to the other: its outer and its inner edge in front, and both again deep behind
      const vec3 ou[4] = {P(.24f, -.215f, .72f), P(.945f, -.265f, .86f), P(.945f, .265f, .86f), P(.24f, .215f, .72f)}, in[4] = {P(.27f, -.130f, .72f), P(.850f, -.165f, .85f), P(.850f, .165f, .85f), P(.27f, .130f, .72f)};
      const vec3 z{0, 0, -h * .42f};
      for (int j = 0; j < 3; j++) {
        m.st = S(0x232629, M_PLAIN, .45f);
        m.quad(ou[j] + z, ou[j + 1] + z, ou[j + 1], ou[j]), m.quad(in[j], in[j + 1], in[j + 1] + z, in[j] + z);
        m.quad(ou[j], ou[j + 1], in[j + 1], in[j]);
        m.st = S(0xb9bdc0, M_METAL, .28f, 0, .85f);  // only its edges are bright
        const vec3 n{0, 0, .0015f};
        auto strip = [&](const vec3 *p, const vec3 *q, float w) { m.quad(p[j] + n, p[j + 1] + n, lerp(p[j + 1], q[j + 1], w) + n, lerp(p[j], q[j], w) + n); };
        strip(ou, in, .62f);
      }
    }
  };
  c.rims = {loop};
  c.more = [](CarKit &kit, CarModel &o, int lod, Mesh *) {
    if (lod == 1) {  // the dark middle of the upright lamps; plain white ovals would change to rings when one comes nearer
      MB m(&o.body);
      m.st = S(0x15171a, M_PLAIN, .25f);
      static const vec2 w[] = {{.022f, .842f}, {.050f, .880f}, {.050f, 1.044f}, {.022f, 1.082f}};
      for (float s : {-1.f, 1.f})
        for (int i = 0; i < 3; i++) {
          auto P = [&](float z, float y) { vec3 p, n; kit.find(CarShape::FRONT, z, y, p, n); return vec3{p.x + .020f, y, z * s}; };
          const vec3 a = P(.624f - w[i].x, w[i].y), b = P(.624f + w[i].x, w[i].y), c = P(.624f + w[i + 1].x, w[i + 1].y), d = P(.624f - w[i + 1].x, w[i + 1].y);
          s < 0 ? m.quad(a, b, c, d) : m.quad(d, c, b, a);
        }
    }
    if (lod) return;
    MB fin(&o.body);  // the aerial: a small dark fin at the back of the roof
    fin.st = S(0x0e1012, M_PLAIN, .3f);
    const vec3 f0{-.72f, 1.838f, 0}, f1{-.93f, 1.826f, 0}, t0{-.875f, 1.895f, 0}, t1{-.925f, 1.893f, 0}, z{0, 0, .022f}, y{0, 0, .005f};
    fin.quad(f1 + z, f0 + y, t0 + y, t1 + y), fin.quad(f0 - y, f1 - z, t1 - y, t0 - y), fin.quad(f0 + y, f0 - y, t0 - y, t0 + y), fin.quad(t0 + y, t0 - y, t1 - y, t1 + y), fin.quad(f1 - z, f1 + z, t1 + y, t1 - y);
    MB m(&o.body);  // the driver's display behind the wheel
    m.X = mTrans({1.150f, 1.285f, -.43f}) * mQuat(qaxis({0, 0, 1}, -.15f));
    m.st = S(0x08090b, M_PLAIN, .1f), m.roundBox({0, 0, 0}, {.009f, .050f, .150f}, .008f);
    m.st = S(0x24343c, M_PLAIN, .1f, .10f), m.box({-.0094f, 0, 0}, {.0004f, .042f, .140f});
    m.st = S(0xc8d2d6, M_PLAIN, .1f, .14f), m.box({-.0100f, .004f, 0}, {.0004f, .016f, .022f}), m.box({-.0100f, -.020f, .085f}, {.0004f, .005f, .030f});
    for (int side = -1; side < 2; side += 2) {  // in each ring four small projectors, one over the other
      Pen k(&o.part[side > 0 ? VP_LAMP_R : VP_LAMP_L]);
      k.hy = 0;
      const vec3 ax{1, 0, 0};
      auto on = [&](float z, float y, float in) {  // a place behind the cover, which leans back a little
        vec3 p{2.72f, .962f + y, .624f + z}, n;
        kit.find(CarShape::FRONT, .624f + z, .962f + y, p, n);
        return vec3{p.x - in, p.y, p.z * side};
      };
      auto ring = [&](Pen &p, float w0, float w1, float up) {  // between two upright rounds of half width w0 and w1
        p.grid(lin(0, 30, 30), {0, 1}, [&](float t, float v) {
          const int i = (int)(t + .5f) % 30, half = i / 15;
          const float w = lerp(w1, w0, v), a = PI * (half + (i % 15) / 14.f);
          return on(cosf(a) * w * side, sinf(a) * w + (half ? -.075f : .075f), .020f - up);
        });
      };
      k.m.st = S(0xeef2f5, M_PLAIN, .12f, .10f);
      ring(k, .052f, .080f, 0);
      for (int i = 0; i < 4; i++) {
        const vec3 p = on(0, .078f - .052f * i, .022f);
        k.m.st = S(0x2a2d30, M_PLAIN, .3f);
        k.turn(p, ax, {{.026f, .002f}, {.022f, -.008f}, {.012f, -.014f}}, 12);
        k.m.st = S(0xdfe6ea, M_PLAIN, .05f);
        k.m.ball(p + vec3{-.012f, 0, 0}, {.010f, .014f, .014f}, 8, 4);
      }
      for (int l : {side > 0 ? LT_HEAD_R : LT_HEAD_L}) {
        Pen g(&o.lit[l]);
        g.hy = 0;
        g.m.st = S(0xf4f8ff, M_GLOW, .5f, .36f);
        ring(g, .054f, .078f, .015f);
      }
    }
  };
  c.tuck = .040f;
  c.paints = {0x176498, 0x354c43, 0xe9aa38, 0x9a3a22, 0xdfe2e2, 0x16181a, 0x5b6462};
  c.engine = C::NO_ENGINE;
  // ---- inside ----
  auto &i = c.cabin;
  i.helm = {1.03f, 1.10f, -.43f}, i.helmR = .185f, i.helmTilt = .42f;
  i.floor = .50f, i.firewall = 1.42f;
  i.dash = {{1.42f, 1.275f}, {1.30f, 1.29f}, {1.20f, 1.28f}, {1.15f, 1.255f}, {1.15f, 1.17f}, {1.17f, 1.08f}, {1.19f, 1.00f}, {1.27f, .90f}, {1.38f, .82f}};
  i.brow = 2;
  i.belt = 1.30f;
  i.rear = {-.42f, .90f, 0};
  i.shelf = 0;
  i.dials = i.radio = false, i.lever = C::Cabin::NO_LEVER, i.spokes = 2;
  i.strip = S(0x8a6a48, M_PLAIN, .55f), i.screen = {1.09f, 1.20f, .195f, .105f};
  i.dashF = S(0x1f2123, M_PLAIN, .8f), i.dashLow = S(0x2e3033, M_PLAIN, .8f), i.seat = S(0x1d1f21, M_PLAIN, .6f), i.seatMid = S(0x26282a, M_PLAIN, .6f), i.door = S(0x2a2c2f, M_PLAIN, .8f), i.pillar = S(0xa9a69e, M_PLAIN, .85f), i.roof = S(0xb3b0a8, M_CLOTH, .95f), i.carpet = S(0x141517, M_CLOTH, .95f);
  return c;
}
#endif
