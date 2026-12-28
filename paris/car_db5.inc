// Aston Martin DB5 of 1963 to 1965, the saloon: the grille with its wide foot, chrome, wire wheels, small fins with three round lamps each. How such a file is made up: see cars_table.inc.
#ifdef KIT_CAR
KIT_CAR(VK_DB5N, "Aston Martin DB5 (new)", VK_DB5, "A DB5", 2, false, 0, .5f, db5Shape,
        {2.285f, .60f, .85f}, .745f, .335f, .175f, 1.425f, -1.065f, .69f, 1468, 210, 65, 1.02f, .92f, .60f, .46f, 0, 4, {-.24f, .50f, -.35f}, {.0f, 0, -1.45f}, 98000)
#else
// Every measure is from seven photos of five cars, whose cameras were found together (they agree to about 10 mm); wheelbase and tyres from the lists. The row is that of the
// older one to the last number, so that it drives like it.
static void db5Inside(CarKit &kit, CarModel &o);
static void db5Chrome(CarKit &kit, CarModel &o, int lod, Mesh *all);
static CarShape db5Shape() {
  CarShape c;
  typedef CarShape C;
  const C::Mm q{4420};
  const int TUB = CarKit::TUB, UPPER = CarKit::UPPER, ROOF = CarKit::ROOF, HOOD = CarKit::HOOD, DECK = CarKit::DECK;
  auto X = [&](float a) { return q.x(a); };
  c.plan = {{X(66), 0}, {X(67), .25f}, {X(74), .4f}, {X(84), .52f}, {X(82), .6f}, {X(90), .66f}, {X(112), .715f}, {X(162), .757f}, {X(240), .783f}, {X(350), .8f}, {X(550), .812f}, {X(785), .818f}, {X(1300), .812f}, {X(1700), .808f}, {X(2300), .812f}, {X(2900), .816f}, {X(3274), .816f}, {X(3600), .802f}, {X(3900), .776f}, {X(4150), .742f}, {X(4300), .712f}, {X(4370), .692f}, {X(4408), .668f}, {X(4428), .622f}, {X(4437), .56f}, {X(4440), .48f}, {X(4444), .25f}, {X(4445), 0}};
  c.even = .30f;
  // the lines along it: underside, turn of the sill, over it, foot of the paint at the ends, widest line, shoulder, crest of the wings, foot of the glass or edge of the lids
  auto rib = [&](float a, float z, C::Line p) { c.rib.push_back({{X(a), z}, p}); };
  rib(66, 0, {{.232f, .15f}, {.3f, .112f}, {.372f, .086f}, {.455f, .07f}, {.56f, .034f}, {.655f, .004f}, {.69f, .006f}, {.712f, .026f}});
  rib(67, .25f, {{.232f, .15f}, {.3f, .11f}, {.372f, .084f}, {.455f, .066f}, {.56f, .034f}, {.64f, .008f}, {.682f, .008f}, {.712f, .034f}});
  rib(74, .4f, {{.232f, .14f}, {.3f, .1f}, {.372f, .072f}, {.455f, .052f}, {.55f, .03f}, {.64f, .034f}, {.696f, .062f}, {.74f, .106f}});
  rib(84, .52f, {{.228f, .12f}, {.3f, .08f}, {.372f, .05f}, {.455f, .028f}, {.54f, .02f}, {.63f, .052f}, {.702f, .1f}, {.756f, .15f}});
  rib(82, .6f, {{.226f, .1f}, {.3f, .06f}, {.372f, .032f}, {.455f, .012f}, {.54f, .008f}, {.64f, .042f}, {.722f, .104f}, {.774f, .176f}});
  rib(90, .66f, {{.226f, .09f}, {.3f, .048f}, {.372f, .024f}, {.455f, .008f}, {.54f, .002f}, {.64f, .016f}, {.73f, .07f}, {.788f, .2f}});
  rib(112, .715f, {{.226f, .082f}, {.3f, .04f}, {.372f, .018f}, {.455f, .005f}, {.54f, 0}, {.65f, .01f}, {.742f, .056f}, {.8f, .216f}});
  rib(162, .757f, {{.226f, .078f}, {.3f, .036f}, {.372f, .015f}, {.455f, .003f}, {.54f, 0}, {.655f, .008f}, {.752f, .05f}, {.808f, .226f}});
  rib(240, .783f, {{.226f, .076f}, {.3f, .034f}, {.372f, .013f}, {.455f, .002f}, {.545f, 0}, {.665f, .008f}, {.766f, .05f}, {.818f, .22f}});
  rib(350, .8f, {{.226f, .074f}, {.3f, .032f}, {.372f, .012f}, {.46f, .002f}, {.555f, 0}, {.685f, .008f}, {.788f, .052f}, {.836f, .208f}});
  rib(550, .812f, {{.222f, .074f}, {.296f, .032f}, {.372f, .012f}, {.47f, .002f}, {.57f, 0}, {.71f, .008f}, {.812f, .056f}, {.858f, .204f}});
  rib(785, .818f, {{.216f, .074f}, {.292f, .032f}, {.372f, .012f}, {.475f, .002f}, {.585f, 0}, {.724f, .008f}, {.824f, .058f}, {.871f, .202f}});
  rib(1300, .812f, {{.204f, .07f}, {.286f, .03f}, {.372f, .011f}, {.475f, .002f}, {.585f, 0}, {.73f, .008f}, {.832f, .054f}, {.886f, .188f}});
  rib(1700, .808f, {{.203f, .066f}, {.284f, .028f}, {.372f, .011f}, {.475f, .002f}, {.585f, 0}, {.73f, .008f}, {.832f, .046f}, {.896f, .142f}});
  rib(2300, .812f, {{.209f, .066f}, {.284f, .028f}, {.372f, .011f}, {.475f, .002f}, {.585f, 0}, {.73f, .008f}, {.834f, .044f}, {.896f, .14f}});
  rib(2900, .816f, {{.22f, .066f}, {.29f, .028f}, {.372f, .011f}, {.475f, .002f}, {.585f, 0}, {.73f, .008f}, {.832f, .046f}, {.893f, .158f}});
  rib(3274, .816f, {{.24f, .068f}, {.304f, .03f}, {.38f, .012f}, {.48f, .002f}, {.585f, 0}, {.728f, .008f}, {.83f, .054f}, {.893f, .19f}});
  rib(3560, .804f, {{.27f, .072f}, {.326f, .032f}, {.392f, .012f}, {.485f, .002f}, {.585f, 0}, {.722f, .008f}, {.828f, .058f}, {.894f, .226f}});
  rib(3750, .79f, {{.284f, .076f}, {.338f, .034f}, {.4f, .013f}, {.49f, .002f}, {.585f, 0}, {.718f, .008f}, {.83f, .064f}, {.874f, .25f}});
  rib(3900, .776f, {{.288f, .08f}, {.344f, .036f}, {.404f, .014f}, {.492f, .002f}, {.585f, 0}, {.714f, .007f}, {.836f, .066f}, {.856f, .244f}});
  rib(4150, .742f, {{.306f, .088f}, {.362f, .04f}, {.416f, .015f}, {.496f, .002f}, {.585f, 0}, {.708f, .006f}, {.836f, .054f}, {.834f, .204f}});
  rib(4300, .712f, {{.326f, .096f}, {.378f, .046f}, {.428f, .018f}, {.5f, .003f}, {.585f, 0}, {.7f, .005f}, {.828f, .044f}, {.82f, .186f}});
  rib(4370, .692f, {{.338f, .1f}, {.388f, .048f}, {.434f, .02f}, {.503f, .004f}, {.585f, 0}, {.698f, .004f}, {.822f, .036f}, {.812f, .184f}});
  rib(4408, .668f, {{.344f, .104f}, {.392f, .05f}, {.437f, .02f}, {.505f, .004f}, {.585f, 0}, {.698f, .004f}, {.82f, .032f}, {.806f, .178f}});
  rib(4428, .622f, {{.346f, .108f}, {.394f, .052f}, {.439f, .022f}, {.506f, .005f}, {.585f, 0}, {.7f, .006f}, {.814f, .034f}, {.8f, .15f}});
  rib(4437, .56f, {{.34f, .112f}, {.39f, .054f}, {.439f, .023f}, {.507f, .005f}, {.585f, .001f}, {.696f, .01f}, {.778f, .03f}, {.796f, .1f}});
  rib(4440, .48f, {{.334f, .118f}, {.388f, .056f}, {.438f, .024f}, {.507f, .005f}, {.585f, .002f}, {.692f, .015f}, {.748f, .028f}, {.79f, .066f}});
  rib(4444, .25f, {{.318f, .126f}, {.38f, .06f}, {.436f, .026f}, {.507f, .006f}, {.585f, .003f}, {.69f, .016f}, {.742f, .028f}, {.78f, .06f}});
  rib(4445, 0, {{.312f, .128f}, {.376f, .062f}, {.436f, .026f}, {.507f, .006f}, {.585f, .003f}, {.69f, .016f}, {.742f, .028f}, {.778f, .06f}});
  c.fold = {}, c.foldFar = {};
  c.arch[0] = {.50f, .335f, 0, .05f}, c.arch[1] = {.37f, .335f, 0, .05f};
  c.post = {{{X(1555), .938f, 0}, {X(1893), 1.246f, 0}, .18f, true},
            {{X(1580), .938f, .25f}, {X(1905), 1.243f, .26f}, .18f, true},
            {{X(1690), .918f, .48f}, {X(1950), 1.234f, .46f}, .18f, true},
            {{X(1900), .9f, .652f}, {X(2045), 1.206f, .562f}, 0, false},
            {{X(2250), .896f, .668f}, {X(2280), 1.22f, .562f}, .4f, false},
            {{X(2550), .895f, .666f}, {X(2515), 1.22f, .556f}, .4f, false},
            {{X(2816), .893f, .658f}, {X(2750), 1.213f, .546f}, .4f, false},
            {{X(3180), .893f, .634f}, {X(2985), 1.196f, .528f}, .4f, false},
            {{X(3560), .898f, .574f}, {X(3258), 1.167f, .494f}, .4f, false},
            {{X(3690), .922f, .516f}, {X(3272), 1.184f, .462f}, 0, false},
            {{X(3722), .966f, .44f}, {X(3262), 1.208f, .42f}, .14f, true},
            {{X(3738), 1.008f, .22f}, {X(3252), 1.219f, .22f}, .14f, true},
            {{X(3742), 1.012f, 0}, {X(3250), 1.221f, 0}, .14f, true}};
  c.side0 = 3, c.side1 = 8;
  c.bend = {{0, 0}, {.3f, .012f}, {.6f, .017f}, {.85f, .010f}, {1, 0}};
  c.crest = {{X(1893), 1.246f}, {X(1945), 1.265f}, {X(2029), 1.282f}, {X(2176), 1.298f}, {X(2302), 1.305f}, {X(2430), 1.307f}, {X(2639), 1.3f}, {X(2807), 1.287f}, {X(2996), 1.263f}, {X(3144), 1.241f}, {X(3250), 1.221f}};
  c.round = 2.4f;
  c.bonnet = {{X(92), .712f}, {X(150), .737f}, {X(223), .762f}, {X(300), .79f}, {X(380), .815f}, {X(480), .833f}, {X(626), .852f}, {X(835), .88f}, {X(1128), .906f}, {X(1358), .92f}, {X(1500), .926f}};
  c.corner = X(100), c.bonnetRound = 2.4f;
  c.cowl = {{0, X(1500)}, {.26f, X(1520)}, {.47f, X(1610)}, {.618f, X(1700)}};
  c.deck = {{X(3752), 1.012f}, {X(3860), .966f}, {X(3986), .915f}, {X(4120), .868f}, {X(4250), .831f}, {X(4340), .804f}, {X(4385), .778f}};
  c.cornerR = X(4342), c.deckRound = 5;
  c.deckFront = {{0, X(3752)}, {.23f, X(3748)}, {.44f, X(3732)}, {.536f, X(3700)}};
  // ---- finishes ----
  const Finish black = S(0x0a0b0c, M_PLAIN, .9f), dull = S(0x141517, M_PLAIN, .7f), rubber = S(0x101113, M_PLAIN, .45f), chrome = S(0xd2d6d9, M_METAL, .10f, 0, .95f), clear = S(0xd4dade, M_PANE, .05f, 0, .02f), bowl = S(0x9a9ea2, M_METAL, .30f, 0, .6f),
               red = S(0x7c0d13, M_PLAIN, .08f), amber = S(0xb84a10, M_PLAIN, .10f), white = S(0xc8ccce, M_PLAIN, .12f);
  // ---- moving parts ----
  c.cut.push_back({C::DOOR_F, C::SIDE, q.side({{1909, 902, 0}, {1780, 886, 0}, {1705, 862, -1}, {1680, 822, -1}, {1666, 743, -1}, {1662, 316, 12}, {2740, 320, 12}, {2793, 500, -1}, {2833, 658, -1}, {2847, 757, -1}, {2846, 836, -1}, {2832, 898, 0}, {2895, 1200, 0}, {2880, 1206, 0}, {2700, 1213, -1}, {2450, 1217, -1}, {2165, 1211, -1}, {2095, 1180, -1}, {2010, 1062, 0}}), 0, {}, {}, {}, 1, 0});
  c.cut.push_back({C::BONNET, C::TOP, q.corner({{223, 0, -50, 0}, {222, 0, 150, -1}, {217, 0, 300, 0}, {236, 0, 350, -1}, {300, 0, 372, -1}, {700, 0, 405, -1}, {1100, 0, 408, -1}, {1450, 0, 380, 60}, {1560, 0, -50, 0}}), 0, {}, {}, {}, 1, 0, HOOD | TUB});
  c.cut.push_back({C::GATE, C::TOP, {}, 0, {}, {}, {}, 1, 0});
  c.cut.push_back({C::GATE, C::BACK, q.front({{-50, 508, 0}, {462, 508, 24}, {498, 560, -1}, {520, 660, -1}, {534, 740, -1}, {535, 1000, 0}, {-50, 1000, 0}}), 0, {}, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{392, 100, 0}, {389, 296, 0}, {390, 375, 0}, {399, 454, -1}, {428, 540, -1}, {476, 612, -1}, {551, 669, -1}, {649, 706, -1}, {747, 719, -1}, {850, 714, -1}, {945, 686, -1}, {1030, 632, -1}, {1088, 566, -1}, {1138, 470, -1}, {1186, 371, -1}, {1235, 266, 0}, {1300, 204, 0}, {1310, 100, 0}}), .34f, {}, {}, {}, 1, 0});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{3700, 100, 0}, {3693, 301, 0}, {3663, 396, -1}, {3624, 495, -1}, {3564, 575, -1}, {3495, 632, -1}, {3406, 661, -1}, {3268, 672, -1}, {3129, 668, -1}, {3031, 637, -1}, {2951, 568, -1}, {2902, 460, -1}, {2872, 341, 0}, {2862, 220, 0}, {2860, 100, 0}}), .34f, {}, {}, {}, 1, 0});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{390, 100, 0}, {395, 440, 0}, {560, 680, 0}, {940, 690, 0}, {1138, 470, 0}, {1260, 220, 0}, {1300, 100, 0}}), .34f, {}, {}, {}, 2, 0, 255, 2});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{3700, 100, 0}, {3640, 460, 0}, {3440, 660, 0}, {3080, 660, 0}, {2900, 460, 0}, {2860, 100, 0}}), .34f, {}, {}, {}, 2, 0, 255, 2});
  // ---- the grille: narrow above, wide below, a chrome frame round it; the blades in it are in db5Chrome() ----
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 692, 0}, {225, 686, -1}, {330, 662, 0}, {405, 624, 0}, {490, 574, 0}, {515, 552, -1}, {520, 526, -1}, {502, 478, -1}, {470, 456, -1}, {-50, 454, 0}}), .008f, chrome, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 676, 0}, {218, 671, 0}, {318, 648, 0}, {396, 610, 0}, {480, 560, 0}, {500, 542, 0}, {503, 524, 0}, {488, 486, 0}, {462, 470, 0}, {-50, 468, 0}}), -.055f, black, {}, {}, 2, 0, TUB});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 262, 0}, {200, 262, -1}, {228, 276, -1}, {228, 308, -1}, {200, 324, -1}, {-50, 324, 0}}), .004f, chrome, {}, {}, 0, 0, TUB});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 270, 0}, {196, 270, -1}, {218, 282, -1}, {218, 300, -1}, {196, 316, -1}, {-50, 316, 0}}), -.04f, black, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::CORNER_F, q.corner({{60, 205, -50, 0}, {60, 240, 500, 0}, {60, 250, 820, 0}, {380, 250, 830, 0}, {380, 100, 830, 0}, {60, 100, -50, 0}}), 0, black, {}, {}, 1, 0, TUB});
  // ---- the lamps lie back in the wings under a cover drawn out into an egg ----
  c.cut.push_back({C::LAYER, C::CORNER_F, q.corner({{247.562, 802.462, 647.538, -1}, {210.162, 769.462, 717.938, -1}, {156.262, 705.663, 767.438, -1}, {122.162, 615.462, 742.138, -1}, {89.1625, 561.562, 660.737, -1}, {113.362, 604.462, 583.737, -1}, {166.162, 681.462, 535.337, -1}, {210.162, 758.462, 566.138, -1}}), .007f, chrome, {}, {}, 1, 0});
  c.cut.push_back({C::LAMP, C::CORNER_F, q.corner({{240, 792, 648, -1}, {206, 762, 712, -1}, {157, 704, 757, -1}, {126, 622, 734, -1}, {96, 573, 660, -1}, {118, 612, 590, -1}, {166, 682, 546, -1}, {206, 752, 574, -1}}), .14f, clear, S(0x9b9fa2, M_PLAIN, .45f), S(0xc9ced1, M_PLAIN, .2f), 1, 0});
  c.cut.push_back({C::LAYER, C::CORNER_F, q.corner({{240, 792, 648, 0}, {206, 762, 712, 0}, {157, 704, 757, 0}, {126, 622, 734, 0}, {96, 573, 660, 0}, {118, 612, 590, 0}, {166, 682, 546, 0}, {206, 752, 574, 0}}), 0, S(0xa8adb0, M_PLAIN, .3f), {}, {}, 2, 0, 255, 2});
  c.headAt = {X(200), .686f, .650f};  // its round lamp is in db5Chrome()
  // ---- the vent behind the front wheel, its bar is in db5Chrome() ----
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1562, 692, -1}, {1545, 720, -1}, {1508, 732, 0}, {1282, 732, 0}, {1258, 718, -1}, {1252, 692, -1}, {1258, 666, -1}, {1282, 652, 0}, {1508, 652, 0}, {1545, 664, -1}}), -.045f, black, {}, {}, 1, 0, TUB});
  // ---- the glass in its thin bright frames ----
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1922, 903, 0}, {2796, 896, 0}, {2874, 1199, 0}, {2700, 1207, -1}, {2450, 1211, -1}, {2160, 1206, -1}, {2092, 1174, -1}, {2012, 1050, 0}}), .004f, chrome, {}, {}, 1, 0, UPPER});
  c.cut.push_back({C::PANE, C::SIDE, q.side({{1958, 917, 0}, {2782, 911, 0}, {2853, 1184, 0}, {2700, 1191, -1}, {2450, 1195, -1}, {2166, 1189, -1}, {2110, 1162, -1}, {2032, 1052, 0}}), -.004f, {}, {}, {}, 1, 0});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{2828, 895, 0}, {3512, 900, -1}, {3538, 908, -1}, {3510, 944, -1}, {3440, 1000, -1}, {3340, 1066, -1}, {3207, 1130, -1}, {3047, 1176, -1}, {2896, 1198, 0}}), .004f, chrome, {}, {}, 1, 0, UPPER});
  c.cut.push_back({C::PANE, C::SIDE, q.side({{2846, 910, 0}, {3500, 914, 0}, {3490, 936, -1}, {3426, 987, -1}, {3330, 1048, -1}, {3200, 1111, -1}, {3045, 1157, -1}, {2908, 1178, 0}}), -.004f, {}, {}, {}, 1, 0});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1950, 912, 0}, {3516, 908, 0}, {3330, 1056, 0}, {3050, 1164, 0}, {2648, 1198, 0}, {2160, 1198, 0}}), 0, S(0x15181b, M_PLAIN, .12f), {}, {}, 2, 0, UPPER | TUB, 2});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 944, 0}, {300, 944, -1}, {500, 932, -1}, {588, 928, -1}, {616, 952, -1}, {608, 1050, -1}, {574, 1180, -1}, {540, 1222, -1}, {440, 1232, -1}, {250, 1238, -1}, {-50, 1240, 0}}), .004f, chrome, {}, {}, 1, 0, UPPER});
  c.cut.push_back({C::SCREEN, C::FRONT, q.front({{-50, 958, 0}, {300, 957, -1}, {490, 946, -1}, {572, 944, -1}, {598, 964, -1}, {590, 1050, -1}, {558, 1170, -1}, {526, 1208, -1}, {436, 1218, -1}, {250, 1224, -1}, {-50, 1226, 0}}), 0, {}, {}, {}, 1, 0, UPPER});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 950, 0}, {500, 938, 0}, {600, 950, 0}, {560, 1190, 0}, {440, 1226, 0}, {-50, 1234, 0}}), 0, S(0x15181b, M_PLAIN, .12f), {}, {}, 2, 0, UPPER, 2});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{-50, 1034, 0}, {250, 1032, -1}, {420, 1040, -1}, {478, 1066, -1}, {486, 1100, -1}, {468, 1146, -1}, {430, 1178, -1}, {300, 1202, -1}, {-50, 1208, 0}}), .004f, chrome, {}, {}, 1, 0, UPPER});
  c.cut.push_back({C::SCREEN, C::BACK, q.front({{-50, 1048, 0}, {250, 1046, -1}, {410, 1054, -1}, {460, 1076, -1}, {466, 1102, -1}, {450, 1138, -1}, {418, 1164, -1}, {294, 1187, -1}, {-50, 1193, 0}}), 0, {}, {}, {}, 1, 0, UPPER});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{-50, 1042, 0}, {430, 1046, 0}, {476, 1100, 0}, {420, 1170, 0}, {-50, 1200, 0}}), 0, S(0x15181b, M_PLAIN, .12f), {}, {}, 2, 0, UPPER, 2});
  // ---- the back: three round lamps one over the other in a chrome shield ----
  c.cut.push_back({C::LAYER, C::BACK, q.front({{588, 792, -1}, {602, 810, -1}, {630, 815, -1}, {658, 810, -1}, {672, 792, -1}, {676, 690, -1}, {672, 580, -1}, {656, 556, -1}, {630, 550, -1}, {604, 558, -1}, {590, 584, -1}, {584, 690, -1}}), .006f, chrome, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{668, 779, -1}, {656.87, 805.87, -1}, {630, 817, -1}, {603.13, 805.87, -1}, {592, 779, -1}, {603.13, 752.13, -1}, {630, 741, -1}, {656.87, 752.13, -1}}), .012f, amber, {}, {}, 1, 0, TUB, 1});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{668, 693, -1}, {656.87, 719.87, -1}, {630, 731, -1}, {603.13, 719.87, -1}, {592, 693, -1}, {603.13, 666.13, -1}, {630, 655, -1}, {656.87, 666.13, -1}}), .012f, red, {}, {}, 1, 0, TUB, 1});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{668, 607, -1}, {656.87, 633.87, -1}, {630, 645, -1}, {603.13, 633.87, -1}, {592, 607, -1}, {603.13, 580.13, -1}, {630, 569, -1}, {656.87, 580.13, -1}}), .012f, white, {}, {}, 1, 0, TUB, 1});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{590, 560, 0}, {670, 560, 0}, {674, 820, 0}, {590, 820, 0}}), 0, red, {}, {}, 2, 0, TUB, 2});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{-50, 200, 0}, {700, 200, 0}, {700, 372, 0}, {500, 352, 0}, {-50, 345, 0}}), 0, black, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::TOP, q.corner({{1300, 0, -50, 0}, {1300, 0, 900, 0}, {2100, 0, 900, 0}, {2100, 0, -50, 0}}), 0, S(0xffffff, M_CARPAINT, .32f), {}, {}, 2, 0, CarKit::COWL});  // it is metal up to the glass
  // the flap of the tank in both sails, the seams of the sill
  c.cut.push_back({C::SEAM, C::TOP, q.corner({{3680, 0, 453, 14}, {3544, 0, 494, 14}, {3580, 0, 555, 14}, {3706, 0, 517, 14}}), 0, {}, {}, {}, 0, 0, UPPER | TUB});
  c.tailAt = {X(4430), .693f, .63f};
  // ---- fitted to it ----
  c.mirror = {X(1712), .960f, .700f}, c.mirrorHalf = {.075f, .050f, .055f}, c.mirrorF = chrome, c.mirrorArm = .32f;
  c.plateF = {.375f, .060f}, c.plateR = {.628f, .014f}, c.plateOnR = VP_TRUNK;
  c.badgeF = {.735f, .002f}, c.badge = {.040f, .012f};
  c.aerial = {0, 0, 2};
  c.pipes = {};
  c.tuck = .008f;
  c.dish = {};
  C::Rim wire;  // wire wheels: a deep chrome bowl, two layers of thin spokes that cross, a hub with a nut that has two ears
  wire.rim = .605f, wire.kind = C::Rim::SPOKES, wire.n = 18, wire.in = wire.out = .10f, wire.dome = .02f, wire.nuts = 0, wire.f = S(0xc4c8cb, M_METAL, .22f, 0, .85f), wire.cap = S(0xd2d6d9, M_METAL, .10f, 0, .95f), wire.capR = .16f;
  wire.face = [](Mesh &o, float rr, float h) {
    Pen k(&o);
    k.hy = 0;
    const vec3 z{0, 0, 1};
    const Finish shine = S(0xd2d6d9, M_METAL, .14f, 0, .92f), spoke = S(0xc8cccf, M_METAL, .25f, 0, .85f);
    k.m.st = S(0x08090a, M_PLAIN, .9f);
    k.turn({0, 0, 0}, z, {{rr * .90f, -h * .02f}, {.001f, -h * .02f}}, 20);
    k.m.st = shine;
    k.turn({0, 0, 0}, z, {{rr - .003f, h * .90f}, {rr * .955f, h * .86f}, {rr * .925f, h * .58f}, {rr * .885f, h * .50f}, {rr * .87f, 0}}, 32);
    auto wires = [&](int n, float r0, float z0, float r1, float z1, float lean, float w) {
      k.m.st = spoke;
      for (int i = 0; i < n; i++) {
        const float a = TAU * i / n, b = a + (i & 1 ? lean : -lean);
        const vec3 p{cosf(a) * rr * r0, sinf(a) * rr * r0, h * z0}, q{cosf(b) * rr * r1, sinf(b) * rr * r1, h * z1}, d = norm(q - p), t = norm(cross(z, d)) * w;
        k.m.quad(p - t, q - t, q + t, p + t);
      }
    };
    wires(36, .20f, .30f, .885f, .30f, .42f, .0016f), wires(32, .19f, .74f, .905f, .54f, .34f, .0019f);
    k.m.st = shine;
    k.turn({0, 0, 0}, z, {{rr * .27f, 0}, {rr * .235f, h * .30f}, {rr * .22f, h * .70f}, {rr * .235f, h * .78f}, {rr * .20f, h * .84f}, {rr * .165f, h * .86f}, {rr * .155f, h * 1.10f}, {rr * .12f, h * 1.17f}, {.001f, h * 1.19f}}, 20);
    for (float s : {-1.f, 1.f}) {  // its ears
      const vec3 a{s * rr * .10f, 0, h * 1.02f}, b{s * rr * .37f, s * rr * .05f, h * 1.16f};
      k.bar(a, b, .017f, .005f, {0, 1, 0});
    }
  };
  c.rims = {wire};
  c.more = [](CarKit &kit, CarModel &o, int lod, Mesh *all) {
    db5Chrome(kit, o, lod, all);
    if (!lod && !all) db5Inside(kit, o);
    for (auto &v : o.guts.v)  // the box under the bonnet is square, this nose is round: its corners stood out beside the grille
      if (vec3 p, n; v.p.x > 1.5f && kit.find(C::FRONT, fabsf(v.p.z), v.p.y, p, n)) v.p.x = std::min(v.p.x, p.x - .06f);
  };
  c.paints = {0xb9bdbb, 0xb9bdbb, 0xb9bdbb, 0x1d3a2a, 0x141a2e, 0x5a1016, 0x8a917c, 0xe9dfa4};
  c.engine = C::AHEAD, c.cylinders = 6;
  // ---- inside ----
  auto &i = c.cabin;
  i.helm = {.225f, .860f, -.350f}, i.helmR = .205f, i.helmTilt = .30f, i.spokes = 1;
  i.floor = .235f, i.firewall = .72f;
  i.dash = {{.58f, .868f}, {.50f, .882f}, {.43f, .884f}, {.385f, .872f}, {.375f, .84f}, {.38f, .80f}, {.39f, .72f}, {.42f, .64f}, {.52f, .54f}};
  i.brow = 2;
  i.belt = .88f;
  i.rear = {-.40f, 0, 0};  // two small seats of its own between the wheels
  i.heads = false;
  i.shelf = .80f, i.shelfX0 = -1.40f, i.shelfX1 = -1.02f;
  i.dials = i.radio = i.vents = false, i.lever = C::Cabin::NO_LEVER;  // it has its own, see db5Inside()
  i.dashF = S(0x141414, M_PLAIN, .55f), i.dashLow = S(0x17181a, M_PLAIN, .6f), i.seat = S(0x4e1a17, M_PLAIN, .5f), i.seatMid = S(0x561d1a, M_PLAIN, .5f), i.door = S(0x4e1a17, M_PLAIN, .55f), i.pillar = S(0xbcb4a2, M_CLOTH, .9f), i.roof = S(0xbcb4a2, M_CLOTH, .95f), i.carpet = S(0x351413, M_CLOTH, .95f);
  return c;
}
// Everything of bright metal that stands off its skin: bumpers with their horns, the blades of the grille, bars and handles, the caps of the lamps; and the two pipes on its left
static void db5Chrome(CarKit &kit, CarModel &o, int lod, Mesh *all) {
  typedef CarShape C;
  const Finish chrome = S(0xd2d6d9, M_METAL, .10f, 0, .95f), black = S(0x0a0b0c, M_PLAIN, .9f);
  auto X = [](float a) { return C::Mm{4420}.x(a); };
  struct Row {
    float a, h, z, up, d;  // a place on its outer face, half its height, how thick it is
  };
  static const std::vector<Row> F = {{88, 403, 0, 24, 26}, {87, 403, 250, 24, 26}, {82, 403, 420, 25, 26}, {76, 401, 540, 32, 34}, {82, 396, 640, 40, 44}, {112, 389, 726, 42, 50}, {172, 383, 788, 39, 46}, {252, 380, 816, 32, 36}, {318, 378, 822, 22, 24}, {350, 377, 814, 5, 8}},
                                R = {{4484, 412, 0, 38, 30}, {4484, 412, 250, 38, 30}, {4488, 412, 450, 38, 32}, {4506, 412, 580, 40, 44}, {4517, 412, 645, 40, 50}, {4494, 411, 712, 42, 56}, {4420, 410, 762, 42, 56}, {4280, 408, 794, 40, 46}, {4100, 406, 806, 34, 30}, {3965, 404, 808, 22, 20}, {3925, 404, 798, 5, 8}};
  for (int e = 0; e < 2; e++) {
    const auto &P = e ? R : F;
    Pen k(all ? all : &o.part[e ? VP_BUMP_R : VP_BUMP_F]);
    k.hy = .40f;
    k.m.st = chrome;
    const int n = (int)P.size();
    Cuts U, V = lod == 2 ? Cuts{-1, 1} : lod ? Cuts{-1, 0, 1} : Cuts{-1.35f, -1, -.6f, -.2f, .2f, .6f, 1, 1.35f};
    for (int i = 1 - n; i < n; i++)
      if (!lod || i % (lod == 2 ? 4 : 3) == 0 || abs(i) == n - 1) U.push_back((float)i);
    if (!lod)
      for (int i = n - 2; i > 1; i--) U.push_back(i + .5f), U.push_back(-i - .5f);
    std::sort(U.begin(), U.end());
    k.grid(U, V, [&](float u, float v) {
      const float s = u < 0 ? -1.f : 1.f, q = std::min(fabsf(u), n - 1.001f);
      std::vector<vec3> line, size;
      for (auto &r : P) line.push_back({X(r.a), r.h * .001f, r.z * .001f}), size.push_back({r.up * .001f, r.d * .001f, 0});
      const vec3 p = CarKit::curve(line, q), t = CarKit::curve(line, std::min(q + .05f, n - 1.f)) - CarKit::curve(line, std::max(0.f, q - .05f)), w = CarKit::curve(size, q);
      vec3 out = norm(vec3{t.z, 0, -t.x});
      if (dot(out, vec3{e ? -1.f : 1.f, 0, .8f}) < 0) out = -out;
      const float a = v * 1.35f, y = lod ? v : sinf(a) / sinf(1.35f), b = lod ? 1 - fabsf(v) : cosf(a);
      const vec3 g = p + vec3{0, y * w.x, 0} + out * (w.y * (b - 1));
      return vec3{g.x, g.y, g.z * s};
    });
    if (lod == 2) continue;
    for (float s : {-1.f, 1.f}) {  // the horns
      const vec3 a{X(e ? 4478 : 92), e ? .455f : .425f, (e ? .470f : .478f) * s};
      if (lod) {
        k.m.bbox(a - vec3{.03f, .10f, .025f}, a + vec3{.03f, .10f, .025f});
        continue;
      }
      const float d = e ? -1.f : 1.f;
      k.hy = a.y;
      k.grid(lin(-1, 1, 10), lin(-1.7f, 1.7f, 8), [&](float t, float b) {
        const float q = powf(std::max(0.f, 1 - t * t), .42f), wide = lerp(.013f, .031f, q) * (q > 0 ? 1 : 0);
        return a + vec3{d * (-.030f + (.034f + .036f * q) * cosf(b)), t * .112f, sinf(b) * wide};
      });
      if (e) {  // the round red reflectors
        k.m.st = S(0xb01218, M_PLAIN, .15f);
        k.m.cyl({X(4508), .412f, .646f * s}, {X(4522), .412f, .646f * s}, .020f, .019f, 16);
        k.m.st = chrome;
      }
    }
  }
  if (lod == 2) return;
  Mesh &to = all ? *all : o.body;
  Pen k(&to);
  MB &m = k.m;
  auto face = [&](C::From from, float z, float h, float off) {  // a place on the skin, seen from in front or behind; off: outwards
    vec3 p{0, 0, 0}, n{0, 0, 1};
    kit.find(from, fabsf(z), h, p, n);
    return vec3{p.x + (from == C::FRONT ? off : -off), h, z};
  };
  auto wide = [](float h) {  // half the opening of the grille at a height
    static const vec2 W[] = {{.468f, .466f}, {.486f, .486f}, {.524f, .502f}, {.560f, .478f}, {.610f, .394f}, {.648f, .316f}, {.671f, .214f}};
    for (int i = 0; i < 6; i++)
      if (h < W[i + 1].x) return lerp(W[i].y, W[i + 1].y, clampf((h - W[i].x) / (W[i + 1].x - W[i].x), 0, 1));
    return .2f;
  };
  m.st = chrome;
  const int rows = lod ? 5 : 11;
  for (int i = 0; i < rows; i++) {  // blades that lie across: a bright front edge, a face that falls inwards
    const float h = lerp(.480f, .662f, i / (rows - 1.f)), w = wide(h) - .002f, t = lod ? .008f : .0042f;
    const int n = lod ? 2 : 8;
    for (int j = 0; j < n; j++) {
      const float z0 = lerp(-w, w, (float)j / n), z1 = lerp(-w, w, (j + 1.f) / n);
      const vec3 a = face(C::FRONT, z0, h, -.012f), b = face(C::FRONT, z1, h, -.012f), y{0, t, 0}, in{-.026f, .002f, 0};
      m.quad(b - y, a - y, a + y, b + y);
      if (!lod) m.quad(b + y, a + y, a + y + in, b + y + in);
    }
  }
  if (!lod)
    for (int i = -3; i < 4; i++) {
      const float z = i * .137f;
      float top = .672f;
      while (top > .50f && wide(top) < fabsf(z) + .006f) top -= .004f;
      for (int j = 0; j < 4; j++) {
        const float h0 = lerp(.470f, top, j / 4.f), h1 = lerp(.470f, top, (j + 1) / 4.f);
        const vec3 a = face(C::FRONT, z, h0, -.017f), b = face(C::FRONT, z, h1, -.017f), q{0, 0, .0022f};
        m.quad(a + q, a - q, b - q, b + q);
      }
    }
  // the scoop on the bonnet: a flat hood with its mouth in front that runs out in it
  {
    Mesh &hood = all ? *all : o.part[VP_HOOD];
    Pen s(&hood);
    s.hy = .5f;
    s.m.st = S(0xffffff, M_CARPAINT, .32f);
    auto low = [&](float a, float z) {
      vec3 p{X(a), .85f, z}, n;
      kit.find(C::TOP, X(a), fabsf(z), p, n);
      return p.y;
    };
    auto up = [&](float a, float z) {  // how high it stands over the bonnet
      const float t = clampf((a - 362) / 760, 0, 1), e = powf(std::max(0.f, 1 - powf(fabsf(z) / lerp(.215f, .150f, t), 4)), .8f);
      return .044f * (1 - t) * (1 - t) * (1 + t) * e;
    };
    auto at = [&](float a, float z, float over = 0) { return vec3{X(a), low(a, z) + std::max(over, up(a, z)), z}; };
    const Cuts A = lod ? Cuts{366, 700, 1122} : Cuts{366, 420, 500, 600, 720, 860, 1000, 1122}, Z = lod ? Cuts{-1, -.6f, .6f, 1} : Cuts{-1, -.96f, -.88f, -.75f, -.5f, -.2f, .2f, .5f, .75f, .88f, .96f, 1};
    s.grid(A, Z, [&](float a, float z) { return at(a, z * lerp(.214f, .150f, clampf((a - 362) / 760, 0, 1)), .0008f) + vec3{0, .0008f, 0}; });
    s.m.st = black;
    for (size_t i = 0; i + 1 < Z.size(); i++) {  // its dark mouth, a finger deep
      const float z0 = Z[i] * .206f, z1 = Z[i + 1] * .206f, b = lod ? 368 : 392;
      const vec3 a0{X(b), low(b, z0), z0}, a1{X(b), low(b, z1), z1};
      s.m.quad(a1, a0, a0 + vec3{0, up(b, z0) + .001f, 0}, a1 + vec3{0, up(b, z1) + .001f, 0});
      if (!lod) s.m.quad(vec3{X(364), low(364, z1) + .0012f, z1}, vec3{X(364), low(364, z0) + .0012f, z0}, a0 + vec3{0, .0012f, 0}, a1 + vec3{0, .0012f, 0});
    }
  }
  if (!lod) {  // thin bright wipers that lie down at the foot of the glass, both the same way
    const float arm[2][6] = {{-.300f, .938f, -.262f, .958f, .130f, .972f}, {.170f, .938f, .208f, .957f, .575f, .985f}};
    for (auto &a : arm) {
      const auto bl = kit.run(C::FRONT, {a[2], a[3]}, {a[4], a[5]}, 5, .012f), rb = kit.run(C::FRONT, {a[2], a[3]}, {a[4], a[5]}, 5, .004f);
      vec3 p, n;
      if (bl.size() < 3 || rb.size() != bl.size() || !kit.mirrored(C::FRONT, a[0], a[1], p, n)) continue;
      Pen q(all ? all : &o.body);
      for (size_t i = 0; i + 1 < bl.size(); i++) {
        q.m.st = chrome, q.bar(bl[i], bl[i + 1], .0035f, .003f, n);
        q.m.st = black, q.bar(rb[i], rb[i + 1], .002f, .005f, n);
      }
      q.m.st = chrome;
      q.bar(p + n * .014f, bl[bl.size() / 2] + n * .006f, .006f, .004f, n);
      q.m.cyl(p - n * .01f, p + n * .020f, .013f, .010f, 8);
    }
  }
  const int seg = lod ? 5 : 14;
  for (float s : {-1.f, 1.f}) {
    // the lamps for turning under the big ones; what burns is the same cap a hair larger
    const vec3 g = face(C::FRONT, .652f * s, .511f, 0), ax = norm(vec3{1, .02f, .22f * s});
    m.st = chrome;
    k.turn(g - ax * .02f, ax, {{.040f, 0}, {.040f, .034f}, {.034f, .040f}}, seg);
    if (!lod) {  // the round lamp stands upright behind its cover: a chrome ring, the reflector, a glass that swells out
      Pen e(all ? all : &o.part[s > 0 ? VP_LAMP_R : VP_LAMP_L]);
      const vec3 at{X(222), .684f, .648f * s}, f{1, 0, 0};
      e.m.st = chrome;
      e.turn(at, f, {{.090f, -.02f}, {.090f, .006f}, {.082f, .008f}, {.080f, .002f}}, 28);
      e.m.st = S(0xb4babe, M_METAL, .22f, 0, .75f);
      e.turn(at, f, {{.081f, .002f}, {.066f, -.012f}, {.030f, -.030f}, {.001f, -.032f}}, 28);
      e.m.st = S(0xf2f0e6, M_PLAIN, .1f, .05f);
      e.m.ball(at - f * .014f, {.012f, .013f, .013f}, 8, 6);
      e.m.st = S(0xdfe4e6, M_PLAIN, .12f);
      for (int i = -4; i < 5; i++) e.m.box(at + vec3{.003f, 0, i * .0165f}, {.0008f, sqrtf(.079f * .079f - i * i * .000272f), .0012f});
    }
    auto cap = [&](Pen &p, vec3 at, vec3 n, float r, float out, float more) { p.turn(at, n, {{r + more, -.004f}, {r * .96f + more, out * .45f + more}, {r * .66f + more, out * .82f + more}, {.001f, out + more}}, seg); };
    m.st = S(0xc05010, M_PLAIN, .12f);
    cap(k, g + ax * .016f, ax, .034f, .026f, 0);
    // three behind
    static const unsigned col[3] = {0xb84a10, 0x7c0d13, 0xc8ccce};
    const float hs[3] = {.779f, .693f, .607f};
    const vec3 back = norm(vec3{-1, .03f, .10f * s});
    for (int i = 0; i < 3 && !lod; i++) {
      const vec3 p = face(C::BACK, .630f * s, hs[i], .012f);
      m.st = chrome;
      k.turn(p - back * .008f, back, {{.043f, 0}, {.043f, .014f}, {.038f, .017f}}, 18);
      m.st = S(col[i], M_PLAIN, .10f);
      cap(k, p, back, .038f, .036f, 0);
      m.st = S(col[i], M_PLAIN, .35f);
      k.turn(p + back * .037f, back, {{.012f, -.006f}, {.012f, .003f}, {.001f, .004f}}, 10);
    }
    if (!lod && !all) {
      auto burn = [&](int l, vec3 p, vec3 n, float r, float out, unsigned c, float e) {
        Pen b(&o.lit[l]);
        b.m.st = S(c, M_GLOW, .5f, e);
        cap(b, p, n, r, out, .0012f);
      };
      burn(s > 0 ? LT_IND_R : LT_IND_L, g + ax * .016f, ax, .034f, .026f, 0xff9a1e, .30f), burn(s > 0 ? LT_IND_R : LT_IND_L, face(C::BACK, .630f * s, hs[0], .012f), back, .038f, .036f, 0xff9a1e, .30f);
      {
        Pen b(&o.lit[s > 0 ? LT_HEAD_R : LT_HEAD_L]);
        b.m.st = S(0xfff3dc, M_GLOW, .5f, .42f);
        b.turn({X(218), .684f, .648f * s}, {1, 0, 0}, {{.079f, 0}, {.050f, .003f}, {.001f, .004f}}, 24);
      }
      burn(LT_TAIL, face(C::BACK, .630f * s, hs[1], .012f), back, .038f, .036f, 0xb01216, .05f), burn(LT_BRAKE, face(C::BACK, .630f * s, hs[1], .0125f), back, .038f, .036f, 0xff2214, .30f), burn(LT_REV, face(C::BACK, .630f * s, hs[2], .012f), back, .038f, .036f, 0xf4f8ff, .25f);
    }
    // the bar across the vent in the wing, the handle of the door
    auto flank = [&](float a, float h, float off) {
      vec3 p{X(a), h * .001f, .8f}, n{0, 0, 1};
      kit.find(C::SIDE, X(a), h * .001f, p, n);
      return vec3{p.x, p.y, (p.z + off) * s};
    };
    m.st = chrome;
    k.bar(flank(1226, 685, .006f), flank(1626, 687, .006f), .005f, lod ? .012f : .007f);
    if (lod) {
      const vec3 a = flank(2750, 791, .02f);
      if (all || true) m.box(a, {.09f, .010f, .010f});
      continue;
    }
    k.bar(flank(1470, 686, .008f), flank(1610, 687, .008f), .008f, .011f);
    Mesh &door = o.part[s > 0 ? VP_DOOR_FR : VP_DOOR_FL];
    Pen d(&door);
    d.m.st = chrome;
    d.m.cyl(flank(2836, 790, -.004f), flank(2836, 790, .030f), .017f, .015f, 14);
    d.bar(flank(2850, 791, .026f), flank(2740, 791, .034f), .006f, .010f), d.bar(flank(2740, 791, .034f), flank(2645, 793, .024f), .005f, .007f);
    d.m.cyl(flank(2665, 792, 0), flank(2665, 792, .024f), .008f, .008f, 8);
    // the small sign of steel low on the wing, the rail under the windows
    m.st = S(0x8d9194, M_METAL, .3f, 0, .7f);
    k.bar(flank(1600, 372, .001f), flank(1612, 306, .001f), .002f, .013f);
  }
  if (lod) return;
  // on the lid: the flat arch one lifts it by, over a plate in a bright frame; a small lock in the middle
  Pen t(&o.part[VP_TRUNK]);
  t.m.st = chrome;
  t.m.X = kit.place(C::BACK, 0, .738f, .014f);
  t.m.roundBox({0, 0, 0}, {.168f, .017f, .018f}, .014f);
  t.m.roundBox({0, .012f, -.006f}, {.140f, .016f, .012f}, .010f);
  t.m.X = kit.place(C::BACK, 0, .628f, .006f);
  t.m.roundBox({0, 0, 0}, {.278f, .073f, .008f}, .012f);
  t.m.X = mat4();
  const vec3 l = face(C::BACK, 0, .480f, 0);
  m.st = chrome;
  m.cyl(l, l - vec3{.008f, 0, 0}, .016f, .014f, 14);
  // both pipes on the left, one beside the other
  for (float z : {-.505f, -.402f}) {
    const vec3 p{X(4400), .322f, z}, a = norm(vec3{-1, .10f, 0});
    m.st = chrome;
    k.turn(p, a, {{.044f, -.16f}, {.046f, .060f}, {.050f, .068f}, {.045f, .074f}, {.040f, .066f}, {.040f, -.03f}}, 18);
    m.st = black;
    k.turn(p, a, {{.040f, -.02f}, {.001f, -.02f}}, 14);
    m.st = S(0x3a3c3e, M_METAL, .5f, 0, .5f);
    m.cyl(p - a * .16f, p - a * .55f - vec3{0, .03f, 0}, .036f, .036f, 10);
  }
}
// Inside: a wide black hood over two big dials, small ones round them, a round clock in the middle, a lever that stands in a bag of leather on the tunnel
static void db5Inside(CarKit &kit, CarModel &o) {
  Pen d(&o.body);
  MB &m = d.m;
  const auto &C = kit.c.cabin;
  const Finish skin = C.dashF, blk = S(0x0e0f10, M_PLAIN, .4f), knob = S(0x141516, M_PLAIN, .3f), bright = S(0xc4c8cb, M_METAL, .15f, 0, .9f), mark = S(0xdcded8, M_PLAIN, .4f, .06f);
  const float zs = kit.s.seat.z, x = .352f;
  // the plate with the dials: an arch, its edge drawn towards the driver
  auto arch = [&](float a, float g) {  // a: 0 to PI over it
    const float ca = cosf(a), sa = sinf(a);
    return vec2{ca * .235f * g, -.075f + powf(std::max(0.f, sa), .62f) * .205f * g};
  };
  d.hy = .86f;
  m.st = skin;
  d.grid(lin(0, PI, 20), {0, 1, 2}, [&](float a, float v) {
    const vec2 q = arch(a, v < 1.5f ? 1.f : .93f);
    return vec3{v < .5f ? x + .14f : v < 1.5f ? x - .055f : x - .050f, .855f + q.y, zs + q.x};
  });
  m.st = blk;
  {
    const vec3 n{-1, 0, 0};
    const uint32_t v = m.vert({x, .855f, zs}, n, {0, 0});
    for (int i = 0; i <= 20; i++) {
      const vec2 q = arch(PI * i / 20, .99f);
      m.vert({x, .855f + q.y, zs + q.x}, n, {0, 0});
    }
    for (int i = 0; i < 20; i++) m.tri(v, v + 1 + i, v + 2 + i), m.tri(v, v + 2 + i, v + 1 + i);
  }
  auto dial = [&](float z, float y, float r, float at) {
    const vec3 p{at, y, z}, n{-1, 0, 0};
    m.st = bright;
    d.turn(p, n, {{r, 0}, {r, .010f}, {r * .90f, .011f}, {r * .88f, .004f}}, 24);
    m.st = S(0x060708, M_PLAIN, .2f);
    m.cyl(p, p + n * .004f, r * .9f, r * .9f, 20);
    m.st = mark;
    const int ticks = r > .035f ? 11 : 5;
    for (int i = 0; i < ticks; i++) {
      const float a = lerp(-2.2f, 2.2f, i / (ticks - 1.f));
      m.box(p + vec3{0, cosf(a), -sinf(a)} * (r * .74f) + n * .0045f, {.0004f, .0014f, .0014f});
    }
    d.bar(p + n * .005f, p + n * .005f + vec3{0, -.5f, .7f} * (r * .62f), .0005f, .0013f, n);
  };
  dial(zs - .062f, .885f, .052f, x), dial(zs + .062f, .885f, .052f, x);
  for (vec2 q : {vec2{-.160f, .850f}, vec2{-.128f, .806f}, vec2{.128f, .806f}, vec2{.160f, .850f}, vec2{0, .822f}}) dial(zs + q.x, q.y, .022f, x);
  m.st = bright;
  for (float z : {-.05f, .05f, .085f}) m.cyl({x, .795f, zs + z}, {x - .020f, .795f, zs + z}, .007f, .006f, 10);
  // the middle: a clock, switches, the heater behind a plate of chrome, the radio
  dial(0, .862f, .036f, .374f);
  m.st = blk;
  m.bbox({.374f, .640f, -.100f}, {.42f, .905f, .100f});
  m.st = bright;
  for (float z : {-.062f, .062f}) m.cyl({.374f, .862f, z}, {.352f, .862f, z}, .010f, .008f, 12);
  for (float z : {-.070f, -.030f, .030f, .070f}) m.box({.370f, .802f, z}, {.004f, .020f, .012f});
  m.roundBox({.371f, .738f, 0}, {.004f, .026f, .080f}, .003f);
  m.st = knob;
  for (float y : {.728f, .746f}) m.box({.366f, y, 0}, {.002f, .0035f, .068f});
  for (float z : {-.03f, .04f}) m.ball({.360f, .737f, z}, {.008f, .008f, .008f}, 8, 6);
  m.X = mat4();
  CarBuild::flag(m, mTrans({.3725f, .682f, 0}) * mQuat(qbasis({0, 0, 1}, {0, 1, 0})), .170f, .046f, CarSigns::radio, .04f);
  // the lid of the glove box in a bright line, its lock
  m.st = bright;
  for (float y : {.900f, .772f}) m.box({.373f, y, .40f}, {.003f, .0025f, .245f});
  for (float z : {.158f, .642f}) m.box({.373f, .836f, z}, {.003f, .064f, .0025f});
  m.cyl({.374f, .872f, .40f}, {.362f, .872f, .40f}, .012f, .011f, 14);
  // the tunnel under its carpet; on it the lever, the ashtray
  d.hy = .3f;
  m.st = C.carpet;
  d.grid({-.95f, -.2f, .10f, .30f, .60f}, {-3, -2, -1.5f, -1, 1, 1.5f, 2, 3}, [&](float px, float v) {
    const float a = fabsf(v), y = lerp(.435f, .50f, smooth(.0f, .45f, px)), hw = lerp(.105f, .150f, smooth(.1f, .6f, px)), r = .035f, t = clampf(2 - a, 0, 1);
    return vec3{px, a > 2 ? lerp(y - r, C.floor, a - 2) : y - r + r * sinf(t * PI / 2), (a > 2 ? hw + .015f * (a - 2) : hw - r * (1 - cosf(t * PI / 2))) * sgn(v)};
  });
  for (float s : {-1.f, 1.f}) {
    m.st = C.seat;
    m.roundBox({-.70f, .360f, .165f * s}, {.20f, .070f, .150f}, .045f);
    m.X = mTrans({-.955f, .590f, .165f * s}) * mQuat(qaxis({0, 0, 1}, .36f));
    m.roundBox({0, 0, 0}, {.055f, .235f, .155f}, .045f);
    m.X = mat4();
  }
  m.st = C.carpet;
  m.bbox({-1.06f, C.floor, -.33f}, {-1.00f, .79f, .33f}), m.bbox({-1.0f, C.floor - .02f, -.33f}, {-.58f, C.floor, .33f});
  for (float s : {-1.f, 1.f}) {  // over the rear wheels, and beside the feet: seen from inside only
    auto quad = [&](vec3 a, vec3 b, vec3 c, vec3 e) { s > 0 ? m.quad(a, b, c, e) : m.quad(e, c, b, a); };
    static const vec2 W[] = {{-.615f, .235f}, {-.63f, .37f}, {-.665f, .50f}, {-.72f, .61f}, {-.81f, .68f}, {-.91f, .712f}, {-1.06f, .72f}, {-1.20f, .71f}};
    d.hy = .1f;
    m.st = C.dashLow;  // dark, as its edge can be seen through the wheel opening too
    for (int i = 0; i < 7; i++) {
      const vec3 a{W[i].x, W[i].y, .333f * s}, b{W[i + 1].x, W[i + 1].y, .333f * s}, w{0, 0, .44f * s};
      quad(b, a, a + w, b + w);
      quad({b.x, C.floor, b.z}, {a.x, C.floor, a.z}, a, b);
    }
    m.st = C.door;
    quad({-1.27f, .705f, .73f * s}, {-.60f, .705f, .73f * s}, {-.60f, .79f, .70f * s}, {-1.27f, .79f, .70f * s});
    m.st = C.dashLow;
    quad({.715f, C.floor, .69f * s}, {.715f, C.floor, .60f * s}, {.715f, .80f, .60f * s}, {.715f, .80f, .69f * s});
    quad({.40f, C.floor, .69f * s}, {.76f, C.floor, .69f * s}, {.76f, .80f, .69f * s}, {.40f, .80f, .69f * s});
  }
  const vec3 g{.075f, .445f, 0};
  m.st = S(0x461715, M_PLAIN, .6f);
  d.turn(g, {0, 1, 0}, {{.072f, 0}, {.058f, .030f}, {.040f, .070f}, {.018f, .115f}, {.011f, .130f}}, 16);
  m.st = bright;
  m.cyl(g + vec3{0, .12f, 0}, g + vec3{-.020f, .235f, 0}, .006f, .0055f, 8);
  m.st = knob;
  m.cyl(g + vec3{-.018f, .225f, 0}, g + vec3{-.028f, .285f, 0}, .012f, .017f, 12);
  m.st = bright;
  m.roundBox({-.075f, .440f, 0}, {.050f, .010f, .040f}, .006f);
  m.st = knob;
  m.box({-.075f, .4505f, 0}, {.040f, .0008f, .031f});
}
#endif
