// ============================================================================
//  THE METRO OF PARIS: HOW ITS HALLS, WAYS AND ENTRANCES LOOK
//     One row for every name, and one for its openings where they are of
//     different kinds, all read from dated photographs of today. A name
//     without a row keeps the plain look, so a line can be added by adding
//     rows. The pieces they are made of stand below: ceilings, ticket walls,
//     gates, plans of the quarter, railings, arches and masts for the street.
//     metro_rooms.inc knows where everything goes and asks for it here.
// ============================================================================
enum HallTop : uint8_t {
  HT_PLAIN,   // light beams and strips: the look of all that have no row
  HT_BEAMS,   // riveted steel beams with little brick arches between them
  HT_GRID,    // a metal grid, some of its fields lit
  HT_SHEETS,  // black beams with holes, white sheets that glow between them
  HT_FLAT,    // low and white
  HT_VAULT,   // three white vaults
  HT_SMALL,   // small vaults in bevelled tile
  HT_SLATS,   // pale slats side by side
  HT_DOMES,   // low tiled domes on thick round columns
  HT_RIBS,    // plain white with deep beams across it, under them pipes and a duct
  HT_LINES,   // smooth sheets crossed by lines of light: a dark one shines like water
  HT_BAYS,    // square bays between broad beams, a great round lamp in each
  HT_BARREL,  // one wide vault in tile over everything
  HT_RINGS,   // dark sheets of metal with rings of light; Z: three great ones round the middle, a band of bronze with holes, rays on the floor below
  HT_CROSS    // smooth shallow vaults that cross each other, a dark cone for a lamp in each
};
enum HallLamp : uint8_t { HL_NONE, HL_TUBES, HL_SAUCERS, HL_SHORT, HL_BOXES, HL_LONG, HL_PAIRS, HL_DISCS, HL_FIELDS, HL_RAILS };  // LONG: rows of tubes from one end to the other; PAIRS: two and two round ones on short cylinders;
// DISCS: a few very broad flat ones; FIELDS: square panes with bars; RAILS: long dark rails that hang low, lit from below
// The colours of the lowest row of tiles and of the band, as the platforms have them.
enum : unsigned { TC_BLACK = 0x1c1c1e, TC_GREEN = 0x4a654b, TC_GREY = 0x8fa3a8, TC_PALE = 0xa9bcc4, TC_DUSK = 0x7f9a9b, TC_BROWN = 0x93583c, TC_DEEP = 0x2f4f3a, TC_NIGHT = 0x24336a, TC_WINE = 0x7a2a30, TC_RUST = 0x7d4030, TC_YELLOW = 0xe3b21c, TC_OCHRE = 0xb98a2c };
struct RoomFace {
  const char *name;  // as in ROOM_GROUP
  const char *line;  // only its halls of this line; null: whatever else belongs to the name, its ways and openings too
  HallTop top;
  HallLamp lamp;
  unsigned beam, skirt, band, floor, light;  // light: what tint its lamps have
  uint8_t busy;                              // how many people are about: 0 hardly any, 5 the station at a great terminus
  // What stands in it, the most telling first. N newsstand, B bakery, F flowers, P photo booth, C coffee, k somebody with a keyboard; m a wall picture of red splinters, c a fluted iron
  // column, R columns that carry the domes, g glass walls beside the gates, v a glass case with blue light, r a blue call pillar, l a figure of coloured light, e lift doors, h lamps on
  // the walls, u posters all round, H beams twice as heavy, or a grid with panels of dark steel; a the band has a pattern, q fields of blue and speckled mosaic in its passages; b the arches between the beams are bare cream brick, not painted;
  // O round piers that open towards the ceiling, K the square ones are in upright beige tile, M a wall of lit plans, S a black shop front that is shut, U a machine for money, p purple ticket machines, I a pair of
  // screens over the gates, X a red cross or a green arrow at every lane, W the columns R are drums of grey stone, lit blue from below, V half a round of black sheets that hang before the gates, violet light on the beams, w walls of smooth pale stone, t of bare concrete, A its passages are in silver tile, G they are glazed brown, T they have girders or ribs like the hall, Y the long ones have portals of steel with a line of light, D the band is a row of green diamonds; a on a brown skirting: the pattern is brown too;
  // E its tubes of light end before a pier and go on behind it;
  // f the cream tiles of the floor go on from the gates to the walls, s they are slabs of grey stone, n there are none, but bands of grey stone, x only the black asphalt
  const char *has;
};
static constexpr unsigned HF_BLACK = 0x2a292c, HF_STONE = 0x9b9a96, HF_CREAM = 0xcdbfa8, HF_PINK = 0xb58a80, HF_SALMON = 0xc99a82, HF_IRON = 0x565c61;
static const RoomFace ROOM_FACE[] = {
    {"Louise Michel", nullptr, HT_SMALL, HL_SHORT, 0xe9e4d8, TC_BROWN, TC_BROWN, HF_BLACK, 0xffffff, 1, "Pr"},
    {"Porte de Champerret", nullptr, HT_FLAT, HL_TUBES, 0xe4dfd2, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 2, "NC"},
    {"Pereire", nullptr, HT_VAULT, HL_SHORT, 0xeeeae0, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 1, "P"},
    {"Wagram", nullptr, HT_FLAT, HL_SAUCERS, 0xeeeae0, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 1, "r"},
    {"Malesherbes", nullptr, HT_FLAT, HL_SAUCERS, 0xeeeae0, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 1, "Pf"},
    {"Villiers", nullptr, HT_GRID, HL_NONE, 0x6f777c, TC_GREY, TC_GREY, HF_BLACK, 0xdceaff, 3, "NCrPn"},
    {"Europe", nullptr, HT_SHEETS, HL_NONE, 0x1b1c1e, TC_GREY, TC_DUSK, HF_BLACK, 0xffffff, 1, "rx"},
    {"Saint-Lazare", "12", HT_DOMES, HL_NONE, 0xe9e2d0, TC_GREEN, TC_GREEN, HF_CREAM, 0xfff4e2, 5, "RNF"},
    {"Saint-Lazare", "14", HT_RINGS, HL_NONE, 0x4b4e52, 0x6d7174, 0x6d7174, HF_STONE, 0xfff6e8, 5, "ZxwNCrP"},
    {"Saint-Lazare", nullptr, HT_BEAMS, HL_TUBES, HF_IRON, TC_BLACK, TC_GREEN, HF_BLACK, 0xffffff, 5, "NCBrbfE"},
    {"Havre - Caumartin", nullptr, HT_SLATS, HL_NONE, 0xe6e0d2, TC_BLACK, TC_NIGHT, HF_BLACK, 0xffffff, 4, "uqCNf"},
    {"Opera", "A", HT_GRID, HL_NONE, 0x4a4f55, TC_BLACK, 0x8a3f4a, HF_STONE, 0xffffff, 4, "NBC"},
    {"Opera", "3", HT_GRID, HL_NONE, 0x5a5f62, TC_DEEP, TC_DEEP, HF_BLACK, 0xffffff, 4, "FNkPxH"},
    {"Opera", nullptr, HT_BEAMS, HL_TUBES, HF_IRON, TC_DEEP, TC_DEEP, HF_BLACK, 0xffffff, 4, "FNkP"},
    {"Quatre Septembre", nullptr, HT_BEAMS, HL_BOXES, HF_IRON, TC_GREY, TC_GREY, HF_BLACK, 0xffecca, 1, "r"},
    {"Bourse", nullptr, HT_BEAMS, HL_TUBES, HF_IRON, TC_GREY, TC_GREY, HF_BLACK, 0xffffff, 2, "gNE"},
    {"Sentier", nullptr, HT_GRID, HL_NONE, 0x737a7e, TC_BLACK, TC_DUSK, HF_BLACK, 0xffffff, 2, "lhB"},
    {"Reaumur - Sebastopol", nullptr, HT_BEAMS, HL_TUBES, HF_IRON, TC_GREY, TC_GREY, HF_BLACK, 0xffffff, 3, "cNPCsE"},
    {"Arts et Metiers", nullptr, HT_BEAMS, HL_TUBES, 0x676d71, TC_BROWN, TC_BROWN, HF_BLACK, 0xffffff, 3, "vBNx"},
    {"Temple", nullptr, HT_BEAMS, HL_TUBES, HF_IRON, TC_PALE, TC_PALE, HF_BLACK, 0xffffff, 1, "m"},
    {"Republique", nullptr, HT_BEAMS, HL_TUBES, HF_IRON, TC_DEEP, TC_DEEP, HF_BLACK, 0xffffff, 5, "aPNkFCx"},
    {"Parmentier", nullptr, HT_BEAMS, HL_SAUCERS, 0x7b8b99, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 2, "B"},
    {"Rue Saint-Maur", nullptr, HT_BEAMS, HL_TUBES, HF_IRON, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 1, "PE"},
    {"Pere Lachaise", nullptr, HT_BEAMS, HL_TUBES, HF_IRON, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 2, "rFx"},
    {"Gambetta", nullptr, HT_BEAMS, HL_TUBES, 0x62686c, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 3, "HNBx"},
    {"Saint-Fargeau", nullptr, HT_SMALL, HL_SHORT, 0xe9e4d8, TC_BROWN, TC_BROWN, HF_BLACK, 0xe6dcff, 1, "e"},
    {"Pelleport", nullptr, HT_SMALL, HL_SHORT, 0xe9e4d8, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 1, "e"},
    // lines 1 and 6
    {"Nation", "A", HT_GRID, HL_NONE, 0x4a4f55, TC_BLACK, 0x2f5c96, HF_STONE, 0xffffff, 4, "NCr"},
    {"Nation", nullptr, HT_LINES, HL_NONE, 0x30343a, TC_BLACK, 0x2f5c96, HF_BLACK, 0xffffff, 4, "ONBrP"},
    {"Reuilly - Diderot", nullptr, HT_FLAT, HL_TUBES, 0xe4dfd2, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 1, "pr"},
    {"Gare de Lyon", "14", HT_GRID, HL_NONE, 0x8a9296, 0x6d7174, 0x6d7174, HF_STONE, 0xffffff, 5, "NCrX"},
    {"Gare de Lyon", "A", HT_GRID, HL_NONE, 0x4a4f55, TC_BLACK, TC_OCHRE, HF_STONE, 0xffffff, 5, "NBC"},
    {"Gare de Lyon", nullptr, HT_RIBS, HL_TUBES, 0xefede6, TC_BLACK, TC_OCHRE, HF_BLACK, 0xffffff, 5, "XNCBkxTE"},
    {"Bastille", nullptr, HT_RIBS, HL_TUBES, 0xefede6, TC_BROWN, TC_BROWN, HF_BLACK, 0xffffff, 4, "aNkBrTE"},
    {"Saint-Paul", nullptr, HT_BEAMS, HL_TUBES, 0xd29c1c, TC_BLACK, TC_PALE, HF_BLACK, 0xffffff, 2, "MPT"},
    {"Hotel de Ville", nullptr, HT_FLAT, HL_LONG, 0xeeeae0, TC_DEEP, TC_DEEP, HF_BLACK, 0xffffff, 4, "NBrkfE"},
    {"Chatelet", "14", HT_GRID, HL_NONE, 0x8a9296, 0x6d7174, 0x6d7174, HF_STONE, 0xffffff, 5, "NCr"},
    {"Chatelet", "A", HT_GRID, HL_NONE, 0x4a4f55, TC_BLACK, TC_NIGHT, HF_STONE, 0xffffff, 5, "NBC"},
    {"Chatelet", "4", HT_FLAT, HL_TUBES, 0xe4dfd2, TC_YELLOW, TC_YELLOW, HF_BLACK, 0xffffff, 5, "INBPCE"},  // the halls under Les Halles
    {"Chatelet", nullptr, HT_BAYS, HL_NONE, 0xeeeae0, TC_NIGHT, TC_NIGHT, HF_BLACK, 0xfff6e8, 5, "OUNkBCfY"},
    {"Louvre - Rivoli", nullptr, HT_BEAMS, HL_BOXES, 0x1b1c1e, TC_BLACK, 0x8f887a, HF_STONE, 0xfff2dc, 2, "hhrT"},
    {"Palais Royal - Musee du Louvre", nullptr, HT_GRID, HL_NONE, 0x9aa0a4, TC_GREEN, TC_GREEN, HF_STONE, 0xffffff, 4, "XANFP"},
    {"Tuileries", nullptr, HT_BEAMS, HL_TUBES, 0x3f5a4c, TC_NIGHT, TC_GREEN, HF_BLACK, 0xffffff, 2, "bPsT"},
    {"Concorde", nullptr, HT_FLAT, HL_TUBES, 0xe4dfd2, TC_NIGHT, TC_NIGHT, HF_BLACK, 0xffffff, 4, "INrC"},
    {"Champs-Elysees - Clemenceau", nullptr, HT_LINES, HL_NONE, 0xe9e7e0, TC_GREY, TC_GREY, HF_CREAM, 0xffffff, 3, "SPN"},
    {"Franklin D. Roosevelt", nullptr, HT_LINES, HL_NONE, 0x1f2228, TC_BLACK, 0xa58338, HF_BLACK, 0xfff4e2, 4, "INCBx"},
    {"George V", nullptr, HT_GRID, HL_NONE, 0xc4c8ca, TC_BLACK, TC_BLACK, HF_BLACK, 0xffffff, 4, "NPBf"},
    {"Charles de Gaulle - Etoile", "A", HT_GRID, HL_NONE, 0x4a4f55, TC_BLACK, 0xa03028, HF_STONE, 0xffffff, 5, "NBC"},
    {"Charles de Gaulle - Etoile", nullptr, HT_FLAT, HL_PAIRS, 0xeeeae0, TC_BLACK, TC_GREY, HF_BLACK, 0xfff6e8, 5, "INFUkCf"},
    {"Argentine", nullptr, HT_SLATS, HL_NONE, 0xefeee9, TC_BROWN, TC_BROWN, HF_BLACK, 0xffffff, 1, "rP"},
    {"Porte Maillot", nullptr, HT_BARREL, HL_LONG, 0xe9e4d8, TC_OCHRE, TC_BROWN, HF_BLACK, 0xffffff, 3, "SNP"},
    {"Les Sablons", nullptr, HT_SMALL, HL_SHORT, 0xe9e4d8, TC_BROWN, TC_BROWN, HF_BLACK, 0xffffff, 2, "pB"},
    {"Montparnasse - Bienvenue", nullptr, HT_GRID, HL_NONE, 0x5a5f62, TC_DEEP, TC_DEEP, HF_BLACK, 0xffffff, 5, "INCXBkn"},
    {"Raspail", nullptr, HT_RIBS, HL_TUBES, 0xefede6, TC_GREY, TC_GREY, HF_BLACK, 0xffffff, 1, "pT"},
    {"Denfert-Rochereau", nullptr, HT_RIBS, HL_LONG, 0xefede6, TC_DUSK, TC_DUSK, HF_BLACK, 0xffffff, 3, "GNFr"},
    {"Place d'Italie", nullptr, HT_SLATS, HL_NONE, 0x8b9196, TC_RUST, TC_RUST, HF_BLACK, 0xffffff, 4, "NPFBkn"},
    {"Kleber", nullptr, HT_RIBS, HL_TUBES, 0xefede6, TC_BLACK, TC_BLACK, HF_BLACK, 0xffffff, 2, "KrT"},
    {"Boissiere", nullptr, HT_FLAT, HL_SAUCERS, 0xeeeae0, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 1, "r"},
    {"Trocadero", nullptr, HT_RIBS, HL_LONG, 0xefede6, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 4, "SNPrf"},
    {"La Motte-Picquet - Grenelle", nullptr, HT_VAULT, HL_SHORT, 0xeeeae0, TC_WINE, TC_WINE, HF_BLACK, 0xffffff, 4, "NBr"},
    {"Pasteur", nullptr, HT_BEAMS, HL_TUBES, 0x8d959a, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 2, "MrT"},
    {"Edgar Quinet", nullptr, HT_FLAT, HL_LONG, 0xeeeae0, TC_GREY, TC_GREY, HF_BLACK, 0xffffff, 1, "P"},
    {"Bercy", "14", HT_SLATS, HL_NONE, 0xa87a4c, 0x6d7174, 0x6d7174, HF_STONE, 0xfff0dc, 3, "eegr"},
    {"Bercy", nullptr, HT_FLAT, HL_TUBES, 0xc9ccca, TC_GREY, TC_GREY, HF_BLACK, 0xffffff, 3, "INP"},
    {"Dugommier", nullptr, HT_FLAT, HL_SAUCERS, 0xeeeae0, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 1, "ru"},
    {"Daumesnil", nullptr, HT_GRID, HL_NONE, 0xe4dfd2, TC_GREY, TC_GREY, HF_BLACK, 0xffffff, 2, "BP"},
    {"Picpus", nullptr, HT_FLAT, HL_SAUCERS, 0xeeeae0, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 1, "DIp"},
    // line 4
    {"Marcadet - Poissonniers", nullptr, HT_FLAT, HL_TUBES, 0xf0ede4, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 2, "XNP"},
    {"Chateau Rouge", nullptr, HT_FLAT, HL_DISCS, 0xeeeae0, TC_GREEN, TC_GREEN, HF_BLACK, 0xfff8ec, 3, "OpNB"},
    {"Barbes - Rochechouart", nullptr, HT_FLAT, HL_LONG, 0xe4dfd2, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 4, "KNPF"},
    {"Gare du Nord", nullptr, HT_FLAT, HL_BOXES, 0xe4dfd2, TC_GREY, TC_GREY, HF_CREAM, 0xffffff, 5, "OINBPUC"},
    {"Gare de l'Est", nullptr, HT_BARREL, HL_LONG, 0xe9e4d8, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 5, "KNBUI"},
    {"Chateau d'Eau", nullptr, HT_RIBS, HL_TUBES, 0xefede6, TC_PALE, TC_PALE, HF_BLACK, 0xffffff, 2, "XaP"},
    {"Strasbourg - Saint-Denis", nullptr, HT_FLAT, HL_FIELDS, 0xe4dfd2, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 4, "MNCF"},
    {"Etienne Marcel", nullptr, HT_FLAT, HL_SAUCERS, 0x5a7fae, TC_NIGHT, TC_NIGHT, HF_BLACK, 0xffffff, 1, "Pr"},
    {"Cite", nullptr, HT_BEAMS, HL_RAILS, HF_IRON, TC_GREY, TC_GREY, HF_STONE, 0xfff6e6, 3, "HbPNT"},
    {"Saint-Michel", nullptr, HT_BEAMS, HL_TUBES, HF_IRON, TC_BLACK, TC_GREY, HF_STONE, 0xffffff, 4, "HVNPT"},
    {"Odeon", nullptr, HT_FLAT, HL_TUBES, 0xe4dfd2, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 3, "INP"},
    {"Saint-Germain-des-Pres", nullptr, HT_FLAT, HL_SAUCERS, 0xd8d2c4, TC_GREY, TC_GREY, HF_BLACK, 0xfff6e8, 3, "UrNP"},
    {"Saint-Sulpice", nullptr, HT_BEAMS, HL_TUBES, 0x4a5054, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 2, "KIPT"},
    {"Saint-Placide", nullptr, HT_BARREL, HL_LONG, 0xe9e4d8, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 2, "XF"},
    {"Vavin", nullptr, HT_FLAT, HL_DISCS, 0xeeeae0, TC_GREEN, TC_GREEN, HF_BLACK, 0xfff6e8, 2, "CP"},
    {"Mouton-Duvernet", nullptr, HT_BARREL, HL_SHORT, 0xe9e4d8, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 1, "Mr"},
    {"Alesia", nullptr, HT_FLAT, HL_TUBES, 0xe4dfd2, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 3, "DgN"},
    {"Porte d'Orleans", nullptr, HT_VAULT, HL_SHORT, 0xeeeae0, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 4, "INPB"},
    {"Mairie de Montrouge", nullptr, HT_SLATS, HL_NONE, 0xefeee9, TC_RUST, TC_RUST, HF_STONE, 0xffffff, 3, "hNP"},
    // line 11
    {"Rambuteau", nullptr, HT_FLAT, HL_SAUCERS, 0xeeeae0, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 3, "pNP"},
    {"Goncourt", nullptr, HT_BARREL, HL_LONG, 0xe9e4d8, TC_BROWN, TC_BROWN, HF_BLACK, 0xffffff, 2, "hP"},
    {"Belleville", nullptr, HT_FLAT, HL_FIELDS, 0xe4dfd2, TC_BROWN, TC_BROWN, HF_BLACK, 0xffffff, 4, "MNBF"},
    {"Pyrenees", nullptr, HT_RIBS, HL_TUBES, 0xefede6, TC_GREEN, TC_GREEN, HF_BLACK, 0xffffff, 2, "KrBT"},
    {"Jourdain", nullptr, HT_BARREL, HL_LONG, 0xe9e4d8, TC_BROWN, TC_BROWN, HF_BLACK, 0xffffff, 2, "pUF"},
    {"Place des Fetes", nullptr, HT_RIBS, HL_LONG, 0xefede6, TC_PALE, TC_PALE, HF_BLACK, 0xffffff, 2, "uPNE"},
    {"Telegraphe", nullptr, HT_FLAT, HL_SAUCERS, 0xe4dfd2, TC_BROWN, TC_BROWN, HF_BLACK, 0xffffff, 1, "ar"},
    // line 14
    {"Madeleine", nullptr, HT_FLAT, HL_LONG, 0xeeeae0, TC_GREY, TC_GREY, HF_BLACK, 0xffffff, 4, "SNPE"},
    {"Pyramides", nullptr, HT_FLAT, HL_TUBES, 0xe4dfd2, TC_GREY, TC_GREY, HF_SALMON, 0xfff6e8, 3, "gINE"},
    {"Pont Cardinet", nullptr, HT_RINGS, HL_NONE, 0x3a3e43, TC_BLACK, TC_NIGHT, HF_CREAM, 0xffffff, 3, "wgINU"},
    {"Cour Saint-Emilion", nullptr, HT_LINES, HL_NONE, 0xd8d2c6, TC_BLACK, TC_GREY, HF_PINK, 0xffffff, 3, "wONB"},
    {"Bibliotheque Francois Mitterrand", nullptr, HT_CROSS, HL_NONE, 0xe6d9b8, TC_BLACK, TC_OCHRE, HF_PINK, 0xfff0d8, 5, "RWwgINCP"},
    {"Olympiades", nullptr, HT_SLATS, HL_NONE, 0xb5824f, TC_BLACK, TC_GREY, HF_STONE, 0xfff2dc, 3, "tgpNP"},
    {"Maison Blanche", nullptr, HT_SLATS, HL_NONE, 0x191a1c, TC_BLACK, TC_GREY, HF_CREAM, 0xffffff, 2, "wgPM"},
};
// What stands on the pavement round the stairs.
enum MouthStyle : uint8_t {
  MS_PLAIN,     // a stone parapet with an iron railing: whatever has no row
  MS_GUIMARD,   // cast iron of 1900 with shields; MF_ARCH: with the two lamps on stalks and the sign between them
  MS_DERVAUX,   // upright bars, between them shorter ones with the tip of a spear, two rails on top, ends that curl like a lyre; MF_MAST: with its post, globe and red sign
  MS_CAST,      // the older one of the 1920s with knobs and scrolls between the bars, two are left; MF_DARK: the nearly black fence beside the town hall
  MS_NORDSUD,   // iron lattice between posts of glazed tiles, a red sign with the whole word over the map: the entrances of the old north-south company
  MS_MODERN,    // thin bars on a pale kerb; MF_MAST: with the steel mast and its M in two rings; MF_GREY: in grey steel, MF_BAND: with braces from post to post
  MS_STEEL,     // a closed parapet of brushed sheets
  MS_STONE,     // a balustrade; MF_ROUND: round posts, MF_BAND: a white band over the stairs, MF_LAMP: a cast lamp post
  MS_SPEARS,    // the black fence of a palace; MF_ARCH: with a sign on scrolls and a globe, MF_GREY: a grey one on low walls of pale stone
  MS_FLANKS,    // an escalator between stone parapets with cut corners, a short grey railing behind it, no map; MF_GREY: boxes of steel instead of stone
  MS_SLOPES,    // broad walls of pale stone that fall towards the steps, a dark block at the foot of each; MF_ROUND: pale concrete in one curve, rails of steel over it
  MS_GATES,     // walls of grey punched sheet, a gate folded back on either side, no roof, a brown board with the name behind
  MS_CANOPY,    // the same walls under a flat roof of pale glass and steel
  MS_LENS,      // a low oval of glass: a thick silver edge, black ribs that cross
  MS_GLASS,     // frosted glass on steel posts, beside the newest lines; MF_DARK: with a wall of dark granite on the side of the road, MF_PALE: of light granite
  MS_BEADS,     // two crowns of coloured glass beads on silver posts, silver rings between them for a railing
  MS_SHELTER,   // the cast iron of 1900 under a glass roof that opens to the street like a fan
  MS_BOW,       // a wall of frosted glass as high as the chest, round at its back; MF_HOLES: white with round holes that glow, and slats of turquoise overhead
  MS_HOUSE,     // a small white house with a stepped gable
  MS_PORTAL,    // rich stone with an arch and carved heads
  MS_PILLARS,   // a flat roof on two round pillars of concrete
  MS_BAY,       // a tall opening in the front of a house, pale stone with glass above; MF_BAND: a dark blue band with the name and a turquoise pin, else spotlights; MF_DARK: lower, in dark brick, MF_SLAB: a black band with the name of the gate
  MS_BLOCKS     // walls of glass blocks with light behind them, folding shutters and a flat roof
};
enum : uint32_t {
  MF_ARCH = 1, MF_MAST = 2, MF_GREY = 4, MF_ROUND = 8, MF_BAND = 16, MF_LAMP = 32, MF_PALE = 64,
  MF_M = 128,      // the steel mast with its M although the railing is of another kind
  MF_RED = 256,    // the same with the post of the 1920s and its red sign
  MF_SLAB = 512,   // stone: closed slabs on a dark foot instead of turned balusters
  MF_LANTERN = 1024,  // stone: two lanterns behind the stairs, black rails that end in a loop, the word cut into its first posts
  MF_LINE = 2048,  // a line of light under the coping or the rail
  MF_GLOBE = 4096, // a white globe on a dark post
  MF_TOTEM = 8192,  // a tall marker that glows turquoise, where one changes to the fast trains
  MF_TWO = 16384,  // a second mast on the other side of the stairs
  MF_DARK = 32768,  // stone: its coping is dark metal
  MF_FLAG = 65536,  // a bent mast with a turquoise drop for a flag
  MF_HOLES = 131072,  // the bow: a white sheet with round holes in place of the glass, and a roof of slats
  MF_BARE = 1 << 18,  // no map on the railing: where one only comes out
  MF_TEAL = 1 << 19,  // a mast of two dark tubes, its M turquoise in a white ring
  MF_WAVE = 1 << 20,  // the railing of thin bars swings in and out on a broad white kerb
  MF_RUBBLE = 1 << 21,  // on the side of the houses a low wall of rough stones in place of the railing
  MF_SLIM = 1 << 22,  // the bay: walls no thicker than they must be, where the pavement is narrow
  MF_RIBS = 1 << 23,  // glass: greenish panes with upright ribs, as along line 14
  MF_CLEAR = 1 << 24  // glass: one sees through it, the number of the line sticks on its first panes
};
struct MouthLook {
  const char *name;
  short no, nth;  // the number on its sign and which of those with that number, in the order of ROOM_MOUTH; -1: all that are left
  MouthStyle style;
  uint32_t more;
};
static const MouthLook MOUTH_LOOK[] = {
    {"Louise Michel", 1, -1, MS_PILLARS, 0},
    {"Louise Michel", -1, -1, MS_MODERN, 0},
    {"Porte de Champerret", 3, -1, MS_DERVAUX, MF_MAST},
    {"Porte de Champerret", -1, -1, MS_DERVAUX, 0},
    {"Pereire", -1, -1, MS_DERVAUX, MF_MAST},
    {"Wagram", 2, -1, MS_FLANKS, MF_GREY},
    {"Wagram", -1, -1, MS_GUIMARD, MF_ARCH},
    {"Malesherbes", -1, -1, MS_DERVAUX, 0},
    {"Villiers", 2, -1, MS_MODERN, MF_GREY | MF_BARE},
    {"Villiers", 3, -1, MS_GUIMARD, 0},
    {"Villiers", -1, -1, MS_MODERN, MF_MAST},
    {"Europe", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Europe", -1, -1, MS_MODERN, 0},
    {"Saint-Lazare", 1, -1, MS_LENS, 0},
    {"Saint-Lazare", 3, -1, MS_CAST, 0},
    {"Saint-Lazare", 6, -1, MS_DERVAUX, 0},
    {"Saint-Lazare", 7, -1, MS_GUIMARD, 0},
    {"Saint-Lazare", 8, -1, MS_MODERN, 0},
    {"Saint-Lazare", 10, 0, MS_MODERN, MF_GREY},
    {"Saint-Lazare", 10, -1, MS_MODERN, MF_GREY | MF_MAST},
    {"Saint-Lazare", 11, -1, MS_MODERN, MF_GREY | MF_MAST},
    {"Saint-Lazare", -1, -1, MS_MODERN, MF_GREY},
    {"Havre - Caumartin", -1, -1, MS_MODERN, MF_MAST},
    {"Opera", 2, -1, MS_STONE, MF_BAND | MF_LAMP},
    {"Opera", 3, -1, MS_GUIMARD, 0},
    {"Opera", 4, -1, MS_DERVAUX, MF_BARE},
    {"Opera", -1, -1, MS_STONE, MF_BAND},
    {"Quatre Septembre", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Quatre Septembre", -1, -1, MS_MODERN, 0},
    {"Bourse", 1, -1, MS_SPEARS, MF_ARCH},
    {"Bourse", -1, -1, MS_SPEARS, 0},
    {"Sentier", 1, -1, MS_PORTAL, 0},
    {"Sentier", 2, -1, MS_GUIMARD, MF_ARCH},
    {"Reaumur - Sebastopol", 1, -1, MS_DERVAUX, MF_MAST},
    {"Reaumur - Sebastopol", 2, -1, MS_GUIMARD, MF_ARCH},
    {"Reaumur - Sebastopol", 3, -1, MS_GUIMARD, 0},
    {"Reaumur - Sebastopol", 4, -1, MS_STONE, 0},
    {"Arts et Metiers", 3, -1, MS_DERVAUX, 0},
    {"Arts et Metiers", -1, -1, MS_DERVAUX, MF_MAST},
    {"Temple", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Temple", -1, -1, MS_MODERN, 0},
    {"Republique", 1, -1, MS_STONE, MF_ROUND},
    {"Republique", 2, 0, MS_DERVAUX, MF_MAST},
    {"Republique", 2, -1, MS_DERVAUX, MF_BARE},
    {"Republique", 4, -1, MS_DERVAUX, 0},
    {"Republique", 8, -1, MS_DERVAUX, MF_BARE},
    {"Republique", 9, -1, MS_DERVAUX, MF_BARE},
    {"Republique", 10, -1, MS_GUIMARD, 0},
    {"Republique", -1, -1, MS_DERVAUX, MF_MAST},
    {"Parmentier", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Parmentier", -1, -1, MS_MODERN, 0},
    {"Rue Saint-Maur", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Rue Saint-Maur", 3, -1, MS_DERVAUX, MF_M},
    {"Rue Saint-Maur", -1, -1, MS_DERVAUX, 0},
    {"Pere Lachaise", 1, 0, MS_GUIMARD, MF_ARCH},
    {"Pere Lachaise", 1, -1, MS_MODERN, 0},
    {"Pere Lachaise", 2, -1, MS_GUIMARD, 0},
    {"Gambetta", 4, -1, MS_GUIMARD, MF_ARCH | MF_PALE},
    {"Gambetta", -1, -1, MS_MODERN, MF_MAST},
    {"Saint-Fargeau", 1, -1, MS_HOUSE, 0},
    {"Saint-Fargeau", -1, -1, MS_MODERN, 0},
    {"Pelleport", 1, -1, MS_HOUSE, 0},
    {"Pelleport", -1, -1, MS_MODERN, 0},
    // lines 1 and 6
    {"Nation", 1, -1, MS_DERVAUX, MF_M},
    {"Nation", 2, -1, MS_GUIMARD, MF_ARCH},
    {"Nation", 3, -1, MS_GUIMARD, MF_ARCH},
    {"Nation", -1, 0, MS_STONE, MF_SLAB},
    {"Nation", -1, -1, MS_STONE, MF_SLAB | MF_TOTEM},
    {"Reuilly - Diderot", 1, -1, MS_DERVAUX, MF_MAST},
    {"Reuilly - Diderot", -1, -1, MS_DERVAUX, 0},
    {"Gare de Lyon", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Gare de Lyon", 7, -1, MS_GLASS, MF_DARK | MF_RIBS},
    {"Gare de Lyon", 11, -1, MS_DERVAUX, MF_MAST},
    {"Gare de Lyon", 0, 0, MS_GLASS, MF_DARK | MF_RIBS},
    {"Gare de Lyon", 0, 1, MS_MODERN, MF_GREY},
    {"Gare de Lyon", 0, -1, MS_GLASS, 0},
    {"Gare de Lyon", -1, -1, MS_GLASS, MF_TOTEM},
    {"Bastille", 1, -1, MS_DERVAUX, MF_MAST},
    {"Bastille", 2, -1, MS_DERVAUX, 0},
    {"Bastille", 3, -1, MS_STONE, MF_SLAB},
    {"Bastille", 7, -1, MS_MODERN, MF_RED},
    {"Bastille", 8, -1, MS_MODERN, MF_RED},
    {"Bastille", 9, -1, MS_GUIMARD, MF_ARCH},
    {"Bastille", -1, -1, MS_MODERN, MF_MAST},
    {"Saint-Paul", 1, 0, MS_DERVAUX, MF_MAST},
    {"Saint-Paul", -1, -1, MS_DERVAUX, MF_BARE},
    {"Hotel de Ville", 3, -1, MS_MODERN, MF_MAST},
    {"Hotel de Ville", 5, -1, MS_DERVAUX, 0},
    {"Hotel de Ville", 6, -1, MS_CAST, MF_M | MF_DARK},
    {"Hotel de Ville", 7, -1, MS_MODERN, MF_RED},
    {"Hotel de Ville", -1, -1, MS_DERVAUX, MF_MAST},
    {"Chatelet", 1, -1, MS_GLASS, MF_TOTEM},
    {"Chatelet", 2, -1, MS_BAY, MF_SLAB},
    {"Chatelet", 3, -1, MS_GLASS, MF_TOTEM},
    {"Chatelet", 5, -1, MS_SLOPES, MF_ROUND},
    {"Chatelet", 6, -1, MS_GATES, 0},
    {"Chatelet", 7, -1, MS_CANOPY, 0},
    {"Chatelet", 8, -1, MS_SLOPES, 0},
    {"Chatelet", 9, -1, MS_BAY, MF_SLIM},
    {"Chatelet", 10, -1, MS_SHELTER, 0},
    {"Chatelet", 11, -1, MS_MODERN, MF_MAST},
    {"Chatelet", 12, -1, MS_DERVAUX, 0},
    {"Chatelet", 16, -1, MS_DERVAUX, MF_MAST | MF_TWO},
    {"Chatelet", 18, -1, MS_DERVAUX, 0},
    {"Chatelet", -1, -1, MS_DERVAUX, MF_MAST},
    {"Louvre - Rivoli", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Louvre - Rivoli", -1, -1, MS_GUIMARD, 0},
    {"Palais Royal - Musee du Louvre", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Palais Royal - Musee du Louvre", 3, -1, MS_DERVAUX, 0},
    {"Palais Royal - Musee du Louvre", 5, -1, MS_BEADS, 0},
    {"Palais Royal - Musee du Louvre", 6, -1, MS_STONE, MF_SLAB},
    {"Palais Royal - Musee du Louvre", 7, -1, MS_GUIMARD, 0},
    {"Palais Royal - Musee du Louvre", -1, -1, MS_DERVAUX, MF_MAST},
    {"Tuileries", 1, 0, MS_GUIMARD, MF_ARCH},
    {"Tuileries", -1, -1, MS_GUIMARD, 0},
    {"Concorde", 1, -1, MS_STONE, MF_SLAB | MF_LANTERN},
    {"Concorde", 4, -1, MS_STONE, MF_SLAB},
    {"Concorde", 7, -1, MS_STONE, MF_ROUND},
    {"Concorde", -1, -1, MS_STONE, MF_ROUND | MF_LANTERN},
    {"Champs-Elysees - Clemenceau", 1, -1, MS_STONE, MF_SLAB | MF_GLOBE},
    {"Champs-Elysees - Clemenceau", -1, -1, MS_STONE, MF_SLAB | MF_LINE},
    {"Franklin D. Roosevelt", 3, -1, MS_STONE, MF_SLAB},
    {"Franklin D. Roosevelt", 4, -1, MS_STONE, MF_ROUND | MF_RED},
    {"Franklin D. Roosevelt", 5, -1, MS_STONE, MF_ROUND | MF_RED},
    {"Franklin D. Roosevelt", 2, 0, MS_STONE, MF_ROUND},
    {"Franklin D. Roosevelt", -1, -1, MS_STONE, MF_ROUND | MF_LANTERN},
    {"George V", -1, -1, MS_STONE, MF_SLAB},
    {"Charles de Gaulle - Etoile", 1, -1, MS_STONE, MF_SLAB},
    {"Charles de Gaulle - Etoile", 4, -1, MS_STONE, MF_ROUND | MF_RED | MF_TWO},
    {"Charles de Gaulle - Etoile", 5, -1, MS_STONE, MF_SLAB | MF_TOTEM},
    {"Charles de Gaulle - Etoile", 9, -1, MS_DERVAUX, 0},
    {"Charles de Gaulle - Etoile", -1, -1, MS_STONE, MF_SLAB | MF_DARK},
    {"Argentine", 1, -1, MS_DERVAUX, MF_MAST},
    {"Argentine", -1, -1, MS_DERVAUX, 0},
    {"Porte Maillot", 4, -1, MS_MODERN, MF_GREY | MF_MAST | MF_LINE},
    {"Porte Maillot", -1, -1, MS_DERVAUX, MF_MAST},
    {"Les Sablons", 1, -1, MS_DERVAUX, MF_MAST},
    {"Les Sablons", -1, -1, MS_DERVAUX, 0},
    {"Kleber", -1, -1, MS_GUIMARD, MF_ARCH},
    {"Boissiere", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Boissiere", -1, -1, MS_MODERN, 0},
    {"Trocadero", 1, -1, MS_STONE, MF_RED | MF_SLAB},
    {"Trocadero", 6, -1, MS_STONE, MF_RED | MF_SLAB},
    {"Trocadero", -1, -1, MS_DERVAUX, MF_MAST},
    {"La Motte-Picquet - Grenelle", 1, -1, MS_MODERN, 0},
    {"La Motte-Picquet - Grenelle", 2, 0, MS_MODERN, MF_BARE},
    {"La Motte-Picquet - Grenelle", 2, -1, MS_MODERN, MF_MAST},
    {"La Motte-Picquet - Grenelle", 3, -1, MS_MODERN, 0},
    {"La Motte-Picquet - Grenelle", -1, -1, MS_DERVAUX, 0},
    {"Pasteur", 2, -1, MS_GUIMARD, MF_ARCH},
    {"Pasteur", -1, -1, MS_NORDSUD, 0},
    {"Montparnasse - Bienvenue", 2, -1, MS_MODERN, MF_MAST | MF_GREY},
    {"Montparnasse - Bienvenue", 6, -1, MS_MODERN, MF_MAST},
    {"Montparnasse - Bienvenue", 7, -1, MS_STEEL, 0},
    {"Montparnasse - Bienvenue", 0, -1, MS_GLASS, 0},
    {"Montparnasse - Bienvenue", -1, -1, MS_DERVAUX, MF_M},
    {"Edgar Quinet", 1, -1, MS_DERVAUX, MF_MAST},
    {"Edgar Quinet", -1, -1, MS_DERVAUX, 0},
    {"Raspail", 2, -1, MS_MODERN, MF_MAST},
    {"Raspail", -1, -1, MS_MODERN, MF_BARE},
    {"Denfert-Rochereau", 3, -1, MS_MODERN, MF_MAST},
    {"Denfert-Rochereau", 4, -1, MS_BAY, 0},
    {"Denfert-Rochereau", -1, -1, MS_DERVAUX, 0},
    {"Place d'Italie", 1, 0, MS_GUIMARD, MF_ARCH},
    {"Place d'Italie", 1, -1, MS_DERVAUX, MF_BARE},
    {"Place d'Italie", 2, -1, MS_GUIMARD, MF_ARCH},
    {"Place d'Italie", -1, -1, MS_DERVAUX, 0},
    {"Bercy", 1, -1, MS_GLASS, MF_TEAL | MF_RIBS},
    {"Bercy", 3, -1, MS_MODERN, MF_GREY | MF_TEAL},
    {"Bercy", 4, -1, MS_GLASS, MF_PALE | MF_TOTEM | MF_RIBS},
    {"Bercy", -1, -1, MS_GLASS, MF_RIBS},
    {"Dugommier", 1, -1, MS_MODERN, MF_MAST},
    {"Dugommier", -1, -1, MS_MODERN, 0},
    {"Daumesnil", 1, -1, MS_DERVAUX, MF_MAST},
    {"Daumesnil", 3, -1, MS_GUIMARD, MF_ARCH},
    {"Daumesnil", -1, -1, MS_DERVAUX, 0},
    {"Picpus", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Picpus", -1, -1, MS_DERVAUX, 0},
    // line 4
    {"Marcadet - Poissonniers", 1, -1, MS_MODERN, MF_MAST},
    {"Marcadet - Poissonniers", 3, -1, MS_FLANKS, 0},
    {"Marcadet - Poissonniers", -1, -1, MS_NORDSUD, 0},
    {"Chateau Rouge", 2, -1, MS_DERVAUX, MF_MAST},
    {"Chateau Rouge", 3, -1, MS_FLANKS, 0},
    {"Chateau Rouge", -1, -1, MS_DERVAUX, 0},
    {"Barbes - Rochechouart", 1, -1, MS_MODERN, MF_MAST},
    {"Barbes - Rochechouart", 2, -1, MS_MODERN, MF_MAST},
    {"Barbes - Rochechouart", -1, -1, MS_STEEL, 0},
    {"Gare du Nord", 0, 0, MS_DERVAUX, MF_MAST},
    {"Gare du Nord", 0, 2, MS_GLASS, 0},
    {"Gare du Nord", 0, 3, MS_GLASS, 0},
    {"Gare du Nord", 0, -1, MS_GUIMARD, MF_ARCH},
    {"Gare du Nord", -1, -1, MS_DERVAUX, MF_MAST},
    {"Gare de l'Est", 3, -1, MS_SPEARS, MF_GREY | MF_BARE},
    {"Gare de l'Est", 4, -1, MS_DERVAUX, 0},
    {"Gare de l'Est", 6, -1, MS_DERVAUX, MF_M},
    {"Gare de l'Est", 7, -1, MS_STONE, MF_ROUND},
    {"Gare de l'Est", -1, -1, MS_DERVAUX, MF_MAST},
    {"Chateau d'Eau", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Chateau d'Eau", -1, -1, MS_DERVAUX, 0},
    {"Strasbourg - Saint-Denis", 1, 0, MS_DERVAUX, MF_MAST},
    {"Strasbourg - Saint-Denis", 1, -1, MS_DERVAUX, 0},
    {"Strasbourg - Saint-Denis", 3, -1, MS_DERVAUX, 0},
    {"Strasbourg - Saint-Denis", 5, -1, MS_DERVAUX, 0},
    {"Strasbourg - Saint-Denis", 7, -1, MS_DERVAUX, MF_BARE},
    {"Strasbourg - Saint-Denis", -1, -1, MS_DERVAUX, MF_MAST},
    {"Etienne Marcel", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Etienne Marcel", -1, -1, MS_MODERN, 0},
    {"Cite", -1, -1, MS_GUIMARD, MF_ARCH},
    {"Saint-Michel", 3, -1, MS_DERVAUX, MF_MAST | MF_BARE},
    {"Saint-Michel", 4, -1, MS_GUIMARD, MF_RED},
    {"Saint-Michel", -1, -1, MS_GUIMARD, MF_ARCH},
    {"Odeon", 2, 0, MS_DERVAUX, MF_MAST},
    {"Odeon", 2, -1, MS_FLANKS, 0},
    {"Odeon", 4, -1, MS_DERVAUX, 0},
    {"Odeon", -1, -1, MS_DERVAUX, MF_MAST},
    {"Saint-Germain-des-Pres", 1, -1, MS_SPEARS, MF_GLOBE},
    {"Saint-Germain-des-Pres", -1, -1, MS_DERVAUX, MF_MAST},
    {"Saint-Sulpice", 2, -1, MS_DERVAUX, MF_MAST},
    {"Saint-Sulpice", -1, -1, MS_DERVAUX, MF_BARE},
    {"Saint-Placide", 2, -1, MS_DERVAUX, MF_MAST},
    {"Saint-Placide", -1, -1, MS_DERVAUX, 0},
    {"Vavin", 3, -1, MS_DERVAUX, MF_M},
    {"Vavin", -1, -1, MS_DERVAUX, 0},
    {"Mouton-Duvernet", 1, 0, MS_GUIMARD, 0},
    {"Mouton-Duvernet", -1, -1, MS_GUIMARD, MF_ARCH},
    {"Alesia", 2, -1, MS_MODERN, MF_BARE},
    {"Alesia", 4, -1, MS_MODERN, MF_MAST},
    {"Alesia", 5, -1, MS_FLANKS, MF_GREY},
    {"Alesia", 6, -1, MS_DERVAUX, MF_MAST},
    {"Alesia", -1, -1, MS_MODERN, 0},
    {"Porte d'Orleans", 5, -1, MS_MODERN, MF_BARE},
    {"Porte d'Orleans", 6, -1, MS_MODERN, MF_BARE},
    {"Porte d'Orleans", 7, -1, MS_GLASS, MF_CLEAR},
    {"Porte d'Orleans", 8, -1, MS_GLASS, MF_CLEAR},
    {"Porte d'Orleans", -1, -1, MS_MODERN, MF_MAST},
    {"Mairie de Montrouge", -1, -1, MS_GLASS, MF_CLEAR},
    // line 11
    {"Rambuteau", 1, -1, MS_DERVAUX, MF_GLOBE},
    {"Rambuteau", 4, -1, MS_DERVAUX, MF_MAST},
    {"Rambuteau", -1, -1, MS_DERVAUX, 0},
    {"Goncourt", 2, -1, MS_DERVAUX, MF_MAST},
    {"Goncourt", -1, -1, MS_DERVAUX, 0},
    {"Belleville", 3, -1, MS_FLANKS, MF_GREY},
    {"Belleville", -1, -1, MS_DERVAUX, 0},
    {"Pyrenees", 1, -1, MS_DERVAUX, MF_MAST},
    {"Pyrenees", -1, -1, MS_DERVAUX, 0},
    {"Jourdain", 3, -1, MS_DERVAUX, MF_GLOBE},
    {"Jourdain", -1, -1, MS_DERVAUX, 0},
    {"Place des Fetes", -1, -1, MS_BLOCKS, 0},
    {"Telegraphe", 4, -1, MS_BLOCKS, 0},
    {"Telegraphe", 1, -1, MS_DERVAUX, MF_MAST},
    {"Telegraphe", -1, -1, MS_DERVAUX, 0},
    // line 14
    {"Madeleine", 1, -1, MS_GLASS, 0},
    {"Madeleine", 2, -1, MS_DERVAUX, MF_MAST},
    {"Madeleine", 3, -1, MS_DERVAUX, MF_MAST},
    {"Madeleine", -1, -1, MS_MODERN, MF_TEAL},
    {"Pyramides", 0, -1, MS_GLASS, MF_DARK},
    {"Pyramides", -1, -1, MS_DERVAUX, 0},
    {"Cour Saint-Emilion", 1, -1, MS_GLASS, MF_LINE | MF_DARK | MF_RIBS},
    {"Cour Saint-Emilion", -1, -1, MS_GLASS, MF_LINE | MF_RIBS},
    {"Pont Cardinet", 1, -1, MS_BAY, MF_BAND},
    {"Pont Cardinet", -1, -1, MS_BAY, MF_BAND},
    {"Bibliotheque Francois Mitterrand", -1, -1, MS_BAY, 0},
    {"Olympiades", 1, -1, MS_BOW, MF_TEAL | MF_RIBS},
    {"Olympiades", -1, -1, MS_GLASS, MF_RIBS},
    {"Maison Blanche", 1, -1, MS_BOW, MF_HOLES | MF_FLAG},
    {"Maison Blanche", 2, -1, MS_DERVAUX, MF_MAST},
    {"Maison Blanche", 3, -1, MS_BOW, MF_HOLES},
    {"Maison Blanche", -1, -1, MS_DERVAUX, MF_BARE},
    // lines 8, 9 and 10, and what was left of the others
    {"Oberkampf", 1, -1, MS_DERVAUX, MF_MAST},
    {"Oberkampf", -1, -1, MS_DERVAUX, 0},
    {"Gare d'Austerlitz", 3, -1, MS_DERVAUX, 0},
    {"Gare d'Austerlitz", 4, -1, MS_BAY, 0},
    {"Gare d'Austerlitz", 5, -1, MS_BAY, 0},
    {"Gare d'Austerlitz", -1, -1, MS_DERVAUX, MF_MAST},
    {"Saint-Jacques", -1, -1, MS_BAY, MF_SLIM},
    {"Bel-Air", -1, -1, MS_BAY, MF_DARK | MF_SLIM},
    {"Chaussee d'Antin - La Fayette", 2, -1, MS_DERVAUX, 0},
    {"Chaussee d'Antin - La Fayette", 6, -1, MS_DERVAUX, 0},
    {"Chaussee d'Antin - La Fayette", -1, -1, MS_DERVAUX, MF_MAST},
    {"Jussieu", 1, -1, MS_DERVAUX, MF_MAST},
    {"Jussieu", -1, -1, MS_DERVAUX, 0},
    {"Porte de Charenton", 1, -1, MS_MODERN, MF_MAST | MF_RUBBLE},
    {"Porte de Charenton", 2, -1, MS_DERVAUX, MF_MAST},
    {"Porte de Charenton", 4, -1, MS_MODERN, 0},
    {"Porte de Charenton", -1, -1, MS_DERVAUX, 0},
    {"Porte Doree", 2, -1, MS_DERVAUX, MF_M},
    {"Porte Doree", 4, -1, MS_DERVAUX, MF_BARE},
    {"Porte Doree", 6, -1, MS_DERVAUX, 0},
    {"Porte Doree", -1, -1, MS_DERVAUX, MF_MAST},
    {"Michel Bizot", 4, -1, MS_MODERN, 0},
    {"Michel Bizot", -1, -1, MS_DERVAUX, 0},
    {"Montgallet", 0, 0, MS_DERVAUX, MF_MAST},
    {"Montgallet", -1, -1, MS_DERVAUX, 0},
    {"Faidherbe - Chaligny", -1, -1, MS_DERVAUX, MF_MAST},
    {"Ledru-Rollin", 1, -1, MS_DERVAUX, MF_M},
    {"Ledru-Rollin", 3, -1, MS_DERVAUX, MF_M},
    {"Ledru-Rollin", -1, -1, MS_DERVAUX, MF_MAST},
    {"Chemin Vert", -1, -1, MS_DERVAUX, MF_MAST},
    {"Saint-Sebastien - Froissart", -1, -1, MS_DERVAUX, MF_MAST},
    {"Filles du Calvaire", -1, -1, MS_DERVAUX, MF_MAST},
    {"Bonne Nouvelle", -1, -1, MS_DERVAUX, MF_MAST},
    {"Grands Boulevards", -1, -1, MS_DERVAUX, MF_MAST},
    {"Richelieu - Drouot", 1, -1, MS_STONE, MF_ROUND | MF_RED | MF_TWO},
    {"Richelieu - Drouot", 5, -1, MS_DERVAUX, 0},
    {"Richelieu - Drouot", 8, -1, MS_MODERN, MF_GREY | MF_BARE},
    {"Richelieu - Drouot", -1, -1, MS_DERVAUX, MF_MAST},
    {"Invalides", 0, 0, MS_STONE, MF_ROUND | MF_M},
    {"Invalides", -1, -1, MS_MODERN, 0},
    {"La Tour Maubourg", 1, -1, MS_DERVAUX, MF_MAST},
    {"La Tour Maubourg", -1, -1, MS_MODERN, 0},
    {"Ecole Militaire", 1, -1, MS_DERVAUX, MF_MAST},
    {"Ecole Militaire", 3, -1, MS_MODERN, MF_BARE},
    {"Ecole Militaire", -1, -1, MS_DERVAUX, 0},
    {"Commerce", -1, -1, MS_DERVAUX, MF_MAST},
    {"Felix Faure", -1, -1, MS_DERVAUX, MF_MAST},
    {"Boucicaut", 4, -1, MS_DERVAUX, 0},
    {"Boucicaut", 5, -1, MS_DERVAUX, MF_BARE},
    {"Boucicaut", -1, -1, MS_DERVAUX, MF_MAST},
    {"Lourmel", 1, -1, MS_DERVAUX, MF_MAST},
    {"Lourmel", -1, -1, MS_MODERN, MF_BARE},
    {"Balard", 5, -1, MS_DERVAUX, MF_BARE},
    {"Balard", 6, 0, MS_GLASS, MF_DARK | MF_TEAL},
    {"Balard", 6, -1, MS_GLASS, MF_BARE},
    {"Balard", -1, -1, MS_DERVAUX, MF_MAST},
    {"Jasmin", 1, -1, MS_DERVAUX, MF_MAST},
    {"Jasmin", -1, -1, MS_DERVAUX, MF_BARE},
    {"Ranelagh", 1, -1, MS_DERVAUX, MF_MAST},
    {"Ranelagh", -1, -1, MS_DERVAUX, 0},
    {"La Muette", 1, -1, MS_DERVAUX, MF_MAST},
    {"La Muette", -1, -1, MS_DERVAUX, MF_BARE},
    {"Rue de la Pompe", 0, 0, MS_DERVAUX, MF_MAST},
    {"Rue de la Pompe", 0, -1, MS_FLANKS, MF_GREY},
    {"Rue de la Pompe", -1, -1, MS_DERVAUX, 0},
    {"Iena", -1, -1, MS_DERVAUX, MF_MAST},
    {"Alma - Marceau", 0, -1, MS_DERVAUX, MF_MAST},
    {"Alma - Marceau", -1, -1, MS_DERVAUX, MF_MAST | MF_TWO},
    {"Saint-Philippe du Roule", 1, -1, MS_DERVAUX, MF_M},
    {"Saint-Philippe du Roule", -1, -1, MS_DERVAUX, 0},
    {"Miromesnil", 2, -1, MS_MODERN, MF_MAST | MF_GREY | MF_WAVE},
    {"Miromesnil", -1, -1, MS_MODERN, MF_GREY | MF_WAVE},
    {"Saint-Augustin", 0, -1, MS_FLANKS, 0},
    {"Saint-Augustin", -1, -1, MS_DERVAUX, MF_MAST},
    {"Saint-Ambroise", 1, -1, MS_DERVAUX, MF_MAST},
    {"Saint-Ambroise", 2, -1, MS_DERVAUX, MF_MAST},
    {"Saint-Ambroise", -1, -1, MS_DERVAUX, 0},
    {"Voltaire", 6, -1, MS_MODERN, MF_BARE},
    {"Voltaire", -1, -1, MS_DERVAUX, MF_MAST},
    {"Charonne", 4, -1, MS_DERVAUX, 0},
    {"Charonne", -1, -1, MS_DERVAUX, MF_MAST},
    {"Rue des Boulets", 3, -1, MS_DERVAUX, MF_BARE},
    {"Rue des Boulets", -1, -1, MS_DERVAUX, MF_MAST},
    {"Buzenval", 1, -1, MS_BAY, MF_SLIM},
    {"Buzenval", -1, -1, MS_DERVAUX, MF_BARE},
    {"Mirabeau", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Mirabeau", -1, -1, MS_DERVAUX, MF_MAST},
    {"Javel - Andre Citroen", 3, -1, MS_FLANKS, MF_GREY},
    {"Javel - Andre Citroen", -1, -1, MS_DERVAUX, 0},
    {"Charles Michels", -1, -1, MS_DERVAUX, MF_MAST},
    {"Avenue Emile Zola", 2, -1, MS_DERVAUX, MF_MAST},
    {"Avenue Emile Zola", -1, -1, MS_DERVAUX, 0},
    {"Segur", -1, -1, MS_DERVAUX, 0},
    {"Duroc", -1, -1, MS_DERVAUX, MF_MAST},
    {"Vaneau", 1, -1, MS_BAY, MF_SLIM},
    {"Vaneau", -1, -1, MS_MODERN, 0},
    {"Sevres - Babylone", 1, -1, MS_DERVAUX, MF_MAST},
    {"Sevres - Babylone", 2, -1, MS_DERVAUX, MF_MAST | MF_TWO},
    {"Sevres - Babylone", -1, -1, MS_DERVAUX, 0},
    {"Mabillon", 2, -1, MS_FLANKS, 0},
    {"Mabillon", -1, -1, MS_DERVAUX, MF_MAST},
    {"Cluny - La Sorbonne", 3, -1, MS_DERVAUX, MF_MAST},
    {"Cluny - La Sorbonne", -1, -1, MS_DERVAUX, 0},
    {"Maubert - Mutualite", -1, -1, MS_DERVAUX, MF_MAST},
    {"Cardinal Lemoine", 1, -1, MS_DERVAUX, MF_MAST},
    {"Cardinal Lemoine", -1, -1, MS_DERVAUX, 0},
    {"Eglise d'Auteuil", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Eglise d'Auteuil", -1, -1, MS_MODERN, 0},
    // lines that are not open yet
    {"Avron", 0, 0, MS_GUIMARD, MF_ARCH},
    {"Avron", -1, -1, MS_MODERN, 0},
    {"Alexandre Dumas", 0, 0, MS_GUIMARD, MF_ARCH},
    {"Alexandre Dumas", -1, -1, MS_MODERN, 0},
    {"Philippe Auguste", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Philippe Auguste", -1, -1, MS_DERVAUX, MF_MAST},
    {"Menilmontant", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Menilmontant", -1, -1, MS_MODERN, 0},
    {"Couronnes", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Couronnes", -1, -1, MS_MODERN, 0},
    {"Colonel Fabien", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Colonel Fabien", -1, -1, MS_MODERN, 0},
    {"Jaures", 1, -1, MS_PLAIN, 0},
    {"Jaures", 2, -1, MS_DERVAUX, MF_MAST},
    {"Jaures", 3, -1, MS_DERVAUX, MF_MAST},
    {"Jaures", 5, -1, MS_PLAIN, 0},
    {"Jaures", -1, -1, MS_DERVAUX, 0},
    {"Stalingrad", 3, -1, MS_PLAIN, 0},
    {"Stalingrad", 4, -1, MS_MODERN, MF_MAST},
    {"Stalingrad", 5, -1, MS_MODERN, MF_MAST},
    {"Stalingrad", 6, -1, MS_DERVAUX, 0},
    {"Stalingrad", -1, -1, MS_DERVAUX, MF_MAST},
    {"Anvers", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Anvers", -1, -1, MS_MODERN, 0},
    {"Pigalle", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Pigalle", -1, -1, MS_NORDSUD, 0},
    {"Blanche", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Blanche", -1, -1, MS_MODERN, 0},
    {"Place de Clichy", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Place de Clichy", 3, -1, MS_NORDSUD, 0},
    {"Place de Clichy", -1, -1, MS_GUIMARD, 0},
    {"Rome", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Rome", -1, -1, MS_MODERN, 0},
    {"Monceau", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Monceau", -1, -1, MS_MODERN, 0},
    {"Courcelles", -1, -1, MS_MODERN, MF_MAST},
    {"Ternes", 1, -1, MS_MODERN, MF_MAST},
    {"Ternes", 2, -1, MS_GUIMARD, MF_ARCH},
    {"Ternes", -1, -1, MS_MODERN, 0},
    {"Victor Hugo", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Victor Hugo", -1, -1, MS_STONE, MF_ROUND | MF_BARE},
    {"Porte Dauphine", 1, -1, MS_DERVAUX, MF_MAST | MF_TWO},
    {"Porte Dauphine", 3, -1, MS_SHELTER, 0},
    {"Porte Dauphine", 4, -1, MS_GUIMARD, MF_ARCH},
    {"Porte Dauphine", -1, -1, MS_DERVAUX, MF_MAST},
    {"Hoche", 3, -1, MS_DERVAUX, MF_BARE},
    {"Hoche", -1, -1, MS_DERVAUX, MF_MAST},
    {"Porte de Pantin", 1, 0, MS_DERVAUX, MF_MAST},
    {"Porte de Pantin", 1, -1, MS_DERVAUX, 0},
    {"Porte de Pantin", -1, -1, MS_DERVAUX, MF_MAST},
    {"Ourcq", -1, -1, MS_DERVAUX, MF_MAST},
    {"Laumiere", 3, -1, MS_DERVAUX, 0},
    {"Laumiere", -1, -1, MS_DERVAUX, MF_MAST},
    {"Jacques Bonsergent", 1, -1, MS_MODERN, MF_MAST},
    {"Jacques Bonsergent", -1, -1, MS_DERVAUX, MF_MAST},
    {"Richard Lenoir", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Richard Lenoir", -1, -1, MS_DERVAUX, 0},
    {"Breguet - Sabin", 2, -1, MS_GUIMARD, MF_ARCH},
    {"Breguet - Sabin", -1, -1, MS_MODERN, 0},
    {"Saint-Marcel", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Saint-Marcel", -1, -1, MS_DERVAUX, MF_M},
    {"Campo-Formio", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Campo-Formio", -1, -1, MS_MODERN, 0},
    {"Crimee", 3, -1, MS_GUIMARD, MF_ARCH},
    {"Crimee", -1, -1, MS_MODERN, 0},
    {"Riquet", 1, -1, MS_BAY, MF_SLIM},
    {"Riquet", -1, -1, MS_MODERN, 0},
    {"Louis Blanc", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Louis Blanc", -1, -1, MS_MODERN, 0},
    {"Chateau Landon", 0, 0, MS_BAY, 0},
    {"Chateau Landon", -1, -1, MS_MODERN, 0},
    {"Poissonniere", 3, -1, MS_MODERN, MF_MAST},
    {"Poissonniere", -1, -1, MS_MODERN, 0},
    {"Cadet", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Cadet", -1, -1, MS_MODERN, 0},
    {"Le Peletier", 1, -1, MS_DERVAUX, MF_MAST},
    {"Le Peletier", -1, -1, MS_DERVAUX, 0},
    {"Pont Neuf", 3, -1, MS_DERVAUX, MF_MAST},
    {"Pont Neuf", -1, -1, MS_DERVAUX, 0},
    {"Pont Marie", 1, -1, MS_DERVAUX, MF_MAST},
    {"Pont Marie", -1, -1, MS_DERVAUX, 0},
    {"Sully - Morland", 1, -1, MS_DERVAUX, MF_MAST},
    {"Sully - Morland", -1, -1, MS_DERVAUX, 0},
    {"Place Monge", 1, 0, MS_DERVAUX, MF_MAST},
    {"Place Monge", 1, -1, MS_STONE, MF_RED},
    {"Place Monge", 2, -1, MS_BAY, MF_SLIM},
    {"Place Monge", -1, -1, MS_DERVAUX, MF_MAST},
    {"Censier - Daubenton", -1, -1, MS_DERVAUX, MF_MAST},
    {"Les Gobelins", 1, -1, MS_DERVAUX, MF_MAST},
    {"Les Gobelins", 2, -1, MS_DERVAUX, MF_MAST},
    {"Les Gobelins", 5, -1, MS_DERVAUX, MF_BARE},
    {"Les Gobelins", -1, -1, MS_DERVAUX, 0},
    {"Tolbiac", 2, -1, MS_DERVAUX, MF_MAST | MF_BARE},
    {"Tolbiac", -1, -1, MS_DERVAUX, MF_MAST},
    {"Porte d'Italie", 4, -1, MS_DERVAUX, 0},
    {"Porte d'Italie", -1, -1, MS_DERVAUX, MF_MAST},
    {"Porte de Choisy", 2, -1, MS_MODERN, MF_BARE},
    {"Porte de Choisy", -1, -1, MS_DERVAUX, 0},
    {"Porte d'Ivry", 2, -1, MS_MODERN, MF_MAST},
    {"Porte d'Ivry", 3, 0, MS_MODERN, MF_BARE},
    {"Porte d'Ivry", -1, -1, MS_DERVAUX, MF_MAST},
    {"Pierre et Marie Curie", -1, -1, MS_DERVAUX, MF_MAST},
    {"Bolivar", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Bolivar", -1, -1, MS_MODERN, 0},
    {"Buttes Chaumont", 1, -1, MS_DERVAUX, MF_MAST},
    {"Buttes Chaumont", -1, -1, MS_DERVAUX, 0},
    {"Botzaris", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Botzaris", -1, -1, MS_MODERN, 0},
    {"Pre Saint-Gervais", 1, -1, MS_GUIMARD, MF_ARCH},
    {"Pre Saint-Gervais", -1, -1, MS_MODERN, 0},
    {"Danube", 1, -1, MS_DERVAUX, MF_MAST},
    {"Danube", -1, -1, MS_DERVAUX, 0},
    {"Mairie d'Issy", 0, 0, MS_DERVAUX, 0},
    {"Mairie d'Issy", 0, -1, MS_GLASS, MF_BARE},
    {"Mairie d'Issy", -1, -1, MS_DERVAUX, 0},
    {"Corentin Celton", 1, -1, MS_MODERN, MF_MAST},
    {"Corentin Celton", -1, -1, MS_MODERN, MF_BARE},
    {"Porte de Versailles", 5, -1, MS_DERVAUX, MF_MAST},
    {"Porte de Versailles", -1, -1, MS_NORDSUD, 0},
    {"Convention", -1, -1, MS_MODERN, MF_MAST},
    {"Vaugirard", 1, -1, MS_MODERN, MF_MAST},
    {"Vaugirard", 3, -1, MS_MODERN, MF_BARE},
    {"Vaugirard", -1, -1, MS_MODERN, 0},
    {"Volontaires", 0, 0, MS_BAY, MF_SLIM},
    {"Volontaires", -1, -1, MS_MODERN, 0},
    {"Falguiere", 1, -1, MS_NORDSUD, 0},
    {"Falguiere", -1, -1, MS_MODERN, 0},
    {"Notre-Dame des Champs", -1, -1, MS_NORDSUD, 0},
    {"Rennes", -1, -1, MS_NORDSUD, 0},
    {"Rue du Bac", 1, -1, MS_NORDSUD, 0},
    {"Rue du Bac", -1, -1, MS_STONE, MF_SLAB | MF_BARE},
    {"Solferino", 3, -1, MS_NORDSUD, 0},
    {"Solferino", -1, -1, MS_STONE, MF_SLAB | MF_BARE},
    {"Assemblee Nationale", -1, -1, MS_NORDSUD, 0},
    {"Trinite - d'Estienne d'Orves", 2, -1, MS_NORDSUD, 0},
    {"Trinite - d'Estienne d'Orves", -1, -1, MS_DERVAUX, MF_MAST},
    {"Notre-Dame de Lorette", 2, -1, MS_NORDSUD, 0},
    {"Notre-Dame de Lorette", -1, -1, MS_MODERN, 0},
    {"Saint-Georges", 1, -1, MS_SPEARS, MF_BARE},
    {"Saint-Georges", -1, -1, MS_NORDSUD, 0},
    {"Abbesses", 0, 0, MS_SHELTER, 0},
    {"Abbesses", -1, -1, MS_MODERN, 0},
    {"Lamarck - Caulaincourt", 1, -1, MS_NORDSUD, 0},
    {"Lamarck - Caulaincourt", -1, -1, MS_MODERN, 0},
    {"Marx Dormoy", -1, -1, MS_MODERN, MF_MAST},
    {"Porte de Vanves", -1, -1, MS_DERVAUX, MF_MAST},
    {"Plaisance", 5, -1, MS_MODERN, MF_BARE},
    {"Plaisance", -1, -1, MS_DERVAUX, MF_MAST},
    {"Pernety", 1, -1, MS_BAY, MF_SLIM},
    {"Pernety", -1, -1, MS_DERVAUX, MF_BARE},
    {"Gaite", 2, -1, MS_PLAIN, 0},
    {"Gaite", -1, -1, MS_MODERN, MF_MAST},
    {"Saint-Francois-Xavier", 1, -1, MS_STONE, MF_RED | MF_TWO},
    {"Saint-Francois-Xavier", -1, -1, MS_MODERN, 0},
    {"Varenne", 1, -1, MS_DERVAUX, MF_MAST},
    {"Varenne", -1, -1, MS_DERVAUX, 0},
    {"Liege", 1, -1, MS_MODERN, MF_MAST},
    {"Liege", -1, -1, MS_MODERN, 0},
    {"La Fourche", -1, -1, MS_NORDSUD, 0},
    {"Brochant", -1, -1, MS_NORDSUD, 0},
};
struct RoomLooks {  // the rows by number of group, hall and opening, looked up once
  std::vector<const RoomFace *> group, hall;
  std::vector<MouthLook> mouth;
  RoomLooks() : group(RoomGraph::NG), hall(RoomGraph::NH), mouth(RoomGraph::NM, MouthLook{"", -1, -1, MS_PLAIN, 0}) {
    for (int g = 0; g < RoomGraph::NG; g++) {
      const RoomGroupRow &q = ROOM_GROUP[g];
      for (auto &r : ROOM_FACE) {
        if (strcmp(r.name, q.name)) continue;
        if (!r.line) group[g] = &r;
        for (int h = q.hall0; h < q.hall1; h++)
          if (!hall[h] && (!r.line || !strcmp(r.line, RAIL_LINE[RAIL_STN[ROOM_HALL[h].stn].line].name))) hall[h] = &r;
      }
      for (int m = q.mouth0; m < q.mouth1; m++) {
        int nth = 0;
        for (int k = q.mouth0; k < m; k++) nth += ROOM_MOUTH[k].no == ROOM_MOUTH[m].no;
        for (auto &r : MOUTH_LOOK)
          if (!strcmp(r.name, q.name) && (r.no < 0 || r.no == ROOM_MOUTH[m].no) && (r.nth < 0 || r.nth == nth)) {
            mouth[m] = r;
            break;
          }
      }
    }
  }
};
static const RoomLooks &roomLooks() {
  static const RoomLooks r;
  return r;
}

struct RoomLook {  // the finishes of a station away from its platforms
  Finish tile, frieze, line, floor, step, skirt;
  const RoomFace *row = nullptr;  // null: plain, coloured by its lines
  vec3 light{1, 1, 1};
  static RoomLook of(int g, int hall = -1) {
    unsigned c[2] = {0x16357f, 0x16357f};
    int n = 0;
    for (int i = 0; i < RoomGraph::NS; i++)
      if (metroRooms().group[i] == g && RoomGraph::runs(i) && n < 2) c[n++] = RAIL_LINE[RAIL_STN[i].line].col;
    if (n == 1) c[1] = c[0];
    static const unsigned FLOOR[4] = {0xa9a59b, 0x9c9a94, 0xb0a896, 0x8f9296};
    if (const RoomFace *q = hall >= 0 ? roomLooks().hall[hall] : roomLooks().group[g]) {
      const bool silver = hall < 0 && strchr(q->has, 'A'), brown = hall < 0 && strchr(q->has, 'G');  // its passages only
      const bool smooth = strchr(q->has, 'w'), bare = strchr(q->has, 't');  // no tiles on the walls, and in the passages the floor of the hall
      RoomLook o{smooth ? S(0xd6cfc0, M_STONE, .6f, 0, .3f) : bare ? S(0xaba89f, M_STONE, .85f, 0, .1f) : silver ? tiles(TI_BEVEL, 0xa9b0b5, .06f) : brown ? tiles(TI_BEVEL, 0x8d5a34, .08f) : tiles(TI_BEVEL, 0xebe8e0, .10f), tiles(TI_FLAT, q->band, .12f), tiles(TI_FLAT, q->band, .12f), (hall < 0 && !smooth && !bare) || q->floor == HF_BLACK ? tiles(TI_BITUME, HF_BLACK, .22f) : tiles(TI_FLOOR, q->floor, .28f), HALL_STEP, tiles(TI_FLAT, q->skirt, .14f)};
      o.row = q, o.light = rgb(q->light);
      return o;
    }
    return {tiles(TI_BEVEL, 0xf3f1ea, .10f), tiles(TI_FLAT, c[0], .12f), tiles(TI_FLAT, c[1], .12f), tiles(TI_FLOOR, FLOOR[(g * 7) & 3], .30f), HALL_STEP, S(0x4a4742, M_PLAIN, .5f)};
  }
  bool has(char c) const { return row && strchr(row->has, c); }
  bool patterned() const { return has('a') || has('D'); }
  vec4 pattern() const;  // of its band, see RoomArt
};

// ---- what is printed or cast flat ----
// Ironwork is drawn, cut out and hung between posts that are really round: a whole panel for the price of two triangles.
static bool housesBy(vec2 p, float r);  // see Plants
struct RoomArt {
  inline static vec4 rivets, holes, splinters, tickets, services, dashes, sale[3], screen, menu, guimard, metropolitain, metroArch, cast, scrolls, frieze, diamonds, tileSign, northSouth, redSign, gardenBoard, bergerBand, flag, studs, reeds, lattice, grille, noway, blackSign, help, wet, rings, silverSign, carved, brownBand, diamondBand, cross_, go_, money, shut[2], soon, drop, punch;
  inline static std::vector<vec4> paper, magazine, quarter, yellow;  // papers and magazines of the stall; per group: the plan of its quarter, its name on a yellow plate
  static constexpr unsigned TURQUOISE = 0x35c5d2;
  // One bar of cast iron: dark below, light along its upper side.
  static void bar(Bill &p, unsigned c, const Bill::Line &l, float a, float b) {
    p.brush(Bill::mix(c, 0x000000, .45f), l, a, b);
    Bill::Line u = l;
    for (auto &q : u) q.x -= a * .08f, q.y += a * .12f;
    p.brush(c, u, a * .74f, b * .74f);
    for (auto &q : u) q.x -= a * .08f, q.y += a * .10f;
    p.brush(Bill::mix(c, 0xffffff, .30f), u, a * .22f, b * .22f);
  }
  static void mirrored(Bill &p, float mid, const std::function<void()> &f) {  // twice, the second time turned over at the line x = mid
    f();
    CGContextSaveGState(p.g);
    CGContextTranslateCTM(p.g, mid * 2, 0);
    CGContextScaleCTM(p.g, -1, 1);
    f();
    CGContextRestoreGState(p.g);
  }
  // Letters that lean on each other and swell towards their feet, for the signs of 1900.
  static void bent(Bill &p, const char *s, float x, float y, float h, float most, unsigned c) {
    struct G {
      char c;
      float w;
      std::vector<Bill::Line> l;
    };
    static const std::vector<G> A{
        {'M', 1.0f, {{{.02f, 0}, {.10f, .55f}, {.20f, 1, 1}}, {{.20f, 1, 1}, {.36f, .52f}, {.50f, .30f, 1}}, {{.50f, .30f, 1}, {.66f, .55f}, {.80f, 1, 1}}, {{.80f, 1, 1}, {.90f, .5f}, {.98f, 0}}}},
        {'E', .62f, {{{.56f, .97f}, {.16f, .92f}, {.08f, .5f}, {.16f, .06f}, {.60f, .04f}}, {{.10f, .56f}, {.46f, .60f}}}},
        {'T', .74f, {{{.0f, .90f}, {.36f, .98f}, {.74f, .92f}}, {{.38f, .96f}, {.34f, .5f}, {.36f, 0}}}},
        {'R', .74f, {{{.12f, 0}, {.10f, .5f}, {.12f, .96f}}, {{.12f, .96f}, {.56f, .92f}, {.60f, .66f}, {.16f, .48f}}, {{.30f, .50f}, {.50f, .22f}, {.72f, 0}}}},
        {'O', .82f, {{{.41f, .98f}, {.06f, .62f}, {.12f, .12f}, {.41f, .02f}, {.70f, .12f}, {.76f, .62f}, {.41f, .98f}}}},
        {'P', .66f, {{{.12f, 0}, {.10f, .5f}, {.12f, .96f}}, {{.12f, .96f}, {.56f, .92f}, {.60f, .60f}, {.14f, .42f}}}},
        {'L', .58f, {{{.14f, 1}, {.08f, .5f}, {.14f, .05f}, {.56f, .04f}}}},
        {'I', .24f, {{{.12f, 1}, {.10f, .5f}, {.12f, 0}}}},
        {'A', .82f, {{{.02f, 0}, {.22f, .5f}, {.40f, 1, 1}}, {{.40f, 1, 1}, {.60f, .5f}, {.80f, 0}}, {{.20f, .36f}, {.64f, .34f}}}},
        {'N', .82f, {{{.08f, 0}, {.08f, .5f}, {.12f, .98f, 1}}, {{.12f, .98f, 1}, {.40f, .5f}, {.70f, .04f, 1}}, {{.70f, .04f, 1}, {.74f, .5f}, {.72f, 1}}}}};
    auto of = [&](char k) -> const G & {
      for (auto &g : A)
        if (g.c == k) return g;
      return A[7];
    };
    float W = 0;
    for (const char *q = s; *q; q++) W += of(*q).w + .16f;
    W = (W - .16f) * h;
    const float k = std::min(1.f, most / W);
    x -= W * k * .5f;
    for (const char *q = s; *q; q++) {
      const G &g = of(*q);
      for (auto &l : g.l) {
        Bill::Line v = l;
        for (auto &e : v) e.x = x + e.x * h * k, e.y = y + e.y * h;
        p.brush(c, v, h * .13f, h * .19f);
      }
      x += (g.w + .16f) * h * k;
    }
  }
  // The streets round a station, out of the plan of the city itself, with its openings and their numbers.
  static void plan(Paint &p, int g) {
    const RoomGraph &G = roomGraph();
    const RoomGroupRow &q = ROOM_GROUP[g];
    vec2 c{0, 0};
    int n = 0;
    for (int m = q.mouth0; m < q.mouth1; m++)
      if (G.mouth[m]) c = c + vec2{ROOM_MOUTH[m].x, ROOM_MOUTH[m].z}, n++;
    if (n) c = c * (1.f / n);
    const float R = 290, k = p.w * .5f / R, y0 = (p.h - p.w * .06f) * .5f;
    auto at = [&](vec2 a) { return vec2{p.w * .5f + (a.x - c.x) * k, y0 - (a.y - c.y) * k}; };
    p.all(0xf0ebdd);
    const Paris &P = paris();
    auto area = [&](const Paris::Area &a, unsigned col) {
      if (a.hi.x < c.x - R || a.lo.x > c.x + R || a.hi.y < c.y - R || a.lo.y > c.y + R || a.p.size() < 3) return;
      std::vector<vec2> v;
      for (vec2 e : a.p) v.push_back(at(e));
      p.poly(col, v);
    };
    for (auto &a : P.cover)
      if (a.kind == Paris::PARK || a.kind == Paris::GRAVES || a.kind == Paris::LAWN || a.kind == Paris::WOOD) area(a, 0xbfd8a4);
    for (auto &a : P.river) area(a, 0x9cc9de);
    for (auto &a : P.lake) area(a, 0x9cc9de);
    for (int pass = 0; pass < 2; pass++)
      for (auto &s : P.street) {
        bool near_ = false;
        for (vec2 e : s.p) near_ |= fabsf(e.x - c.x) < R + 60 && fabsf(e.y - c.y) < R + 60;
        if (!near_) continue;
        const float w = std::max(2.4f, (s.hw * 2 + 2) * k);
        for (size_t i = 1; i < s.p.size(); i++) {
          const vec2 a = at(s.p[i - 1]), b = at(s.p[i]);
          p.line(pass ? s.cls < 4 ? 0xffe28a : 0xffffff : 0xc3b99f, a.x, a.y, b.x, b.y, pass ? w : w + 1.6f);
        }
      }
    std::vector<int> told;  // the names of the broader streets, along them
    for (int cls = 2; cls < 7 && told.size() < 16; cls++)
      for (auto &s : P.street) {
        if (s.cls != cls || s.name <= 0 || s.len() < 70 || told.size() >= 16 || std::find(told.begin(), told.end(), s.name) != told.end()) continue;
        vec2 u;
        const vec2 m = s.at(s.len() * .5f, &u), a = at(m);
        if (a.x < 24 || a.x > p.w - 24 || a.y < 14 || a.y > p.h - p.w * .06f - 14) continue;
        told.push_back(s.name);
        float t = atan2f(-u.y, u.x);
        if (cosf(t) < 0) t += PI;
        p.text(P.name[s.name].c_str(), F_HELV, 8.5f, a.x, a.y, 0x4a4438, s.len() * k * 1.7f, 0, 0, 0, t);
      }
    for (int m = q.mouth0; m < q.mouth1; m++) {
      if (!G.mouth[m]) continue;
      const vec2 a = at({ROOM_MOUTH[m].x, ROOM_MOUTH[m].z});
      p.disc(0xffffff, a.x, a.y, 6.6f), p.disc(0x16357f, a.x, a.y, 5.8f);
      if (ROOM_MOUTH[m].no) p.text(std::to_string(ROOM_MOUTH[m].no).c_str(), F_HELV, 8, a.x, a.y, 0xffffff, 10);
    }
    p.fill(0x16357f, 0, p.h - p.w * .07f, p.w, p.w * .07f);
    p.text("THE QUARTER", F_HELV, p.w * .046f, 6, p.h - p.w * .035f, 0xffffff, p.w * .5f, -1);
  }
  static void front(Paint &p, int i) {  // the first page of a paper; none of them was ever printed
    static const struct { const char *title, *line, *more; unsigned ink, pic; const char *font; } A[6] = {
        {"La Seine libre", "RIVER BACK IN ITS BED", "quays open again on Monday", 0x16202a, 0x5f8aa3, F_ROCK},
        {"Le Petit Pav\303\251", "WHO STOLE THE BENCHES?", "a square stands up", 0xb3202a, 0x8a7a5c, F_COPPER},
        {"L'\303\211cho des quais", "EURO, YEAR ONE", "nobody misses the cheese coin", 0x123a6b, 0xc9a24a, F_ROCK},
        {"Midi-R\303\251verb\303\250re", "NO TRAINS, SAY TRAINS", "drivers meet on Thursday", 0x101010, 0x6a6f74, F_HELV},
        {"La Gazette du Canal", "BARGE WEDS LOCK KEEPER", "a week of rain, then more", 0x1f5a3c, 0x7da58c, F_COPPER},
        {"But !", "2 - 2, AND IT RAINED", "eleven pages on one penalty", 0xffffff, 0x3f8a4a, F_HELV}};
    const auto &a = A[i];
    p.all(i == 5 ? 0xf3d21c : 0xf4f0e4);
    if (i == 5) p.fill(0xc4202a, 0, p.h - 26, p.w, 26);
    p.text(a.title, a.font, 21, p.w * .5f, p.h - 14, a.ink, p.w - 8);
    p.fill(0x202020, 4, p.h - 29, p.w - 8, 1);
    p.text(a.line, F_HELV, 14, p.w * .5f, p.h - 40, 0x141414, p.w - 8);
    p.text(a.more, F_HELV, 8, p.w * .5f, p.h - 52, 0x303030, p.w - 10);
    p.fill(a.pic, 5, p.h - 100, p.w * .58f, 42);
    p.disc(Bill::mix(a.pic, 0xffffff, .55f), 26 + i * 4.f, p.h - 74, 9);
    p.fill(Bill::mix(a.pic, 0x000000, .45f), 5, p.h - 100, p.w * .58f, 13);
    for (int c = 0; c < 3; c++)
      for (float y = 4; y < (c == 2 ? p.h - 58 : p.h - 105); y += 4) p.fill(0x7c7a74, 5 + c * (p.w - 8) / 3, y, (p.w - 14) / 3 - 2, 1.6f);
  }
  static void cover(Paint &p, int i) {  // and of a magazine
    static const struct { const char *t; unsigned bg, a, b, ink; } A[8] = {{"RAILS", 0x1d3a5f, 0xe8e2cf, 0xd8472c, 0xffffff}, {"Mansarde", 0xe9d7c4, 0x7a4a3a, 0xc9826a, 0x3a1a14}, {"ZINC", 0xf0b428, 0x2a2a2a, 0xffffff, 0x1a1a1a}, {"Potager", 0x5f8f3f, 0xe7502e, 0xf6e6a0, 0xffffff}, {"Vitesse", 0xb01c24, 0xd9dcdf, 0x1c1c1c, 0xffffff}, {"Le Chat", 0x9cc3cf, 0x3a3230, 0xf2a03c, 0x1c2a30}, {"PIXEL 02", 0x2b1a4a, 0x43d3a0, 0xf05ca8, 0xffffff}, {"Moules & Co", 0x10425a, 0xf4ead2, 0x24241f, 0xffe9a8}};
    const auto &q = A[i];
    p.all(q.bg);
    p.disc(q.a, p.w * (.5f + .08f * (i % 3 - 1)), p.h * .40f, p.w * .30f, p.h * .27f);
    p.disc(q.b, p.w * .5f, p.h * (.30f + .04f * (i % 4)), p.w * .16f, p.h * .11f);
    if (i & 1) p.fill(q.b, p.w * .2f, p.h * .1f, p.w * .6f, p.h * .1f);
    p.text(q.t, i % 3 ? F_ROCK : F_FUTURA, 21, p.w * .5f, p.h - 14, q.ink, p.w - 8);
    p.fill(q.ink, 6, 6, p.w * .5f, 2), p.fill(q.ink, 6, 11, p.w * .65f, 2);
  }
  static void scene(Paint &p, int i) {  // the big pictures in glazed tiles: 0 the river in the evening, else the roofs of the town in the morning
    Rng r(91 + i);
    auto house = [&](float x, float w, float foot, float h, unsigned wall, unsigned zinc, unsigned lit) {
      p.fill(wall, x, foot, w, h);
      p.poly(zinc, {{x - 2, foot + h}, {x + w + 2, foot + h}, {x + w - 7, foot + h + 22}, {x + 7, foot + h + 22}});  // a mansard roof with its windows and chimneys
      for (float u = x + 8; u < x + w - 10; u += 15) {
        p.fill(wall, u, foot + h + 2, 8, 12);
        for (float y = foot + 8; y < foot + h - 10; y += 17) p.fill(r.chance(.45f) ? lit : 0x2b3148, u, y, 6, 10);
      }
      for (int k = 0; k < 2; k++) {
        const float u = x + r.r(8, w - 18);
        p.fill(wall, u, foot + h + 20, 13, 11);
        for (int j = 0; j < 3; j++) p.fill(0xb5573a, u + 1 + j * 4, foot + h + 31, 3, 6);
      }
    };
    if (i == 0) {
      for (int k = 0; k < 17; k++) p.fill(Kit::hex(lerp(vec3{.98f, .70f, .42f}, vec3{.36f, .42f, .66f}, k / 16.f)), 0, 110 + k * 10.2f, 1000, 11);
      p.disc(0xfff0c0, 770, 170, 26);
      for (float x = -8; x < 1000;) {
        const float w = r.r(52, 86);
        house(x, w - 1, 108, r.r(46, 70), r.chance(.5f) ? 0x5c5a74 : 0x6d6478, 0x434a66, 0xffd98a), x += w;
      }
      for (float x : {356.f, 396.f}) p.fill(0x4e4c66, x, 108, 28, 122), p.fill(0x2b3148, x + 10, 182, 8, 34);  // two square towers and a spire behind them
      p.fill(0x4e4c66, 380, 108, 22, 92), p.poly(0x4e4c66, {{430, 170}, {440, 170}, {435, 262}}), p.fill(0x4e4c66, 420, 108, 60, 62);
      p.fill(0x35608a, 0, 0, 1000, 86);
      for (int k = 0; k < 90; k++) p.fill(k % 3 ? 0x4c83ad : 0xf2b56b, r.r(0, 970), r.r(3, 80), r.r(14, 52), 2.5f);
      p.fill(0xa8987a, 0, 84, 1000, 26), p.fill(0xc7b792, 0, 106, 1000, 5);  // the quay
      for (float x = 26; x < 1000; x += 74) p.disc(0x3f5a3e, x, 124, 19, 16);
      p.fill(0xd6c6a0, 560, 62, 330, 40), p.fill(0xe6d9b8, 556, 100, 338, 7);  // a bridge of stone on four arches
      for (int k = 0; k < 4; k++) p.disc(0x27496c, 601 + k * 82.f, 52, 33, 38), p.fill(0x35608a, 566 + k * 82.f, 8, 70, 44);
      p.fill(0x35608a, 556, 8, 338, 44);
      for (int k = 0; k < 30; k++) p.fill(k % 3 ? 0x4c83ad : 0xf2b56b, r.r(556, 860), r.r(10, 50), r.r(14, 40), 2.5f);
      p.poly(0x2a2f3c, {{120, 26}, {420, 26}, {440, 52}, {104, 52}}), p.fill(0xb8452f, 110, 48, 322, 6);  // a barge
      p.fill(0xf0ead8, 350, 54, 54, 24), p.fill(0x2a2f3c, 360, 60, 34, 10), p.fill(0x7a5a3a, 140, 54, 190, 9);
      for (int k = 0; k < 5; k++) p.disc(k & 1 ? 0xd8573c : 0x5a9a5e, 160 + k * 34.f, 66, 9, 7);
    } else {
      for (int k = 0; k < 14; k++) p.fill(Kit::hex(lerp(vec3{.99f, .88f, .70f}, vec3{.56f, .76f, .88f}, k / 13.f)), 0, 80 + k * 14.5f, 1000, 15);
      p.disc(0xfff6d8, 180, 214, 30);
      for (int k = 0; k < 5; k++) p.disc(0xffffff, 300 + k * 26.f, 232 + (k & 1) * 7.f, 30, 11);
      for (int layer = 0; layer < 3; layer++)
        for (float x = -20 - layer * 13.f; x < 1000;) {
          static const unsigned wall[] = {0xcdbd9c, 0xe3d5b2, 0xf1e5c6}, zinc[] = {0x93a5b4, 0x7a8ea0, 0x647a8e};
          const float w = r.r(70, 120);
          house(x, w - 1, 0, 150 - layer * 48 + r.r(-12, 14), wall[layer], zinc[layer], 0x9fc4d8), x += w;
        }
      p.fill(0x2a2426, 604, 66, 3, 40), p.line(0x2a2426, 590, 104, 622, 104, 2), p.line(0x2a2426, 594, 96, 618, 96, 2);  // an aerial, and somebody's cat
      p.disc(0x2a2426, 420, 92, 13, 8), p.disc(0x2a2426, 434, 101, 6), p.poly(0x2a2426, {{430, 105}, {433, 112}, {436, 106}}), p.poly(0x2a2426, {{434, 106}, {438, 112}, {440, 104}}), p.line(0x2a2426, 408, 92, 396, 106, 3);
    }
    for (float x = 20; x < 1000; x += 20) p.fill(0xffffff, x, 0, 1, 280, .28f);  // the joints
    for (float y = 20; y < 280; y += 20) p.fill(0xffffff, 0, y, 1000, 1, .28f);
  }
  static void paint() {
    auto &A = gAtlas;
    const RoomGraph &G = roomGraph();
    auto add = [&](int w, int h, const std::function<void(Bill &)> &f) { return A.add(w, h, [&](Paint &p) { Bill b(p); f(b); }); };
    quarter.assign(RoomGraph::NG, {}), yellow.assign(RoomGraph::NG, {}), paper.clear(), magazine.clear();
    for (int g = 0; g < RoomGraph::NG; g++)
      if (G.open[g] && roomLooks().group[g]) quarter[g] = A.add(270, 286, [&](Paint &p) { plan(p, g); });
    splinters = add(780, 286, [](Bill &p) {  // red splinters that fly apart over white tile
      p.all(0xf2efe7);
      Rng r(1982);
      static const unsigned C[] = {0xc8232a, 0xd8392c, 0xa3161e, 0xe65a34, 0xc8232a, 0x7a1016};
      for (int i = 0; i < 74; i++) {
        const float t = r.r(-.5f, .5f) + (i & 1 ? PI : 0.f), d = 20 + 330 * r.f() * r.f(), L = r.r(26, 120), w = r.r(4, 17);
        const vec2 u{cosf(t), sinf(t) * .8f}, v{-u.y, u.x}, c = vec2{390, 138} + u * d;
        p.poly(C[r.i(6)], {c - v * w, c + u * L + v * r.r(-9, 9), c + v * (w * r.r(.3f, 1.1f)), c - u * (L * .25f)});
      }
      for (int i = 0; i < 9; i++) p.poly(0x2a2426, {{390 + r.r(-90, 90), 138 + r.r(-50, 50)}, {390 + r.r(-120, 120), 138 + r.r(-60, 60)}, {390 + r.r(-60, 60), 138 + r.r(-70, 70)}}, .85f);
      for (float x = 15; x < 780; x += 15) p.fill(0x8f8a80, x, 0, 1, 286, .30f);
      for (float y = 15; y < 286; y += 15) p.fill(0x8f8a80, 0, y, 780, 1, .30f);
    });
    for (int k_ = 0; k_ < 3; k_++)
      sale[k_] = add(150, 272, [&](Bill &p) {  // the face of a ticket machine: 0 with a narrow desk, 1 with a broad one and a black oval below, 2 the same in purple
        const int i = k_ > 0;
        p.all(k_ > 1 ? 0x56307c : 0x3a3a3c);
        p.slab(0xe9dfc8, 10, i ? 112 : 70, 130, i ? 148 : 190, 14);
        p.slab(0x22262b, 18, 158, i ? 70 : 78, 92, 5);
        p.slab(0x2f7fc0, 22, 162, i ? 62 : 70, 84, 3);
        p.fill(0xf4f7fa, 26, 226, 40, 12), p.fill(0xf0c33a, 26, 206, 54, 12), p.fill(0x8fd0ee, 26, 188, 54, 12), p.fill(0x8fd0ee, 26, 170, 54, 12);
        p.text("TICKETS", F_HELV, 9, 46, 232, 0x16357f, 38);
        const float x = i ? 98 : 104;
        p.slab(0x55585c, x, 176, 32, 60, 4);
        for (int k = 0; k < 12; k++) p.fill(0xe4e6e8, x + 4 + k % 3 * 9, 184 + k / 3 * 12, 6, 8);
        p.fill(0x111214, x + 3, 160, 26, 5), p.fill(0x3ad07a, x + 3, 167, 10, 3);
        p.fill(0x111214, 26, 134, 56, 8);
        if (i) p.disc(0x101113, 75, 72, 46, 26), p.disc(0x26282b, 75, 76, 38, 18), p.slab(0xd8d4c8, 46, 34, 58, 12, 5);
        else p.slab(0x101113, 26, 84, 60, 34, 12), p.slab(0xb9bdc0, 20, 76, 72, 8, 4);
        p.disc(RoomSigns::BLUE, 123, 24, 9), p.disc(RoomSigns::BLUE, 105, 24, 9);
      });
    screen = add(250, 148, [](Bill &p) {
      p.slab(0x101113, 0, 0, 250, 148, 10);
      p.fill(0x1a55b8, 7, 7, 236, 134);
      p.fill(0x0e2f74, 7, 116, 236, 25);
      p.text("TRAFFIC", F_HELV, 16, 14, 128, 0xffffff, 120, -1);
      p.text("14:02", F_HELV, 16, 236, 128, 0xffd64a, 60, 1);
      static const unsigned c[] = {0x9f9825, 0x98d4e2, 0xc04191, 0x83c491};
      static const char *n[] = {"3", "3b", "4", "7b"};
      for (int i = 0; i < 4; i++) {
        p.disc(c[i], 24, 98 - i * 24, 10), p.text(n[i], F_HELV, 12, 24, 98 - i * 24, i == 1 || i == 3 ? 0x101010 : 0xffffff, 16);
        p.text(i == 2 ? "slower than usual" : "normal service", F_HELV, 13, 42, 98 - i * 24, i == 2 ? 0xffd64a : 0xffffff, 180, -1);
      }
    });
    help = add(60, 148, [](Bill &p) {
      p.all(0x1d3f8c);
      p.slab(0xf2f3f0, 8, 40, 44, 96, 20);
      p.disc(0x141618, 30, 104, 15);
      for (int k = 0; k < 9; k++) p.disc(0x5a5d60, 24 + k % 3 * 6, 98 + k / 3 * 6, 1.6f);
      p.disc(0x2f9a4c, 30, 66, 8), p.text("HELP", F_HELV, 15, 30, 20, 0xffffff, 50);
    });
    wet = add(64, 112, [](Bill &p) {
      p.all(0xf5c518);
      p.brush(0x1a1a1a, {{12, 48}, {32, 92}, {52, 48}, {12, 48}}, 4);
      p.brush(0x1a1a1a, {{26, 56}, {33, 66}, {30, 74}}, 5), p.brush(0x1a1a1a, {{33, 66}, {41, 58}}, 4), p.disc(0x1a1a1a, 28, 80, 3.4f);
      p.text("WET", F_HELV, 15, 32, 26, 0x1a1a1a, 54), p.text("FLOOR", F_HELV, 15, 32, 9, 0x1a1a1a, 54);
    });
    // Pictures that stand edge to edge lose their outermost dots: there the filter mixes in the empty sheet, and one would see a slit.
    auto tight = [](vec4 &q, float dots) { const float e = (q.z - q.x) * dots; q.x += e, q.z -= e; };
    dashes = add(120, 120, [](Bill &p) {
      p.all(0xf1f1ee);
      Rng r(5);
      for (int y = 0; y < 8; y++)
        for (int x = 0; x < 4; x++)
          if (r.f() < .62f) p.fill(r.f() < .5f ? 0x3a6fc4 : 0x8a5ab4, x * 30 + r.r(3, 12), y * 15 + 6, r.r(6, 14), 2.4f);
    });
    menu = add(200, 130, [](Bill &p) {
      p.all(0x20242a);
      static const char *row[] = {"ESPRESSO   1.10", "MILK COFFEE   1.80", "HOT CHOCOLATE   2.20", "CROISSANT   0.95"};
      for (int i = 0; i < 4; i++) p.text(row[i], F_HELV, 19, 100, 108 - i * 29, i ? 0xf3ead2 : 0xffd257, 186);
    });
    for (int i = 0; i < 6; i++) paper.push_back(A.add(112, 148, [&](Paint &p) { front(p, i); }));
    for (int i = 0; i < 8; i++) magazine.push_back(A.add(84, 108, [&](Paint &p) { cover(p, i); }));
    // The railing of 1900, one panel of 1.16 by .88 m: stalks grow out of the feet of the posts, cross and hold up a shield.
    const unsigned green = 0x40705a;
    guimard = add(256, 194, [&](Bill &p) {
      bar(p, green, {{0, 10}, {60, 13}, {128, 9}, {196, 13}, {256, 10}}, 12, 12);
      bar(p, green, {{0, 184}, {70, 180}, {128, 186}, {186, 180}, {256, 184}}, 15, 15);
      mirrored(p, 128, [&] {
        bar(p, green, {{8, 14}, {14, 70}, {34, 120}, {62, 150}, {84, 180}}, 14, 9);
        bar(p, green, {{10, 178}, {22, 120}, {52, 74}, {78, 40}, {82, 12}}, 11, 8);
        bar(p, green, {{36, 14}, {58, 34}, {64, 66}, {50, 98}, {28, 104}, {20, 84}, {32, 72}}, 9, 6);
        bar(p, green, {{84, 170}, {94, 130}, {92, 90}, {100, 50}, {118, 24}}, 13, 10);
      });
      // the shield: a mask with two eyes and an open mouth
      const unsigned d = Bill::mix(green, 0x000000, .35f), l = Bill::mix(green, 0xffffff, .16f);
      auto ring = [&](const Bill::Line &q, float w) {
        Bill::Line z = q;
        z.push_back(q[0]);
        p.brush(d, z, w + 4), p.brush(green, z, w), p.brush(l, z, w * .35f);
      };
      p.blob(d, {{128, 172}, {104, 168}, {98, 146}, {110, 136}, {128, 142}, {146, 136}, {158, 146}, {152, 168}});
      p.blob(green, {{128, 169}, {107, 165}, {102, 148}, {112, 140}, {128, 146}, {144, 140}, {154, 148}, {149, 165}});
      ring({{128, 140}, {104, 126}, {98, 96}, {106, 62}, {128, 40}, {150, 62}, {158, 96}, {152, 126}}, 12);
      p.brush(d, {{128, 142}, {126, 118}, {128, 92}}, 15, 9), p.brush(green, {{128, 142}, {126, 118}, {128, 92}}, 11, 6);
      p.brush(d, {{104, 92}, {128, 82}, {152, 92}}, 13), p.brush(green, {{104, 93}, {128, 83}, {152, 93}}, 9);
    });
    auto arch = [&](const char *s, int w) {
      return add(w, 112, [&](Bill &p) {
        const float W = (float)w;
        const Bill::Line o{{10, 66}, {16, 98}, {W * .25f, 104}, {W * .5f, 108}, {W * .75f, 104}, {W - 16, 98}, {W - 10, 66}, {W - 16, 26}, {W - 60, 14, 1}, {W * .5f, 20}, {60, 14, 1}, {16, 26}};
        p.blob(0x2f6a4c, o);
        Bill::Line i = o;
        for (auto &q : i) q.x = W * .5f + (q.x - W * .5f) * (1 - 16 / W), q.y = 61 + (q.y - 61) * .84f;
        p.blob(0xf0d778, i);
        bent(p, s, W * .5f, 36, 50, W - 80, 0x2a6246);
      });
    };
    metropolitain = arch("METROPOLITAIN", 600), metroArch = arch("METRO", 330);
    // The railing of the 1920s, one panel of .96 by .80 m: bars with a knob, scrolls between their feet.
    cast = add(216, 180, [&](Bill &p) {
      const unsigned c = 0x4d7f63;
      for (int y : {8, 40, 140, 172}) bar(p, c, {{0, (float)y}, {216, (float)y}}, 8, 8);
      for (int i = 0; i < 9; i++) {
        const float x = 12 + i * 24.f;
        bar(p, c, {{x, 8}, {x, 172}}, 7, 7);
        p.disc(Bill::mix(c, 0x000000, .4f), x, 92, 7.5f), p.disc(c, x - .6f, 93, 6), p.disc(Bill::mix(c, 0xffffff, .3f), x - 2, 95, 2);
        p.ring(c, x + 12, 24, 6.5f, 3), p.ring(c, x + 12, 156, 6.5f, 3);
      }
    });
    // Between the silver posts: hammered rings of all sizes, soldered to each other where they touch. One panel of .98 by .86 m.
    rings = add(228, 200, [&](Bill &p) {
      static const float R[][3] = {{40, 44, 38}, {122, 34, 28}, {190, 46, 36}, {30, 116, 26}, {92, 104, 34}, {156, 110, 30}, {206, 112, 18}, {38, 172, 26}, {100, 168, 28}, {158, 166, 24}, {204, 164, 24}, {80, 70, 9}, {150, 72, 9}, {64, 142, 10}, {130, 138, 9}, {184, 138, 9}, {8, 82, 9}, {220, 84, 8}, {70, 14, 11}, {154, 12, 10}, {72, 190, 9}, {130, 190, 9}, {184, 190, 8}, {8, 148, 8}, {8, 8, 9}, {220, 10, 9}};
      for (auto &q : R) {
        const float w = std::max(5.f, q[2] * .26f), m = q[2] - w * .5f;
        p.ring(0x5d6266, q[0], q[1], m + .6f, w + 1.6f), p.ring(0xb9bec2, q[0] - .5f, q[1] + .7f, m, w), p.ring(0xf2f4f5, q[0] - 1.1f, q[1] + 1.5f, m, w * .30f);
        for (int k = 0; k < 9; k++) p.disc(k & 1 ? 0x8d9397 : 0xe2e6e8, q[0] + cosf(k * .7f + q[2]) * m, q[1] + sinf(k * .7f + q[2]) * m, w * .16f);  // the marks of the hammer
      }
    });
    silverSign = add(520, 92, [&](Bill &p) {
      const Bill::Line o{{8, 20, 1}, {130, 52}, {260, 62}, {390, 52}, {512, 20, 1}, {512, 48, 1}, {390, 80}, {260, 90}, {130, 80}, {8, 48, 1}};
      p.blob(0x74797d, o);
      Bill::Line i = o;
      for (auto &q : i) q.x = 260 + (q.x - 260) * .985f, q.y = q.y * .94f + 3;
      p.blob(0xe4e7e9, i);
      static const char *const w = "METROPOLITAIN";
      for (int j = 0; w[j]; j++) {
        const float x = 46 + j * 35.7f, t = (x - 260) / 252;
        p.text(std::string(1, w[j]).c_str(), F_FUTURA, 25, x, 34 + 41 * (1 - t * t) + (t * t > .8f ? 2 : 0), 0x23272b, 30);
      }
    });
    carved = add(180, 56, [](Bill &p) {  // cut into stone: the shade above, the light below
      for (int k = 0; k < 3; k++) p.text("METRO", F_ROCK, 40, 90 + (k == 1 ? 1.2f : 0), 28 + (k == 0 ? 1.4f : k == 1 ? -1.4f : 0), k == 0 ? 0x5f5644 : k == 1 ? 0xf6efde : 0x8f846c, 170);
    });
    scrolls = add(290, 146, [&](Bill &p) {  // round the red sign of a mast of the 1920s
      const unsigned c = 0x3f6b52;
      mirrored(p, 145, [&] {
        bar(p, c, {{145, 132}, {90, 128}, {52, 118}, {30, 134}, {14, 122}, {26, 108}}, 9, 6);
        bar(p, c, {{145, 14}, {90, 18}, {52, 28}, {30, 12}, {14, 24}, {26, 38}}, 9, 6);
        bar(p, c, {{10, 30}, {6, 73}, {10, 116}}, 8, 8);
        bar(p, c, {{145, 142}, {120, 136}, {108, 122}}, 8, 5);
      });
      p.fill(Bill::mix(c, 0x000000, .4f), 16, 34, 258, 78);
      p.fill(0xb01c22, 20, 38, 250, 70);
      p.text("METRO", F_ROCK, 56, 145, 73, 0xfff4e4, 236);
    });
    blackSign = add(620, 150, [&](Bill &p) {
      const unsigned c = 0x24262a;
      mirrored(p, 310, [&] {
        bar(p, c, {{310, 132}, {220, 128}, {120, 118}, {60, 136}, {26, 122}, {44, 104}}, 10, 7);
        bar(p, c, {{200, 40}, {130, 22}, {70, 30}, {40, 10}, {16, 20}, {30, 40}}, 9, 6);
      });
      p.fill(0x101113, 20, 42, 580, 66), p.fill(0x17191c, 25, 47, 570, 56);
      p.text("METROPOLITAIN", F_ROCK, 46, 310, 75, 0xf3f1ea, 540);
    });
    tileSign = add(640, 86, [](Bill &p) {
      p.all(0x1c3f8c);
      p.frame(0xf2efe4, 5, 9);
      p.text("METROPOLITAIN", F_HELV, 52, 320, 43, 0xf6f4ea, 560);
      for (float x = 11; x < 640; x += 11) p.fill(0x0c1c44, x, 0, 1, 86, .4f);
      for (float y = 11; y < 86; y += 11) p.fill(0x0c1c44, 0, y, 640, 1, .4f);
    });
    flag = add(120, 120, [](Bill &p) {
      p.disc(0xf6f6f2, 60, 60, 58), p.ring(0x1d3f8c, 60, 60, 52, 9);
      p.text("M", F_HELV, 62, 60, 60, 0xc8232a);
    });
    tickets = add(420, 52, [](Bill &p) { p.all(TURQUOISE), p.disc(0xffffff, 30, 26, 15), p.text("T", F_HELV, 22, 30, 26, TURQUOISE), p.text("Tickets", F_HELV, 34, 60, 26, 0xffffff, 330, -1); });
    services = add(420, 52, [](Bill &p) { p.all(TURQUOISE), p.disc(0xffffff, 30, 26, 15), p.text("i", F_HELV, 24, 30, 26, TURQUOISE), p.text("Services", F_HELV, 34, 60, 26, 0xffffff, 330, -1); });
    rivets = add(256, 24, [](Bill &p) {  // to be tinted
      p.all(0xb9b9b9);
      p.fill(0xe6e6e6, 0, 20, 256, 4), p.fill(0x8c8c8c, 0, 0, 256, 3);
      for (float x = 8; x < 256; x += 16)
        for (float y : {7.f, 17.f}) p.disc(0x707070, x + .8f, y - .8f, 3), p.disc(0xf4f4f4, x, y, 2.4f);
    });
    holes = add(256, 32, [](Bill &p) {
      p.all(0xc4c4c4);
      p.fill(0xf0f0f0, 0, 28, 256, 4);
      for (float x = 16; x < 256; x += 32) p.disc(0xf0f0f0, x, 15, 10.5f), p.disc(0x0a0a0a, x, 15.5f, 9.6f);
    });
    frieze = add(240, 30, [](Bill &p) {  // dark green, with a row of leaves
      p.all(0x274a36);
      p.fill(0x8fa67c, 0, 26, 240, 2), p.fill(0x8fa67c, 0, 2, 240, 2);
      for (float x = 15; x < 240; x += 30) {
        p.poly(0x9fb58a, {{x - 11, 15}, {x, 23}, {x + 11, 15}, {x, 7}}), p.poly(0x274a36, {{x - 6, 15}, {x, 19}, {x + 6, 15}, {x, 11}});
        p.disc(0xd9cfa4, x + 15, 15, 2.6f);
      }
    });
    brownBand = add(240, 30, [](Bill &p) {  // brown, with steps and dots
      p.all(0x6f3f28);
      p.fill(0xc79a6c, 0, 26, 240, 2), p.fill(0xc79a6c, 0, 2, 240, 2);
      for (float x = 15; x < 240; x += 30) {
        for (int k = 0; k < 3; k++) p.fill(0xd3ab7c, x - 9 + k * 3, 7 + k * 5, 18 - k * 6, 4);
        p.fill(0xe6cfa6, x + 13, 13, 4, 4);
      }
    });
    diamondBand = add(240, 30, [](Bill &p) {  // green diamonds edge to edge on cream
      p.all(0xe6dcc4);
      for (float x = 12; x < 240; x += 24) {
        p.poly(0x3f6b4f, {{x - 12, 15}, {x, 28}, {x + 12, 15}, {x, 2}}), p.poly(0xe6dcc4, {{x - 7, 15}, {x, 22.5f}, {x + 7, 15}, {x, 7.5f}}), p.poly(0x3f6b4f, {{x - 3, 15}, {x, 18}, {x + 3, 15}, {x, 12}});
      }
      p.fill(0x2f4f3a, 0, 28.4f, 240, 1.6f), p.fill(0x2f4f3a, 0, 0, 240, 1.6f);
    });
    tight(brownBand, 2.f / 240), tight(diamondBand, 2.f / 240);
    cross_ = add(44, 44, [](Bill &p) { p.all(0x101214), p.brush(0xff3a2a, {{11, 11}, {33, 33}}, 7), p.brush(0xff3a2a, {{33, 11}, {11, 33}}, 7); });
    go_ = add(44, 44, [](Bill &p) { p.all(0x101214), p.brush(0x3cf07a, {{22, 36}, {22, 12}}, 7), p.brush(0x3cf07a, {{11, 20}, {22, 9, 1}, {33, 20}}, 7); });
    money = add(110, 220, [](Bill &p) {  // a machine that gives bank notes, in the year of the first ones
      p.all(0x5b2c78);
      p.slab(0x7c49a0, 8, 150, 94, 62, 8), p.text("CASH", F_HELV, 24, 55, 190, 0xffffff, 84), p.text("EUROS", F_HELV, 15, 55, 166, 0xf3d8ff, 84);
      p.slab(0x17191c, 14, 92, 56, 48, 4), p.slab(0x2f7fc0, 17, 95, 50, 42, 2), p.fill(0xffffff, 21, 124, 34, 5), p.fill(0xbfe0f4, 21, 112, 40, 5), p.fill(0xbfe0f4, 21, 102, 28, 5);
      p.slab(0xb9bdc0, 76, 92, 26, 48, 3);
      for (int k = 0; k < 12; k++) p.fill(0x3a3d41, 79 + k % 3 * 7.6f, 98 + k / 3 * 10, 5, 7);
      p.fill(0x101113, 18, 74, 74, 7), p.slab(0xc9ccd0, 14, 52, 82, 16, 3), p.fill(0x101113, 20, 58, 70, 4);
    });
    soon = add(300, 60, [](Bill &p) { p.all(0xf4f4f0), p.fill(0x1f8a5a, 0, 0, 300, 6), p.text("OPENS SOON", F_HELV, 24, 150, 40, 0x26262a, 280), p.text("take the other stairs until then", F_HELV, 13, 150, 18, 0x4a4a4e, 280); });
    static const char *const FRONT[2] = {"AU FIL DU QUAI", "MAISON LUNETTE"};
    for (int i = 0; i < 2; i++)
      shut[i] = add(400, 190, [&](Bill &p) {  // black glass with a grating let down behind it, and the name of who will open again on Monday
        p.all(0x0f1012);
        p.fill(0x1d2023, 0, 150, 400, 40), p.text(FRONT[i], i ? F_FUTURA : F_ROCK, 21, 200, 170, i ? 0xe8c98a : 0xe9e6de, 340);
        for (int k = 0; k < 4; k++) {
          const float x = 6 + k * 98.f;
          p.fill(0x1a1d20, x, 6, 94, 138);
          for (float y = 10; y < 140; y += 6) p.fill(0x34383c, x + 2, y, 90, 1.4f);
          for (float u = 8; u < 92; u += 12) p.fill(0x2a2d31, x + u, 8, 1.2f, 134);
          p.poly(0x5d676e, {{x + 10, 8}, {x + 24, 8}, {x + 58, 142}, {x + 44, 142}}, .16f), p.poly(0x5d676e, {{x + 30, 8}, {x + 35, 8}, {x + 69, 142}, {x + 64, 142}}, .16f);  // what shines in the panes
        }
        p.fill(0xc9ccd0, 199, 6, 2, 138), p.fill(0xc9ccd0, 188, 62, 3, 26), p.fill(0xc9ccd0, 209, 62, 3, 26);
        p.fill(0xf1ead8, 312, 88, 52, 34), p.text("BACK ON", F_HELV, 9, 338, 111, 0x26262a, 46), p.text("MONDAY", F_HELV, 11, 338, 98, 0xb3202a, 46);
      });
    diamonds = add(128, 256, [](Bill &p) {  // cream tiles with green ones set on edge
      p.all(0xe6dcc4);
      for (float y = 16; y < 256; y += 16) p.fill(0x9c937e, 0, y, 128, 1, .6f);
      for (int y = 0; y < 16; y++)
        for (float x = y & 1 ? 16 : 0; x < 128; x += 32) p.fill(0x9c937e, x, y * 16.f, 1, 16, .6f);
      for (int y = 0; y < 4; y++)
        for (int x = 0; x < 2; x++) {
          const float a = 32 + x * 64.f, b = 32 + y * 64.f;
          p.poly(0x3f6b4f, {{a - 22, b}, {a, b + 30}, {a + 22, b}, {a, b - 30}}), p.poly(0xe6dcc4, {{a - 13, b}, {a, b + 18}, {a + 13, b}, {a, b - 18}}), p.poly(0x3f6b4f, {{a - 5, b}, {a, b + 7}, {a + 5, b}, {a, b - 7}});
        }
    });
    tight(frieze, 2.f / 240), tight(diamonds, 1.5f / 128);
    studs = add(128, 44, [](Bill &p) {
      p.all(0xece7da);
      for (int y = 0; y < 4; y++)
        for (int x = 0; x < 12; x++) p.disc(0xa8a293, x * 10.7f + 6.2f, y * 11 + 4.6f, 3.4f), p.disc(0xffffff, x * 10.7f + 5.6f, y * 11 + 5.4f, 3);
    });
    reeds = add(196, 180, [](Bill &p) {  // the fence beside the gates: bars of steel, some of them bent over like reeds
      const unsigned c = 0xa9aeb1;
      for (int i = 0; i < 6; i++) bar(p, c, {{16 + i * 33.f, 0}, {16 + i * 33.f, 180}}, 8, 8);
      for (int i = 0; i < 5; i++) bar(p, c, {{18 + i * 33.f, 0}, {20 + i * 33.f, 70.f + i % 3 * 16}, {30 + i * 33.f, 130.f + i % 3 * 12}, {46 + i * 33.f, 172}}, 6, 5);
    });
    lattice = add(128, 128, [](Bill &p) {  // panes of ribbed glass with light behind them
      p.all(0x8f979b);
      for (int y = 0; y < 3; y++)
        for (int x = 0; x < 3; x++) {
          p.fill(0xfffaf0, 5 + x * 41.f, 5 + y * 41.f, 36, 36);
          for (int k = 0; k < 6; k++) p.fill(0xcfcdc4, 5 + x * 41.f, 9 + y * 41.f + k * 6, 36, 1.6f);
        }
    });
    grille = add(200, 176, [](Bill &p) {  // the white folding doors of a stall that is shut
      p.all(0xe9eae6);
      for (int l = 0; l < 2; l++)
        for (int i = 0; i < 9; i++) p.fill(0x30353a, 9 + l * 98.f + i * 9.6f, 10, 5, 156);
      p.fill(0xe9eae6, 0, 82, 200, 9), p.fill(0x7d8285, 99, 0, 2, 176), p.fill(0x55585c, 90, 84, 6, 6);
    });
    noway = add(300, 36, [](Bill &p) {  // over the way out, for who comes from the street
      p.all(0x34373a), p.fill(0xb5342c, 0, 0, 300, 4);
      p.disc(0xf2f2ee, 34, 20, 13), p.disc(0xc8201c, 34, 20, 11.5f), p.fill(0xf2f2ee, 26, 17.5f, 16, 5);
      p.text("NO ENTRY", F_HELV, 19, 176, 20, 0xf2f2ee, 220);
    });
    drop = add(120, 176, [&](Bill &p) {  // the flag of a new line: a drop with the M in its ring
      const Bill::Line o{{60, 174}, {92, 142}, {114, 104}, {116, 62}, {94, 20}, {60, 4}, {26, 20}, {4, 62}, {6, 104}, {28, 142}};
      p.blob(0x1d8f9a, o);
      Bill::Line i = o;
      for (auto &q : i) q.x = 60 + (q.x - 60) * .94f, q.y = 86 + (q.y - 86) * .95f;
      p.blob(TURQUOISE, i), p.ring(0xffffff, 60, 66, 43, 7), p.text("M", F_HELV, 56, 60, 66, 0xffffff);
    });
    punch = add(192, 160, [](Bill &p) {  // a white sheet full of round holes with light behind them, large ones and small ones
      p.all(0xd9dcda);
      static const float R[4][6] = {{11, 7, 13, 5, 9, 12}, {6, 12, 8, 13, 11, 5}, {13, 9, 5, 11, 7, 10}, {8, 13, 11, 6, 12, 9}};
      for (int y = 0; y < 5; y++)
        for (int x = 0; x < 6; x++) {
          const float r = R[y & 3][(x + y) % 6];
          p.disc(0xa4aaa9, 16 + x * 32.f, 16 + y * 32.f, r + 1.5f), p.disc(0xfffdf4, 16 + x * 32.f, 15 + y * 32.f, r);
        }
    });
    // The railing of the north-south company, one panel of 1.2 by .84 m: a frame, crossing bars, a ring where they meet and scrolls in the corners.
    northSouth = add(240, 168, [&](Bill &p) {
      const unsigned c = 0x37574a;
      for (int y : {7, 34, 134, 161}) bar(p, c, {{0, (float)y}, {240, (float)y}}, 9, 9);
      for (int i = 0; i < 13; i++) bar(p, c, {{i * 20.f, 134}, {i * 20.f, 161}}, 5, 5), bar(p, c, {{i * 20.f, 7}, {i * 20.f, 34}}, 5, 5);
      for (int i = 0; i < 3; i++) {
        const float x = i * 80.f;
        bar(p, c, {{x, 34}, {x + 80, 134}}, 6, 6), bar(p, c, {{x + 80, 34}, {x, 134}}, 6, 6);
        bar(p, c, {{x, 34}, {x, 134}}, 7, 7);
        p.ring(c, x + 40, 84, 15, 5), p.disc(c, x + 40, 84, 6);
        for (float y : {48.f, 120.f}) p.ring(c, x + 40, y, 8, 4);
        for (float t : {13.f, 67.f}) p.ring(c, x + t, 84, 8, 4);
      }
      bar(p, c, {{237, 34}, {237, 134}}, 7, 7);
    });
    redSign = add(560, 96, [&](Bill &p) {
      p.all(0x26433a), p.fill(0xb01c22, 8, 8, 544, 80), p.frame(0xfff4e4, 13, 3);
      p.text("METROPOLITAIN", F_HELV, 50, 280, 48, 0xfff4e4, 500);
    });
    for (int m = 0; m < RoomGraph::NM; m++)
      if (const int g = ROOM_MOUTH[m].group; roomLooks().mouth[m].style == MS_GUIMARD && G.mouth[m] && yellow[g].z == 0)
        yellow[g] = add(330, 40, [&](Bill &p) { p.all(0x2f6a4c), p.slab(0xf0d778, 3, 3, 324, 34, 10), p.text(ROOM_GROUP[g].sign, F_ROCK, 24, 165, 20, 0x2a6246, 300); });
    gardenBoard = add(480, 176, [](Bill &p) {
      p.all(0x4a3a30), p.frame(0x6b574a, 4, 4);
      p.text("LES HALLES", F_HELV, 58, 240, 112, 0xf6f0e6, 430), p.text("Metro - Trains - Shops", F_HELV, 30, 240, 46, 0xe0d4c4, 400);
    });
    bergerBand = add(640, 72, [](Bill &p) { p.all(0x141416), p.text("LES HALLES", F_HELV, 38, 24, 36, 0xf6f6f2, 280, -1), p.text("Porte Berger", F_HELV, 32, 616, 36, 0xf6f6f2, 270, 1); });
  }
};

// Where things stand in a ticket hall, in its frame. Found by trying: nothing may stand where one walks from any of its doors to any other.
struct HallPlan {
  struct Thing {
    // o the ticket office, m a ticket machine, s a shop, p a poster, b a poster over a bench, w a big picture, k somebody with a keyboard, n the plan of the lines; only where the name has a row:
    // T a wall of machines, b a stall behind folding doors, q the plans of lines and quarter side by side, i a screen, r a call pillar, v a glass case, l a figure of light, e lift doors, h a lamp on the wall, z a bin,
    // M a wall of lit plans, S a black shop front, U a machine for money, O a round pier that opens towards the ceiling, c an iron column, R a thick tiled one, d a tiled pier, j a lit pillar with the plans, y a cleaner's cart and his yellow sign, x somebody who waits
    char what;
    int wall, kind;      // as in RoomGraph::Door, or -1: across the gates, -2: free on the floor, at u = at, v = len, looking along the heading deep; kind of shop or number of the picture
    float at, len, deep;
    bool in;
  };
  std::vector<Thing> thing;
  static float depth(char w) {
    return w == 'o' ? 1.5f : w == 'm' ? .62f : w == 's' ? 1.0f : w == 'k' ? 1.1f : w == 'b' ? .55f : w == 'T' ? .36f : w == 'v' ? .55f : w == 'r' ? .36f : w == 'z' ? .40f : w == 'e' ? .16f : w == 'M' ? .14f : w == 'S' ? .20f : w == 'U' ? .42f : .08f;
  }
};
// What the hall of a name with a row holds besides the office. place(what, kind, length, 1 beyond the gates, 0 before them, -1 anywhere, walls to try) and stand(u, v, half its size) say whether there was room.
template <class Place, class Stand> static void furnish(const RoomFace &q, uint32_t seed, float U, float V, int s0, int s1, const Place &place, const Stand &stand) {
  typedef std::vector<int> W;
  const bool rotunda = strchr(q.has, 'R');
  if (rotunda)
    for (int a : {-1, 1})
      for (int b : {-1, 1}) stand('R', 0, a * U / 3, b * V / 3, .47f, .30f, 0.f);
  int m = 0;
  for (int k = 0; k < (q.busy > 2 ? 2 : 1); k++) m += place('T', (seed >> k) & 1, 2.8f, 0, W{s0, 0, s1});
  if (!m) m += place('T', 0, 2.8f, -1, W{0, s0, s1, 1});
  if (!m) place('m', 0, .95f, 0, W{s0, 0, s1}) || place('m', 0, .95f, -1, W{0, s0, s1, 1});
  place('q', 0, 2.7f, 0, W{0, s1, s0}) || place('q', 0, 2.7f, -1, W{1, s0, s1}) || place('n', 0, 1.6f, -1, W{1, 0, s0, s1});
  place('i', 0, 1.35f, 1, W{1, s0, s1}) || place('i', 0, 1.35f, -1, W{0, s1, s0});
  int shops = 0;
  for (const char *c = q.has; *c; c++) {
    static const char *const SHOP = "NBFPC";
    if (const char *s = strchr(SHOP, *c)) {
      if (shops < (q.busy > 3 ? 2 : 1) || *c == 'P') shops += place('s', (int)(s - SHOP), 3.4f, -1, shops & 1 ? W{s0, s1, 0, 1} : W{s1, s0, 0, 1});
      continue;
    }
    switch (*c) {
      case 'm': place('w', 9, 5.4f, 1, W{1, s1, s0}) || place('w', 9, 5.4f, -1, W{s1, s0, 0, 1}); break;
      case 'M': place('M', 0, 5.0f, 1, W{s1, s0, 1}) || place('M', 0, 5.0f, -1, W{s0, s1, 0}) || place('M', 1, 2.7f, -1, W{s1, s0, 1, 0}); break;
      case 'S': place('S', seed >> 9 & 1, 4.4f, 0, W{s1, s0, 0}) || place('S', seed >> 9 & 1, 4.4f, -1, W{s1, s0, 1, 0}) || place('S', seed >> 9 & 1, 3.0f, -1, W{s0, s1, 0, 1}); break;
      case 'U': place('U', 0, .95f, 0, W{s1, 0, s0}) || place('U', 0, .95f, -1, W{s0, s1, 1}); break;
      case 'O':
        for (int a = 0; a < 3; a++)
          for (int b = 0; b < 2; b++) stand('O', 0, (a - 1) * U * .62f, (b * 2 - 1) * V * .52f, .34f, .55f, 0.f);
        break;
      case 'Z': stand('O', 0, 0.f, 0.f, .34f, .45f, 0.f); break;
      case 'v': place('v', 0, 1.7f, 1, W{s1, s0, 1}) || place('v', 0, 1.7f, -1, W{s0, s1, 0}); break;
      case 'r': place('r', 0, .5f, 1, W{s0, s1, 1}) || place('r', 0, .5f, -1, W{s1, s0, 0}); break;
      case 'l': place('l', 0, 1.5f, -1, W{1, s0, s1, 0}); break;
      case 'e':
        for (int k = 0; k < 2; k++) place('e', k, 1.7f, 1, W{s1, s0, 1}) || place('e', k, 1.7f, -1, W{s0, s1, 0});
        break;
      case 'k': place('k', 0, 1.5f, 1, W{s1, s0, 1}); break;
      case 'c': stand('c', 0, -U * .42f, V * .34f, .30f, .30f, 0.f) || stand('c', 0, -U * .42f, -V * .34f, .30f, .30f, 0.f) || stand('c', 0, U * .55f, V * .4f, .30f, .30f, 0.f) || stand('c', 0, U * .55f, -V * .4f, .30f, .30f, 0.f); break;
      case 'h':
        for (int k = 0; k < 4; k++) place('h', 0, .5f, -1, k & 1 ? W{s0, s1, 1, 0} : W{s1, s0, 0, 1});
        break;
    }
  }
  if (!rotunda && q.busy < 4) place('w', seed >> 5 & 3, 5.2f, 1, W{1, s1, s0});
  place('b', seed >> 15 & 7, 2.6f, -1, W{s1, s0, 1, 0});
  place('z', 0, .5f, 0, W{s0, s1, 0});
  for (int k = 0; k < (strchr(q.has, 'u') ? 11 : 5); k++) place('p', ((seed >> 17) + k * 3) & 7, 2.5f, -1, k & 1 ? W{s0, s1, 0, 1} : W{s1, 1, s0, 0});
  Rng r(seed);
  auto about = [&](char what, float half, float room) {  // on the free floor, well away from every line people walk along
    for (int k = 0; k < 60; k++)
      if (const float u = r.r(-U + 1.6f, U - 1.6f), v = r.r(-V + 2, V - 2), a = r.i(4) * PI * .5f; stand(what, 0, u, v, half, room, a)) return;
  };
  if (!rotunda && U > 5) {
    float last = 0;
    if (q.top != HT_SMALL && q.top != HT_VAULT && q.top != HT_BARREL && !strchr(q.has, 'O'))  // piers, if there is room for a pair of them
      for (int k = 0, n = 0; k < 40 && n < (q.busy > 2 ? 2 : 1); k++) {
        const float u = r.r(-U + 1.4f, U - 1.4f), v = r.r(V * .30f, V * .62f);
        if (n && fabsf(u - last) < 3.6f) continue;
        if (stand('d', 0, u, v, .36f, .62f, 0.f)) stand('d', 0, u, -v, .36f, .62f, 0.f), last = u, n++;
      }
    if (q.busy > 1) about('j', .42f, .80f);
  }
  if (seed % 5 < 2 && U > 5) about('y', .55f, .60f);
  for (int k = 0, n = 0; k < 90 && n < q.busy * 2 + 1; k++) {  // people who wait for somebody, by the walls
    const bool end = r.f() < .4f;
    const float u = end ? (r.f() < .5f ? -1.f : 1.f) * (U - r.r(.55f, 1.3f)) : r.r(-U + .6f, U - .6f), v = end ? r.r(-V + .6f, V - .6f) : (r.f() < .5f ? -1.f : 1.f) * (V - r.r(.55f, 1.2f));
    if (!stand('x', 0, u, v, .30f, .55f, atan2f(-v, -u) + r.r(-.9f, .9f))) continue;
    n++;
    if (r.f() < .45f) {  // with somebody else, face to face
      const float a = r.r(0, TAU), x = u + cosf(a) * .85f, y = v + sinf(a) * .85f;
      stand('x', 1, x, y, .24f, .5f, a + PI);
    }
  }
}

// ---- the pieces ----
struct RoomPieces {
  Kit &k;
  MB m;
  const RoomGraph &G = roomGraph();
  RoomLook look;
  int group;
  RoomPieces(Kit &k_, int g, int hall = -1) : k(k_), m(&k_.mesh), look(RoomLook::of(g, hall)), group(g) {}
  Dig frame(vec2 o, float y, float yaw) { return Dig(k, {o.x, y, o.y}, yaw); }
  std::vector<int> linesOf() const {
    std::vector<int> l;
    for (int s = 0; s < RoomGraph::NS; s++)
      if (metroRooms().group[s] == group && RoomGraph::runs(s) && std::find(l.begin(), l.end(), RAIL_STN[s].line) == l.end()) l.push_back(RAIL_STN[s].line);
    std::sort(l.begin(), l.end());
    return l;
  }
  // A bent rod in one piece, from r0 thick to r1. Kit's own tube sets a ball on every joint, which costs five times as much.
  static void rod(MB &b, const std::vector<vec3> &p, float r0, float r1, int seg = 6) {
    vec3 u{0, 0, 0};
    uint32_t last = 0;
    float s = 0;
    for (size_t i = 0; i < p.size(); i++) {
      const vec3 d = norm(p[std::min(p.size() - 1, i + 1)] - p[i ? i - 1 : 0]);
      if (!i) u = norm(fabsf(d.y) < .9f ? cross(d, vec3{0, 1, 0}) : cross(d, vec3{1, 0, 0}));
      u = norm(u - d * dot(u, d));
      const vec3 w = cross(d, u);
      if (i) s += len(p[i] - p[i - 1]);
      const float r = lerp(r0, r1, p.size() > 1 ? (float)i / (p.size() - 1) : 0);
      uint32_t v0 = 0;
      for (int j = 0; j <= seg; j++) {
        const float t = TAU * j / seg;
        const vec3 n = u * cosf(t) + w * sinf(t);
        const uint32_t v = b.vert(p[i] + n * r, n, {t * r, s});
        if (!j) v0 = v;
      }
      for (int j = 0; i && j < seg; j++) b.tri(last + j, last + j + 1, v0 + j + 1), b.tri(last + j, v0 + j + 1, v0 + j);
      last = v0;
    }
  }
  static void turned(MB &b, vec3 c, const std::vector<vec2> &p, int seg) {  // on a lathe round an upright axis at c; p: radius and height, from the foot up
    uint32_t last = 0;
    for (size_t i = 0; i < p.size(); i++) {
      const vec2 e = p[std::min(p.size() - 1, i + 1)] - p[i ? i - 1 : 0], n = norm(vec2{e.y, -e.x});
      uint32_t v0 = 0;
      for (int j = 0; j <= seg; j++) {
        const float t = TAU * j / seg;
        const uint32_t v = b.vert(c + vec3{cosf(t) * p[i].x, p[i].y, sinf(t) * p[i].x}, {cosf(t) * n.x, n.y, sinf(t) * n.x}, {t * p[i].x, p[i].y});
        if (!j) v0 = v;
      }
      for (int j = 0; i && j < seg; j++) b.tri(last + j, v0 + j + 1, last + j + 1), b.tri(last + j, v0 + j, v0 + j + 1);
      last = v0;
    }
  }
  static void skin(MB &b, const vec3 (&p)[4], const vec3 (&n)[4], const vec2 (&uv)[4]) {  // four corners in order with their own normals, seen from where those look
    uint32_t v = 0;
    for (int i = 0; i < 4; i++)
      if (const uint32_t x = b.vert(p[i], n[i], uv[i]); !i) v = x;
    const vec3 c = cross(p[1] - p[0], p[2] - p[0]) + cross(p[2] - p[0], p[3] - p[0]);
    if (dot(c, n[0] + n[1] + n[2] + n[3]) > 0) b.tri(v, v + 1, v + 2), b.tri(v, v + 2, v + 3);
    else b.tri(v, v + 2, v + 1), b.tri(v, v + 3, v + 2);
  }

  // ---- ceilings ----
  // Shells side by side between ribs. across: they run across the hall (along v) and stand in a row along it, else the other way round. low, high: over the floor, where a shell
  // begins and at its top; foot: the underside of the ribs. Above WALL the walls of the hall end; what a shell leaves open over them is closed here.
  static constexpr float WALL = RoomGraph::HTOP, DOOR = RoomGraph::CROWN + .03f;
  void shells(Dig &d, float U, float V, bool across, int n, float low, float high, float rib, float foot, Finish shell, Finish iron, bool rivets, vec4 print = RoomArt::rivets) {
    const float X = across ? U : V, Y = across ? V : U;
    const int SEG = n > 4 ? 5 : 9;
    auto P = [&](float x, float h, float y) { return across ? vec3{x, h, y} : vec3{y, h, x}; };
    for (int j = 0; j < n; j++) {
      const float a = -X + X * 2 * j / n + rib * .5f, b = -X + X * 2 * (j + 1) / n - rib * .5f;
      auto top = [&](float t) { return low + (high - low) * (1 - (2 * t - 1) * (2 * t - 1)); };
      auto up = [&](float t) { return norm(vec2{(high - low) * -4 * (2 * t - 1) / (b - a), -1}); };  // of its underside: along the row and down
      float s = 0;
      for (int i = 0; i < SEG; i++) {
        const float t0 = (float)i / SEG, t1 = (i + 1.f) / SEG, x0 = lerp(a, b, t0), x1 = lerp(a, b, t1), h0 = top(t0), h1 = top(t1), e = len(vec2{x1 - x0, h1 - h0});
        const vec2 n0 = up(t0), n1 = up(t1);
        d.m.st = shell;
        skin(d.m, {P(x0, h0, -Y), P(x1, h1, -Y), P(x1, h1, Y), P(x0, h0, Y)}, {P(n0.x, n0.y, 0), P(n1.x, n1.y, 0), P(n1.x, n1.y, 0), P(n0.x, n0.y, 0)}, {{-Y, s}, {-Y, s + e}, {Y, s + e}, {Y, s}});
        s += e;
        const float g0 = std::max(h0, WALL), g1 = std::max(h1, WALL);
        if (g0 + g1 > WALL * 2 + 1e-3f)
          for (float w : {-1.f, 1.f}) d.face(P(x0, WALL, w * Y), P(x1, WALL, w * Y), P(x1, g1, w * Y), P(x0, g0, w * Y), P(0, 0, -w), look.tile);
        if (std::min(h0, h1) < DOOR)  // from a passage one looks up under the edge of the wall: shut over the shell there too
          for (float w : {-1.f, 1.f}) d.face(P(x0, h0, w * Y), P(x1, h1, w * Y), P(x1, std::max(h1, WALL), w * Y), P(x0, std::max(h0, WALL), w * Y), P(0, 0, w), look.tile);
      }
    }
    for (int j = 0; j <= n; j++) {
      const float x = -X + X * 2 * j / n, a = std::max(-X, x - rib * .5f), b = std::min(X, x + rib * .5f);
      if (!rivets) {
        const vec3 p = P(a, foot, -Y), q = P(b, WALL, Y);
        d.block(p, q, iron, 8);
        continue;
      }
      d.block(P(a, foot, -Y), P(b, WALL, Y), iron, 8);  // up behind the shells: a passage in the wall looks over them otherwise
      const int c = std::max(1, (int)roundf(Y * 2 / 2.05f));
      const Finish f = S(iron.col, M_SIGN, .5f);
      for (int i = 0; i < c; i++) {
        const float y0 = lerp(-Y, Y, (float)i / c), y1 = lerp(-Y, Y, (i + 1.f) / c);
        auto quad = [&](vec3 p, vec3 q, vec3 r, vec3 s_, vec3 to) {
          d.m.st = f;
          if (dot(cross(q - p, r - p), to) < 0) std::swap(p, q), std::swap(r, s_);
          d.m.quadUV(p, q, r, s_, print);
        };
        const float e = .004f;  // the picture lies on plain iron: its rim has holes from afar
        quad(P(a, foot - e, y0), P(a, foot - e, y1), P(b, foot - e, y1), P(b, foot - e, y0), {0, -1, 0});
        if (j) quad(P(a - e, foot, y0), P(a - e, foot, y1), P(a - e, low + .02f, y1), P(a - e, low + .02f, y0), P(-1, 0, 0));
        if (j < n) quad(P(b + e, foot, y0), P(b + e, foot, y1), P(b + e, low + .02f, y1), P(b + e, low + .02f, y0), P(1, 0, 0));
      }
    }
  }
  static void ringOf(MB &b, vec3 c, float r0, float r1, int seg, Finish f) {  // flat, seen from below
    b.st = f;
    uint32_t v = 0;
    for (int i = 0; i <= seg; i++) {
      const vec3 e{cosf(TAU * i / seg), 0, sinf(TAU * i / seg)};
      const uint32_t x = b.vert(c + e * r0, {0, -1, 0}, {0, 0});
      b.vert(c + e * r1, {0, -1, 0}, {0, 0});
      if (!i) v = x;
    }
    for (int i = 0; i < seg; i++) b.tri(v + i * 2, v + i * 2 + 1, v + i * 2 + 3), b.tri(v + i * 2, v + i * 2 + 3, v + i * 2 + 2);
  }
  void crossed(Dig &d, float U, float V, Finish shell) {  // three by three, each made of two vaults that go through each other
    const float low = 2.42f, high = 2.95f;
    const int N = 6;
    for (int a = 0; a < 3; a++)
      for (int b = 0; b < 3; b++) {
        const vec2 c{(a - 1) * U * 2 / 3, (b - 1) * V * 2 / 3}, h{U / 3, V / 3};
        auto at = [&](int i, int j) {
          const float s = i * 2.f / N - 1, t = j * 2.f / N - 1;
          return vec3{c.x + s * h.x, low + (high - low) * (1 - std::min(s * s, t * t)), c.y + t * h.y};
        };
        for (int i = 0; i < N; i++)
          for (int j = 0; j < N; j++) {
            const bool along = abs(i * 2 + 1 - N) < abs(j * 2 + 1 - N);  // which of the two is the higher one here
            auto no = [&](int i, int j) {
              const float s = i * 2.f / N - 1, t = j * 2.f / N - 1;
              return norm(along ? vec3{-2 * s * (high - low) / h.x, -1, 0} : vec3{0, -1, -2 * t * (high - low) / h.y});
            };
            const bool other = (i * 2 + 1 - N) * (j * 2 + 1 - N) < 0;  // the edge where they meet goes along the seam of the two triangles
            const int I[4] = {i, i + 1, i + 1, i}, J[4] = {j, j, j + 1, j + 1}, o = other;
            vec3 p[4], n[4];
            vec2 uv[4];
            for (int k_ = 0; k_ < 4; k_++) p[k_] = at(I[(k_ + o) & 3], J[(k_ + o) & 3]), n[k_] = no(I[(k_ + o) & 3], J[(k_ + o) & 3]), uv[k_] = {p[k_].x, p[k_].z};
            d.m.st = shell;
            skin(d.m, {p[0], p[1], p[2], p[3]}, {n[0], n[1], n[2], n[3]}, {uv[0], uv[1], uv[2], uv[3]});
          }
        for (int i = 0; i < N; i++)  // shut between the edge of the wall and the vault, for who stands in the hall and for who looks up from a passage
          for (int e = 0; e < 4; e++) {
            if (e == 0 ? a : e == 1 ? a < 2 : e == 2 ? b : b < 2) continue;
            const vec3 p = e < 2 ? at(e * N, i) : at(i, (e - 2) * N), q = e < 2 ? at(e * N, i + 1) : at(i + 1, (e - 2) * N), to = e < 2 ? vec3{e ? 1.f : -1.f, 0, 0} : vec3{0, 0, e > 2 ? 1.f : -1.f};
            if (std::max(p.y, q.y) > WALL) d.face({p.x, WALL, p.z}, {q.x, WALL, q.z}, {q.x, std::max(q.y, WALL), q.z}, {p.x, std::max(p.y, WALL), p.z}, to * -1.f, look.tile);
            if (std::min(p.y, q.y) < DOOR) d.face(p, q, {q.x, std::max(q.y, WALL), q.z}, {p.x, std::max(p.y, WALL), p.z}, to, look.tile);
          }
        const vec3 l{c.x, 2.46f, c.y};  // the cone hangs with its point upwards
        d.m.st = S(0x24262a, M_METAL, .4f, 0, .3f);
        turned(d.m, l, {{.27f, 0}, {.28f, .02f}, {.05f, .26f}, {.012f, .30f}, {.012f, high - 2.46f}}, 12);
        disc(d.m, l + vec3{0, .004f, 0}, .26f, 12, S(rgb(look.row->light), M_GLOW, .4f, .15f));
      }
  }
  void domes(Dig &d, float U, float V) {  // three by three, each hanging between four corners
    const float low = 2.44f, high = 2.95f;
    const int N = 6;
    for (int a = 0; a < 3; a++)
      for (int b = 0; b < 3; b++) {
        const vec2 c{(a - 1) * U * 2 / 3, (b - 1) * V * 2 / 3}, h{U / 3, V / 3};
        auto at = [&](int i, int j) {
          const float s = i * 2.f / N - 1, t = j * 2.f / N - 1;
          return vec3{c.x + s * h.x, low + (high - low) * (1 - (s * s + t * t) * .5f), c.y + t * h.y};
        };
        auto no = [&](int i, int j) {
          const float s = i * 2.f / N - 1, t = j * 2.f / N - 1;
          return norm(vec3{-s * (high - low) / h.x, -1, -t * (high - low) / h.y});
        };
        d.m.st = look.tile;
        for (int i = 0; i < N; i++)
          for (int j = 0; j < N; j++) {
            const vec3 p[4] = {at(i, j), at(i + 1, j), at(i + 1, j + 1), at(i, j + 1)};
            skin(d.m, {p[0], p[1], p[2], p[3]}, {no(i, j), no(i + 1, j), no(i + 1, j + 1), no(i, j + 1)}, {{p[0].x, p[0].z}, {p[1].x, p[1].z}, {p[2].x, p[2].z}, {p[3].x, p[3].z}});
          }
        for (int i = 0; i < N; i++)  // from a passage one looks up under the edge of the wall: shut over the shell there too
          for (int e = 0; e < 4; e++) {
            if (e == 0 ? a : e == 1 ? a < 2 : e == 2 ? b : b < 2) continue;
            const vec3 p = e < 2 ? at(e * N, i) : at(i, (e - 2) * N), q = e < 2 ? at(e * N, i + 1) : at(i + 1, (e - 2) * N);
            d.face(p, q, {q.x, WALL, q.z}, {p.x, WALL, p.z}, e < 2 ? vec3{e ? 1.f : -1.f, 0, 0} : vec3{0, 0, e > 2 ? 1.f : -1.f}, look.tile);
          }
        // a lamp in the middle of each
        const vec3 l{c.x, high - .05f, c.y};
        d.m.st = S(0xd9d6cc, M_METAL, .4f, 0, .5f);
        turned(d.m, l, {{.30f, 0}, {.33f, .03f}, {.30f, .05f}}, 12);
        disc(d.m, l - vec3{0, .004f, 0}, .30f, 12, S(0xfff2dc, M_GLOW, .4f, .13f));
      }
    for (int q = 0; q < 2; q++)  // bands of green along the arches between them
      for (int l = 0; l < 2; l++)
        for (int i = 0; i < 3 * N; i++) {
          const float X = q ? V : U, Y = q ? U : V, x = (l * 2 - 1) * X / 3, y0 = -Y + Y * 2 * i / (3 * N), y1 = -Y + Y * 2 * (i + 1) / (3 * N);
          auto hh = [&](float y) {
            const float t = fmodf((y + Y) / (Y * 2 / 3), 1.f) * 2 - 1;
            return low + (high - low) * (.5f - ((y > Y - 1e-3f) ? 1.f : t * t) * .5f) - .012f;
          };
          const float a = hh(y0 + 1e-4f), b = i % N == N - 1 ? low - .012f : hh(y1);
          auto P = [&](float dx, float h, float y) { return q ? vec3{y, h, x + dx} : vec3{x + dx, h, y}; };
          d.face(P(-.14f, a, y0), P(.14f, a, y0), P(.14f, b, y1), P(-.14f, b, y1), {0, -1, 0}, look.frieze);
        }
  }
  static void disc(MB &b, vec3 c, float r, int seg, Finish f, float up = -1) {
    b.st = f;
    uint32_t v = 0;
    for (int i = 0; i < seg; i++)
      if (const uint32_t x = b.vert(c + vec3{cosf(TAU * i / seg) * r, 0, sinf(TAU * i / seg) * r}, {0, up, 0}, {0, 0}); !i) v = x;
    for (int i = 1; i + 1 < seg; i++) up < 0 ? b.tri(v, v + i, v + i + 1) : b.tri(v, v + i + 1, v + i);
  }
  std::vector<vec3> piers;  // where a row with E has them: along the hall, across it, half as wide as they are
  void tubeLamp(Dig &d, vec3 a, vec3 b, float r, Finish glow) {  // a bare tube with a tray over it
    for (auto &p : piers) {  // it ends before a pier and goes on behind it
      const bool along = fabsf(b.x - a.x) > fabsf(b.z - a.z);
      const float s = along ? a.z - p.y : a.x - p.x, m_ = along ? p.x : p.y, f = along ? a.x : a.z, t = along ? b.x : b.z, h = p.z + .08f;
      if (fabsf(s) > h + r || t < m_ - h + .01f || f > m_ + h - .01f) continue;  // the hundredth: what was cut here before is not cut again
      auto at = [&](float x) { return along ? vec3{x, a.y, a.z} : vec3{a.x, a.y, x}; };
      if (m_ - h - f > .35f) tubeLamp(d, a, at(m_ - h), r, glow);
      if (t - m_ - h > .35f) tubeLamp(d, at(m_ + h), b, r, glow);
      return;
    }
    d.m.st = glow;
    d.m.cyl(a, b, r, r, 6, false);
    const vec3 e = norm(b - a), s = cross(e, vec3{0, 1, 0}) * (r * 1.7f);
    d.block(a - e * .05f - s + vec3{0, r * .8f, 0}, b + e * .05f + s + vec3{0, r * .8f + .03f, 0}, S(0xd9dbd8, M_PLAIN, .5f));
  }
  void ceiling(Dig &d, float U, float V) {  // of a hall below ground whose name has a row
    const RoomFace &q = *look.row;
    const bool brick = strchr(q.has, 'b');  // arches of bare cream brick; elsewhere they are painted
    const Finish white = brick ? tiles(TI_BEVEL, 0xe6dcc2, .30f) : S(0xf2efe7, M_PLAIN, .55f), glow = S(rgb(q.light), M_GLOW, .4f, .13f), iron = S(q.beam, M_METAL, .5f, 0, .3f), dark = S(0x26282a, M_PLAIN, .8f);
    const float H = WALL;
    const bool heavy = strchr(q.has, 'H');
    const int bays = heavy ? 6 : 9;
    switch (q.top) {
      case HT_BEAMS: shells(d, U, V, true, bays, heavy ? 2.66f : 2.63f, 2.93f, heavy ? .34f : .17f, heavy ? 2.42f : 2.50f, white, iron, true); break;
      case HT_VAULT: shells(d, U, V, false, 3, 2.56f, 2.93f, .22f, 2.52f, white, S(q.beam, M_PLAIN, .7f), false); break;
      case HT_SMALL: shells(d, U, V, false, 5, 2.48f, 2.93f, .16f, 2.46f, look.tile, look.frieze, false); break;
      case HT_DOMES: domes(d, U, V); break;
      case HT_BARREL: shells(d, U, V, false, 1, 2.46f, 2.95f, .20f, 2.44f, look.tile, look.frieze, false); break;
      case HT_CROSS: crossed(d, U, V, S(q.beam, M_PLAIN, .55f)); break;
      case HT_RINGS: {
        d.deck(-U, U, -V, V, H, S(q.beam, M_METAL, .35f, 0, .55f), -1);
        for (int j = 1; j < 9; j++) d.block({lerp(-U, U, j / 9.f) - .008f, H - .012f, -V}, {lerp(-U, U, j / 9.f) + .008f, H, V}, S(0x0f1012, M_PLAIN, .5f), 8 | 16 | 32);
        for (float s : {-1.f, 1.f}) d.block({-U, H - .14f, s * V}, {U, H, s * (V - .06f)}, S(q.band, M_METAL, .35f, 0, .5f), 1 | 2);
        if (!look.has('Z')) {
          for (int j = 0; j < 4; j++)
            for (int l = -1; l < 2; l++) {
              const vec3 c{lerp(-U, U, (j + .5f) / 4), H - .07f, l * V * .85f};  // clear of the piers
              d.m.st = S(0x8c9094, M_METAL, .4f, 0, .6f), turned(d.m, c, {{.92f, 0}, {.92f, .07f}}, 24);
              ringOf(d.m, c, .76f, .92f, 24, glow);
              d.m.st = S(0x8c9094, M_METAL, .4f, 0, .6f), turned(d.m, c, {{.76f, .07f}, {.76f, 0}}, 24);
            }
          break;
        }
        const float R = std::min(U, V) * .66f;
        for (int j = 0; j < 3; j++) ringOf(d.m, {0, H - .02f - .008f * j, 0}, R * (.38f + j * .24f), R * (.38f + j * .24f) + .20f, 40, S(rgb(q.light), M_GLOW, .4f, .15f - j * .02f));
        const int n = 36;
        for (int j = 0; j < n; j++) {  // the band of bronze round them hangs from the ceiling
          const vec3 a{cosf(TAU * j / n) * (R + .1f), H - .42f, sinf(TAU * j / n) * (R + .1f)}, b{cosf(TAU * (j + 1) / n) * (R + .1f), H - .42f, sinf(TAU * (j + 1) / n) * (R + .1f)};
          d.m.st = S(0xb98a52, M_SIGN, .4f, .03f);
          for (int s = 0; s < 2; s++) {
            const vec3 p = s ? a : b, r = s ? b : a, o = norm(vec3{a.x, 0, a.z}) * (s ? .012f : -.012f);
            vec4 uv = RoomArt::holes;
            uv.z = lerp(uv.x, uv.z, .25f);
            d.m.quadUV(p + o, r + o, r + o + vec3{0, .42f, 0}, p + o + vec3{0, .42f, 0}, uv);
          }
        }
        break;
      }
      case HT_RIBS: {
        const Finish rib = S(q.beam, M_PLAIN, .6f), pipe = S(0xb9bcba, M_METAL, .5f, 0, .3f);
        d.deck(-U, U, -V, V, H, white, -1);
        for (int j = 0; j <= 7; j++) {
          const float u = clampf(lerp(-U, U, j / 7.f), -U + .13f, U - .13f);
          d.block({u - .13f, H - .36f, -V}, {u + .13f, H, V}, rib, 8);
        }
        const float s = group & 1 ? 1.f : -1.f;
        d.block({-U, H - .56f, s * (V - .62f)}, {U, H - .36f, s * (V - .20f)}, S(0xc9cbc8, M_METAL, .45f, 0, .4f), 1 | 2);  // the duct
        for (int j = 1; j < 7; j++) d.block({lerp(-U, U, j / 7.f + .06f) - .02f, H - .575f, s * (V - .635f)}, {lerp(-U, U, j / 7.f + .06f) + .02f, H - .36f, s * (V - .185f)}, rib, 0);
        d.m.st = pipe;
        for (vec2 p : {vec2{.80f, .045f}, vec2{.95f, .030f}, vec2{1.04f, .030f}}) d.m.cyl({-U, H - .36f - p.y, -s * (V - p.x)}, {U, H - .36f - p.y, -s * (V - p.x)}, p.y, p.y, 7, false);
        break;
      }
      case HT_LINES: {
        const bool deep = ((q.beam >> 8) & 255) < 0x80;
        d.deck(-U, U, -V, V, H, deep ? S(q.beam, M_METAL, .13f, 0, .85f) : S(q.beam, M_PLAIN, .4f), -1);
        for (int j = 0; j < 9; j++) {
          const float u = lerp(-U, U, (j + .5f) / 9);
          d.deck(u - .055f, u + .055f, -V, V, H - .006f, glow, -1);
          if (deep) d.deck(u + .16f, u + .19f, -V, V, H - .004f, S(rgb(q.light), M_GLOW, .4f, .012f), -1), d.deck(u - .19f, u - .16f, -V, V, H - .004f, S(rgb(q.light), M_GLOW, .4f, .012f), -1);  // what the sheets give back of it
          if (j) d.block({lerp(-U, U, j / 9.f) - .008f, H - .012f, -V}, {lerp(-U, U, j / 9.f) + .008f, H, V}, S(deep ? 0x0c0d0f : 0xb9b7b0, M_PLAIN, .5f), 8);
        }
        for (float s : {-1.f, 1.f}) d.block({-U, H - .16f, s * V}, {U, H, s * (V - .05f)}, S(deep ? q.band : 0xf4f3ee, M_METAL, .35f, 0, .5f), 1 | 2);  // a strip along the walls
        break;
      }
      case HT_BAYS: {
        const Finish rib = S(q.beam, M_PLAIN, .6f);
        const int nu = 4, nv = 3;
        d.deck(-U, U, -V, V, H, white, -1);
        for (int j = 0; j <= nu; j++) {
          const float u = lerp(-U, U, (float)j / nu);
          d.block({std::max(-U, u - .20f), H - .32f, -V}, {std::min(U, u + .20f), H, V}, rib, 8);
        }
        for (int j = 0; j <= nv; j++) {
          const float v = lerp(-V, V, (float)j / nv);
          d.block({-U, H - .30f, std::max(-V, v - .20f)}, {U, H, std::min(V, v + .20f)}, rib, 8 | 1 | 2);
        }
        for (int i = 0; i < nu; i++)
          for (int j = 0; j < nv; j++) {
            const vec3 c{lerp(-U, U, (i + .5f) / nu), H - .12f, lerp(-V, V, (j + .5f) / nv)};
            d.m.st = S(0xd9d6cc, M_METAL, .4f, 0, .5f);
            turned(d.m, c, {{.74f, 0}, {.80f, .04f}, {.78f, .12f}}, 20);
            disc(d.m, c, .74f, 20, S(rgb(q.light), M_GLOW, .4f, .10f));
          }
        break;
      }
      case HT_FLAT:
        d.deck(-U, U, -V, V, H, white, -1);
        for (int j = -1; j < 2; j++) d.block({j * U * .5f - .14f, H - .16f, -V}, {j * U * .5f + .14f, H, V}, S(q.beam, M_PLAIN, .6f), 8);
        break;
      case HT_GRID: {
        d.deck(-U, U, -V, V, H, S(heavy ? 0x73787a : 0xc9ccca, M_PLAIN, heavy ? .35f : .6f), -1);
        const int nu = 13, nv = 12;
        for (int i = 1; i < nu; i++) d.block({lerp(-U, U, (float)i / nu) - .02f, H - .05f, -V}, {lerp(-U, U, (float)i / nu) + .02f, H, V}, iron, 8 | 16 | 32);
        for (int i = 1; i < nv; i++) d.block({-U, H - .05f, lerp(-V, V, (float)i / nv) - .02f}, {U, H, lerp(-V, V, (float)i / nv) + .02f}, iron, 8 | 1 | 2);
        for (int i = 0; i < nu; i++)
          for (int j = 0; j < nv; j++) {
            if (!((i % 3 == 1 && j % 3 != 0) || (j % 6 == 3 && i % 3 != 1))) continue;
            const float u0 = lerp(-U, U, (float)i / nu) + .10f, u1 = lerp(-U, U, (i + 1.f) / nu) - .10f, v0 = lerp(-V, V, (float)j / nv) + .10f, v1 = lerp(-V, V, (j + 1.f) / nv) - .10f;
            d.m.st = S(rgb(q.light), M_SIGN, .55f, i % 3 == 1 ? .20f : .11f, 1);
            d.m.quadUV({u0, H - .012f, v0}, {u1, H - .012f, v0}, {u1, H - .012f, v1}, {u0, H - .012f, v1}, RoomArt::lattice);
          }
        break;
      }
      case HT_SHEETS:
        d.deck(-U, U, -V, V, H, dark, -1);
        for (int j = 0; j < 5; j++)
          for (int l = -1; l < 2; l++) {
            const float u = lerp(-U, U, (j + .5f) / 5), v = l * V * .64f;
            d.block({u - 1.12f, H - .10f, v - 2.02f}, {u + 1.12f, H, v + 2.02f}, S(0xe8e8e4, M_PLAIN, .5f), 8 | 4);
            d.deck(u - 1.12f, u + 1.12f, v - 2.02f, v + 2.02f, H - .10f, S(rgb(q.light), M_GLOW, .4f, .10f), -1);
          }
        for (int j = 0; j <= 5; j++) {
          const float u = clampf(lerp(-U, U, j / 5.f), -U + .06f, U - .06f);
          const int c = 7;
          for (int i = 0; i < c; i++)
            for (float s : {-1.f, 1.f}) {
              if ((j == 0 && s < 0) || (j == 5 && s > 0)) continue;
              const float a = lerp(-V, V, (float)i / c), b = lerp(-V, V, (i + 1.f) / c);
              d.m.st = S(q.beam, M_SIGN, .5f);
              vec3 p{u + s * .06f, H - .26f, s > 0 ? b : a}, r{u + s * .06f, H - .26f, s > 0 ? a : b};
              d.m.quadUV(p, r, r + vec3{0, .26f, 0}, p + vec3{0, .26f, 0}, RoomArt::holes);
            }
          d.block({u - .056f, H - .26f, -V}, {u + .056f, H, V}, S(q.beam, M_METAL, .5f, 0, .3f), 8);
        }
        break;
      case HT_SLATS: {
        d.deck(-U, U, -V, V, H, dark, -1);
        const int n = 46;
        const Finish slat = S(q.beam, M_PLAIN, .6f);
        for (int i = 0; i < n; i++) {
          const float u = lerp(-U, U, (i + .5f) / n);
          d.block({u - .035f, H - .12f, -V}, {u + .035f, H - .02f, V}, slat, 8 | 16 | 32);
        }
        for (int l = -1; l < 2; l++)
          for (int j = 0; j < 6; j++) d.deck(lerp(-U, U, j / 6.f) + .25f, lerp(-U, U, (j + 1) / 6.f) - .25f, l * V * .62f - .13f, l * V * .62f + .13f, H - .015f, S(rgb(q.light), M_GLOW, .4f, .16f), -1);
        break;
      }
      default: break;
    }
    if (look.has('V')) {
      const Finish black = S(0x17181b, M_PLAIN, .25f), violet = S(0x8f55ff, M_GLOW, .4f, .085f);
      const float R = 3.0f, u0 = U * .42f;
      for (int j = 0; j < 17; j++) {
        const float t = PI * (.5f + (j + .06f) / 17), s = PI * (.5f + (j + .94f) / 17);
        for (float w : {-1.f, 1.f}) d.face({u0 + cosf(t) * (R + w * .03f), 2.14f, sinf(t) * (R + w * .03f)}, {u0 + cosf(s) * (R + w * .03f), 2.14f, sinf(s) * (R + w * .03f)}, {u0 + cosf(s) * (R + w * .03f), H - .04f, sinf(s) * (R + w * .03f)}, {u0 + cosf(t) * (R + w * .03f), H - .04f, sinf(t) * (R + w * .03f)}, {cosf((t + s) * .5f) * w, 0, sinf((t + s) * .5f) * w}, black);
        d.face({u0 + cosf(t) * (R - .25f), H - .10f, sinf(t) * (R - .25f)}, {u0 + cosf(s) * (R - .25f), H - .10f, sinf(s) * (R - .25f)}, {u0 + cosf(s) * (R - .15f), H - .10f, sinf(s) * (R - .15f)}, {u0 + cosf(t) * (R - .15f), H - .10f, sinf(t) * (R - .15f)}, {0, -1, 0}, violet);
      }
      for (int j = 1; j < bays; j++) d.deck(lerp(-U, U, (float)j / bays) - .035f, lerp(-U, U, (float)j / bays) + .035f, -V + .2f, V - .2f, (heavy ? 2.42f : 2.50f) - .008f, violet, -1);
    }
    switch (q.lamp) {
      case HL_TUBES:
        for (int j = q.top == HT_BEAMS ? 1 : 0; j < bays; j += 2)
          for (int l = -1; l < 2; l++) {
            const float u = q.top == HT_RIBS ? lerp(-U, U, (j / 2 * 1.5f + .5f) / 7) : lerp(-U, U, (j + .5f) / bays), v = l * V * (q.top == HT_RIBS ? .56f : .64f);
            tubeLamp(d, {u, 2.60f, v - .85f}, {u, 2.60f, v + .85f}, .045f, glow);
          }
        break;
      case HL_SAUCERS:
        for (int j = 0; j < 4; j++)
          for (int l = 0; l < 4; l++) {
            const vec3 c{lerp(-U, U, q.top == HT_BEAMS ? (j * 2 + 1.5f) / 9 : (j + .5f) / 4), 2.52f, lerp(-V, V, (l + .5f) / 4)};
            d.m.st = S(0xe9e7e0, M_PLAIN, .4f);
            turned(d.m, c, {{.25f, 0}, {.26f, .02f}, {.06f, .075f}, {.012f, .08f}, {.012f, .24f}}, 12);
            disc(d.m, c + vec3{0, .002f, 0}, .25f, 12, glow);
          }
        break;
      case HL_SHORT: {  // short tubes set across, in groups
        const float y = q.top == HT_VAULT ? 2.66f : 2.62f;
        for (float w : q.top == HT_VAULT ? std::vector<float>{-V * 2 / 3, 0, V * 2 / 3} : std::vector<float>{-V * .8f, -V * .4f, V * .4f, V * .8f})
          for (int j = 0; j < 4; j++)
            for (int i = 0; i < 3; i++) {
              const float u = lerp(-U, U, (j + .5f) / 4) + (i - 1) * .34f;
              tubeLamp(d, {u, y, w - .32f}, {u, y, w + .32f}, .035f, glow);
            }
        break;
      }
      case HL_LONG:
        for (int l = q.top == HT_BARREL ? -1 : -2; l < 3; l += 2) {
          const float v = l * V * (q.top == HT_BARREL ? .5f : .28f), y = 2.52f;
          for (int j = 0; j < 4; j++) {
            const float a = lerp(-U + .4f, U - .4f, j / 4.f) + .06f, b = lerp(-U + .4f, U - .4f, (j + 1) / 4.f) - .06f;
            tubeLamp(d, {a, y, v}, {b, y, v}, .040f, glow);
            for (float s : {a + .3f, b - .3f}) d.block({s - .008f, y + .06f, v - .008f}, {s + .008f, H - .02f, v + .008f}, S(0x8c9094, M_METAL, .4f, 0, .6f), 12);
          }
        }
        break;
      case HL_PAIRS:
        for (int j = 0; j < 5; j++)
          for (int l = 0; l < 4; l++)
            for (float s : {-.21f, .21f}) {
              const vec3 c{lerp(-U, U, (j + .5f) / 5) + s, 2.52f, lerp(-V, V, (l + .5f) / 4)};
              d.m.st = S(0xdedfdc, M_PLAIN, .35f);
              turned(d.m, c, {{.15f, 0}, {.165f, .03f}, {.13f, .06f}, {.13f, H - 2.52f}}, 10);
              disc(d.m, c + vec3{0, .004f, 0}, .15f, 10, glow);
            }
        break;
      case HL_DISCS:
        for (int j = 0; j < 4; j++)  // between where round piers stand, and clear of the square ones
          for (int l = -1; l < 2; l++) {
            const vec3 c{(j - 1.5f) * U * .60f, 2.50f, l * V * .85f};
            d.m.st = S(0xe9e7e0, M_PLAIN, .4f);
            turned(d.m, c, {{.62f, 0}, {.65f, .025f}, {.60f, .05f}, {.10f, .09f}, {.02f, .10f}, {.02f, H - 2.50f}}, 18);
            disc(d.m, c + vec3{0, .002f, 0}, .62f, 18, S(rgb(q.light), M_GLOW, .4f, .10f));
          }
        break;
      case HL_FIELDS:
        for (int j = 0; j < 4; j++)
          for (int l = -1; l < 2; l++) {
            const vec3 c{lerp(-U, U, (j + .5f) / 4), H - .07f, l * V * .85f};
            d.block(c - vec3{.58f, 0, .58f}, c + vec3{.58f, .07f, .58f}, S(0xb9bdbf, M_METAL, .4f, 0, .5f), 8 | 4);
            d.m.st = S(rgb(q.light), M_SIGN, .55f, .22f, 1);
            d.m.quadUV({c.x - .55f, c.y - .004f, c.z - .55f}, {c.x + .55f, c.y - .004f, c.z - .55f}, {c.x + .55f, c.y - .004f, c.z + .55f}, {c.x - .55f, c.y - .004f, c.z + .55f}, RoomArt::lattice);
            d.face({c.x - .58f, c.y, c.z - .58f}, {c.x + .58f, c.y, c.z - .58f}, {c.x + .58f, c.y, c.z + .58f}, {c.x - .58f, c.y, c.z + .58f}, {0, -1, 0}, S(0xb9bdbf, M_METAL, .4f, 0, .5f));
          }
        break;
      case HL_RAILS:
        for (int l = -1; l < 2; l++) {
          const float v = l * V * .60f, y = 2.30f;
          d.block({-U + .3f, y, v - .07f}, {U - .3f, y + .11f, v + .07f}, S(0x1d1f22, M_METAL, .45f, 0, .4f), 4);
          for (int j = 0; j < 6; j++) d.deck(lerp(-U + .4f, U - .4f, j / 6.f) + .04f, lerp(-U + .4f, U - .4f, (j + 1) / 6.f) - .04f, v - .05f, v + .05f, y - .002f, glow, -1);
          for (int j = 0; j < 4; j++) d.block({lerp(-U, U, (j + .5f) / 4) - .01f, y + .11f, v - .01f}, {lerp(-U, U, (j + .5f) / 4) + .01f, H - .05f, v + .01f}, S(0x1d1f22, M_METAL, .45f), 12);
        }
        break;
      case HL_BOXES:
        for (int j = 0; j < 4; j++)
          for (int l = -1; l < 2; l++) {
            const vec3 c{lerp(-U, U, (j * 2 + 1.5f) / 9), 2.42f, l * V * (look.has('O') ? .85f : .62f)};  // clear of the wide heads of round piers
            d.block(c - vec3{.13f, 0, .62f}, c + vec3{.13f, .14f, .62f}, S(0xf4ead6, M_PLAIN, .5f), 4);
            d.deck(c.x - .13f, c.x + .13f, c.z - .62f, c.z + .62f, c.y, S(0xffe2ac, M_GLOW, .4f, .14f), -1);
            for (float s : {-.4f, .4f}) d.block(c + vec3{-.008f, .14f, s - .008f}, c + vec3{.008f, .40f, s + .008f}, iron, 12);
          }
        break;
      default: break;
    }
  }

  // ---- what stands in the halls ----
  // The gates: besides the cabinets one walks between, every second one has the tall leaf of a way out, folded back against it under a hoop, the others three arms that hang down.
  void gateArt(Dig &d, float u, float pitch, float from, int n) {
    const Finish steel = S(0xb9bec1, M_METAL, .3f, 0, .7f), pane = S(0xb8ccca, M_PANE, .1f, 0, .05f);
    for (int i = 0; i <= n; i++) {
      const float v = from + (i - .5f) * pitch;
      {  // the cabinet: brushed steel with a head that slopes down to either side, where the ticket goes in
        static const vec2 q[] = {{-.75f, 0}, {-.75f, .84f}, {-.64f, .98f}, {-.32f, 1.08f}, {.32f, 1.08f}, {.64f, .98f}, {.75f, .84f}, {.75f, 0}};
        const Finish body = S(0x9a9fa1, M_PLAIN, .30f), ink = S(0x17191c, M_PLAIN, .25f);
        for (int j = 0; j < 7; j++) d.face({u + q[j].x, q[j].y, v - .13f}, {u + q[j + 1].x, q[j + 1].y, v - .13f}, {u + q[j + 1].x, q[j + 1].y, v + .13f}, {u + q[j].x, q[j].y, v + .13f}, {q[j].y - q[j + 1].y, q[j + 1].x - q[j].x, 0}, body);
        for (float s : {-1.f, 1.f}) {
          d.face({u - .75f, 0, v + s * .13f}, {u + .75f, 0, v + s * .13f}, {u + .75f, .84f, v + s * .13f}, {u - .75f, .84f, v + s * .13f}, {0, 0, s}, body);
          d.face({u - .75f, .84f, v + s * .13f}, {u + .75f, .84f, v + s * .13f}, {u + .64f, .98f, v + s * .13f}, {u - .64f, .98f, v + s * .13f}, {0, 0, s}, body);
          d.face({u - .64f, .98f, v + s * .13f}, {u + .64f, .98f, v + s * .13f}, {u + .32f, 1.08f, v + s * .13f}, {u - .32f, 1.08f, v + s * .13f}, {0, 0, s}, body);
          d.face({u + s * .60f, .997f, v - .08f}, {u + s * .38f, 1.066f, v - .08f}, {u + s * .38f, 1.066f, v + .08f}, {u + s * .60f, .997f, v + .08f}, {s * .3f, 1, 0}, ink);
          d.face({u + s * .753f, .50f, v - .08f}, {u + s * .753f, .50f, v + .08f}, {u + s * .753f, .74f, v + .08f}, {u + s * .753f, .74f, v - .08f}, {s, 0, 0}, ink);
          const Finish go = S(0x40ff80, M_GLOW, .4f, .06f);  // a green arrow into the lane on the left of who comes
          d.face({u + s * .757f, .62f, v + s * .06f}, {u + s * .757f, .67f, v + s * .005f}, {u + s * .757f, .67f, v + s * .005f}, {u + s * .757f, .57f, v + s * .005f}, {s, 0, 0}, go);
          d.face({u + s * .757f, .605f, v - s * .055f}, {u + s * .757f, .605f, v + s * .01f}, {u + s * .757f, .635f, v + s * .01f}, {u + s * .757f, .635f, v - s * .055f}, {s, 0, 0}, go);
        }
      }
      d.m.st = steel;
      if (i & 1) {
        rod(d.m, {{u - .42f, 1.04f, v}, {u - .42f, 1.72f, v}, {u - .34f, 1.88f, v}, {u - .18f, 1.94f, v}, {u + .18f, 1.94f, v}, {u + .34f, 1.88f, v}, {u + .42f, 1.72f, v}, {u + .42f, 1.04f, v}}, .024f, .024f, 6);
        d.g.st = pane;
        d.g.bbox({u - .36f, 1.10f, v - .006f}, {u + .36f, 1.84f, v + .006f}, 4 | 8 | 1 | 2);
      } else if (i < n) {
        d.m.cyl({u, .80f, v + .13f}, {u, .80f, v + .19f}, .07f, .06f, 8);
        for (float a : {-.9f, .15f, 1.2f}) rod(d.m, {{u, .80f, v + .17f}, {u + sinf(a) * .34f, .80f - cosf(a) * .34f, v + .20f}}, .014f, .014f, 5);
      }
    }
  }
  // The way out beside the gates, on their side s: tall leaves that only open for who comes from the trains, under a beam that says so, with a bent tube before every post. a: where the gates end, b: how far there is
  // room. Returns where the fence goes on.
  float wayOut(Dig &d, float u, float s, float a, float b) {
    const float wide = .92f;
    const int n = std::min(3, (int)((b - a - .30f) / wide));
    if (n < 1) return a;
    const Finish steel = S(0x9a9fa1, M_PLAIN, .30f), leaf = group & 1 ? S(0x2b2e31, M_PLAIN, .25f) : S(0x84898b, M_PLAIN, .28f);
    const float a0 = a + .05f, a1 = a0 + n * wide;
    for (int i = 0; i <= n; i++) {
      const float v = s * (a0 + i * wide);
      d.block({u - .09f, 0, v - .04f}, {u + .09f, 2.20f, v + .04f}, steel);
      d.m.st = steel;
      rod(d.m, {{u + .08f, 2.12f, v}, {u + .30f, 2.06f, v}, {u + .40f, 1.80f, v}, {u + .46f, 0, v}}, .021f, .021f, 5);
      if (i == n) break;
      for (int k = 0; k < 2; k++) {  // two leaves, their upper edges sloping down to where they meet
        const float o = v + s * (k ? wide - .05f : .05f), m = v + s * (wide * .5f + (k ? .012f : -.012f));
        for (float f : {-1.f, 1.f}) d.face({u + f * .016f, .22f, o}, {u + f * .016f, .22f, m}, {u + f * .016f, 1.72f, m}, {u + f * .016f, 1.94f, o}, {f, 0, 0}, leaf);
      }
    }
    d.block({u - .13f, 2.14f, s * (a0 - .05f)}, {u + .13f, 2.36f, s * (a1 + .05f)}, S(0x34373a, M_PLAIN, .35f));
    for (int i = 0; i < n; i++) d.sign({u + .134f, 2.25f, s * (a0 + (i + .5f) * wide)}, wide - .04f, .11f, {1, 0, 0}, RoomArt::noway, .04f);
    d.hard({u - .08f, 0, s * (a0 - .05f)}, {u + .08f, 2.36f, s * (a1 + .05f)}, SF_METAL, true);
    return a1 + .05f;
  }
  // Cream tiles under the gates, their edges curved, and in a half round before the machines; asphalt everywhere else. f: before the gates they go on to the walls; n: none, bands of grey stone instead; x: nothing at all.
  void field(Dig &d, float U, float V, float gate, const vec4 *pit, const HallPlan &plan) {
    const float w = V - .095f, u9 = U - .095f, y = .004f;  // it ends before the sills of the doors, which lie as high
    auto clear = [&](float a, float b, float v0, float v1) { return !pit || b < pit->x || a > pit->y || v1 < pit->z || v0 > pit->w; };
    if (look.has('Z'))  // rays from the round pier in the middle
      for (int j = 0; j < 14; j++) {
        const float t = TAU * (j + .5f) / 14, R = std::min(U, V) * .92f;
        const vec2 e{cosf(t), sinf(t)}, r{-e.y, e.x}, p = e * .55f, o = e * R;
        if (!clear(std::min(p.x, o.x) - .2f, std::max(p.x, o.x) + .2f, std::min(p.y, o.y) - .2f, std::max(p.y, o.y) + .2f)) continue;
        d.face({p.x - r.x * .05f, y, p.y - r.y * .05f}, {o.x - r.x * .17f, y, o.y - r.y * .17f}, {o.x + r.x * .17f, y, o.y + r.y * .17f}, {p.x + r.x * .05f, y, p.y + r.y * .05f}, {0, 1, 0}, S(0x5d6063, M_PLAIN, .35f));
      }
    if (look.has('x')) return;
    if (look.has('n')) {
      const Finish stone = tiles(TI_FLOOR, 0x7d7b77, .34f);
      const float u = std::min(U - 1.f, gate + 2.6f);
      if (clear(u, u + .62f, -w, w)) d.deck(u, u + .62f, -w, w, y, stone);
      if (clear(-U, U, -V * .42f - .62f, -V * .42f)) d.deck(-U, u, -V * .42f - .62f, -V * .42f, y, stone), d.deck(u + .62f, U, -V * .42f - .62f, -V * .42f, y, stone);
      return;
    }
    const Finish cream = tiles(TI_FLOOR, look.has('s') ? 0x8d8a83 : HF_CREAM, .28f);  // s: slabs of grey stone instead
    const bool broad = look.has('f');
    const float u0 = std::max(-U + .1f, gate - 1.25f), u1 = broad ? u9 : std::min(U - 1.f, gate + 1.75f);
    if (clear(u0 - .9f, u1 + .9f, -w, w)) {
      d.m.st = cream;
      const int n = 12;
      std::vector<uint32_t> a, b;
      for (int i = 0; i <= n; i++) {
        const float v = lerp(-w, w, (float)i / n), t = v / w, o = 1 - t * t, p = std::max(-u9, u0 - .8f * o), q = broad ? u1 : std::min(u9, u1 + .9f * o);
        a.push_back(d.m.vert({p, y, v}, {0, 1, 0}, {p, v})), b.push_back(d.m.vert({q, y, v}, {0, 1, 0}, {q, v}));
      }
      for (int i = 0; i < n; i++) d.m.tri(a[i], a[i + 1], b[i + 1]), d.m.tri(a[i], b[i + 1], b[i]);
    }
    for (auto &t : plan.thing) {
      if (t.wall < 0 || !strchr("oTm", t.what) || (broad && t.at > gate)) continue;
      const vec2 n = RoomGraph::outOf(t.wall) * -1.f;
      const float L = t.len * .5f + 1.0f, D = t.deep + 1.9f;
      auto P = [&](float along, float in) { return t.wall < 2 ? vec2{-n.x * (u9 - in), clampf(t.at + along, -w, w)} : vec2{clampf(t.at + along, -u9, u9), -n.y * (w - in)}; };
      const vec2 e = P(-L, 0), f = P(L, D);
      if (!clear(std::min(e.x, f.x), std::max(e.x, f.x), std::min(e.y, f.y), std::max(e.y, f.y))) continue;
      const int N = 10;
      std::vector<vec2> s;
      for (int i = 0; i <= N; i++) s.push_back(P(-L * cosf(PI * i / N), D * powf(std::max(0.f, sinf(PI * i / N)), .7f)));
      for (int i = 1; i < N; i++) d.face({s[0].x, y, s[0].y}, {s[i].x, y, s[i].y}, {s[i + 1].x, y, s[i + 1].y}, {s[i + 1].x, y, s[i + 1].y}, {0, 1, 0}, cream);
    }
  }
  void band(Dig &e, float a, float b, float y, float z, vec4 uv) {  // a lit strip in turquoise from a to b
    e.block({a, y, z - .10f}, {b, y + .31f, z}, S(0x2aa9b6, M_PLAIN, .4f), 32);
    const float w = std::min(b - a, .31f * 420 / 52);
    e.m.st = S(RoomArt::TURQUOISE, M_GLOW, .4f, .035f);
    if (b - a - w > .01f) e.m.bbox({a + w, y, z - .002f}, {b, y + .31f, z}, 1 | 2 | 4 | 8 | 16);
    e.sign({a + w * .5f, y + .155f, z}, w, .31f, {0, 0, 1}, uv, .055f);
  }
  void machine(Dig &e, float x, float z, int kind) {
    e.sign({x, .91f, z + .004f}, .94f, 1.70f, {0, 0, 1}, RoomArt::sale[look.has('p') && kind & 1 ? 2 : kind & 1], .03f);
    e.block({x - .34f, kind & 1 ? .24f : .50f, z}, {x + (kind & 1 ? .30f : .12f), kind & 1 ? .28f : .54f, z + .10f}, S(0xb9bdc0, M_METAL, .35f, 0, .6f));
  }
  bool thing(const RoomHallRow &h, int i, const HallPlan::Thing &t, Dig &e) {  // e: x along the wall to the right of who looks at it, z out of the wall; or its place on the floor. False: the plain piece will do
    const Finish steel = S(0xb4b8ba, M_METAL, .35f, 0, .6f), dark = S(0x2c2f33, M_METAL, .4f, 0, .4f), coal = S(0x3a3a3c, M_PLAIN, .4f), white = S(0xf0efea, M_PLAIN, .4f);
    switch (t.what) {
      case 'o': {  // the ticket office: dark below, a broad window over a steel ledge, white panels round it and a lit band on top; inside a desk, a screen and a clerk (see Riders)
        const float L = t.len * .5f, z0 = t.wall < 0 ? -.95f : 0, z1 = t.wall < 0 ? .95f : t.deep, top = 2.36f, y0 = .97f, y1 = 1.86f, X0 = -L + .42f, X1 = L - .18f;
        const Finish pale = S(0xdfe2e0, M_PLAIN, .6f), blue = S(0x34506e, M_PLAIN, .5f);
        e.block({-L, 0, z1 - .10f}, {L, y0 - .04f, z1}, coal, 4 | 8);
        e.block({-L, y1, z1 - .10f}, {L, top, z1}, white, 4);
        e.block({-L, y0 - .04f, z1 - .10f}, {X0, y1, z1}, white, 4 | 8), e.block({X1, y0 - .04f, z1 - .10f}, {L, y1, z1}, white, 4 | 8);
        e.sign({(-L + X0) * .5f, 1.42f, z1 + .004f}, X0 + L - .06f, .84f, {0, 0, 1}, RoomArt::dashes, .02f);
        band(e, -L, L, 1.93f, z1 + .035f, RoomArt::services);
        e.block({X0 - .02f, y0 - .04f, z1 - .34f}, {X1 + .02f, y0, z1 + .20f}, steel);
        for (float x : {X0, (X0 + X1) * .5f, X1}) e.block({x - .02f, y0, z1 - .07f}, {x + .02f, y1, z1 - .02f}, steel, 12);
        for (float s : {-1.f, 1.f}) e.block({s * L, 0, z0}, {s * (L - .07f), top, z1 - .10f}, white, 4 | 32);
        e.block({-L, top, z0}, {L, top + .04f, z1}, dark);
        if (t.wall < 0) {  // its back, towards the trains
          e.block({-L, 0, z0}, {L, top, z0 + .07f}, white, 4);
          e.along(-L, L, z0 - .004f, 0, .92f, -1, coal), e.block({-.64f, 1.0f, z0 - .03f}, {.64f, 2.28f, z0}, dark), e.sign({0, 1.64f, z0 - .036f}, 1.2f, 1.2f, {0, 0, -1}, MetroSigns::plan, .03f);
        }
        e.deck(-L + .07f, L - .07f, z0 + .07f, z1 - .10f, .01f, coal);
        e.along(-L + .07f, L - .07f, z0 + .075f, 0, top, 1, pale);
        for (float s : {-1.f, 1.f}) e.across(z0 + .07f, z1 - .10f, s * (L - .072f), 0, top, -s, pale);
        e.deck(-L + .07f, L - .07f, z0 + .07f, z1 - .10f, top - .01f, pale, -1);
        e.block({-L + .15f, .70f, z1 - .72f}, {L - .15f, .74f, z1 - .34f}, S(0x9a7a56, M_WOOD, .5f, 0, 1));
        e.block({-L * .45f - .26f, .84f, z1 - .52f}, {-L * .45f + .20f, 1.18f, z1 - .48f}, dark), e.block({-L * .45f - .05f, .74f, z1 - .52f}, {-L * .45f, .86f, z1 - .48f}, dark);
        e.m.st = S(0x9fd0ff, M_GLOW, .4f, .05f);
        e.m.bbox({-L * .45f - .23f, .87f, z1 - .526f}, {-L * .45f + .17f, 1.15f, z1 - .521f});
        Rng r(i * 31 + 7);
        e.block({-L + .2f, 1.02f, z0 + .08f}, {L - .2f, 1.05f, z0 + .34f}, blue);
        for (int j = 0; j < 9; j++) {  // folders on a shelf
          const float x = -L + .32f + (L * 2 - .64f) * j / 9;
          e.block({x, 1.05f, z0 + .1f}, {x + r.r(.05f, .16f), 1.05f + r.r(.2f, .33f), z0 + .3f}, S(Kit::hex(vec3{r.r(.2f, .7f), r.r(.2f, .6f), r.r(.2f, .5f)}), M_PLAIN, .6f), 4);
        }
        if (roomArtQuarter().z > 0) e.sign({L * .45f, 1.72f, z0 + .08f}, .56f, .59f, {0, 0, 1}, roomArtQuarter(), .02f);
        e.g.st = S(0xb8ccca, M_PANE, .1f, 0, .05f);
        e.g.bbox({X0, y0 + .10f, z1 - .05f}, {X1, y1, z1 - .04f}, 4 | 8 | 1 | 2);
        e.m.st = steel;
        e.m.cyl({(X0 + X1) * .5f + .42f, 1.36f, z1 - .055f}, {(X0 + X1) * .5f + .42f, 1.36f, z1 - .025f}, .07f, .07f, 10);  // where one speaks through
        e.m.st = S(0xffffff, M_GLOW, .4f, .13f);
        e.m.bbox({-L + .3f, top - .04f, -.1f}, {L - .3f, top - .02f, .1f}, 8);
        e.lamp({0, 1.95f, z1 - .9f}, NEON * .7f, 4);
        e.hard({-L, 0, z0}, {L, top, z1 + .1f}, SF_METAL);
        return true;
      }
      case 'T': {  // two machines and a call post between them in one wall
        const float D = .30f;
        e.block({-1.36f, 0, 0}, {1.36f, 1.90f, D}, white, 4);
        e.block({-1.365f, 0, 0}, {1.365f, .10f, D + .008f}, dark, 4);
        for (int s = 0; s < 2; s++) machine(e, s ? .80f : -.80f, D, s ^ t.kind);
        e.sign({0, 1.26f, D + .004f}, .32f, .80f, {0, 0, 1}, RoomArt::help, .03f);
        e.along(-.30f, .30f, D + .003f, .10f, .84f, 1, coal);
        band(e, -1.36f, 1.36f, 1.90f, D + .05f, RoomArt::tickets);
        e.hard({-1.36f, 0, 0}, {1.36f, 2.2f, D + .06f}, SF_METAL);
        return true;
      }
      case 'm':
        e.block({-.48f, 0, 0}, {.48f, 1.80f, .34f}, white, 4);
        machine(e, 0, .34f, i & 1);
        e.hard({-.48f, 0, 0}, {.48f, 1.80f, .36f}, SF_METAL);
        return true;
      case 'q':
        for (int s = 0; s < 2; s++) {
          const float x = s ? .66f : -.66f;
          e.block({x - .64f, .72f, 0}, {x + .64f, 2.06f, .035f}, dark);
          e.block({x - .64f, 2.06f, 0}, {x + .64f, 2.18f, .05f}, S(RoomArt::TURQUOISE, M_PLAIN, .4f));
          if (s) e.sign({x, 1.39f, .04f}, 1.18f, 1.25f, {0, 0, 1}, roomArtQuarter(), .05f);
          else e.sign({x, 1.39f, .04f}, 1.20f, 1.20f, {0, 0, 1}, MetroSigns::plan, .05f);
        }
        return true;
      case 'i':
        for (float x : {-.3f, .3f}) e.block({x - .012f, 1.8f, .03f}, {x + .012f, 2.65f, .054f}, steel, 12);
        e.block({-.64f, 1.06f, 0}, {.64f, 1.82f, .10f}, dark);
        e.sign({0, 1.44f, .104f}, 1.24f, .73f, {0, 0, 1}, RoomArt::screen, .22f);
        ownLines(e, {0, 1.44f, .107f}, 1.24f, .73f, {0, 0, 1});
        return true;
      case 'M': {  // plans side by side on sheets of silver, or on black where the beams are yellow
        const float L = t.len * .5f;
        const int n = t.kind ? 2 : 4;
        const bool ink = look.skirt.col.x < .05f;
        e.block({-L, .52f, 0}, {L, 2.30f, .05f}, ink ? S(0x1b1c1f, M_PLAIN, .3f) : S(0xb4babd, M_METAL, .30f, 0, .7f), 0);
        e.block({-L, 2.30f, 0}, {L, 2.40f, .13f}, steel);
        e.deck(-L + .05f, L - .05f, .05f, .12f, 2.298f, S(0xfff4e0, M_GLOW, .4f, .13f), -1);
        for (int j = 0; j < n; j++) {
          const float x = lerp(-L, L, (j + .5f) / n);
          e.block({x - .56f, .74f, .05f}, {x + .56f, 2.10f, .075f}, S(0xe9e9e4, M_PLAIN, .4f));
          e.sign({x, 1.42f, .08f}, 1.04f, j & 1 ? 1.10f : 1.04f, {0, 0, 1}, j & 1 ? roomArtQuarter() : MetroSigns::plan, .07f);
          if (j) e.block({lerp(-L, L, (float)j / n) - .006f, .52f, .05f}, {lerp(-L, L, (float)j / n) + .006f, 2.30f, .056f}, dark, 12);
        }
        return true;
      }
      case 'S': {  // black glass, shut
        const float L = t.len * .5f;
        e.block({-L, 0, 0}, {L, 2.36f, .16f}, S(0x141517, M_PLAIN, .22f), 4);
        e.sign({0, 1.20f, .165f}, L * 2 - .10f, 2.16f, {0, 0, 1}, RoomArt::shut[t.kind & 1], .035f);
        e.block({-L, 0, .16f}, {L, .09f, .185f}, steel);
        e.hard({-L, 0, 0}, {L, 2.36f, .19f}, SF_METAL);
        return true;
      }
      case 'U':
        e.block({-.44f, 0, 0}, {.44f, 1.96f, .38f}, S(0x4a2464, M_PLAIN, .35f), 4);
        e.sign({0, 1.08f, .385f}, .80f, 1.60f, {0, 0, 1}, RoomArt::money, .07f);
        e.hard({-.44f, 0, 0}, {.44f, 1.96f, .40f}, SF_METAL);
        return true;
      case 'O': {  // a round pier in plaster that opens like a cup under the beams
        const Finish pale_ = S(0xece8de, M_PLAIN, .5f);
        e.m.st = look.skirt, turned(e.m, {0, 0, 0}, {{.34f, 0}, {.34f, .20f}, {.31f, .22f}}, 16);
        e.m.st = pale_, turned(e.m, {0, 0, 0}, {{.31f, .22f}, {.30f, 1.60f}, {.33f, 1.95f}, {.43f, 2.25f}, {.62f, 2.48f}, {.98f, WALL}}, 16);
        e.m.st = look.frieze, turned(e.m, {0, 0, 0}, {{.32f, 1.48f}, {.325f, 1.49f}, {.325f, 1.57f}, {.32f, 1.58f}}, 16);
        e.hard({-.31f, 0, -.31f}, {.31f, 2.5f, .31f}, SF_CONCRETE);
        return true;
      }
      case 'r':  // blue above, the alarm and the extinguisher in red below
        e.both({-.19f, 0, 0}, {.19f, 1.70f, .32f}, S(0x1d3f8c, M_PLAIN, .35f), SF_METAL, true);
        e.sign({0, 1.26f, .324f}, .34f, .80f, {0, 0, 1}, RoomArt::help, .06f);
        e.block({-.18f, .10f, .30f}, {.18f, .80f, .328f}, S(0xc4202a, M_PLAIN, .35f));
        e.m.st = S(0xd8322e, M_PLAIN, .25f);
        e.m.cyl({0, .16f, .30f}, {0, .60f, .30f}, .075f, .075f, 10), e.m.cyl({0, .60f, .30f}, {0, .68f, .30f}, .03f, .025f, 8);
        return true;
      case 'd': {  // a square pier in white tile that carries the ceiling, with the bands of the walls round it
        const float P = .30f, top = WALL;
        if (look.has('K')) {  // in upright beige tile from top to bottom
          for (int j = 0; j < 4; j++) {
            const float s = j & 1 ? 1 : -1;
            auto side = [&](float o, float y0, float y1, const Finish &f) { j < 2 ? e.along(-o, o, s * o, y0, y1, s, f) : e.across(-o, o, s * o, y0, y1, s, f); };
            side(P + .012f, 0, .16f, look.skirt), side(P, .16f, top, tiles(TI_FLAT, 0xc9b48c, .16f));
            for (int i = 1; i < 6; i++) {
              const float x = lerp(-P, P, i / 6.f);
              j < 2 ? e.along(x - .004f, x + .004f, s * (P + .002f), .16f, top, s, S(0x7d6c4c, M_PLAIN, .8f)) : e.across(x - .004f, x + .004f, s * (P + .002f), .16f, top, s, S(0x7d6c4c, M_PLAIN, .8f));
            }
          }
          e.hard({-P, 0, -P}, {P, top, P}, SF_BRICK);
          return true;
        }
        for (int j = 0; j < 4; j++) {
          const float s = j & 1 ? 1 : -1;
          auto side = [&](float o, float y0, float y1, const Finish &f) { j < 2 ? e.along(-o, o, s * o, y0, y1, s, f) : e.across(-o, o, s * o, y0, y1, s, f); };
          side(P + .012f, 0, .16f, look.skirt), side(P, .16f, 1.98f, look.tile), side(P + .006f, 1.98f, 2.07f, look.frieze), side(P, 2.07f, top, look.tile);
        }
        e.hard({-P, 0, -P}, {P, top, P}, SF_BRICK);
        return true;
      }
      case 'b': {  // a stall that is shut: white folding doors
        e.block({-1.30f, 0, 0}, {1.30f, 2.26f, .16f}, S(0xe3e4e0, M_PLAIN, .5f), 4);
        for (float x : {-.63f, .63f}) e.sign({x, 1.06f, .165f}, 1.22f, 2.04f, {0, 0, 1}, RoomArt::grille, .01f);
        e.hard({-1.30f, 0, 0}, {1.30f, 2.26f, .18f}, SF_METAL);
        return true;
      }
      case 'j': {  // four lit faces: the lines and the quarter by turns
        e.both({-.36f, 0, -.36f}, {.36f, .30f, .36f}, coal, SF_METAL);
        e.block({-.34f, .30f, -.34f}, {.34f, 1.96f, .34f}, white, 4 | 8), e.block({-.38f, 1.96f, -.38f}, {.38f, 2.16f, .38f}, S(RoomArt::TURQUOISE, M_PLAIN, .4f));
        e.hard({-.34f, .30f, -.34f}, {.34f, 2.16f, .34f}, SF_METAL, true);
        for (int j = 0; j < 4; j++) {
          const vec3 n = j == 0 ? vec3{0, 0, 1} : j == 1 ? vec3{1, 0, 0} : j == 2 ? vec3{0, 0, -1} : vec3{-1, 0, 0};
          e.sign(n * .344f + vec3{0, 1.42f, 0}, .60f, .62f, n, j & 1 ? MetroSigns::plan : roomArtQuarter(), .12f);
          e.sign(n * .344f + vec3{0, .74f, 0}, .60f, .60f, n, RoomArt::dashes, .03f);
          e.sign(n * .384f + vec3{0, 2.06f, 0}, .50f, .075f, n, RoomSigns::name[group], .05f);
        }
        return true;
      }
      case 'y': {
        const Finish grey = S(0x8d9398, M_PLAIN, .5f), yellow = S(0xe8b51a, M_PLAIN, .5f), blue = S(0x2a5fae, M_PLAIN, .45f);
        e.block({-.50f, .12f, -.24f}, {.02f, .18f, .24f}, grey), e.block({-.50f, .18f, -.22f}, {-.22f, .92f, .22f}, yellow), e.block({-.20f, .18f, -.18f}, {.02f, .46f, .18f}, blue, 8);
        for (float x : {-.48f, 0.f})
          for (float z : {-.20f, .20f}) e.m.st = coal, e.m.cyl({x, .06f, z - .02f}, {x, .06f, z + .02f}, .06f, .06f, 7);
        for (float z : {-.22f, .22f}) e.block({-.52f, .92f, z - .012f}, {-.50f, 1.02f, z + .012f}, steel);
        e.block({-.53f, 1.0f, -.24f}, {-.50f, 1.03f, .24f}, steel);
        e.m.st = S(0xb08a52, M_WOOD, .6f), rod(e.m, {{-.08f, .20f, .06f}, {-.16f, 1.42f, .02f}}, .012f, .012f, 5);
        e.hard({-.53f, 0, -.24f}, {.02f, .95f, .24f}, SF_METAL, true);
        for (float s : {-1.f, 1.f}) {  // the folding sign
          const vec3 a{.40f + s * .13f, 0, .16f}, b{.40f + s * .13f, 0, -.16f}, up{-s * .115f, .60f, 0};
          for (float f : {-1.f, 1.f}) {
            const vec3 o = norm(vec3{s, .19f, 0}) * (f * s * .006f * s);
            e.m.st = S(0xffffff, M_SIGN, .7f);
            const bool turn = (f * s) > 0;
            const vec3 p = turn ? a : b, q = turn ? b : a;
            e.m.quadUV(p + o, q + o, q + o + up, p + o + up, RoomArt::wet);
          }
        }
        return true;
      }
      case 'v': {  // a case with old instruments under blue light
        const Finish brass = S(0xc9913c, M_METAL, .3f, 0, .85f);
        e.both({-.82f, 0, 0}, {.82f, .72f, .50f}, coal, SF_METAL);
        e.block({-.82f, 1.94f, 0}, {.82f, 2.10f, .50f}, coal);
        e.along(-.80f, .80f, .01f, .72f, 1.94f, 1, S(0x3f7fe0, M_GLOW, .5f, .045f));
        for (float x : {-.81f, .81f}) e.block({x - .015f, .72f, .47f}, {x + .015f, 1.94f, .50f}, steel, 12);
        e.g.st = S(0xb8ccca, M_PANE, .1f, 0, .05f);
        e.g.bbox({-.80f, .72f, .485f}, {.80f, 1.94f, .492f}, 4 | 8 | 1 | 2);
        e.hard({-.82f, .72f, 0}, {.82f, 2.10f, .50f}, SF_METAL);
        e.m.st = brass;
        for (int j = 0; j < 2; j++) {  // a globe of rings, and a balance
          std::vector<vec3> c;
          for (int a = 0; a <= 12; a++) c.push_back(vec3{-.42f, 1.12f, .25f} + vec3{cosf(TAU * a / 12) * .22f * (j ? .5f : 1.f), sinf(TAU * a / 12) * .22f, cosf(TAU * a / 12) * .22f * (j ? .8f : .0f)});
          rod(e.m, c, .012f, .012f, 5);
        }
        turned(e.m, {-.42f, .72f, .25f}, {{.12f, 0}, {.10f, .03f}, {.02f, .06f}, {.02f, .18f}}, 10);
        turned(e.m, {.36f, .72f, .25f}, {{.14f, 0}, {.12f, .03f}, {.025f, .06f}, {.018f, .52f}, {.03f, .56f}, {.0f, .60f}}, 10);
        rod(e.m, {{.12f, 1.22f, .25f}, {.36f, 1.27f, .25f}, {.60f, 1.24f, .25f}}, .010f, .010f, 5);
        for (float x : {.12f, .60f}) turned(e.m, {x, .96f, .25f}, {{.01f, 0}, {.09f, .03f}, {.085f, .035f}, {.0f, .26f}}, 8);
        e.lamp({0, 1.5f, .8f}, vec3{.35f, .6f, 1.5f}, 4.5f);
        return true;
      }
      case 'l': {  // somebody who walks, in tubes of coloured light
        auto neon = [&](unsigned c, const std::vector<vec3> &p) { e.m.st = S(c, M_GLOW, .4f, .12f), rod(e.m, p, .018f, .018f, 5); };
        const float z = .05f;
        std::vector<vec3> c;
        for (int a = 0; a <= 10; a++) c.push_back({.06f + cosf(TAU * a / 10) * .10f, 2.02f + sinf(TAU * a / 10) * .10f, z});
        neon(0xff5a3c, c);
        neon(0x4fb0ff, {{.02f, 1.90f, z}, {-.04f, 1.62f, z}, {-.02f, 1.34f, z}});
        neon(0xffd23c, {{0, 1.80f, z}, {.22f, 1.62f, z}, {.36f, 1.74f, z}}), neon(0xffd23c, {{0, 1.80f, z}, {-.24f, 1.60f, z}, {-.34f, 1.42f, z}});
        neon(0x58d878, {{-.02f, 1.34f, z}, {.20f, 1.12f, z}, {.18f, .84f, z}, {.32f, .82f, z}}), neon(0x58d878, {{-.02f, 1.34f, z}, {-.18f, 1.08f, z}, {-.40f, .92f, z}});
        e.lamp({0, 1.6f, .7f}, vec3{1.0f, .7f, .8f} * .6f, 3.5f);
        return true;
      }
      case 'e': {  // the doors of a lift
        e.block({-.82f, 0, 0}, {-.52f, 2.24f, .14f}, steel, 4), e.block({.52f, 0, 0}, {.82f, 2.24f, .14f}, steel, 4), e.block({-.52f, 2.08f, 0}, {.52f, 2.24f, .14f}, steel, 4);
        e.block({-.52f, 0, 0}, {-.004f, 2.08f, .05f}, S(0xc6cacc, M_METAL, .28f, 0, .8f), 4), e.block({.004f, 0, 0}, {.52f, 2.08f, .05f}, S(0xc6cacc, M_METAL, .28f, 0, .8f), 4);
        e.hard({-.82f, 0, 0}, {.82f, 2.24f, .14f}, SF_METAL);
        e.block({-.74f, 1.02f, .13f}, {-.60f, 1.30f, .155f}, dark);
        e.m.st = S(t.kind ? 0x40ff80 : 0xffb040, M_GLOW, .4f, .08f);
        e.m.bbox({-.70f, 1.14f, .155f}, {-.64f, 1.20f, .16f}), e.m.bbox({-.16f, 2.12f, .14f}, {.16f, 2.20f, .145f});
        e.sign({0, 2.40f, .02f}, 1.5f, .225f, {0, 0, 1}, RoomSigns::name[group], .05f);
        return true;
      }
      case 'h':  // a lamp on the wall that throws its light up
        e.m.st = S(0x8c9094, M_METAL, .4f, 0, .6f);
        turned(e.m, {0, 1.98f, .13f}, {{.02f, 0}, {.10f, .06f}, {.13f, .16f}, {.13f, .18f}}, 10);
        e.block({-.03f, 2.02f, 0}, {.03f, 2.08f, .10f}, dark);
        disc(e.m, {0, 2.155f, .13f}, .12f, 10, S(0xfff0d0, M_GLOW, .4f, .16f), 1);
        e.m.st = S(0xfff0d0, M_GLOW, .4f, .13f), turned(e.m, {0, 1.98f, .13f}, {{.112f, .085f}, {.134f, .165f}, {.136f, .184f}}, 10);
        return true;
      case 'z': {  // a ring of steel with a clear bag
        e.m.st = steel;
        std::vector<vec3> c;
        for (int a = 0; a <= 10; a++) c.push_back({cosf(TAU * a / 10) * .17f, .86f, .22f + sinf(TAU * a / 10) * .17f});
        rod(e.m, c, .012f, .012f, 5);
        e.block({-.02f, 0, .02f}, {.02f, .98f, .05f}, steel, 4);
        e.g.st = S(0xcfe6d2, M_PANE, .3f, 0, .22f);
        turned(e.g, {0, .22f, .22f}, {{.06f, 0}, {.15f, .10f}, {.16f, .64f}}, 10);
        e.hard({-.17f, 0, .03f}, {.17f, .88f, .39f}, SF_METAL, true);
        return true;
      }
      case 'c': {  // a fluted column of cast iron
        const Finish iron = S(look.row->beam, M_METAL, .5f, 0, .35f);
        e.block({-.24f, 0, -.24f}, {.24f, .16f, .24f}, iron, 4);
        e.m.st = iron;
        turned(e.m, {0, 0, 0}, {{.21f, .16f}, {.21f, .24f}, {.15f, .32f}, {.17f, .40f}, {.13f, .48f}}, 14);
        const int F = 12;
        uint32_t v = 0;
        for (int j = 0; j <= F * 2; j++) {  // the flutes
          const float a = TAU * j / (F * 2), r = j & 1 ? .112f : .135f;
          for (float y : {.46f, 2.18f}) {
            const uint32_t x = e.m.vert({cosf(a) * r * (y > 1 ? .9f : 1.f), y, sinf(a) * r * (y > 1 ? .9f : 1.f)}, {cosf(a), 0, sinf(a)}, {a * r, y});
            if (!j && y < 1) v = x;
          }
        }
        for (int j = 0; j < F * 2; j++) e.m.tri(v + j * 2, v + j * 2 + 3, v + j * 2 + 2), e.m.tri(v + j * 2, v + j * 2 + 1, v + j * 2 + 3);
        turned(e.m, {0, 0, 0}, {{.12f, 2.16f}, {.16f, 2.20f}, {.13f, 2.24f}, {.17f, 2.34f}, {.27f, 2.42f}}, 14);
        e.block({-.29f, 2.42f, -.29f}, {.29f, 2.52f, .29f}, iron);
        e.hard({-.22f, 0, -.22f}, {.22f, 2.5f, .22f}, SF_METAL);
        return true;
      }
      case 'R': {  // a thick round column in tile with a wide head under the corners of four domes
        const int F = 16;
        const float r = .42f;
        if (look.has('W')) {  // a squat drum with raised bands, a white head that opens into the vaults, blue light at its neck
          e.m.st = S(0x7b766f, M_STONE, .75f, 0, .15f);
          turned(e.m, {0, 0, 0}, {{.47f, 0}, {.47f, .16f}, {.43f, .18f}, {.43f, .72f}, {.46f, .74f}, {.46f, .82f}, {.43f, .84f}, {.43f, 1.42f}, {.46f, 1.44f}, {.46f, 1.52f}, {.43f, 1.54f}, {.43f, 1.92f}}, F);
          e.m.st = S(0x4a78ff, M_GLOW, .4f, .07f), turned(e.m, {0, 0, 0}, {{.44f, 1.92f}, {.46f, 1.97f}}, F);
          e.m.st = S(look.row->beam, M_PLAIN, .5f);
          turned(e.m, {0, 0, 0}, {{.45f, 1.97f}, {.50f, 2.10f}, {.66f, 2.24f}, {.92f, 2.35f}, {1.30f, 2.44f}}, F);
          e.hard({-.42f, 0, -.42f}, {.42f, 2.4f, .42f}, SF_CONCRETE);
          return true;
        }
        e.m.st = S(0xffffff, M_SIGN, .45f);
        const vec4 q = RoomArt::diamonds;
        for (int j = 0; j < F; j++) {  // the pattern goes four times round
          const float a = TAU * j / F, b = TAU * (j + 1) / F, u0 = lerp(q.x, q.z, (j % 4) / 4.f), u1 = lerp(q.x, q.z, (j % 4 + 1) / 4.f);
          const vec3 p[4] = {{cosf(b) * r, .22f, sinf(b) * r}, {cosf(a) * r, .22f, sinf(a) * r}, {cosf(a) * r, 1.94f, sinf(a) * r}, {cosf(b) * r, 1.94f, sinf(b) * r}};
          const vec3 n0{cosf(a), 0, sinf(a)}, n1{cosf(b), 0, sinf(b)};
          skin(e.m, {p[0], p[1], p[2], p[3]}, {n1, n0, n0, n1}, {{u1, q.y}, {u0, q.y}, {u0, q.w}, {u1, q.w}});
        }
        e.m.st = look.skirt;
        turned(e.m, {0, 0, 0}, {{.46f, 0}, {.46f, .20f}, {.42f, .22f}}, F);
        e.m.st = look.frieze;
        turned(e.m, {0, 0, 0}, {{.42f, 1.94f}, {.45f, 1.96f}, {.45f, 2.04f}, {.42f, 2.06f}}, F);
        e.m.st = tiles(TI_FLAT, 0xe6dcc4, .14f);
        turned(e.m, {0, 0, 0}, {{.42f, 2.06f}, {.50f, 2.16f}, {.66f, 2.28f}, {.90f, 2.38f}, {1.30f, 2.468f}}, F);
        e.hard({-.40f, 0, -.40f}, {.40f, 2.4f, .40f}, SF_BRICK);
        return true;
      }
      default: return false;
    }
  }
  // The screens tell of the lines 3, 3bis, 4 and 7bis. Where none of these calls, the discs of its own lines hang over those. c, w, h, to: of the picture, as in Dig::sign.
  void ownLines(Dig &e, vec3 c, float w, float h, vec3 to) {
    const std::vector<int> l = linesOf();
    for (int j : l)
      for (const char *n : {"3", "3bis", "4", "7bis"})
        if (!strcmp(RAIL_LINE[j].name, n)) return;
    const vec3 r = cross({0, 1, 0}, to);
    for (int j = 0; j < std::min(4, (int)l.size()); j++) e.sign(c + r * ((24 / 250.f - .5f) * w) + vec3{0, ((98 - j * 24) / 148.f - .5f) * h, 0}, .115f, .115f, to, MetroSigns::disc[l[j]], .20f);
  }
  // At the gates: what every lane is for, and two screens before them.
  void overGates(Dig &d, float u, const std::vector<float> &lane, float U, float V) {
    const Finish dark = S(0x202326, M_PLAIN, .4f), steel = S(0xb4b8ba, M_METAL, .35f, 0, .6f);
    if (look.has('X') && !lane.empty())
      for (size_t i = 0; i <= lane.size(); i++) {
        const float v = i ? lane[i - 1] + (lane.size() > 1 ? lane[1] - lane[0] : 1.2f) * .5f : lane[0] - (lane.size() > 1 ? lane[1] - lane[0] : 1.2f) * .5f;
        for (float s : {-1.f, 1.f}) {
          const vec3 c{u + s * .50f, 1.22f, v};
          d.block(c + vec3{-.03f, -.20f, -.03f}, c + vec3{.03f, -.12f, .03f}, steel, 12), d.block(c + vec3{-.035f, -.125f, -.125f}, c + vec3{.035f, .125f, .125f}, dark);
          d.sign(c + vec3{s * .039f, 0, 0}, .22f, .22f, {s, 0, 0}, ((i & 1) ^ (s < 0)) ? RoomArt::cross_ : RoomArt::go_, .32f);
        }
      }
    if (look.has('I') && U - u > 2.2f)
      for (float s : {-1.f, 1.f}) {
        const vec3 c{u + 1.7f, 2.40f, s * V * .60f};
        d.block(c + vec3{-.05f, -.27f, -.48f}, c + vec3{.05f, .27f, .48f}, dark);
        for (float z : {-.3f, .3f}) d.block(c + vec3{-.012f, .27f, z - .012f}, c + vec3{.012f, WALL - 2.40f, z + .012f}, steel, 12);
        d.sign(c + vec3{.054f, 0, 0}, .88f, .50f, {1, 0, 0}, RoomArt::screen, .22f), ownLines(d, c + vec3{.058f, 0, 0}, .88f, .50f, {1, 0, 0});
      }
  }
  vec4 roomArtQuarter() const { return RoomArt::quarter.empty() ? vec4{} : RoomArt::quarter[group]; }

  // ---- what stands round the stairs in the street ----
  // In the frame of the opening: u the way one comes up, from -A to A, v across, from -W to W; the railing stands outside that, T thick. Heights over the pavement at the upper step.
  static constexpr float A = 2.9f, W = 1.1f, T = .17f;
  template <class F> static void runs(const F &f) {  // the three sides: from, to, and which way is outside
    const float o = W + T * .5f, b = -A - T * .5f;
    f(vec3{A, 0, -o}, vec3{b, 0, -o}, vec3{0, 0, -1}), f(vec3{b, 0, -o}, vec3{b, 0, o}, vec3{-1, 0, 0}), f(vec3{b, 0, o}, vec3{A, 0, o}, vec3{0, 0, 1});
  }
  static void kerb(Dig &d, float low, float top, Finish f, float more = 0) {
    d.block({-A - T - more, low - .3f, -W - T - more}, {A, top, -W}, f, 4), d.block({-A - T - more, low - .3f, W}, {A, top, W + T + more}, f, 4), d.block({-A - T - more, low - .3f, -W}, {-A, top, W}, f, 4 | 16 | 32);
  }
  static void keep(Dig &d, float low, float top = 1.02f, int surf = SF_METAL) {  // nobody gets through
    d.hard({-A - T, low - .3f, -W - T}, {A, top, -W}, surf, true), d.hard({-A - T, low - .3f, W}, {A, top, W + T}, surf, true), d.hard({-A - T, low - .3f, -W}, {-A, top, W}, surf, true);
  }
  static void sheetOf(Dig &d, vec3 a, vec3 b, vec3 out, float y0, float y1, float off, vec4 uv, unsigned tint = 0xffffff) {  // cut-out ironwork from a to b, both sides of it
    d.m.st = S(tint, M_SIGN, .7f);
    const vec3 lo{0, y0, 0}, hi{0, y1, 0}, o = out * off;
    const bool turn = dot(cross(b - a, vec3{0, 1, 0}), out) < 0;
    const vec3 p = turn ? b : a, q = turn ? a : b;
    d.m.quadUV(p + o + lo, q + o + lo, q + o + hi, p + o + hi, uv), d.m.quadUV(q - o + lo, p - o + lo, p - o + hi, q - o + hi, uv);
  }
  void lineBoard(Dig &d, vec3 c, const std::vector<int> &l) {  // which lines one gets to, on both sides of a mast; c: the middle of its upper edge
    const int n = std::min(6, (int)l.size()), rows = (n + 1) / 2;
    d.block(c + vec3{-.052f, -.03f - .30f * rows, -.32f}, c + vec3{.052f, 0, .32f}, S(0xf4f4f0, M_PLAIN, .4f));
    for (float f : {-1.f, 1.f})
      for (int j = 0; j < n; j++) d.sign(c + vec3{f * .056f, -.165f - .30f * (j / 2), (n - (j & ~1) > 1 ? (j & 1 ? .15f : -.15f) * -f : 0)}, .27f, .27f, {f, 0, 0}, MetroSigns::disc[l[j]], .06f);
  }
  void globe(Dig &d, vec3 p, float y, float r) {
    d.m.st = S(0xfff3dc, M_GLOW, .4f, .13f);
    d.m.ball(p + vec3{0, y, 0}, {r, r, r}, 14, 9);
    k.lights.push_back({xform(d.m.X, p + vec3{0, y - .3f, 0}), vec3{1.5f, 1.3f, .95f}, 9, {0, 0, 0}, 0});
  }
  void column(Dig &d, vec3 p, float top, Finish iron) {  // a cast post on a stepped foot
    d.m.st = iron;
    turned(d.m, p, {{.17f, -.1f}, {.17f, .10f}, {.13f, .13f}, {.13f, .24f}, {.09f, .30f}, {.10f, .62f}, {.065f, .72f}, {.075f, .78f}, {.058f, .86f}, {.045f, top}}, 10);
    d.hard(p - vec3{.09f, .1f, .09f}, p + vec3{.09f, 2.4f, .09f}, SF_METAL, true);
  }
  void redMast(Dig &d, vec3 p, const std::vector<int> &l) {  // the post of the 1920s
    const Finish iron = S(0x2f4a3a, M_METAL, .45f, 0, .2f);
    column(d, p, 3.62f, iron);
    turned(d.m, p, {{.045f, 3.60f}, {.10f, 3.66f}, {.06f, 3.72f}, {.13f, 3.80f}}, 10);
    for (float s : {-1.f, 1.f}) sheetOf(d, p + vec3{s * .05f, 0, .72f}, p + vec3{s * .05f, 0, -.72f}, {s, 0, 0}, 2.74f, 3.46f, .004f, RoomArt::scrolls);
    globe(d, p, 4.0f, .22f);
    d.m.st = iron;
    turned(d.m, p, {{.05f, 4.20f}, {.03f, 4.24f}, {.0f, 4.34f}}, 6);
    lineBoard(d, p + vec3{0, 2.68f, 0}, l);
  }
  void ringMast(Dig &d, vec3 p, const std::vector<int> &l, bool teal = false) {  // the steel mast: an M in two rings that glows; teal: two dark tubes, the M turquoise
    const Finish steel = teal ? S(0x3d4447, M_METAL, .4f, 0, .5f) : S(0xb4babd, M_METAL, .35f, 0, .7f), glow = teal ? S(0x35c5d2, M_GLOW, .4f, .06f) : S(0xffd21c, M_GLOW, .4f, .07f);
    d.m.st = steel;
    if (teal)
      for (float z : {-.075f, .075f}) turned(d.m, p + vec3{0, 0, z}, {{.07f, -.05f}, {.07f, .03f}, {.034f, .05f}, {.032f, 3.42f}}, 8);
    else
      turned(d.m, p, {{.12f, -.05f}, {.12f, .03f}, {.05f, .05f}, {.045f, 3.42f}}, 10);
    d.hard(p - vec3{.07f, .1f, .07f}, p + vec3{.07f, 2.4f, .07f}, SF_METAL, true);
    const vec3 c = p + vec3{0, 4.05f, 0};
    for (float R : {.635f, .52f}) {
      std::vector<vec3> v;
      const int n = 22;
      for (int i = 0; i <= n; i++) v.push_back(c + vec3{0, cosf(TAU * i / n) * R, sinf(TAU * i / n) * R});
      d.m.st = steel, rod(d.m, v, .026f, .026f, 5);
    }
    for (int i = 0; i < 6; i++) d.m.cyl(c + vec3{0, cosf(TAU * i / 6) * .52f, sinf(TAU * i / 6) * .52f}, c + vec3{0, cosf(TAU * i / 6) * .635f, sinf(TAU * i / 6) * .635f}, .012f, .012f, 4, false);
    auto bar = [&](float z0, float y0, float z1, float y1) {
      const vec3 a = c + vec3{0, y0, z0}, b = c + vec3{0, y1, z1}, e = norm(b - a), s = cross(vec3{1, 0, 0}, e) * .055f, x{.05f, 0, 0};
      for (float w : {-1.f, 1.f}) d.face(a - s + x * w, b - s + x * w, b + s + x * w, a + s + x * w, {w, 0, 0}, glow), d.face(a + s * w - x, b + s * w - x, b + s * w + x, a + s * w + x, s * w, glow);
      for (float w : {-1.f, 1.f}) { const vec3 q = w < 0 ? a : b; d.face(q - s - x, q + s - x, q + s + x, q - s + x, e * w, glow); }
    };
    bar(-.24f, -.30f, -.24f, .32f), bar(.24f, -.30f, .24f, .32f), bar(-.20f, .30f, 0, -.04f), bar(.20f, .30f, 0, -.04f);
    k.lights.push_back({xform(d.m.X, c - vec3{0, .3f, 0}), teal ? vec3{.4f, 1.2f, 1.25f} : vec3{1.5f, 1.2f, .5f}, 7, {0, 0, 0}, 0});
    lineBoard(d, p + vec3{0, 3.34f, 0}, l);
  }
  void mapCase(Dig &d, unsigned frame_, vec4 plate, float up = 0) {  // on the railing behind the stairs: the name and its lines, the plan of the quarter, to be read from the pavement and from the stairs
    const float x = -A - T * .5f, y0 = .98f + up, y1 = 2.58f + up, w = .70f;
    const Finish f = S(frame_, M_METAL, .45f, 0, .25f);
    d.block({x - .06f, y0, -w}, {x + .06f, y1 - .30f, w}, f);
    d.block({x - .075f, y1 - .30f, -w - .02f}, {x + .075f, y1, w + .02f}, plate.z > 0 ? f : S(RoomSigns::BLUE, M_PLAIN, .4f));
    for (float s : {-1.f, 1.f}) d.block({x - .03f, .1f, s * (w - .10f) - .03f}, {x + .03f, y0, s * (w - .10f) + .03f}, f, 12);
    const std::vector<int> l = linesOf();
    const float D = std::min(.22f, .60f / std::max<size_t>(1, l.size())), W_ = w * 2 - .08f - (l.size() * D + .02f);
    for (float s : {-1.f, 1.f}) {
      const vec3 to{s, 0, 0}, r = cross({0, 1, 0}, to), c{x + s * .078f, y1 - .15f, 0};
      const vec4 n = plate.z > 0 ? plate : RoomSigns::name[group];
      const float a = plate.z > 0 ? 40.f / 330 : 60.f / 400, wide = std::min(W_, .24f / a);
      d.sign(c - r * (w - .04f - wide * .5f), wide, wide * a, to, n, .05f);
      for (size_t j = 0; j < l.size(); j++) d.sign(c + r * (w - .04f - D * (l.size() - j - .5f)), D * .92f, D * .92f, to, MetroSigns::disc[l[j]], .05f);
      if (const vec4 q = roomArtQuarter().z > 0 ? roomArtQuarter() : MetroSigns::plan; q.z > 0) d.sign({x + s * .064f, (y0 + y1 - .30f) * .5f, 0}, 1.18f, 1.22f, to, q, .07f);
    }
    d.hard({x - .06f, y0, -w}, {x + .06f, y1, w}, SF_METAL, true);
  }
  void rubble(Dig &d, float low, float s) {  // rough stones in three rows, none like the next
    static const unsigned C[] = {0x9d927c, 0xb0a48a, 0x8a806d, 0xa89a80, 0x7f7768};
    for (int j = 0; j < 3; j++) {
      const int n = 7 + (j & 1) * 2;
      float u = -A - T;
      for (int i = 0; i < n; i++) {
        const int q = i * 7 + j * 3;
        const float e = i == n - 1 ? A : lerp(-A - T, A, (i + 1 + (q % 5 - 2) * .11f) / n), y = .16f + j * .27f;
        d.block({u + .008f, j ? y : low - .3f, s * W}, {e - .008f, y + .262f + (j == 2 ? (q % 4) * .025f : 0), s * (W + T + (q % 3) * .018f)}, S(C[q % 5], M_STONE, .95f, 0, .35f), 4);
        u = e;
      }
    }
    d.block({-A - T, low - .3f, s * W}, {A - .02f, .93f, s * (W + T - .02f)}, S(0x6f6859, M_STONE, .95f), 4);  // the mortar behind them
  }
  void wave(Dig &d, Finish f) {  // on both long sides the railing swings out and in again, in the shape of an S; behind the stairs it is straight
    const Finish white = S(0xe4e2da, M_STONE, .8f, 0, .15f);
    const int n = 16;
    auto at = [&](float t, float s) { return vec3{lerp(-A - T * .5f, A, t), 0, s * (W + T * .5f + .11f * sinf(PI * t) * (1 + .9f * sinf(TAU * t)))}; };
    for (float s : {-1.f, 1.f}) {
      std::vector<vec3> top, foot;
      for (int i = 0; i <= n; i++) {
        const vec3 p = at((float)i / n, s);
        top.push_back(p + vec3{0, 1.03f, 0}), foot.push_back(p + vec3{0, .30f, 0});
        if (i == n) break;
        const vec3 q = at((i + 1.f) / n, s), w{0, 0, s * .10f}, y{0, .20f, 0}, z{p.x, 0, s * W}, r{q.x, 0, s * W}, g{0, -.35f, 0};
        d.face(z + y, r + y, q + w + y, p + w + y, {0, 1, 0}, white), d.face(p + w + g, q + w + g, q + w + y, p + w + y, {0, 0, s}, white);
        for (int j = 0; j < 3; j++) {
          const vec3 e = at((i + (j + .5f) / 3) / n, s);
          d.block(e + vec3{-.006f, .20f, -.02f}, e + vec3{.006f, 1.02f, .02f}, f, 12);
        }
      }
      d.m.st = f, rod(d.m, top, .028f, .028f, 6), rod(d.m, foot, .014f, .014f, 4);
    }
    const float u = -A - T * .5f;
    d.block({u - .02f, 1.0f, -W}, {u + .02f, 1.055f, W}, f), d.block({u - .015f, .28f, -W}, {u + .015f, .32f, W}, f, 4);
    for (int j = 1; j < 18; j++) d.block({u - .02f, .20f, lerp(-W, W, j / 18.f) - .006f}, {u + .02f, 1.0f, lerp(-W, W, j / 18.f) + .006f}, f, 12);
  }
  void lyre(Dig &d, Finish f, float r, const RoomMouthRow &q) {  // where the railing ends at the stairs it is bent outwards, but not out over a road
    d.m.st = f;
    for (float s : {-1.f, 1.f}) {
      if (const vec2 g = RoomGraph::world(q, A + .05f, s * (W + T * .5f + .40f)); paris().zone(g.x, g.y) == Paris::ROAD) continue;
      const float o = W + T * .5f;
      auto P = [&](float u, float y, float v) { return vec3{A + u, y, s * (o + v)}; };
      rod(d.m, {P(.0f, .10f, 0), P(.03f, .55f, .02f), P(.08f, .88f, .08f), P(.10f, 1.10f, .20f), P(.07f, 1.20f, .32f), P(.03f, 1.12f, .38f), P(.03f, 1.02f, .33f)}, r * 1.3f, r * .8f, 6);
      rod(d.m, {P(.0f, 1.0f, 0), P(.03f, .92f, .05f), P(.05f, .72f, .16f), P(.04f, .55f, .22f), P(.02f, .46f, .16f)}, r, r * .7f, 5);
    }
  }
  void bars(Dig &d, Finish f, const std::vector<vec2> &rails, float y0, float y1, float gap, float r, float post, float every, float without = 0, float tip = 0) {  // rails: height and thickness; without: the long side that has none; tip: every second bar ends there in the tip of a spear
    runs([&](vec3 a, vec3 b, vec3 out) {
      if (out.z * without > 0) return;
      const vec3 e = norm(b - a), n{-e.z, 0, e.x};
      const float L = len(b - a);
      for (vec2 q : rails) {
        const vec3 h = vec3{0, q.y, 0} + n * q.y, c0 = a + vec3{0, q.x, 0}, c1 = b + vec3{0, q.x, 0};
        d.block(c0 - h, c1 + h, f, 4);
      }
      const int c = (int)(L / gap), p = std::max(1, (int)roundf(L / every));
      d.m.st = f;
      for (int j = 1; j < c; j++) {
        const vec3 q = a + e * (L * j / c);
        const bool cut = tip > 0 && j & 1;
        d.m.cyl(q + vec3{0, y0, 0}, q + vec3{0, cut ? tip : y1, 0}, r, r, 4, false);
        if (cut) d.m.cyl(q + vec3{0, tip, 0}, q + vec3{0, tip + .045f, 0}, r, r * 2.3f, 4, false), d.m.cyl(q + vec3{0, tip + .045f, 0}, q + vec3{0, tip + .15f, 0}, r * 2.3f, 0, 4, false);
      }
      for (int j = 0; j <= p; j++) {
        const vec3 q = a + e * (L * j / p);
        d.block(q + vec3{-post, y0 - .1f, -post}, q + vec3{post, rails.back().x + rails.back().y + .02f, post}, f, 4);
      }
    });
  }
  void guimard(Dig &d, float low, uint32_t more, vec4 sign_, vec4 plate, float wide) {
    const unsigned g = more & MF_PALE ? 0x5a8c7c : 0x40705a;
    const Finish iron = S(g, M_METAL, .5f, 0, .2f), stone = S(0xb3aca0, M_STONE, .8f, 0, .3f);
    kerb(d, low, .14f, stone), keep(d, low);
    runs([&](vec3 a, vec3 b, vec3 out) {
      const vec3 e = norm(b - a);
      const float L = len(b - a);
      const int c = std::max(2, (int)roundf(L / 1.17f));
      for (int j = 0; j <= c; j++) {
        const vec3 q = a + e * (L * j / c);
        if (j && !(out.z > 0 && j == c)) {
          d.m.st = iron;
          turned(d.m, q, {{.075f, .12f}, {.05f, .20f}, {.034f, .48f}, {.036f, .90f}, {.055f, 1.02f}, {.045f, 1.10f}, {.0f, 1.15f}}, 7);
        }
        if (j == c) break;
        const vec3 p = q + e * .02f, r = q + e * (L / c - .02f), m_ = (p + r) * .5f;
        sheetOf(d, p, r, out, .15f, 1.03f, .014f, RoomArt::guimard);
        d.m.st = iron;
        for (float s : {-1.f, 1.f}) d.m.ball(m_ + vec3{0, .86f, 0} + out * (s * .03f), out.x < 0 ? vec3{.03f, .085f, .13f} : vec3{.13f, .085f, .03f}, 8, 4);
      }
      d.m.st = iron;
      rod(d.m, {a + vec3{0, 1.03f, 0}, b + vec3{0, 1.03f, 0}}, .032f, .032f, 7);
    });
    for (float s : {-1.f, 1.f}) {
      const float o = W + T * .5f;
      auto P = [&](float u, float y, float in) { return vec3{A + u, y, s * (o - in)}; };
      d.m.st = iron;
      if (!(more & MF_ARCH)) {  // two tall posts and nothing else
        turned(d.m, P(0, 0, 0), {{.15f, .02f}, {.13f, .22f}, {.075f, .42f}, {.055f, .95f}, {.075f, 1.30f}, {.115f, 1.48f}, {.10f, 1.62f}, {.05f, 1.72f}, {.0f, 1.76f}}, 10);
        rod(d.m, {P(0, .5f, 0), P(.06f, .8f, -.05f), P(.07f, 1.15f, -.04f), P(0, 1.42f, 0)}, .03f, .02f, 5);
        d.hard(P(0, -.1f, 0) - vec3{.09f, 0, .09f}, P(0, 1.7f, 0) + vec3{.09f, 0, .09f}, SF_METAL, true);
        continue;
      }
      turned(d.m, P(0, 0, 0), {{.16f, .02f}, {.14f, .20f}, {.09f, .36f}, {.075f, .55f}}, 10);
      rod(d.m, {P(0, .45f, 0), P(.0f, 1.0f, -.02f), P(.01f, 1.8f, -.10f), P(.02f, 2.6f, -.14f), P(.01f, 3.2f, -.08f), P(-.01f, 3.62f, .08f), P(-.02f, 3.88f, .30f), P(.02f, 3.90f, .50f), P(.08f, 3.76f, .62f)}, .072f, .036f, 8);
      rod(d.m, {P(.01f, 2.0f, -.11f), P(.06f, 2.35f, -.02f), P(.05f, 2.62f, .02f), P(.03f, 2.86f, .10f)}, .030f, .022f, 5);  // holds the sign
      rod(d.m, {P(.01f, 3.15f, -.09f), P(.08f, 3.45f, -.12f), P(.10f, 3.72f, .02f), P(.12f, 3.80f, .24f)}, .032f, .008f, 5);  // a leaf
      for (float y : {1.1f, 2.62f}) d.m.ball(P(.01f, y, y < 2 ? -.03f : -.14f), {.095f, .13f, .095f}, 8, 5);
      turned(d.m, P(.09f, 3.66f, .64f), {{.02f, .16f}, {.10f, .08f}, {.115f, .0f}}, 9);
      d.m.st = S(0xff5a14, M_GLOW, .35f, .15f);
      turned(d.m, P(.09f, 3.36f, .64f), {{.0f, .0f}, {.05f, .02f}, {.10f, .13f}, {.115f, .24f}, {.10f, .32f}}, 10);
      d.hard(P(0, -.1f, 0) - vec3{.09f, 0, .09f}, P(0, 3, 0) + vec3{.09f, 0, .09f}, SF_METAL, true);
      k.lights.push_back({xform(d.m.X, P(.2f, 3.2f, .6f)), vec3{1.7f, .75f, .26f}, 8, {0, 0, 0}, 0});
    }
    if (more & MF_ARCH) {
      const float h = .43f, y = 2.86f;
      for (float s : {-1.f, 1.f}) sheetOf(d, {A + .02f + s * .02f, 0, -wide * .5f}, {A + .02f + s * .02f, 0, wide * .5f}, {s, 0, 0}, y - h * .5f, y + h * .5f, .004f, sign_);
      d.m.st = iron;
      const float o = W + T * .5f + .10f;
      rod(d.m, {{A + .02f, y + .10f, -o}, {A + .02f, y + .27f, -wide * .3f}, {A + .02f, y + .27f, wide * .3f}, {A + .02f, y + .10f, o}}, .022f, .022f, 5);
    }
    mapCase(d, more & MF_PALE ? 0x3f7a68 : 0x2f6a4c, plate);
  }
  void balustrade(Dig &d, float low, uint32_t more) {
    const Finish stone = S(0xcfc5b0, M_STONE, .8f, 0, .25f), cap = more & MF_DARK ? S(0x4d5052, M_METAL, .45f, 0, .3f) : S(0xdcd3c0, M_STONE, .75f, 0, .25f);
    keep(d, low, 1.02f, SF_CONCRETE), kerb(d, low, .20f, stone, .04f);
    runs([&](vec3 a, vec3 b, vec3 out) {
      const vec3 e = norm(b - a);
      const float L = len(b - a);
      d.block(a + vec3{0, .86f, 0} - out * (T * .5f + .03f) - (out.x < 0 ? e * .1f : vec3{0, 0, 0}), b + vec3{0, .98f, 0} + out * (T * .5f + .05f) + (out.x < 0 ? e * .1f : vec3{0, 0, 0}), cap);
      if (more & MF_SLAB) {  // closed and smooth, on a dark foot
        d.block(a + vec3{0, .10f, 0} - out * (T * .5f), b + vec3{0, .86f, 0} + out * (T * .5f), stone, 4 | 8);
        d.block(a + vec3{0, .02f, 0} - out * (T * .5f), b + vec3{0, .11f, 0} + out * (T * .5f + .055f), S(0x4b4741, M_STONE, .7f), 8);
        const int c = std::max(1, (int)roundf(L / 1.45f));
        for (int j = 1; j < c; j++) d.block(a + e * (L * j / c - .006f) + vec3{0, .12f, 0} + out * (T * .5f), a + e * (L * j / c + .006f) + vec3{0, .86f, 0} + out * (T * .5f + .003f), S(0x8f8672, M_STONE, .8f), 12);  // the joints
        if (more & MF_LINE)
          for (float s : {-1.f, 1.f}) {
            const vec3 p = a + vec3{0, .815f, 0} + out * (s * (T * .5f + .012f)), q = b + vec3{0, .85f, 0} + out * (s * (T * .5f + .012f));
            d.block(p - vec3{fabsf(out.x), 0, fabsf(out.z)} * .008f, q + vec3{fabsf(out.x), 0, fabsf(out.z)} * .008f, S(0xfff4e0, M_GLOW, .4f, .14f));
          }
        return;
      }
      if (more & MF_BAND) {  // closed, with panels
        d.block(a + vec3{0, .20f, 0} - out * (T * .5f), b + vec3{0, .86f, 0} + out * (T * .5f - .03f), stone, 4 | 8);
        const int c = (int)roundf(L / 1.0f);
        for (int j = 0; j < c; j++) d.block(a + e * (L * (j + .12f) / c) + vec3{0, .32f, 0} + out * (T * .5f - .03f), a + e * (L * (j + .88f) / c) + vec3{0, .76f, 0} + out * (T * .5f), cap);
      } else {
        const int c = (int)(L / .28f);
        d.m.st = stone;
        for (int j = 0; j < c; j++) turned(d.m, a + e * (L * (j + .5f) / c), {{.05f, .20f}, {.075f, .42f}, {.035f, .66f}, {.06f, .86f}}, 6);
      }
      const int p = std::max(1, (int)roundf(L / 1.95f));
      for (int j = 0; j <= p; j++) {
        const vec3 q = a + e * (L * j / p);
        if (more & MF_ROUND) {
          d.m.st = cap;
          turned(d.m, q, {{.17f, -.05f}, {.17f, .24f}, {.14f, .26f}, {.14f, .94f}, {.18f, .98f}, {.18f, 1.06f}, {.10f, 1.14f}, {.0f, 1.17f}}, 12);
        } else
          d.block(q + vec3{-.15f, low - .2f, -.15f}, q + vec3{.15f, 1.06f, .15f}, stone, 4), d.block(q + vec3{-.18f, 1.06f, -.18f}, q + vec3{.18f, 1.13f, .18f}, cap);
      }
    });
    if (more & MF_BAND) {  // white, with round lamps, behind and over the stairs
      d.block({-A, .30f, -W}, {-A + .04f, .80f, W}, S(0xf1efe8, M_PLAIN, .4f), 1);
      for (int j = 0; j < 5; j++) {
        d.m.st = S(0xfff3dc, M_GLOW, .4f, .13f);
        const vec3 c{-A + .045f, .55f, (j - 2) * .42f};
        for (int i = 1; i < 11; i++) {
          auto q = [&](int n) { return c + vec3{0, cosf(TAU * n / 12) * .13f, sinf(TAU * n / 12) * .13f}; };
          d.face(q(0), q(i), q(i + 1), q(0), {1, 0, 0}, d.m.st);
        }
      }
    }
    if (more & MF_SLAB)
      for (float s : {-1.f, 1.f}) d.block({A - .34f, low - .2f, s * W}, {A + .01f, 1.0f, s * (W + T + .02f)}, cap, 4 | 8), d.block({A - .37f, .98f, s * (W - .02f)}, {A + .04f, 1.06f, s * (W + T + .05f)}, cap);
    if (more & MF_LANTERN) {
      const Finish iron = S(0x1f2123, M_METAL, .45f, 0, .25f);
      const float o = W + T * .5f, y0 = more & MF_SLAB ? .98f : 1.13f;
      for (float s : {-1.f, 1.f}) {
        const vec3 p{-A - T * .5f, y0, s * o};
        d.block(p + vec3{-.10f, 0, -.10f}, p + vec3{.10f, .05f, .10f}, iron), d.block(p + vec3{-.13f, .42f, -.13f}, p + vec3{.13f, .46f, .13f}, iron);
        d.block(p + vec3{-.085f, .05f, -.085f}, p + vec3{.085f, .42f, .085f}, S(0xffdfa6, M_GLOW, .4f, .15f), 12);
        for (int j = 0; j < 4; j++) d.block(p + vec3{(j & 1 ? .09f : -.11f), .05f, (j & 2 ? .09f : -.11f)}, p + vec3{(j & 1 ? .11f : -.09f), .42f, (j & 2 ? .11f : -.09f)}, iron, 12);
        d.m.st = iron;
        turned(d.m, p, {{.12f, .46f}, {.05f, .56f}, {.0f, .62f}}, 4);
        std::vector<vec3> l;  // the rail to hold on to turns back on itself at the top of the stairs
        for (int j = 0; j <= 7; j++) l.push_back({A + .10f + sinf(PI * j / 7) * .17f, .60f + cosf(PI * j / 7) * .17f, s * (W - .09f)});
        l.insert(l.begin(), {A - .75f, .77f, s * (W - .09f)}), l.push_back({A - .40f, .43f, s * (W - .09f)});
        rod(d.m, l, .020f, .020f, 6);
        d.m.cyl({A + .10f, .0f, s * (W - .09f)}, {A + .10f, .43f, s * (W - .09f)}, .018f, .018f, 6, false);
        if (!(more & MF_ROUND)) d.sign({A + .014f, .72f, s * (W + T * .5f + .01f)}, .19f, .060f, {1, 0, 0}, RoomArt::carved, .01f);
        else d.block({-A - T - .05f, .30f, s * W - .02f}, {-A - T - .02f, .80f, s * W + .02f}, cap);
      }
      d.sign({-A - T * .5f - .13f, .56f, 0}, 1.2f, .37f, {-1, 0, 0}, RoomArt::carved, .01f);
      d.lamp({-A + .3f, 1.5f, 0}, vec3{1.35f, 1.1f, .7f}, 6);
    }
    if (more & MF_LAMP) {  // a cast lamp post with three globes at the head of the stairs
      const vec3 p{-A - T * .5f, .98f, 0};
      const Finish iron = S(0x2b3b33, M_METAL, .45f, 0, .3f);
      d.m.st = iron;
      turned(d.m, p, {{.16f, 0}, {.14f, .12f}, {.08f, .22f}, {.10f, .5f}, {.06f, .62f}, {.045f, 2.3f}, {.08f, 2.36f}, {.04f, 2.44f}}, 10);
      for (float s : {-1.f, 1.f}) rod(d.m, {p + vec3{0, 2.1f, 0}, p + vec3{0, 2.02f, s * .22f}, p + vec3{0, 2.16f, s * .42f}, p + vec3{0, 2.34f, s * .42f}}, .024f, .020f, 5);
      globe(d, p, 2.66f, .19f);
      d.m.st = S(0xfff3dc, M_GLOW, .4f, .13f);
      for (float s : {-1.f, 1.f}) d.m.ball(p + vec3{0, 2.50f, s * .42f}, {.16f, .16f, .16f}, 12, 8);
    }
  }
  // Two crowns of glass beads, one in the colours of the day and one in those of the night, on posts like strings of silver pearls.
  void beads(Dig &d, float low) {
    const Finish silver = S(0xc6cacd, M_METAL, .28f, 0, .75f);
    kerb(d, low, .11f, S(0xb3aca0, M_STONE, .8f, 0, .3f)), keep(d, low);
    runs([&](vec3 a, vec3 b, vec3 out) {
      const vec3 e = norm(b - a);
      const float L = len(b - a);
      const int c = std::max(2, (int)roundf(L / .98f));
      for (int j = 0; j < c; j++) sheetOf(d, a + e * (L * j / c), a + e * (L * (j + 1) / c), out, .13f, .99f, .012f, RoomArt::rings);
      d.m.st = silver, rod(d.m, {a + vec3{0, 1.01f, 0}, b + vec3{0, 1.01f, 0}}, .030f, .030f, 6);
    });
    const float o = W + T * .5f, top = 2.52f;
    static const unsigned DAY[] = {0xd22c1c, 0xf08a22, 0xf4c430, 0xe04a54, 0xc01c34, 0xf6e08a}, NIGHT[] = {0x2446b4, 0x3a8cd8, 0x7446bc, 0x4cb4c4, 0x8e70d8, 0xb8dcf0};
    auto bead = [&](vec3 p, float r, unsigned c, bool shut = false) { d.m.st = S(c, M_GLOW, .15f, .030f), orb(d.m, p, {r, r, r}, r < .07f ? 5 : 6, r < .07f ? 2 : 3, shut); };  // nobody looks down on the crowns: theirs stay open at the top
    for (int j = 0; j < 3; j++)
      for (float s : {-1.f, 1.f}) {
        const vec3 p{A - j * A, 0, s * o};
        std::vector<vec2> q{{.13f, -.05f}, {.13f, .10f}};
        for (int i = 0; i < 9; i++) q.push_back({.038f, .14f + i * .262f}), q.push_back({.078f, .205f + i * .262f}), q.push_back({.078f, .275f + i * .262f});
        q.push_back({.035f, top});
        d.m.st = silver, turned(d.m, p, q, 6);
        d.hard(p - vec3{.08f, .1f, .08f}, p + vec3{.08f, 2.4f, .08f}, SF_METAL, true);
        bead(p + vec3{0, 1.10f, 0}, .115f, j > 1 || (j == 1 && s > 0) ? NIGHT[j] : DAY[j + (s > 0)], true);
      }
    for (int q = 0; q < 2; q++) {
      const unsigned *C = q ? NIGHT : DAY;
      const vec3 c{q ? -A * .5f : A * .5f, top, 0};
      const float high = q ? 1.12f : 1.36f;
      // square at its foot, round higher up: t round it, k how far up from the ring to the top
      auto at = [&](float t, float k) {
        const vec2 e{cosf(t), sinf(t)};
        const float w = (1 + .10f * sinf(PI * std::min(1.f, k * 2.2f))) * sqrtf(std::max(0.f, 1 - k * k)), m = powf(std::max(fabsf(e.x), fabsf(e.y)), -.86f * (1 - k) * (1 - k));
        return c + vec3{e.x * A * .5f * w * m, high * k, e.y * o * w * m};
      };
      const int n = 8;
      std::vector<vec3> ring;
      for (int j = 0; j <= n * 2; j++) ring.push_back(at(TAU * j / (n * 2), 0));
      d.m.st = silver, rod(d.m, ring, .036f, .036f, 4);
      for (int j = 0; j < n; j++) {
        const float t = TAU * j / n;
        std::vector<vec3> r;
        for (float k : {0.f, .22f, .45f, .68f, .86f, .985f}) r.push_back(at(t, k));
        d.m.st = silver, rod(d.m, r, .021f, .015f, 3);
        for (int i = 0; i < 4; i++) bead(at(t, .13f + i * .235f), .105f - i * .011f, C[(j * 2 + i) % 6]);
        bead(at(t + PI / n, 0) + vec3{0, .05f, 0}, .10f, C[(j + 3) % 6]);
      }
      for (float k : {.42f}) {  // a second ring half way up, with small ones on it
        std::vector<vec3> r;
        for (int j = 0; j <= n * 2; j++) r.push_back(at(TAU * j / (n * 2), k));
        d.m.st = silver, rod(d.m, r, .016f, .016f, 3);
        for (int j = 0; j < n; j++) bead(at(TAU * (j + .5f) / n, k), .066f, C[(j + 1) % 6]);
      }
      d.m.st = silver, turned(d.m, c + vec3{0, high - .06f, 0}, {{.10f, 0}, {.12f, .05f}, {.03f, .10f}, {.02f, .34f}}, 8);
      bead(c + vec3{0, high + .36f, 0}, .13f, C[q ? 1 : 0]);
      d.lamp(c + vec3{0, .15f, 0}, q ? vec3{.55f, .7f, 1.5f} : vec3{1.6f, .95f, .45f}, 6);
    }
    for (float s : {-1.f, 1.f}) sheetOf(d, {A + .02f + s * .02f, 0, -1.08f}, {A + .02f + s * .02f, 0, 1.08f}, {s, 0, 0}, 2.30f, 2.68f, .004f, RoomArt::silverSign);
    mapCase(d, 0x8f9598, {});
  }
  // Stalks of cast iron carry a roof of frosted glass that rises to its rim and ends over the pavement as an open fan.
  void shelter(Dig &d, float low) {
    guimard(d, low, 0, {}, RoomArt::yellow[group], 0);
    const Finish iron = S(0x40705a, M_METAL, .5f, 0, .2f), glass = S(0xd5dfcf, M_PLAIN, .35f, .012f);
    const float o = W + T * .5f, R_ = 1.86f, u0 = -A - .42f;
    auto y = [](float r) { return 2.62f + .46f * powf(r, 1.7f); };  // r: share of the way from its spine to the rim
    for (float u : {A, .1f, -A})
      for (float s : {-1.f, 1.f}) {
        auto P = [&](float a, float h, float v) { return vec3{u + a, h, s * (o + v)}; };
        d.m.st = iron;
        rod(d.m, {P(0, .3f, 0), P(0, 1.2f, .02f), P(.01f, 1.9f, .0f), P(0, 2.35f, .10f), P(0, y((o + .46f) / R_) - .03f, .46f)}, .062f, .036f, 7);
        rod(d.m, {P(0, 1.95f, .0f), P(0, 2.3f, -.20f), P(0, y((o - .55f) / R_) - .02f, -.55f)}, .034f, .022f, 5);
        for (float g : {-1.f, 1.f}) rod(d.m, {P(0, 2.0f, .02f), P(g * .22f, 2.32f, .06f), P(g * .62f, y((o + .1f) / R_) - .02f, .10f)}, .026f, .014f, 5);
        d.m.ball(P(0, 1.95f, .0f), {.085f, .11f, .085f}, 8, 5);
        d.hard(P(0, -.1f, 0) - vec3{.07f, 0, .07f}, P(0, 2.4f, 0) + vec3{.07f, 0, .07f}, SF_METAL, true);
      }
    auto pane = [&](vec3 a, vec3 b, vec3 c, vec3 e) { d.face(a, b, c, e, {0, 1, 0}, glass), d.face(a, b, c, e, {0, -1, 0}, glass); };
    static const float K[] = {0, .42f, .74f, 1};
    const int n = 6, f = 10;
    for (int j = 0; j < n; j++) {
      const float a = lerp(u0, A, (float)j / n), b = lerp(u0, A, (j + 1.f) / n);
      for (float s : {-1.f, 1.f})
        for (int i = 0; i < 3; i++) pane({a, y(K[i]), s * K[i] * R_}, {b, y(K[i]), s * K[i] * R_}, {b, y(K[i + 1]), s * K[i + 1] * R_}, {a, y(K[i + 1]), s * K[i + 1] * R_});
    }
    auto fan = [&](float t, float k) { return vec3{A + sinf(t) * k * R_, y(k), -cosf(t) * k * R_}; };
    for (int j = 0; j < f; j++)
      for (int i = 0; i < 3; i++) pane(fan(PI * j / f, K[i]), fan(PI * (j + 1) / f, K[i]), fan(PI * (j + 1) / f, K[i + 1]), fan(PI * j / f, K[i + 1]));
    d.m.st = iron;
    for (int j = 0; j <= n; j++) {
      const float a = lerp(u0, A, (float)j / n);
      std::vector<vec3> r;
      for (int i = -3; i <= 3; i++) r.push_back({a, y(K[abs(i)]) - .012f, (i < 0 ? -1.f : 1.f) * K[abs(i)] * R_});
      rod(d.m, r, .022f, .022f, 4);
    }
    for (int j = 1; j < f; j++) rod(d.m, {fan(PI * j / f, .04f), fan(PI * j / f, K[1]), fan(PI * j / f, K[2]), fan(PI * j / f, 1)}, .026f, .016f, 4);
    std::vector<vec3> rim{{u0, y(1), -R_}};
    for (int j = 0; j <= f; j++) rim.push_back(fan(PI * j / f, 1) + vec3{0, (j & 1) ? .045f : 0, 0});  // its edge goes up and down like that of a leaf
    rim.push_back({u0, y(1), R_});
    rod(d.m, rim, .034f, .034f, 6), rod(d.m, {{u0, y(0) - .02f, 0}, {A, y(0) - .02f, 0}}, .05f, .05f, 6);
    d.hard({u0, y(0), -R_}, {A + R_ * .8f, y(0) + .12f, R_}, SF_METAL);
    for (float s : {-1.f, 1.f}) sheetOf(d, {A + .10f + s * .02f, 0, -1.02f}, {A + .10f + s * .02f, 0, 1.02f}, {s, 0, 0}, 2.16f, 2.55f, .004f, RoomArt::metropolitain);
    for (int j = 0; j < 2; j++) disc(d.m, {j ? 1.5f : -1.5f, y(0) - .075f, 0}, .13f, 9, S(0xfff0d0, M_GLOW, .4f, .15f));
    d.lamp({1.0f, 2.35f, 0}, vec3{1.4f, 1.2f, .85f}, 7);
  }
  static void ribbed(Dig &d, vec3 a, vec3 b, float y0, float y1, vec3 out) {  // a pane whose both faces are pressed into upright ribs, so that the light breaks on it
    const Finish light = S(0xb7cbc4, M_PLAIN, .20f, .008f), deep = S(0x9ab3aa, M_PLAIN, .24f, .005f);
    const vec3 e = norm(b - a), lo{0, y0, 0}, hi{0, y1, 0};
    const float L = len(b - a);
    const int n = std::max(2, (int)roundf(L / .09f));
    for (int j = 0; j < n * 2; j++) {
      const vec3 p = a + e * (L * j / (n * 2)), q = a + e * (L * (j + 1) / (n * 2));
      for (float w : {-1.f, 1.f}) {
        const vec3 f = p + out * (w * (j & 1 ? .020f : .006f)), g = q + out * (w * (j & 1 ? .006f : .020f));
        d.face(f + lo, g + lo, g + hi, f + hi, norm(out * w + e * (j & 1 ? .32f : -.32f)), j & 1 ? deep : light);
      }
    }
  }
  void clear(Dig &d, vec3 a, vec3 b, float y0, float y1) {  // a pane one sees through, with the green edge thick glass has
    MB g(&k.glass);
    g.X = d.m.X, g.st = S(0xc4d8d4, M_PANE, .08f, 0, .05f);
    const vec3 lo{0, y0, 0}, hi{0, y1, 0};
    g.quad(a + lo, b + lo, b + hi, a + hi), g.quad(b + lo, a + lo, a + hi, b + hi);
    d.m.st = S(0x7fae9f, M_PLAIN, .2f), rod(d.m, {a + hi, b + hi}, .007f, .007f, 4);
  }
  void glassRail(Dig &d, float low, uint32_t more, float s) {  // s: the side of the road  // frosted panes between posts of steel
    const Finish steel = S(0xb2b8ba, M_METAL, .34f, 0, .7f);
    kerb(d, low, .16f, S(0xaaa69c, M_STONE, .7f, 0, .2f)), keep(d, low);
    runs([&](vec3 a, vec3 b, vec3 out) {
      const vec3 e = norm(b - a);
      const float L = len(b - a);
      const int c = std::max(1, (int)roundf(L / 1.18f));
      if (more & (MF_DARK | MF_PALE) && out.z * s > 0) {  // polished granite in large slabs, a tube of steel to hold on to
        const Finish granite = S(more & MF_DARK ? 0x3a3c40 : 0xbdb8ae, M_STONE, .25f, 0, .1f);
        d.block({-A - T, .1f, s * W}, {A, 1.02f, s * (W + T)}, granite, 4);
        for (int j = 1; j < c; j++) d.block(a + e * (L * j / c - .005f) + vec3{0, .12f, 0} + out * (T * .5f), a + e * (L * j / c + .005f) + vec3{0, 1.0f, 0} + out * (T * .5f + .004f), S(more & MF_DARK ? 0x1d1e20 : 0x85807a, M_STONE, .6f), 12);
        d.m.st = steel, rod(d.m, {{-A, .92f, s * (W - .07f)}, {A, .92f, s * (W - .07f)}}, .022f, .022f, 6);
        return;
      }
      for (int j = 0; j < c; j++) {
        const vec3 p = a + e * (L * j / c + .045f) + vec3{0, .24f, 0} - out * .009f, q = a + e * (L * (j + 1) / c - .045f) + vec3{0, .96f, 0} + out * .009f;
        const vec3 u = a + e * (L * j / c + .045f), w = a + e * (L * (j + 1) / c - .045f);
        if (more & MF_RIBS) ribbed(d, u, w, .24f, .97f, out);
        else if (more & MF_CLEAR) clear(d, u, w, .20f, 1.0f);
        else d.block(p, q, S(0xc9d8d6, M_PLAIN, .22f, .006f));
      }
      for (int j = 0; j <= c; j++) {
        const vec3 q = a + e * (L * j / c);
        d.block(q + vec3{-.022f, .1f, -.022f}, q + vec3{.022f, 1.03f, .022f}, steel, 4);
      }
      d.m.st = steel, rod(d.m, {a + vec3{0, 1.05f, 0}, b + vec3{0, 1.05f, 0}}, .032f, .032f, 7);
      if (more & MF_LINE) d.block(a + vec3{0, .985f, 0} - out * .014f, b + vec3{0, 1.012f, 0} + out * .014f, S(0xfff4e0, M_GLOW, .4f, .12f), 4);
    });
    if (more & MF_CLEAR)
      if (const std::vector<int> on = linesOf(); !on.empty())
        for (float w : {-1.f, 1.f})
          for (float e : {-1.f, 1.f}) d.sign({A - .60f, .64f, w * (W + T * .5f + e * .012f)}, .34f, .34f, {0, 0, w * e}, MetroSigns::disc[on[0]], .02f);
    if (!(more & MF_BARE)) mapCase(d, 0x8a9093, {});
  }
  void flanks(Dig &d, float low, uint32_t more) {
    const bool steel = more & MF_GREY;
    const Finish grey = S(0xa4aaad, M_METAL, .4f, 0, .5f), side = steel ? S(0xb2b8ba, M_METAL, .36f, 0, .7f) : S(0xcfc5b0, M_STONE, .8f, 0, .25f), joint = steel ? S(0x70777a, M_METAL, .5f, 0, .3f) : S(0x8f8672, M_STONE, .8f);
    const float b = -A - T, c = A - .42f, h = 1.0f, e = .56f;  // from c on the upper edge falls to the height e
    kerb(d, low, .16f, S(0xc2bcae, M_STONE, .8f, 0, .2f)), keep(d, low);
    for (float s : {-1.f, 1.f}) {
      const float v0 = s * W, v1 = s * (W + T);
      d.block({b, .16f, v0}, {c, h, v1}, side, 4 | (steel ? 8 : 0));
      for (float v : {v0, v1}) d.face({c, .16f, v}, {A, .16f, v}, {A, e, v}, {c, h, v}, {0, 0, v == v0 ? -s : s}, side);
      d.face({c, h, v0}, {A, e, v0}, {A, e, v1}, {c, h, v1}, norm(vec3{h - e, A - c, 0}), side), d.face({A, .16f, v0}, {A, e, v0}, {A, e, v1}, {A, .16f, v1}, {1, 0, 0}, side);
      for (int j = 1; j < 4; j++) {
        const float u = lerp(b, c, j / 4.f);
        d.block({u - .006f, .17f, v1}, {u + .006f, h - .01f, s * (W + T + .004f)}, joint, 12);
      }
      if (steel) d.m.st = side, rod(d.m, {{b + .02f, h, s * (W + T * .5f)}, {c, h, s * (W + T * .5f)}, {A - .02f, e, s * (W + T * .5f)}}, T * .52f, T * .52f, 8);  // round on top
    }
    const float u = -A - T * .5f;  // flat bars behind, under a broad band
    d.block({u - .025f, .92f, -W}, {u + .025f, 1.06f, W}, grey), d.block({u - .02f, .26f, -W}, {u + .02f, .30f, W}, grey, 4);
    for (int j = 1; j < 20; j++) d.block({u - .018f, .16f, lerp(-W, W, j / 20.f) - .005f}, {u + .018f, .93f, lerp(-W, W, j / 20.f) + .005f}, grey, 12);
  }
  void slopes(Dig &d, float low, uint32_t more) {
    const bool round = more & MF_ROUND;
    const float m = round ? .08f : .18f, o = W + T + m;  // so much thicker than a parapet
    const Finish wall_ = round ? S(0xc6c2b8, M_STONE, .9f, 0, .12f) : S(0xd6ccb6, M_STONE, .8f, 0, .25f), joint = S(0x968c78, M_STONE, .85f), dark = S(0x35373b, M_STONE, .45f, 0, .1f), steel = S(0xb2b8ba, M_METAL, .34f, 0, .7f);
    auto top = [&](float u) { const float t = sat((u + A) / (2 * A)); return round ? lerp(1.08f, .34f, t * t * (3 - 2 * t)) : lerp(1.08f, .50f, t); };
    kerb(d, low, .10f, wall_, m), keep(d, low);
    d.block({-A - T - m, .10f, -o}, {-A, 1.08f, o}, wall_, 4);
    const int n = round ? 10 : 4;
    for (float s : {-1.f, 1.f}) {
      for (int j = 0; j < n; j++) {
        const float a = lerp(-A, A, (float)j / n), b = lerp(-A, A, (j + 1.f) / n), y = top(a), z = top(b);
        for (float v : {s * W, s * o}) d.face({a, .10f, v}, {b, .10f, v}, {b, z, v}, {a, y, v}, {0, 0, v == s * W ? -s : s}, wall_);
        d.face({a, y, s * W}, {b, z, s * W}, {b, z, s * o}, {a, y, s * o}, norm(vec3{y - z, b - a, 0}), wall_);
        if (!round && j) d.block({a - .006f, .11f, s * o}, {a + .006f, y - .01f, s * (o + .004f)}, joint, 12);
      }
      d.face({A, .10f, s * W}, {A, .10f, s * o}, {A, top(A), s * o}, {A, top(A), s * W}, {1, 0, 0}, wall_);
      d.hard({-A - T - m, low - .3f, s * W}, {A, .9f, s * o}, SF_CONCRETE, true);
      if (round) {  // a rail on thin posts follows the curve
        std::vector<vec3> r;
        for (int j = 0; j <= 10; j++) r.push_back({lerp(-A, A - .05f, j / 10.f), top(lerp(-A, A - .05f, j / 10.f)) + .30f, s * (W + .09f)});
        for (int j = 0; j <= 10; j += 2) d.m.st = steel, d.m.cyl(r[j] - vec3{0, .32f, 0}, r[j], .014f, .014f, 5, false);
        d.m.st = steel, rod(d.m, r, .024f, .024f, 6);
      } else
        d.both({A, low - .3f, s > 0 ? W : -o - .05f}, {A + .42f, .62f, s > 0 ? o + .05f : -W}, dark, SF_CONCRETE);
    }
    mapCase(d, 0x3a3d40, {});
  }
  void punched(Dig &d, float low, bool roof) {  // the two mouths in the garden of Les Halles
    const Finish steel = S(0x9aa0a2, M_METAL, .42f, 0, .5f);
    const float h = 1.92f, o = W + T * .5f, H = 3.02f;
    kerb(d, low, .16f, S(0xc2bcae, M_STONE, .8f, 0, .2f)), keep(d, low, h);
    auto sheet = [&](vec3 p, vec3 q, vec3 out) {
      for (int j = 0; j < 2; j++) sheetOf(d, p, q, out, lerp(.18f, h - .04f, j * .5f), lerp(.18f, h - .04f, j * .5f + .5f), .012f, RoomArt::punch, 0x9da3a6);
    };
    runs([&](vec3 a, vec3 b, vec3 out) {
      const vec3 e = norm(b - a);
      const float L = len(b - a);
      const int c = std::max(2, (int)roundf(L / 1.16f));
      for (int j = 0; j <= c; j++) {
        const vec3 q = a + e * (L * j / c);
        d.block(q + vec3{-.028f, .1f, -.028f}, q + vec3{.028f, h, .028f}, steel, 4);
        if (j < c) sheet(q + e * .03f, q + e * (L / c - .03f), out);
      }
      d.block(a + vec3{0, h - .03f, 0} - vec3{fabsf(e.z), 0, fabsf(e.x)} * .035f, b + vec3{0, h + .03f, 0} + vec3{fabsf(e.z), 0, fabsf(e.x)} * .035f, steel);
    });
    for (float s : {-1.f, 1.f}) {  // the gates stand open, turned outwards
      const vec3 a{A + .03f, 0, s * o}, b{A + .58f, 0, s * (o + .10f)};
      sheet(a, b, norm(vec3{-.10f * s, 0, .55f}) * s);
      d.block(b + vec3{-.028f, .06f, -.028f}, b + vec3{.028f, h, .028f}, steel, 4), d.hard({A, -.1f, s * o - .03f}, {A + .60f, h, s * (o + .10f)}, SF_METAL, true);
    }
    mapCase(d, 0x5c6265, {});
    const float x = -A - T * .5f;
    if (!roof) {  // the board, on two posts of its own behind the wall
      for (float s : {-1.f, 1.f}) d.block({x - .20f, -.1f, s * .95f - .04f}, {x - .12f, 2.80f, s * .95f + .04f}, steel, 4);
      d.block({x - .21f, 2.72f, -1.30f}, {x - .11f, 3.68f, 1.30f}, S(0x4a3a30, M_METAL, .5f, 0, .2f));
      for (float s : {-1.f, 1.f}) d.sign({x - .16f + s * .054f, 3.20f, 0}, 2.50f, .917f, {s, 0, 0}, RoomArt::gardenBoard, .05f);
      return;
    }
    for (float u : {-A + .1f, .1f, A - .1f})
      for (float s : {-1.f, 1.f}) d.m.st = steel, d.m.cyl({u, h, s * o}, {u, H, s * o}, .045f, .045f, 8, false);
    const float u0 = -A - .55f, u1 = A + 1.0f, v = o + .55f;
    d.block({u0, H + .10f, -v}, {u1, H + .16f, v}, S(0xdce8e2, M_PLAIN, .2f, .012f));  // the panes, on beams
    for (int j = 0; j <= 5; j++) {
      const float u = lerp(u0 + .06f, u1 - .06f, j / 5.f);
      d.block({u - .04f, H, -v}, {u + .04f, H + .10f, v}, steel);
    }
    for (float s : {-1.f, 1.f}) d.block({u0 - .02f, H - .02f, s * v - .04f}, {u1 + .02f, H + .19f, s * v + .04f}, steel);
    d.block({u1 - .03f, H - .02f, -v}, {u1 + .03f, H + .19f, v}, steel), d.block({u0 - .03f, H - .02f, -v}, {u0 + .03f, H + .19f, v}, steel);
    d.hard({u0, H - .02f, -v}, {u1, H + .2f, v}, SF_METAL);
    d.block({u1 - .10f, H - .34f, -1.0f}, {u1 - .06f, H - .02f, 1.0f}, S(RoomSigns::BLUE, M_PLAIN, .4f)), d.sign({u1 - .056f, H - .18f, 0}, 1.86f, .279f, {1, 0, 0}, RoomSigns::name[group], .05f);
    d.block({-A * .7f, H - .04f, -.03f}, {A * .8f, H - .01f, .03f}, S(0xfff4e0, M_GLOW, .4f, .13f)), d.lamp({0, 2.6f, 0}, NEON * .9f, 7);
  }
  void northSouth(Dig &d, float low) {
    const Finish iron = S(0x37574a, M_METAL, .5f, 0, .2f), glaze = tiles(TI_FLAT, 0x8a6a45, .10f), cap = S(0x6e5133, M_PLAIN, .25f);
    kerb(d, low, .16f, S(0xb3aca0, M_STONE, .8f, 0, .3f)), keep(d, low);
    runs([&](vec3 a, vec3 b, vec3 out) {
      const vec3 e = norm(b - a);
      const float L = len(b - a), r = .085f;
      const int c = std::max(2, (int)roundf(L / 1.45f));
      for (int j = 0; j <= c; j++) {
        const vec3 q = a + e * (L * j / c);
        if (!(out.x < 0 && (!j || j == c)))  // the corners belong to the long sides
          d.block(q + vec3{-r, .1f, -r}, q + vec3{r, 1.10f, r}, glaze, 4 | 8), d.block(q + vec3{-r - .025f, 1.10f, -r - .025f}, q + vec3{r + .025f, 1.17f, r + .025f}, cap), d.block(q + vec3{-r - .015f, .15f, -r - .015f}, q + vec3{r + .015f, .27f, r + .015f}, cap, 4);
        if (j < c) sheetOf(d, q + e * r, q + e * (L / c - r), out, .19f, 1.03f, .010f, RoomArt::northSouth);
      }
      d.m.st = iron, rod(d.m, {a + vec3{0, 1.04f, 0}, b + vec3{0, 1.04f, 0}}, .022f, .022f, 6);
    });
    mapCase(d, 0x2c4a3a, {});
    const float x = -A - T * .5f;  // the red sign on two rods over the map
    for (float s : {-1.f, 1.f}) d.block({x - .02f, 2.55f, s * .62f - .02f}, {x + .02f, 2.72f, s * .62f + .02f}, iron, 12);
    d.block({x - .045f, 2.70f, -1.18f}, {x + .045f, 3.11f, 1.18f}, S(0x26433a, M_METAL, .45f, 0, .2f));
    for (float s : {-1.f, 1.f}) d.sign({x + s * .049f, 2.905f, 0}, 2.32f, .398f, {s, 0, 0}, RoomArt::redSign, .05f);
  }
  void totem(Dig &d, vec3 p, const std::vector<int> &l) {  // it glows from top to bottom
    const Finish steel = S(0x8e9497, M_METAL, .35f, 0, .6f);
    d.both(p + vec3{-.12f, -.1f, -.30f}, p + vec3{.12f, .16f, .30f}, steel, SF_METAL);
    d.block(p + vec3{-.07f, .16f, -.25f}, p + vec3{.07f, 4.30f, .25f}, S(0x35c8c6, M_GLOW, .4f, .030f), 4 | 8);
    d.block(p + vec3{-.085f, 4.30f, -.265f}, p + vec3{.085f, 4.36f, .265f}, steel);
    for (float s : {-.26f, .26f}) d.block(p + vec3{-.085f, .16f, s - .012f}, p + vec3{.085f, 4.30f, s + .012f}, steel, 12);
    d.hard(p + vec3{-.09f, .16f, -.27f}, p + vec3{.09f, 2.5f, .27f}, SF_METAL, true);
    for (float s : {-1.f, 1.f}) d.sign(p + vec3{s * .074f, 3.98f, 0}, .44f, .44f, {s, 0, 0}, RoomArt::flag, .08f);
    const int n = std::min(5, (int)l.size());
    for (float s : {-1.f, 1.f})
      for (int j = 0; j < n; j++) d.sign(p + vec3{s * .074f, 3.56f - j * .32f, 0}, .27f, .27f, {s, 0, 0}, MetroSigns::disc[l[j]], .06f);
    k.lights.push_back({xform(d.m.X, p + vec3{0, 3.2f, 0}), vec3{.35f, 1.1f, 1.15f}, 7, {0, 0, 0}, 0});
  }
  void flagMast(Dig &d, vec3 p, const std::vector<int> &l) {  // steel, bent over at its top like a stalk
    const Finish steel = S(0xb4babd, M_METAL, .35f, 0, .7f);
    d.m.st = steel;
    turned(d.m, p, {{.13f, -.05f}, {.13f, .03f}, {.055f, .05f}, {.05f, 2.9f}}, 10);
    rod(d.m, {p + vec3{0, 2.9f, 0}, p + vec3{.02f, 3.5f, 0}, p + vec3{.12f, 4.0f, 0}, p + vec3{.34f, 4.35f, 0}, p + vec3{.62f, 4.44f, 0}}, .05f, .026f, 7);
    d.hard(p - vec3{.07f, .1f, .07f}, p + vec3{.07f, 2.4f, .07f}, SF_METAL, true);
    const vec3 c = p + vec3{.62f, 3.92f, 0};
    for (float s : {-1.f, 1.f}) d.sign(c + vec3{s * .02f, 0, 0}, .68f, 1.0f, {s, 0, 0}, RoomArt::drop, .10f);
    k.lights.push_back({xform(d.m.X, c - vec3{0, .5f, 0}), vec3{.4f, 1.2f, 1.25f}, 7, {0, 0, 0}, 0});
    lineBoard(d, p + vec3{0, 3.2f, 0}, l);
  }
  // Behind the stairs the wall runs in half a circle round a step of stone, unless a house stands there.
  void bow(Dig &d, float low, uint32_t more, bool room) {
    const Finish steel = S(0xb2b8ba, M_METAL, .34f, 0, .7f), stone = S(0xb9b5ab, M_STONE, .7f, 0, .2f), frost = S(0xc9d8d6, M_PLAIN, .22f, .010f);
    const bool holes = more & MF_HOLES;
    const float o = W + T * .5f, b = -A - T * .5f, e = room ? .95f : 0, h = holes ? 1.62f : 1.36f;
    kerb(d, low, .16f, stone), keep(d, low, h);
    std::vector<vec2> p{{A, -o}, {A * .6f, -o}, {A * .2f, -o}, {-A * .2f, -o}, {-A * .6f, -o}, {b, -o}};
    const int n = room ? 8 : 2;
    for (int i = 1; i < n; i++) p.push_back(room ? vec2{b - sinf(PI * i / n) * e, -cosf(PI * i / n) * o} : vec2{b, 0});
    for (float u : {b, -A * .6f, -A * .2f, A * .2f, A * .6f, A}) p.push_back({u, o});
    if (room) {
      d.m.st = stone;
      for (int i = 5; i < 5 + n; i++) {
        const vec2 q = p[i], r = p[i + 1], out = norm(vec2{(q.x + r.x) * .5f - b, (q.y + r.y) * .5f});
        d.face({b, .16f, 0}, {q.x, .16f, q.y}, {r.x, .16f, r.y}, {b, .16f, 0}, {0, 1, 0}, stone);
        d.face({q.x, low - .3f, q.y}, {r.x, low - .3f, r.y}, {r.x, .16f, r.y}, {q.x, .16f, q.y}, {out.x, 0, out.y}, stone);
      }
      d.hard({b - e * .62f, low - .3f, -o * .92f}, {b, h, o * .92f}, SF_METAL, true), d.hard({b - e, low - .3f, -o * .55f}, {b - e * .6f, h, o * .55f}, SF_METAL, true);
    }
    std::vector<vec3> rail;
    for (size_t i = 0; i + 1 < p.size(); i++) {
      const vec2 g = norm(p[i + 1] - p[i]), t{-g.y, g.x}, q = p[i] + g * .03f, r = p[i + 1] - g * .03f;
      const float s = dot(t, (q + r) * .5f - vec2{b * (q.x < b - .01f), 0}) > 0 ? 1.f : -1.f;
      if (more & MF_RIBS) ribbed(d, {q.x, 0, q.y}, {r.x, 0, r.y}, .20f, h - .04f, {t.x * s, 0, t.y * s});
      for (float w : {-1.f, 1.f}) {
        if (more & MF_RIBS) break;
        const vec2 z = t * (s * w * .012f), a = q + z, c = r + z;
        const vec3 to{t.x * s * w, 0, t.y * s * w};
        if (holes) {
          const vec3 x{a.x, .20f, a.y}, y{c.x, .20f, c.y};
          const bool turn = dot(cross(y - x, vec3{0, 1, 0}), to) < 0;
          d.picture(turn ? y : x, turn ? x - y : y - x, {0, h - .24f, 0}, RoomArt::punch, .05f);
        } else
          d.face({a.x, .20f, a.y}, {c.x, .20f, c.y}, {c.x, h - .04f, c.y}, {a.x, h - .04f, a.y}, to, frost);
      }
      d.m.st = steel, d.m.cyl({p[i].x, .1f, p[i].y}, {p[i].x, h, p[i].y}, .022f, .022f, 5, false);
      rail.push_back({p[i].x, h, p[i].y});
    }
    d.m.st = steel, d.m.cyl({A, .1f, o}, {A, h, o}, .022f, .022f, 5, false), rail.push_back({A, h, o}), rod(d.m, rail, .030f, .030f, 6);
    for (float s : {-1.f, 1.f}) {  // the name on both sides, and a line of light over the hand that holds on
      d.block({-A * .2f, h - .42f, s * (o + .014f)}, {A * .6f, h - .10f, s * (o + .03f)}, S(RoomSigns::BLUE, M_PLAIN, .4f)), d.sign({A * .2f, h - .26f, s * (o + .034f)}, 1.9f, .285f, {0, 0, s}, RoomSigns::name[group], .05f);
      d.block({-A, .96f, s * (W - .03f)}, {A, .99f, s * W}, S(0xfff4e0, M_GLOW, .4f, .12f));
    }
    mapCase(d, 0x8a9093, {}, h - .98f);
    if (!holes) return;
    const Finish slat = S(0x2fa9ae, M_METAL, .45f, 0, .2f);  // the slats, on four posts
    for (float u : {-A + .1f, A - .1f})
      for (float s : {-1.f, 1.f}) d.m.st = steel, d.m.cyl({u, h, s * o}, {u, 3.0f, s * o}, .045f, .04f, 7, false);
    for (float s : {-1.f, 1.f}) d.block({-A - .3f, 3.0f, s * o - .05f}, {A + .8f, 3.12f, s * o + .05f}, steel);
    for (int i = 0; i < 13; i++) {
      const float u = lerp(-A - .2f, A + .65f, i / 12.f);
      for (float y : {-1.f, 1.f}) d.face({u, 3.12f, -o - .35f}, {u + .22f, 3.24f, -o - .35f}, {u + .22f, 3.24f, o + .35f}, {u, 3.12f, o + .35f}, {-y * .4f, y, 0}, slat);
    }
    d.hard({-A - .3f, 3.0f, -o - .35f}, {A + .9f, 3.25f, o + .35f}, SF_METAL);
    d.block({-A * .7f, 2.96f, -.03f}, {A * .8f, 2.99f, .03f}, S(0xfff4e0, M_GLOW, .4f, .13f)), d.lamp({0, 2.6f, 0}, NEON * .9f, 7);
  }
  void bay(Dig &d, float low, uint32_t more) {  // two storeys of pale stone round an opening with glass over it
    const bool band = more & MF_BAND, gate = more & MF_SLAB;
    const bool brick = more & MF_DARK;
    const Finish stone = brick ? S(0x6e4034, M_BRICK, .85f) : S(band ? 0xd3c8b2 : 0xc4a988, M_STONE, .8f, 0, .3f), steel = S(0x8b9094, M_METAL, .4f, 0, .5f), pane = S(0x9fb8c0, M_WINDOW, .2f, .02f);
    const float u0 = -A - .42f, u1 = A + .55f, v = W + (more & MF_SLIM ? T : .75f), h = brick ? 3.25f : 3.9f, o = W + .02f, top = 2.6f;
    casing(d, low, u0, u1, v, h, stone, tiles(TI_BEVEL, 0xebe8e0, .10f));
    for (float s : {-1.f, 1.f}) {
      for (int j = 0; j < (brick ? 0 : 4); j++) d.block({u0, .55f + j * .85f, s * v}, {u1, .57f + j * .85f, s * (v + .012f)}, S(0x8f8676, M_STONE, .9f));  // the joints between the slabs
      d.block({-1.9f, 1.25f, s * v}, {1.9f, 2.95f, s * (v + .05f)}, steel), d.along(-1.82f, 1.82f, s * (v + .053f), 1.33f, 2.87f, s, pane);
      for (float u : {-.62f, .62f}) d.block({u - .03f, 1.33f, s * (v + .05f)}, {u + .03f, 2.87f, s * (v + .08f)}, steel, 12);
      d.block({u1, low - .3f, s * (more & MF_SLIM ? W - .08f : o + .06f)}, {u1 + .10f, h, s * v}, stone, 4);  // the piers stand forward
    }
    // over the opening: a beam, then glass
    d.block({u1 - .22f, top, -o}, {u1 - .02f, top + .12f, o}, steel), d.block({u1 - .16f, top + .12f, -o}, {u1 - .10f, h, o}, pane);
    d.block({u0 - .1f, h, -v - .1f}, {u1 + .2f, h + .22f, v + .1f}, stone);
    if (band) {
      d.block({u1 + .10f, h - .62f, -v + .1f}, {u1 + .14f, h - .12f, v - .1f}, S(0x15264f, M_PLAIN, .4f)), d.sign({u1 + .144f, h - .37f, 0}, 2.4f, .36f, {1, 0, 0}, RoomSigns::name[group], .07f);
      d.m.st = steel, rod(d.m, {{u1 + .1f, h - 1.05f, v - .2f}, {u1 + .62f, h - .98f, v - .2f}}, .02f, .02f, 5);  // the pin
      for (float s : {-1.f, 1.f}) d.sign({u1 + .60f + s * .014f, h - 1.45f, v - .2f}, .56f, .82f, {s, 0, 0}, RoomArt::drop, .10f);
    } else if (gate)
      d.block({u1 + .10f, top + .10f, -v + .02f}, {u1 + .15f, top + .62f, v - .02f}, S(0x141416, M_PLAIN, .35f)), d.sign({u1 + .154f, top + .36f, 0}, 3.4f, .3825f, {1, 0, 0}, RoomArt::bergerBand, .06f);
    else {
      d.block({u1 - .02f, top - .30f, -.95f}, {u1 + .02f, top, .95f}, S(RoomSigns::BLUE, M_PLAIN, .4f)), d.sign({u1 + .024f, top - .15f, 0}, 1.7f, .255f, {1, 0, 0}, RoomSigns::name[group], .05f);
      for (int j = 0; j < (more & MF_SLIM ? 3 : 4); j++) {  // spotlights in a row, each turned a little; between thin walls the numbers of the lines need the last place
        const vec3 c{u1 + .28f, h - .22f, -.9f + j * .6f};
        d.block(c + vec3{-.20f, .06f, -.02f}, c + vec3{0, .10f, .02f}, steel), d.m.st = S(0x26282a, M_METAL, .45f), d.m.cyl(c + vec3{.02f, .08f, 0}, c + vec3{-.08f, -.12f, 0}, .06f, .08f, 7, false);
        d.m.st = S(0xfff3dc, M_GLOW, .4f, .15f), d.m.ball(c + vec3{-.07f, -.11f, 0}, {.06f, .035f, .06f}, 6, 3);
      }
    }
    lineBoard(d, {u1 + .16f, more & MF_SLIM ? h - .10f : 2.45f, v - .38f}, linesOf());
    if (const vec4 q = roomArtQuarter(); q.z > 0 && v - o > .7f) d.sign({u1 + .104f, 1.6f, -(o + v) * .5f - .02f}, .62f, .66f, {1, 0, 0}, q, .07f);
    d.lamp({u1 + .8f, 2.7f, 0}, vec3{1.2f, 1.08f, .85f}, 7);
  }
  void blocks(Dig &d, float low) {
    const Finish grey = S(0xb7b3a9, M_STONE, .85f, 0, .2f), frame = S(0x6d7376, M_METAL, .5f, 0, .3f);
    const float u0 = -A - .30f, u1 = A + .55f, v = W + .30f, h = 2.85f;
    casing(d, low, u0, u1, v, h, grey, tiles(TI_BEVEL, 0xebe8e0, .10f));
    for (float s : {-1.f, 1.f}) {
      for (int j = 0; j < 5; j++) {  // five fields of blocks on each side
        const float a = lerp(u0 + .15f, u1 - .15f, j / 5.f) + .04f, b = lerp(u0 + .15f, u1 - .15f, (j + 1) / 5.f) - .04f;
        for (int i = 0; i < 2; i++) d.sign({(a + b) * .5f, 1.02f + i * 1.12f, s * (v + .012f)}, b - a, 1.08f, {0, 0, s}, RoomArt::lattice, .035f);
      }
      d.block({u0, low - .3f, s * v}, {u1, .42f, s * (v + .03f)}, frame, 4);
      // the shutter, folded back against the wall inside
      d.sign({u1 - .42f, 1.25f, s * (W - .02f)}, .72f, 2.3f, {0, 0, -s}, RoomArt::grille, .02f);
    }
    for (int j = 0; j < 2; j++)
      for (int i = 0; i < 2; i++) d.sign({u0 - .012f, 1.02f + i * 1.12f, (j - .5f) * 1.3f}, 1.2f, 1.08f, {-1, 0, 0}, RoomArt::lattice, .035f);
    d.block({u0 - .25f, h, -v - .25f}, {u1 + .7f, h + .22f, v + .25f}, grey), d.block({u1 + .70f, h + .02f, -v}, {u1 + .73f, h + .20f, v}, S(0x35c5d2, M_PLAIN, .4f));
    for (float u : {-1.6f, .4f, 2.4f}) d.face({u - .28f, h - .035f, -.28f}, {u + .28f, h - .035f, -.28f}, {u + .28f, h - .035f, .28f}, {u - .28f, h - .035f, .28f}, {0, -1, 0}, S(0xfff6e6, M_GLOW, .4f, .12f));  // square lamps
    d.block({u1 - .04f, 2.42f, -.98f}, {u1 + .02f, 2.74f, .98f}, S(RoomSigns::BLUE, M_PLAIN, .4f)), d.sign({u1 + .024f, 2.58f, 0}, 1.8f, .27f, {1, 0, 0}, RoomSigns::name[group], .05f);
    d.lamp({u1 + .6f, 2.5f, 0}, NEON * .9f, 6);
  }
  void spears(Dig &d, float low, uint32_t more) {
    const bool grey = more & MF_GREY;
    const Finish iron = grey ? S(0x8f9598, M_METAL, .45f, 0, .4f) : S(0x1b1d20, M_METAL, .45f, 0, .25f);
    const float y0 = grey ? .46f : .14f;  // how high the stone below it is
    kerb(d, low, y0 + .02f, S(grey ? 0xcfc5b0 : 0xb3aca0, M_STONE, .8f, 0, .3f)), keep(d, low, 1.4f);
    bars(d, iron, {{y0 + .10f, .016f}, {1.14f, .016f}, {1.26f, .016f}}, y0, 1.40f, .135f, .012f, .030f, 1.95f);
    runs([&](vec3 a, vec3 b, vec3) {
      const vec3 e = norm(b - a);
      const float L = len(b - a);
      const int c = (int)(L / .135f), p = std::max(1, (int)roundf(L / 1.95f));
      d.m.st = iron;
      for (int j = 1; j < c; j++) d.m.cyl(a + e * (L * j / c) + vec3{0, 1.40f, 0}, a + e * (L * j / c) + vec3{0, 1.54f, 0}, .024f, .0f, 4, false);
      d.m.st = grey ? iron : S(0xc79a3a, M_METAL, .35f, 0, .7f);
      for (int j = 0; j <= p; j++) turned(d.m, a + e * (L * j / p), {{.03f, 1.28f}, {.05f, 1.36f}, {.03f, 1.44f}, {.0f, 1.62f}}, 6);
    });
    const float o = W + T * .5f;
    if (!(more & MF_ARCH)) return;
    d.m.st = iron;
    for (float s : {-1.f, 1.f}) {
      turned(d.m, {A, 0, s * o}, {{.09f, .0f}, {.07f, .18f}, {.045f, .3f}, {.040f, 2.5f}, {.07f, 2.56f}, {.04f, 2.62f}, {.035f, 3.3f}, {.06f, 3.34f}, {.0f, 3.46f}}, 8);
      d.hard({A - .06f, -.1f, s * o - .06f}, {A + .06f, 3, s * o + .06f}, SF_METAL, true);
    }
    for (float s : {-1.f, 1.f}) sheetOf(d, {A + s * .02f, 0, -o + .03f}, {A + s * .02f, 0, o - .03f}, {s, 0, 0}, 2.62f, 3.20f, .004f, RoomArt::blackSign);
  }
  void casing(Dig &d, float low, float u0, float u1, float v, float h, Finish wall_, Finish in) {  // walls round three sides of the opening that carry a roof
    const float w = W + .02f;
    for (float s : {-1.f, 1.f}) {
      d.along(u0, u1, s * v, low - .3f, h, s, wall_), d.along(-A, u1, s * w, 0, h, -s, in);
      d.across(s * w, s * v, u1, low - .3f, h, 1, wall_);
      d.hard({u0, low - .3f, s * W}, {u1, h, s * v}, SF_CONCRETE);
    }
    d.across(-v, v, u0, low - .3f, h, -1, wall_), d.across(-w, w, -A, 0, h, 1, in);
    d.hard({u0, low - .3f, -W}, {-A, h, W}, SF_CONCRETE);
    d.deck(-A, u1, -w, w, h, tiles(TI_PLASTER, 0xe9e7e0, .85f), -1);
    d.hard({u0, h, -v}, {u1, h + .2f, v}, SF_CONCRETE);
    for (int j = 0; j < 2; j++) {
      const vec3 c{j ? 1.5f : -1.5f, h - .03f, 0};
      disc(d.m, c, .17f, 10, S(0xfff3dc, M_GLOW, .4f, .14f));
    }
    d.lamp({1.2f, h - .4f, 0}, NEON * .9f, 7);
  }
  void house(Dig &d, float low, float side) {  // white, with a gable in steps, a roof that reaches far out and the word in tiles; beside the stairs the doors of a lift
    const Finish white = S(0xe9e4d8, M_STONE, .85f, 0, .1f), trim = S(0xc9c0ae, M_STONE, .8f, 0, .2f), roof_ = S(0xb9b2a4, M_STONE, .85f, 0, .2f), brown = tiles(TI_FLAT, 0x7a4a30, .16f);
    const float u0 = -A - .34f, u1 = A + .34f, v = W + .34f, h = 2.75f, s = side > 0 ? -1.f : 1.f;
    casing(d, low, u0, u1, v, h, white, tiles(TI_BEVEL, 0xebe8e0, .10f));
    for (float z : {-1.f, 1.f}) {
      d.block({u0 - .02f, low - .3f, z * v}, {u1 + .02f, .42f, z * (v + .03f)}, brown, 4);
      for (int j = 0; j < 3; j++) {  // high windows
        const float x = -1.9f + j * 1.9f;
        if (z == s && j == 2) continue;
        d.block({x - .60f, 1.55f, z * v}, {x + .60f, 2.40f, z * (v + .05f)}, trim);
        d.along(x - .52f, x + .52f, z * (v + .053f), 1.62f, 2.33f, z, S(0x9fb8c0, M_WINDOW, .2f, .02f));
        for (int i = 1; i < 3; i++) d.block({x - .52f + i * .347f - .012f, 1.62f, z * (v + .05f)}, {x - .52f + i * .347f + .012f, 2.33f, z * (v + .07f)}, trim, 12);
      }
    }
    // the wing with the lift, on the side where nobody walks past
    const float w0 = std::min(s * v, s * (v + 1.75f)), w1 = std::max(s * v, s * (v + 1.75f)), b0 = u1 - 1.9f;
    d.block({b0, low - .3f, w0}, {u1, h, w1}, white, 4 | 8), d.hard({b0, low - .3f, w0}, {u1, h, w1}, SF_CONCRETE);
    d.block({b0 - .02f, low - .3f, w0 - .02f}, {u1 + .02f, .30f, w1 + .02f}, brown, 4 | 8);
    const float c = s * (v + .87f);
    d.block({u1, 0, c - .72f}, {u1 + .05f, 2.35f, c + .72f}, S(0xb4b8ba, M_METAL, .35f, 0, .6f), 4);
    for (float z : {-.24f, .24f}) d.block({u1 + .05f, .04f, c + z - .232f}, {u1 + .07f, 2.06f, c + z + .232f}, S(0xc6cacc, M_METAL, .28f, 0, .8f), 4);
    d.m.st = S(0x40ff80, M_GLOW, .4f, .06f), d.m.box({u1 + .06f, 1.15f, c + .60f}, {.012f, .03f, .03f});
    // the wide edge of the roof, and over the front the gable
    const float e0 = std::min(-v - .45f, w0 - .45f), e1 = std::max(v + .45f, w1 + .45f);
    d.block({u0 - .30f, h, -v - .45f}, {b0, h + .16f, v + .45f}, roof_), d.block({b0, h, e0}, {u1 + .62f, h + .16f, e1}, roof_);
    d.block({u0 - .30f, h + .16f, -v - .45f}, {u1 - .3f, h + .20f, v + .45f}, S(0x5a5e60, M_ROOF, .7f), 4);
    const float g = (w0 + w1 + (s > 0 ? -v - v : v + v)) * .25f;  // the middle of the front
    const float half = (std::max(v, w1) - std::min(-v, w0)) * .5f;
    const float mid = (std::max(v, w1) + std::min(-v, w0)) * .5f;
    (void)g;
    for (int j = 0; j < 3; j++) d.block({u1 - .30f, h + .16f + j * .42f, mid - half * (1 - j * .28f)}, {u1 - .02f, h + .16f + (j + 1) * .42f, mid + half * (1 - j * .28f)}, white, 4);
    for (int j = 0; j < 3; j++) d.block({u1 - .34f, h + .16f + (j + 1) * .42f - .05f, mid - half * (1 - j * .28f) - .04f}, {u1 + .02f, h + .16f + (j + 1) * .42f + .02f, mid + half * (1 - j * .28f) + .04f}, trim);
    d.sign({u1 + .0f, h + .72f, mid}, 2.6f, .35f, {1, 0, 0}, RoomArt::tileSign, .04f);
    for (float z : {-1.46f, 1.46f}) d.block({u1 - .02f, h + .46f, mid + z - .03f}, {u1 + .02f, h + .98f, mid + z + .03f}, S(0x1c3f8c, M_PLAIN, .4f));
    d.block({u1, 2.36f, -.95f}, {u1 + .05f, 2.72f, .95f}, S(RoomSigns::BLUE, M_PLAIN, .4f)), d.sign({u1 + .054f, 2.54f, 0}, 1.8f, .27f, {1, 0, 0}, RoomSigns::name[group], .05f);
    d.lamp({u1 + .9f, 2.5f, mid}, vec3{1.2f, 1.05f, .85f}, 6);
  }
  void portal(Dig &d, float low) {  // an arch in rich stone
    const Finish stone = S(0xcdbf9f, M_STONE, .85f, 0, .55f), trim = S(0xd9cdb2, M_STONE, .8f, 0, .1f);
    const float u0 = -A - .40f, u1 = A + .40f, v = W + .45f, h = 3.15f, o = W + .02f, sp = 1.85f, cr = 2.75f;
    casing(d, low, u0, u1, v, h, stone, tiles(TI_BEVEL, 0xebe8e0, .10f));
    const int n = 12;
    auto arc = [&](float t) { return vec2{-cosf(PI * t) * o, sp + sinf(PI * t) * (cr - sp)}; };
    for (int i = 0; i < n; i++) {
      const vec2 a = arc((float)i / n), b = arc((i + 1.f) / n);
      d.face({u1, a.y, a.x}, {u1, b.y, b.x}, {u1, h, b.x}, {u1, h, a.x}, {1, 0, 0}, stone);
      d.face({u1, a.y, a.x}, {u1, b.y, b.x}, {u1 - .45f, b.y, b.x}, {u1 - .45f, a.y, a.x}, {0, -1, 0}, trim);
      const vec2 p = arc((i + .06f) / n) , q = arc((i + .94f) / n), m0{0, sp};
      auto out_ = [&](vec2 e, float k_) { return m0 + (e - m0) * k_; };
      const vec2 p1 = out_(p, 1.22f), q1 = out_(q, 1.22f);
      d.face({u1 + .035f, p.y, p.x}, {u1 + .035f, q.y, q.x}, {u1 + .035f, q1.y, q1.x}, {u1 + .035f, p1.y, p1.x}, {1, 0, 0}, trim);  // cut stones round it
    }
    d.across(-o, o, u1 - .45f, 2.2f, h, -1, stone);
    auto head = [&](vec3 c, float r) {  // a face over a scroll: brow, nose, beard and curls
      d.m.st = trim;
      d.m.ball(c, {r * .62f, r, r * .74f}, 10, 7), d.m.ball(c + vec3{r * .55f, .02f, 0}, {r * .20f, r * .30f, r * .13f}, 6, 5);
      d.m.ball(c + vec3{r * .34f, -r * .72f, 0}, {r * .40f, r * .55f, r * .46f}, 8, 5);
      for (int j = 0; j < 6; j++) d.m.ball(c + vec3{r * .16f, r * (.55f + .30f * sinf(PI * (j + .5f) / 6)), cosf(PI * (j + .5f) / 6) * r * .86f}, {r * .26f, r * .26f, r * .26f}, 6, 4);
      d.block(c + vec3{-r * .5f, -r * 1.9f, -r * .55f}, c + vec3{r * .35f, -r * 1.0f, r * .55f}, trim);
    };
    head({u1 + .10f, cr + .16f, 0}, .17f);
    for (float s : {-1.f, 1.f}) {
      d.block({u1, low - .3f, s * (W + .06f)}, {u1 + .10f, 2.30f, s * (v - .02f)}, trim, 4), d.block({u1, 2.30f, s * (W + .01f)}, {u1 + .14f, 2.42f, s * (v + .03f)}, trim);
      for (int j = 0; j < 3; j++) {  // blind arches along the flanks
        const float x = -2.05f + j * 2.05f;
        d.block({x - .72f, .55f, s * v}, {x + .72f, 2.45f, s * (v + .05f)}, trim), d.along(x - .56f, x + .56f, s * (v + .053f), .62f, 2.36f, s, S(0xb3a688, M_STONE, .9f, 0, .3f));
      }
      d.block({u0, low - .3f, s * v}, {u1, .40f, s * (v + .07f)}, trim, 4);
    }
    d.block({u0 - .22f, h, -v - .22f}, {u1 + .24f, h + .16f, v + .22f}, trim), d.block({u0 - .12f, h - .16f, -v - .12f}, {u1 + .14f, h, v + .12f}, trim, 8);
    for (int j = 0; j < 9; j++) d.block({u1, h - .30f, lerp(-v, v, (j + .3f) / 9)}, {u1 + .11f, h - .16f, lerp(-v, v, (j + .7f) / 9)}, trim, 8);
    d.block({u0, h + .16f, -v}, {u1, h + .42f, v}, stone, 4);
    // the flag
    const vec3 f{u1 + .45f, 2.72f, v + .18f};
    d.m.st = S(0x2c2f33, M_METAL, .4f, 0, .4f), rod(d.m, {{u1, 3.02f, v - .05f}, {u1 + .45f, 3.10f, v + .18f}}, .018f, .018f, 5), d.m.cyl(f + vec3{0, .27f, 0}, f + vec3{0, .40f, 0}, .012f, .012f, 5, false);
    for (float s : {-1.f, 1.f}) d.sign(f + vec3{s * .012f, 0, 0}, .56f, .56f, {s, 0, 0}, RoomArt::flag, .06f);
    d.block({u1 + .03f, 3.33f, -1.1f}, {u1 + .10f, 3.58f, 1.1f}, S(RoomSigns::BLUE, M_PLAIN, .4f), 0), d.sign({u1 + .104f, 3.455f, 0}, 1.6f, .24f, {1, 0, 0}, RoomSigns::name[group], .05f);
    d.lamp({u1 + .8f, 2.6f, 0}, vec3{1.2f, 1.05f, .8f}, 6);
  }
  void pillars(Dig &d, float low) {  // concrete: a flat roof, two round pillars, the name in blue along its edge
    const Finish grey = S(0xb5b1a8, M_STONE, .9f, 0, .0f), pale = S(0xc9c5bb, M_PLAIN, .8f);
    const float u0 = -A - .55f, u1 = A + 1.15f, v = W + .62f, h = 2.72f;
    kerb(d, low, .30f, grey), keep(d, low);
    for (float s : {-1.f, 1.f}) {  // glass between a low wall and the roof
      d.block({-A - T, .30f, s * W}, {A, .98f, s * (W + T)}, tiles(TI_BEVEL, 0xe5e1d6, .14f), 4);
      d.block({-A - T, .98f, s * (W - .02f)}, {A, 1.04f, s * (W + T + .02f)}, S(0x8c9094, M_METAL, .4f, 0, .6f));
      d.m.st = grey;
      turned(d.m, {A + .62f, 0, s * (W + .28f)}, {{.23f, low - .3f}, {.23f, h}}, 14);
      d.hard({A + .44f, low - .3f, s * (W + .28f) - .18f}, {A + .80f, h, s * (W + .28f) + .18f}, SF_CONCRETE);
    }
    d.block({u0, low - .3f, -v}, {-A - T, h, v}, grey, 4), d.hard({u0, low - .3f, -v}, {-A - T, h, v}, SF_CONCRETE);
    d.across(-W, W, -A, .30f, h, 1, tiles(TI_BEVEL, 0xebe8e0, .10f)), d.block({-A - T, .3f, -W}, {-A - .01f, h, W}, grey, 4);
    d.block({u0, h, -v}, {u1, h + .34f, v}, pale), d.hard({u0, h, -v}, {u1, h + .34f, v}, SF_CONCRETE);
    d.block({u1, h + .02f, -v + .08f}, {u1 + .04f, h + .32f, v - .08f}, S(RoomSigns::BLUE, M_PLAIN, .4f)), d.sign({u1 + .044f, h + .17f, -.0f}, 1.86f, .28f, {1, 0, 0}, RoomSigns::name[group], .05f);
    for (float s : {-1.f, 1.f}) d.block({-1.0f, h + .02f, s * v}, {1.0f, h + .32f, s * (v + .04f)}, S(RoomSigns::BLUE, M_PLAIN, .4f)), d.sign({0, h + .17f, s * (v + .044f)}, 1.86f, .28f, {0, 0, s}, RoomSigns::name[group], .05f);
    for (int j = 0; j < 3; j++) disc(d.m, {-1.8f + j * 2.2f, h - .008f, 0}, .17f, 10, S(0xfff3dc, M_GLOW, .4f, .14f));
    d.lamp({1.4f, h - .4f, 0}, NEON * .9f, 7);
  }
  // A low oval of glass on ribs of steel; one walks in and out at its cut end. a, b: half its length and width, h its height, all in metres.
  void lens(Dig &d, float low, float a, float b, float h, float cut) {
    const Finish steel = S(0xc3c8ca, M_METAL, .3f, 0, .7f);
    kerb(d, low, .10f, S(0xc9c4b8, M_STONE, .7f, 0, .2f)), keep(d, low);
    runs([&](vec3 p, vec3 q, vec3 out) {  // round the stairs glass in steel
      d.g.st = S(0xb8ccca, M_PANE, .1f, 0, .05f);
      const vec3 lo{std::min(p.x, q.x) - fabsf(out.x) * .006f, .14f, std::min(p.z, q.z) - fabsf(out.z) * .006f}, hi{std::max(p.x, q.x) + fabsf(out.x) * .006f, .98f, std::max(p.z, q.z) + fabsf(out.z) * .006f};
      d.g.bbox(lo, hi, 4 | 8), d.m.st = steel, rod(d.m, {p + vec3{0, 1.0f, 0}, q + vec3{0, 1.0f, 0}}, .024f, .024f, 6);
      for (int j = 0; j <= 4; j++) d.m.cyl(lerp(p, q, j / 4.f), lerp(p, q, j / 4.f) + vec3{0, 1.0f, 0}, .018f, .018f, 5, false);
    });
    const int N = 11, M_ = 10;
    const float x0 = -a * .985f;
    auto at = [&](int i, int j) {
      const float x = lerp(x0, cut, (float)i / N), w = sqrtf(std::max(.0f, 1 - x * x / (a * a))), t = PI * j / M_;
      return vec3{x, powf(std::max(0.f, sinf(t)), .8f) * h * powf(w, .8f), -cosf(t) * b * w};
    };
    const Finish rib = S(0x2b2f33, M_METAL, .4f, 0, .4f);
    for (int i = 0; i < N; i++) {
      d.g.st = S(0xd3e4e6, M_PANE, .08f, 0, .10f);
      for (int j = 0; j < M_; j++) d.g.quad(at(i, j), at(i, j + 1), at(i + 1, j + 1), at(i + 1, j));
      for (int s : {0, M_}) {  // one does not walk through it
        const vec3 e = at(i, s), f = at(i + 1, s);
        const int c = 1 + (int)(fabsf(f.z - e.z) / .5f);
        for (int q = 0; q < c; q++) {
          const vec3 g = lerp(e, f, (float)q / c), l = lerp(e, f, (q + 1.f) / c);
          d.hard({g.x, low - .3f, std::min(g.z, l.z) - .05f}, {l.x, 1.2f, std::max(g.z, l.z) + .05f}, SF_METAL, true);
        }
      }
    }
    d.m.st = rib;  // black ribs that cross each other and leave diamonds between them
    for (int o = 1 - M_; o < N; o += 2)
      for (int turn = 0; turn < 2; turn++) {
        std::vector<vec3> p;
        for (int j = 0; j <= M_; j++)
          if (const int i = o + j; i >= 0 && i <= N) p.push_back(at(i, turn ? M_ - j : j));
        if (p.size() > 1) rod(d.m, p, .026f, .026f, 4);
      }
    std::vector<vec3> rim, spine;  // the silver edge, thick, down to the pavement on both sides and round the back
    for (int j = 0; j <= M_; j++) rim.push_back(at(N, j));
    rim[0].y = rim.back().y = low - .2f;
    d.m.st = steel, rod(d.m, rim, .085f, .085f, 8);
    for (int j : {0, M_}) {
      std::vector<vec3> p;
      for (int i = 0; i <= N; i++) p.push_back(at(i, j) + vec3{0, .05f, 0});
      rod(d.m, p, .06f, .06f, 6);
    }
    for (int i = 0; i <= N; i++) spine.push_back(at(i, M_ / 2) - vec3{0, .06f, 0});
    d.m.st = S(0xf2f6ff, M_GLOW, .4f, .13f), rod(d.m, spine, .016f, .016f, 4);  // a line of light under the ridge
    for (int j = 0; j < 5; j++) {  // five spots in the front edge, over the name
      const vec3 c = at(N, 3 + j) + vec3{.02f, -.10f, 0};
      d.m.st = steel, d.m.cyl(c + vec3{0, .08f, 0}, c, .05f, .06f, 7, false), disc(d.m, c - vec3{0, .001f, 0}, .055f, 7, S(0xffffff, M_GLOW, .4f, .20f));
    }
    const float w = sqrtf(1 - cut * cut / (a * a)), top = h * powf(w, .8f);
    d.block({cut - .03f, top + .06f, -1.0f}, {cut + .03f, top + .36f, 1.0f}, S(RoomSigns::BLUE, M_PLAIN, .4f));
    for (float s : {-1.f, 1.f}) d.sign({cut + s * .034f, top + .21f, 0}, 1.8f, .27f, {s, 0, 0}, RoomSigns::name[group], .05f);
    lineBoard(d, {cut, top + .02f, 0}, linesOf());
    for (float x : {-a * .45f, 0.f, a * .4f}) d.lamp({x, h * .8f, 0}, NEON * 1.3f, 7);
  }
  // Everything round one opening. False: it has no row and gets the plain parapet.
  bool street(int i, Dig &d, float low) {
    const RoomMouthRow &q = ROOM_MOUTH[i];
    const MouthLook &l = roomLooks().mouth[i];
    if (l.style == MS_PLAIN) return false;
    const std::vector<int> on = linesOf();
    float s = q.side > 0 ? -1.f : 1.f;  // the side where nobody walks past, unless the sign would reach into a house there
    if (auto tight = [&](float s) { return housesBy(RoomGraph::world(q, A + .16f, s * (W + .30f)), .80f); }; tight(s) && !tight(-s)) s = -s;
    const vec3 mast{A + .16f, 0, s * (W + .30f)};
    float in = 0;  // the second mast moves towards the steps as far as its sign needs to stay out of a house, at most to where it would stand in the way
    while (l.more & MF_TWO && in < .3f && housesBy(RoomGraph::world(q, A + .16f, -s * (W + .30f - in)), .80f)) in += .05f;
    const vec3 other{mast.x, 0, -s * (W + .30f - in)};
    const bool two = l.more & MF_TWO && !housesBy(RoomGraph::world(q, other.x, other.z), .74f);
    const Finish pale = S(0xc2bcae, M_STONE, .8f, 0, .2f);
    const bool bare = l.more & MF_BARE;
    switch (l.style) {
      case MS_GUIMARD: {
        const bool narrow = (l.more & MF_ARCH) && !strcmp(l.name, "Reaumur - Sebastopol");  // there the sign says only METRO
        guimard(d, low, l.more, narrow ? RoomArt::metroArch : RoomArt::metropolitain, RoomArt::yellow[group], narrow ? 1.27f : 2.26f);
        break;
      }
      case MS_DERVAUX: {
        const Finish iron = S(0x3c5f49, M_METAL, .5f, 0, .2f);
        kerb(d, low, .13f, S(0xb3aca0, M_STONE, .8f, 0, .3f)), keep(d, low);
        bars(d, iron, {{.21f, .014f}, {.89f, .014f}, {1.01f, .020f}}, .12f, 1.0f, .105f, .011f, .024f, 1.47f, 0, .66f);
        lyre(d, iron, .022f, q);
        if (!bare) mapCase(d, 0x23332b, {});
        if (l.more & MF_MAST) redMast(d, mast, on);
        if (l.more & MF_MAST && two) redMast(d, other, on);
        break;
      }
      case MS_CAST: {
        const bool dark = l.more & MF_DARK;
        const Finish iron = S(dark ? 0x2a3330 : 0x4d7f63, M_METAL, .5f, 0, .2f);
        kerb(d, low, .13f, S(0xb3aca0, M_STONE, .8f, 0, .3f)), keep(d, low);
        runs([&](vec3 a, vec3 b, vec3 out) {
          const vec3 e = norm(b - a);
          const float L = len(b - a);
          const int c = std::max(2, (int)roundf(L / .98f));
          for (int j = 0; j <= c; j++) {
            const vec3 p = a + e * (L * j / c);
            if (j & 1 || !j || j == c) d.m.st = iron, turned(d.m, p, {{.045f, .12f}, {.028f, .20f}, {.026f, .92f}, {.045f, .98f}, {.05f, 1.06f}, {.0f, 1.12f}}, 6);
            if (j < c) sheetOf(d, p, p + e * (L / c), out, .15f, .95f, .010f, RoomArt::cast, dark ? 0x6c5f66 : 0xffffff);
          }
          d.m.st = iron, rod(d.m, {a + vec3{0, .98f, 0}, b + vec3{0, .98f, 0}}, .026f, .026f, 6);
        });
        lyre(d, iron, .024f, q), mapCase(d, 0x2c4a3a, {});
        break;
      }
      case MS_NORDSUD: northSouth(d, low); break;
      case MS_MODERN: {
        const Finish iron = l.more & MF_GREY ? S(0xa4aaad, M_METAL, .4f, 0, .5f) : S(0x46573f, M_METAL, .5f, 0, .15f);
        kerb(d, low, .18f, pale), keep(d, low);
        const float wall = q.side > 0 ? 1.f : -1.f;  // the side of the houses
        if (l.more & MF_WAVE)
          wave(d, iron);
        else
          bars(d, iron, {{.27f, .012f}, {.93f, .012f}, {1.02f, .020f}}, .18f, 1.0f, .125f, .010f, .026f, 1.47f, l.more & MF_RUBBLE ? wall : 0);
        if (l.more & MF_RUBBLE) rubble(d, low, wall);
        if (!bare) mapCase(d, l.more & MF_GREY ? 0x6a7073 : 0x2c3a2a, {});
        if (l.more & MF_MAST) ringMast(d, mast, on);
        if (l.more & MF_BAND)
          for (float w : {-1.f, 1.f})
            for (int j = 0; j < 4; j++) {
              const float a = lerp(-A, A, j / 4.f), b = lerp(-A, A, (j + 1) / 4.f), v = w * (W + T * .5f);
              d.m.st = iron, rod(d.m, {{j & 1 ? b : a, .28f, v}, {j & 1 ? a : b, .93f, v}}, .017f, .017f, 4);
            }
        if (l.more & MF_LINE)  // a line of light under the rail, towards the stairs
          for (float w : {-1.f, 1.f}) d.block({-A, .965f, w * (W + .012f)}, {A, .99f, w * (W + .04f)}, S(0xfff4e0, M_GLOW, .4f, .14f));
        break;
      }
      case MS_STEEL: {
        const Finish steel = S(0xb2b8ba, M_METAL, .36f, 0, .7f), gap = S(0x5a5e60, M_METAL, .5f, 0, .3f);
        kerb(d, low, .10f, pale), keep(d, low);
        runs([&](vec3 a, vec3 b, vec3 out) {
          const vec3 e = norm(b - a);
          const float L = len(b - a);
          const int c = (int)roundf(L / 1.18f);
          d.block(a + vec3{0, .10f, 0} - out * .045f, b + vec3{0, 1.02f, 0} + out * .045f, gap, 4);
          for (int j = 0; j < c; j++) d.block(a + e * (L * j / c + .008f) + vec3{0, .13f, 0} - out * .055f, a + e * (L * (j + 1) / c - .008f) + vec3{0, .99f, 0} + out * .055f, steel);
          d.m.st = steel, rod(d.m, {a + vec3{0, 1.04f, 0}, b + vec3{0, 1.04f, 0}}, .055f, .055f, 8);
        });
        mapCase(d, 0x8a9093, {});
        break;
      }
      case MS_STONE: balustrade(d, low, l.more);
        if (!bare) mapCase(d, 0x3a4038, {}, l.more & MF_LAMP ? 0.f : .06f);
        break;
      case MS_SPEARS:
        spears(d, low, l.more);
        if (!bare) mapCase(d, 0x17191c, {}, .5f);
        if (l.more & MF_ARCH) column(d, mast, 3.4f, S(0x1b1d20, M_METAL, .45f, 0, .25f)), globe(d, mast, 3.62f, .22f), lineBoard(d, mast + vec3{0, 2.9f, 0}, on);
        break;
      case MS_FLANKS: flanks(d, low, l.more); break;
      case MS_SLOPES: slopes(d, low, l.more); break;
      case MS_GATES: punched(d, low, false); break;
      case MS_CANOPY: punched(d, low, true); break;
      case MS_LENS: lens(d, low, 6.6f, 2.75f, 2.95f, 4.3f); break;
      case MS_GLASS: glassRail(d, low, l.more, s); break;
      case MS_BEADS: beads(d, low); break;
      case MS_SHELTER: shelter(d, low); break;
      case MS_BOW: bow(d, low, l.more, !housesBy(RoomGraph::world(q, -A - T - .5f, 0), 1.2f)); break;
      case MS_HOUSE: house(d, low, q.side); break;
      case MS_PORTAL: portal(d, low); break;
      case MS_PILLARS: pillars(d, low); break;
      case MS_BAY: bay(d, low, l.more); break;
      case MS_BLOCKS: blocks(d, low); break;
      default: break;
    }
    if (l.more & (MF_M | MF_TEAL)) ringMast(d, mast, on, l.more & MF_TEAL);
    if (l.more & MF_RED) redMast(d, mast, on);
    if (l.more & MF_RED && two) redMast(d, other, on);
    if (l.more & MF_TOTEM) totem(d, mast + vec3{0, 0, s * .10f}, on);
    if (l.more & MF_FLAG) flagMast(d, mast, on);
    if (l.more & MF_GLOBE) column(d, mast, 3.3f, S(0x25282b, M_METAL, .45f, 0, .25f)), globe(d, mast, 3.5f, .20f);
    // studs under the soles before the first step, laid on the pavement as it lies; where the setts of a square or the sand of a park cover it, they lie on those
    float up = .008f;
    for (float v : {-1.5f, -.7f, 0.f, .7f, 1.5f})
      for (float u : {A + .2f, A + 1.f})
        if (const vec2 p = RoomGraph::world(q, u, v); true)
          if (const int g = city().soilAt(p.x, p.y); g == City::COVER + Paris::SQUARE || g == City::COVER + Paris::PARK) up = .045f;
    auto y = [&](float u, float v) {
      const vec2 p = RoomGraph::world(q, u, v);
      return std::max(terrainY(p.x, p.y) - q.y - CURB, u < A + .2f ? 0.f : -9.f) + up;
    };
    d.m.st = S(0xffffff, M_SIGN, .6f);
    for (int j = 0; j < 2; j++) {
      const float v0 = j ? 0 : -W + .04f, v1 = j ? W - .04f : 0;
      d.m.quadUV({A + .36f, y(A + .36f, v0), v0}, {A + .36f, y(A + .36f, v1), v1}, {A + .78f, y(A + .78f, v1), v1}, {A + .78f, y(A + .78f, v0), v0}, RoomArt::studs);
    }
    return true;
  }
  bool farStreet(int i, Dig &d) {  // the same from afar, in a few boxes
    const RoomMouthRow &q = ROOM_MOUTH[i];
    const MouthLook &l = roomLooks().mouth[i];
    if (l.style == MS_PLAIN) return false;
    const float s = q.side > 0 ? -1.f : 1.f;
    const Finish dark = S(0x26282a, M_PLAIN, .9f);
    const unsigned c = l.style == MS_GUIMARD ? 0x55806c : l.style == MS_DERVAUX || l.style == MS_CAST || l.style == MS_NORDSUD ? 0x5a7364 : l.style == MS_MODERN ? (l.more & MF_GREY ? 0x9aa0a2 : 0x6a7362) : l.style == MS_STEEL || (l.style == MS_FLANKS && l.more & MF_GREY) ? 0xa8aeb0 : l.style == MS_GATES || l.style == MS_CANOPY ? 0x9aa0a2 : l.style == MS_GLASS ? (l.more & MF_RIBS ? 0xa3c4b8 : 0xb9c6c5) : l.style == MS_BEADS ? 0xb0b5b8 : l.style == MS_SHELTER ? 0x55806c : l.style == MS_SPEARS ? (l.more & MF_GREY ? 0x8f9598 : 0x3a3c40) : l.style == MS_BOW ? 0xc2cfcd : l.style == MS_BLOCKS ? 0xc6cccb : l.style == MS_BAY && l.more & MF_DARK ? 0x6e4034 : 0xc4bba6;
    const bool roofed = l.style >= MS_HOUSE;
    const float h = l.style == MS_HOUSE ? 2.9f : l.style == MS_PORTAL ? 3.5f : l.style == MS_PILLARS ? 3.05f : l.style == MS_BAY ? (l.more & MF_DARK ? 3.25f : 3.9f) : l.style == MS_BLOCKS ? 2.85f : l.style == MS_BOW ? 1.30f : l.style == MS_GATES || l.style == MS_CANOPY ? 1.92f : l.style == MS_STONE || l.style == MS_FLANKS || l.style == MS_SLOPES ? .95f : .72f, v = W + (roofed ? .4f : T);
    const Finish f = S(c, l.style == MS_STONE || roofed ? M_STONE : M_METAL, .7f, 0, .2f);
    d.block({-A - T, -.6f, -v}, {-A, h, v}, f, 4);
    for (float w : {-1.f, 1.f}) d.block({-A, -.6f, w * W}, {A, h, w * v}, f, 4);
    if (roofed) {
      d.block({-A - .5f, h, -v - .3f}, {A + .6f, h + .16f, v + .3f}, f);
      if (l.style == MS_HOUSE) d.block({A, h, s > 0 ? -v : -v - 1.75f}, {A + .3f, h + 1.0f, s > 0 ? v + 1.75f : v}, f, 4), d.block({A - 1.5f, -.6f, s * v}, {A + .33f, h, s * (v + 1.75f)}, f, 4);
    }
    d.face({-A, -.02f, -W}, {A, -.02f, -W}, {A, -.02f, W}, {-A, -.02f, W}, {0, 1, 0}, dark);
    if (!roofed && l.style != MS_LENS && l.style != MS_FLANKS && !(l.more & MF_BARE)) d.block({-A - .14f, .9f, -.7f}, {-A - .02f, 2.5f, .7f}, S(l.style == MS_GUIMARD ? 0x2f6a4c : 0x39443e, M_METAL, .5f));
    if (l.style == MS_GUIMARD && (l.more & MF_ARCH)) {
      for (float w : {-1.f, 1.f}) d.block({A - .05f, 0, w * 1.24f - .05f}, {A + .05f, 3.7f, w * 1.24f + .05f}, f, 4), d.m.st = S(0xff5a14, M_GLOW, .35f, .15f), d.m.box({A + .06f, 3.55f, w * .58f}, {.10f, .15f, .10f});
      d.block({A - .04f, 2.66f, -1.1f}, {A + .04f, 3.06f, 1.1f}, S(0xd9c46c, M_PLAIN, .5f));
    }
    if (l.style == MS_BOW && l.more & MF_HOLES) d.block({-A - .2f, 3.0f, -W - .4f}, {A + .8f, 3.2f, W + .4f}, S(0x2fa9ae, M_METAL, .5f));
    if (l.style == MS_CANOPY) d.block({-A - .55f, 3.02f, -W - .63f}, {A + 1.0f, 3.18f, W + .63f}, S(0xc6d0cc, M_METAL, .4f));
    if (l.style == MS_GATES) d.block({-A - .30f, 2.72f, -1.30f}, {-A - .20f, 3.68f, 1.30f}, S(0x4a3a30, M_METAL, .5f));
    if (l.style == MS_NORDSUD) d.block({-A - .14f, 2.70f, -1.18f}, {-A - .04f, 3.11f, 1.18f}, S(0x9c1a20, M_METAL, .4f));
    if (l.style == MS_BEADS)  // the two crowns
      for (int j = 0; j < 2; j++) {
        const float u = j ? -A * .5f : A * .5f, h_ = j ? 1.1f : 1.35f;
        for (float w : {-1.f, 1.f}) d.block({u + (j ? -A * .5f : A * .5f) - .05f, 0, w * 1.18f - .05f}, {u + (j ? -A * .5f : A * .5f) + .05f, 2.5f, w * 1.18f + .05f}, f, 4);
        d.m.st = S(j ? 0x3a62c4 : 0xe07a2a, M_GLOW, .3f, .012f), d.m.ball({u, 2.55f, 0}, {A * .48f, h_, 1.2f}, 8, 5);
      }
    if (l.style == MS_SHELTER) {
      for (float u : {A, -A})
        for (float w : {-1.f, 1.f}) d.block({u - .05f, .6f, w * 1.2f - .05f}, {u + .05f, 2.8f, w * 1.2f + .05f}, f, 4);
      const Finish glass = S(0xd0dacb, M_PLAIN, .5f);
      for (float up : {-1.f, 1.f})
        for (float w : {-1.f, 1.f}) d.face({-A - .4f, 2.62f, 0}, {A + .9f, 2.62f, 0}, {A + .9f, 3.05f, w * 1.8f}, {-A - .4f, 3.05f, w * 1.8f}, {0, up, 0}, glass);
      d.block({A + .06f, 2.16f, -1.0f}, {A + .14f, 2.55f, 1.0f}, S(0xd9c46c, M_PLAIN, .5f));
    }
    if (l.more & MF_FLAG) d.block({A + .11f, 0, s * (W + .30f) - .05f}, {A + .21f, 4.3f, s * (W + .30f) + .05f}, S(0xaab0b2, M_METAL, .45f), 4), d.block({A + .75f, 3.5f, s * (W + .30f) - .28f}, {A + .81f, 4.35f, s * (W + .30f) + .28f}, S(0x35c5d2, M_GLOW, .4f, .03f));
    if (l.more & MF_TOTEM) d.block({A + .09f, 0, s * (W + .40f) - .25f}, {A + .23f, 4.3f, s * (W + .40f) + .25f}, S(0x35c8c6, M_GLOW, .4f, .030f));
    if (l.more & MF_GLOBE) d.block({A + .11f, 0, s * (W + .30f) - .05f}, {A + .21f, 3.3f, s * (W + .30f) + .05f}, S(0x25282b, M_METAL, .45f), 4), d.m.st = S(0xfff0d2, M_GLOW, .4f, .14f), d.m.box({A + .16f, 3.5f, s * (W + .30f)}, {.17f, .17f, .17f});
    if (l.more & (MF_MAST | MF_M | MF_RED | MF_TEAL)) {
      const bool red = l.more & MF_RED || (l.style == MS_DERVAUX && !(l.more & MF_M));
      for (int j = 0; j < (l.more & MF_TWO ? 2 : 1); j++) {
        const float z = (j ? -s : s) * (W + .30f);
        d.block({A + .11f, 0, z - .05f}, {A + .21f, red ? 3.8f : 3.5f, z + .05f}, S(red ? 0x2f4a3a : 0xaab0b2, M_METAL, .45f), 4);
        if (red) d.block({A + .11f, 2.78f, z - .66f}, {A + .21f, 3.42f, z + .66f}, S(0x9c1a20, M_METAL, .4f)), d.m.st = S(0xfff0d2, M_GLOW, .4f, .14f), d.m.box({A + .16f, 4.0f, z}, {.19f, .19f, .19f});
        else d.m.st = S(l.more & MF_TEAL ? 0x35c5d2 : 0xffd21c, M_GLOW, .4f, .07f), d.m.box({A + .16f, 4.05f, z}, {.05f, .34f, .30f});
      }
    }
    if (l.style == MS_LENS) {
      const Finish glass = S(0x9fb2b6, M_METAL, .25f, 0, .4f);
      const float a = 6.6f, b = 2.75f;
      for (int j = 0; j < 8; j++) {
        auto P = [&](float x, float t) { const float w = sqrtf(std::max(0.f, 1 - x * x / (a * a))); return vec3{x, sinf(t) * 2.95f * w, -cosf(t) * b * w}; };
        const float x0 = lerp(-a, 4.3f, j / 8.f), x1 = lerp(-a, 4.3f, (j + 1) / 8.f);
        for (int e = 1; e < 5; e++) d.face(P(x0, PI * e / 6), P(x1, PI * e / 6), P(x1, PI * (e + 1) / 6), P(x0, PI * (e + 1) / 6), {0, sinf(PI * (e + .5f) / 6), -cosf(PI * (e + .5f) / 6)}, glass);
      }
    }
    return true;
  }
};
vec4 RoomLook::pattern() const { return has('D') ? RoomArt::diamondBand : row && row->skirt == TC_BROWN ? RoomArt::brownBand : RoomArt::frieze; }
static vec4 stallPaper(int n, bool magazine) { return RoomArt::paper.empty() ? vec4{} : magazine ? RoomArt::magazine[n % 8] : RoomArt::paper[n % 6]; }
static vec4 stallMenu() { return RoomArt::menu; }
static void hallPicture(Paint &p, int i) { RoomArt::scene(p, i); }
