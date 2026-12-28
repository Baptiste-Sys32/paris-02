// ============================================================================
//  THE METRO OF PARIS: HOW EACH PLATFORM HALL LOOKS
//     One row of HALL_LOOK for every hall that has a face of its own, written
//     in codes: what the vault is made of, the name, the frames of the posters,
//     seats, lamps, colours, and what stands along either wall. All of them are
//     built from the same few parts. A station without a row keeps the plain
//     white hall. Measures in metres, heights above the floor of the platforms.
// ============================================================================
static constexpr unsigned TILE_WHITE = 0xf3f1ea;
struct HallLook {
  const char *line, *name;  // with a = before the line: a row that is only about the frames on the wall between the tracks, see HALL_MID
  char vault;            // in the open: G a roof of glass and boards on trusses, A folded roofs of metal on posts, see metro_sky.inc. Below ground: B tiles over everything, P tiles below and paint above, U tiles, upright to 3 m and high, I a flat ceiling of steel beams with little arches between them,
                         // L a liner of metal before the wall and tiles above it, C sheets of copper all round, with straps full of rivets, D a narrow vault over either track and its platform and a wall with openings between the two, W a wide one: behind the platform on the left, which is an island, lies a third track, T two vaults side by side, each over an island between two tracks, M a great hall of 1998 or later: a row of MODERN says what it is built of
  char tile;             // of the walls, see hallSkin
  float worn;            // how much of the glaze or the paint is gone, 0 to 1
  float paint;           // P: painted from here up, in the colour `arch` if there is one
  unsigned beam, arch;   // I: colours of the beams and of what is between them; G and A: of the iron and of the boards under the roof
  unsigned skirt;        // the row of tiles at the foot of the wall, 0 for none
  char floor;            // y a yellow line, c a strip of cream studs behind the edge, b both, g grey flagstones, p dark ones with a pale field before every door along the edge, h grey ones and the cream studs, - neither
  char plate;            // e white letters on blue enamel, t a name set in tiles, m yellow letters on maroon in a cream box, w enamel in a white frame; s the second line on a band of brown, q with the
                         // part of a large station it lies in, r bars with ways on under the name; g ivory letters that shine out of black, j the same on teal, v white on green, k black on champagne, b gold letters on black in a lip of brass with bolts
                         // z a band of blue light; there what stands before a # is the part of the station
                         // d capitals that dance up and down on black, p letters of a broad pen, dark red on white enamel
                         // a letters of brass, each by itself on the wall
                         // o an old one: a small line in capitals above a much larger one
                         // in a name of tiles beam is the colour of those tiles if it is not 0
                         // on lines 8 and 10 see LookArt::named: || before a second line makes that half as high, < at the beginning the first one, _ sets the letters far apart
  float pw, ph, low;     // its size, and its lower edge
  const char *text;      // what it says if that is not the name; | parts two lines
                         // t: letters after a ^ are tall and narrow, those between two ~ small
  char frame;            // of the posters: c white beads of glazed clay, k the same in the colour `rim`, h honey clay with a crest, m a thin strip of metal, o old brown mouldings, g rounded brass, - none
                         // l clay in the colour `rim` with rows of leaves on it and a palm over its middle
  unsigned rim;
  char seat;             // m shells with a back, a round tilted bowls, w benches of slats, h hoops to lean on, s saddles with holes, b a long bench of slats with arms of metal between the places, q slats to lean on, g slabs of granite, - none
  unsigned shell;
  int row;               // so many side by side
  char on;               // what they stand on: t a tiled bench along the whole wall, w brackets, b a beam, f a foot each
  unsigned base;         // its colour
  char lamp;             // r white strips with a curved reflector, a a deep trough with bright wells, o a double rail with sickle braces, t bare tubes on wires, c a channel with tubes and spots, b great bells of enamel, m masts with four tubes, u one row of tubes off the middle,
                         // s spots under a cornice along the wall, d black drums with pinholes and a line of gold over the liner, p bare tubes under a tray with holes, and bent arms from the vault to the platform doors, g black arms that bend up from the wall and hang three milky globes over the edge; in the halls of M: l long tubes on rods, e a short one beside every door, q light from ledges and slits alone
                         // y a broad tray, pairs of short tubes in its open bays
                         // x such pairs of tubes under a slim rail on many thin rods
                         // f none that hangs: tubes under the lip of a hall of steel
                         // h none that hangs: they are hidden behind the edges of a canopy, see `f` in has
                         // on lines 8 and 10: j a grey housing along the walls with tubes below it, i tubes up in the little arches of I, near the walls, z flat arms out from a rail in the vault with a pair of spots at one end and one at the other, k a ledge along upright walls with tubes below it and small projectors on top
  unsigned iron;         // its colour
  const char *side[2];   // along the right wall and the left one, from the near end to the far one, see hallLen
  char ends = 0;         // the tiles of the walls at its two ends, if they are others
  unsigned wall = TILE_WHITE;  // the colour of its tiles
  const char *has = "";  // d white dashes along the platforms, y fluted columns, s a smooth slab with broad beams instead of the little arches, w those of white brick, b blue light between some of the beams,
                         // l thin slanting lines on the walls, n a net below the vault, r rings with clear bags for litter, x white signs across the platforms that say at which end one changes to other lines,
                         // u every other truss under a roof in the open in blue floodlight after dark, k posts there that fork, on black feet, between two rows of dashes,
                         // 3 three maps in a row under each name, K a bundle of cables along the walls, T ribs of tiles across the vault, see HALL_RIB, W a wall with openings between the two tracks, see HALL_MID, C light of four colours on the vault from a lamp o, R the ways out lined in the colour of the skirting, or in that of `wing`,
                         // P a row of bright points under the edge of either platform, D a stretch of ceiling on steel beams in the middle of the vault, G pale frames that bend from the wall over the seats,
                         // H a cloth with prints over an apron of ribs along the whole of both walls
                         // p a pale strip of ribs across either platform, g thin yellow lines across the right one, h a second row of reflectors beside the lamps r, i a beam from wall to wall before the near end
                         // 2 the seats of a row stand in pairs, e a bright line along the upper edge of the lamps a
                         // v large sheets screwed over holes in the vault, see HALL_SHEET, m single upright bands of paler tiles
                         // j the far end lies under a low deck on pillars
                         // z a room of steel and brass instead of the liner of L
                         // f a canopy of painted sheets over the tracks, and above the tiles slats of metal
                         // 1 the seats of a row stand one by one, with the room of another between them, c level concrete with deep beams instead of the little arches
                         // on lines 8 and 10, all in metro_left.inc: I short tubes below the lamps r, F a row of pale slabs between the edge and the studs, B spots of another colour in the crown, A a row of amber lamps on the ribs of T,
                         // S no bench along the whole wall but a piece of it under every row of seats,
                         // V low slabs of concrete across the vault near its ends, q the floor is black and shines, < this row is for the left side alone, and another one for the right
                         // O stones that carry the beams of I, and under some of those trays of blue metal,
                         // W where HALL_MID has no row: a wall without openings between two sides that differ, see partition(). o its right face is a patchwork of orange and yellow tiles, and over that platform the ceiling is low and level
                         // M birds of mosaic and rows of signatures on a painted vault, U with a value in `paint` is painted from there up
                         // N the last platform before the loop: a wall and a railing before the track that has none, 7 posters on the wall across the track, gates that stand on the platform,
                         // J the platforms lie a little one after the other: at the near end of the left one and at the far end of the right one a wall stands at the edge, see SHIFT
                         // L where the vault is T: one wide vault over all four tracks instead, lower over those at the walls, and bars of black and yellow along the edges where nobody gets in
                         // Y spare rails between the tracks
  unsigned shell2 = 0;   // of every other shell, or of one bowl in a row
  unsigned wing = 0;     // V: the colour of the panel behind the seats
  const char *under = nullptr;  // a narrow strip of enamel under the name, and what it says
  int courses = 4;              // t: in how many rows its tiles lie
  unsigned endCol = 0;          // of the tiles at its ends, if they have a colour of their own
};
static constexpr unsigned SK_BLACK = 0x232325, SK_GREEN = 0x4a654b, SK_BLUEGREY = 0x8fa3a8, SK_LIGHT = 0xa9bcc4, SK_GREYBLUE = 0x7f9a9b, SK_BROWN = 0x93583c;
// Along the walls: n the name over its maps, l the name over a shelf to lean on, p a poster, s one with seats before it, d two posters side by side, D the same with seats, b a white service box, B a long one, v a pair of vending machines,
// A seats before the bare wall, N the name over seats, S a statue in a lit arch, C two of them in one deep case, M people in procession on tiles, W garden plants on a tall panel, e an exhibit about a lighthouse, c two maps on round discs,
// P a long picture with small drawings, K a black case with a screen, Q a wide picture in blue, i a white door, r a red board of small posters, j front pages of old newspapers, o a long lit panel, g a glass case, t a niche with a statue, f a wall of printed foil, F the same with seats,
// a two broad arches of passages behind bars, and between them the name over its maps (halls with paint above their tiles only),
// m the name over a wide panel in memory of somebody, between two uprights of iron, V seats before a coloured panel that opens like a pair of wings, with the name on it, X a deep case with a poster that shines, I a post to call for help, red and blue, O a round window like those of a ship with a small scene behind it, R seats and a bin of copper beside them,
// Y handwriting in black as tall as the wall, y the same with seats before it, h a bust behind glass in a lit niche.
// Z a box of white tiles with a steel door, E a long cabinet with a wave painted on its ends, x a frame with plain colour in it instead of a poster,
// q seats under a poster, and beside them a shelf of steel to lean on,
// H a poster in a steel frame that leans out over the platform, two short tubes over it, J the same with seats before it,
// w three show cases in a hall of steel, z the same with seats before them, k lockers with a map,
// 5 two small framed bills in a case of teal,
// 1 three black cases with a screen in each under one dark board,
// 4 a long wall of pictures about cars, on a foot of steel, 2 white tubes to lean on, bent like the backs of two chairs, 8 a long low box in the tiles of the wall,
// 6 the name over an oval board that tells of the old frames, 3 a white door with slats in a shallow niche with a round head
// In the halls of M every letter has a bay of 5 m from door to door for itself, and a dot leaves one bare. There T is two tall posters in lit frames, U one of them and a post to call for help, G a wide one that glows, on a field of grey
static const HallLook HALL_LOOK[] = {
    {"1", "Nation", 'B', 'f', 0, 0, 0, 0, 0x3a3a3c, '-', 'e', 1.95f, .56f, 1.97f, nullptr, 'c', 0, '-', 0xc5c6c2, 0, 'w', 0x9a9da0, 'o', 0x552537, {"n p l d n p l p v b n p l d n p l p n D p", "v n p l d n b p l p n d l p n p l n d l p"}, 0, TILE_WHITE, "dr"},
    {"1", "Reuilly - Diderot", 'B', 'b', 0, 0, 0, 0, 0x18452e, '-', 'e', 2.90f, .62f, 1.97f, nullptr, 'm', 0x3a3c3e, 'a', 0xed7024, 5, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n D n s b n D n s v n s n p n D", "v n s n D b n s n D n s p n D"}, 0, TILE_WHITE, "dr"},
    {"1", "Gare de Lyon", 'I', 'v', 0, 0, 0xe9b91d, 0xe9e7e0, 0x2c2c2e, '-', 'e', 2.20f, .55f, 2.05f, nullptr, 'm', 0xb4b7ba, 'm', 0xedb42a, 7, 'b', 0xe9b91d, 'a', 0xc98a1c, {"n D n s v n p b s n D n s p n D n", "v n s p n D n b s n D n p D n s n"}, 0, TILE_WHITE, "dywr"},
    {"1", "Bastille", 'B', 'a', 0, 0, 0x134782, 0xe9e0c4, 0x1d2430, '-', 'e', 1.50f, .42f, 2.20f, nullptr, 'm', 0xb4b7ba, 'a', 0x2f6db5, 5, 'w', 0x9a9da0, 't', 0x134782, {"M n A n M b n A M n A n M", "n A n l A b n l A n l n A n l A n l n"}, 0, 0xf0e4ca, "d"},
    {"1", "Saint-Paul", 'P', 'b', 0, 3.05f, 0, 0, 0x39393b, '-', 's', 2.79f, .62f, 1.97f, "Saint-Paul|Le Marais", 'm', 0xb4b7ba, 'a', 0xa2bd10, 5, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n s n D b n s n s n D n s p n", "v n s n D n s b n s n D n s n s"}, 0, TILE_WHITE, "dr"},
    {"1", "Hotel de Ville", 'I', 'f', 0, 0, 0xf0efea, 0xb7b9b9, SK_BLACK, '-', 'e', 2.60f, .50f, 2.10f, nullptr, 'm', 0xb4b7ba, 'm', 0xdc3329, 8, 'b', 0xc4c6c8, 'a', 0x233954, {"c A P c A v c P A b c A P c A P c A", "c A b c P A c A P v P c A P c A P c"}, 0, TILE_WHITE, "dslr", 0x315190},
    {"1", "Chatelet", 'B', 'b', .3f, 0, 0, 0, 0x5a5c5c, '-', 'q', 2.14f, .475f, 1.97f, nullptr, 'm', 0xb4b7ba, 'a', 0x8a2237, 5, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"v n s p n D b n s v n s n D n p s n", "n s v n D n p s b n s v n p D n s v n"}, 0, TILE_WHITE, "dr"},
    {"1", "Louvre - Rivoli", 'I', 'h', 0, 0, 0x1b1b1d, 0x2b2b2e, 0x18181a, 'g', 'g', 2.70f, .45f, 2.10f, "LOUVRE - RIVOLI", '-', 0, 'a', 0x252326, 4, 'w', 0x3a3a3c, 's', 0x151517, {"S S N S C S N S S N C S N S S", "S C S N S S N S S C N S S N S"}, 0, 0xceb092, ""},
    {"1", "Palais Royal - Musee du Louvre", 'I', 'v', 0, 0, 0x5d4a73, 0xe9e7e0, 0x232326, '-', 'e', 2.75f, .62f, 2.05f, "Palais Royal -|Mus\303\251e du Louvre", 'm', 0xb4b7ba, 'm', 0xe4e0ee, 7, 'b', 0xc9c4d6, 'a', 0x624979, {"n D n s v n s n D b n s n D n", "n s n D n b s n D n v s n D n"}, 0, TILE_WHITE, "dwr"},
    {"1", "Tuileries", 'I', 'v', 0, 0, 0x55584c, 0xdedbd0, 0x24304a, '-', 'v', 2.20f, .54f, 2.0f, nullptr, '-', 0, 'w', 0xb38a60, 2, 'f', 0x2a2c2c, 's', 0x1a1a1c, {"W n A W W n W A n W W n A W W n", "n W A n W W n W A W n W W A n W"}, 0, TILE_WHITE, "dwr"},
    {"1", "Concorde", 'I', 'v', 0, 0, 0xb13d58, 0xe9e7e0, 0x2c2c2e, '-', 'e', 1.90f, .46f, 2.05f, nullptr, 'm', 0xb4b7ba, 'm', 0x825399, 6, 't', 0xf2f1ec, 'a', 0x6d1f35, {"n A n D n A b n D n A v n A n D n", "n D A n v n D A n b A n D A n A"}, 0, TILE_WHITE, "dw"},
    {"1", "Champs-Elysees - Clemenceau", 'I', 'q', 0, 0, 0x646568, 0xe9e7e0, 0x2c2c2e, '-', 's', 2.30f, .79f, 1.95f, "Champs-\303\211lys\303\251es -|Clemenceau|Grand Palais", '-', 0, 'a', 0xebe2cd, 9, 'f', 0x1b1b1d, 's', 0x8b8f92, {"Q K n A K Q n Q A K Q n A K Q n A", "n A Q K n Q K A n Q A Q K n A Q K"}, 0, 0xe3ecef, "dwb"},
    {"1", "Franklin D. Roosevelt", 'L', 'k', 0, 0, 0xa3844f, 0, SK_BLACK, '-', 'k', 2.80f, .72f, 1.85f, nullptr, 'g', 0xb8924a, 'a', 0x191d27, 5, 'w', 0x9a9da0, 'd', 0x151517, {"K N p K p N K N p K N K p N p K N K", "N p K p N K N p K N K p N p K N p K"}, 0, 0x3b3833, "", 0xd9d4c6},
    {"1", "George V", 'B', 'b', 0, 0, 0, 0, 0x343436, '-', 'r', 2.75f, .80f, 1.95f, nullptr, 'm', 0xb4b7ba, 'a', 0xa1ba15, 5, 'w', 0x9a9da0, 'r', 0xf0f0ec, {"n s n s b n D n s p n D n s n s", "s n s n v D n s b n s p n D n s n"}, 0, TILE_WHITE, "dr"},
    {"1", "Charles de Gaulle - Etoile", 'B', 'b', 0, 0, 0, 0, 0x4a4c4c, '-', 'r', 2.75f, .86f, 1.95f, "Charles de Gaulle|\303\211toile", 'm', 0xb4b7ba, 'a', 0xbe2537, 5, 'w', 0x9a9da0, 'r', 0xf0f0ec, {"v n s v n D v n s p n s v n D n v p", "n s v n D n s v n D n v s n p s v"}, 0, TILE_WHITE, "drx"},
    {"1", "Argentine", 'P', 'b', .6f, 3.05f, 0, 0, 0x343436, '-', 'j', 1.95f, .56f, 1.97f, nullptr, 'm', 0xb4b7ba, 'a', 0x315eaa, 5, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n e p n s e b n D n e s p n e s n p", "n s e p n D v n e s b n p s e n s n p"}, 0, TILE_WHITE, "dr"},
    {"1", "Porte Maillot", 'B', 'b', .2f, 0, 0, 0, 0x4a3324, '-', 's', 1.91f, .47f, 1.97f, "Porte Maillot|Palais des Congr\303\250s", 'm', 0x5d4430, 'a', 0xf4cb15, 5, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n s n D n s p b n s n p n D n D", "v n s n D n s p n b s n p n s p n D"}, 0, TILE_WHITE, "dnr"},
    {"1", "Les Sablons", 'P', 'b', .9f, 3.05f, 0, 0, 0x4a4c4c, '-', 's', 2.79f, .62f, 1.97f, "Les Sablons|Jardin d'Acclimatation", 'm', 0xb4b7ba, 'a', 0x99152b, 5, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n s f n s b n s n F n s n p n", "s n s n F n s n v n s f n s n"}, 0, TILE_WHITE, "dr"},
    {"3", "Louise Michel", 'B', 'f', 0, 0, 0, 0, SK_BLACK, '-', 'e', 2.38f, .40f, 1.97f, nullptr, 'm', 0xb4b7ba, 'm', 0xcf2027, 7, 't', 0xb23428, 'a', 0x8e413a, {"v n D n d b n D n D i n", "n i D n D n b d n D n v"}},
    {"3", "Porte de Champerret", 'T', 'b', 0, 0, 0, 0, 0, '-', 'e', 2.8f, .31f, 2.0f, "PORTE DE CHAMPERRET", 'o', 0x4a3021, 'm', 0xefc418, 5, 'b', 0xd9ab12, 'c', 0xd0d0ca, {"d n d n d n d", "d n d n d n d"}},
    {"3", "Pereire", 'B', 'b', .5f, 0, 0, 0, SK_GREEN, 'y', 'e', 1.39f, .54f, 1.97f, "Pereire|Mar\303\251chal Juin", 'm', 0x4c4e52, 'h', 0x1b1c20, 2, 'f', 0x1b1c20, 'r', 0xe4e4de, {"n s n d b n s n d n v s n", "v n d n s n d b n s n s n"}},
    {"3", "Wagram", 'B', 'b', 0, 0, 0, 0, SK_BLACK, 'c', 'e', 1.7f, .42f, 1.97f, nullptr, 'c', 0, 'a', 0x4a66a8, 5, 'w', 0x9a9da0, 'r', 0xf0f0ec, {"n D n p B n s n D n v", "v n D n s n p B n D n"}},
    {"3", "Malesherbes", 'P', 'b', .5f, 3.15f, 0, 0, SK_GREEN, '-', 'e', 1.9f, .31f, 1.97f, nullptr, 'm', 0xa8abae, 'w', 0x2f4a38, 2, 'f', 0x2a2c2c, 'r', 0xe4e4de, {"n D n p n s b n D n p n", "v n p n D n s n b D n p n"}},
    {"3", "Villiers", 'U', 'b', 0, 0, 0, 0, SK_BLUEGREY, 'y', 'e', 1.45f, .39f, 1.97f, nullptr, 'c', 0, 'a', 0xa5cfcb, 4, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n s n p b n s n D n p n", "v n D n p n s n p b n s"}},
    {"3", "Europe", 'B', 'b', 0, 0, 0, 0, SK_GREYBLUE, '-', 'e', 1.32f, .37f, 1.97f, nullptr, 'm', 0xa8abae, 'w', 0x6e4629, 2, 'f', 0x2a2c2c, 't', 0x2c2d2f, {"n s n B n D n p n B n s n", "n D n p n B n s n p n s n"}},
    {"3", "Saint-Lazare", 'I', 'q', 0, 0, 0x4b4f52, 0xe6dcc4, SK_BLACK, 'y', 'e', 2.4f, .52f, 2.3f, nullptr, '-', 0, 'a', 0x9cc7c0, 4, 'w', 0x9a9da0, 'a', 0x787e74, {"n D n s b n d n s n p n v", "v n s n d n s b n D n s n"}},
    {"3", "Havre - Caumartin", 'I', 'v', 0, 0, 0xe0a420, 0xf3f0e6, SK_BLACK, 'y', 'e', 2.9f, .5f, 2.1f, nullptr, '-', 0, 'm', 0xe8bd17, 7, 't', 0xe9e7df, 'a', 0xdca22c, {"n D n d n i D n D n v", "v n D n D i n d n D n"}},
    {"3", "Opera", 'I', 'v', 0, 0, 0x8a3f4a, 0xf0ede4, 0x38503e, 'b', 'e', 2.7f, .74f, 2.15f, nullptr, '-', 0, 'a', 0xb3202e, 5, 'w', 0x9a9da0, 'a', 0x5a2530, {"F n F n f n F n F", "f n F n F n F n f"}},
    {"3", "Quatre Septembre", 'P', 'f', 0, 2.95f, 0, 0, SK_BLACK, '-', 'e', 2.43f, .33f, 1.97f, "Quatre-Septembre", 'm', 0xb4b7ba, 'm', 0xf8f4ea, 5, 't', 0x748a30, 'a', 0x7d8a45, {"n D n D b n d n D n i n", "v n D n d n b D n D n"}, 'u'},
    {"3", "Bourse", 'B', 'b', 0, 0, 0, 0, SK_LIGHT, '-', 'e', 1.6f, .41f, 1.97f, nullptr, 'c', 0, 'a', 0xa5cfcb, 5, 'w', 0x9a9da0, 'r', 0xeeeee8, {"n s L n D n s L n p n v", "v n p L n D n s n L s n"}},
    {"3", "Sentier", 'L', 'b', .3f, 0, 0, 0, SK_BLACK, '-', 'w', 1.6f, .43f, 1.85f, nullptr, 'g', 0xb8924a, 'm', 0xefc418, 5, 'w', 0xe8e8e4, 't', 0xe8e8e4, {"n s n p n s n p n s n p n s n p n", "n p n s n p n s n p n s n p n s n"}},
    {"3", "Reaumur - Sebastopol", 'B', 'b', 0, 0, 0, 0, SK_BLUEGREY, 'c', 'e', 2.14f, .79f, 1.95f, "R\303\251aumur -|S\303\251bastopol", 'c', 0, 'a', 0x9cc4b8, 4, 'w', 0x9a9da0, 'r', 0xeeeee8, {"n s j D n p b n s j n s n", "v n s j n D n s j p n s n"}},
    {"3", "Arts et Metiers", 'B', 'f', 0, 0, 0, 0, 0x3c3e3f, '-', 'e', 2.48f, .41f, 1.97f, nullptr, 'k', 0x1f4d3a, 'm', 0x559250, 3, 'f', 0x9a9da0, 'o', 0x1f5a46, {"l D n s l D b n s l p n", "v n s l D n s l D n p l"}},
    {"3", "Temple", 'B', 'b', 0, 0, 0, 0, SK_LIGHT, '-', 'e', 1.53f, .39f, 1.97f, nullptr, 'c', 0, 'w', 0xb0793f, 2, 'f', 0x2a2c2c, 'r', 0xeeeee8, {"n D n p b n D n s n D n", "v n s n D n p n D n s n"}},
    {"3", "Republique", 'B', 'f', 0, 0, 0, 0, 0x77797a, 'y', 'e', 2.0f, .385f, 1.97f, nullptr, 'c', 0, 'm', 0x4672a5, 4, 'b', 0xdcdcd8, 'o', 0x2e3a6b, {"l D n s l b D n s l p n", "v n s l r n D l p n s l"}},
    {"3", "Parmentier", 'B', 'b', 0, 0, 0, 0, 0x8a8b88, '-', 'm', 2.25f, .60f, 1.95f, "PARMENTIER", 'k', 0x1e4a34, 's', 0xeeeae0, 6, 'w', 0x9a9da0, 't', 0xe9e2c8, {"n D n D n s n D n D n s n", "n D o n t o g n D n o g D n"}},
    {"3", "Rue Saint-Maur", 'B', 'b', 0, 0, 0, 0, 0, '-', 'e', 2.06f, .42f, 1.97f, nullptr, 'm', 0xb4b7ba, 'm', 0xff7a10, 9, 't', 0x94532d, 'a', 0x7a3a22, {"n D n D b n D n D v n", "v n D n D n b D n D n"}},
    {"3", "Pere Lachaise", 'I', 'u', 0, 0, 0xe2b400, 0xf3efdf, 0x3c3e3f, 'c', 'e', 2.28f, .355f, 2.2f, nullptr, 'm', 0xb4b7ba, 'a', 0xe6c200, 5, 'w', 0x9a9da0, 'a', 0xc9a800, {"n D n s b n D n s n p n", "v n s n D n p n s n D n"}},
    {"3", "Gambetta", 'P', 'b', 0, 2.75f, 0, 0, SK_GREEN, 'c', 'e', 1.85f, .39f, 1.97f, nullptr, 'c', 0, 'a', 0x8aa51e, 5, 'w', 0x9a9da0, 'm', 0x8b8f92, {"n s n p n s n p n s b n p n", "v n p n s n p n s n p n s n"}},
    {"3bis", "Saint-Fargeau", 'B', 'b', 0, 0, 0, 0, SK_BROWN, '-', 't', 2.9f, .82f, 1.85f, "STFARGEAU", 'h', 0xb98a3e, 'm', 0xf8f4ea, 4, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n s n p n s n p n s n", "n p n s b n p n s n p n"}},
    {"3bis", "Pelleport", 'B', 'b', 0, 0, 0, 0, SK_BROWN, '-', 't', 2.9f, .82f, 1.85f, "PELLEPORT", 'h', 0xb98a3e, 'm', 0xefc418, 4, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n p n s b n p n s n p n", "n s n p n s n b p n s n"}},
    {"3bis", "Gambetta", 'B', 'b', 0, 0, 0, 0, 0, 'c', 'e', 1.7f, .41f, 2.0f, nullptr, '-', 0, 'a', 0xc0121f, 5, 'f', 0x3a3c3e, 'u', 0xd9d9d2, {"", ""}},
    {"4", "Marcadet - Poissonniers", 'B', 'b', 0, 0, 0, 0, 0x3c3e40, 'p', 'e', 1.53f, .54f, 1.93f, "Marcadet|Poissonniers", 'm', 0xb4b7ba, 'a', 0xb90e25, 4, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n V p b V d n V p v V n p V b V n p", "v n V p V b n V d V n p V v V p n V"}, 0, TILE_WHITE, "r", 0, 0x2c62a4},
    {"4", "Chateau Rouge", 'B', 'b', 0, 0, 0, 0, 0x55585a, 'p', 'e', 2.00f, .39f, 1.97f, nullptr, 'm', 0xb4b7ba, 'a', 0xbd122b, 4, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"V n p V b V p n v V d V n b V p V n", "n V p V v n V d V b n V p V n V p V"}, 0, TILE_WHITE, "r", 0, 0x93b583},
    {"4", "Barbes - Rochechouart", 'B', 'b', 0, 0, 0, 0, SK_BLACK, 'p', 'e', 2.30f, .42f, 1.97f, nullptr, 'm', 0xb4b7ba, 'a', 0xb81934, 4, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n V p v V n p I V b n V p V n V", "v n V b V n p I V n V p n v V n V"}, 0, TILE_WHITE, "r3T", 0, 0x71879a},
    {"4", "Gare du Nord", 'B', 'b', .1f, 0, 0, 0, 0x2f3032, 'p', 'e', 2.12f, .40f, 1.97f, nullptr, 'm', 0x2f3134, 'a', 0xeeeae0, 4, 'w', 0x9a9da0, 'p', 0x8d9092, {"v n V d V v n V p b V n v V p V n V", "n V v V p n V b V d n V v V n p V n"}, 0, TILE_WHITE, "", 0, 0xb3202c},
    {"4", "Gare de l'Est", 'B', 'b', 0, 0, 0x4b4f52, 0xe6e3d9, 0x343638, 'p', 'e', 2.10f, .46f, 1.95f, "Gare de l'Est|Verdun", 'm', 0xb4b7ba, 'a', 0xffca09, 4, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n V p V n b V I n p n V p V n v V p", "V n p V v n V I n b n V p V n V p V"}, 0, TILE_WHITE, "r3DT", 0, 0xf0b400},
    {"4", "Chateau d'Eau", 'I', 'b', 0, 0, 0x4a4e51, 0xe4e1d7, SK_BLACK, 'p', 'e', 2.00f, .38f, 2.10f, nullptr, 'm', 0xb4b7ba, 'a', 0xffd30a, 4, 'w', 0x9a9da0, 'p', 0x8d9092, {"V n p V b n V d V n p V v V n p V b", "n V b V p n V v V d n V p V n b V n"}, 0, TILE_WHITE, "", 0, 0x2a62b0},
    {"4", "Strasbourg - Saint-Denis", 'I', 'b', 0, 0, 0x7c8286, 0xe9e6dc, 0x2f3032, 'p', 'e', 2.50f, .48f, 2.09f, nullptr, 'm', 0xb4b7ba, 'a', 0xffd314, 4, 'w', 0x9a9da0, 'p', 0x8d9092, {"n V p v V n p V b V n d V v V n p V", "V v n V p V n b V d V n p V n V v V"}, 0, TILE_WHITE, "", 0, 0x74803c},
    {"4", "Reaumur - Sebastopol", 'I', 'b', 0, 0, 0x33373a, 0xdcd8cc, SK_BLACK, 'p', 'e', 2.40f, .49f, 2.09f, nullptr, 'm', 0x2b2c2f, 'a', 0xffd215, 4, 'w', 0x9a9da0, 'p', 0x8d9092, {"n V X V b X n V X v V n X V n X V b", "X V n X V v v V n X b V X n V X V n"}, 0, TILE_WHITE, "", 0, 0xbd2f23},
    {"4", "Etienne Marcel", 'B', 'b', 0, 0, 0, 0, 0x3c3e40, 'p', 'e', 2.00f, .42f, 1.97f, nullptr, 'm', 0x2f3134, 'a', 0xffd600, 4, 'w', 0x9a9da0, 'p', 0x8d9092, {"V p n V p b V n d V n V p v V n p V", "n V p V n v V p V b n V d V n p V n"}, 0, TILE_WHITE, "", 0, 0x859196},
    {"4", "Odeon", 'B', 'b', 0, 0, 0, 0, 0x2f3032, 'p', 'e', 1.22f, .35f, 1.97f, nullptr, 'm', 0xb4b7ba, 'a', 0xf0e7ce, 4, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n V p V b n V h V n V p v V n p V n", "V n p V n b V p n V h V n p V n V p"}, 0, TILE_WHITE, "r3", 0, 0xc8461e},
    {"4", "Saint-Sulpice", 'B', 'b', 0, 0, 0, 0, 0x2f3032, 'p', 'e', 2.29f, .39f, 1.97f, nullptr, 'm', 0xb4b7ba, 'a', 0x3974bf, 4, 'w', 0x9a9da0, 'p', 0x8d9092, {"n V p b V n p V v V n d V b V n p V", "V b n V p V n v V d V n p V n b V n"}, 0, TILE_WHITE, "", 0, 0x5c6b78},
    {"4", "Saint-Placide", 'B', 'b', .15f, 0, 0, 0, 0x2f3032, 'p', 'e', 2.10f, .39f, 1.97f, nullptr, 'm', 0x2f3134, 'a', 0x3167b3, 4, 'w', 0x9a9da0, 'p', 0x8d9092, {"V b n p V n V v p V n d V b V n p V", "n V p V b n V p V n v V d V n V p n"}, 0, TILE_WHITE, "r", 0, 0xe1aa26},
    {"4", "Montparnasse - Bienvenue", 'B', 'b', 0, 0, 0, 0, 0x2f3032, 'p', 'e', 1.60f, .43f, 1.97f, "Montparnasse|Bienven\303\274e", 'm', 0x3a3c3f, 'a', 0x3e70b4, 4, 'w', 0x9a9da0, 'p', 0x8d9092, {"n X V n b V X V n v V X n V b V n X", "V n X V v n V X V n b V X V n V X n"}, 0, TILE_WHITE, "T", 0, 0xe6e3da},
    {"4", "Vavin", 'B', 'b', 0, 0, 0, 0, 0x77797a, 'p', 'e', 1.22f, .43f, 1.97f, nullptr, 'm', 0xb4b7ba, 'a', 0x487abc, 4, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n V p n V v n V d V n b V p n V v V", "v V n p V n V b n V p V n d V n v V"}, 0, TILE_WHITE, "r", 0, 0xd3b797},
    {"4", "Raspail", 'P', 'b', .7f, 3.20f, 0, 0xa3a29c, SK_BLACK, 'p', 'e', 1.50f, .40f, 1.97f, nullptr, 'm', 0xb4b7ba, 'a', 0xa0d4d7, 4, 'w', 0x9a9da0, 'p', 0x8d9092, {"V n p V b V n d V v n V p V n b V p", "n V b V n p V v V n p V n V d V b n"}, 0, TILE_WHITE, "", 0, 0xbf9655},
    {"4", "Denfert-Rochereau", 'B', 'b', 0, 0, 0, 0, 0x2f3032, 'p', 'e', 1.90f, .62f, 1.93f, "Denfert-Rochereau|Colonel Rol-Tanguy", 'm', 0xb4b7ba, 'a', 0x91ced4, 4, 'w', 0x9a9da0, 'p', 0x8d9092, {"n V p V v n V b V p n V d V n v V n", "V n v V p V n V b n V p V n V d V n"}, 0, TILE_WHITE, "K", 0, 0x8a6338},
    {"4", "Mouton-Duvernet", 'P', 'b', .25f, 3.20f, 0, 0xb4b3ac, 0x2f3032, 'p', 'e', 2.30f, .42f, 1.97f, nullptr, 'm', 0xb4b7ba, 'a', 0x9acace, 4, 'w', 0x9a9da0, 'p', 0x8d9092, {"n V d V n b V p V n V p v V n p V n", "V p n V b V n d V n V p V n v V p V"}, 0, TILE_WHITE, "", 0, 0xae3022},
    {"4", "Alesia", 'B', 'b', 0, 0, 0, 0, 0x2f3032, 'p', 'e', 1.60f, .40f, 1.97f, nullptr, 'm', 0x2f3134, 'a', 0x8dcaca, 4, 'w', 0x9a9da0, 'p', 0x8d9092, {"V X n V b V n X V v V n X V n b V X", "n V X V n V b X n V n X V v V n X V"}, 0, TILE_WHITE, "", 0, 0x739442},
    {"4", "Porte d'Orleans", 'I', 'b', 0, 0, 0x868c8f, 0xf0eee6, 0x2f3032, 'p', 'e', 2.30f, .50f, 2.09f, "Porte d'Orl\303\251ans|G\303\251n\303\251ral Leclerc", 'm', 0xb4b7ba, 'a', 0x78bfc6, 4, 'f', 0x9a9da0, 't', 0x55595c, {"n A p v A n p A n b A n d A n p A n", "A n p A n v p A n p A b n p A n p A"}, 0, TILE_WHITE, "y"},
    {"4", "Chatelet", 'P', 'p', .45f, 3.45f, 0, 0x55524d, 0x2b2b2d, 'p', 'e', 1.75f, .50f, 2.20f, nullptr, 'm', 0xb4b7ba, 'm', 0xe9e5d8, 4, 'w', 0x9a9da0, 'p', 0x8d9092, {"n A p n v A n p I n A n p A n A v n p n A n", "A n p n A v n A p n A I n p A n v A n p n A"}, 0, 0x9a978e, "H"},
    {"4", "Cite", 'B', 'b', .25f, 0, 0, 0, SK_BLACK, 'p', 'g', 1.10f, .46f, 1.97f, "CIT\303\211", 'k', 0x2a6b48, 'h', 0x00603d, 3, 'w', 0x00603d, 'g', 0x19191b, {"n s D b n s n l s n v p n s D n b s n p n s", "n s n l s n v b n s D n s p n s b n D n s n"}, 0, 0xefece2, "3"},
    {"4", "Saint-Michel", 'B', 'b', .15f, 0, 0, 0, 0x2f3032, 'p', 'e', 1.83f, .35f, 1.97f, nullptr, 'm', 0xb4b7ba, 'a', 0xded9ce, 4, 'f', 0x9a9da0, 'p', 0x1b1b1d, {"n s D n v s b n D n l n s p n D b s n p n", "s n D b n s v n D n s n l n p s n b D n s"}, 0, 0xe9e6dc, "K"},
    {"4", "Saint-Germain-des-Pres", 'B', 'b', 0, 0, 0, 0, SK_BLACK, 'p', 'e', 3.36f, .35f, 1.97f, nullptr, 'm', 0x1f1d20, 'a', 0xf0ede4, 5, 'w', 0x9a9da0, 'p', 0x8d9092, {"y n Y b n y n Y v n y n Y b", "n Y b y n Y n v y n Y n b y"}},
    {"4", "Mairie de Montrouge", 'P', 'c', 0, 2.72f, 0, 0xa6a9ac, 0xa9adb0, 'g', 'e', 2.50f, .48f, 1.97f, nullptr, 'm', 0xc9ccce, 'a', 0xfa8217, 4, 'w', 0x9a9da0, 't', 0xc9ccce, {"n V p V b V n d V v V n V p I V n V p V n", "V n p V v V n V d n V b V n V p V n v V p V"}, 0, 0xc2c6c9, "G", 0, 0xa8743f},
    {"4", "Les Halles", 'I', 'u', 0, 0, 0x1c1c1e, 0x121213, 0xb07c35, 'g', 'q', 2.25f, .50f, 2.09f, "Les Halles|Forum", 'm', 0xe2e4e6, 'a', 0xf2c200, 4, 'w', 0x9a9da0, 's', 0xe9e7e0, {"V n p V b V n p p V v V n V p I n V p b V n p V n", "n V p V n v V p p V n b V p V n I V p n V b V n p V"}, 0, 0xe6e3d8, "sW", 0, 0xf1efe8},
    {"6", "Charles de Gaulle - Etoile", 'P', 'f', 0, 2.35f, 0, 0, 0x77797a, 'y', 'e', 1.58f, .27f, 1.97f, "CHARLES DE GAULLE|\303\211TOILE", 'm', 0xb4b7ba, 'm', 0xf08a24, 5, 'b', 0xd0702a, 'c', 0xd0d0ca, {"n D n p n s b n D n p n", "v n p n D a s n b D n p n"}, 'f', 0xe3ab52, "x"},
    {"6", "Kleber", 'B', 'u', 0, 0, 0, 0, SK_BLACK, 'y', 'e', 1.32f, .40f, 1.97f, "KL\303\211BER", 'm', 0xc33a30, 'm', 0x297bc0, 5, 'b', 0x3a3c3e, 'c', 0xe8e8e2, {"n D n p n s b n D n p n s n", "v n p n D n s n b D n p n s n"}, 0, 0xe9dcbd},
    {"6", "Boissiere", 'P', 'b', .2f, 2.95f, 0, 0, SK_BLACK, '-', 'e', 1.60f, .39f, 1.97f, "BOISSI\303\210RE", 'm', 0xa8abae, 'm', 0x488842, 3, 'b', 0x3d7a38, 'r', 0xe8e8e2, {"n s n p n s b n p n s n p n", "v n p n s n p n s n b p n s n"}},
    {"6", "Trocadero", 'P', 'b', 0, 2.95f, 0, 0, SK_GREEN, '-', 'e', 1.75f, .39f, 1.97f, "TROCAD\303\211RO", 'c', 0, 'a', 0x93b929, 5, 'w', 0x9a9da0, 'r', 0xeeeee8, {"n D n p b n s n D n p n", "v n s n D n p n s n b D n"}},
    {"6", "Passy", 'A', 'b', 0, 0, 0x7f8a86, 0xd9dcd6, 0x77797a, '-', 'e', 1.30f, .39f, 1.97f, "PASSY", 'm', 0xb4b7ba, 'm', 0xf4c51d, 4, 'b', 0xd9ab12, 't', 0xd9d9d2, {"n s n p n s n p n s n p n s n", "n p n s n p n s n p n s n p n"}},
    {"6", "Bir-Hakeim", 'G', 'b', 0, 0, 0x676a69, 0xe9e4d2, 0x77797a, 'c', 'e', 1.87f, .52f, 1.97f, "BIR-HAKEIM|Tour Eiffel", 'm', 0xb4b7ba, 'm', 0xefede8, 3, 't', 0xe9e7df, 'b', 0x277eac, {"n s n p n s m p n s n p n", "n p n s n p n s n p n s n"}},
    {"6", "Dupleix", 'G', 'b', 0, 0, 0x676a69, 0xe6e1d0, SK_LIGHT, '-', 'e', 1.37f, .43f, 1.97f, "DUPLEIX", 'c', 0, 'w', 0x692f31, 2, 'f', 0x2a2c2c, 'r', 0xe8e8e2, {"n s n p n s n p n s n p n s n", "n p n s n p n s n p n s n p n"}},
    {"6", "La Motte-Picquet - Grenelle", 'G', 'b', 0, 0, 0x70736f, 0xeae6d8, 0x77797a, '-', 'e', 2.59f, .70f, 1.93f, "LA MOTTE-PICQUET|GRENELLE", 'm', 0xb4b7ba, 'm', 0xeeebe3, 4, 'b', 0xd0d0ca, 'b', 0x288cc4, {"n s n p n s n p n s n", "n p n s n p n s n p n"}},
    {"6", "Cambronne", 'G', 'b', 0, 0, 0x676a69, 0xe9e4d2, SK_GREEN, '-', 'e', 2.18f, .42f, 1.97f, "CAMBRONNE", 'c', 0, 'w', 0x693f32, 2, 'f', 0x2a2c2c, 'b', 0x277eac, {"n s n p n s n p n s n p n", "n p n s n p n s n p n s n"}},
    {"6", "Sevres - Lecourbe", 'G', 'b', 0, 0, 0x676a69, 0xe6e1d0, 0x77797a, '-', 'e', 2.68f, .40f, 1.97f, "S\303\210VRES - LECOURBE", 'm', 0xb4b7ba, 'a', 0xe8e4d8, 4, 'w', 0x9a9da0, 'b', 0x2a86b4, {"n s n p n s n p n s n", "n p n s n p n s n p n"}},
    {"6", "Pasteur", 'B', 'b', 0, 0, 0, 0, SK_GREEN, '-', 'e', 1.37f, .35f, 1.97f, "PASTEUR", 'c', 0, 'a', 0xebe1cb, 5, 'w', 0x9a9da0, 'r', 0xeeeee8, {"n D n p b n s n D n p n s n", "v n s n D n p n s n b D n p n"}},
    {"6", "Montparnasse - Bienvenue", 'P', 'f', 0, 2.20f, 0, 0, 0x77797a, 'y', 'e', 1.90f, .50f, 1.95f, "MONTPARNASSE|BIENVEN\303\234E", 'm', 0xb4b7ba, 'm', 0xd62e22, 5, 'b', 0xb9591f, 'a', 0xc08a30, {"n D n p b n s n D n p n", "v n s n D n p n s n b D n"}, 'f', 0xdb762e},
    {"6", "Edgar Quinet", 'P', 'b', .15f, 2.95f, 0, 0, 0x77797a, '-', 'e', 2.13f, .35f, 1.97f, "EDGAR QUINET", 'c', 0, 'm', 0xde3029, 5, 'w', 0x9a9da0, 'r', 0xeeeee8, {"n D n p b n s n D n p n", "v n s n D n p n s n b D n"}},
    {"6", "Raspail", 'P', 'b', .55f, 2.95f, 0, 0, SK_LIGHT, '-', 'e', 1.30f, .39f, 1.97f, "RASPAIL", 'm', 0xa8abae, 'a', 0x5277af, 7, 'w', 0x9a9da0, 'r', 0xe4e4de, {"n D n p b n D n p n D n p n", "v n p n D n p n D n b p n D n"}},
    {"6", "Denfert-Rochereau", 'B', 'b', 0, 0, 0, 0, 0x3c3e3f, 'y', 'e', 2.59f, .50f, 1.97f, "DENFERT-ROCHEREAU|Colonel Rol-Tanguy", 'c', 0, 'a', 0xed6a23, 5, 'w', 0x9a9da0, 'a', 0x9a501f, {"n D n p b n s n D n p n", "v n s n D n p n s b D n"}},
    {"6", "Saint-Jacques", 'A', 'b', .2f, 0, 0x415c4b, 0xcfd3cb, 0x5c5e5c, '-', 'e', 2.25f, .42f, 1.97f, "SAINT-JACQUES", 'm', 0x415c4b, 'm', 0xa9aca8, 3, 'f', 0x9a9da0, 't', 0xd9d9d2, {"n s n p n s n p n s n p n", "n p n s n p n s n p n s n"}, 0, 0xded3b8},
    {"6", "Glaciere", 'G', 'b', 0, 0, 0x676a69, 0xe9e4d2, 0x77797a, '-', 'e', 1.76f, .41f, 1.97f, "GLACI\303\210RE", 'm', 0xb4b7ba, 'm', 0xce232d, 4, 'b', 0x9b2a2e, 'b', 0x277eac, {"n s n p n s n p n s n p n", "n p n s n p n s n p n s n"}},
    {"6", "Corvisart", 'G', 'b', 0, 0, 0x676a69, 0xe6e1d0, SK_GREYBLUE, '-', 'e', 1.68f, .43f, 1.97f, "CORVISART", 'm', 0xb4b7ba, 'm', 0xefefea, 4, 't', 0xe9e7df, 'r', 0xe8e8e2, {"n s n p n s n p n s n p n", "n p n s n p n s n p n s n"}},
    {"6", "Place d'Italie", 'B', 'b', 0, 0, 0, 0, 0x77797a, 'y', 'e', 2.36f, .50f, 1.97f, "PLACE D'ITALIE", 'c', 0, 'a', 0x4972a5, 5, 'w', 0x9a9da0, 'a', 0x273e68, {"n D n p b n s n D n p n", "v n s n D n p n s b D n"}},
    {"6", "Nationale", 'G', 'b', 0, 0, 0x676a69, 0xe9e4d2, 0x77797a, '-', 'e', 1.85f, .41f, 1.97f, "NATIONALE", 'c', 0, 'w', 0x913639, 2, 'f', 0x2a2c2c, 'b', 0x215380, {"n s n p n s n p n s n p n", "n p n s n p n s n p n s n"}},
    {"6", "Chevaleret", 'G', 'b', 0, 0, 0x676a69, 0xe6e1d0, SK_LIGHT, '-', 'e', 1.98f, .43f, 1.97f, "CHEVALERET", 'm', 0xb4b7ba, 'm', 0xd32028, 4, 'b', 0xa3272b, 'b', 0x277eac, {"n s n p n s n p n s n p n", "n p n s n p n s n p n s n"}},
    {"6", "Quai de la Gare", 'G', 'b', 0, 0, 0x60646a, 0xe2e4e6, 0x77797a, '-', 'e', 2.44f, .43f, 1.97f, "QUAI DE LA GARE", 'm', 0xb4b7ba, 'm', 0xefede8, 4, 'b', 0xd0d0ca, 'b', 0x3b63c8, {"n s n p n s n p n s n", "n p n s n p n s n p n"}, 0, TILE_WHITE, "u"},
    {"6", "Bercy", 'B', 'b', 0, 0, 0, 0, 0x77797a, 'y', 'e', 2.59f, .50f, 1.97f, "BERCY", 'c', 0, 'w', 0x916442, 2, 'w', 0x9a9da0, 't', 0xe8e8e4, {"n D n p b n s n D n p n", "v n s n D n p n s b D n"}},
    {"6", "Dugommier", 'P', 'b', .2f, 2.95f, 0, 0, 0x77797a, '-', 'e', 1.98f, .39f, 1.97f, "DUGOMMIER", 'c', 0, 'm', 0x538342, 4, 'b', 0x2c3a30, 'r', 0xe8e8e2, {"n D n p b n s n D n p n", "v n s n D n p n s n b D n"}},
    {"6", "Daumesnil", 'P', 'b', 0, 2.95f, 0, 0, 0x77797a, 'y', 'e', 1.91f, .54f, 1.95f, "DAUMESNIL|F\303\251lix \303\211bou\303\251", 'c', 0, 'a', 0x8e2738, 5, 'w', 0x9a9da0, 'a', 0x9b2b30, {"n D n p b n s n D n p n", "v n s n D n p n s n b D n"}},
    {"6", "Bel-Air", 'A', 'b', 0, 0, 0x8a8f90, 0xdcded8, 0x3c3e3f, '-', 'e', 1.30f, .39f, 1.97f, "BEL-AIR", 'm', 0xb4b7ba, 'm', 0xee791f, 4, 'b', 0xc8611a, 't', 0xd9d9d2, {"n s n p n s n p n s n p n s n", "n p n s n p n s n p n s n p n"}, 0, TILE_WHITE, "k"},
    {"6", "Picpus", 'P', 'b', .15f, 2.95f, 0, 0, 0x77797a, '-', 'e', 1.42f, .62f, 1.93f, "PICPUS|Courteline", 'm', 0xa8abae, 'a', 0x4973aa, 5, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n D n p n s b n D n p n s n", "v n p n s n D n p n b s n D n"}},
    {"6", "Nation", 'P', 'b', 0, 2.95f, 0, 0, SK_BLACK, 'y', 'e', 1.45f, .50f, 1.95f, "NATION", 'm', 0xb4b7ba, 'm', 0xf08a24, 4, 'b', 0x3a3c3e, 'c', 0xd0d0ca, {"n p n D n p n D n p n D n", "n D n p n D n p n D n p n"}, 0, 0xefe2c4},
    {"14", "Pont Cardinet", 'M', 'v', 0, 0, 0, 0, 0, 'c', 'z', 3.90f, 0.46f, 2.10f, nullptr, 'm', 0xb4b8ba, 'a', 0x96c5cd, 4, 'f', 0x9a9da0, 'e', 0x2a2c2f, {".nATUNTb.AnTNT.vTAnTUN.", "..AnTNTUAnT.bNTAnT.vATn."}, 0, TILE_WHITE, "r"},
    {"14", "Saint-Lazare", 'M', 'v', 0, 0, 0, 0, 0, 'c', 'z', 3.65f, 0.50f, 2.06f, nullptr, 'm', 0xb4b8ba, 'a', 0x5f6468, 5, 'w', 0x9a9da0, 'q', 0x1c1c1e, {".TnANTTUNbTnA.TNvTnANT..", "..nTNATnUTNbATn.TNATvTn."}, 0, TILE_WHITE, "r"},
    {"14", "Madeleine", 'M', 'v', 0, 0, 0, 0, 0, 'c', 'z', 3.35f, 0.50f, 2.06f, nullptr, 'm', 0xb4b8ba, 'b', 0x6e4630, 4, 'w', 0x9a9da0, 'q', 0x1a1b1d, {".bNTn.ATNUTnNTvATnNTA.T.", "..TNAn.TUNATnTNbTnNATvT."}, 0, TILE_WHITE, "r"},
    {"14", "Pyramides", 'M', 'v', 0, 0, 0, 0, 0, 'c', 'z', 2.80f, 0.56f, 2.02f, nullptr, 'm', 0xb4b8ba, 'q', 0x8c4a34, 6, 'w', 0x9a9da0, 'l', 0x2a2b2d, {".nTAnT.TNAUnTbNATnTvAnT.", "..ATnANT.UnTANTnbTAnTN.."}, 0, TILE_WHITE, "r"},
    {"14", "Chatelet", 'M', 'v', 0, 0, 0, 0, 0, 'c', 'z', 2.50f, 0.50f, 1.94f, "Rivoli#Ch\303\242telet", 'm', 0xb4b8ba, 'b', 0x8c4a34, 4, 'w', 0x9a9da0, 'q', 0x26282b, {".nGNGUnG.NGnGbNGnGvNGnG.", "..GnGNGU.nGNGbGnGNGnG.G."}, 0, TILE_WHITE, "r"},
    {"14", "Gare de Lyon", 'M', 'v', 0, 0, 0, 0, 0, 'c', 'z', 3.36f, 0.42f, 2.00f, nullptr, 'm', 0xb4b8ba, 'b', 0xa2714a, 4, 'w', 0x9a9da0, 'l', 0x17181a, {"", ""}},
    {"14", "Bercy", 'M', 'v', 0, 0, 0, 0, 0, 'c', 'z', 2.97f, 0.54f, 2.04f, nullptr, 'm', 0xb4b8ba, 'a', 0xb9bdc0, 5, 'w', 0x9a9da0, 'q', 0x2a2c2f, {".TnNT.UANTnTbNTnA.TNvTn.", "..nTANTUnNT.ATnbNTnTNA.."}, 0, TILE_WHITE, "r"},
    {"14", "Cour Saint-Emilion", 'M', 'v', 0, 0, 0, 0, 0, 'c', 'z', 3.00f, 0.58f, 2.00f, "Cour|Saint-\303\211milion", 'm', 0xb4b8ba, 'q', 0x7d4c34, 6, 'w', 0x9a9da0, 'q', 0x2a2c2f, {"..nATUnTAN.bTnATnTAvnT..", "..TnATN.TnUATnTbANTnAT.."}, 0, TILE_WHITE, "r"},
    {"14", "Bibliotheque Francois Mitterrand", 'M', 'v', 0, 0, 0, 0, 0, 'c', 'z', 2.70f, 0.50f, 1.94f, "Biblioth\303\250que|Fran\303\247ois Mitterrand", 'm', 0xb4b8ba, 'b', 0x945032, 4, 'w', 0x9a9da0, 'q', 0x3a3b3d, {".nAAnTTnAUnAATnbnAAnvTn.", ".AnTTnAAnbTnAAUnTAnAATn."}, 0, TILE_WHITE, "r"},
    {"14", "Olympiades", 'M', 'v', 0, 0, 0, 0, 0, 'c', 'z', 2.80f, 0.56f, 2.04f, nullptr, 'm', 0xb4b8ba, 'q', 0xbf7757, 6, 'w', 0x9a9da0, 'q', 0x8d8f8f, {".nTAnT.UTNAnTbTnATnvTAn.", ".TnAT.nTUATnNTnbATn.TnT."}, 0, TILE_WHITE, "r"},
    {"14", "Maison Blanche", 'M', 'v', 0, 0, 0, 0, 0, 'c', 'e', 3.17f, 0.52f, 2.04f, nullptr, 'm', 0xb4b8ba, 'a', 0xded9cc, 3, 'f', 0x9a9da0, 'q', 0x2b2c2f, {".TnNT.UANTnT.NTnATvNTnT.", ".nTNATnbNT.UTnANTnT.NTn."}, 0, TILE_WHITE, "r"},
    {"9", "Jasmin", 'B', 'b', 0, 0, 0x16246e, 0, 0x6e3a28, '-', 't', 2.68f, .66f, 1.95f, "JASMIN", 'l', 0xb98f35, 'm', 0xd22a1c, 4, 'b', 0x2f3133, 'r', 0xe8e8e2, {"s n p n s n Z n s n p n v s n s", "v n s n p n s n s n Z n p n s n s"}, 0, TILE_WHITE, "r"},
    {"9", "Ranelagh", 'B', 'b', 0, 0, 0x16246e, 0, 0x6e3a28, '-', 't', 2.68f, .66f, 1.95f, "RANELAGH", 'l', 0xb98f35, 'm', 0xd22a1c, 3, 'b', 0x2f3133, 'r', 0xe8e8e2, {"x n s n E n s n p n s n v n s", "x n s n s n Z n p n s n v n s n p"}, 0, TILE_WHITE, "ri"},
    {"9", "La Muette", 'I', 'b', .1f, 0, 0x2c2d30, 0xa3a097, 0x1f5a3f, 'y', 'e', 1.59f, .31f, 2.11f, nullptr, 'm', 0xc9ccce, 'a', 0xa6d81a, 4, 'w', 0x9a9da0, 'p', 0x8f9294, {"J n J v n J n b J n H n J v n J n", "n J n H v n J n J n b J n J v n J"}, 0, TILE_WHITE, "rn"},
    {"9", "Rue de la Pompe", 'B', 'b', 0, 0, 0x16246e, 0, 0x6e3a28, '-', 't', 2.90f, .72f, 2.13f, "^RUE ~de la~ POMPE", 'l', 0xb98f35, 'm', 0xd22a1c, 4, 'b', 0x2f3133, 'r', 0xe8e8e2, {"s n s n Z n s n p n s n s n E n s n p n v s", "v n s n p n s n s n Z n s n s n p n s n s n"}, 0, TILE_WHITE, "r", 0, 0, "Avenue Georges Mandel"},
    {"9", "Trocadero", 'B', 'f', 0, 0, 0, 0, 0x93b52a, '-', 'e', 1.35f, .30f, 1.97f, nullptr, 'm', 0xe4e2d8, 'm', 0x3f9440, 6, 't', 0x93b52a, 'a', 0x55804f, {"n D n s b n D v n s n D n s n p n D n", "v n s n D n b n D n s n p n D v n s n D"}, 'u', TILE_WHITE, "reR", 0, 0, nullptr, 4, 0x93b52a},
    {"9", "Iena", 'B', 'b', 0, 0, 0x16246e, 0, 0x6e3a28, '-', 't', 2.70f, .70f, 1.95f, "I  \303\211  N  A", 'l', 0xb98f35, 'm', 0xd22a1c, 5, 'b', 0xb4b6b6, 'r', 0xe8e8e2, {"s n s n Z n s n s n s n Z n s n v s n s n p", "v n s n s n s n Z n s n s n s n Z n s n s"}, 0, TILE_WHITE, "r"},
    {"9", "Alma - Marceau", 'B', 'b', 0, 0, 0x16246e, 0, 0x29457c, 'y', 't', 2.66f, .70f, 1.95f, "ALMA-MARCEAU", 'l', 0xb98f35, 'm', 0x5b8fdc, 4, 't', 0x29457c, 'a', 0x27406e, {"s n s n b n s n p n v s n s n p n s n s n s", "v n s n p n s n s n b n s n p n s n v s n s"}, 'u', TILE_WHITE, "re2v", 0, 0, nullptr, 4, 0x29457c},
    {"9", "Franklin D. Roosevelt", 'L', 'b', .35f, 0, 0, 0, 0, 'y', 'a', 5.30f, .30f, 2.28f, "F R A N K L I N   D .   R O O S E V E L T", '-', 0, 'm', 0xf5c400, 6, 'b', 0xd9a02e, 'f', 0x8d8f92, {"z k w k z v k z k w z k w v k z", "v z k w z k v z k w k z k z v w"}, 0, 0xc9c6be, "dz"},
    {"9", "Saint-Philippe du Roule", 'B', 'b', 0, 0, 0, 0, 0xcc7436, '-', 'o', 2.48f, .62f, 1.95f, "SAINT PHILIPPE|DU ROULE", 'l', 0xb98f35, 'm', 0xee7418, 4, 't', 0xcc7436, 'a', 0xc25d2c, {"s n s n Z n s n p n s v n s n p n s n s n", "v n s n p n s n s n Z n s n p n s n s n s"}, 'u', TILE_WHITE, "re2", 0, 0, nullptr, 4, 0xcc7436},
    {"9", "Miromesnil", 'P', 'e', .55f, 3.05f, 0, 0xd2cdc0, 0x77797a, 'y', 'e', 1.75f, .38f, 1.99f, nullptr, 'm', 0x9a9c9c, 'm', 0x4f86d6, 4, 'b', 0x2b2d30, 'x', 0xa23c2e, {"n D n s n b D n s n p n v v K n D n s n D n", "n s n D n b s n D n p n v v n s n K D n s n D"}, 0, 0xddd6c8, "drj"},
    {"9", "Saint-Augustin", 'B', 'b', 0, 0, 0x16246e, 0, 0x6e3a28, 'c', 't', 2.70f, .66f, 1.95f, "STAUGUSTIN", 'l', 0xc79a34, 'm', 0xe8632a, 6, 'b', 0x2f3133, 'r', 0xe8e8e2, {"s n s n s n s n p n s n s n s", "n s n s n p n s n s n s n s n v"}, 0, TILE_WHITE, "rg"},
    {"9", "Havre - Caumartin", 'P', 'o', .75f, 3.05f, 0, 0x733a30, 0, 'y', 'e', 2.00f, .30f, 1.99f, nullptr, '-', 0, 'm', 0xf47a1c, 6, 't', 0xd8601e, 'y', 0xb9bbb8, {"n D n s b n p n D n s v n D n", "v n s n D n b s n p n D n s n p"}, 'f', 0xe2671f, "rvm", 0, 0, nullptr, 4, TILE_WHITE},
    {"9", "Chaussee d'Antin - La Fayette", 'P', 'f', 0, 3.05f, 0, 0xdcdad2, 0, '-', 'e', 2.00f, .47f, 1.95f, "Chauss\303\251e d'Antin|La Fayette", 'm', 0xa8abae, 'm', 0x3f64a8, 3, 't', 0x9c4c2b, 'h', 0x8d9092, {"n s n D n b n s n D v n s n p n", "v n s n p n D n b s n D n s n p"}, 0, TILE_WHITE, "rpf"},
    {"9", "Richelieu - Drouot", 'B', 'b', 0, 0, 0x232c8c, 0, 0xe07029, '-', 't', 2.36f, .66f, 1.95f, "^RICHELIEU-DROUOT", 'l', 0xa0803a, 'm', 0xf07a1e, 4, 't', 0xe07029, 'a', 0xb8603a, {"s n p n s n Z n s n s n v p n s n s", "v n s n s n b n p n s n s n K s n s"}, 0, TILE_WHITE, "reR", 0, 0, nullptr, 9},
    {"9", "Grands Boulevards", 'I', 'i', .15f, 0, 0xcfccc2, 0xd8d5cc, 0, '-', 'e', 2.15f, .30f, 2.11f, nullptr, 'm', 0xe4e2d8, 'm', 0x4fae3c, 7, 't', 0x96b32c, 'a', 0x75882f, {"n A n K A n p n b A n K A n A n v K n A n s", "v n A n K A n A n b n p A n K A n A n K n A"}, 0, 0xeeece4, "rec1W"},
    {"9", "Bonne Nouvelle", 'D', 'b', .1f, 0, 0, 0, 0x8a4527, '-', 'd', 2.36f, .54f, 1.97f, "BONNE NOUVELLE", 'l', 0x5a3f22, 'm', 0xb9bcc0, 4, 'b', 0x2f3133, 'p', 0x1b1b1d, {"s n p n s n Z n s n p n s n v s n p n s n", "v n s n p n s n s n Z n p n s n s n p n s"}, 0, TILE_WHITE, "r"},
    {"9", "Strasbourg - Saint-Denis", 'I', 'i', .35f, 0, 0xcfccc2, 0xdad8d0, 0x8a8d8e, 'c', 'e', 1.50f, .55f, 2.09f, "Strasbourg|Saint-Denis", 'm', 0xe4e2d8, 'a', 0xf0cf1a, 5, 'w', 0x9a9da0, 'a', 0xa98d3c, {"n D n s b n D n s n p v n D n s n D n s n", "v n s n D n s n D n b s n D n p n D v n s"}, 0, 0xeae8df, "recW"},
    {"9", "Republique", 'D', 'b', 0, 0, 0, 0, 0x6d747c, '-', 'e', 1.95f, .40f, 1.97f, nullptr, 'm', 0x9a9c9e, 'm', 0xf0b81c, 4, 'b', 0x2f3133, 'a', 0xd8b23f, {"B n s n p n s n D n B n s n p v n s n D n", "n s n D n v s n B n s n p n s n D n B n s"}, 0, TILE_WHITE, "reT"},
    {"9", "Oberkampf", 'B', 'b', 0, 0, 0x16205a, 0, 0x6e3a28, '-', 't', 2.60f, .66f, 1.95f, "OBERKAMPF", 'l', 0xb98f35, 'm', 0xf07a1e, 4, 'b', 0x2f3133, 'r', 0xe8e8e2, {"s n s n E E n s n p n s n s n p n s n v s", "v n s n p n s n b n s n s n p n s n s n s n"}, 0, TILE_WHITE, "rp", 0, 0, nullptr, 5},
    {"9", "Saint-Ambroise", 'B', 'b', 0, 0, 0x1d2556, 0, 0xefede5, 'c', 't', 2.50f, .66f, 1.95f, "^STAMBROISE", 'l', 0xcf9d33, 'a', 0xee6f1e, 4, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"s n p n s n Z n s n s n p n s n v s n s n p", "v n s n s n p n s n b n s n s n p n s n s n"}, 0, TILE_WHITE, "rh", 0, 0, nullptr, 8},
    {"9", "Voltaire", 'B', 'b', 0, 0, 0, 0, 0x6e3a28, '-', 'e', 1.65f, .48f, 1.95f, "Voltaire|L\303\251on Blum", 'l', 0xa98434, 'a', 0xf0d020, 5, 'w', 0x5a5c5e, 'a', 0xcdb02f, {"s n s n p n s n s n p n s n v s n s n p n s n", "s n p n Z B Z n s n p n s n s b n p n v s n s"}, 0, TILE_WHITE, "rep"},
    {"9", "Charonne", 'B', 'b', 0, 0, 0x2f3f97, 0, 0x5a453b, '-', 't', 2.70f, .72f, 2.13f, "CHARONNE", 'l', 0xd2a03a, 'm', 0xf0cf1a, 4, 'b', 0x2f3133, 'r', 0xe8e8e2, {"s n p n s n E n s n s n p n s n v s n s n", "v n s n s n p n s n E n s n p n s n s n s"}, 0, TILE_WHITE, "r", 0, 0, "Place du 8 F\303\251vrier 1962", 9},
    {"9", "Rue des Boulets", 'B', 'b', 0, 0, 0, 0, 0xefede5, '-', 'e', 2.30f, .29f, 1.97f, nullptr, 'm', 0x9a9c9e, 'm', 0xf0cf1a, 4, 'b', 0x2f3133, 't', 0x8f8d88, {"n s n D n Z s n p n D v n s n p n D n s", "v n D n s n p n D n s Z n p n s n D n p"}, 0, TILE_WHITE, "rp"},
    {"9", "Nation", 'B', 'b', .1f, 0, 0, 0, 0xefede5, 'b', 'e', 1.70f, .42f, 1.97f, "Nation|Place des Antilles", 'c', 0, 'a', 0x9bd01e, 4, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n s B n p n s n s n B n p n v s n s n p n", "n p n s n v s n p n B B n s n p n s n s n"}, 0, TILE_WHITE, "rpT"},
    {"9", "Buzenval", 'B', 'f', .15f, 0, 0, 0, 0x85898b, '-', 'e', 1.70f, .41f, 1.97f, nullptr, 'k', 0xcf3b27, 'm', 0xdc3a22, 3, 'w', 0x8a2a1e, 'r', 0xe8e8e2, {"n q n p b n q n q n p n q v n q n p n q n", "v n q n q n p n Z q n q n p n q n b q n p"}, 0, TILE_WHITE, "r"},
    {"11", "Chatelet", 'W', 'b', 0, 0, 0, 0, 0x6fb0d6, 'c', 'q', 2.14f, .43f, 1.97f, "Ch\303\242telet|Seine", 'm', 0xa8abae, 'm', 0x2c2f36, 4, 'b', 0x3a3d42, 'a', 0x255582, {"n D n p v n D n b p n D v n p n D n", "p n d n p p n d n p p n d n p p n p n"}, 0, TILE_WHITE, "T"},
    {"11", "Hotel de Ville", 'B', 'b', 0, 0, 0, 0, 0x3a6a4c, 'c', 't', 2.75f, .70f, 1.93f, "H\303\224TEL DE VILLE", 'h', 0xcb872b, 'm', 0x5183b6, 4, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n s p n s v n p s n b s n p s n", "s n p s n v s n p n s b n s p n"}},
    {"11", "Rambuteau", 'B', 'f', 0, 0, 0, 0, 0x1f4a38, 'c', 's', 2.40f, .60f, 1.95f, "Rambuteau|Centre Pompidou", 'k', 0x2c6a4c, 'm', 0xeff0ed, 5, 'b', 0xe2e3df, 'o', 0x18575a, {"n s p n s I n s p v n s b n s p n", "s n p s n v s n p n s I b n s p n"}, 0, TILE_WHITE, "C"},
    {"11", "Arts et Metiers", 'C', 'r', 0, 0, 0, 0, 0x1c1512, 'h', 'b', 2.60f, .49f, 1.97f, "ARTS ET M\303\211TIERS", '-', 0, 'm', 0x34363a, 4, 'b', 0x7d5a34, 'o', 0x17171a, {"O R O n O R O I n O R O n O R O n O R O n O", "O n O R O n O R O n I O R O n O R O n O R O"}, 0, 0xba6948, "3"},
    {"11", "Republique", 'B', 'f', 0, 0, 0, 0, 0xa32a2c, 'c', 'e', 2.20f, .385f, 1.97f, nullptr, 'k', 0x26262a, 'm', 0xc8262c, 5, 'b', 0xc4c6c8, 'a', 0x812e31, {"n D n v s n D I n s v n D n s n", "v n s D n v s n D n s I n v D n"}, 0, TILE_WHITE, "TR"},
    {"11", "Goncourt", 'B', 'f', 0, 0, 0, 0, 0x2f5a3c, 'c', 'e', 2.20f, .54f, 1.95f, "Goncourt|H\303\264pital Saint-Louis", 'm', 0xc9a14a, 'a', 0xfbd011, 5, 'w', 0x9a9da0, 'o', 0xc9972b, {"n D n s B n s v n D n s n", "s n D n v s n B s n D n s n"}, 0, TILE_WHITE, "C"},
    {"11", "Belleville", 'B', 'b', 0, 0, 0, 0, SK_BROWN, 'c', 't', 2.59f, .66f, 1.93f, "BELLEVILLE", 'h', 0xb5803a, 'a', 0x93b72d, 5, 'w', 0x9a9da0, 'a', 0x215536, {"n s p n s B n s v n s p n s n", "s n p s n v s n p n s B n s n"}},
    {"11", "Pyrenees", 'P', 'b', .30f, 3.20f, 0, 0xdedbd1, 0x3a6a4c, 'c', 'e', 1.68f, .39f, 1.97f, nullptr, 'm', 0xb4b7ba, 'a', 0xf57814, 5, 'w', 0x9a9da0, 'c', 0xd9dad6, {"n s p n s b n D n s v n p s n s", "s n D n s v n p s n b s n D n s"}, 0, TILE_WHITE, "P"},
    {"11", "Jourdain", 'B', 'b', 0, 0, 0, 0, 0x4a4c4e, 'c', 't', 2.44f, .70f, 1.93f, "JOURDAIN", 'h', 0xc89038, 'm', 0x3d8a5c, 4, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n s p n s v n s b n s p n s n", "s n p s n b s n v s n p n s n"}, 0, TILE_WHITE, "TP", 0xe9e6dc},
    {"11", "Place des Fetes", 'B', 'f', 0, 0, 0, 0, 0x5a3a26, 'c', 'e', 2.72f, .40f, 1.97f, "PLACE DES F\303\212TES", 'k', 0x2f6b46, 'm', 0xe9e8e2, 4, 'b', 0xf0efea, 'o', 0x2f6b46, {"n s D n s b n D n s v n s p n", "s n D n s v n s D n b s n p n s"}},
    {"11", "Telegraphe", 'D', 'b', 0, 3.20f, 0, 0, SK_BROWN, 'c', 't', 2.90f, .72f, 1.93f, "T\303\211L\303\211GRAPHE", 'h', 0xb07a34, 'a', 0xffda04, 5, 'w', 0x9a9da0, 'c', 0xc9cbc6, {"n s p n s b n s p v n s p n s n", "s n p s n v s n p s n b s n p s n"}},
    {"8", "Porte Doree", 'B', 'b', 0, 0, 0x1a2870, 0, 0x90452e, '-', 't', 2.60f, .70f, 1.95f, "PORTE DOR\303\211E", 'l', 0xbb9138, 'm', 0xf08024, 3, 'b', 0xc8641a, 'r', 0xe8e8e2, {"s n p n s n s n p n s n Z n s n p n v s n s n p", "v n s n p n s n b n s n p n s n s n p n s n s"}, 0, TILE_WHITE, "r", 0, 0, nullptr, 8},
    {"8", "Michel Bizot", 'B', 'b', .05f, 0, 0x202c78, 0, 0x6b2f22, '-', 't', 2.60f, .75f, 1.93f, "^MICHEL BIZOT", 'l', 0xb08a35, 'm', 0xf07a24, 3, 'b', 0x2b2d30, 'r', 0xe8e8e2, {"n p n s n p n s n Z n p n s n 3 n p n s n v s n p n", "s n p n s n p n v n s n p n Z n s n p n s n p n s"}, 0, TILE_WHITE, "r", 0, 0, nullptr, 9},
    {"8", "Montgallet", 'B', 'b', .05f, 0, 0x1c2c78, 0, 0x6b3022, '-', 't', 2.60f, .75f, 1.93f, "MONTGALLET", 'l', 0xb18a38, 'm', 0xe2231a, 4, 'b', 0xb8221a, 'r', 0xe8e8e2, {"n s n p n s n b n s n p n s n v s n s n", "s n p n s n Z n s n p n s n v n s n p n"}, 0, TILE_WHITE, "rI1", 0, 0, nullptr, 9},
    {"8", "Faidherbe - Chaligny", 'B', 'b', 0, 0, 0x15247a, 0, 0x8c4630, '-', 't', 2.60f, .71f, 1.95f, "^FAIDHERBE-CHALIGNY", 'l', 0xcc9c36, 'm', 0xf58220, 6, 'b', 0x2b2d30, 'r', 0xe8e8e2, {"n s n p n s n E n s n p n s n v s n p n s n", "n s n p n s n b Z n s n p n s n p n s n v s n"}, 0, TILE_WHITE, "rI1", 0, 0, nullptr, 9},
    {"8", "Filles du Calvaire", 'B', 'b', .05f, 0, 0, 0, 0, '-', 'e', 2.20f, .70f, 1.95f, nullptr, 'l', 0xbd9138, 'm', 0x3f7fd0, 4, 'b', 0x2b2d30, 'r', 0xe8e8e2, {"s n s n p n s n s n Z n s n p n s 6 s n v s n s n p", "n s n p n s n s n p n s n b n s n s n p n s n v s n"}, 0, TILE_WHITE, "r"},
    {"8", "Saint-Sebastien - Froissart", 'B', 'b', 0, 0, 0x22307e, 0, 0x7a3d26, '-', 't', 2.60f, .72f, 1.94f, "SAINT-S\303\211BASTIEN|FROISSART", 'l', 0x6b3520, 'a', 0xf07a20, 3, 'w', 0x2b2d30, 'r', 0xe8e8e2, {"n s n p n s n Z n s n p n v n s n p n s n", "n p n s n v n s n p n b n s n p n s n p n"}, 0, TILE_WHITE, "r", 0, 0, nullptr, 7},
    {"8", "Chemin Vert", 'B', 'b', 0, 0, 0x1c2c78, 0, 0x7a3d26, '-', 't', 2.60f, .70f, 1.95f, "CHEMIN VERT", 'l', 0x6b3520, 'w', 0x7d5a96, 1, 'f', 0x1b1c20, 'r', 0xe8e8e2, {"p N p N p n p N Z N p N p 6 p N p n v p N p N p", "N p n p N p N p N b N p n p N p N p v N p n p N"}, 0, TILE_WHITE, "rF", 0, 0, nullptr, 8},
    {"10", "Cardinal Lemoine", 'B', 'b', 0, 0, 0x1c2c78, 0, 0x6b3022, '-', 't', 2.60f, .75f, 1.93f, "CARDINAL LEMOINE", 'l', 0xc09a3c, 'm', 0x3a6cc0, 4, 'b', 0x2b2d30, 'r', 0xe8e8e2, {"n s n p n s n Z n s n p n s n v s n", "s n p n s n E n s n p n s n v s n"}, 0, TILE_WHITE, "r", 0, 0, nullptr, 9},
    {"10", "Maubert - Mutualite", 'B', 'b', .05f, 0, 0x1c2c78, 0, 0x82402f, '-', 't', 2.70f, .77f, 1.92f, "MAUBERT-MUTUALIT\303\211", 'l', 0xbe9538, 'a', 0xf07a24, 5, 'w', 0x2b2d30, 'r', 0xe8e8e2, {"n s n p n s n Z n s n s n p n v s n", "n p n s n Z n s n p n s n v n s n p n"}, 0, TILE_WHITE, "rTAY", 0, 0, nullptr, 8},
    {"10", "Mabillon", 'B', 'b', .08f, 0, 0x1a2870, 0, 0x4d3833, '-', 't', 2.70f, .80f, 1.92f, "MABILLON", 'l', 0xa9843a, 'm', 0xe0301f, 4, 'b', 0xb8221a, 'r', 0xe8e8e2, {"s n p n s 3 n s n p n s n v s n s n", "n s n s n p n b n s n p n v n s n s"}, 0, TILE_WHITE, "r"},
    {"10", "Sevres - Babylone", 'B', 'b', .05f, 0, 0x1a2870, 0, 0x82402f, '-', 't', 2.75f, .83f, 1.92f, "<S\303\210VRES|BABYLONE", 'l', 0xbe9440, 'm', 0x46a83c, 4, 'b', 0x2f7a2c, 'r', 0xe8e8e2, {"n s n p n s n b n s n s n p n s n v", "s n s n p n v v n s n p n s n s n p n"}, 0, TILE_WHITE, "r", 0, 0, nullptr, 5},
    {"10", "Vaneau", 'B', 'b', .1f, 0, 0x1a2870, 0, 0x5f748b, '-', 't', 2.70f, .82f, 1.92f, "VANEAU", 'l', 0xb8913e, 'm', 0x4a8fd8, 4, 'b', 0x3a78bd, 'r', 0xe8e8e2, {"n p n s n Z n s n p n s n v n s n p n", "s n p n s n v n s n Z n p n s n p n s"}, 0, TILE_WHITE, "rv", 0, 0, nullptr, 5},
    {"10", "Duroc", 'B', 'b', 0, 0, 0x1a2870, 0, 0x704632, '-', 't', 2.70f, .80f, 1.92f, "_DUROC", 'l', 0xb58f3c, 'm', 0x2f55a8, 4, 'b', 0x2a4a94, 'r', 0xe8e8e2, {"s n p n s n E n s n p n s n v s n", "n s n p n s n Z n s n p n s n v n s n"}, 0, TILE_WHITE, "r", 0, 0, nullptr, 9},
    {"10", "Segur", 'B', 'b', .1f, 0, 0x1a2870, 0, 0x82402f, '-', 't', 2.70f, .72f, 2.13f, "S\303\211GUR", 'l', 0xb8933f, 'm', 0xe03a26, 4, 'b', 0xb8301f, 'r', 0xe8e8e2, {"n s n p n s n Z n s n p n s n v s n", "s n p n s n b n s n p n s n v n s n p"}, 0, TILE_WHITE, "rBY", 0, 0, "UNESCO", 8},
    {"8", "Boucicaut", 'B', 'b', .05f, 0, 0, 0, 0, '-', 'e', 1.55f, .42f, 1.97f, nullptr, 'm', 0x2b2c2f, 'm', 0xed842f, 4, 't', 0xc96a34, 'a', 0xa85a2a, {"n D n p n D n b n D n p n D n v n D n i n", "v n D n p n D n p i n D n b n D n p n D n"}, 'u', TILE_WHITE, "r"},
    {"8", "Invalides", 'P', 'b', .25f, 3.20f, 0, 0xe9e6dc, 0, '-', 'e', 1.65f, .42f, 1.97f, nullptr, 'm', 0x2a4b8c, 'm', 0x3a5fb0, 3, 't', 0x30549e, 'a', 0x2b4580, {"n s n p n s n s n b n s n p n s n v n s n", "s n p n s n v n s n p n s n b n s n p n s n"}, 0, TILE_WHITE, "rS1"},
    {"8", "Madeleine", 'B', 'b', 0, 0, 0, 0, 0, '-', 'e', 1.55f, .42f, 1.97f, nullptr, 'm', 0x2b2c2f, 'm', 0xffcb18, 4, 't', 0xe0a81c, 'a', 0xbd902b, {"n s n p n s n v v n s n p n s n p n b n s n", ""}, 'u', TILE_WHITE, "r1"},
    {"8", "Madeleine", 'B', 'b', 0, 0, 0, 0, 0, '-', 'e', 1.55f, .42f, 1.97f, nullptr, 'm', 0x2b2c2f, 'm', 0xffcb18, 4, 'b', 0xd9ab12, 'a', 0xbd902b, {"", "n s n s n p n s n b n s n p n s n v v n s n"}, 'u', TILE_WHITE, "r<"},
    {"8", "Richelieu - Drouot", 'B', 'b', 0, 0, 0x1a2870, 0, 0, '-', 't', 2.60f, .72f, 1.94f, "^RICHELIEU-DROUOT", 'l', 0xa8803a, 'm', 0x5482bf, 5, 't', 0x2f4f82, 'a', 0x26375f, {"n s n p n s n s n v v n s n p n s n s n p n s n", "s n p n s n s n p n s n v n s n p n s n s n v s n"}, 'u', TILE_WHITE, "re", 0, 0, nullptr, 9},
    {"8", "Ledru-Rollin", 'B', 'b', .05f, 0, 0x1c2c8a, 0, 0, '-', 't', 2.60f, .75f, 1.93f, "LEDRU ROLLIN", 'l', 0xb08a30, 'm', 0x4a8fe0, 5, 't', 0x3c72b8, 'a', 0x2c4274, {"n s n p n s n Z n s n s n p n s n v s n s n", "s n s n p n s n b n s n p n s n Z n s n v n s n"}, 'u', TILE_WHITE, "re", 0, 0, nullptr, 9},
    {"8", "Daumesnil", 'B', 'b', .05f, 0, 0, 0, 0, 'c', 'e', 1.60f, .53f, 1.95f, "DAUMESNIL||F\303\211LIX \303\211BOU\303\211", 'l', 0xab8a34, 'm', 0x3f82d6, 4, 't', 0x3a62ae, 'a', 0x3059a6, {"s n s n p n s n s n v v v n s n p n s n s n p n s", "n s n p n s n s n b n s n p n s n v v n s n p n s n"}, 's', TILE_WHITE, "re1", 0, 0, nullptr, 4, 0x2c4a86},
    {"8", "Bastille", 'B', 'f', 0, 0, 0, 0, 0, '-', 'e', 1.60f, .39f, 1.97f, nullptr, 'm', 0x9a9c9e, 'm', 0xf58220, 6, 't', 0xc0622f, 'a', 0xbd5c2c, {"n s n p n s n b n s n p n s n v n s n p n", "n p n s n s n v n s n p n b n s n s n p n"}, 0, TILE_WHITE, "reV1R", 0, 0xa5382a},
    {"10", "Gare d'Austerlitz", 'B', 'f', 0, 0, 0, 0, 0x6d7672, '-', 'e', 2.05f, .27f, 2.0f, "GARE D'AUSTERLITZ", 'm', 0x2b2c2f, 'm', 0xc9433a, 4, 'b', 0x2b2d30, 'a', 0x93383c, {"n D p n s n B n p D n s n v n p s n", "n s p n D n v n p s n B n p n D n s n"}, 0, TILE_WHITE, "eqR", 0, 0xa5302a},
    {"10", "Jussieu", 'B', 'f', 0, 0, 0, 0, 0x77797a, '-', 'e', 1.35f, .40f, 1.99f, nullptr, 'm', 0x3a3c3f, 'm', 0x3f78c4, 4, 'f', 0x9a9da0, 'a', 0x2c55a8, {"n s 2 n p n s n 8 n s 2 n p n v v n s n", "n p n s 2 n B n s n p n v n s 2 n p n s n"}, 'f', TILE_WHITE, "eR", 0, 0x2b4fa3, nullptr, 4, 0x2b4fa3},
    {"8", "Felix Faure", 'B', 'b', 0, 0, 0x22307e, 0, 0x6b3a28, '-', 't', 2.20f, .62f, 1.95f, "F\303\211LIX FAURE", 'l', 0x774b32, 'a', 0xacced0, 5, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n s n p n s n v v n s n p n s n s n p n s n", "s n p n s n s n b n s n p n s n v n s n p n s"}, 0, TILE_WHITE, "rF", 0, 0, nullptr, 8},
    {"8", "La Tour Maubourg", 'B', 'b', 0, 0, 0, 0, 0x77797a, '-', 'e', 2.45f, .42f, 1.97f, "La Tour-Maubourg", 'm', 0x7a3a2c, 'm', 0xf68029, 4, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n s n E n s n p n 3 n s n p n s n", "n s n p n 3 n s n v n s n p n s n i n"}, 0, TILE_WHITE, "r"},
    {"8", "Opera", 'P', 'b', 0, 3.05f, 0, 0xefeade, 0x2f5a3c, 'c', 'e', 1.30f, .44f, 1.97f, nullptr, 'm', 0x3a3c3f, 'a', 0xf3832e, 4, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n D n p n s n v v n D n p n b n D n p n s n D n", "n s n D n b n p n D n s n p n D n v n s n p n D n"}, 0, TILE_WHITE, "r"},
    {"8", "Reuilly - Diderot", 'B', 'b', .04f, 0, 0, 0, 0x1f5a3e, 'c', 'e', 2.10f, .36f, 1.98f, nullptr, 'c', 0, 'a', 0x86bd1c, 4, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n s n p n s n Z n s n d n s n v n s n p n s n", "s n d n s n b n s n p n s n v n s n p n s n p"}, 0, TILE_WHITE, "rd"},
    {"10", "Javel - Andre Citroen", 'B', 'b', 0, 0, 0, 0, 0x3f8058, '-', 'e', 2.40f, .30f, 2.0f, nullptr, 'm', 0x2b2c2f, 'm', 0xcbc4b6, 5, 'b', 0x8d9092, 'r', 0xe8e8e2, {"4 n s p n s n 3 n p s n v n s n", "4 n s n p n s n v n s 3 n p n s"}, 0, TILE_WHITE, "3rBv"},
    {"8", "Concorde", 'I', 'q', 0, 0, 0x673a59, 0xf0ede4, 0x77797a, '-', 'e', 2.0f, .32f, 2.11f, "CONCORDE", '-', 0, 'm', 0xaa88cb, 4, 'b', 0xb9b3c4, 'a', 0x3f2a3a, {"n A n 1 n A n 1 n A n v v n 1 n A n", ""}, 0, 0xf2f1ec, "r"},
    {"8", "Concorde", 'I', 'q', 0, 0, 0x673a59, 0xf0ede4, 0x77797a, '-', 'e', 2.0f, .32f, 2.11f, "CONCORDE", '-', 0, 'm', 0xaa88cb, 6, 'b', 0xb9b3c4, 'a', 0x3f2a3a, {"", "n A n A n b n A n A n v n A n A n"}, 0, 0xf2f1ec, "r<"},
    {"8", "Ecole Militaire", 'I', 'b', 0, 0, 0x787c80, 0xe8e4d8, 0x2b6046, '-', 'e', 2.10f, .42f, 2.11f, nullptr, 'm', 0xc4c8ca, 'a', 0xbdde24, 5, 'w', 0x9a9da0, 'j', 0x9a9da0, {"n J n J n b n H n J n J n v n J n", "n J n H n J n v n J n J n b n J n"}, 0, TILE_WHITE, "r"},
    {"10", "Avenue Emile Zola", 'I', 'b', 0, 0, 0x3d5375, 0xf0ede4, 0x2b6046, '-', 'e', 2.40f, .30f, 2.11f, nullptr, 'm', 0x9a9c9e, 'a', 0x5a7fc4, 5, 'w', 0x9a9da0, 't', 0x8f8d88, {"n s n p n s n Z n s n p n v s n", "n s n Z n s n p n s n s n v p n"}, 0, TILE_WHITE, "Or"},
    {"10", "Charles Michels", 'I', 'b', 0, 0, 0x9a9b9d, 0xdedcd2, 0x82402f, 'c', 'e', 2.50f, .35f, 2.11f, nullptr, 'm', 0xc4c8ca, 'a', 0xf0de1e, 5, 'w', 0x9a9da0, 'i', 0x9a9da0, {"n J n H J n Z n J n H n v n J n", "n J n J n v n J H n b n J n J n"}, 0, TILE_WHITE, "rK", 0, 0x3157bd},
    {"8", "Grands Boulevards", 'D', 'b', 0, 0, 0, 0, 0, '-', 'e', 1.95f, .40f, 1.97f, nullptr, 'm', 0x3a3c3f, 'm', 0xff781d, 4, 't', 0xbd3924, 'a', 0xa8301f, {"n s n p n s n b n s n p n s n v n s n p n s n", "n p n s n s n v n s n p n s n b n s n s n p n"}, 0, TILE_WHITE, "r"},
    {"8", "Bonne Nouvelle", 'D', 'b', .25f, 0, 0, 0, 0x6b3a28, '-', 'd', 2.36f, .54f, 1.97f, "BONNE NOUVELLE", 'l', 0xa8782c, 'm', 0xcecdca, 2, 'b', 0x1b1b1d, 'c', 0x17171a, {"n s n p n s n Z n s n p n b n s n v n s n p n s", "s n p n s n b n p n s n Z n s n p n s n v n s n"}, 0, TILE_WHITE, "r"},
    {"8", "Strasbourg - Saint-Denis", 'D', 'b', .08f, 0, 0, 0, 0x4a4c4e, 'c', 'e', 1.40f, .52f, 1.95f, "Strasbourg|Saint-Denis", 'm', 0x2f3032, 'a', 0x8cc21f, 4, 'w', 0x9a9da0, 'a', 0xb9bda2, {"n s n p n s n B n s n p n s n v n s n b n s n", "n p n s n s n v n s n B n s n p n s n b n s n"}, 0, TILE_WHITE, "r"},
    {"=8", "Strasbourg - Saint-Denis", 'D', 'b', 0, 0, 0, 0, 0, '-', '-', 1, 1, 1, nullptr, 'l', 0x8a6c40, '-', 0, 0, 'w', 0, 'a', 0, {"", ""}},
    {"8", "Republique", 'D', 'b', 0, 0, 0, 0, 0, '-', 'e', 1.95f, .40f, 1.97f, nullptr, 'm', 0xdad7cc, 'm', 0xf4c51e, 5, 't', 0xe09a2c, 'a', 0xd9a22a, {"n s n s n p n B n s n s n v v n s n p n s n", "n p n s n s n v n s n p n s n B n s n s n p n"}, 0, TILE_WHITE, "red"},
    {"8", "Lourmel", 'W', 'b', .1f, 0, 0x1a2870, 0, 0x343436, '-', 't', 2.40f, .66f, 1.95f, "LOURMEL", 'l', 0xb8862e, 'm', 0xe9e8e3, 4, 'b', 0x1b1b1d, 'r', 0xe8e8e2, {"n s n p n s n v n s n p n s n b n s n p n s n", "n p n p n p p n p n p p n p n p n p n"}, 0, TILE_WHITE, "r", 0, 0, nullptr, 8},
    {"8", "Balard", 'W', 'b', 0, 0, 0x1a2870, 0, 0x5a3a26, 'c', 't', 2.10f, .62f, 1.95f, "BALARD", 'l', 0x774b32, 'a', 0xfac721, 4, 'b', 0x8d9092, 'c', 0xb9bcbe, {"n p p p n s n Z n p p n s n v n p p n s n", "n n n n n n n"}, 0, TILE_WHITE, "rK", 0, 0, nullptr, 8},
    {"8", "La Motte-Picquet - Grenelle", 'B', 's', 0, 0, 0, 0, 0x6b3a28, '-', 'e', 1.50f, .55f, 1.95f, "La Motte-Picquet|Grenelle", 'm', 0xa9acae, 'a', 0xeac61e, 4, 'w', 0x9a9da0, 't', 0xc9cbc6, {"n s n p n s n p n v K K n s n p n s n p n s n", ""}, 0, TILE_WHITE, "roW"},
    {"8", "La Motte-Picquet - Grenelle", 'B', 's', 0, 0, 0, 0, 0x6d7072, '-', 'e', 1.50f, .55f, 1.95f, "La Motte-Picquet|Grenelle", 'm', 0x3a3c3f, 'a', 0xf47723, 3, 'w', 0x9a9da0, 'a', 0xc8622a, {"", "n s n p n s n v v n s n p n s n p n b n s n"}, 0, TILE_WHITE, "re<"},
    {"10", "La Motte-Picquet - Grenelle", 'D', 's', 0, 0, 0, 0, 0x6d7072, '-', 'e', 1.50f, .55f, 1.95f, "La Motte-Picquet|Grenelle", 'm', 0x3a3c3f, 'a', 0xf47723, 3, 'w', 0x9a9da0, 'a', 0xc8622a, {"n s n p n s n v n s n p n s n", ""}, 0, TILE_WHITE, "re"},
    {"10", "La Motte-Picquet - Grenelle", 'D', 'b', 0, 0, 0x1a2870, 0, 0x4a4c4e, '-', 't', 2.70f, .72f, 1.94f, "LA MOTTE-PICQUET|GRENELLE", 'l', 0xb48f3b, 'm', 0xf07a24, 3, 'b', 0xc8641a, 'a', 0xd96f3c, {"", "n s n p n s n p n v n s n p n s n"}, 0, TILE_WHITE, "re<", 0, 0, nullptr, 8},
    {"10", "Cluny - La Sorbonne", 'U', 'o', .08f, 2.86f, 0, 0xf1efe8, 0x7d8a92, 'c', 'p', 3.0f, .40f, 2.33f, nullptr, '-', 0, 'g', 0x8d8c88, 5, 'f', 0x2a2b2d, 'k', 0xb0b1ad, {"n A 5 n A n 3 n A n 5 n A n", "n 5 A n 3 n A n A 5 n A n"}, 0, 0xf2f0ea, "MrY"},
    {"10", "Odeon", 'B', 'f', 0, 0, 0, 0, 0x2f4a42, 'c', 'e', 1.30f, .38f, 1.99f, nullptr, 'm', 0xe0bd34, 'a', 0xe8cf3a, 5, 'w', 0x2b2d30, 'o', 0xc79f3a, {"n s n p n s n B n s n p n s 3 n v n s n", "s n p n s n v n s n p n s n B n 3 s n"}, 0, TILE_WHITE, "Cr"},
    {"10", "Mirabeau", 'B', 'b', .1f, 0, 0, 0, 0x2f6046, '-', 'e', 1.70f, .40f, 1.97f, nullptr, 'm', 0xa9acae, 'm', 0x3f86d0, 4, 'b', 0x8d9092, 'z', 0x8d9092, {"n p n s n B n p n s n v n p n s n", ""}, 0, TILE_WHITE, "Nqr"},
    {"10", "Eglise d'Auteuil", 'B', 'b', .1f, 0, 0, 0, 0x6f7675, '-', 'e', 2.10f, .36f, 1.98f, "\303\211glise d'Auteuil", 'm', 0xd9d6cc, 'm', 0xf08a2c, 4, 'b', 0x9a9da0, 'r', 0xe8e8e2, {"n s n s n p n B n s n p n Z n s n", ""}, 0, TILE_WHITE, "7r"},
    {"8", "Commerce", 'B', 'b', 0, 0, 0, 0, 0x2a4a38, '-', 'e', 1.55f, .40f, 1.97f, nullptr, 'm', 0xc9cbc8, 'a', 0xbfda23, 5, 'w', 0x9a9da0, 'r', 0xe8e8e2, {"n s n p n s n b n s n p n s n v n s n p n s", "n s n p n s n v n s n p n s n p n s n b n s"}, 0, TILE_WHITE, "Jr"},
    {"8", "Porte de Charenton", 'T', 'f', .22f, 0, 0, 0, 0, '-', 'e', 2.80f, .40f, 2.0f, "PORTE DE CHARENTON", 'm', 0xa9acae, 'm', 0xf58220, 3, 'b', 0xcd6e30, 'a', 0xc8652c, {"d n p n d n p n d n p n d n", "n d n p n d n p n d n p n d"}, 0, 0xeceae2, "Le"},
};
static const HallLook *hallLook(int stn, bool left = false) {  // left: what its left side has of its own, mostly nothing
  static const std::vector<const HallLook *> all = [] {
    const size_t n = gMetro.stn.size();
    std::vector<const HallLook *> o(2 * n, nullptr);
    for (size_t i = 0; i < n; i++)
      for (auto &k : HALL_LOOK)
        if (!strcmp(gMetro.line[gMetro.stn[i].line].name, k.line) && !strcmp(gMetro.stn[i].name, k.name)) o[strchr(k.has, '<') ? i + n : i] = &k;
    return o;
  }();
  return all[left ? stn + all.size() / 2 : stn];
}

// ---- tiles ----
struct HallSkin {
  Finish f;
  vec2 k{1, 1};  // the pattern is drawn for tiles of 0.15 by 0.075 m: so much finer it has to be laid for others
};
// r smooth metal, c metal in level folds, h large courses of masonry, k small ones as smooth as a mirror, a 0.15 x 0.15; b bevelled 0.15 x 0.075, f flat 0.20 x 0.10; without bond, one above the other: u 0.10 wide and 0.20 high, v 0.25 x 0.50, q 0.50 x 0.50, s 0.05 x 0.05. p: paint
// o as f but without bond
// e tiny upright ones, 0.025 x 0.05, in bond
// i 0.0775 wide and 0.1525 high, one above the other
static HallSkin hallSkin(char kind, unsigned col, float worn = 0) {
  auto of = [&](float look, float rough, float w, float h) { return HallSkin{S(col, M_TILE, rough, 0, (look + worn * .4f) / 8), {.15f / w, .075f / h}}; };  // the renderer reads how worn it is from what is over a whole number
  if (kind == 'f') return of(TI_FLAT, .12f, .20f, .10f);
  if (kind == 'u') return of(8, .14f, .10f, .20f);
  if (kind == 'v') return of(8, .12f, .25f, .50f);
  if (kind == 'o') return of(8, .12f, .20f, .10f);
  if (kind == 'e') return of(TI_FLAT, .30f, .025f, .05f);
  if (kind == 'i') return of(8, .12f, .0775f, .1525f);
  if (kind == 'q') return of(8, .12f, .50f, .50f);
  if (kind == 's') return of(8, .16f, .05f, .05f);
  if (kind == 'h') return of(TI_FLAT, .62f, .60f, .30f);
  if (kind == 'k') return of(TI_FLAT, .04f, .16f, .08f);
  if (kind == 'a') return of(8, .22f, .15f, .15f);
  if (kind == 'p') return of(TI_PLASTER, .8f, .15f, .075f);
  if (kind == 'r') return {S(col, M_METAL, .36f, 0, .45f), {1, 1}};
  if (kind == 'c') return {S(col, M_CORRUGATE, .5f), {1, 1}};
  return of(TI_BEVEL, .10f, .15f, .075f);
}

// ---- the shape of a hall across the track ----
static const struct {
  const char *line, *name;
  float deep;  // so far from the far end does it begin
  bool blue;   // panels with a wedge of bright blue and white bars, instead of rows of grey plates and red trim
} HALL_WELL[] = {{"4", "Cite", 12.5f, false}, {"4", "Saint-Michel", 14, true}};  // shafts of iron, sunk from the street when the line was dug under the river
static float hallWell(const char *line, const char *name) {
  for (auto &q : HALL_WELL)
    if (!strcmp(q.line, line) && !strcmp(q.name, name)) return q.deep;
  return 0;
}
struct HallShape {
  float R, L, C, W0, SP, CROWN, RISE, W;  // where the walls stand at the floor, the middle between them, half the way from one to the other; the vault begins at SP and is highest at CROWN
  float E2 = 0;                           // two islands: from the axis to their outer edge
  float eave = 0;                         // L: the outer tracks lie under a level ceiling so high, from BROW to the wall, as passages run above them
  static constexpr float BROW = 7.9f;
  static constexpr float FAR_SEAT = 5.82f;  // L: across, where the seats and boards stand, nearer to the edge that is closed: whoever goes along the platform keeps to 5.1
  bool flat, up, twin = false, air;       // up: the walls stand upright to where the vault begins; twin: C, W0 and W are those of either half
  bool split = false, wide = false;       // the vaults D and W; split: C, W0 and W as for twin; wide: E2 is where the island ends
  float well = 1e9f, wellTop = 0;         // from here to the far end the vault is open to a shaft that high, see HALL_WELL
  static constexpr float TRACK2 = 8.38f;  // two islands: from the axis to the tracks behind them
  char sky = 0;  // in the open: the kind of its roof, G or A
  const ModernHall *mod = nullptr;
  static constexpr float BEND = 1.9f;  // where level concrete comes down to the walls in a curve: how wide
  static float kink(char sky) { return sky == 'G' ? 3.62f : 5.15f; }  // across, where that changes its slope
  static float roofAt(char sky, float v) {
    v = fabsf(v);
    return sky == 'G' ? (v < 3.62f ? lerp(6.05f, 5.05f, v / 3.62f) : lerp(5.05f, 4.0f, (v - 3.62f) / 3.3f)) : v < 5.15f ? lerp(3.15f, 3.95f, (5.15f - v) / 2) : lerp(3.15f, 3.72f, (v - 5.15f) / 1.77f);
  }
  float top(float v) const {
    if (sky) return roofAt(sky, v);
    if (air) return lerp(4.0f, 3.52f, sat((fabsf(v) - 3.05f) / (R - 2.55f)));  // the roof over a platform in the open
    if (mod && modernLevel(*mod)) {
      const float e = mod->roof == 'h' ? sat((BEND - (v > 0 ? R - v : v - L)) / BEND) : 0;
      return CROWN - BEND * (1 - sqrtf(1 - e * e));
    }
    const float x = twin || split ? fabsf(v) - C : v - C;
    if (eave > 0 && fabsf(v) > BROW) return std::min(eave, SP + RISE * sqrtf(std::max(0.f, 1 - x * x / (W * W))));
    return flat ? (fabsf(x) < W0 + .01f ? CROWN : 0) : SP + RISE * sqrtf(std::max(0.f, 1 - x * x / (W * W)));
  }
  // How far up a rod goes that something hangs on, at u along a hall that is half as long as `half`: between beams, and below vaults that cross, the ceiling is higher than top() says. Where it is lower the rest of the rod is hidden.
  float hang(float u, float v, float half) const;
  float out(float y) const { return flat || (up && y < SP) || (mod && modernLevel(*mod)) ? W0 : W * sqrtf(std::max(0.f, 1 - (y - SP) * (y - SP) / (RISE * RISE))); }  // from the middle to the wall at that height
  float wall(float w, float y) const { return air ? (w > 0 ? R : L) : twin || split ? w * (C + out(y)) : C + w * out(y); }
  static HallShape of(const MetroStation &s, bool rer, const HallLook *k, bool flat) {
    HallShape h;
    const bool isle = s.form == 1, one = s.form >= 2, high = k && k->vault == 'U';
    const float G = s.gap * .5f;
    h.twin = k && k->vault == 'T', h.flat = flat, h.up = rer || high, h.air = s.air;
    if (h.air && k && strchr("GA", k->vault)) h.sky = k->vault;
    h.R = h.twin ? 10.28f : isle ? G + 1.9f : rer ? 9.4f : 6.92f, h.L = !one ? -h.R : s.form == 2 ? -G - 1.9f : G - 1.9f, h.C = (h.L + h.R) * .5f, h.W0 = (h.R - h.L) * .5f;
    if (h.split = k && k->vault == 'D'; h.split) h.C = h.W0 = h.R * .5f;
    if (h.wide = k && k->vault == 'W'; h.wide) h.L = -10.28f, h.C = (h.L + h.R) * .5f, h.W0 = (h.R - h.L) * .5f, h.E2 = 7.10f;
    if (h.twin) h.C = h.W0 = h.R * .5f, h.E2 = 7.10f;
    if (h.twin && strchr(k->has, 'L')) h.C = 0, h.W0 = h.R, h.eave = 3.15f;  // both halves meet in its crown
    if (h.mod = k && k->vault == 'M' ? modernHall((int)(&s - gMetro.stn.data())) : nullptr; h.mod) {
      const ModernHall &q = *h.mod;
      h.up = true, h.R = q.right, h.L = -q.left, h.C = (h.L + h.R) * .5f, h.W0 = h.W = (h.R - h.L) * .5f, h.SP = q.spring, h.CROWN = q.crown, h.RISE = h.CROWN - h.SP;
      return h;
    }
    h.SP = high ? 2.85f : rer ? 2.9f : 1.4f, h.CROWN = h.split ? 4.7f : h.wide || h.eave > 0 ? 5.6f : flat ? (rer ? 5.6f : 4.3f) : rer ? 7.1f : high ? 5.45f : isle ? 5.0f : s.form == 2 ? 4.8f : s.form == 3 ? 4.3f : 5.2f;
    if (k)
      if (const float d = hallWell(k->line, k->name); d > 0) h.well = s.half - d, h.wellTop = 11;
    h.RISE = h.CROWN - h.SP, h.W = h.up || flat ? h.W0 : h.W0 / sqrtf(1 - h.SP * h.SP / (h.RISE * h.RISE));
    return h;
  }
};

// ---- what stands where along the walls ----
struct HallSpot {
  char what;
  float u, len;
};
static constexpr float ISLE_MID = 4.95f;  // vault W: how far left of the axis the middle of the island lies
static constexpr float QUAY_SHIFT = 13.2f;  // `J`: so long is the wall that stands where a platform has not begun yet, or has ended
static constexpr float QUAY_GATE = -25.6f;  // `7`: where along the hall the gates stand, halfway between two doors of the train
struct HallSeat {
  float u, v, y;  // where one sits on it, the height above the platform
  float to;       // which way he looks: 1 to the right of the axis, -1 to the left
};
struct HallSet {
  std::vector<HallSpot> side[2];  // the right wall, the left one
  std::vector<HallSeat> seat;
  std::vector<float> row;         // on islands: where along them the rows of seats stand
  float lane = 0;                 // people walk along the platform so far from its edge, 0: as everywhere
};
static bool colours(const HallLook &k) { return k.iron == 0x1f5a46 || k.iron == 0x552537 || strchr(k.has, 'C'); }  // lamp o: the green rail throws four colours, the blue one hardly more than blue
static float hallPitch(const HallLook &k) { return strchr(k.has, '1') ? 1.2f : k.seat == 'a' ? .65f : k.seat == 'w' ? 2.0f : k.seat == 'h' ? 1.15f : .60f; }
static float hallPair(const HallLook &k, int i) { return strchr(k.has, '2') ? .55f * (i / 2 - ((k.row - 1) / 2) * .5f) : 0; }  // so far aside stands seat i of a row that falls into pairs
static float wingWide(const HallLook &k) { return std::max(k.pw + .35f, (k.row - 1) * hallPitch(k) + 1.60f); }
static constexpr float ARCH_WIDE = 2.70f, ARCH_PIER = 1.90f, ARCH_SPRING = 1.30f, ARCH_TOP = 2.20f;  // `a`: so wide is either opening and the pier between them, so high begins its arch and lies its crown
static constexpr float SHELF9 = 1.02f;  // `q`: half the way from the middle of the seats to that of the shelf
static constexpr float LOW9 = 14.0f, PILLAR9 = 1.95f;  // j: from there on the deck lies low; so far behind the edge stand its pillars
static constexpr float STEEL9 = 6.58f;  // z: how far from the axis the steel stands
static float hallLen(const HallLook &k, char c) {
  const bool small = k.vault == 'L' || strchr(k.has, 'L') || k.plate == 'm' || k.lamp == 's' || strchr(k.has, 'H');
  const float one = small ? 3.2f : strchr("hl", k.frame) ? 4.45f : k.frame == '-' ? 4.05f : k.frame == 'm' ? 4.1f : 4.25f;
  switch (c) {
    case '6': return std::max(k.pw, 1.75f) + .1f;
    case '3': return 1.9f;
    case '1': return 4.2f;
    case '5': return 2.4f;
    case '2': return 2.6f;
    case '4': return 14.1f;
    case '8': return 7.2f;
    case 'n': return std::max(k.pw, strchr(k.has, '3') ? 4.25f : k.pw >= 2.35f ? 2.85f : 1.42f) + (k.vault == 'L' ? .1f : .16f);
    case 'l': return std::max(k.pw, 1.75f) + .1f;
    case 'p': case 's': case 'r': return one;
    case 'x': return one;
    case 'Z': return 2.2f;
    case 'E': return 6.1f;
    case 'q': return one;
    case 'H': case 'J': return 4.06f;
    case 'w': case 'z': return 5.72f;
    case 'k': return 2.1f;
    case 'd': case 'D': return one * 2 - .05f;
    case 'b': return 1.9f;
    case 'L': return 3.6f;
    case 'B': return 5.4f;
    case 'v': return 1.4f;
    case 'i': return .95f;
    case 'j': return 3.3f;
    case 'o': return 4.1f;
    case 'g': return 1.5f;
    case 't': return 2.3f;
    case 'f': case 'F': case 'M': return 9.2f;
    case 'A': return (k.row - 1) * hallPitch(k) + (k.seat == 'w' ? 2.0f : .75f);
    case 'N': return std::max(k.pw, (k.row - 1) * .65f + .7f) + .1f;
    case 'S': return 2.3f;
    case 'C': return 3.5f;
    case 'W': case 'Q': return 4.2f;
    case 'e': return 2.95f;
    case 'c': return 3.0f;
    case 'P': return 5.1f;
    case 'K': return 1.1f;
    case 'a': return 2 * ARCH_WIDE + ARCH_PIER + .3f;
    case 'm': return 4.3f;
    case 'T': return 3.5f;
    case 'U': return 2.7f;
    case 'G': return 4.4f;
    case 'V': return wingWide(k) + .16f;
    case 'X': return 3.4f;
    case 'I': return .5f;
    case 'O': return .92f;
    case 'Y': case 'y': return 8.0f;
    case 'h': return 2.3f;
    case 'R': return (k.row - 1) * hallPitch(k) + 1.30f;
  }
  return 1;
}
static const HallSet &hallSet(int stn) {
  static const std::vector<HallSet> all = [] {
    std::vector<HallSet> o(gMetro.stn.size());
    for (int i = 0; i < (int)o.size(); i++) {
      const MetroStation &s = gMetro.stn[i];
      const MetroLine &l = gMetro.line[s.line];
      if (!l.trains) continue;
      HallSet &q = o[i];
      const HallLook *k = hallLook(i);
      const auto &doors = hallDoors(i);
      const HallShape h = HallShape::of(s, l.wide(), k, k && k->vault == 'I');
      const bool isle = s.form == 1;
      auto shut = [&](float a, float b, float w) {  // is there a door in that wall, or a hole before it?
        for (auto &d : doors)
          if ((d.kind == (w > 0 ? HallDoor::RIGHT : HallDoor::LEFT) || ((d.kind == HallDoor::DOWN || d.kind == HallDoor::UP) && (isle || (d.v0 + d.v1) * w > 0))) && std::max(d.u0, d.u1) > a - .3f && std::min(d.u0, d.u1) < b + .3f) return true;
        return false;
      };
      if (isle) q.lane = 1.40f;
      if (h.twin) q.lane = 1.75f;
      if (h.wide) q.lane = 1.30f;
      if (!k) {  // the plain hall: four seats under every name
        const int bays = std::max(1, (int)(s.half / 7.5f + .01f)) | 1;
        for (float w : {1.f, -1.f})
          for (int b = 0; b < bays && !isle && (w > 0 || s.form < 2); b++) {
            const float u = (b - (bays - 1) * .5f) * 15, plate = l.wide() ? 2.2f : 1.5f;
            if (fabsf(u) + plate > s.half - .3f || shut(u - plate, u + plate, w)) continue;
            for (int j = 0; j < 4; j++) q.seat.push_back({u - .9f + j * .6f, h.wall(w, .45f) - w * .26f, .45f, -w});
          }
        for (float u = -s.half + 16; isle && u < s.half - 15; u += 11)
          if (!shut(u - 1.5f, u + 1.5f, 1))
            for (float w : {-1.f, 1.f})
              for (int j = 0; j < 4; j++) q.seat.push_back({u - .9f + j * .6f, w * .22f, .45f, w});
        continue;
      }
      float pitch = hallPitch(*k), y = k->seat == 'a' ? .47f : .45f;
      auto sit = [&](float u, float v, float to) {  // the places of one row
        if (strchr("hq-", k->seat)) return;
        for (int j = 0; j < k->row; j++)
          for (int z = 0; z < (k->seat == 'w' ? 3 : 1); z++)
            if (const float x = u + (j - (k->row - 1) * .5f) * pitch + hallPair(*k, j) + (k->seat == 'w' ? (z - 1) * .6f : 0); fabsf(x) < s.half) q.seat.push_back({x, v, y, to});  // a wide row beside the end wall would run on into the way out
      };
      if (isle || h.twin) {
        for (float u : h.eave > 0 ? std::vector<float>{-40, -25, -8.4f, 8.4f, 25, 40} : h.twin ? std::vector<float>{-24.5f, -8.2f, 10} : std::vector<float>{-23, -8, 8, 23}) {
          if (shut(u - 2.5f, u + 2.5f, 1)) continue;
          q.row.push_back(u);
          if (isle && k->seat == 'b')
            for (float w : {1.f, -1.f}) sit(u, w * .28f, w);
          else if (isle) sit(u, .05f, 1);
          else
            for (float w : {1.f, -1.f}) h.eave > 0 ? sit(u, w * HallShape::FAR_SEAT - .28f, -1), sit(u, w * HallShape::FAR_SEAT + .28f, 1) : sit(u, w * 5.50f, -w);
        }
        if (isle) continue;
      }
      for (int e = 0; e < 2 && h.mod; e++) {  // bay after bay
        const float w = e ? -1.f : 1.f;
        float u = -s.half + 2.5f;
        for (const char *c = k->side[e]; *c; c++) {
          if (*c == ' ') continue;
          if (*c != '.' && u < s.half && !shut(u - 2.3f, u + 2.3f, w)) {
            q.side[e].push_back({*c, u, hallLen(*k, *c)});
            if (strchr("AN", *c)) sit(u, h.wall(w, .5f) - w * (k->seat == 'b' ? .34f : .33f), -w);
          }
          u += 5;
        }
      }
      if (h.mod) continue;
      if (h.wide)  // two rows back to back down the middle of the island
        for (float u : {-24.f, -8.f, 8.f, 24.f})
          for (float w : {1.f, -1.f}) w > 0 ? q.row.push_back(u) : void(), sit(u, -ISLE_MID + w * .28f, w);
      for (int e = 0; e < 2; e++) {
        const float w = e ? -1.f : 1.f;
        if (e && s.form >= 2) continue;
        if (const HallLook *o_ = e ? hallLook(i, true) : nullptr) k = o_, pitch = hallPitch(*k), y = k->seat == 'a' ? .47f : .45f;
        std::vector<vec2> open{{-s.half + .5f, s.half - .5f}};
        if (h.well < s.half) open = {{-s.half + .5f, h.well - .45f}, {h.well + .45f, s.half - .5f}};
        if (strchr(k->has, 'J') && !e) open = {{-s.half + .5f, s.half - QUAY_SHIFT - .5f}};
        if (strchr(k->has, '7')) open = {{-s.half + .5f, QUAY_GATE - 1}, {QUAY_GATE + 1, s.half - .5f}};
        for (auto &d : doors) {
          const float a = std::min(d.u0, d.u1) - .3f, b = std::max(d.u0, d.u1) + .3f;
          if (!shut(a + .31f, b - .31f, w)) continue;
          std::vector<vec2> n;
          for (auto &g : open) {
            if (std::min(g.y, a) - g.x > .5f) n.push_back({g.x, std::min(g.y, a)});
            if (g.y - std::max(g.x, b) > .5f) n.push_back({std::max(g.x, b), g.y});
          }
          open = n;
        }
        std::vector<HallSpot> it;
        float sum = 0, room = 0;
        for (const char *c = k->side[e]; *c; c++)
          if (*c != ' ') it.push_back({*c, 0, hallLen(*k, *c)}), sum += it.back().len;
        for (auto &g : open) room += g.y - g.x;
        while (!it.empty() && sum + .08f * it.size() > room) sum -= it.back().len, it.pop_back();  // too much for it: the last ones stay away
        const float gap = (room - sum) / (it.size() + open.size());
        size_t n = 0;
        for (auto &g : open) {  // in their order, as many into each stretch as go in, with the same space between all of them
          float all_ = 0;
          size_t m = n;
          while (m < it.size() && all_ + it[m].len + std::min(gap, .5f) <= g.y - g.x) all_ += it[m++].len + std::min(gap, .5f);
          float x = 0;
          for (size_t j = n; j < m; j++) x += it[j].len;
          const float free = (g.y - g.x - x) / (m - n + 1);
          x = g.x + free;
          for (; n < m; n++) it[n].u = x + it[n].len * .5f, x += it[n].len + free, q.side[e].push_back(it[n]);
        }
        if (!h.twin)
          for (auto &p : q.side[e])
            if (strchr("sDFANVRyqJz", p.what)) sit(p.u - (p.what == 'R' ? .30f : p.what == 'q' ? SHELF9 : 0), h.wall(w, .5f) - w * (k->seat == 'a' ? .33f : strchr(k->has, 'z') ? h.wall(w, .5f) * w - STEEL9 + .30f : k->on == 't' ? (h.flat ? .36f : .27f) : k->vault == 'L' ? .45f : strchr(k->has, 'H') ? .48f : .30f), -w);
      }
    }
    return o;
  }();
  return all[stn];
}

// ---- what is printed ----
static float printed(const char *say, const char *font, float size);  // both in metro_nine.inc
static void clayLetters(Paint &p, const std::string &say, const char *font, float size, float x0, float x1, float mid, unsigned c);
struct LookArt {
  inline static std::vector<vec4> plate;  // by row of HALL_LOOK
  inline static vec4 map[2], ways, ren, wells, tube, gaps, channel, sickle, rivets, box, long_, letters[2], vend, door, red, papers, potato[2], plant, field, foil[2], fan, warn, alarm, spots, arch, stele, mural[3], garden[3], holes, light, scenes, blue[2], screen[2], memorial, disks, threes, sparks, rings, leaves[3];
  inline static vec4 wing, strips, tray, arm;  // see metro_vaults.inc
  inline static vec4 railing, gate_, ladder;
  inline static vec4 oval, slatted, wheels[2], mesh, patchwork, bird[3], signed_[4], teal;  // see metro_left.inc
  inline static vec4 studs, port, scene[12], gear[2], points, script[3], bust, cloth, plates;
  inline static std::vector<vec4> under;  // by row of HALL_LOOK: the strip under the name
  inline static vec4 clay, crest, cabin[2];  // see metro_nine.inc
  inline static vec4 pairs[2];
  inline static vec4 pane_, lockers;
  inline static vec4 loose[5];
  static bool shines(const HallLook &k) { return k.plate == 'g' || k.plate == 'j' || k.plate == 'z'; }
  static Finish rim(const HallLook &k) {  // the edges of the plate
    switch (k.plate) {
      case 't': return S(0xe9e5d8, M_PLAIN, .2f);
      case 'm': return S(0xe9e2c8, M_PLAIN, .3f);
      case 'g': return S(0x101012, M_PLAIN, .3f);
      case 'j': return S(0x0d3a40, M_PLAIN, .3f);
      case 'v': return S(0x2f6e3c, M_PLAIN, .3f);
      case 'k': return S(0xc9ae78, M_METAL, .3f, 0, .6f);
      case 'z': return S(0xb4b8ba, M_METAL, .3f, 0, .8f);
      case 'b': return S(0xb8925a, M_METAL, .3f, 0, .6f);
      case 'd': return S(0x0c0c0e, M_PLAIN, .2f);
    }
    return S(0x101a52, M_PLAIN, .2f);
  }
  static void letter(Paint &p, const HallLook &k, const char *say) {
    const float w = p.w, h = p.h;
    if (named(p, k, say)) return;
    if (strchr("sqrgjvk", k.plate)) {  // q: after | the part of the station, Rivoli if there is none
      std::vector<std::string> l(1, "");
      for (const char *c = k.text ? k.text : say; *c; c++)
        if (*c == '|') l.push_back("");
        else l.back() += *c;
      const char *font = F_HELV;
      if (k.plate == 'g') return p.all(0x0c0c0e), p.text(l[0].c_str(), F_ROCK, h * .80f, w * .5f, h * .5f, 0xfff4dc, w * .95f);
      if (k.plate == 'k') {
        p.all(0xd9c08c), p.frame(0xa88a50, 1, 2), p.text(l[0].c_str(), font, h * .46f, w * .5f, h * .66f, 0x17150f, w * .94f);
        Rng r(12);  // the same in the letters of four other countries, too small to be read from here
        for (int j = 0; j < 2; j++)
          for (float x = w * .12f; x < w * .88f; x += r.r(h * .06f, h * .11f)) p.fill(0x4c4230, x, h * (.28f - j * .15f), h * .045f, h * r.r(.05f, .085f));
        return;
      }
      if (k.plate == 'j' || k.plate == 'v') return p.all(k.plate == 'j' ? 0x0f4a52 : 0x3a7d48), p.text(l[0].c_str(), font, h * .60f, w * .5f, h * .5f, 0xffffff, w * .90f);
      p.all(0x101d55);
      const float foot = k.plate == 's' ? h * (l.size() > 2 ? .20f : .27f) : k.plate == 'r' ? h * .24f : 0, x0 = k.plate == 'q' ? w * .25f : 0;
      const std::string part = k.plate == 'q' && l.size() > 1 ? l.back() : "Rivoli";
      const int n = std::max(1, (int)l.size() - (k.plate == 's' || k.plate == 'q'));
      for (int i = 0; i < n; i++) p.text(l[i].c_str(), font, (h - foot) * (n > 1 ? .44f : .64f), (x0 + w) * .5f, foot + (h - foot) * (n > 1 ? .72f - i * .44f : .5f), 0xefece4, (w - x0) * .92f);
      if (k.plate == 's') p.fill(0x7a5230, 0, 0, w, foot), p.text(l.back().c_str(), font, foot * .72f, w * .5f, foot * .5f, 0xf4ecdc, w * .9f);
      if (k.plate == 'q') p.fill(part == "Forum" ? 0x6d6a28 : part == "Seine" ? 0x6fa3c8 : 0x0a0f26, 0, 0, x0, h), p.fill(0xefece4, x0 - 1.5f, 0, 1.5f, h), p.text("SECTOR", font, h * .17f, x0 * .5f, h * .74f, part == "Rivoli" ? 0xb9bed8 : 0xefece4, x0 * .8f), p.text(part.c_str(), font, h * .30f, x0 * .5f, h * .38f, 0xefece4, x0 * .84f);
      if (k.plate == 'r') {  // three bars: ways on to other lines and out
        p.fill(0xf2f2ee, 0, 0, w, foot), p.fill(0x101d55, 0, foot - 1.5f, w, 1.5f);
        const bool star = k.text != nullptr;
        const unsigned c[] = {0x0064b0, 0x83c491, 0xe2231a};
        const char *s_[] = {"2", "6", "A"};
        for (int i = 0; i < 3; i++) {
          const float x = w * (.05f + i * .32f), y = foot * .46f, r = foot * .33f;
          p.poly(0x101d55, {{x, y}, {x + r * 1.2f, y + r}, {x + r * 1.2f, y - r}}), p.fill(0x101d55, x + r, y - r * .25f, r * 1.2f, r * .5f);
          if (star) p.disc(c[i], x + r * 4, y, r * 1.1f), p.text(s_[i], font, r * 1.6f, x + r * 4, y, i == 1 ? 0x101010 : 0xffffff);
          else p.text(i == 0 ? "Exit" : i == 1 ? "Tickets" : "Services", font, foot * .58f, x + r * 3, y, 0x101d55, w * .2f, -1);
          if (i) p.fill(0x9fa3a6, w * (.02f + i * .32f), 0, 2, foot - 2);
        }
      }
      return;
    }
    std::string a = k.text ? k.text : say, b;
    if (k.plate == 'z') return band(p, a);
    if (const size_t i = a.find('|'); i != a.npos) b = a.substr(i + 1), a = a.substr(0, i);
    if (k.plate == 'o') return p.all(0x141f66), p.text(a.c_str(), F_HELV, h * .30f, w * .5f, h * .80f, 0xefece4, w * .60f), p.text(b.c_str(), F_HELV, h * .60f, w * .5f, h * .36f, 0xefece4, w * .94f);
    if (k.plate == 'a') return p.text(a.c_str(), F_HELV, h * .98f, w * .5f + 2, h * .5f - 2, 0x3a2c12, w * .98f), p.text(a.c_str(), F_HELV, h * .98f, w * .5f, h * .5f, 0xe2b654, w * .98f);
    if (k.plate == 'd') {  // every letter stands a little higher or lower than the last one, like tall letters on a hill
      float s = h * .74f, all = 0, x = 0;
      for (char c : a) all += printed(std::string(1, c).c_str(), F_COND, s);
      const float fit = std::min(1.f, w * .84f / all);  // some room stays between them
      s *= fit, all *= fit;
      p.all(0x0c0c0e);
      static const float up[] = {.02f, -.05f, .06f, -.02f, .05f, 0, -.05f, .05f, -.03f, .06f, -.05f, .03f, -.02f, .05f};
      const float gap = (w * .93f - all) / std::max<size_t>(1, a.size() - 1);
      x = w * .035f;
      for (size_t i = 0; i < a.size(); i++) {
        const std::string c(1, a[i]);
        p.text(c.c_str(), F_COND, s, x, h * (.5f + up[i % 14]), 0xf4f2ea, 1e9f, -1), x += printed(c.c_str(), F_COND, s) + gap;
      }
      return;
    }
    if (k.plate == 't') {  // square tiles of 15 cm with letters of ivory on them, in a moulding of white clay
      const float e = w * .105f / 2.9f, c = (w - 2 * e) / 18;
      p.all(0xe9e5d8), p.frame(0xb9b4a6, 2, 3), p.fill(k.beam ? k.beam : 0x15264f, e, e, w - 2 * e, h - 2 * e);
      const bool narrow = a[0] == '^', nine = !strcmp(k.line, "9");
      if (narrow) a = a.substr(1);
      const char *font = narrow ? F_COND : F_HELV;
      if (a[0] == 'S' && a[1] == 'T') {
        p.text("S", font, h * .60f, e + c * 1.5f, h * .5f, 0xe4ddcb), p.text("T", font, h * .30f, e + c * 2.75f, h * .62f, 0xe4ddcb);
        if (nine) p.fill(0xe4ddcb, e + c * 2.4f, h * .40f, c * .7f, h * .035f);
        a = a.substr(2), p.text(a.c_str(), font, h * .60f, e + c * 10.6f, h * .5f, 0xe4ddcb, c * 13.6f);
      } else if (nine)
        clayLetters(p, a, font, h * (narrow ? .74f : .66f), e + c * .7f, w - e - c * .7f, h * .5f, 0xe4ddcb);
      else
        p.text(a.c_str(), !strcmp(k.line, "11") ? F_COND : F_HELV, h * (strcmp(k.line, "11") ? .60f : .68f), w * .5f, h * .5f, 0xe4ddcb, c * 16.6f);  // on line 11 tall and narrow
      for (int i = 1; i < 18; i++) p.fill(0x0a1226, e + c * i - 1, e, 2, h - 2 * e, .55f);
      for (int i = 1; i < k.courses; i++) p.fill(0x0a1226, e, e + (h - 2 * e) * i / k.courses - 1, w - 2 * e, 2, .55f);
      return;
    }
    if (k.plate == 'b') {  // cast letters, lit from above
      p.all(0xc09a60), p.frame(0x7a5c34, 1, 2), p.fill(0x100f10, h * .07f, h * .07f, w - h * .14f, h * .86f);
      for (int i = 0; i < 6; i++)
        for (float y : {h * .15f, h * .85f}) p.disc(0xc9a56a, w * (.05f + i * .18f), y, h * .028f), p.disc(0xf4deb0, w * (.05f + i * .18f) - .6f, y + .8f, h * .012f);
      p.text(a.c_str(), F_HELV, h * .50f, w * .5f + 1.5f, h * .5f - 2, 0x5a4020, w * .90f);
      return p.text(a.c_str(), F_HELV, h * .50f, w * .5f, h * .5f, 0xe8c078, w * .90f);
    }
    if (k.plate == 'm') {
      p.all(0xe9e2c8), p.fill(0x3c1414, h * .10f, h * .12f, w - h * .20f, h * .76f);
      return p.text(a.c_str(), F_HELV, h * .56f, w * .5f, h * .5f, 0xe8e07a, w - h * .5f);
    }
    p.all(k.plate == 'w' ? 0xf2f2ee : 0x141f66);
    if (k.plate == 'w') p.fill(0x141f66, h * .07f, h * .07f, w - h * .14f, h * .86f);
    if (b.empty()) return p.text(a.c_str(), F_HELV, h * .66f, w * .5f, h * .5f, 0xefece4, w * .92f);
    const bool same = k.name[0] == 'R' || !strcmp(k.line, "1") || (k.name[0] == 'M' && !strcmp(k.line, "4")) || (!strcmp(k.line, "9") && strchr("CS", k.name[0]));  // two lines of one size, or a small one that leans below a hair of white
    p.text(a.c_str(), F_HELV, h * (same ? .42f : .50f), w * .5f, h * (same ? .73f : .69f), 0xefece4, w * .92f);
    if (same) return p.text(b.c_str(), F_HELV, h * .42f, w * .5f, h * .27f, 0xefece4, w * .92f);
    p.fill(0xefece4, w * .07f, h * .40f, w * .86f, h * .012f + 1);
    p.text(b.c_str(), F_MARK, h * .25f, w * .5f, h * .20f, 0xefece4, w * .86f);
  }
  static void band(Paint &p, std::string a) {  // glass with light behind it, a little brighter along its middle
    const float w = p.w, h = p.h;
    float x0 = 0;
    for (int i = 0; i < 24; i++) p.fill(Kit::hex(lerp(vec3{.075f, .175f, .70f}, vec3{.095f, .235f, .82f}, sinf(PI * (i + .5f) / 24))), 0, h * i / 24, w, h / 24 + 1);
    if (const size_t i = a.find('#'); i != a.npos) {
      x0 = w * .25f, p.fill(0x0d1a6e, 0, 0, x0, h), p.fill(0xffffff, x0 - 1.5f, 0, 1.5f, h);
      p.text("SECTOR", F_HELV, h * .15f, x0 * .5f, h * .74f, 0xc4ccf0, x0 * .8f), p.text(a.substr(0, i).c_str(), F_HELV, h * .28f, x0 * .5f, h * .40f, 0xffffff, x0 * .84f);
      a = a.substr(i + 1);
    }
    if (const size_t i = a.find('|'); i != a.npos) return p.text(a.substr(0, i).c_str(), F_HELV, h * .42f, w * .5f, h * .72f, 0xffffff, w * .92f), p.text(a.substr(i + 1).c_str(), F_HELV, h * .42f, w * .5f, h * .28f, 0xffffff, w * .92f);
    p.text(a.c_str(), F_HELV, h * .62f, (x0 + w) * .5f, h * .5f, 0xffffff, (w - x0) * .92f);
  }
  static void tuber(Paint &p, float x, float y, float r, unsigned c, float a = .3f, float flat_ = .62f) {
    std::vector<vec2> q, z;
    for (int i = 0; i < 22; i++) {
      const float t = TAU * i / 22, R = r * (1 + .06f * sinf(3 * t + x)), u = R * cosf(t), v = R * flat_ * sinf(t);
      q.push_back({x + u * cosf(a) - v * sinf(a), y + u * sinf(a) + v * cosf(a)}), z.push_back({q.back().x * .72f + (x - r * .1f) * .28f, q.back().y * .72f + (y + r * .14f) * .28f});
    }
    p.poly(c, q), p.poly(Kit::hex(rgb(c) * 1.18f), z, .7f);
    for (int i = 0; i < 5; i++) p.disc(Kit::hex(rgb(c) * .62f), x + r * .6f * cosf(i * 2.4f + x), y + r * .36f * sinf(i * 2.4f + x), r * .05f);
  }
  static void paint() {
    struct Sheet {  // all of them are kept back and go on their page by height: that saves a whole page
      struct Job {
        vec4 *to;
        int w, h;
        std::function<void(Paint &)> fn;
      };
      std::vector<Job> job;
      void add(vec4 &to, int w, int h, const std::function<void(Paint &)> &fn) { job.push_back({&to, w, h, fn}); }
      void print() {
        std::stable_sort(job.begin(), job.end(), [](const Job &a, const Job &b) { return a.h > b.h; });
        for (auto &j : job) *j.to = gAtlas.add(j.w, j.h, j.fn);
      }
    } A;
    plate.assign(sizeof HALL_LOOK / sizeof *HALL_LOOK, {});
    under = plate;
    for (int i = 0; i < (int)plate.size(); i++) {
      const HallLook &k = HALL_LOOK[i];
      const char *say = nullptr;
      for (auto &s : gMetro.stn)
        if (!strcmp(gMetro.line[s.line].name, k.line) && !strcmp(s.name, k.name) && gMetro.line[s.line].trains) say = s.print();
      if (say) A.add(plate[i], (int)(k.pw * 205), (int)(k.ph * 205), [i, say](Paint &p) { letter(p, HALL_LOOK[i], say); });
      if (say && k.under) A.add(under[i], 390, 40, [i](Paint &p) { p.all(0x141f66), p.text(HALL_LOOK[i].under, F_MARK, 27, 195, 20, 0xefece4, 366); });
    }
    // light. What is dark on these does not glow
    A.add(ren, 512, 40, [](Paint &p) {  // the reflector unrolled: the tube at its foot; a black rib at every joint
      for (int y = 0; y < 40; y++) p.fill(Kit::hex(lerp(vec3{1, .985f, .94f}, vec3{.70f, .69f, .66f}, powf(y / 39.f, .7f))), 0, y, 512, 1);
      for (int i = 0; i < 4; i++) p.fill(0x17171a, i * 128 + 62, 0, 4, 40);
    });
    A.add(wells, 512, 48, [](Paint &p) {
      p.all(0x1c1c1e);
      for (int i = 0; i < 8; i++)
        for (int j = 0; j < 9; j++) p.fill(Kit::hex(lerp(vec3{.42f, .41f, .39f}, vec3{1, .985f, .94f}, sqrtf(j / 8.f))), i * 64 + 4 + j * 2.2f, 5 + j * 1.5f, 56 - j * 4.4f, 38 - j * 3.f);
    });
    A.add(tube, 512, 14, [](Paint &p) {
      p.all(0xfffdf2);
      for (int i = 0; i < 5; i++) p.fill(0x8c8c88, i * 128 - 5, 0, 10, 14);
    });
    A.add(gaps, 512, 14, [](Paint &p) {
      for (int i = 0; i < 4; i++) p.fill(0xfffdf2, i * 128 + 10, 0, 108, 14), p.fill(0x9a9a96, i * 128 + 10, 0, 5, 14), p.fill(0x9a9a96, i * 128 + 113, 0, 5, 14);
    });
    A.add(channel, 512, 40, [](Paint &p) {
      p.all(0x6e6e6a);
      for (int i = 0; i < 2; i++) p.fill(0x90908a, i * 256 + 4, 6, 168, 28), p.fill(0xfffdf2, i * 256 + 8, 14, 160, 12), p.disc(0x101012, i * 256 + 212, 20, 13), p.disc(0xfff4d8, i * 256 + 212, 20, 5);
    });
    A.add(sickle, 128, 64, [](Paint &p) {
      std::vector<vec2> q;
      for (int i = 0; i <= 14; i++) q.push_back({64 - 60 * cosf(PI * i / 14), 56 - 50 * sinf(PI * i / 14)});
      for (int i = 14; i >= 0; i--) q.push_back({64 - 58 * cosf(PI * i / 14), 60 - 32 * sinf(PI * i / 14)});
      p.poly(0xf4f3ee, q);
    });
    A.add(rivets, 1024, 24, [](Paint &p) {  // the underside of a beam, painted in the colour of what it lies on
      p.all(0xe2e2e2), p.fill(0xb4b4b4, 0, 0, 1024, 2), p.fill(0xffffff, 0, 22, 1024, 2), p.fill(0xc4c4c4, 0, 11, 1024, 2);
      for (int i = 0; i < 1024; i += 16)
        for (float y : {6.f, 18.f}) p.disc(0x8a8a8a, i + 8, y - .8f, 2.9f), p.disc(0xffffff, i + 7.4f, y + .5f, 1.9f);
    });
    // boxes
    auto grille = [](Paint &p, float x, float y, float w, float h) {
      p.fill(0xb9b8b0, x, y, w, h);
      for (float i = y + 2; i < y + h - 1; i += 5) p.fill(0x55554f, x + 2, i, w - 4, 2.4f);
    };
    auto leaf = [&](Paint &p, float x, float w, float h) {  // one leaf of a service box
      p.fill(0xa9a89f, x + 4, 24, 1.6f, h - 34), p.fill(0xa9a89f, x + w - 4, 24, 1.6f, h - 34), p.fill(0xa9a89f, x + 4, h - 11, w - 8, 1.6f);
      grille(p, x + w * .28f, 34, w * .44f, 22), grille(p, x + w * .28f, h - 50, w * .44f, 22), p.fill(0x4a4b4c, x + w - 16, h * .46f, 5, 16);
    };
    A.add(box, 224, 288, [=](Paint &p) {
      p.all(0xeae8e0), p.fill(0x1a1a1b, 0, 0, 224, 15), leaf(p, 0, 112, 288), leaf(p, 112, 112, 288);
      p.fill(0xf2c21a, 38, 176, 34, 30), p.poly(0x1a1a1a, {{48, 180}, {58, 194}, {53, 194}, {62, 203}, {50, 190}, {56, 190}});
    });
    A.add(long_, 560, 256, [=](Paint &p) {
      p.all(0xeae8e0), p.fill(0x1a1a1b, 0, 0, 560, 13);
      for (int i = 0; i < 5; i++) leaf(p, i * 112.f, 112, 256);
    });
    for (int i = 0; i < 2; i++)
      A.add(letters[i], 432, 276, [=](Paint &p) {  // letters far too big for the box they are printed on
        p.all(0xd9d2ea), p.fill(0x3a3b3e, 0, 0, 432, 14);
        p.text(i ? "R" : "B", F_HELV, 400, 62, 130, 0xffffff), p.text(i ? "S" : "O", F_HELV, 400, 232, 158, 0xb5a7d6), p.text(i ? "E" : "U", F_HELV, 400, 392, 118, 0xffffff);
        p.fill(0x3a3b3e, 0, 0, 432, 14), p.fill(0xb9b2cc, 143, 14, 1.6f, 262), p.fill(0xb9b2cc, 287, 14, 1.6f, 262);
      });
    A.add(vend, 200, 288, [](Paint &p) {  // two machines in one case
      p.all(0x62b545), p.fill(0x1b1c1c, 0, 0, 200, 14), p.fill(0x4c9333, 98, 14, 4, 274);
      p.fill(0x0e1114, 12, 92, 78, 176), p.fill(0x12506e, 16, 96, 70, 168), p.disc(0xf6fbff, 51, 196, 26), p.disc(0xe5402f, 51, 196, 18), p.fill(0xf6fbff, 33, 110, 36, 40), p.text("COLD", F_HELV, 17, 51, 242, 0xffffff, 60), p.text("DRINKS", F_HELV, 15, 51, 130, 0x12506e, 34);
      p.fill(0x0c0d0e, 110, 66, 78, 202);
      const unsigned c[] = {0xe5402f, 0xf4c430, 0x3f8fd0, 0xf4f1e8, 0xe87a1e, 0x7a4a28, 0x4aa05a};
      for (int y = 0; y < 6; y++)
        for (int x = 0; x < 5; x++) p.fill(c[(x * 3 + y * 5) % 7], 114 + x * 14.4f, 98 + y * 28.f, 11, 18), p.fill(0x8f9498, 112, 94 + y * 28.f, 74, 3);
      p.fill(0x2a2c2e, 116, 34, 66, 24), p.fill(0x2a2c2e, 26, 34, 54, 24), p.fill(0xdfe3e6, 30, 66, 44, 18);
    });
    A.add(door, 104, 252, [](Paint &p) {
      p.all(0xcfcdc4), p.fill(0xf1f0ea, 5, 0, 94, 247), p.fill(0x8a8c8e, 84, 112, 8, 22), p.fill(0x16357f, 24, 178, 56, 20), p.text("STAFF", F_HELV, 14, 52, 188, 0xffffff, 50), p.fill(0xb0afa8, 12, 14, 80, 46);
    });
    A.add(warn, 150, 38, [](Paint &p) { p.all(0xf2c21a), p.frame(0x17171a, 1.5f, 2), p.text("KEEP OFF THE TRACK", F_HELV, 13, 75, 25, 0x17171a, 138), p.text("Danger of death", F_HELV, 10, 75, 11, 0xb01818, 130); });
    A.add(ways, 560, 34, [](Paint &p) {  // small signs in a row between the name and the maps
      p.all(0xf2f2ee), p.fill(0x141f66, 0, 0, 168, 34), p.fill(0x9fa3a6, 168, 0, 6, 34), p.fill(0x9fa3a6, 380, 0, 6, 34);
      auto arrow = [&](float x, unsigned c) { p.fill(c, x + 6, 15, 14, 4), p.poly(c, {{x, 17}, {x + 9, 25}, {x + 9, 9}}); };
      arrow(8, 0xffffff), p.text("Exit", F_HELV, 22, 40, 17, 0xffffff, 110, -1);
      arrow(184, 0x141f66), p.disc(0x35c5d2, 222, 17, 11), p.text("T", F_HELV, 16, 222, 17, 0xffffff), p.text("Tickets", F_HELV, 20, 242, 17, 0x141f66, 120, -1);
      arrow(396, 0x141f66), p.disc(0x35c5d2, 434, 17, 11), p.text("i", F_HELV, 17, 434, 17, 0xffffff), p.text("Services", F_HELV, 20, 454, 17, 0x141f66, 100, -1);
    });
    A.add(alarm, 144, 46, [](Paint &p) { p.all(0xf2c21a), p.text("ALARM", F_HELV, 30, 72, 23, 0x17171a, 130); });
    // maps: the network, and the streets around
    for (int i = 0; i < 2; i++)
      A.add(map[i], 262, 220, [=](Paint &p) {
        p.all(0xf4f4f1), p.fill(0x9fa3a6, 6, 6, 250, 186), p.fill(i ? 0xefe7d2 : 0xfbfbf8, 9, 9, 244, 180), p.text(i ? "THIS QUARTER" : "THE LINES", F_HELV, 17, 14, 205, 0x141f66, 200, -1);
        auto at = [](float x, float z) { return vec2{12 + (x - MAP_X0) / (MAP_X1 - MAP_X0) * 238, 186 - (z - MAP_Z0) / (MAP_Z1 - MAP_Z0) * 174}; };
        if (!i) {
          for (auto &l : gMetro.line)
            for (float s = 0; s < l.tr.total; s += 60) {
              const vec3 a = l.tr.at(s), b = l.tr.at(std::min(s + 60, l.tr.total));
              p.line(l.col, at(a.x, a.z).x, at(a.x, a.z).y, at(b.x, b.z).x, at(b.x, b.z).y, 2.1f);
            }
          for (auto &s : gMetro.stn) p.disc(0xffffff, at(s.x, s.z).x, at(s.x, s.z).y, 1.1f);
          return;
        }
        Rng r(812);
        CGContextSaveGState(p.g), CGContextClipToRect(p.g, CGRectMake(9, 9, 244, 180));
        for (int j = 0; j < 26; j++) p.line(0xffffff, r.r(0, 262), 0, r.r(0, 262), 200, j < 5 ? 5 : 2);
        for (int j = 0; j < 16; j++) p.line(0xffffff, 0, r.r(0, 200), 262, r.r(0, 200), j < 3 ? 5 : 2);
        p.poly(0xbcd7a5, {{170, 40}, {216, 52}, {208, 96}, {164, 84}}), p.line(0x3f78c0, 0, 70, 262, 128, 3), p.disc(0xd8232a, 126, 98, 6);
        CGContextRestoreGState(p.g);
      });
    A.add(red, 480, 360, [](Paint &p) {  // two large posters and six small ones on a red ground
      p.all(0xa81f2c);
      Rng r(77);
      const unsigned c[] = {0x1f6f8a, 0xf2c14e, 0xf7f3e8, 0x2b2d42, 0xe76f51, 0x6a994e, 0x8d6ba8, 0xf4a7b9};
      const char *say[] = {"JAZZ IN THE YARD", "THE SEAGULL", "OLD MAPS", "FLUTE", "CLAY", "TWO BROTHERS", "NIGHT WALKS", "SILK"};
      for (int i = 0; i < 8; i++) {
        const bool big = i < 2;
        const float x = big ? 24 + i * 118.f : 262 + (i - 2) % 3 * 68.f, y = big ? 96 : 190 - (i - 2) / 3 * 94.f, w = big ? 106 : 58, h = big ? 168 : 82;
        p.fill(0x2a0a0e, x - 3, y - 3, w + 6, h + 6), p.fill(c[i], x, y, w, h);
        for (int j = 0; j < 4; j++) p.disc(c[(i + 2 + j * 3) % 8], x + w * r.r(.25f, .75f), y + h * r.r(.4f, .75f), w * r.r(.08f, .24f), -1, .9f);
        p.text(say[i], F_HELV, big ? 15 : 9, x + w * .5f, y + h * .14f, c[i] == 0xf7f3e8 || c[i] == 0xf2c14e || c[i] == 0xf4a7b9 ? 0x202020 : 0xffffff, w * .88f);
      }
      p.text("ON STAGE AND ON SHOW", F_HELV, 26, 240, 322, 0xffffff, 420), p.text("in the 3rd, 10th and 11th", F_HELV, 17, 240, 40, 0xffdcd8, 420);
    });
    A.add(papers, 520, 210, [](Paint &p) {
      const char *name[] = {"LE CRIEUR", "LA ROTATIVE", "LE PETIT PAV\303\211", "LA PLUME DU SOIR", "LE GRAND TIRAGE"}, *head[] = {"TOWER STANDS", "RIVER RISES", "FIRST TRAIN BELOW", "BALLOON LOST", "PEACE AT LAST"}, *sub[] = {"300 metres of iron", "Boats in the streets", "Ten minutes to Vincennes", "Seen over Montmartre", "Bells all over the city"};
      Rng r(1889);
      for (int i = 0; i < 5; i++) {
        const float x = 6 + i * 104.f;
        p.fill(0x1a1613, x, 4, 92, 202), p.fill(i & 1 ? 0xe6dabc : 0xdccfa9, x + 5, 9, 82, 192);
        p.text(name[i], F_ROCK, 15, x + 46, 188, 0x1c1712, 78), p.fill(0x1c1712, x + 9, 177, 74, 1.4f), p.text(head[i], F_ROCK, 13, x + 46, 166, 0x1c1712, 76), p.text(sub[i], F_ROCK, 7, x + 46, 155, 0x1c1712, 74);
        p.fill(0x8f8468, x + 26, 92, 40, 52), p.disc(0x3a3226, x + 46, 116 + (i & 1) * 6, 13), p.fill(0x5c523c, x + 26, 92, 40, 12);
        for (int k = 0; k < 3; k++)
          for (float y = 15; y < (k == 1 ? 86 : 146); y += 4.2f) p.fill(0x57503f, x + 9 + k * 26, y, r.r(16, 23), 1.6f);
      }
    });
    A.add(potato[0], 660, 210, [](Paint &p) {
      p.all(0xf3ecd6), p.fill(0x2f5a35, 0, 176, 660, 34), p.text("THE LONG WAY OF THE POTATO", F_HELV, 24, 16, 193, 0xf6f0d8, 620, -1), p.line(0x8a5a2c, 20, 104, 640, 104, 5);
      const char *y[] = {"8000 years ago", "about 1570", "1772", "1786", "today"}, *a[] = {"grown high up in the Andes", "comes to Spain by ship", "Parmentier: good to eat!", "a field, guarded by day only", "4000 kinds"};
      for (int i = 0; i < 5; i++) {
        const float x = 66 + i * 132.f;
        p.disc(0x8a5a2c, x, 104, 9), p.text(y[i], F_HELV, 17, x, 84, 0x5a2a18, 124), p.text(a[i], F_HELV, 10.5f, x, 66, 0x3c3428, 126);
        tuber(p, x, 140, 17 + i * 2.f, i & 1 ? 0xc89a54 : 0xb07a3c, i * .5f);
        p.poly(0x5e8f45, {{x - 14, 30}, {x, 52}, {x + 12, 30}, {x, 38}}), p.poly(0x4a7a38, {{x - 24, 18}, {x - 4, 34}, {x, 14}});
      }
    });
    A.add(potato[1], 660, 210, [](Paint &p) {
      p.all(0x3a1416), p.text("WHICH ONE FOR WHAT?", F_HELV, 24, 16, 188, 0xe8e07a, 620, -1);
      const char *n[] = {"BINTJE", "RATTE", "CHARLOTTE", "VITELOTTE", "ROSEVAL", "BELLE DE FONTENAY"}, *a[] = {"fries, mash", "steamed, in its skin", "salad", "purple all through", "roast in the pan", "first of the year"};
      const unsigned c[] = {0xd8b46a, 0xcf9f56, 0xe2c27c, 0x4a2d5c, 0xb0525a, 0xdcbf80};
      for (int i = 0; i < 6; i++) {
        const float x = 58 + i * 109.f;
        p.fill(0xf3ecd6, x - 50, 14, 100, 150), tuber(p, x, 112, i == 1 ? 38 : 35, c[i], i == 1 ? .5f : .2f + i * .1f, i == 1 ? .38f : .68f), p.text(n[i], F_HELV, 15, x, 56, 0x3a1416, 92), p.text(a[i], F_HELV, 10.5f, x, 36, 0x5c4a3a, 92);
      }
    });
    A.add(plant, 320, 320, [](Paint &p) {  // on 14 by 14 tiles
      p.disc(0x24472f, 160, 160, 159), p.disc(0xf0ede2, 160, 160, 153);
      for (int i = 0; i < 9; i++) p.line(0xa08050, 160, 128, 160 + 88 * cosf(PI + .3f + i * .32f), 128 + 88 * sinf(PI + .3f + i * .32f), 2);
      const vec3 t[] = {{104, 92, 21}, {146, 60, 24}, {196, 76, 22}, {222, 104, 17}, {118, 48, 15}, {170, 100, 17}};
      for (auto &q : t) tuber(p, q.x, q.y, q.z, 0xc39550, q.x * .02f);
      p.fill(0x7a5a38, 40, 126, 240, 3);
      for (int s = 0; s < 5; s++) {
        const float a = PI * .5f + (s - 2) * .33f, L = 118 - 12 * abs(s - 2);
        p.line(0x4f7f3e, 160, 128, 160 + L * cosf(a), 128 + L * sinf(a), 5);
        for (int j = 2; j < 7; j++)
          for (float e : {-1.f, 1.f}) {
            const float r = L * j / 6.f, x = 160 + r * cosf(a), y = 128 + r * sinf(a), b = a + e * .95f, l = 31 - j * 2.f;
            p.poly(j & 1 ? 0x5f9148 : 0x3f6f35, {{x, y}, {x + l * .55f * cosf(b + .42f), y + l * .55f * sinf(b + .42f)}, {x + l * cosf(b), y + l * sinf(b)}, {x + l * .55f * cosf(b - .42f), y + l * .55f * sinf(b - .42f)}});
          }
      }
      for (float x : {128.f, 160.f, 190.f}) p.disc(0xf6f2f8, x, 252 - fabsf(x - 160) * .4f, 8), p.disc(0xf0c030, x, 252 - fabsf(x - 160) * .4f, 3);
      for (int i = 1; i < 14; i++) {  // the joints, as far as the picture goes
        const float x = i * 320 / 14.f, r = sqrtf(std::max(0.f, 153.f * 153 - (x - 160) * (x - 160)));
        p.fill(0x6a675c, x, 160 - r, 1.2f, 2 * r, .5f), p.fill(0x6a675c, 160 - r, x, 2 * r, 1.2f, .5f);
      }
    });
    A.add(field, 256, 288, [](Paint &p) {
      for (int i = 0; i < 14; i++) p.fill(Kit::hex(lerp(vec3{.95f, .86f, .66f}, vec3{.48f, .66f, .82f}, i / 13.f)), 0, 130 + i * 11.5f, 256, 12);
      p.fill(0x7f8a4a, 0, 0, 256, 134), p.poly(0x5f7a52, {{0, 128}, {60, 150}, {130, 134}, {190, 156}, {256, 132}, {256, 118}, {0, 118}});
      for (int i = -6; i < 9; i++) p.poly(i & 1 ? 0x6a4c2c : 0x4f7238, {{128 + i * 6.f, 122}, {128 + (i + 1) * 6.f, 122}, {128 + (i + 1) * 46.f, 0}, {128 + i * 46.f, 0}});
      p.poly(0x8f8a80, {{196, 128}, {196, 158}, {210, 172}, {224, 158}, {224, 128}}), p.disc(0xfff3cf, 60, 220, 16);
    });
    for (int i = 0; i < 2; i++)
      A.add(foil[i], 900, 284, [=](Paint &p) {  // a campaign that covers the whole wall
        const unsigned c[2][6] = {{0x1c2a5e, 0xf0563f, 0xf7b538, 0x2a9d8f, 0xf6e7cb, 0x8d3b72}, {0xf6e7cb, 0x2a9d8f, 0x1c2a5e, 0xf7b538, 0xf0563f, 0x8d3b72}};
        p.all(c[i][0]);
        for (int k = 0; k < 9; k++) {  // ribbons that swing along the wall
          std::vector<vec2> q;
          for (int j = 0; j <= 40; j++) q.push_back({j * 22.5f, 142 + (k - 4) * 30 + 64 * sinf(j * .16f + k * .22f + i * 2.f)});
          for (int j = 40; j >= 0; j--) q.push_back({j * 22.5f, 142 + (k - 4) * 30 + 22 + 64 * sinf(j * .16f + k * .22f + .1f + i * 2.f)});
          p.poly(c[i][1 + (k + i) % 5], q);
        }
        for (int k = 0; k < 7; k++) p.disc(c[i][1 + (k * 2 + 1) % 5], 70 + k * 128.f, 60 + (k * 97) % 170, 12 + (k * 5) % 15);
        p.fill(c[i][0], i ? 70 : 420, 84, 400, 116), p.text(i ? "ONE CITY, 1001 STAGES" : "AUTUMN ON STAGE", F_HELV, 40, (i ? 70 : 420) + 200, 158, i ? 0x1c2a5e : 0xf6e7cb, 372), p.text(i ? "seats from 6 euros on the day" : "opera, dance, song - October to December", F_HELV, 19, (i ? 70 : 420) + 200, 114, i ? 0xf0563f : 0xf7b538, 372);
      });
    A.add(fan, 256, 160, [](Paint &p) {  // blue light thrown up a white vault from a mast in the middle
      for (int y = 0; y < 40; y++)
        for (int x = 0; x < 64; x++) {
          const float u = (x - 31.5f) / 32, v = (y + .5f) / 40, wide = .16f + .75f * v, a = expf(-(u * u) / (wide * wide) * 1.1f) * (1 - .45f * v), k_ = sat(a * 1.15f + .22f);
          p.fill(Kit::hex(lerp(vec3{.72f, .78f, .93f}, vec3{.05f, .17f, .86f}, k_)), x * 4, y * 4, 4, 4);
        }
    });
    for (auto &fn_ : {&more, &modern}) fn_([&](vec4 &to, int w, int h, const std::function<void(Paint &)> &fn) { A.add(to, w, h, fn); });
    deep([&](vec4 &to, int w, int h, const std::function<void(Paint &)> &fn) { A.add(to, w, h, fn); });
    left([&](vec4 &to, int w, int h, const std::function<void(Paint &)> &fn) { A.add(to, w, h, fn); });
    nine([&](vec4 &to, int w, int h, const std::function<void(Paint &)> &fn) { A.add(to, w, h, fn); });
    A.print();
  }
  static void more(const std::function<void(vec4 &, int, int, const std::function<void(Paint &)> &)> &add);
  static void modern(const std::function<void(vec4 &, int, int, const std::function<void(Paint &)> &)> &add);  // in metro_modern_kit.inc
  static void deep(const std::function<void(vec4 &, int, int, const std::function<void(Paint &)> &)> &add);  // in metro_vaults.inc
  static void left(const std::function<void(vec4 &, int, int, const std::function<void(Paint &)> &)> &add);  // in metro_left.inc
  static bool named(Paint &p, const HallLook &k, const char *say);                                          // there too: the names of lines 8 and 10 that letter() has no way for
  static void nine(const std::function<void(vec4 &, int, int, const std::function<void(Paint &)> &)> &add);  // in metro_nine.inc
};

struct HallKit {
  Finish wall, floor, edge, band, trim, frame, bed;  // band: the line not to step over; frame: round the posters
  bool flat;                                         // a flat ceiling instead of a vault
  unsigned seat[2], tube;                            // tube: the lamps
  vec2 slab = {1, 1};                                // how the floor is laid
  static const HallKit &of(int) {                    // the plain hall, for every station without a row in HALL_LOOK
    static const HallKit white{tiles(TI_BEVEL, 0xf3f1ea, .10f), tiles(TI_BITUME, 0x57565a, .42f), tiles(TI_BITUME, 0xb9b6ae, .5f), S(0xeceadf, M_PLAIN, .6f), tiles(TI_FLAT, 0xf6f5f1, .14f), S(0xe9e6dd, M_PLAIN, .25f), tiles(TI_BORE, 0x8b867c, .8f), false, {0xe88a1c, 0xeef0f2}, 0xfffdf4};
    return white;
  }
  static HallKit of(const HallLook &k) {
    HallKit o = of(0);
    const bool wet = (strchr("tmodsp", k.lamp) || k.vault == 'I' || strchr(k.has, 'q')) && !strchr("GA", k.vault);  // almost black, and it shines as if it had rained
    o.wall = hallSkin(k.tile, k.wall, k.vault == 'P' ? 0 : k.worn).f, o.flat = k.vault == 'I';
    o.floor = tiles(TI_BITUME, wet ? 0x252427 : 0x39383b, wet ? .18f : .32f), o.edge = tiles(TI_BITUME, 0xe0dcd2, .5f);
    if (k.vault == 'C') o.trim = S(0xe39a48, M_PLAIN, .4f, .05f);  // the ways out glow like amber
    if (strchr(k.has, 'R')) o.trim = S(k.wing ? k.wing : k.skirt, M_TILE, .14f, 0, TI_FLAT / 8.f);
    if (k.floor == 'g' || k.floor == 'p' || k.floor == 'h') {
      const HallSkin f = hallSkin('h', k.floor == 'p' ? 0x4c4a47 : 0x625f59);
      o.floor = f.f, o.floor.rough = .30f, o.slab = f.k;
    }
    if (const ModernHall *q = k.vault == 'M' ? modernLook(k.name) : nullptr) o.floor = S(q->stone, M_TILE, q->floor == 'o' ? .10f : .17f, 0, TI_FLOOR / 8.f), o.wall = S(q->cHigh, M_TILE, .25f, 0, 1), o.trim = S(0xd9d7d0, M_PLAIN, .35f);
    o.band = k.floor == 'c' || k.floor == 'b' || k.floor == 'h' ? hallSkin('s', 0xcbb9a8).f : hallSkin('s', 0x4c4b4e).f;
    return o;
  }
};

// ---- the parts ----
// Tiles laid finer or coarser than the pattern is drawn: everything fn builds.
template <class F> static void laid(MB &m, vec2 k, const F &fn) {
  size_t n = m.out->v.size();
  fn();
  if (k.x != 1 || k.y != 1)
    for (; n < m.out->v.size(); n++) m.out->v[n].uv = {m.out->v[n].uv.x * k.x, m.out->v[n].uv.y * k.y};
}
// A ball of few faces: rings of corners, each turned by half a step against the one before, which is rounder than MB::ball with as many. rings: 2 or 3.
static void orb(MB &m, vec3 c, vec3 r, int seg, int rings, bool shut = true) {
  auto put = [&](vec3 n, float k) { return m.vert(c + n * r * k, {n.x / r.x, n.y / r.y, n.z / r.z}, {0, 0}); };
  auto ring = [&](int j) {
    const float a = rings == 2 ? (j ? .4636f : -.4636f) : (j - 1) * .80f;
    uint32_t v = 0;
    for (int i = 0; i <= seg; i++) {
      const float t = TAU * (i + (j & 1) * .5f) / seg;
      const uint32_t x = put({cosf(a) * cosf(t), sinf(a), cosf(a) * sinf(t)}, 1.04f);  // the corners a little outside it, the faces a little inside
      if (!i) v = x;
    }
    return v;
  };
  const uint32_t low = put({0, -1, 0}, 1);
  uint32_t last = ring(0);
  for (int i = 0; i < seg; i++) m.tri(low, last + i, last + i + 1);
  for (int j = 1; j < rings; j++) {
    const uint32_t b = ring(j);
    for (int i = 0; i < seg; i++)
      if (j & 1) m.tri(last + i, b + i, last + i + 1), m.tri(last + i + 1, b + i, b + i + 1);
      else m.tri(last + i, b + i, b + i + 1), m.tri(last + i, b + i + 1, last + i + 1);
    last = b;
  }
  if (!shut) return;
  const uint32_t top = put({0, 1, 0}, 1);
  for (int i = 0; i < seg; i++) m.tri(top, last + i + 1, last + i);
}

// Takes the faces out again that nobody can see, of closed bodies built since the marks were set. from: the corners of the window, or of the room, everybody looks out of.
struct Unseen {
  Mesh &o;
  const size_t v0, i0;
  explicit Unseen(const MB &m) : o(*m.out), v0(o.v.size()), i0(o.i.size()) {}
  void drop(const MB &m, const std::vector<vec3> &from) {
    std::vector<vec3> eye;
    for (vec3 p : from) eye.push_back(xform(m.X, p));
    std::vector<uint32_t> kept;
    std::vector<int> to(o.v.size() - v0, -1);
    std::vector<Vtx> v;
    for (size_t j = i0; j + 2 < o.i.size(); j += 3) {
      const Vtx &a = o.v[o.i[j]], &b = o.v[o.i[j + 1]], &c = o.v[o.i[j + 2]];
      vec3 n = cross(b.p - a.p, c.p - a.p);
      if (len(n) < 1e-7f) continue;  // the poles of a ball
      if (dot(n, a.n + b.n + c.n) < 0) n = -n;
      bool seen = false;
      for (vec3 p : eye) seen |= dot(n, p - a.p) > 0;
      for (int k = 0; seen && k < 3; k++) {
        int &t = to[o.i[j + k] - v0];
        if (t < 0) t = (int)v.size(), v.push_back(o.v[o.i[j + k]]);
        kept.push_back((uint32_t)(v0 + t));
      }
    }
    o.v.resize(v0), o.i.resize(i0);
    o.v.insert(o.v.end(), v.begin(), v.end()), o.i.insert(o.i.end(), kept.begin(), kept.end());
  }
};

// How far the pieces of a hall may lie beside its bend. In the long one of Nation a little more: at 20 mm it would be cut into 32 pieces, at 27 into 16.
static float hallTol(int stn) { return !strcmp(gMetro.line[gMetro.stn[stn].line].name, "1") ? .027f : .02f; }

// A piece of a hall wall that something flat hangs on: a grid of places, with a line wherever the wall bends there. Its columns count from the left to the right for whoever looks at it, and
// everything is drawn a fixed distance before the wall as it is built.
struct Hung {
  MB &m;
  const HallWall &f;
  std::vector<WayCut> c;
  std::vector<float> y, s, t;  // the heights; the shares of its width and of its height, both measured along the wall
  Hung(WayKit &w, float g, float u, float x0, float x1, float y0, float y1, float tol = .003f) : m(w.m), f(w.face[g < 0]) {  // from x0 to x1 beside u. tol: a bend of the wall in height that matters less is left out
    std::vector<float> x = HallWall::bends(f.go(u, x0), f.go(u, x1), f.u, .003f, [&](float a) { const WayCut e = f.at(a); return e.p + e.r * f.reach; }), h;
    for (vec2 q : f.corner) h.push_back(q.y);
    y = HallWall::bends(y0, y1, h, tol, [&](float a) { return vec3{f.across(a), a, 0}; });
    if (g > 0) std::reverse(x.begin(), x.end());
    for (float a : x) c.push_back(f.at(a));
    s = {0}, t = {0};
    for (size_t i = 0; i + 1 < c.size(); i++) s.push_back(s[i] + len(at(i + 1, 0, 0) - at(i, 0, 0)));
    for (size_t j = 0; j + 1 < y.size(); j++) t.push_back(t[j] + len(at(0, j + 1, 0) - at(0, j, 0)));
    for (float &a : s) a /= s.back();
    for (float &a : t) a /= t.back();
  }
  vec3 at(size_t i, size_t j, float off) const { return WayKit::at(c[i], f.across(y[j]) - f.g * off, RAIL_UP + y[j]); }
  void picture(float off, vec4 uv, const Finish &fi) const {
    m.st = fi, uv = Dig::inner(uv);
    for (size_t j = 0; j + 1 < y.size(); j++)
      for (size_t i = 0; i + 1 < c.size(); i++) m.quadUV(at(i, j, off), at(i + 1, j, off), at(i + 1, j + 1, off), at(i, j + 1, off), {lerp(uv.x, uv.z, s[i]), lerp(uv.y, uv.w, t[j]), lerp(uv.x, uv.z, s[i + 1]), lerp(uv.y, uv.w, t[j + 1])});
  }
  void sheet(float off, const Finish &fi) const {
    m.st = fi;
    for (size_t j = 0; j + 1 < y.size(); j++)
      for (size_t i = 0; i + 1 < c.size(); i++) m.quad(at(i, j, off), at(i + 1, j, off), at(i + 1, j + 1, off), at(i, j + 1, off));
  }
  void edge(float off, const Finish &fi) const {  // what one sees of a board from below and from its two ends
    for (size_t i = 0; i + 1 < c.size(); i++) Dig::face(m, at(i, 0, 0), at(i + 1, 0, 0), at(i + 1, 0, off), at(i, 0, off), {0, -1, 0}, fi);
    for (size_t j = 0; j + 1 < y.size(); j++)
      for (size_t i : {(size_t)0, c.size() - 1}) Dig::face(m, at(i, j, 0), at(i, j, off), at(i, j + 1, off), at(i, j + 1, 0), c[i].ahead() * (i ? -f.g : f.g), fi);
  }
};

struct HallDress {
  typedef std::vector<WayCut> Cuts;
  WayKit &w;
  const HallLook &k;
  const HallShape &h;
  const MetroStation &s;
  const int stn;
  const HallSet &set;
  const vec4 name;  // the picture of its plate
  const float half, E;
  Cuts lip[2];  // the edges of the platforms as they are laid, that on the left second
  const bool spare = strcmp(k.line, "3") && strcmp(k.line, "3bis");  // seats in fewer pieces; the lines that opened before keep theirs
  static constexpr float UP = RAIL_UP;
  const Finish steel = S(0x9a9da0, M_METAL, .35f, 0, .7f), black = S(0x1a1a1c, M_PLAIN, .5f), white = S(0xf1f0ea, M_PLAIN, .2f);
  HallDress(WayKit &w_, const HallLook &k_, const HallShape &h_, int stn_) : w(w_), k(k_), h(h_), s(gMetro.stn[stn_]), stn(stn_), set(hallSet(stn_)), name(LookArt::plate.empty() ? vec4{} : LookArt::plate[&k_ - HALL_LOOK]), half(s.half), E(s.edge()) {}

  float part(float u) const { return (u / half + 1) * .5f; }
  Cuts along(float a, float b) const { return w.span(part(a), part(b), hallTol(stn)); }
  Dig here(float u) const {  // along, up from the platforms, across
    const WayCut c = w.cut(part(u));
    return Dig(w.k, c.p + vec3{0, UP, 0}, atan2f(-c.r.x, c.r.z));
  }
  float edge(float g, float x, float by) const {  // how far across the edge lies `by` metres from x, in the frame of here(x): in a bend it is laid in short straight pieces, and near the ends it gives way
    const Cuts &c = lip[g < 0];
    const WayCut o = w.cut(part(x)), e = w.cut(part(x + by));
    size_t i = 1;
    while (i + 1 < c.size() && c[i].s < e.s) i++;
    if (i >= c.size()) return g * E;
    const vec3 a = WayKit::at(c[i - 1], g * c[i - 1].g * .5f, 0), b = WayKit::at(c[i], g * c[i].g * .5f, 0);
    const float v = dot(a + (b - a) * ((e.s - c[i - 1].s) / (c[i].s - c[i - 1].s)) - o.p, o.r);
    return fabsf(v - g * E) < .002f ? g * E : v;
  }
  float V(float g, float y) const { return h.wall(g, y); }
  static Finish print(float em, float rough = .45f) { return S(0xffffff, M_SIGN, rough, em); }  // rough over .68: seen from behind as well

  // A picture. a: its lower left corner for whoever looks at it from the side `to`.
  static void pane(MB &m, vec3 a, vec3 b, vec3 c, vec3 e, vec3 to, vec4 uv) {
    if (dot(cross(b - a, e - a), to) < 0) std::swap(a, b), std::swap(c, e), std::swap(uv.x, uv.z);
    m.quadUV(a, b, c, e, uv);
  }
  // A board on the wall of side g, its middle x beside u: its picture, and its edges in f. y0, y1: from which height to which.
  void slab(float u, float x, float g, float wide, float y0, float y1, float out, vec4 uv, float em, const Finish &f) const {
    const Hung h(w, g, u, x - wide * .5f, x + wide * .5f, y0, y1, .022f);
    h.picture(out, uv, print(em)), h.edge(out, f);
  }
  void paper(float u, float x, float g, float wide, float y0, float y1, float off, vec4 uv, const Finish &f) const { Hung(w, g, u, x - wide * .5f, x + wide * .5f, y0, y1).picture(off, uv, f); }
  void rod(Dig &d, float x, float v, float y0, float y1, float r, const Finish &f) const {  // thin: two blades that cross
    d.m.st = f;
    d.m.quad({x - r, y0, v}, {x + r, y0, v}, {x + r, y1, v}, {x - r, y1, v});
    d.m.quad({x, y0, v - r}, {x, y0, v + r}, {x, y1, v + r}, {x, y1, v - r});
  }
  // A half-round moulding along a closed line on the wall.
  struct Knot {
    vec3 p, o, n;  // o: outwards in the plane of the wall, longer at a corner; n: into the hall
  };
  static void bead(MB &m, const std::vector<Knot> &e, float r, const Finish &f, float high = .8f, float back = 0) {
    m.st = f;
    uint32_t last = 0;
    for (size_t i = 0; i <= e.size(); i++) {
      const Knot &q = e[i % e.size()];
      const uint32_t b = m.vert(q.p - q.o * r, norm(q.n * .5f - q.o), {0, 0});
      m.vert(q.p + q.n * (r * high), q.n, {0, 0}), m.vert(q.p + q.o * r - q.n * back, norm(q.n * .5f + q.o), {0, 0});
      for (uint32_t j = 0; i && j < 2; j++) m.tri(last + j, b + j, b + j + 1), m.tri(last + j, b + j + 1, last + j + 1);
      last = b;
    }
  }
  // A sheet of paper on the wall that bends with it, and what frames it. off: how far before the wall it hangs.
  void poster(float u, float x, float g, vec4 uv, float W, float H, float foot, char frame, float off = .03f) const {
    const HallWall &f_ = w.face[g < 0];
    const float X = W * .5f, top = f_.up(foot, H);
    MB &m = w.m;
    if (frame == 'm') {  // a sheet of metal behind it, a little larger
      Hung(w, g, u, x - X - .05f, x + X + .05f, foot - .05f, f_.up(top, .05f)).sheet(off, S(k.rim, M_METAL, .4f, 0, .6f));
    } else if (frame != '-') {
      const float r = frame == 'g' ? .045f : frame == 'o' ? .08f : frame == 'h' ? .085f : frame == 'l' ? .10f : .055f;
      const Finish f = frame == 'g' ? S(k.rim, M_METAL, .3f, 0, .85f) : frame == 'c' ? S(0xf6f4ee, M_PLAIN, .12f) : S(k.rim, M_PLAIN, frame == 'o' ? .5f : .2f);
      const Hung h(w, g, u, x - X - r, x + X + r, foot - r, f_.up(top, r));  // along the middle of the moulding
      const size_t I = h.c.size() - 1, J = h.y.size() - 1;
      auto rise = [&](size_t j) { return norm(h.at(0, std::min(j + 1, J), 0) - h.at(0, j ? j - 1 : 0, 0)); };  // up along the wall
      auto in = [&](size_t i, size_t j) {
        const vec3 a = rise(j), n = h.c[i].r * -g;
        return norm(n - a * dot(n, a));
      };
      auto right = [&](size_t i) { return norm(h.at(std::min(i + 1, I), 0, 0) - h.at(i ? i - 1 : 0, 0, 0)); };
      std::vector<Knot> e;
      auto put = [&](size_t i, size_t j, float a, float b) { e.push_back({h.at(i, j, off), right(i) * a + rise(j) * b, in(i, j)}); };
      for (size_t j = 0; j <= J; j++) put(I, j, 1, j == 0 ? -1 : j == J ? 1 : 0);
      for (size_t i = I; i-- > 1;) put(i, J, 0, 1);
      for (size_t j = J + 1; j-- > 0;) put(0, j, -1, j == 0 ? -1 : j == J ? 1 : 0);
      for (size_t i = 1; i < I; i++) put(i, 0, 0, -1);
      frame == 'l' ? leafy(m, e, r) : bead(m, e, r, f, frame == 'o' ? .6f : .8f, std::max(.03f, off));
      if (frame == 'l') {
        const Hung mid(w, g, u, x - .1f, x + .1f, top - .1f, top);
        palm(m, mid.at(0, mid.y.size() - 1, off) + right(0) * .1f + rise(J) * r, right(0), rise(J), in(0, J), X + r);
      }
      if (frame == 'h') {  // scrolls at its corners, a crest in the middle of its upper edge
        auto lump = [&](vec3 p, vec3 a, vec3 b, vec3 n, int q) {
          m.st = S(0xa87a30, M_PLAIN, .22f);
          const uint32_t c = m.vert(p + n * .13f, n, {0, 0});
          for (int i = 0; i <= q; i++) m.vert(p + a * cosf(TAU * i / q) + b * sinf(TAU * i / q), norm(n * .6f + norm(a) * cosf(TAU * i / q) + norm(b) * sinf(TAU * i / q)), {0, 0});
          for (int i = 0; i < q; i++) m.tri(c, c + 1 + i, c + 2 + i);
        };
        for (size_t i : {(size_t)0, I}) lump(h.at(i, 0, off), right(i) * .19f, rise(0) * -.19f, in(i, 0), 7), lump(h.at(i, J, off), right(i) * .19f, rise(J) * .19f, in(i, J), 7);
        const Hung mid(w, g, u, x - .1f, x + .1f, top - .1f, top);
        lump(mid.at(0, mid.y.size() - 1, off) + right(0) * .1f + rise(J) * .16f, right(0) * .34f, rise(J) * .24f, in(0, J), 9);
      }
    }
    paper(u, x, g, W, foot, top, off + .012f, uv, print(.15f));
  }

  // ---- seats. In all of them x runs along the wall, and one looks towards `to` (1 or -1 across the track) ----
  unsigned shellOf(int i) const { return k.shell2 && (k.seat == 'a' ? i == 3 : i & 1) ? k.shell2 : k.shell; }
  void bowl(MB &m, vec3 c, float to, int nth = 0) const {  // c: the middle of its rim, which leans over by 39 degrees
    const float st = .629f, ct = .777f;
    const vec3 a{0, ct, to * st}, e{0, -st, to * ct};
    m.st = S(shellOf(nth), M_PLAIN, .22f);
    if (spare) {  // its middle is level; from behind and below only as much as can be seen past the wall
      auto at = [&](float t, float r, float y, bool in, float up) {
        const vec3 q = vec3{1, 0, 0} * cosf(t) + e * sinf(t);
        return m.vert(c + q * r + a * y, in ? norm(a * up - q * .8f) : norm(q - a * .7f), {0, 0});
      };
      static constexpr int N = 10;
      const float s = TAU / N, t0 = PI * .5f - s;
      uint32_t r0 = 0, l0 = 0, flat_ = 0;
      for (int i = 0; i <= N; i++) {
        const uint32_t r1 = at(i * s, .30f, 0, true, .55f), l1 = at(i * s, .21f, -.135f, true, 1.2f);
        if (i) m.tri(l0, r0, r1), m.tri(l0, r1, l1);
        r0 = r1, l0 = l1;
      }
      for (int i = 0; i < N; i++) {
        const uint32_t v = m.vert(c + (vec3{1, 0, 0} * cosf(i * s) + e * sinf(i * s)) * .21f - a * .135f, a, {0, 0});
        if (!i) flat_ = v;
        if (i > 1) m.tri(flat_, v - 1, v);
      }
      for (int i = -1; i <= 2; i++) {
        const float t = t0 + i * 2 * s;
        const uint32_t r1 = at(t, .30f, 0, false, 0), l1 = at(t, .13f, -.21f, false, 0);
        if (i >= 0) {
          const uint32_t m_ = at(t - s, .30f, 0, false, 0);
          m.tri(l0, r0, m_), m.tri(l0, m_, l1), m.tri(l1, m_, r1);
        }
        r0 = r1, l0 = l1;
      }
      return;
    }
    static const vec3 ring[] = {{.30f, 0, 1}, {.21f, -.135f, 1}, {.30f, 0, 0}, {.13f, -.21f, 0}};  // radius, along its axis, inside
    static constexpr int N = 11;
    uint32_t b[4];
    for (int j = 0; j < 4; j++)
      for (int i = 0; i <= N; i++) {
        const vec3 r = vec3{1, 0, 0} * cosf(TAU * i / N) + e * sinf(TAU * i / N);
        const uint32_t v = m.vert(c + r * ring[j].x + a * ring[j].y, ring[j].z > 0 ? norm(a * (j ? 1.2f : .55f) - r * .8f) : norm(r - a * .7f), {0, 0});
        if (!i) b[j] = v;
      }
    const uint32_t mid = m.vert(c - a * .175f, a, {0, 0});
    for (int i = 0; i < N; i++) {
      for (int j : {0, 2}) m.tri(b[j] + i, b[j] + i + 1, b[j + 1] + i + 1), m.tri(b[j] + i, b[j + 1] + i + 1, b[j + 1] + i);
      m.tri(mid, b[1] + i, b[1] + i + 1);
    }
  }
  void shell(MB &m, float x, float y, float v, float to, int nth = 0) const {  // one smooth piece; y: how high its seat lies, v: the hollow of its back
    static const vec3 q[] = {{-.055f, .37f, .115f}, {-.04f, .29f, .20f}, {-.005f, .14f, .23f}, {.06f, .025f, .237f}, {.22f, 0, .24f}, {.42f, -.05f, .21f}};  // forward, up, half its width
    static const float T[] = {-1, -.78f, 0, .78f, 1}, CURL[] = {.06f, .012f, 0, .012f, .06f};
    const int NJ = spare ? 5 : 6, NI = spare ? 4 : 5;  // without the lines down its middle and across its seat, where it is flat
    vec3 p[6][5];
    for (int j = 0; j < NJ; j++)
      for (int i = 0; i < NI; i++) {
        const int o = spare && i > 1 ? i + 1 : i, J = spare && j > 3 ? j + 1 : j;
        p[j][i] = {x + q[J].z * T[o], y + q[J].y + (j > 3 ? CURL[o] : j == 3 ? CURL[o] * .7f : 0), v + to * (q[J].x + (j < 3 ? CURL[o] : j == 3 ? CURL[o] * .7f : 0))};
      }
    m.st = S(shellOf(nth), M_PLAIN, .25f);
    const uint32_t b = (uint32_t)m.out->v.size();
    for (int j = 0; j < NJ; j++)
      for (int i = 0; i < NI; i++) {
        vec3 n = norm(cross(p[j][std::min(i + 1, NI - 1)] - p[j][std::max(i - 1, 0)], p[std::min(j + 1, NJ - 1)][i] - p[std::max(j - 1, 0)][i]));
        if (n.y + n.z * to < 0) n = -n;
        m.vert(p[j][i], n, {0, 0});
      }
    for (uint32_t j = 0; j + 1 < (uint32_t)NJ; j++)
      for (uint32_t i = 0; i + 1 < (uint32_t)NI; i++) m.tri(b + j * NI + i, b + j * NI + i + 1, b + j * NI + i + NI + 1), m.tri(b + j * NI + i, b + j * NI + i + NI + 1, b + j * NI + i + NI);
  }
  void slats(Dig &d, float x, float v, float to) const {  // a bench 1.9 m long; v: the foot of its back
    d.m.st = S(k.shell, M_WOOD, .45f);
    auto lath = [&](vec3 a, vec3 up) {  // its face and its upper edge
      const vec3 X{.95f, 0, 0}, n = norm(cross(up, X)), t = n * (n.z * to + n.y > 0 ? .03f : -.03f);
      d.m.quad(a - X + t, a + X + t, a + X + up + t, a - X + up + t), d.m.quad(a - X + up + t, a + X + up + t, a + X + up - t, a - X + up - t);
    };
    for (int i = 0; i < 4; i++) lath({x, .43f + (i == 3 ? -.015f : 0), v + to * (.08f + i * .10f)}, {0, i == 3 ? -.03f : .0f, to * .075f});
    for (int i = 0; i < 3; i++) lath({x, .53f + i * .12f, v + to * (.03f - i * .035f)}, {0, .085f, -to * .024f});
    d.m.st = S(k.base, M_METAL, .5f, 0, .4f);
    for (float e : {-.7f, .7f}) d.m.quad({x + e - .03f, 0, v + to * .10f}, {x + e + .03f, 0, v + to * .10f}, {x + e + .03f, .42f, v + to * .20f}, {x + e - .03f, .42f, v + to * .20f}), Kit::strut(d.m, {x + e, .40f, v + to * .46f}, {x + e, .84f, v - to * .07f}, .04f, .04f), d.m.quad({x + e - .03f, 0, v + to * .40f}, {x + e + .03f, 0, v + to * .40f}, {x + e + .03f, .42f, v + to * .36f}, {x + e - .03f, .42f, v + to * .36f});
  }
  void hoop(Dig &d, float x, float v) const {
    d.m.st = S(k.shell, M_METAL, .35f, 0, .3f);
    const vec2 p[] = {{-.375f, 0}, {-.375f, .60f}, {-.25f, .75f}, {.25f, .75f}, {.375f, .60f}, {.375f, 0}};
    for (int i = 0; i < 5; i++) Kit::strut(d.m, {x + p[i].x, p[i].y, v}, {x + p[i + 1].x, p[i + 1].y, v}, .06f, .06f);
  }
  void saddle(Dig &d, float x, float v, float to) const {  // like the seat of a tractor, cast with holes
    d.m.st = S(k.shell, M_PLAIN, .3f);
    static constexpr int N = 9;
    const vec3 c{x, .47f, v + to * .24f};
    const uint32_t m = d.m.vert(c - vec3{0, .05f, 0}, {0, 1, 0}, {0, 0});
    for (int i = 0; i <= N; i++) {
      const float a = TAU * i / N, b = std::max(0.f, -sinf(a));  // its rear edge is drawn up
      d.m.vert(c + vec3{.24f * cosf(a), .02f + .15f * b, to * (.20f * sinf(a) - .03f * b)}, norm(vec3{-cosf(a) * .5f, 1, -to * sinf(a) * .5f}), {0, 0});
    }
    for (int i = 0; i < N; i++) d.m.tri(m, m + 1 + i, m + 2 + i);
    d.m.st = S(0x5c5a52, M_PLAIN, .8f);
    for (int i = 0; i < 5; i++) {
      const float a = PI * (i / 4.f), X = x + .125f * cosf(a), Z = c.z + to * (.10f * sinf(a) - .01f), r = .022f;
      d.m.quad({X - r, .463f, Z}, {X, .463f, Z + r}, {X + r, .463f, Z}, {X, .463f, Z - r});
    }
    d.m.st = steel;
    Kit::strut(d.m, {x, .41f, v + to * .26f}, {x, .30f, v}, .05f, .05f);
  }
  // A row of them along the wall of side g, its middle at x.
  void seats(Dig &d, float x, float g, float at = 0) const {  // at: where along the hall x is counted from
    const float pitch = hallPitch(k), L = (k.row - 1) * pitch + 2 * hallPair(k, k.row - 1), to = -g;
    auto X = [&](int i) { return x + i * pitch - (k.row - 1) * pitch * .5f + hallPair(k, i); };
    if (k.seat == 'b') return long_(d, x, V(g, .5f) - g * .10f, to);
    if (k.seat == 'q') return lean(d, x, g);
    if (k.seat == 'g') return granite(d, x, g);
    const float V_ = strchr(k.has, 'z') ? g * STEEL9 : V(g, .5f) - (h.up || h.flat ? 0 : g * .02f) - (k.vault == 'L' ? g * .20f : strchr(k.has, 'H') ? g * .18f : 0);
    if (k.seat == 'a') {
      for (int i = 0; i < k.row; i++) bowl(d.m, {X(i), .61f, V_ - g * .37f}, to, i);
      d.m.st = steel;
      if (h.mod && k.on == 'f') {  // each on a round foot
        for (int i = 0; i < k.row; i++) d.m.cyl({X(i), .03f, V_ - g * .37f}, {X(i), .44f, V_ - g * .35f}, .035f, .035f, 6, false), d.m.cyl({X(i), 0, V_ - g * .37f}, {X(i), .03f, V_ - g * .37f}, .17f, .15f, 10);
        return d.hard({x - L * .5f - .32f, 0, V_ - g * .60f}, {x + L * .5f + .32f, .46f, V_}, SF_METAL, true);
      }
      for (float o : {.17f, .33f}) d.m.quad({x - L * .5f - .28f, .335f, V_ - g * o}, {x + L * .5f + .28f, .335f, V_ - g * o}, {x + L * .5f + .28f, .39f, V_ - g * o}, {x - L * .5f - .28f, .39f, V_ - g * o});
      for (float e : {-L * .36f, L * .36f}) Kit::strut(d.m, {x + e, .35f, V_ - g * .36f}, {x + e, .20f, V_ + g * .02f}, .06f, .06f);
    } else if (k.seat == 'm') {
      const float v = k.on == 't' ? V(g, .5f) - g * (h.flat ? .15f : .06f) : V_ - g * .07f;  // where the wall is upright the backs would go into it
      for (int i = 0; i < k.row; i++)
        if (fabsf(at + X(i)) < half) shell(d.m, X(i), k.on == 't' ? .43f : .44f, v, to, i);
      d.m.st = k.on == 'b' ? S(k.base, M_PLAIN, .4f) : steel;
      if (k.on != 't') {
        if (k.on != 'w' || k.vault != 'L') d.m.box({x, .34f, v - g * .20f}, {L * .5f + .22f, .045f, .045f}, 1 | 2);
        for (float e : {-L * .36f, L * .36f}) k.on == 'f' || k.on == 'b' ? d.m.box({x + e, .15f, v - g * .20f}, {.04f, .15f, .04f}, 4 | 8) : d.m.box({x + e, .36f, v - g * .08f}, {.03f, .04f, .16f}, 4);
      }
    } else if (k.seat == 'w')
      for (int i = 0; i < k.row; i++) slats(d, X(i), V(g, .5f) - g * .16f, to);
    else if (k.seat == 'h')
      for (int i = 0; i < k.row; i++) hoop(d, X(i), V(g, .3f) - g * .42f);
    else if (k.seat == 's')
      for (int i = 0; i < k.row; i++) saddle(d, X(i), V_ - g * .14f, to);
    if (k.on != 't') d.hard({x - L * .5f - (k.seat == 'w' ? .95f : .32f), 0, V_ - g * (k.seat == 'w' ? .62f : .60f)}, {x + L * .5f + (k.seat == 'w' ? .95f : .32f), k.seat == 'h' ? .75f : .46f, V_}, SF_METAL, true);
  }
  void perch(Dig &d, float x, float g) const {  // a board to lean on
    const float v = V(g, .7f);
    d.m.st = S(k.shell, M_PLAIN, .3f);
    d.face({x - .85f, .72f, v - g * .27f}, {x + .85f, .72f, v - g * .27f}, {x + .85f, .76f, v - g * .02f}, {x - .85f, .76f, v - g * .02f}, {0, 1, -g * .1f}, d.m.st);
    d.face({x - .85f, .62f, v - g * .27f}, {x + .85f, .62f, v - g * .27f}, {x + .85f, .72f, v - g * .27f}, {x - .85f, .72f, v - g * .27f}, {0, 0, -g}, d.m.st);
    for (float e : {-.6f, .6f}) d.face({x + e, .40f, v}, {x + e, .40f, v}, {x + e, .64f, v - g * .25f}, {x + e, .66f, v}, {1, 0, 0}, steel);
    d.hard({x - .85f, .55f, v - g * .28f}, {x + .85f, .76f, v}, SF_METAL, true);
  }
  // The tiled bench that runs along the whole wall, but for what stands on the floor there.
  void bench(float g) const {
    std::vector<vec2> gap;
    if (strchr(k.has, 'S')) {  // pieces of it only, as long as the seats on them: everything between two rows of seats is a gap
      std::vector<float> row;
      for (auto &q : set.side[g < 0])
        if (strchr("sDAN", q.what)) row.push_back(q.u);
      std::sort(row.begin(), row.end());
      const float X = (k.row - 1) * hallPitch(k) * .5f + .42f;
      float end = -1e9f;
      for (float u : row) gap.push_back({end, u - X}), end = u + X;
      gap.push_back({end, 1e9f});
    }
    for (auto &q : set.side[g < 0])
      if (strchr("vbBLigtSCKZE3248", q.what)) gap.push_back({q.u - q.len * .5f - .02f, q.u + q.len * .5f + .02f});
    for (auto &d : hallDoors(stn))
      if (d.kind == (g > 0 ? HallDoor::RIGHT : HallDoor::LEFT)) gap.push_back({d.u0 - .15f, d.u1 + .15f});
    gap.push_back({half - .35f, 1e9f});
    std::sort(gap.begin(), gap.end(), [](vec2 a, vec2 b) { return a.x < b.x; });
    const HallSkin t = hallSkin('s', k.base);
    const float v1 = V(g, .40f), v0 = V(g, 0) - g * .43f;
    float a = -half + .35f;
    for (auto &q : gap) {
      if (q.x - a > .4f) {
        laid(w.m, t.k, [&] { w.sweep(along(a, q.x), {{v1, UP + .40f, 0}, {v0, UP + .40f, 0}, {v0, UP, 0}}, {v0 - g * 3, UP + 3, 0}, false, t.f); });
        w.sheet(along(a, q.x), {v0 + g * .012f, UP + .403f, 0}, {v0 - g * .001f, UP + .403f, 0}, true, S(0x201c1c, M_PLAIN, .6f));
        for (float e : {a, q.x}) {
          Dig d = here(e);
          laid(d.m, t.k, [&] { d.face({0, 0, v0}, {0, 0, v1}, {0, .40f, v1}, {0, .40f, v0}, {e == a ? -1.f : 1.f, 0, 0}, t.f); });
        }
        const int n = std::max(1, (int)ceilf((q.x - a) / (s.bend == 0 ? 99.f : 5.f)));
        for (int i = 0; i < n; i++) {
          const float b = (q.x - a) / n * .5f;
          Dig d = here(a + b * (2 * i + 1));
          d.hard({-b, 0, v0}, {b, .40f, v1}, SF_BRICK);
        }
      }
      a = std::max(a, q.y);
    }
  }
  // A case that stands before the wall: front picture, sides and top in f. deep: from where the wall meets the floor.
  void chest(Dig &d, float x, float g, float wide, float high, float deep, vec4 uv, const Finish &f, float em = .02f) const {
    const float X = wide * .5f, in = s.bend == 0 ? 0 : g * (.03f + X * X * fabsf(s.bend) * .6f), v = V(g, 0) - g * deep, V0 = V(g, std::min(h.SP, high)) + in, V1 = V(g, high) + in;  // in: where the hall bends it reaches a little into the wall
    d.m.st = print(em);
    pane(d.m, {x + g * X, 0, v}, {x - g * X, 0, v}, {x - g * X, high, v}, {x + g * X, high, v}, {0, 0, -g}, uv);
    for (float e : {-X, X}) d.face({x + e, 0, v}, {x + e, 0, V0}, {x + e, high, V0}, {x + e, high, v}, {e, 0, 0}, f);
    d.face({x - X, high, v}, {x + X, high, v}, {x + X, high, V1}, {x - X, high, V1}, {0, 1, 0}, f);
    d.hard({x - X, 0, v}, {x + X, high, V0 + g * .3f}, SF_METAL);
  }
  void maps(float u, float x, float g, float out) const {
    const int n = strchr(k.has, '3') ? 3 : k.pw >= 2.35f ? 2 : 1;
    const float y = strchr(k.has, 'H') ? 1.06f : .80f;  // not behind the apron
    for (int i = 0; i < n; i++) slab(u, x + (i - (n - 1) * .5f) * 1.40f, g, 1.30f, y, y + 1.09f, out, LookArt::map[(i + stn + (n < 2 && x > 0)) & 1], .05f, white);
  }

  // ---- the lamps over the platform of side g; v: how far across they hang ----
  // From where to where such a row runs: up to stairs that climb through it, where heads would meet it.
  vec2 row(float v, float y) const {
    vec2 o{-half + .5f, half - .5f};
    for (auto &d : hallDoors(stn))
      if (d.kind == HallDoor::UP && v > d.v0 - .3f && v < d.v1 + .3f) {
        const float u = lerp(d.u0, d.u1, sat((y - 2.7f) / d.y));
        d.u1 > d.u0 ? o.y = std::min(o.y, u) : o.x = std::max(o.x, u);
      }
    return o;
  }
  // The outline (across, up) of something that glows, drawn along the hall with a picture that covers `every` metres of it.
  void glow(float every, const std::vector<vec2> &p, vec4 uv, float em, vec2 only = {1, 0}) const {  // only: from where to where, if not all along it
    const vec2 r = only.x < only.y ? only : row(p[0].x, p[1].y);
    const float a = r.x, L = r.y - r.x;
    const int n = std::max(1, (int)roundf(L / every));
    float all = 0, sum = 0;
    for (size_t j = 0; j + 1 < p.size(); j++) all += len(p[j + 1] - p[j]);
    std::vector<WayCut> c;
    for (int i = 0; i <= n; i++) c.push_back(w.cut(part(a + L * i / n)));
    w.m.st = print(em, .8f);
    for (size_t j = 0; j + 1 < p.size(); j++) {
      const float s0 = sum / all, s1 = (sum += len(p[j + 1] - p[j])) / all;
      for (int i = 0; i < n; i++) w.m.quadUV(w.at(c[i], p[j].x, UP + p[j].y), w.at(c[i + 1], p[j].x, UP + p[j].y), w.at(c[i + 1], p[j + 1].x, UP + p[j + 1].y), w.at(c[i], p[j + 1].x, UP + p[j + 1].y), {uv.x, lerp(uv.y, uv.w, s0), uv.z, lerp(uv.y, uv.w, s1)});
    }
  }
  float over(float u, float v) const { return u > h.well ? h.wellTop : h.top(v); }  // how high the ceiling is there
  void hung(float v, float y, float every, float r, const Finish &f) const {  // rods up to the ceiling
    const int n = (int)roundf(2 * half / every);
    const vec2 from = row(v, y);
    for (int i = 0; i < n; i++) {
      const float x = -half + (i + .5f) * 2 * half / n;
      if (x < from.x || x > from.y) continue;
      Dig d = here(x);
      rod(d, 0, v, y, over(x, v), r, f);
    }
  }
  static float lampV(const HallLook &k, const HallShape &h, float g) {
    if (k.lamp == 'y') return h.wall(g, 3.3f) - g * 2.55f;  // over the edge of the platform
    if (k.lamp == 'u') return g > 0 ? -.55f : 1.0f;
    if (h.mod) return g * (h.mod->right != h.mod->left ? 1.30f : strchr(h.mod->more, 'C') ? 4.9f : strchr(h.mod->more, 'B') ? 5.2f : 5.9f);
    if (h.twin) return g * 4.9f;
    if (h.wide && g < 0) return -ISLE_MID;
    return h.wall(g, 3.3f) - g * (k.lamp == 'a' ? 1.45f : k.lamp == 'm' ? 1.0f : 1.3f);
  }
  static float lampY(const HallLook &k) { return k.vault == 'M' ? 3.6f : k.lamp == 'b' ? 3.05f : k.lamp == 'a' ? 2.95f : k.lamp == 'o' ? 2.85f : k.lamp == 'c' ? (k.vault == 'T' ? 3.45f : 3.05f) : k.lamp == 't' || k.lamp == 'p' ? 3.05f : k.lamp == 's' ? 3.02f : strchr("jiz", k.lamp) ? 3.34f : k.lamp == 'k' ? 3.30f : strchr("xy", k.lamp) ? 3.12f : k.lamp == 'd' ? 3.0f : k.lamp == 'm' ? 3.1f : k.vault == 'U' ? 3.45f : 3.32f; }  // their lower edge
  float lampV(float g) const { return lampV(k, h, g); }
  float lampY() const { return lampY(k); }
  // Where the board with the minutes hangs on that side: across, how high its middle, and how much further up its rods go.
  static vec3 board(const HallLook &k, const MetroStation &s, float g) {
    const HallShape h = HallShape::of(s, false, &k, k.vault == 'I');
    const float v = s.form == 1 && !h.mod ? sgn(g) * 1.75f : lampV(k, h, sgn(g)), y = std::min(2.62f, lampY(k) - .30f);
    return {v, y, (k.lamp == 'a' || k.lamp == 'c' ? lampY(k) + .02f : k.lamp == 'o' ? lampY(k) + .30f : h.top(fabsf(v) + .5f)) - y};
  }
  void lamps(float g) const {
    const float v = lampV(g), y = lampY(), a = row(v, y).x, b = row(v, y).y;
    const Finish iron = S(k.iron, M_PLAIN, .35f);
    if (k.lamp == 'r') {
      const auto run = between(a, b);
      for (vec2 q : run) {
        const vec2 only = run.size() > 1 ? q : vec2{1, 0};
        w.sweep(along(q.x, q.y), {{v - .10f, UP + y + .10f, 0}, {v - .06f, UP + y + .02f, 0}, {v + .06f, UP + y + .02f, 0}, {v + .10f, UP + y + .10f, 0}}, {v, UP + y + .3f, 0}, true, S(0xa3a19a, M_PLAIN, .5f), true);
        w.bar(along(q.x, q.y), v, 0, UP + y + .10f, UP + y + .15f, .045f, S(0xfffdf4, M_GLOW, .4f, .16f));
        glow(7.4f, {{v - g * .10f, y + .10f}, {v - g * .17f, y + .28f}, {v - g * .07f, y + .45f}, {v + g * .16f, y + .54f}, {v + g * .44f, y + .57f}}, LookArt::ren, .15f, only);
        if (strchr(k.has, 'h')) glow(7.4f, {{v + g * .30f, y + .16f}, {v + g * .27f, y + .29f}, {v + g * .36f, y + .39f}, {v + g * .56f, y + .43f}}, LookArt::ren, .15f, only);
        if (strchr(k.has, 'I')) glow(7.2f, {{v + g * .22f, y - .03f}, {v + g * .28f, y - .03f}}, LookArt::gaps, .30f, only);  // short ones on the side of the wall
      }
      for (size_t i = 0; i + 1 < run.size(); i++) {  // a simple tube under every slab
        const Cuts c = along(run[i].y + .25f, run[i + 1].x - .25f);
        w.bar(c, v, 0, UP + 3.63f, UP + 3.70f, .06f, S(0xa9aaa6, M_PLAIN, .5f), true), w.bar(c, v, 0, UP + 3.585f, UP + 3.63f, .035f, S(0xfffdf4, M_GLOW, .4f, .20f));
      }
    } else if (k.lamp == 'a') {
      w.sweep(along(a, b), {{v - .275f, UP + y, 0}, {v - .275f, UP + y + .50f, 0}, {v + .275f, UP + y + .50f, 0}, {v + .275f, UP + y, 0}}, {v, UP + y + .2f, 0}, true, iron);
      glow(4.8f, {{v - .26f, y + .035f}, {v + .26f, y + .035f}}, LookArt::wells, .30f);
      if (strchr(k.has, 'e')) w.bar(along(a, b), v + g * .215f, 0, UP + y + .50f, UP + y + .535f, .045f, S(0xfffdf4, M_GLOW, .4f, .20f));  // it shines on the wall over the posters
      hung(v, y + .5f, 7.6f, .02f, black);
      for (float e : {a, b}) {
        Dig d = here(e);
        d.across(v - .275f, v + .275f, 0, y, y + .5f, e, iron);
      }
    } else if (k.lamp == 'o') {
      for (float o : {-.30f, .30f}) w.bar(along(a, b), v + o, 0, UP + y + .30f, UP + y + .40f, .05f, iron, true);
      glow(6.3f, {{v - .045f, y + .12f}, {v - .045f, y + .02f}, {v + .045f, y + .02f}, {v + .045f, y + .12f}}, LookArt::tube, .30f);
      const int n = (int)roundf(2 * half / 3.1f);
      for (int i = 0; i < n; i++) {
        Dig d = here(-half + (i + .5f) * 2 * half / n);
        d.m.st = print(.10f, .8f), d.m.quadUV({0, y - .01f, v - .45f}, {0, y - .01f, v + .45f}, {0, y + .42f, v + .45f}, {0, y + .42f, v - .45f}, LookArt::sickle);
      }
      hung(v, y + .40f, 9.5f, .02f, black);
    } else if (k.lamp == 't') {
      w.bar(along(a, b), v, 0, UP + y + .13f, UP + y + .18f, .035f, iron, true);
      glow(7.2f, {{v - .05f, y + .13f}, {v - .05f, y}, {v + .05f, y}, {v + .05f, y + .13f}}, LookArt::gaps, .30f);
      for (float x = -half + 2; x < half - 1; x += 4.5f) {  // wires in the shape of a V
        Dig d = here(x);
        d.m.st = black;
        for (float e : {-.42f, .42f}) d.m.quad({-.008f, y + .18f, v}, {.008f, y + .18f, v}, {.008f, h.top(v + e), v + e}, {-.008f, h.top(v + e), v + e});
      }
    } else if (k.lamp == 'c') {
      w.bar(along(a, b), v, 0, UP + y, UP + y + .14f, .20f, iron);
      glow(4.8f, {{v - .20f, y}, {v + .20f, y}}, LookArt::channel, .28f);
      hung(v, y + .14f, 9.5f, .02f, steel);
    } else if (k.lamp == 'u' && g > 0) {  // a round casing, the tubes below it
      w.sweep(along(a, b), {{v + .15f, UP + y + .06f, 0}, {v + .11f, UP + y + .17f, 0}, {v, UP + y + .21f, 0}, {v - .11f, UP + y + .17f, 0}, {v - .15f, UP + y + .06f, 0}}, {v, UP + y, 0}, true, iron, true);
      glow(6.3f, {{v - .14f, y + .07f}, {v - .05f, y}, {v + .05f, y}, {v + .14f, y + .07f}}, LookArt::tube, .28f);
      hung(v, y + .2f, 9.5f, .02f, steel);
    } else if (k.lamp == 'b') {  // great bells of enamel on rods, white inside
      const int n = (int)roundf(2 * half / 9.4f);
      for (int i = 0; i < n; i++) {
        const float x = -half + (i + .5f) * 2 * half / n;
        if (x < a || x > b) continue;
        Dig d = here(x);
        d.m.st = iron, d.m.cyl({0, y, v}, {0, y + .30f, v}, .40f, .17f, 10, false), d.m.cyl({0, y + .30f, v}, {0, y + .46f, v}, .17f, .05f, 6, false);
        d.m.st = S(0xfff8e4, M_GLOW, .4f, .13f);
        const uint32_t c = d.m.vert({0, y + .10f, v}, {0, -1, 0}, {0, 0});
        for (int j = 0; j <= 10; j++) d.m.vert({.385f * cosf(TAU * j / 10), y + .015f, v + .385f * sinf(TAU * j / 10)}, {0, -1, 0}, {0, 0});
        for (uint32_t j = 0; j < 10; j++) d.m.tri(c, c + 1 + j, c + 2 + j);
        rod(d, 0, v, y + .46f, h.top(v), .018f, black);
      }
    } else if (k.lamp == 'm') {  // masts bent like the wall, each with four tubes on short arms
      const int n = (int)roundf(2 * half / 8.4f);
      for (int i = 0; i < n; i++) {
        Dig d = here(-half + (i + .5f) * 2 * half / n);
        auto P = [&](float y_, float o) { return vec3{0, y_, V(g, y_) - g * o}; };
        d.m.st = S(k.iron, M_METAL, .4f, 0, .5f);
        Kit::strut(d.m, P(0, .14f), P(1.5f, .20f), .12f, .12f), Kit::strut(d.m, P(1.5f, .20f), P(2.7f, .22f), .11f, .11f), Kit::strut(d.m, P(2.7f, .22f), P(3.65f, .30f), .10f, .10f);
        for (float o : {3.18f, 3.60f}) {
          const vec3 c = P(o, .62f);
          d.m.st = S(k.iron, M_METAL, .4f, 0, .5f), d.m.quad(P(o, .2f) + vec3{0, .03f, 0}, c + vec3{0, .03f, 0}, c - vec3{0, .03f, 0}, P(o, .2f) - vec3{0, .03f, 0}), d.m.quad(c + vec3{-.85f, .05f, 0}, c + vec3{.85f, .05f, 0}, c + vec3{.85f, .05f, g * .05f}, c + vec3{-.85f, .05f, g * .05f});
          d.m.st = S(0xf2f6ff, M_GLOW, .4f, .16f);
          for (float e : {-.82f, .82f}) d.m.box(c + vec3{e, 0, 0}, {.75f, .04f, .04f}, 1 | 2 | 8);
        }
        d.hard({-.08f, 0, V(g, 0) - g * .24f}, {.08f, 2.2f, V(g, 0)}, SF_METAL, true);
      }
    }
    if (k.lamp == 'y') {
      w.sweep(along(a, b), {{v - .23f, UP + y, 0}, {v - .23f, UP + y + .11f, 0}, {v + .23f, UP + y + .11f, 0}, {v + .23f, UP + y, 0}}, {v, UP + y + .05f, 0}, true, iron);
      glow(3.6f, {{v - .22f, y + .012f}, {v + .22f, y + .012f}}, LookArt::pairs[1], .30f), hung(v, y + .11f, 6.2f, .012f, steel);
    }
    if (k.lamp == 'x') {
      w.bar(along(a, b), v, 0, UP + y + .03f, UP + y + .12f, .055f, iron, true);
      glow(3.6f, {{v - .16f, y}, {v + .16f, y}}, LookArt::pairs[0], .30f), hung(v, y + .12f, 3.3f, .007f, black);
    }
    if (k.lamp == 'p') tray(g, v, y, vec2{a, b});
    if (k.lamp == 'g') globes(g);
    if (strchr("jikz", k.lamp)) lampLeft(g, v, y, vec2{a, b});
    if (k.lamp == 's') {  // along the wall, thrown down on it
      const float V_ = V(g, 3);
      const vec2 r = row(V_ - g * .3f, 3.1f);
      w.bar(along(r.x, r.y), V_ - g * .21f, 0, UP + 3.03f, UP + 3.21f, .21f, iron, true);
      glow(4.8f, {{V_ - g * .40f, 3.025f}, {V_ - g * .16f, 3.025f}}, LookArt::spots, .32f);
    } else if (k.lamp == 'd') {
      w.bar(along(-half + .3f, half - .3f), V(g, 3.02f) - g * .30f, 0, UP + 3.10f, UP + 3.13f, .03f, S(0xffd994, M_GLOW, .4f, .16f));
      const int n = (int)roundf(2 * half / 7.6f);
      for (int i = 0; i < n; i++) {
        const float x = -half + (i + .5f) * 2 * half / n;
        if (x < a + .6f || x > b - .6f) continue;
        Dig d = here(x);
        for (int j = 0; j < 3; j++) {
          const float X = (j - 1) * .46f, y0 = y + (j * 2 % 3) * .11f, r = .18f;
          const vec4 uv = LookArt::holes;
          d.m.st = print(.10f);
          for (int q = 0; q < 8; q++) {
            const float t0 = TAU * q / 8, t1 = TAU * (q + 1) / 8;
            const vec3 a_{X + r * cosf(t0), y0, v + r * sinf(t0)}, b_{X + r * cosf(t1), y0, v + r * sinf(t1)}, up{0, .36f, 0};
            pane(d.m, a_, b_, b_ + up, a_ + up, {cosf((t0 + t1) * .5f), 0, sinf((t0 + t1) * .5f)}, uv);
          }
          d.m.st = S(0xffd58a, M_GLOW, .4f, .20f);
          const uint32_t c = d.m.vert({X, y0 + .012f, v}, {0, 1, 0}, {0, 0});
          for (int q = 0; q <= 8; q++) d.m.vert({X + .17f * cosf(TAU * q / 8), y0 + .01f, v + .17f * sinf(TAU * q / 8)}, {0, 1, 0}, {0, 0});
          for (uint32_t q = 0; q < 8; q++) d.m.tri(c, c + 1 + q, c + 2 + q);
          rod(d, X, v, y0 + .36f, h.top(v), .008f, black);
        }
      }
    }
    if (h.mod) modernLamps(g);
    // what really shines: no more of them than in the plain hall
    const int n = std::min(7, std::max(1, (int)roundf(2 * half / 11.5f)));  // in longer halls they reach further
    for (int i = 0; i < n; i++) {
      vec3 c = NEON * 1.15f;
      float r = 11 * std::max(1.f, 2 * half / n / 11.5f), x = -half + (i + .5f) * 2 * half / n, y_ = y - .22f, v_ = v;
      if (k.lamp == 'm') c = vec3{.86f, .94f, 1.12f} * 1.1f;
      if (k.lamp == 'h') y_ = 4.12f, v_ = g * 3.55f, c = NEON * 1.35f;  // over the folded edges, so that the canopy itself stays dim
      if (k.lamp == 't' || k.lamp == 'p') c = NEON * 1.02f;
      if (k.lamp == 'g') c = vec3{1.10f, .99f, .82f} * 1.12f;
      if (k.lamp == 'o') {  // the coloured filters of the rail: every lamp a little of its own colour
        static const vec3 many[] = {{.90f, .97f, 1.10f}, {1.05f, 1, .84f}, {.92f, 1.04f, .93f}, {1.06f, .97f, .88f}}, blue[] = {{.86f, .94f, 1.12f}, {.97f, .99f, 1.03f}};
        c = k.vault == 'C' ? vec3{1.16f, .90f, .66f} * 1.12f : c * (colours(k) ? many[(i + (g < 0 ? 2 : 0)) & 3] : blue[i & 1]);
      }
      if (k.lamp == 'z') c = vec3{1.02f, 1, .96f} * 1.5f, r = 7.5f, y_ = 3.0f, v_ = v + g * .30f;  // hard patches with dusk between them
      if (k.vault == 'L') y_ = 2.6f, v_ = v - g * .5f;
      if (h.mod) y_ = std::min(4.2f, h.CROWN - .75f), c = NEON * (h.CROWN > 6 ? 1.45f : 1.3f);  // high up, for the whole room
      if (k.lamp == 'd') c = vec3{1.10f, .90f, .62f} * 1.25f;
      if (k.lamp == 's') c = k.beam == 0x1b1b1d ? vec3{1.10f, .93f, .70f} * 1.1f : strchr(k.has, 'b') ? vec3{.92f, .97f, 1.06f} * 1.1f : NEON * 1.1f, y_ = 2.75f, v_ = v - g * .3f;
      if (strchr(k.has, 'b') && abs(2 * i + 1 - n) < 2 + (g > 0)) c = vec3{.52f, .60f, 1.25f} * 1.2f, y_ = 3.0f;  // mid-way it is blue
      if (h.sky) c = c * 1.7f, r = 12.5f;  // no vault throws it back: out there it has to do more by itself
      if (h.twin && k.lamp == 'c') r = 11.5f;
      if (const float e = x < a ? a - x : x - b; e > .5f) y_ = std::min(h.top(v_) - .4f, y_ + e * .5f);  // over the stairs
      here(x).lamp({0, y_, v_}, c, r);
    }
  }
  // What hangs over the platform: where the trains go, and the way out.
  void boards(float g, const vec4 &to, const bool *ways) const {
    const float v = s.form == 1 && !h.mod ? g * 1.75f : lampV(g), H = std::min(2.47f, lampY() - .30f), roof = k.lamp == 'a' ? 2.96f : k.lamp == 'c' ? lampY() + .01f : h.top(v);
    for (float x0 : {-half * .52f, half * .52f}) {
      for (int e = 0; e < 2; e++) {
        const float x = x0 - (e ? sgn(x0) * 5.5f : 0), wide = e ? 1.3f : 1.7f, high = e ? .34f : .40f;
        if (e && !ways[0] && !ways[1]) continue;
        bool told = false;  // stairs through the platform have a board of their own that says so
        for (auto &q : hallDoors(stn)) told |= (q.kind == HallDoor::DOWN || q.kind == HallDoor::UP) && (q.v0 + q.v1) * g > 0 && fabsf(q.u0 - x) < 4;
        if (e && told) continue;
        Dig d = here(x);
        d.block({-.05f, H - high * .5f - .02f, v - wide * .5f - .03f}, {.05f, H + high * .5f + .02f, v + wide * .5f + .03f}, S(0xe2e4e6, M_METAL, .4f));
        for (float f : {-1.f, 1.f}) {
          const bool out = ways[f < 0];  // read on the way to that end
          if (!e || out) d.sign({f * .056f, H, v}, wide, high, {f, 0, 0}, e ? MetroSigns::out : to, .06f);
          else d.sign({f * .056f, H, v}, high * .9f * k.pw / k.ph > wide ? wide : high * .9f * k.pw / k.ph, std::min(high * .9f, wide * k.ph / k.pw), {f, 0, 0}, name, .06f);
        }
        for (float z : {-.4f, .4f}) rod(d, 0, v + z * wide, H + high * .5f, k.lamp == 'a' || k.lamp == 'c' ? roof : h.hang(x, v + z * wide, half), .014f, black);
      }
    }
  }
  void alarms(float g) const {  // yellow boxes over the call points, read along the platform
    const auto &side = hallSet(stn).side[g < 0];
    for (float x : {-3.2f, half * .72f}) {
      float off = 1e9f, to = x;  // not before a name: over the gap between two things on the wall
      for (size_t i = 0; i + 1 < side.size(); i++)
        if (strchr("bBLvtgSCMWQPeZEkwz1348", side[i].what) || strchr("bBLvtgSCMWQPeZEkwz1348", side[i + 1].what)) continue;  // nor inside a box
        else if (const float q = (side[i].u + side[i].len * .5f + side[i + 1].u - side[i + 1].len * .5f) * .5f; fabsf(q - x) < off) off = fabsf(q - x), to = q;
      if (h.wide && g < 0) to = x < 0 ? -11.8f : 11.8f;  // between the seats and the names in the middle of the island
      Dig d = here(to);
      const float v = s.form == 1 ? (h.mod ? lampV(g) : g * 1.75f) : h.twin ? g * 5.6f : h.wide && g < 0 ? -ISLE_MID : h.mod ? V(g, 2.46f) - g * .28f : V(g, 2.4f) - g * .32f;
      d.block({-.05f, 2.27f, v - .28f}, {.05f, 2.46f, v + .28f}, S(0xf2c21a, M_PLAIN, .4f));
      for (float f : {-1.f, 1.f}) d.sign({f * .056f, 2.365f, v}, .55f, .175f, {f, 0, 0}, LookArt::alarm, .12f);
      if (s.form == 1 || h.twin || (h.wide && g < 0)) rod(d, 0, v, 2.46f, h.top(v), .014f, black);
    }
  }
  // Light thrown on the vault. ang: where the vault is cut lengthwise; C, W, SP, RISE as in HallShape.
  void coloured(float g, const std::vector<float> &ang) const {
    MB &m = w.m;
    auto at = [&](const WayCut &c, float a, float in) { return w.at(c, h.C + g * (h.W - in) * cosf(a), UP + h.SP + (h.RISE - in) * sinf(a)); };
    if (k.lamp == 'm') {  // the paint itself, and on it a fan of deep blue behind every mast
      const int n = (int)roundf(2 * half / 8.4f);
      const float a0 = asinf((k.paint - .001f - h.SP) / h.RISE), a1 = PI * .5f, end = .12f;
      std::vector<float> a{a0};
      for (float q : ang)
        if (q > a0 + .02f && q < a1 - .02f) a.push_back(q);
      a.push_back(a1);
      m.st = print(.07f, .8f);
      vec4 u = LookArt::fan;  // without its rim: from far away what lies beside it on the page would come through at the joints
      const float ex = (u.z - u.x) * .05f, ey = (u.w - u.y) * .06f;
      u = {u.x + ex, u.y + ey, u.z - ex, u.w - ey};
      for (int i = 0; i < n; i++) {
        const WayCut c0 = w.cut(part(-half + end + i * 2 * (half - end) / n)), c1 = w.cut(part(-half + end + (i + 1) * 2 * (half - end) / n));
        for (size_t j = 0; j + 1 < a.size(); j++) {
          const float y0 = lerp(u.y, u.w, (a[j] - a0) / (a1 - a0)), y1 = lerp(u.y, u.w, (a[j + 1] - a0) / (a1 - a0));
          m.quadUV(at(c0, a[j], 0), at(c1, a[j], 0), at(c1, a[j + 1], 0), at(c0, a[j + 1], 0), {u.x, y0, u.z, y1});
        }
      }
      return;
    }
    // patches: the same tiles once more, tinted towards their middle
    const bool many = colours(k);
    static const vec3 tint[] = {{.42f, .58f, 1}, {1, .90f, .46f}, {.60f, .96f, .66f}, {1, .70f, .42f}};
    const HallSkin t = hallSkin(k.tile, 0xf3f1ea);
    size_t i0 = 0;
    while (i0 + 6 < ang.size() && h.SP + h.RISE * sinf(ang[i0]) < 3.75f) i0++;
    float arc = 0;
    auto V2 = [&](float a) { return vec2{h.W * cosf(a), h.RISE * sinf(a)}; };
    for (size_t i = 0; i < i0; i++) arc += len(V2(ang[i + 1]) - V2(ang[i]));
    float all = 0;
    for (size_t i = 0; i + 1 < ang.size(); i++) all += len(V2(ang[i + 1]) - V2(ang[i]));
    const int n = 5, NI = 6, NJ = 5;
    const HallWall &f_ = w.face[g < 0];
    for (int q = 0; q < n; q++) {
      const float u = -half + (q + (g > 0 ? .28f : .72f)) * 2 * half / n;
      float X[NI + 1];
      for (int i = 0; i <= NI; i++) X[i] = u + (i - NI * .5f) * 1.45f;
      for (float x : f_.u)  // where the wall bends, there one of its columns stands
        if (const int i = (int)roundf((x - u) / 1.45f + NI * .5f); s.bend != 0 && x > X[0] + .01f && x < X[NI] - .01f) X[std::max(1, std::min(NI - 1, i))] = x;
      const vec3 c = many ? tint[(q + (g < 0 ? 2 : 0)) % 4] : q & 1 ? vec3{.80f, .86f, 1} : vec3{.50f, .64f, 1};
      uint32_t last = 0;
      float s_ = arc;
      for (int j = 0; j <= NJ; j++) {
        const float a = ang[i0 + j];
        uint32_t v = 0;
        for (int i = 0; i <= NI; i++) {
          const WayCut e = f_.at(X[i]);
          const float x = (X[i] - u) / (NI * .5f * 1.45f), y = (j - 1.6f) / (j > 1 ? NJ - 1.6f : 2.2f), f = smooth(1.f, 0.f, sqrtf(x * x + y * y));
          m.st = t.f, m.st.col = t.f.col * lerp(vec3{1, 1, 1}, c, i == 0 || i == NI || j == NJ ? 0 : f);
          const vec3 no = norm(e.r * (-g * cosf(a) / h.W) - vec3{0, sinf(a) / h.RISE, 0});
          const uint32_t x_ = m.vert(at(e, a, .006f), no, {e.s * t.k.x, (g > 0 ? s_ : all - s_) * t.k.y});
          if (!i) v = x_;
        }
        if (j)
          for (uint32_t i = 0; i < NI; i++) {
            const vec3 A = m.out->v[last + i].p, B = m.out->v[last + i + 1].p, D = m.out->v[v + i].p;
            if (dot(cross(B - A, D - A), m.out->v[v].n) > 0) m.tri(last + i, last + i + 1, v + i + 1), m.tri(last + i, v + i + 1, v + i);
            else m.tri(last + i, v + i + 1, last + i + 1), m.tri(last + i, v + i, v + i + 1);
          }
        last = v;
        if (j < NJ) s_ += len(V2(ang[i0 + j + 1]) - V2(a));
      }
    }
  }
  void wallThings(float g);
  void modernLamps(float g) const;  // in metro_modern_kit.inc
  void long_(Dig &d, float x, float v, float to) const;
  void lean(Dig &d, float x, float g) const;
  void modernThings(float g);
  void work(Dig &d, float u, char what, float g, float out, int nth) const;  // in metro_works.inc
  void arched(const Cuts &c, float g, const std::vector<vec2> &edge) const;
  void change(float g) const;
  // in metro_vaults.inc
  void tray(float g, float v, float y, vec2 row) const;
  void wing(Dig &d, float u, float g, float out) const;
  void deepCase(Dig &d, float u, float g, vec4 uv) const;
  void vaults();
  void porthole(float u, float g, int nth) const;
  void copper() const;
  void girders(float u0, float u1, float v0, float v1, float y1) const;
  void bust(Dig &d, float g) const;
  void frames(float g) const;
  void divide(bool fine);
  void well(bool fine) const;
  void globes(float g) const;
  void figure(Dig &d, vec3 foot, float to, int who) const;
  // in metro_nine.inc
  void leafy(MB &m, const std::vector<Knot> &e, float r) const;
  void palm(MB &m, vec3 p, vec3 a, vec3 up, vec3 n, float X, bool flat = false) const;
  std::vector<vec2> between(float a, float b) const;
  void item9(Dig &d, float u, char what, float g, int &ad) const;
  void extras9();
  // in metro_left.inc
  void itemLeft(Dig &d, float u, char what, float g, float out, int &ad) const;
  void extrasLeft();
  void spots() const;
  void slabs() const;
  void lampLeft(float g, float v, float y, vec2 row) const;
  void stones() const;
  void partition(float g, bool fine) const;
  void granite(Dig &d, float x, float g) const;
  void mosaics() const;
  inline static const vec2 GATES[] = {{3.42f, 3.72f}, {5.42f, 7.2f}};  // from where to where across: a post near the edge, and all that stands along the wall
  void ramp() const;
  void across() const;
  void shifted() const;
  void blind(Dig &d, float at, float hw, float sill, float top, float round, char back) const;
  void netting() const;
  void sheets9() const;
  void paler(float g) const;
  static std::vector<float> pillars9(float half);
  void lowHall() const;
  void steel9(float g) const;
  void canopy() const;
  void concrete() const;
  void ornaments();
  void islands();
  void middle(bool fine);
  void extras();
};

#include "metro_works.inc"
#include "metro_modern_kit.inc"
#include "metro_vaults.inc"
#include "metro_nine.inc"
#include "metro_left.inc"

void HallDress::wallThings(float g) {
  if (h.mod) return modernThings(g);
  const int e = g < 0;
  const bool room = strchr(k.has, 'z') != nullptr, liner = k.vault == 'L' && !room, net = k.plate == 'm', cloth = strchr(k.has, 'H') != nullptr, small = liner || room || net || cloth || k.lamp == 's' || h.eave > 0;
  const Finish sheet = liner && k.beam ? S(k.beam, M_PLAIN, .22f) : S(0xf0efe9, M_PLAIN, .16f), lath = liner && k.beam ? S(rgb(k.beam) * .85f, M_PLAIN, .18f) : white;
  int nth[128] = {};  // how many of the kind there were: no two alike side by side
  const float out = .035f, foot = k.on == 't' ? .54f : cloth ? 1.08f : small ? .62f : h.sky == 'A' ? .40f : .50f;  // under a folded roof the wall ends lower
  if (k.on == 't') bench(g);
  if (room) steel9(g);
  auto curve = [&](std::vector<float> y, float o) {
    std::vector<vec3> p;
    for (float a : y) p.push_back({V(g, a) - g * o, UP + a, 0});
    return p;
  };
  auto rail = [&](float y, float r, const Finish &f) {  // half round, along the whole wall
    const float v = V(g, y) - g * .12f;
    w.sweep(along(-half + .3f, half - .3f), {{v, UP + y - r, 0}, {v - g * r * .7f, UP + y - r * .7f, 0}, {v - g * r, UP + y, 0}, {v - g * r * .7f, UP + y + r * .7f, 0}, {v, UP + y + r, 0}}, {v, UP + y, 0}, true, f, true);
  };
  auto before = [&](const std::vector<float> &y, float o) {  // from now on things hang on what stands before the wall, bent at these heights
    HallWall &f = w.face[e];
    f.u.clear(), f.cut.clear(), f.corner.clear();
    for (float a : y) f.corner.push_back({V(g, a) - g * o, a});
    f.add(along(-half + .3f, half - .3f), -half + .3f, half - .3f);
  };
  if (liner) {  // sheets of white metal before the wall, between two rails
    w.sweep(along(-half + .3f, half - .3f), curve({.45f, 1.05f, 1.65f, 2.25f, 2.85f}, .17f), {0, UP + 1.6f, 0}, false, sheet, true);
    rail(.45f, .08f, lath), rail(2.92f, .17f, lath);
    before({.45f, 1.05f, 1.65f, 2.25f, 2.85f}, .17f);
    w.m.st = S(0x6a6a68, M_PLAIN, .5f);
    for (auto &q : set.side[e])
      if (q.what == 'n' && !k.beam)
        for (float x : {q.u - q.len * .5f - .06f, q.u + q.len * .5f + .06f}) {  // the seams beside the narrow bays with the name
          Dig d = here(x);
          d.m.st = S(0x5a5a58, M_PLAIN, .5f);
          for (int i = 0; i < 2; i++) {
            const float y0 = .53f + i * 1.12f, y1 = y0 + 1.12f;
            d.m.quad({-.012f, y0, V(g, y0) - g * .195f}, {.012f, y0, V(g, y0) - g * .195f}, {.012f, y1, V(g, y1) - g * .195f}, {-.012f, y1, V(g, y1) - g * .195f});
          }
        }
  }
  if (liner && k.beam) {  // the joints of the gold sheets, and a slit for the air low down in every other one
    static const float Y[] = {.45f, 1.05f, 1.65f, 2.25f, 2.85f};
    auto on = [&](float y) {  // the sheet itself, which is flat between these heights
      const int j = std::min(3, (int)((y - .45f) / .60f));
      return lerp(V(g, Y[j]), V(g, Y[j + 1]), (y - Y[j]) / (Y[j + 1] - Y[j])) - g * .180f;
    };
    for (int i = 1, n = (int)roundf(2 * half / 2.6f); i < n; i++) {
      Dig d = here(-half + i * 2 * half / n);
      d.m.st = S(0x4a3b20, M_PLAIN, .6f);
      for (int j = 0; j < 4; j++) d.m.quad({-.006f, Y[j], on(Y[j])}, {.006f, Y[j], on(Y[j])}, {.006f, Y[j + 1], on(Y[j + 1])}, {-.006f, Y[j + 1], on(Y[j + 1])});
      if (i & 1) d.m.quad({.9f, .70f, on(.70f)}, {1.7f, .70f, on(.70f)}, {1.7f, .76f, on(.76f)}, {.9f, .76f, on(.76f)});
    }
  }
  if (net) {  // bars of green metal crossed like a net, between two rails
    laid(w.m, {.42f, .42f}, [&] { w.sweep(along(-half + .3f, half - .3f), curve({.45f, 1.05f, 1.65f, 2.25f, 2.90f}, .10f), {0, UP + 1.6f, 0}, false, S(0x2c7a50, M_FENCE, .5f), true); });
    rail(.45f, .07f, white), rail(2.95f, .13f, S(k.iron, M_PLAIN, .25f));
    before({.45f, 1.05f, 1.65f, 2.25f, 2.90f}, .10f);
  }
  if (strchr(k.has, 'H')) {  // a cloth over the bare wall, and below it an apron of white ribs
    static const std::vector<float> Y{1.0f, 1.5f, 2.0f, 2.5f, 3.0f, 3.35f};
    const float a = -half + .3f, L = 2 * half - .6f;
    const int n = (int)roundf(L / 9.2f);
    w.sweep(along(a, a + L), {{V(g, .06f) - g * .05f, UP + .06f, 0}, {V(g, .5f) - g * .20f, UP + .5f, 0}, {V(g, 1.0f) - g * .16f, UP + 1.0f, 0}, {V(g, 1.03f), UP + 1.03f, 0}}, {0, UP + 2, 0}, false, S(0xdedcd4, M_CORRUGATE, .5f), true);
    const Finish f = print(.03f);
    for (int i = 0; i < n; i++) {
      const float x = a + L * (i + .5f) / n, X = L / n * .5f;
      Dig d = here(x);
      d.m.st = f;
      const vec4 uv = LookArt::cloth;
      for (size_t j = 0; j + 1 < Y.size(); j++) pane(d.m, {g * X, Y[j], V(g, Y[j]) - g * .07f}, {-g * X, Y[j], V(g, Y[j]) - g * .07f}, {-g * X, Y[j + 1], V(g, Y[j + 1]) - g * .07f}, {g * X, Y[j + 1], V(g, Y[j + 1]) - g * .07f}, {0, -.3f, -g}, {uv.x, lerp(uv.y, uv.w, (Y[j] - 1) / 2.35f), uv.z, lerp(uv.y, uv.w, (Y[j + 1] - 1) / 2.35f)});
    }
    before({.06f, 1.0f, 1.5f, 2.0f, 2.5f, 3.0f, 3.35f}, .08f);
  }
  if (strchr(k.has, 'G')) frames(g);
  int ad = e * 20;
  for (auto &q : set.side[e]) {
    Dig d = here(q.u);
    const float one = hallLen(k, 'p');
    switch (q.what) {
      case 'n': case 'l':
        slab(q.u, 0, g, k.pw, k.low, k.low + k.ph, out, name, LookArt::shines(k) ? .22f : .05f, LookArt::rim(k));
        q.what == 'n' ? maps(q.u, 0, g, out) : perch(d, 0, g);
        if (k.under) slab(q.u, 0, g, 1.80f, k.low - .21f, k.low - .03f, out, LookArt::under[&k - HALL_LOOK], .05f, LookArt::rim(k));
        if (q.what == 'n' && h.flat && strcmp(k.line, "1")) paper(q.u, 0, g, 2.7f, 1.908f, 2.072f, out, LookArt::ways, print(.05f));
        break;
      case 'p': case 's': case 'd': case 'D': {
        const bool two = q.what == 'd' || q.what == 'D';
        for (int i = 0; i < (two ? 2 : 1); i++) poster(q.u, two ? (i - .5f) * (one - .02f) : 0, g, Posters::wideAt(stn, ad++), small ? 2.95f : 4, small ? 2.21f : 3, foot, k.frame, liner ? .02f : net ? .015f : .03f);
        if (q.what == 's' || q.what == 'D') seats(d, 0, g, q.u);
        break;
      }
      case 'A': case 'N': case 'S': case 'C': case 'M': case 'W': case 'e': case 'c': case 'P': case 'K': case 'Q': case 'm': case 'V': case 'I': case 'O': case 'R': case 'Y': case 'y': case 'h': work(d, q.u, q.what, g, out, nth[(int)q.what]++ + e * 4 + (q.what == 'S' ? 0 : stn)); break;
      case 'a':
        slab(q.u, 0, g, k.pw, k.low, k.low + k.ph, out, name, .05f, LookArt::rim(k)), maps(q.u, 0, g, out);
        break;
      case '1': case '5': case '2': case '4': case '8': case '3': case '6': itemLeft(d, q.u, q.what, g, out, ad); break;
      case 'r': poster(q.u, 0, g, LookArt::red, 4, 3, foot, k.frame), seats(d, 0, g); break;
      case 'X': deepCase(d, q.u, g, Posters::wideAt(stn, ad++)); break;
      case 'x': case 'Z': case 'E': item9(d, q.u, q.what, g, ad); break;
      case 'q': item9(d, q.u, q.what, g, ad); break;
      case 'H': case 'J': item9(d, q.u, q.what, g, ad); break;
      case 'w': case 'z': case 'k': item9(d, q.u, q.what, g, ad); break;
      case 'b': chest(d, 0, g, 1.80f, 2.30f, .55f, LookArt::box, white); break;
      case 'B': chest(d, 0, g, 5.20f, 2.42f, .50f, LookArt::long_, white); break;
      case 'L': chest(d, 0, g, 3.50f, 2.24f, .55f, LookArt::letters[ad & 1], S(0x4a4b50, M_PLAIN, .3f)); break;
      case 'v': chest(d, 0, g, 1.30f, 2.0f, .70f, LookArt::vend, S(0x62b545, M_PLAIN, .3f), .09f); break;
      case 'i': chest(d, 0, g, .86f, 2.08f, .03f, LookArt::door, white); break;
      case 'j': {
        paper(q.u, 0, g, 3.22f, 1.44f, 2.74f, .03f, LookArt::papers, print(.04f));
        slab(q.u, 0, g, 1.36f, .82f, 1.32f, out, name, .05f, S(0x101a52, M_PLAIN, .2f));
        break;
      }
      case 'o': slab(q.u, 0, g, 3.96f, 1.0f, 2.26f, out, LookArt::potato[q.u > 0], .15f, S(0xe9e2c8, M_PLAIN, .3f)); break;
      case 'g': {  // a case of glass with a few of them on velvet
        const float v = V(g, 0) - g * .32f;
        d.both({-.65f, 0, v - g * .26f}, {.65f, .86f, v + g * .40f}, S(0xe9e2c8, M_PLAIN, .3f), SF_METAL);
        d.deck(-.60f, .60f, v - .22f, v + .22f, .865f, S(0x3c1414, M_CLOTH, .9f));
        d.g.st = S(0xcfe4e0, M_PANE, .08f, 0, .04f);
        d.g.bbox({-.65f, .86f, v - .26f}, {.65f, 1.36f, v + .26f}, 4);
        for (int i = 0; i < 4; i++) d.m.st = S(i == 2 ? 0x4a2d5c : i & 1 ? 0xb0525a : 0xc89a54, M_PLAIN, .7f), d.m.ball({-.42f + i * .28f, .92f, v + (i & 1 ? .06f : -.05f)}, {.10f, .055f, .065f}, 6, 4);
        break;
      }
      case 't': {  // he hands one to a poor man, before a picture of the field
        const Finish stone = S(0xe9e0c6, M_PLAIN, .55f), cream = S(0xe9e2c8, M_PLAIN, .3f);
        const float b = V(g, 0) - g * .10f, f = b - g * .62f;
        d.both({-1.10f, 0, f}, {1.10f, .52f, V(g, .5f)}, cream, SF_BRICK);
        d.m.st = print(.05f);
        pane(d.m, {g * 1.02f, .52f, b}, {-g * 1.02f, .52f, b}, {-g * 1.02f, 2.80f, b}, {g * 1.02f, 2.80f, b}, {0, 0, -g}, LookArt::field);
        for (float o : {-1.06f, 1.06f}) d.block({o - .06f, .52f, b - g * .08f}, {o + .06f, 2.86f, V(g, 1.4f)}, cream);
        d.block({-1.12f, 2.68f, b - g * .10f}, {1.12f, 2.94f, V(g, 1.4f)}, cream);
        auto man = [&](float x, float y, float s_, float turn, vec3 lean, vec3 hand) {
          const vec3 X{cosf(turn), 0, sinf(turn)}, Z{-sinf(turn), 0, cosf(turn)};
          static const vec3 r[] = {{.30f, .205f, .165f}, {.56f, .16f, .125f}, {.72f, .125f, .10f}, {.90f, .165f, .11f}, {1.02f, .155f, .085f}, {1.07f, .07f, .06f}, {1.14f, .05f, .05f}};  // a long coat, open from the knees down
          const auto P = [&](float a, float h_, float b_) { return vec3{x, y + h_ * s_, f + g * .30f} + lean * (h_ * h_) + X * (a * s_) + Z * (b_ * s_); };
          Ring q_[7];
          for (int i = 0; i < 7; i++) q_[i] = {P(0, r[i].x, 0), X * (r[i].y * s_), Z * (r[i].z * s_), stone.col, M_PLAIN, .55f};
          d.m.st = stone;
          d.m.loft(q_, 7, 8);
          for (float o : {-1.f, 1.f}) {
            d.m.cyl(P(o * .085f, 0, 0), P(o * .075f, .34f, 0), .062f * s_, .055f * s_, 5, false);
            d.m.box(P(o * .09f, .025f, 0) - vec3{0, 0, g * .05f}, {.05f * s_, .03f, .12f * s_}, 8);
          }
          const vec3 top = q_[6].c;
          d.m.ball(top + vec3{0, .10f * s_, 0} + lean * .1f, {.076f * s_, .108f * s_, .088f * s_}, 8, 5);
          const float o = sgn(hand.x - x);
          const vec3 s0 = P(o * .15f, .99f, 0), e0 = lerp(s0, hand, .52f) + vec3{0, -.13f * s_, 0}, s1 = P(-o * .16f, .99f, 0), e1 = P(-o * .225f, .70f, 0);
          Kit::strut(d.m, s0, e0, .085f * s_, .085f * s_), Kit::strut(d.m, e0, hand, .065f * s_, .065f * s_);
          Kit::strut(d.m, s1, e1, .085f * s_, .085f * s_), Kit::strut(d.m, e1, P(-o * .15f, .52f, -g * .17f), .065f * s_, .065f * s_, true);
          return top;
        };
        const vec3 give{g * .02f, 1.26f, f + g * .16f};
        const vec3 head = man(-g * .34f, .52f, 1.18f, 0, {}, give);
        man(g * .42f, .52f, .92f, 0, {-g * .16f, 0, 0}, give - vec3{0, .06f, 0});
        d.m.st = stone, d.m.cyl(head + vec3{0, .205f, 0}, head + vec3{0, .235f, 0}, .145f, .125f, 7), d.m.cyl(head + vec3{0, .235f, 0}, head + vec3{0, .30f, 0}, .085f, .06f, 7);
        d.m.st = S(0xc89a54, M_PLAIN, .7f), d.m.ball(give, {.06f, .045f, .045f}, 6, 4);
        break;
      }
      case 'f': case 'F': {
        if (!h.flat) {  // it bends with the wall
          poster(q.u, 0, g, LookArt::foil[(ad++ + e) & 1], 9.0f, 2.84f, .55f, '-', .01f);
          if (q.what == 'F') seats(d, g * 2.2f, g);
          break;
        }
        paper(q.u, 0, g, 9.1f, .55f, .55f + 9.1f * 284 / 900, .012f, LookArt::foil[(ad++ + e) & 1], print(.04f));
        if (q.what == 'F') seats(d, g * 2.2f, g);
        break;
      }
    }
  }
  // signs on the edge of the platform, for whoever stands on the other one
  for (float x = -half + 9; x < half - 5; x += 15) {
    Dig d = here(x);
    d.m.st = print(.03f);
    const float v = edge(g, x, g * .36f) - g * .012f, v1 = edge(g, x, -g * .36f) - g * .012f;
    pane(d.m, {g * .36f, -.30f, v}, {-g * .36f, -.30f, v1}, {-g * .36f, -.12f, v1}, {g * .36f, -.12f, v}, {0, 0, -g}, LookArt::warn);
  }
}

// What stands in the middle of an island: seats, and the name with its maps between two posts.
void HallDress::islands() {
  for (float g : h.twin ? std::vector<float>{1, -1} : std::vector<float>{1}) {
    const float v = h.twin ? g * (h.eave > 0 ? HallShape::FAR_SEAT : 5.62f) : h.wide ? -ISLE_MID : 0;
    for (float u : set.row) {
      Dig d = here(u);
      const float pitch = hallPitch(k), L = (k.row - 1) * pitch;
      for (int i = 0; i < k.row; i++) {
        const float x = i * pitch - L * .5f;
        if (k.seat == 'a' && h.wide)
          for (float to : {1.f, -1.f}) bowl(d.m, {x, .61f, v + to * .30f}, to), d.m.st = S(k.base, M_METAL, .4f, 0, .5f), Kit::strut(d.m, {x, .20f, v + to * .05f}, {x, .40f, v + to * .22f}, .06f, .06f);
        else if (k.seat == 'a') bowl(d.m, {x, .61f, v}, g), d.m.st = S(k.base, M_METAL, .4f, 0, .5f), Kit::strut(d.m, {x, 0, v - g * .06f}, {x, .40f, v - g * .06f}, .09f, .09f);
        else if (h.wide || h.eave > 0)
          for (float to : {1.f, -1.f}) shell(d.m, x, .44f, v + to * .10f, to);
        else if (k.seat != 'b') shell(d.m, x, .44f, v + g * .12f, -g);
      }
      if (k.seat == 'b') {
        for (float e : {-1.f, 1.f}) long_(d, 0, v - e * .02f, e);
        continue;
      }
      if (h.eave > 0) {  // on a plinth of tiles
        const HallSkin t = hallSkin('s', k.base);
        laid(d.m, t.k, [&] { d.block({-L * .5f - .45f, 0, v - .50f}, {L * .5f + .45f, .40f, v + .50f}, t.f, 4); });
      } else if (k.seat == 'm' || h.wide) d.block({-L * .5f - .28f, .20f, v - .20f}, {L * .5f + .28f, .38f, v + .20f}, S(k.base, M_PLAIN, .4f)), d.block({-L * .4f - .12f, 0, v - .12f}, {-L * .4f + .12f, .20f, v + .12f}, S(k.base, M_PLAIN, .4f)), d.block({L * .4f - .12f, 0, v - .12f}, {L * .4f + .12f, .20f, v + .12f}, S(k.base, M_PLAIN, .4f));
      const float deep = h.eave > 0 ? .50f : h.wide ? .55f : .30f;
      d.hard({-L * .5f - .32f, 0, v - deep}, {L * .5f + .32f, .46f, v + deep}, SF_METAL, true);
    }
    const float wide = h.twin ? 2.94f : k.pw, high = h.twin ? .43f : k.ph;
    for (float u : h.twin ? std::vector<float>{-16.8f, 0, 16.8f} : std::vector<float>{-15.5f, 0, 15.5f}) {
      bool hole = false;
      for (auto &q : hallDoors(stn)) hole |= (q.kind == HallDoor::DOWN || q.kind == HallDoor::UP) && std::max(q.u0, q.u1) > u - 2 && std::min(q.u0, q.u1) < u + 2;
      if (hole) continue;
      Dig d = here(u);
      const float P = std::max(wide * .5f + .12f, 1.42f);
      d.m.st = S(0x8b8f92, M_METAL, .4f, 0, .6f);
      for (float e : {-P, P}) Kit::strut(d.m, {e, 0, v}, {e, k.low + high + .1f, v}, .09f, .09f), d.hard({e - .06f, 0, v - .06f}, {e + .06f, 2.4f, v + .06f}, SF_METAL);
      Kit::strut(d.m, {-P, k.low + high + .06f, v}, {P, k.low + high + .06f, v}, .07f, .07f);
      for (float f : {-1.f, 1.f}) {
        d.sign({0, k.low + high * .5f, v + f * .045f}, wide, high, {0, 0, f}, name, .05f);
        for (int i = 0; i < 2; i++) d.sign({(i - .5f) * 1.38f, 1.36f, v + f * .045f}, 1.30f, 1.09f, {0, 0, f}, LookArt::map[i], .05f);
      }
      for (float e : {-1.f, 1.f}) d.face({e * 1.36f, .81f, v - .045f}, {e * 1.36f, .81f, v + .045f}, {e * 1.36f, 1.91f, v + .045f}, {e * 1.36f, 1.91f, v - .045f}, {e, 0, 0}, white);
      d.hard({-1.36f, .80f, v - .05f}, {1.36f, 1.92f, v + .05f}, SF_METAL, true);
    }
  }
}

// Two halls side by side: the wall between them, with wide arched openings and the name over each.
void HallDress::middle(bool fine) {
  static constexpr float T = .09f, HW = 1.62f, SILL = -.35f, SPRING = 1.05f, TOP = 2.08f;  // half as thick as that: trains pass close by on either side
  const float roof = 2 * h.SP, foot = RAIL_BED - RAIL_UP, step = 2 * half / 9;
  const HallSkin t = hallSkin(k.tile, 0xf3f1ea, k.worn);
  const int N = fine ? 6 : 2;
  auto X = [&](int i) { return -HW * cosf(PI * i / N); };
  auto Y = [&](int i) { return SPRING + (TOP - SPRING) * sinf(PI * i / N); };
  for (int j = 0; j < 9; j++) {
    Dig d = here(-half + (j + .5f) * step);
    const float a = -step * .5f, b = step * .5f;
    laid(d.m, t.k, [&] {
      for (float g : {-1.f, 1.f}) {
        d.along(a, b, g * T, foot, SILL, g, t.f), d.along(a, b, g * T, TOP - .008f, roof, g, t.f), d.along(a, -HW, g * T, SILL, TOP, g, t.f), d.along(HW, b, g * T, SILL, TOP, g, t.f);
        for (int i = 0; i < N; i++) d.face({X(i), Y(i), g * T}, {X(i + 1), Y(i + 1), g * T}, {X(i + 1), TOP, g * T}, {X(i), TOP, g * T}, {0, 0, g}, t.f);
      }
      if (!fine) return;
      for (int i = 0; i < N; i++) d.face({X(i), Y(i), -T}, {X(i + 1), Y(i + 1), -T}, {X(i + 1), Y(i + 1), T}, {X(i), Y(i), T}, {0, -1, 0}, t.f);
      for (float e : {-1.f, 1.f}) d.across(-T, T, e * HW, SILL, SPRING, -e, t.f);
      d.deck(-HW, HW, -T, T, SILL, t.f);
    });
    if (!fine) continue;
    for (float g : {-1.f, 1.f}) d.sign({0, 2.42f, g * (T + .012f)}, 2.94f, .43f, {0, 0, g}, name, .05f);
    d.hard({a, foot - .3f, -T}, {b, SILL, T}, SF_BRICK), d.hard({a, SILL, -T}, {-HW, roof, T}, SF_BRICK), d.hard({HW, SILL, -T}, {b, roof, T}, SF_BRICK), d.hard({-HW, TOP, -T}, {HW, roof, T}, SF_BRICK);
  }
}

// Heavy beams of steel from wall to wall and light ones along the hall; the little vaults between those run on over the heavy ones, whose sides close them with half moons in their own colour.
void HallDress::girders(float u0, float u1, float v0, float v1, float y1) const {
  const float y0 = y1 - .60f, spring = y1 - .40f, rise = .35f, a = u0, L = u1 - u0, wide = v1 - v0, T = .15f, web = .19f;
  const int n = (int)roundf(L / 4.4f), nv = (int)roundf(wide / 2.0f);
  const Finish iron = S(k.beam, M_PLAIN, .4f), arch = k.arch == 0xe6dcc4 || strchr(k.has, 'w') ? tiles(TI_BEVEL, k.arch, .3f) : S(k.arch, M_PLAIN, .7f), nails = S(k.beam, M_SIGN, .75f, .015f);
  const Cuts all = along(a, a + L);
  MB &m = w.m;
  for (int j = 0; j < nv; j++) {
    const float a0 = v0 + wide * j / nv, a1 = v0 + wide * (j + 1) / nv;
    std::vector<vec3> p;
    for (int i = 0; i <= 6; i++) {
      const float x = i / 3.f - 1;
      p.push_back({lerp(a0, a1, i / 6.f), UP + spring + rise * (1 - x * x), 0});
    }
    w.sweep(all, p, {(a0 + a1) * .5f, UP, 0}, false, arch, true);
    if (j) w.bar(all, a0, 0, UP + spring - .05f, UP + spring + .06f, .05f, iron, true);
  }
  for (int i = 0; i <= n; i++) {
    Dig d = here(a + L * i / n);
    m.st = nails;
    d.m.st = nails;
    d.m.quadUV({-T, y0, v0}, {-T, y0, v1}, {T, y0, v1}, {T, y0, v0}, LookArt::rivets);
    for (float e : {-T, T}) {
      const float b0 = e > 0 ? v1 : v0, b1 = e > 0 ? v0 : v1;
      d.m.st = nails;
      d.m.quadUV({e, y0, b0}, {e, y0, b1}, {e, y0 + web, b1}, {e, y0 + web, b0}, LookArt::rivets);
      d.face({e, y0 + web, b0}, {e, y0 + web, b1}, {e, y1, b1}, {e, y1, b0}, {e, 0, 0}, iron);
    }
  }
  for (float g : {-1.f, 1.f}) w.bar(along(a + .03f, a + L - .03f), (g > 0 ? v1 : v0) - g * .05f, 0, UP + spring - .10f, UP + y1, .05f, iron, true);
}

// What only one hall has.
void HallDress::extras() {
  const auto is = [&](const char *n) { return !strcmp(k.name, n) && strcmp(k.line, "3bis"); };
  ornaments();
  if (h.mod) return;
  vaults();
  if (strchr(k.has, 'D')) girders(-7.5f, 7.5f, -5.85f, 5.85f, 4.36f);  // its ends are ribs of tiles, see HALL_RIB
  if (k.vault == 'I' && strchr(k.has, 'c')) concrete();
  else
  if (k.vault == 'I' && strchr(k.has, 's')) {  // a slab, and broad beams below it
    const float y1 = h.CROWN, L = 2 * half - .54f;
    const Finish beam = S(k.beam, M_PLAIN, .45f);
    w.sheet(along(-half + .27f, half - .27f), {h.L, UP + y1 - .16f, 0}, {h.R, UP + y1 - .16f, 0}, false, S(k.arch, M_PLAIN, .7f));
    for (int i = 0, n = (int)roundf(L / 3.6f); i <= n; i++) here(-half + .27f + L * i / n).block({-.55f, y1 - .46f, h.L}, {.55f, y1 - .1f, h.R}, beam, 8 | 16 | 32);
  } else if (k.vault == 'I')
    girders(-half + .27f, half - .27f, h.L, h.R, h.CROWN);
  if (h.wide) islands();
  if (!strcmp(k.line, "9")) extras9();
  if (!strcmp(k.line, "8") || !strcmp(k.line, "10")) extrasLeft();
  if (is("Parmentier")) {  // a plant with its roots, painted on the tiles of the end wall
    Dig d = here(-half + .27f);
    d.sign({.01f, 1.95f, 5.15f}, 2.1f, 2.1f, {1, 0, 0}, LookArt::plant, .05f);
  }
  if (is("Wagram")) {  // the round mouth of an air shaft in the vault
    Dig d = here(7);
    const float y = 4.35f, v = V(-1, y), r = .62f;
    const vec3 n = norm(vec3{0, -(V(-1, y + .1f) - V(-1, y - .1f)), .2f}), up = cross(vec3{1, 0, 0}, n) * -1.f, c = vec3{0, y, v} + n * .07f;
    std::vector<Knot> e;
    for (int i = 0; i < 14; i++) {
      const vec3 o = vec3{1, 0, 0} * cosf(TAU * i / 14) + up * sinf(TAU * i / 14);
      e.push_back({c + o * r, o, n});
    }
    bead(d.m, e, .07f, S(0xf4f2ec, M_PLAIN, .15f));
    d.m.st = S(0x0c0c0d, M_RUBBER, .95f);
    const uint32_t m = d.m.vert(c, n, {0, 0});
    for (auto &q : e) d.m.vert(q.p, n, {0, 0});
    for (uint32_t i = 0; i < 14; i++) d.m.tri(m, m + 1 + i, m + 1 + (i + 1) % 14);
  }
  if (is("Pere Lachaise") || is("Saint-Lazare"))  // beside the way out: steel flaps that open outwards only, and before them a fence
    for (float g : {-1.f, 1.f}) {
      Dig d = here(half - 5.5f);
      const float v1 = V(g, .5f), v0 = v1 - g * 1.25f;
      if (k.vault == 'I' && is("Pere Lachaise")) {
        Rng r(33);
        d.m.st = S(0xb9bdc0, M_METAL, .3f, 0, .9f);
        for (int i = 0; i < 9; i++) {  // rods bent like twigs
          float v = lerp(v0, v1, (i + .5f) / 9), y = 0;
          for (int j = 0; j < 3; j++) {
            const float to = v + r.r(-.13f, .13f), y2 = y + (j == 2 ? r.r(.45f, .75f) : .62f);
            d.m.quad({0, y, v - .016f}, {0, y, v + .016f}, {0, y2, to + .014f}, {0, y2, to - .014f}), v = to, y = y2;
          }
        }
        d.block({-.03f, .06f, v0}, {.03f, .12f, v1}, steel);
      } else {
        d.block({-.02f, .12f, v0 + g * .10f}, {.02f, 1.75f, v1 - g * .08f}, S(0xc4c8ca, M_METAL, .28f, 0, .85f));
        d.block({-.03f, .85f, v0 + g * .16f}, {.03f, 1.0f, v1 - g * .14f}, S(0x2f9e4f, M_PLAIN, .4f));
      }
      d.m.st = steel;
      Kit::strut(d.m, {0, 0, v0}, {0, 1.95f, v0}, .08f, .08f), Kit::strut(d.m, {0, 1.95f, v0}, {0, 1.95f, v1}, .08f, .08f);
      d.hard({-.05f, 0, v0}, {.05f, 1.95f, v1}, SF_METAL);
    }
  if (is("Gambetta") || is("Saint-Lazare")) {  // dashes on the floor that part those who come from those who go
    const Finish f = S(0xe4e1d8, M_PLAIN, .6f), arrow = S(0xd8ad3c, M_PLAIN, .6f);
    for (float g : {-1.f, 1.f})
      for (float x = -half + 3; x < half - 2; x += 5.4f) {
        Dig d = here(x);
        d.deck(-.45f, .45f, g * 4.95f - .04f, g * 4.95f + .04f, .006f, f);
        if (is("Saint-Lazare") && ((int)(x + 99) / 5 & 1)) d.face({1.9f, .006f, g * 5.5f - .22f}, {1.9f, .006f, g * 5.5f - .22f}, {2.5f, .006f, g * 5.5f}, {1.9f, .006f, g * 5.5f + .22f}, {0, 1, 0}, arrow);
      }
  }
}
