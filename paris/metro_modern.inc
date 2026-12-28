// ============================================================================
//  THE METRO OF PARIS: THE HALLS OF 1998 AND AFTER
//     Line 14 was dug wider and higher than all the others, and its platforms
//     are great rooms of panels, concrete and light instead of white tiles.
//     One row for each of them, in codes; metro_modern_kit.inc builds them all
//     from the same parts. What hangs on their walls stands in HALL_LOOK like
//     everywhere (vault M). Metres, heights above the platforms.
// ============================================================================
struct ModernHall {
  const char *name;
  float right, left;       // from the middle to the walls on either side. The ground beside every one of them is free, see rooms.py
  float spring, crown;     // how high the walls stand before the ceiling begins to bend, and its highest place
  char roof;               // b a barrel of panels, s a smooth one, x vaults that cross over every bay, q level, of white squares, c level concrete with deep recesses, d dark fins with strips of light across, h level concrete that is rounded down to the walls
  unsigned top;            // its colour
  const char *on;          // what is on it: j joints that stagger, i thin lines by threes, d rows of dark discs, p points of light, l pools of light that climb it, n narrow bands
  float mid;               // the walls have a lower storey up to here, and an upper one above it
  char low, high;          // what those are of: p enamel, b the same as smooth as a mirror, t pale tiles, w upright boards of wood, s sheets with seams across
  unsigned cLow, cHigh;
  float bay;               // width of a sheet
  char rib;                // every fifth metre: s a thin silver post, g a broad grey one, o one that bows into the hall where the vault begins, - none
  unsigned cRib;
  char hoop;               // over the tracks, from one row of doors to the other: s single, p by twos, b a long beam instead, - none
  unsigned iron;
  float peak;              // how high they reach
  char floor;              // s salmon squares with fields of cream between dark lines, c the same with bands of cream across, k with a dark strip in the band, m salmon with a margin of cream, g grey flags with a pale lane, o dark and polished with black strips across, r long grey slabs that stagger, t grey with rings of small cream stones
  unsigned stone, band;
  char cove;               // c light behind a ledge where the vault begins, w a line of light on the wall above the lower storey, - neither
  const char *end;         // at the near end and at the far one: g a passage behind glass across the tracks, a the same behind a dark round frame, b in blue light, m dark, p behind an arch in a wall with pink stripes; - a plain wall
  const char *more;        // what only it has: A a thick arch of concrete across, k a lower part with deep white squares and round columns at the far end, C giant columns, G a garden beyond one track, D a red cabinet in a round drum, R red light at one of the doors, B the doors are closed up to the ceiling, N its name on the glass for those who sit in the train
};
static const ModernHall MODERN[] = {
    {"Pont Cardinet", 8.4f, 8.4f, 6.4f, 6.4f, 'c', 0xb7b4ac, "", 2.75f, 'b', 'b', 0x7f7669, 0x8b8375, 1.25f, 's', 0xb9bdc0, 's', 0x1c1d1f, 4.5f, 't', 0xb1ada4, 0xe6dfcd, 'w', "gg", "N"},
    {"Saint-Lazare", 8.4f, 8.4f, 3.9f, 7.4f, 'b', 0xf0efe9, "j", 2.75f, 'p', 'p', 0xdfddd5, 0xeeece4, 1.20f, '-', 0, 'b', 0x1c1c1e, 3.3f, 'g', 0x8f908d, 0xdcd8cc, 'c', "a-", "kRN"},
    {"Madeleine", 8.4f, 8.4f, 3.9f, 7.6f, 'b', 0xf2f1ec, "jid", 2.75f, 'p', 'p', 0xe4e2da, 0xf0eee7, 1.50f, '-', 0, 's', 0x1a1b1d, 4.6f, 's', 0xca927d, 0xe9dfca, 'c', "-m", "AN"},
    {"Pyramides", 8.4f, 8.4f, 3.45f, 5.35f, 'b', 0xf0efea, "p", 2.75f, 'p', 'p', 0xe6e3da, 0xf1efe8, 1.50f, 'o', 0xe9e7df, 'p', 0x232427, 4.3f, 's', 0xda9981, 0xe9dfca, 'c', "--", "AN"},
    {"Chatelet", 8.4f, 8.4f, 4.65f, 6.35f, 'b', 0xf1f0ea, "n", 2.45f, 't', 'w', 0xe8e4d8, 0xab7856, 1.00f, 'o', 0xdedbd2, 'p', 0x26282b, 4.2f, 'c', 0xd6957b, 0xe9dfca, 'c', "b-", "N"},
    {"Gare de Lyon", 5.9f, 10.4f, 2.9f, 5.35f, 'h', 0xb9b6ad, "", 2.75f, 'p', 'p', 0xe4e2da, 0xe4e2da, 1.00f, '-', 0, 's', 0xb4b8ba, 3.85f, 's', 0xda9981, 0xe9dfca, '-', "--", "GDN"},
    {"Bercy", 8.4f, 8.4f, 5.15f, 5.15f, 'q', 0xecebe5, "", 2.75f, 'p', 'p', 0x9a9c9b, 0xb4b5b2, 1.25f, '-', 0, 'p', 0x2a2c2f, 5.05f, 'c', 0xdc9b80, 0xe9dfca, 'w', "gg", "N"},
    {"Cour Saint-Emilion", 8.4f, 8.4f, 5.15f, 5.15f, 'q', 0xf1f0eb, "", 2.75f, 'p', 'w', 0xe2dfd6, 0x7d4c34, 1.25f, '-', 0, 's', 0xa9adaf, 4.5f, 'k', 0xd08c72, 0xe9dfca, 'w', "gg", "RN"},
    {"Bibliotheque Francois Mitterrand", 10.4f, 10.4f, 4.2f, 8.4f, 'x', 0xe9e4d8, "", 2.45f, 'p', 'p', 0xe9dfca, 0xe6d9c0, 1.875f, '-', 0, '-', 0, 0, 'm', 0xd6957b, 0xe9dfca, '-', "gp", "CN"},
    {"Olympiades", 8.4f, 8.4f, 3.5f, 7.0f, 's', 0xeceae3, "l", 2.75f, 's', 's', 0xe9e8e2, 0xe9e8e2, 5.0f, 'g', 0x8d8f8f, 's', 0xb9bdc0, 4.5f, 'o', 0x6d6e6e, 0xc98f86, 'c', "gg", "N"},
    {"Maison Blanche", 7.2f, 7.2f, 3.65f, 3.65f, 'd', 0x2b2c2f, "", 2.75f, 'p', 'p', 0xe4ded2, 0xe4ded2, 1.25f, '-', 0, '-', 0, 0, 'r', 0xb9b6ad, 0x8f8f8c, '-', "--", "BN"},
};
static const ModernHall *modernLook(const char *name) {
  for (auto &q : MODERN)
    if (!strcmp(name, q.name)) return &q;
  return nullptr;
}
static const ModernHall *modernHall(int stn) {  // null for every other hall
  static const std::vector<const ModernHall *> all = [] {
    std::vector<const ModernHall *> o(sizeof RAIL_STN / sizeof *RAIL_STN, nullptr);
    for (size_t i = 0; i < o.size(); i++)
      if (!strcmp(RAIL_LINE[RAIL_STN[i].line].name, "14")) o[i] = modernLook(RAIL_STN[i].name);
    return o;
  }();
  return stn >= 0 && stn < (int)all.size() ? all[stn] : nullptr;
}
static float modernReach(int stn) {  // from the middle to its farther wall
  const ModernHall *q = modernHall(stn);
  return q ? std::max(q->right, q->left) : 0;
}
static constexpr float GARDEN_END = 47;  // beyond that the passage to the street lies close beside the hall, and high up: there the wall comes in as near as on the other side
static float modernLeft(const ModernHall &q, float u) { return strchr(q.more, 'G') && u > GARDEN_END ? -q.right : -q.left; }
static bool modernLevel(const ModernHall &q) { return strchr("qcdh", q.roof) != nullptr; }
