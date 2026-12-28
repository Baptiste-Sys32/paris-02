// DeLorean DMC-12 of 1981: bare brushed steel, doors that swing up, blades over the rear window. How such a file is made up: see cars_table.inc.
#ifdef KIT_CAR
KIT_CAR(VK_DELOREAN2, "DeLorean (new)", VK_DELOREAN, "A DELOREAN", 2, true, 0, .5f, deloreanShape,
        {2.135f, .505f, .95f}, .645f, .315f, .215f, 1.24f, -1.17f, .80f, 1233, 110, 57, 1.06f, .98f, .62f, .42f, 0, 2, {-.30f, .42f, -.37f}, {-.10f, 0, -1.55f}, 46000)
#else
// Six photos solved together as cameras (see HOWTO of the builder), rulers: wheelbase 2408, tyres, number plate. Mm: from the nose; the middle of the wheelbase lies where the
// older car has it, so that both drive alike.
static CarShape deloreanBody(bool time = false) {  // time: for the time machine, which has no lid with blades but an open bay there
  typedef CarShape C;
  CarShape c;
  const C::Mm q{4216};
  c.even = .26f;
  c.steel = true;
  c.swing[0] = c.swing[1] = C::GULL;
  c.engine = C::BEHIND, c.cylinders = 6;
  c.plan = q.line({{0, 0}, {3, 350}, {8, 560}, {20, 690}, {45, 774}, {112, 798}, {245, 818}, {490, 857}, {700, 877}, {868, 889}, {1130, 891}, {1600, 896}, {2140, 897}, {2673, 895}, {2964, 893}, {3277, 889}, {3500, 870}, {3722, 834}, {3966, 800}, {4080, 780}, {4130, 752}, {4154, 690}, {4164, 560}, {4171, 350}, {4175, 0}});
  // 11 lines along the car: underside, black sill or lip, the step in over it, lower edge of the steel, flank, under the black strip, over it, and four up to the bonnet, the glass or the lid.
  // At the nose the last four are the ledge under the lamps, the lamps and the brow over them; at the tail the same
  auto rib = [&](float x, float z, C::Line p) {
    for (auto &a : p) a = a * .001f;
    c.rib.push_back({{q.x(x), z * .001f}, p});
  };
  rib(0, 0, {{270, 118}, {280, 55}, {416, 68}, {433, 10}, {490, -0}, {552, -0}, {564, 4}, {570, 60}, {620, 75}, {680, 92}, {711, 200}});
  rib(2, 254, {{270, 116}, {281, 51}, {416, 66}, {432, 8}, {490, -2}, {552, -2}, {564, 1}, {570, 59}, {621, 74}, {680, 92}, {710, 200}});
  rib(4, 452, {{270, 124}, {281, 63}, {416, 77}, {432, 10}, {490, -0}, {552, -0}, {564, 3}, {570, 59}, {621, 75}, {680, 93}, {709, 203}});
  rib(8, 565, {{269, 131}, {282, 75}, {416, 85}, {431, 6}, {490, -1}, {552, -2}, {564, 1}, {571, 58}, {622, 74}, {680, 92}, {708, 205}});
  rib(14, 649, {{269, 134}, {282, 86}, {415, 93}, {430, 7}, {490, 1}, {552, -1}, {564, 3}, {571, 57}, {622, 74}, {680, 91}, {707, 207}});
  rib(23, 705, {{268, 141}, {283, 99}, {415, 105}, {430, 11}, {490, 2}, {552, 0}, {564, 4}, {572, 47}, {622, 68}, {681, 86}, {706, 212}});
  rib(30, 747, {{268, 154}, {283, 116}, {415, 121}, {429, 16}, {490, 3}, {553, 1}, {563, 5}, {572, 44}, {622, 68}, {681, 92}, {706, 227}});
  rib(54, 781, {{268, 156}, {283, 122}, {414, 127}, {429, 19}, {490, 6}, {553, 1}, {563, 5}, {573, 39}, {622, 62}, {682, 93}, {707, 239}});
  rib(94, 794, {{268, 140}, {282, 107}, {414, 113}, {428, 16}, {490, 5}, {554, 1}, {564, 5}, {589, 26}, {636, 44}, {685, 77}, {707, 236}});
  rib(135, 804, {{267, 122}, {282, 94}, {412, 101}, {427, 15}, {489, 5}, {554, 1}, {565, 4}, {603, 19}, {650, 31}, {688, 65}, {707, 219}});
  rib(163, 808, {{266, 110}, {281, 85}, {411, 93}, {426, 15}, {486, 5}, {555, 1}, {566, 4}, {609, 18}, {654, 28}, {691, 61}, {706, 191}});
  rib(219, 815, {{262, 88}, {277, 73}, {405, 81}, {425, 16}, {482, 5}, {556, 2}, {567, 4}, {623, 21}, {662, 31}, {696, 59}, {706, 123}});
  rib(275, 823, {{259, 75}, {272, 70}, {397, 78}, {413, 18}, {477, 6}, {556, 2}, {569, 4}, {630, 22}, {666, 32}, {700, 58}, {711, 113}});
  rib(331, 832, {{255, 76}, {267, 66}, {383, 72}, {397, 19}, {472, 7}, {557, 2}, {570, 4}, {632, 20}, {669, 32}, {705, 59}, {717, 122}});
  rib(429, 848, {{250, 90}, {261, 60}, {355, 60}, {370, 23}, {463, 10}, {559, 1}, {572, 4}, {637, 17}, {673, 31}, {714, 64}, {727, 134}});
  rib(555, 864, {{242, 102}, {254, 54}, {331, 54}, {345, 28}, {455, 13}, {560, 0}, {574, 2}, {640, 13}, {678, 29}, {726, 70}, {739, 144}});
  rib(738, 880, {{232, 113}, {252, 56}, {326, 54}, {339, 38}, {455, 15}, {560, -0}, {575, 0}, {640, 9}, {685, 23}, {745, 82}, {758, 150}});
  rib(949, 891, {{223, 119}, {250, 56}, {321, 53}, {334, 44}, {455, 16}, {559, 2}, {577, 3}, {642, 8}, {693, 20}, {765, 89}, {778, 152}});
  rib(1161, 891, {{217, 113}, {250, 46}, {317, 43}, {330, 39}, {455, 13}, {558, 2}, {579, 3}, {646, 7}, {701, 18}, {780, 84}, {797, 152}});
  rib(1316, 893, {{215, 111}, {250, 42}, {316, 42}, {328, 37}, {455, 13}, {561, 2}, {583, 3}, {649, 7}, {709, 23}, {779, 76}, {812, 129}});
  rib(1415, 894, {{215, 111}, {250, 40}, {315, 43}, {328, 36}, {455, 14}, {562, 1}, {586, 3}, {651, 8}, {713, 27}, {779, 72}, {797, 95}});
  rib(1514, 895, {{214, 111}, {250, 39}, {314, 45}, {327, 35}, {455, 15}, {564, 1}, {589, 2}, {653, 9}, {718, 31}, {779, 70}, {790, 88}});
  rib(1655, 896, {{214, 111}, {249, 38}, {314, 46}, {327, 33}, {455, 15}, {565, 1}, {592, 2}, {655, 9}, {722, 35}, {779, 69}, {790, 88}});
  rib(1910, 897, {{214, 112}, {249, 38}, {312, 45}, {325, 31}, {456, 14}, {567, 1}, {596, 2}, {656, 9}, {722, 40}, {779, 67}, {793, 89}});
  rib(2150, 897, {{213, 114}, {249, 40}, {310, 43}, {323, 31}, {458, 13}, {569, 1}, {599, 2}, {658, 9}, {723, 42}, {780, 67}, {797, 89}});
  rib(2404, 896, {{213, 116}, {249, 42}, {308, 42}, {321, 30}, {459, 12}, {571, 1}, {603, 2}, {659, 9}, {723, 43}, {780, 67}, {801, 89}});
  rib(2658, 895, {{212, 120}, {248, 45}, {308, 42}, {321, 30}, {460, 12}, {573, 1}, {607, 2}, {660, 8}, {723, 43}, {780, 69}, {805, 90}});
  rib(2856, 894, {{212, 123}, {248, 47}, {307, 43}, {320, 31}, {460, 13}, {576, 0}, {608, 2}, {661, 7}, {724, 43}, {781, 70}, {805, 92}});
  rib(3054, 893, {{223, 125}, {265, 47}, {318, 45}, {330, 34}, {467, 13}, {579, -0}, {608, 2}, {663, 7}, {725, 44}, {782, 72}, {805, 98}});
  rib(3251, 890, {{238, 129}, {287, 49}, {333, 49}, {343, 39}, {478, 13}, {582, -0}, {607, 2}, {665, 9}, {725, 46}, {782, 74}, {805, 107}});
  rib(3421, 879, {{257, 126}, {296, 50}, {328, 51}, {337, 40}, {486, 15}, {583, 3}, {606, 5}, {662, 11}, {725, 47}, {782, 74}, {805, 110}});
  rib(3589, 857, {{279, 116}, {303, 49}, {319, 49}, {328, 36}, {492, 14}, {584, 4}, {605, 6}, {658, 10}, {725, 46}, {782, 71}, {804, 103}});
  rib(3728, 833, {{298, 117}, {318, 47}, {329, 44}, {337, 29}, {496, 8}, {585, -0}, {604, 2}, {655, 8}, {725, 44}, {782, 75}, {803, 101}});
  rib(3840, 818, {{316, 122}, {334, 51}, {346, 44}, {353, 27}, {498, 8}, {586, -1}, {605, 1}, {657, 9}, {730, 43}, {790, 88}, {819, 118}});
  rib(3924, 807, {{329, 136}, {347, 68}, {360, 51}, {365, 28}, {499, 10}, {587, -0}, {606, 2}, {659, 13}, {733, 47}, {795, 102}, {848, 151}});
  rib(4008, 795, {{341, 172}, {364, 101}, {401, 61}, {387, 32}, {507, 10}, {589, 0}, {606, 2}, {661, 25}, {736, 61}, {801, 123}, {875, 185}});
  rib(4077, 781, {{342, 204}, {374, 127}, {435, 74}, {425, 34}, {518, 9}, {590, 0}, {606, 3}, {664, 38}, {737, 76}, {804, 140}, {884, 201}});
  rib(4115, 764, {{342, 213}, {378, 138}, {453, 83}, {446, 39}, {528, 12}, {590, 0}, {606, 4}, {667, 39}, {738, 87}, {806, 148}, {884, 210}});
  rib(4146, 719, {{342, 207}, {382, 133}, {457, 79}, {468, 31}, {536, 7}, {590, 0}, {606, 5}, {668, 45}, {738, 85}, {807, 139}, {882, 208}});
  rib(4157, 677, {{342, 198}, {385, 122}, {458, 70}, {471, 23}, {538, 10}, {590, -0}, {606, 5}, {668, 43}, {738, 76}, {809, 123}, {884, 195}});
  rib(4162, 635, {{342, 189}, {386, 111}, {459, 59}, {472, 22}, {540, 9}, {590, -5}, {606, 0}, {668, 38}, {738, 70}, {811, 105}, {884, 159}});
  rib(4163, 579, {{344, 175}, {387, 101}, {460, 48}, {474, 21}, {540, 3}, {590, -10}, {606, -5}, {668, 33}, {739, 66}, {813, 89}, {879, 96}});
  rib(4165, 537, {{345, 169}, {388, 102}, {460, 48}, {474, 19}, {541, 3}, {590, -9}, {606, -4}, {668, 34}, {739, 68}, {814, 89}, {879, 87}});
  rib(4167, 494, {{347, 165}, {390, 105}, {460, 51}, {475, 18}, {541, 4}, {590, -7}, {606, -2}, {668, 37}, {739, 69}, {815, 88}, {880, 91}});
  rib(4169, 424, {{349, 157}, {391, 110}, {461, 56}, {475, 19}, {541, 7}, {590, -2}, {606, 3}, {668, 42}, {740, 66}, {816, 86}, {880, 103}});
  rib(4172, 325, {{350, 147}, {392, 109}, {461, 55}, {476, 19}, {542, 8}, {590, -0}, {606, 5}, {668, 45}, {740, 65}, {817, 85}, {880, 103}});
  rib(4174, 169, {{350, 146}, {392, 111}, {461, 56}, {476, 19}, {542, 7}, {590, -0}, {606, 5}, {668, 45}, {740, 64}, {818, 84}, {880, 104}});
  rib(4175, 0, {{350, 150}, {392, 113}, {461, 57}, {476, 19}, {542, 7}, {590, -0}, {606, 5}, {668, 46}, {740, 65}, {818, 85}, {880, 105}});
  c.fold = {2, 3, 5, 6, 7, 9};
  c.foldFar = {2, 6};
  c.arch[0] = {.331f, .305f, .012f, .035f};
  c.arch[1] = {.366f, .303f, .014f, .035f};
  c.tuck = .026f;
  auto post = [&](vec3 f, vec3 h, float bow, bool free) { c.post.push_back({{q.x(f.x), f.y * .001f, f.z * .001f}, {q.x(h.x), h.y * .001f, h.z * .001f}, bow, free}); };
  post({1235, 822, 0}, {1985, 1112, 0}, .6f, true), post({1275, 820, 400}, {2000, 1110, 300}, .5f, true), post({1405, 797, 800}, {2022, 1098, 527}, 0, false);
  post({1700, 790, 808}, {2140, 1099, 536}, .5f, false), post({2200, 798, 808}, {2400, 1106, 540}, 1, false), post({2692, 805, 805}, {2735, 1104, 537}, 1, false), post({2870, 805, 802}, {2868, 1101, 530}, .9f, false);
  post({3040, 805, 795}, {2945, 1101, 521}, .7f, false), post({4050, 880, 583}, {3027, 1103, 501}, 0, false), post({4066, 880, 300}, {3038, 1117, 280}, .3f, false), post({4070, 880, 0}, {3042, 1121, 0}, .3f, false);
  c.side0 = 2, c.side1 = 8;
  c.bend = {{0, 0}, {.3f, .010f}, {.6f, .016f}, {.85f, .010f}, {1, 0}};
  c.crest = q.line({{1985, 1112}, {2060, 1123}, {2180, 1134}, {2350, 1140}, {2500, 1140}, {2700, 1136}, {2870, 1130}, {3042, 1121}});
  c.round = 3;
  c.bonnet = q.line({{211, 712}, {400, 737}, {650, 764}, {868, 785}, {1050, 803}, {1195, 818}});
  c.corner = q.x(226);
  c.bonnetRound = 2.4f;
  c.cowl = {{0, q.x(1195)}, {.35f, q.x(1212)}, {.56f, q.x(1256)}, {.765f, q.x(1328)}};
  // ---- finishes ----
  // cap: the moulded ends, painted silver to go with the steel; fascia: the rubber of bumpers and lips
  const Finish cap = S(0xa3a7aa, M_METAL, .42f, 0, .55f), fascia = S(0x25272a, M_PLAIN, .55f), rubber = S(0x101113, M_PLAIN, .6f), black = S(0x08090a, M_PLAIN, .9f), band = S(0x0b0c0e, M_PLAIN, .12f),
               clear = S(0xc8d2d6, M_PANE, .05f, 0, .02f), amber = S(0xe0781a, M_PANE, .10f, 0, .55f), red = S(0xb8121c, M_PANE, .10f, 0, .60f), shade = S(0x050607, M_PANE, .25f, 0, .95f);
  const int TUB = CarKit::TUB, UPPER = CarKit::UPPER, ROOF = CarKit::ROOF;
  auto top = [&](std::initializer_list<vec3> p) {  // {x, z, radius} from above
    C::Outline o;
    for (auto &a : p) o.push_back({q.x(a.x), 0, a.y * .001f, a.z > 0 ? a.z * .001f : a.z});
    return o;
  };
  // ---- moving parts ----
  c.cut.push_back({C::DOOR_F, C::SIDE, q.side({{1589, 327, 0}, {1552, 440, -1}, {1500, 591, 0}, {1460, 695, -1}, {1419, 799, 0}, {1565, 880, -1}, {1762, 976, -1}, {2008, 1086, 0}, {2036, 1100, 0}, {2036, 1300, 0}, {2822, 1300, 0}, {2826, 1095, 0}, {2822, 980, -1}, {2817, 805, -1}, {2796, 760, -1}, {2754, 706, -1},
                                               {2690, 625, -1}, {2645, 568, -1}, {2550, 455, -1}, {2432, 319, 0}}), 0, {}, {}, {}, 1, 0, TUB | UPPER});
  c.cut.push_back({C::DOOR_F, C::TOP, top({{2036, 128, 0}, {2822, 112, 0}, {2822, 900, 0}, {2036, 900, 0}}), 0, {}, {}, {}, 1, 0, ROOF});
  c.cut.push_back({C::BONNET, C::TOP, {}});
  c.press.push_back({C::TOP, q.line({{250, 618}, {600, 628}, {950, 636}, {1230, 640}}), .024f, .0040f, 1});  // the two folds of the bonnet
  if (!time) c.cut.push_back({C::GATE, C::TOP, top({{3046, -50, 0}, {3046, 492, 0}, {4040, 574, 0}, {4050, -50, 0}}), 0, {}, {}, {}, 1, 0, UPPER});
  const C::Outline cap0 = q.corner({{245, 564, 816, 0}, {238, 640, 780, 0}, {232, 696, 753, 0}, {226, 760, 700, 0}, {-60, 760, -100, 0}, {-60, 557, -100, 0}, {112, 558, 796, 0}}), cap1 = q.corner({{3966, 592, 800, 0}, {3967, 740, 745, 0}, {3972, 830, 662, -1}, {3981, 900, 590, 0}, {3985, 1000, 560, 0}, {4300, 1000, -100, 0}, {4300, 592, -100, 0}});
  c.cut.push_back({C::BUMP_F, C::CORNER_F, q.corner({{245, 564, 816, 0}, {112, 558, 796, 0}, {-60, 557, -100, 0}, {-60, 100, -100, 0}, {245, 100, 830, 0}}), 0, {}, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::BUMP_R, C::CORNER_B, q.corner({{3966, 592, 800, 0}, {4300, 592, -100, 0}, {4300, 100, -100, 0}, {3966, 100, 830, 0}}), 0, {}, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{505, 60, 0}, {506, 364, 0}, {525, 435, -1}, {570, 503, -1}, {625, 558, -1}, {700, 604, -1}, {790, 630, -1}, {868, 637, -1}, {960, 625, -1}, {1050, 588, -1}, {1115, 535, -1}, {1160, 470, -1}, {1188, 390, -1}, {1195, 325, 0}, {1198, 60, 0}}), .50f, {}, {}, {}, 2});
  c.cut.push_back({C::ARCH, C::SIDE, q.side({{2898, 60, 0}, {2899, 340, 0}, {2908, 440, -1}, {2950, 535, -1}, {3015, 604, -1}, {3110, 650, -1}, {3234, 671, -1}, {3345, 660, -1}, {3455, 625, -1}, {3545, 575, -1}, {3600, 510, -1}, {3625, 445, -1}, {3636, 393, 0}, {3640, 60, 0}}), .50f, {}, {}, {}, 2});
  // ---- the moulded ends, the black below ----
  c.cut.push_back({C::LAYER, C::CORNER_F, cap0, 0, cap, {}, {}, 0, 0, TUB});
  c.cut.push_back({C::LAYER, C::CORNER_B, cap1, 0, cap, {}, {}, 0, 0, TUB});
  c.cut.push_back({C::SEAM, C::CORNER_F, cap0, 0, {}, {}, {}, 0, 0, TUB});
  c.cut.push_back({C::SEAM, C::CORNER_B, cap1, 0, {}, {}, {}, 0, 0, TUB});
  c.cut.push_back({C::LAYER, C::CORNER_F, q.corner({{245, 564, 816, 0}, {112, 558, 796, 0}, {-60, 557, -100, 0}, {-60, 100, -100, 0}, {245, 100, 830, 0}}), 0, fascia, {}, {}, 2, 0, TUB});
  c.cut.push_back({C::LAYER, C::CORNER_B, q.corner({{3966, 591, 800, 0}, {4300, 591, -100, 0}, {4300, 100, -100, 0}, {3966, 100, 830, 0}}), 0, fascia, {}, {}, 2, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{245, 425, 0}, {506, 349, 0}, {506, 60, 0}, {245, 60, 0}}), .002f, fascia, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1194, 330, 0}, {1589, 327, 0}, {2432, 320, 0}, {2905, 320, 0}, {2905, 60, 0}, {1194, 60, 0}}), .003f, fascia, {}, {}, 1, 0, TUB});
  if (!time) c.cut.push_back({C::LAYER, C::SIDE, q.side({{1150, 325, 0}, {2950, 320, 0}, {2950, 60, 0}, {1150, 60, 0}}), 0, fascia, {}, {}, 2, 0, TUB, 2});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{3560, 330, 0}, {3640, 326, 0}, {3966, 374, 0}, {3966, 60, 0}, {3560, 60, 0}}), .002f, fascia, {}, {}, 1, 0, TUB});
  // ---- the lid with its blades: a black well with the rear window under it; what stands in it see deloreanBlades() ----
  if (time) {
    c.cut.push_back({C::LAYER, C::TOP, top({{3085, -50, 0}, {3085, 458, 0}, {4000, 548, 0}, {4000, -50, 0}}), -.045f, S(0x141618, M_PLAIN, .8f), {}, {}, 1, 0, UPPER});
  } else {
    const Finish lid = S(0x74787c, M_METAL, .42f, 0, .55f);
    c.cut.push_back({C::LAYER, C::TOP, top({{3049, -50, 0}, {3049, 489, 0}, {4037, 571, 0}, {4037, -50, 0}}), 0, lid, {}, {}, 1, 0, UPPER});
    c.cut.push_back({C::LAYER, C::TOP, top({{3110, -50, 0}, {3110, 452, 20}, {3880, 520, 20}, {3880, -50, 0}}), -.040f, black, {}, {}, 1, 0, UPPER});
    c.cut.push_back({C::SCREEN, C::TOP, top({{3130, -50, 0}, {3130, 440, 20}, {3690, 492, 20}, {3690, -50, 0}}), .040f, {}, {}, {}, 0, 0, UPPER});
    c.cut.push_back({C::LAYER, C::TOP, top({{3895, 22, 0}, {3895, 468, 0}, {3962, 500, 0}, {3962, 22, 0}}), -.012f, black, {}, {}, 0, 0, UPPER});
    c.cut.push_back({C::LAYER, C::TOP, top({{4010, -50, 0}, {4010, 548, 0}, {4037, 560, 0}, {4037, -50, 0}}), -.016f, black, {}, {}, 1, 0, UPPER});
  }
  // ---- windscreen: a black edge, the glass ----
  c.cut.push_back({C::LAYER, C::FRONT, C::front({{-.05f, .790f, 0}, {.40f, .800f, 0}, {.792f, .812f, 0}, {.700f, .905f, -1}, {.610f, 1.010f, -1}, {.533f, 1.091f, .01f}, {.30f, 1.104f, -1}, {-.05f, 1.106f, 0}}), 0, band, {}, {}, 2, 0, UPPER});
  c.cut.push_back({C::SCREEN, C::FRONT, C::front({{-.05f, .820f, 0}, {.40f, .822f, 0}, {.745f, .832f, .02f}, {.665f, .915f, -1}, {.580f, 1.012f, -1}, {.507f, 1.082f, .02f}, {.30f, 1.090f, -1}, {-.05f, 1.092f, 0}}), 0, {}, {}, {}, 1, 0, UPPER});
  // ---- side windows ----
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1569, 803, 0}, {1592, 833, 10}, {1690, 884, -1}, {1817, 934, -1}, {1963, 1007, -1}, {2085, 1066, 30}, {2300, 1078, -1}, {2560, 1081, -1}, {2726, 1079, 26}, {2738, 1040, -1}, {2727, 945, -1}, {2705, 838, -1}, {2690, 816, 24}, {2250, 808, 0}}), -.002f, band, {}, {}, 1});
  c.cut.push_back({C::PANE, C::SIDE, q.side({{1590, 809, 0}, {1604, 830, 6}, {1693, 873, -1}, {1820, 922, -1}, {1966, 995, -1}, {2090, 1055, 26}, {2300, 1067, -1}, {2560, 1070, -1}, {2716, 1068, 22}, {2727, 1035, -1}, {2716, 945, -1}, {2695, 842, -1}, {2682, 824, 18}, {2250, 815, 0}}), -.005f, {}, {}, {}, 1});
  if (!time) c.cut.push_back({C::LAYER, C::SIDE, q.side({{1930, 806, 0}, {1960, 822, 6}, {2030, 866, -1}, {2160, 929, -1}, {2200, 938, 14}, {2445, 936, 12}, {2476, 916, 12}, {2536, 810, 0}}), -.002f, band, {}, {}, 1});  // the frame of the small pane that opens
  if (!time) c.cut.push_back({C::PANE, C::SIDE, q.side({{1957, 816, 4}, {2034, 856, -1}, {2163, 918, -1}, {2205, 926, 10}, {2442, 924, 8}, {2466, 909, 8}, {2518, 817, 4}}), -.005f, {}, {}, {}, 1});
  if (!time) c.cut.push_back({C::LAYER, C::SIDE, q.side({{2866, 1075, 5}, {2928, 1073, 5}, {2948, 820, 5}, {2866, 818, 5}}), -.020f, black, {}, {}, 1});  // the slot in the pillar behind the door
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{3015, 1048, 14}, {3034, 1060, 14}, {3400, 996, 0}, {3728, 931, 0}, {3785, 906, 0}, {3820, 886, 16}, {3836, 860, -1}, {3830, 830, -1}, {3806, 814, 16}, {3380, 816, 0}, {3040, 817, 22}, {3014, 840, -1}, {3006, 940, -1}}), -.002f, band, {}, {}, 1});
  c.cut.push_back({C::PANE, C::SIDE, q.side({{3024, 1044, 10}, {3036, 1051, 10}, {3400, 987, 0}, {3712, 926, 0}, {3728, 890, -1}, {3738, 822, 0}, {3380, 824, 0}, {3046, 825, 20}, {3023, 845, -1}, {3015, 940, -1}}), -.004f, {}, {}, {}, 1});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{3738, 922, 0}, {3785, 899, 0}, {3815, 880, 14}, {3828, 858, -1}, {3822, 832, -1}, {3803, 821, 14}, {3754, 822, 0}, {3748, 870, -1}}), -.018f, black, {}, {}, 0});  // the short upright slots behind it
  for (int i = 0; i < 4; i++) {  // and the bright fins between them
    const float a = 3752.f + i * 19, h = 912 - i * 11.f;
    const C::Line l = q.line({{a, h}, {a + 13, h - 40}, {a + 6 - i * 2, 826}});
    for (int k = 0; k < 2; k++) c.bar.push_back({C::SIDE, l[k], l[k + 1], .0028f, -.002f, S(0xb0b5b8, M_METAL, .30f, 0, .8f)});
  }
  {  // from far off the windows are dark fields
    const Finish dark = S(0x10161a, M_METAL, .07f, 0, .30f);
    c.cut.push_back({C::LAYER, C::SIDE, q.side({{1560, 806, 0}, {2090, 1062, 0}, {2722, 1076, 0}, {2700, 816, 0}}), 0, dark, {}, {}, 2, 0, 255, 2});
    c.cut.push_back({C::LAYER, C::SIDE, q.side({{2866, 1074, 0}, {2960, 1066, 0}, {3820, 890, 0}, {3806, 816, 0}, {2866, 818, 0}}), 0, dark, {}, {}, 2, 0, 255, 2});
  }
  // ---- the nose ----
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 574, 0}, {750, 576, 6}, {738, 620, 0}, {714, 676, 8}, {600, 678, 0}, {-50, 678, 0}}), -.020f, black, {}, {}, 1, 0, TUB});
  for (vec2 z : {vec2{369, 534}, vec2{547, 712}}) {  // four square lamps in bright frames
    c.cut.push_back({C::LAYER, C::FRONT, q.front({{z.x, 578, 6}, {z.y, 578, 6}, {z.y, 674, 6}, {z.x, 674, 6}}), .008f, S(0xb9bdc0, M_METAL, .22f, 0, .8f), {}, {}, 0, 0, TUB});
    c.cut.push_back({C::LAMP, C::FRONT, q.front({{z.x + 6, 584, 5}, {z.y - 6, 584, 5}, {z.y - 6, 668, 5}, {z.x + 6, 668, 5}}), .055f, clear, S(0xaab0b4, M_METAL, .30f, 0, .55f), S(0xb4bcc0, M_METAL, .18f, 0, .50f), 1, 0, TUB});
    const float m = (z.x + z.y) * .5f;
    c.bulb.push_back({{q.x(100), .625f, m * .001f}, {.046f, .037f}, .045f, 0});
    c.glow.push_back({LT_HEAD_R, C::FRONT, q.front({{z.x + 12, 588, 6}, {z.y - 12, 588, 6}, {z.y - 12, 661, 6}, {z.x + 12, 661, 6}}), 0xfff3dc, .50f});
  }
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 572, 0}, {360, 572, 0}, {360, 677, 0}, {-50, 677, 0}}), 0, black, {}, {}, 2, 0, TUB, 2});  // from far off the lamps are as bright as the steel
  c.grille.push_back({C::FRONT, q.front({{0, 575, 0}, {350, 575, 0}, {356, 677, 0}, {0, 677, 0}}), C::Grille::SLATS, .0150f, .0042f, -.004f, S(0x303336, M_PLAIN, .45f)});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{430, 457, 6}, {642, 459, 8}, {642, 518, 6}, {430, 516, 6}}), -.022f, S(0x101113, M_PLAIN, .8f), {}, {}, 0, 0, TUB});  // the hollows of the indicators
  c.cut.push_back({C::LAMP, C::FRONT, q.front({{440, 475, 3}, {578, 476, 3}, {578, 514, 3}, {440, 513, 3}}), .020f, amber, S(0xf0902a, M_PLAIN, .20f), S(0xc86a14, M_PLAIN, .2f), 1, 0, TUB});
  c.glow.push_back({LT_IND_R, C::FRONT, q.front({{446, 480, 0}, {572, 481, 0}, {572, 509, 0}, {446, 508, 0}}), 0xff9a1e, .35f});
  c.cut.push_back({C::LAYER, C::FRONT, q.front({{-50, 412, 0}, {590, 410, 12}, {604, 334, 12}, {-50, 326, 0}}), -.030f, black, {}, {}, 1, 0, TUB});
  if (!time) c.grille.push_back({C::FRONT, q.front({{0, 330, 0}, {596, 338, 0}, {584, 406, 0}, {0, 408, 0}}), C::Grille::SQUARES, .024f, .0018f, -.012f, S(0x1c1d1f, M_PLAIN, .7f), 1.6f});  // on the other one a band runs before it
  // ---- the tail: a black panel with a grid of lamps at each end ----
  c.cut.push_back({C::LAYER, C::BACK, q.front({{-50, 673, 0}, {688, 674, 14}, {709, 686, 12}, {690, 740, -1}, {655, 796, -1}, {618, 814, 16}, {-50, 815, 0}}), -.014f, black, {}, {}, 2, 0, TUB});
  const Finish back = S(0x5a5d60, M_METAL, .30f, 0, .3f);
  struct Field {
    C::Outline p;
    Finish f, floor, plain;
  };
  for (auto &l : std::vector<Field>{{q.front({{573, 688, 0}, {690, 689, 8}, {685, 706, -1}, {664, 750, -1}, {634, 796, -1}, {622, 802, 6}, {573, 803, 0}}), amber, S(0xf0902a, M_PLAIN, .25f), S(0x9a4a10, M_PLAIN, .15f)},
                                    {q.front({{328, 688, 0}, {573, 688, 0}, {573, 803, 0}, {328, 803, 0}}), red, S(0xe02c30, M_PLAIN, .25f), S(0x7c0c12, M_PLAIN, .12f)},
                                    {q.front({{277, 688, 0}, {328, 688, 0}, {328, 803, 0}, {277, 803, 0}}), S(0xd8dcde, M_PANE, .10f, 0, .55f), S(0xc4c8ca, M_PLAIN, .30f), S(0x8c9092, M_PLAIN, .2f)}})
    c.cut.push_back({C::LAMP, C::BACK, l.p, .018f, l.f, l.floor, l.plain, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::BACK, q.front({{328, 688, 0}, {690, 689, 0}, {634, 802, 0}, {328, 803, 0}}), 0, S(0x8c1a14, M_PLAIN, .15f), {}, {}, 2, 0, TUB, 2});
  const Finish rib_ = S(0x0c0d0e, M_PLAIN, .55f);
  for (float z : {.632f, .573f, .497f, .407f, .328f}) c.bar.push_back({C::BACK, {z, .688f}, {z, z > .6f ? .798f : .803f}, .0034f, -.0100f, rib_});
  for (float h : {.729f, .767f}) c.bar.push_back({C::BACK, {.272f, h}, {h > .75f ? .652f : .672f, h}, .0034f, -.0015f, rib_});
  c.bar.push_back({C::BACK, {.272f, .688f}, {.690f, .688f}, .004f, -.0095f, rib_}), c.bar.push_back({C::BACK, {.272f, .803f}, {.622f, .803f}, .004f, -.0095f, rib_}), c.bar.push_back({C::BACK, {.274f, .686f}, {.274f, .805f}, .004f, -.0095f, rib_});
  c.grille.push_back({C::BACK, q.front({{277, 690, 0}, {688, 690, 0}, {660, 752, 0}, {630, 800, 0}, {277, 802, 0}}), C::Grille::SLATS, .0096f, .0011f, -.0110f, S(0x5a1012, M_PLAIN, .5f)});  // the fine ribs in the glass
  c.glow.push_back({LT_TAIL, C::BACK, q.front({{334, 694, 0}, {402, 694, 0}, {402, 797, 0}, {334, 797, 0}}), 0xa80f12, 0});
  c.glow.push_back({LT_TAIL, C::BACK, q.front({{502, 694, 0}, {568, 694, 0}, {568, 797, 0}, {502, 797, 0}}), 0xa80f12, 0});
  c.glow.push_back({LT_BRAKE, C::BACK, q.front({{334, 694, 0}, {568, 694, 0}, {568, 797, 0}, {334, 797, 0}}), 0xff2214, .28f});
  c.glow.push_back({LT_IND_R, C::BACK, q.front({{578, 694, 0}, {680, 694, 0}, {662, 742, 0}, {628, 794, 0}, {578, 797, 0}}), 0xff9a1e, .30f});
  c.glow.push_back({LT_REV, C::BACK, q.front({{282, 694, 0}, {322, 694, 0}, {322, 797, 0}, {282, 797, 0}}), 0xf4f8ff, .22f});
  c.tailAt = {q.x(4120), .745f, .47f};
  for (int i = 0; i < 4; i++) c.bar.push_back({C::BACK, {.025f + i * .105f, .452f}, {.105f + i * .105f, .452f}, .005f, .001f, black});  // slots under the bumper
  // ---- the sides ----
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{246, 566, 0}, {505, 575, 0}, {660, 578, 0}, {660, 548, 0}, {505, 545, 0}, {246, 536, 0}}), .009f, rubber, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{1130, 580, 0}, {1600, 593, 0}, {2673, 609, 0}, {2990, 610, 0}, {2990, 580, 0}, {2673, 578, 0}, {1600, 563, 0}, {1130, 550, 0}}), .009f, rubber, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{3570, 607, 0}, {3722, 606, 0}, {3965, 608, 0}, {3965, 578, 0}, {3722, 576, 0}, {3570, 577, 0}}), .009f, rubber, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{288, 540, 2}, {490, 547, 2}, {490, 570, 2}, {288, 563, 2}}), .003f, S(0xd9851c, M_PLAIN, .12f), {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{365, 542, 0}, {413, 544, 0}, {413, 568, 0}, {365, 566, 0}}), 0, S(0x8a3a10, M_PLAIN, .15f), {}, {}, 0, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{3722, 581, 2}, {3948, 583, 2}, {3948, 604, 2}, {3722, 602, 2}}), .003f, S(0xa0141a, M_PLAIN, .12f), {}, {}, 1, 0, TUB});
  c.cut.push_back({C::SEAM, C::SIDE, q.side({{2394, 527, 8}, {2508, 529, 8}, {2508, 561, 0}, {2394, 559, 0}}), 0, {}, {}, {}, 0, 0, TUB});  // the pull
  c.cut.push_back({C::LAYER, C::SIDE, q.side({{2410, 548, 3}, {2492, 549, 3}, {2492, 562, 0}, {2410, 561, 0}}), -.012f, black, {}, {}, 1, 0, TUB});
  c.cut.push_back({C::LAYER, C::SIDE, C::oval({q.x(2674), .723f, 0}, .0135f, .0135f, 0, {1, 0, 0}, 10), .003f, S(0x1a1b1d, M_METAL, .30f, 0, .4f), {}, {}, 0, 0, TUB});
  // ---- fitted to it ----
  c.mirror = {q.x(1720), .840f, .905f}, c.mirrorHalf = {.070f, .050f, .080f};
  c.plateF = {.487f, .014f}, c.plateR = {.745f, .012f}, c.plateOnR = -1;
  c.badgeF = c.badgeR = {0, 0};
  c.aerial = {0, 0, 2};
  c.wiper = {{C::FRONT, {.30f, .806f}, {-.10f, .838f}, {-.66f, .842f}}, {C::FRONT, {-.22f, .806f}, {.62f, .842f}, {.10f, .838f}}};
  c.sizeF = {.918f, .918f, .907f}, c.sizeR = {1.012f, 1.012f, 1.093f};  // as they stand on the road, 4 % flatter than the size on the tyre: with that the wheels filled the arches
  // The wheel: 45 thin fins round a solid middle with four nuts, a bright lip outside
  C::Rim w;
  w.kind = C::Rim::SPOKES, w.n = 15, w.in = .02f, w.out = .035f, w.rim = .630f, w.capR = .13f, w.f = S(0xaeb3b7, M_METAL, .30f, 0, .80f), w.cap = S(0x17181a, M_PLAIN, .35f);
  w.face = [w](Mesh &o, float rr, float h) {
    Pen k(&o);
    k.hy = 0;
    MB &m = k.m;
    const Finish al = w.f, dim = S(0x7c8185, M_METAL, .34f, 0, .7f);
    m.st = al;
    k.turn({0, 0, 0}, {0, 0, 1}, {{rr - .004f, h * .90f}, {rr * .955f, h * .92f}, {rr * .925f, h * .86f}, {rr * .925f, h * .55f}}, 45);
    k.turn({0, 0, 0}, {0, 0, 1}, {{rr * .46f, h * .55f}, {rr * .46f, h * .84f}, {rr * .435f, h * .93f}, {rr * .15f, h * .95f}, {rr * .14f, h * .93f}}, 45);
    for (int i = 0; i < 45; i++) {  // each fin a thin upright blade with a flat back
      const float a = TAU * i / 45;
      auto P = [&](float r, float b, float z) { return vec3{cosf(a + b) * rr * r, sinf(a + b) * rr * r, z}; };
      const vec3 n{0, 0, 1}, s{-sinf(a), cosf(a), 0};
      const float w0 = .026f, w1 = .020f, z0 = h * .90f, z1 = h * .87f;
      m.st = al;
      const uint32_t v = m.vert(P(.455f, -w0, z0), n, {0, 0});
      m.vert(P(.455f, w0, z0), n, {0, 0}), m.vert(P(.93f, w1, z1), n, {0, 0}), m.vert(P(.93f, -w1, z1), n, {0, 0});
      m.tri(v, v + 2, v + 1), m.tri(v, v + 3, v + 2);
      m.st = dim;
      for (float e : {-1.f, 1.f}) {
        const uint32_t u = m.vert(P(.455f, w0 * e, z0), s * e, {0, 0});
        m.vert(P(.93f, w1 * e, z1), s * e, {0, 0}), m.vert(P(.93f, w1 * e * .5f, h * .45f), s * e, {0, 0}), m.vert(P(.455f, w0 * e * .5f, h * .45f), s * e, {0, 0});
        e > 0 ? (m.tri(u, u + 1, u + 2), m.tri(u, u + 2, u + 3)) : (m.tri(u, u + 2, u + 1), m.tri(u, u + 3, u + 2));
      }
    }
    m.st = w.cap;
    k.turn({0, 0, 0}, {0, 0, 1}, {{rr * .14f, h * .90f}, {rr * .14f, h * .965f}, {rr * .125f, h * .985f}, {.001f, h * .99f}}, 20);
    for (int i = 0; i < 4; i++) {
      const float a = TAU * (i + .5f) / 4;
      const vec3 p{cosf(a) * rr * .29f, sinf(a) * rr * .29f, h * .94f};
      m.st = S(0x3a3d40, M_METAL, .4f, 0, .5f);
      k.turnFlat(p + vec3{0, 0, .0015f}, {.0165f, 0, 0}, {0, .0165f, 0}, 12);
      m.st = al;
      m.cyl(p, p + vec3{0, 0, .010f}, .0105f, .0085f, 6);
    }
  };
  c.rims = {w};
  // ---- inside: two high seats, a wide tunnel up to the middle of the dashboard ----
  auto &i = c.cabin;
  i.helm = {.17f, .69f, -.37f}, i.helmR = .172f, i.helmTilt = .36f;
  i.floor = .245f, i.firewall = .86f;
  i.dash = {{.62f, .775f}, {.50f, .800f}, {.36f, .800f}, {.310f, .785f}, {.300f, .735f}, {.310f, .665f}, {.335f, .590f}, {.40f, .520f}, {.52f, .450f}};
  i.brow = 2;
  i.belt = .8f;
  i.shelf = .73f, i.shelfX0 = -1.80f, i.shelfX1 = -.86f;
  i.vents = i.radio = false, i.lever = C::Cabin::NO_LEVER;  // its middle is its own, see deloreanInside()
  i.dashF = S(0x3c3e40, M_PLAIN, .75f), i.dashLow = S(0x46484a, M_PLAIN, .65f), i.seat = S(0x515355, M_PLAIN, .55f), i.seatMid = S(0x494b4d, M_PLAIN, .5f), i.door = S(0x303234, M_PLAIN, .7f), i.pillar = S(0x47494b, M_CLOTH, .85f), i.roof = S(0x505152, M_CLOTH, .95f),
  i.carpet = S(0x383a3c, M_CLOTH, .95f), i.strip = S(0, M_PLAIN);
  return c;
}
// Inside: the high tunnel that climbs up into the middle of the dashboard, with the lever, switches, radio and heater on its slope; the net behind the seats
static void deloreanInside(CarKit &k, CarModel &o, bool net = true) {
  Pen d(&o.body);
  MB &m = d.m;
  const auto &C = k.c.cabin;
  const Finish soft = C.dashLow, blk = S(0x111214, M_PLAIN, .5f), knob = S(0x1b1c1e, M_PLAIN, .35f), mark = S(0xc8ccd0, M_PLAIN, .4f);
  const CarShape::Line top = {{-.88f, .510f}, {-.30f, .518f}, {-.10f, .522f}, {-.03f, .530f}, {.03f, .556f}, {.10f, .612f}, {.20f, .698f}, {.285f, .770f}, {.330f, .797f}, {.42f, .802f}};
  const auto over = [&](float x) {  // the height of it at a place
    size_t i = 0;
    while (i + 2 < top.size() && top[i + 1].x < x) i++;
    return lerp(top[i].y, top[i + 1].y, sat((x - top[i].x) / (top[i + 1].x - top[i].x)));
  };
  const auto half = [](float x) { return lerp(.112f, .134f, smooth(-.05f, .25f, x)); };
  Cuts U, V = {-3, -2, -1.6f, -1.2f, -1, 1, 1.2f, 1.6f, 2, 3};
  for (auto &p : top) U.push_back(p.x);
  d.hy = .35f;
  m.st = soft;
  d.grid(U, V, [&](float x, float v) {  // over it from the left to the right: its foot, its side, the round edge
    const float a = fabsf(v), y = over(x), w = half(x), t = clampf(2 - a, 0, 1), r = .022f;
    const float z = a > 2 ? w + .012f * (a - 2) : w - r * (1 - cosf(t * PI / 2)), h = a > 2 ? lerp(y - r, C.floor, a - 2) : y - r + r * sinf(t * PI / 2);
    return vec3{x, h, z * sgn(v)};
  });
  m.bbox({-.90f, C.floor, -.12f}, {-.87f, .50f, .12f});
  // a plate on its slope: from, to along the car, half its width; what stands on it is placed with the matrix it gives
  const auto on = [&](float x, float up = 0) {
    const vec3 a{x - .02f, over(x - .02f), 0}, b{x + .02f, over(x + .02f), 0}, u = norm(b - a), n{-u.y, u.x, 0};
    return mTrans(vec3{x, over(x), 0} + n * up) * mQuat(qbasis({0, 0, 1}, u));  // x to the right, y up the slope, z out of it
  };
  const auto plate = [&](float x, float h, float w, float thick, Finish f) {
    m.X = on(x);
    m.st = f;
    m.roundBox({0, 0, thick * .5f}, {w, h, thick * .5f + .002f}, .003f);
  };
  plate(.180f, .118f, .092f, .004f, blk);   // the black face of the middle
  plate(-.085f, .062f, .078f, .004f, blk);  // round the lever
  m.X = on(.255f);
  for (float z : {-.044f, .044f}) {  // two square vents
    m.st = S(0x050506, M_PLAIN, .9f);
    m.box({z, 0, .005f}, {.036f, .026f, .0015f});
    m.st = knob;
    for (int i = -1; i < 2; i++) m.box({z, i * .014f, .0085f}, {.036f, .0022f, .002f});
    m.box({z, 0, .0085f}, {.002f, .026f, .002f});
  }
  m.X = on(.200f);
  m.st = S(0x25272a, M_PLAIN, .3f);
  m.roundBox({0, 0, .007f}, {.082f, .022f, .005f}, .003f);
  m.X = mat4();
  CarBuild::flag(m, on(.200f, .0126f), .150f, .038f, CarSigns::radio, .04f);
  m.X = on(.115f);
  for (float z : {-.060f, 0.f, .060f}) {
    m.st = knob;
    m.cyl({z, .012f, .004f}, {z, .012f, .020f}, .0165f, .0145f, 14);
    m.st = mark;
    m.box({z, .020f, .0205f}, {.0011f, .006f, .0007f});
  }
  m.st = knob;
  for (float z : {-.060f, .060f}) m.cyl({z, -.030f, .004f}, {z, -.030f, .016f}, .012f, .010f, 12);
  // the lever: its boot of leather, its ball
  m.X = mat4();
  const vec3 g{-.080f, over(-.08f) + .004f, 0};
  m.st = S(0x1a1b1d, M_CLOTH, .8f);
  d.turn(g, {0, 1, 0}, {{.050f, 0}, {.040f, .020f}, {.030f, .034f}, {.018f, .064f}, {.010f, .092f}}, 14);
  m.st = S(0x9a9ea2, M_METAL, .3f, 0, .8f);
  m.cyl(g + vec3{0, .08f, 0}, g + vec3{-.012f, .135f, 0}, .006f, .006f, 8);
  m.st = knob;
  m.ball(g + vec3{-.014f, .152f, 0}, {.022f, .022f, .022f}, 12, 8);
  // behind it a row of switches on a wedge, further back the lid of the ashtray
  m.st = soft;
  m.roundBox({-.195f, .522f, 0}, {.036f, .016f, .100f}, .012f);
  m.st = knob;
  for (int i = 0; i < 5; i++) m.box({-.200f, .539f, -.066f + i * .033f}, {.020f, .004f, .013f});
  m.st = mark;
  for (int i = 0; i < 5; i++) m.box({-.190f, .5434f, -.066f + i * .033f}, {.0012f, .0005f, .005f});
  m.st = blk;
  m.roundBox({-.40f, .517f, 0}, {.070f, .004f, .040f}, .003f);
  m.st = S(0x3c3f42, M_PLAIN, .4f);
  for (int i = 0; i < 4; i++) m.box({-.445f + i * .030f, .522f, 0}, {.010f, .0015f, .034f});
  // the lid of the glove box on top of the dashboard, its latch; a round vent at each end of the roll
  m.X = mTrans({.455f, .8035f, .39f});
  m.st = S(0x26282a, M_PLAIN, .8f);
  m.roundBox({0, 0, 0}, {.078f, .004f, .170f}, .003f);
  m.st = C.dashF;
  m.roundBox({0, .0025f, 0}, {.0755f, .004f, .1675f}, .003f);
  m.st = blk;
  m.box({-.052f, .0068f, 0}, {.010f, .0015f, .022f});
  m.X = mat4();
  for (float s : {-1.f, 1.f}) {
    vec3 p, n;
    if (!k.find(CarShape::SIDE, .33f, .69f, p, n)) continue;
    const vec3 q{.316f, .688f, s * (p.z - .125f)}, a = norm(vec3{-1, .12f, 0});
    m.st = blk;
    d.turn(q, a, {{.046f, -.01f}, {.046f, .012f}, {.041f, .016f}, {.034f, .012f}, {.032f, -.002f}}, 20);
    m.st = S(0x050506, M_PLAIN, .9f);
    m.cyl(q - a * .004f, q + a * .001f, .034f, .034f, 16);
    m.st = knob;
    for (int i = -1; i < 2; i++) m.box(q + a * .006f + vec3{0, i * .018f, 0}, {.002f, .0018f, .030f});
  }
  m.st = S(0x101113, M_CLOTH, .95f);
  m.bbox({-1.682f, .60f, -.56f}, {-1.662f, .895f, .56f});  // the wall between the shelf and the engine
  // behind the seats: the step up to the shelf, and the net before it
  m.st = C.carpet;
  m.bbox({-.90f, C.floor, -.74f}, {-.88f, .73f, .74f});
  if (!net) return;
  m.st = S(0x0c0d0e, M_CLOTH, .9f);
  const vec3 a{-.855f, .50f, 0}, b{-.875f, .84f, 0};
  for (int e = -1; e <= 1; e += 2)
    for (int i = -9; i <= 9; i++) {
      const float z = i * .085f, z1 = z + e * .34f, t0 = 0, t1 = 1;
      vec3 p = lerp(a, b, t0) + vec3{0, 0, z}, q = lerp(a, b, t1) + vec3{0, 0, z1};
      if (fabsf(z) > .56f) continue;
      if (fabsf(z1) > .56f) q = lerp(p, q, (.56f - fabsf(z)) / std::max(.01f, fabsf(z1) - fabsf(z)));
      m.cyl(p, q, .0022f, .0022f, 3, false);
    }
  for (vec3 p : {a, b}) m.cyl(p - vec3{0, 0, .58f}, p + vec3{0, 0, .58f}, .005f, .005f, 5, false);
}
// Two flat bright tail pipes, cut off at a slant
static void deloreanPipes(CarModel &o) {
  const CarShape::Mm q{4216};
  Pen e(&o.part[VP_BUMP_R]);
  e.in = false;
  for (float s : {-1.f, 1.f}) {
    const auto pipe = [&](float a, float r, float x, float slant) {  // a: round it; x: of its middle
      const float c = cosf(a), w = sinf(a), g = powf(powf(fabsf(c), 2.6f) + powf(fabsf(w), 2.6f), -1 / 2.6f);
      return vec3{q.x(x + w * slant), .382f + w * g * .031f * r, s * .494f + c * g * .043f * r};
    };
    const auto ring = [&](float r0, float x0, float s0, float r1, float x1, float s1, bool in) {
      const Cuts A = lin(0, TAU, 24);
      for (int i = 0; i < 24; i++) {
        const vec3 p[4] = {pipe(A[i], r0, x0, s0), pipe(A[i + 1], r0, x0, s0), pipe(A[i + 1], r1, x1, s1), pipe(A[i], r1, x1, s1)};
        const vec3 mid{(p[0].x + p[2].x) * .5f, .382f, s * .494f};
        uint32_t v[4];
        for (int j = 0; j < 4; j++) v[j] = e.m.vert(p[j], norm(vec3{0, p[j].y - .382f, (p[j].z - s * .494f) * .7f}) * (in ? -1.f : 1.f), {0, 0});
        const bool turn = (dot(cross(p[1] - p[0], p[2] - p[0]), (p[0] + p[2]) * .5f - mid) > 0) != in;
        turn ? (e.m.tri(v[0], v[1], v[2]), e.m.tri(v[0], v[2], v[3])) : (e.m.tri(v[0], v[2], v[1]), e.m.tri(v[0], v[3], v[2]));
      }
    };
    e.m.st = S(0xc4c8cb, M_METAL, .14f, 0, .92f);
    ring(1, 4050, 0, 1, 4159, 34, false);
    ring(1, 4159, 34, .93f, 4159, 34, true);
    e.m.st = S(0x7c7a76, M_METAL, .35f, 0, .6f);
    ring(.93f, 4159, 34, .93f, 4120, 20, true);
    e.m.st = S(0x0a0a0a, M_PLAIN, .95f);
    ring(.93f, 4120, 20, .02f, 4120, 20, true);
    e.m.st = S(0x55524e, M_METAL, .5f, 0, .4f);
    ring(.8f, 3820, 0, .8f, 4056, 0, false);
  }
}
// What only this car has. The blades over the rear window: five, each a crowned sheet that rises towards its rear edge, in a frame; behind them two fine grids for the
// engine and an edge with the latch under it
static void deloreanBlades(CarKit &k, CarModel &o, int lod, Mesh *) {
  if (lod == 2) return;
  const CarShape::Mm q{4216};
  Pen d(&o.part[VP_TRUNK]);
  d.in = false;
  auto top = [&](float x, float z, float up) {  // a place over the skin of the lid; x in mm from the nose
    vec3 p{0, 0, 0}, n{0, 1, 0};
    k.find(CarShape::TOP, q.x(x), std::max(.002f, fabsf(z)), p, n);  // right in the middle there is no skin to find
    return vec3{p.x, p.y + up, z};
  };
  auto wide = [&](float x) { return lerp(.470f, .545f, sat((x - 3110) / 770)); };
  const Finish lid = S(0x74787c, M_METAL, .42f, 0, .55f), under = S(0x1a1b1d, M_PLAIN, .7f);
  struct Blade {
    float a, b, ua, ub;  // from, to; how high its two edges stand
  };
  for (auto &w : {Blade{3060, 3246, .001f, .016f}, {3352, 3472, -.012f, .017f}, {3532, 3652, -.012f, .017f}, {3718, 3838, -.012f, .017f}}) {
    const int n = lod ? 4 : 12;
    const auto at = [&](float t, float v) {  // across; along: 0 its front edge, 1 its rear one, 2 and 3 back under it
      const float x = v < 1 ? lerp(w.a, w.b, v) : v > 2 ? lerp(w.a, w.b, .15f) : w.b, z = t * wide(x), e = powf(fabsf(t), 6);
      return top(x, z, (v < 1 ? lerp(w.ua, w.ub, v) : w.ub - (v > 1 ? .008f : 0)) * (1 - e) + .001f * e - (v > 2 ? .010f : 0));
    };
    d.hy = -5;
    d.m.st = lid;
    d.grid(lin(-1, 1, n), lod ? Cuts{0, 1} : Cuts{0, .5f, 1}, at);
    if (lod) continue;
    d.grid(lin(-1, 1, n), {1, 2}, at);
    d.m.st = under;
    d.hy = 5;
    d.grid(lin(-1, 1, n), {2, 3}, at);
  }
  if (lod) return;
  deloreanInside(k, o);
  d.hy = -5;
  d.m.st = under;  // the rail that carries them in the middle
  for (int i = 0; i < 6; i++) d.bar(top(3240.f + i * 105, 0, -.016f), top(3345.f + i * 105, 0, -.016f), .008f, .006f);
  // the two grids: nine thin bars across each, one along with its row of screws
  const Finish bar = S(0x2b2d30, M_PLAIN, .45f);
  for (float s : {-1.f, 1.f}) {
    d.m.st = bar;
    for (int i = 0; i < 9; i++) {
      const float x = 3899 + i * 7.4f, e = lerp(.468f, .500f, i / 8.f);
      d.bar(top(x, s * .022f, -.004f), top(x, s * e, -.004f), .0014f, .002f);
    }
    d.m.st = S(0xb8bcc0, M_METAL, .2f, 0, .8f);
    for (int i = 0; i < 7; i++) d.m.box(top(3929, s * (.13f + i * .04f), -.001f), {.0022f, .0015f, .0022f});
  }
  // its rear edge stands over a dark joint; in the middle the latch
  d.m.st = lid;
  const auto edge = [&](float t, float v) { return top(v < 1 ? 3984 : 4012, t * lerp(.540f, .552f, sat(v)), (v < 1 ? .001f : v < 2 ? .016f : .004f) * (1 - powf(fabsf(t), 10)) + .0005f); };
  d.grid(lin(-1, 1, 12), {0, 1}, edge);
  d.m.st = under;
  d.grid(lin(-1, 1, 12), {1, 2}, edge);
  d.m.st = S(0xa4a9ad, M_METAL, .25f, 0, .8f);
  d.m.roundBox(top(4020, 0, .004f), {.006f, .006f, .022f}, .003f);
  deloreanPipes(o);
}
static CarShape deloreanShape() {
  CarShape c = deloreanBody();
  c.more = deloreanBlades;
  return c;
}
#endif
