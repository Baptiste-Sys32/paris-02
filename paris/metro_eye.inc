// ============================================================================
//  BELOW, THROUGH HIS OWN EYES
//     From the stairs down to the stairs up, in halls, on platforms and in the
//     trains, the game is seen through the eyes of the player, and all he can do
//     there is walk, run, look around, get on and off trains and sit down. The street
//     keeps its cameras. This file is read twice: first what the cars, the player and
//     the police have to know, later (METRO_EYE_BODY) how it is done.
// ============================================================================
#ifndef METRO_EYE_BODY
struct Snap;
struct View;
struct MetroEye {
  static constexpr float H = 1.62f, NEAR_ = .08f, FOV = 1.12f, WIDE = 1.76f;  // his eyes over the floor; the near plane; how much he sees up and down, and at most from left to right
  static constexpr float DOWN = .55f, UP = .22f, GLIDE = .5f;  // so deep on the stairs it begins, so near the street again it ends; seconds the camera takes into his head and out of it
  static constexpr float SIT = 1.15f;  // his eyes over the floor when he sits
  bool use = true;     // the tests switch it off, to compare
  bool in = false;     // he is below: what he may do there
  float w = 0;         // 1 the camera is in his head, 0 behind him
  float easy = 0;      // seconds in which he still loses the speed he came down the stairs with
  float home = 0;      // seconds he goes on walking to the edge of the platform, to climb up there
  bool mouse = false;  // has the mouse ever been moved? Without one left and right turn his head
  long tape = 0;       // up to here nothing is replayed: he was below
  bool sits = false;   // on a seat of a train or of a platform
  bool seated = false;  // his eyes have arrived there, and the rest of him, seen by nobody, is on the seat too: whoever wants to get to him finds him there
  bool eyes() const { return w > .85f; }  // so far in that nothing of him may be drawn

  void step(float dt);                             // one tick: is he below?
  bool below(vec3 p, bool was) const;              // may a man at p be called below? was: he has been so far
  bool see(View &v, const Snap &s, float dt, float &yaw, float &pitch);  // puts the camera into his head. True as long as it is not all outside
  bool turn(float &yaw, float &pitch, float mx, float my);               // the mouse
  void shadow(const Snap &s, const View &v);      // all there is of him in his own eyes
  vec3 uphill(vec3 w) const;                       // which way he goes while he wants to get up from the track
  template <class L> bool climb(bool key, L &l);   // SPACE: can he pull himself up on the platform here?
  bool shore(vec3 p, vec3 &to) const;              // is he on the track of a station? to: the way to the platform beside him, as long as it is far
  bool lost() const;                               // out of all rooms, somewhere in a tunnel: only there R still brings him back to the street
  void net(float dt);                              // back on firm ground, whoever falls through a hole or gets into the ground beside the rooms
  bool room(vec3 p, float &y) const;               // is he in a room there, between its walls? y: the height of its floor by the table
  void rise();                                     // off the seat, to where he stood
  vec3 lead(vec3 p, vec3 to);                      // the police go where he went, not through walls
  bool sitting(bool key, float want);             // F: he sits down where he can, and gets up again; so he does when he wants to walk
  bool mine(int line, int train, int car, int place) const {  // that seat of a train is his: for nobody else, as long as the train is about
    for (auto &k : kept)
      if (k.line == line && k.train == train && k.car == car && k.place == place) return true;
    return false;
  }
  void stay(View &v, vec3 p, double now, float dt);  // keeps the camera outside him in the room at p. now: the clock of the trains
  static float ceiling(vec3 p);                    // how high the room at p is over the rail, the floor or the step, as a height; far up where there is none
  static float stoop(const Snap &s);               // how far he has to duck in the doorway of a train
  static bool poles(const Rolling &q, int cab, vec3 &l, float r);  // moves somebody out of the bars that stand in the doorways of a train
  static int gate(vec3 p, float R);                       // the opening, or the door of a hall on the street, that reaches within R of p; else -1
  static bool topStep(int m, vec3 p, float r, vec3 &n, float &d, const vec3 *mid = nullptr);  // wheels end there at the first step: the way back for something r wide at p, and how far. mid: of the vehicle p is part of
  static bool stop(vec3 &p, float r, vec3 &n);                      // the same for a bike: moves p back

 private:
  vec3 at;               // where he was at the last picture
  int ride = -1;         // and in which car
  double metro = 0;
  float lag = 0, rate = 0, phase = 0, pace = 0, dip = 0, roof = 9;
  std::vector<vec3> trail;  // where he went since the street
  struct Chair {
    int line, train, car, place, ride;  // ride: -1 a bench
    vec3 eye;                           // in the frame of the car
    float yaw;                          // away from the back
    vec3 on, by;                        // his feet when he sits, and where he stood before
  } seat{};
  std::vector<Chair> kept;
  vec3 gaze{1, 0, 0};
  float down = 0, turnT = 0, askT = 0;  // down: 1 his eyes are at the seat
  std::vector<vec3> firm;               // where he last stood well below, the newest at the end
  float astray = 0;                     // seconds in which he has been nowhere
  float hand = 9, tilt = 0, tiltV = 0, dive = 0;  // seconds since the mouse moved; so far his eyes are turned down the stairs he walks down, how fast that changes, and how far it goes on these
  float swing = 0, side = 0;            // so far the camera outside him is turned round him, and has to be, where a wall is right behind it
  bool chair(Chair &o) const;           // a free seat before him
  static bool due(int line, int train, int car, int place);  // is somebody on his way to that seat?
  static float slope(vec3 p, vec3 way);                      // how steep the stairs at p are for somebody who walks that way, below 0 down
};
static MetroEye gEye;
int MetroEye::gate(vec3 p, float R) {
  if (NEW_YORK || !gMetro.runs) return -1;
  const RoomGraph &g = roomGraph();
  for (int k = 0; k < 4; k++) {  // openings lie in squares by their middle, which may be the one next door
    const int c = MetroRooms::at(p.x + (k & 1 ? 3 + R : -3 - R), p.z + (k & 2 ? 3 + R : -3 - R));
    if (c < 0) continue;
    for (int m : metroRooms().cell[c])
      if (const RoomMouthRow &q = ROOM_MOUTH[m]; g.mouth[m] && len(vec2{p.x - q.x, p.z - q.z}) < 3 + R && p.y > q.y - 2 && p.y < q.y + 3) return m;
  }
  return -1;
}
bool MetroEye::topStep(int m, vec3 p, float r, vec3 &n, float &d, const vec3 *mid) {
  const RoomMouthRow &q = ROOM_MOUTH[m];
  const vec2 l = RoomGraph::local(q, {p.x, p.z});
  const float edge = (q.kind ? .25f : 2.95f) + r;  // a door: just before it
  if (p.y > q.y + 1.6f || fabsf(l.y) > 1.25f || l.x > edge || l.x < edge - (q.kind ? 1.6f : 5.9f)) return false;
  n = yawDir(q.yaw), d = edge - l.x;
  if (mid && !q.kind) {  // a long nose reaches in over the parapet: back to where the rest of it is, or the pillar would hold it for ever
    const vec2 c = RoomGraph::local(q, {mid->x, mid->z}), s = RoomGraph::right(RoomGraph::dirOf(q.yaw));
    const float side = fabsf(c.y) - 1.25f, back = -2.95f - c.x, front = c.x - 2.95f;
    const float sy = c.y < 0 ? -1.f : 1.f;
    if (side > front && side > back)
      n = vec3{s.x, 0, s.y} * sy, d = 1.25f - l.y * sy;
    else if (back > front)
      n = n * -1.f, d = l.x + 2.95f;
  }
  return true;
}
bool MetroEye::stop(vec3 &p, float r, vec3 &n) {
  const int m = gate(p, r);
  float d;
  if (m < 0 || !topStep(m, p, r, n, d)) return false;
  p += n * d;
  return true;
}
bool MetroEye::poles(const Rolling &q, int cab, vec3 &l, float r) {
  if (NEW_YORK) return false;
  bool hit = false;
  const float side = q.kind == CK_MI09 ? .45f : q.kind == CK_MF67 && q.look ? .38f : 0;  // two in a doorway, or one in the middle; look 0 is line 3
  const float along = q.kind == CK_MF77 && q.look != 3 ? .43f : 0;                       // or two one after the other, but not on line 13
  const float thick = q.kind == CK_MF19 ? .06f : .02f;                                   // three strands round one
  for (int i = 0; i < q.doors; i++)
    for (float e : {-1.f, 1.f}) {
      const float x = l.x - q.door(i, cab) - e * along, y = l.z - e * side, d = sqrtf(x * x + y * y), R = r + thick;
      if (d >= R || d < 1e-4f) continue;
      const float u = fabsf(x), v = fabsf(y), k = R / d - 1, a = 1.2f * sgn(x * y) * (u > v ? 1 - v / u : u / v - 1);  // a little to the side, so that nobody stands before it for ever
      l.x += (x - y * a) * k, l.z += (y + x * a) * k;
      hit = true;
    }
  return hit;
}
#else
// ---- is he below? ----
// Everything under the street but the catacombs counts, on the stairs from a certain step on; in the open the halls, the ways and the platforms of the viaducts, and every train.
bool MetroEye::below(vec3 p, bool was) const {
  if (NEW_YORK || !use || !gMetro.runs) return false;
  if (gTrains.ride >= 0) return true;
  const RoomGraph &g = roomGraph();
  const int bits = gMetro.bits(p.x, p.z);
  if (const RoomGraph::Here h = g.find(p); h.kind == RoomNode::HALL) {
    const RoomHallRow &q = ROOM_HALL[h.i];
    if (!q.kind) return gMetro.under(p);
    const vec2 l = RoomGraph::local(q, {p.x, p.z});
    return std::min(q.hl - fabsf(l.x), q.hw - fabsf(l.y)) > (was ? .3f : .75f);
  } else if (h.kind == RoomNode::PLATFORM) {
    if (RAIL_STN[h.i].air && p.y < RAIL_STN[h.i].y + 1.2f && p.y > RAIL_STN[h.i].y - 1.6f && fabsf(MetroMap::local(gMetro.stn[h.i], p.x, p.z).y) < 10) return true;
  } else if (h.kind == RoomNode::WAY && (g.airy[h.i] || !(bits & 1)))
    return true;
  if (!(bits & 7) || gMetro.catacomb(p) || !gMetro.under(p)) return false;
  return !gMetro.open(p.x, p.z) || p.y < terrainY(p.x, p.z) - (was ? UP : DOWN);
}
float MetroEye::ceiling(vec3 p) {
  if (gTrains.ride >= 0) return 1e9f;
  const RoomGraph &g = roomGraph();
  const RoomGraph::Here h = g.find(p);
  const vec2 q{p.x, p.z};
  if (h.kind == RoomNode::HALL) return ROOM_HALL[h.i].y + RoomGraph::topOf(ROOM_HALL[h.i]);
  if (h.kind == RoomNode::WAY && h.cell >= 0) {
    const RoomGraph::Cell &c = g.cell[h.i][h.cell];
    if (const float y = c.floor(q); p.y < y + 1.2f) return std::max(y, p.y) + RoomGraph::vault(std::max(0.f, c.w - fabsf(c.across(q))));  // else it is the way below his
  }
  return 1e9f;
}
float MetroEye::stoop(const Snap &s) {
  float most = 0;
  for (auto &c : gTrains.car) {
    const bool his = s.ride >= 0 && MetroNow::key(c.line, c.train, c.car) == s.ride;
    if (!his && c.open <= 0) continue;
    const Rolling &q = gMetro.line[c.line].of(c.train);
    const vec3 l = (his ? MetroNow::poseOf(s.ride, s.metro) : c.P).in(s.pos);
    if (fabsf(l.x) > q.reach(c.cab()) || fabsf(l.z) > 2 || fabsf(l.y - q.floor) > .6f) continue;
    const float head = TrainMp05::has(q.kind) ? Sisters::HEAD : q.kind == CK_MF67 ? Mf67::HEAD : q.kind == CK_MF77 ? Mf77::HEAD : q.kind == CK_MF19 ? Mf19::IN : TrainArt::has(q.kind) ? TrainArt::HEAD : q.kind == CK_MI09 ? MI_DOOR : liveryOf(q.kind).head;  // lower edge of the side over the doorways
    const float d = fabsf(l.z) - (q.in + q.out) * .5f + .04f, need = l.y + H + .16f - head;
    for (int i = 0; i < q.doors && need > 0; i++)
      most = std::max(most, need * (1 - smooth(-.25f, .35f, fabsf(l.x - q.door(i, c.cab())) - q.dw)) * (d < 0 ? 1 - smooth(.1f, 1, -d) : (1 - smooth(.1f, .55f, d)) * (his ? 1.f : sat(c.open * 3))));
  }
  return most;
}
bool MetroEye::shore(vec3 p, vec3 &to) const {
  if (gTrains.ride >= 0) return false;
  for (int i : gTrains.open) {
    const MetroStation &s = gMetro.stn[i];
    const vec2 l = MetroMap::local(s, p.x, p.z);
    if (p.y > s.y - .5f || p.y < s.y - 2 || fabsf(l.x) > s.half - .3f || !s.onTrack(l.y, .3f)) continue;
    const vec2 e = MetroMap::place(s, l.x, s.ashore(l.y, .6f));
    to = {e.x - p.x, 0, e.y - p.z};
    return len(to) > .05f;
  }
  return false;
}
void MetroEye::step(float dt) {
  const bool was = in;
  in = hero.veh < 0 && hero.mode != PM_ENTER && below(hero.p, in);
  sits = sits && in && hero.mode == PM_FOOT && !hero.dead && !hero.busted && player.act == Player::A_MOVE && gTrains.ride == seat.ride;
  kept.erase(std::remove_if(kept.begin(), kept.end(), [](const Chair &k) { return std::none_of(gTrains.car.begin(), gTrains.car.end(), [&](const MetroNow::Car &c) { return c.line == k.line && c.train == k.train; }); }), kept.end());
  easy = std::max(0.f, easy - dt), home = in ? std::max(0.f, home - dt) : 0;
  if (!sits) rise();
  else if (seated || down >= 1) {
    seated = true;
    hero.p = (seat.ride >= 0 ? MetroNow::poseOf(seat.ride, gTrains.clock) : CarPose()).at(seat.on);
  }
  if (!in) {
    if (!trail.empty() && len(hero.p - trail[0]) > 12) trail.clear();
    return;
  }
  if (!was) player.aiming = false, player.holdT = 0, player.idleClip = -1;
  if (hero.mode == PM_RAGDOLL && gTrains.ride < 0 && W.ground(hero.p.x, hero.p.z, hero.p.y + .3f).y < hero.p.y - 8) return;  // no way for anybody to follow, see net()
  if (trail.empty() || len(hero.p - trail.back()) > 30) {
    trail.clear();
    if (const int m = gate(hero.p, 1); m >= 0)  // from before the first step on
      if (const vec2 o = RoomGraph::world(ROOM_MOUTH[m], 4.3f, 0); true) trail.push_back({o.x, ROOM_MOUTH[m].y, o.y});
    trail.push_back(hero.p);
  }
  if (gTrains.ride < 0 && len(hero.p - trail.back()) > .8f) trail.push_back(hero.p);
  if (trail.size() > 600) trail.erase(trail.begin(), trail.begin() + 200);
  if (vec3 to; player.act == Player::A_MOVE && home <= 0 && hero.mode == PM_FOOT && shore(hero.p, to)) gDash.hint("[SPACE] Climb back up to the platform", .4f);
}
bool MetroEye::lost() const { return gTrains.ride < 0 && roomGraph().find(hero.p).kind < 0; }
// ---- the net below everything ----
bool MetroEye::room(vec3 p, float &y) const {
  const RoomGraph &g = roomGraph();
  const RoomGraph::Here h = g.find(p);
  if (h.kind == RoomNode::HALL) y = ROOM_HALL[h.i].y;
  else if (h.kind == RoomNode::WAY && h.cell >= 0) y = g.cell[h.i][h.cell].floor({p.x, p.z});
  else if (h.kind == RoomNode::PLATFORM) {
    const MetroStation &s = gMetro.stn[h.i];
    const float v = MetroMap::local(s, p.x, p.z).y;
    if (gSight.cell.empty()) gSight.sort();
    if (const int k = gSight.home[h.i]; k >= 0 && fabsf(v) > railRoom(RAIL_PART[k], s.gap, gMetro.line[s.line].wide())) return false;  // behind its wall
    y = s.y + (s.onTrack(v, 0) ? RAIL_BED - RAIL_UP : 0);
  } else if (h.kind == RoomNode::MOUTH) {
    const RoomMouthRow &m = ROOM_MOUTH[h.i];
    y = m.y - (2.9f - RoomGraph::local(m, {p.x, p.z}).x) * (m.y - m.floor) / m.run;
  }
  return h.kind >= 0;
}
void MetroEye::net(float dt) {
  const bool limp = hero.mode == PM_RAGDOLL && player.rag.upT < 0;
  const vec3 p = hero.p;
  if (!firm.empty() && len(p - firm.back()) > 40) firm.clear();
  if (hero.dead || gTrains.ride >= 0 || (hero.mode != PM_FOOT && !limp) || !gMetro.under(p) || gMetro.catacomb(p)) {
    astray = 0;
    return;
  }
  float y;
  bool well = room(p, y);
  if (!well) {  // the tunnels are no rooms: down on a track, not on top of a vault
    static MetroSight s;
    s.look(p + vec3{0, 1, 0});
    if (s.hall)
      for (auto &q : s.on) well |= fabsf(p.y - gMetro.line[q.line].tr.at(q.s).y) < 2;
  }
  const bool falls = (limp || player.act == Player::A_AIR) && W.ground(p.x, p.z, p.y + .3f).y < p.y - 8;
  astray = well ? 0 : astray + dt;
  if (!falls && astray < 1) {
    if (well && !limp && player.ground && player.act == Player::A_MOVE && !seated && (firm.empty() || len(p - firm.back()) > 1)) {
      firm.push_back(p);
      if (firm.size() > 8) firm.erase(firm.begin());
    }
    return;
  }
  astray = 0;
  while (!firm.empty()) {  // every place helps once, so whoever falls again goes further back
    const vec3 q = firm.back();
    firm.pop_back();
    if (len(flat(q - p)) < .7f || fabsf(Player::floorAt(q, q.y + .4f) - q.y) > .5f || !Player::roomAt(q)) continue;
    player.toFoot(q, hero.yaw);
    return;
  }
  vec3 q{p.x, terrainY(p.x, p.z), p.z};  // on the street above
  y = hero.yaw;
  if (!Skater::sidewalk(q, y))
    for (int k = 0; k < 400; k++) {  // no road near: the first place round there with a floor and room for him
      const float R = .07f * k, a = 2.4f * k;
      vec3 c{p.x + cosf(a) * R, 0, p.z + sinf(a) * R};
      c.y = terrainY(c.x, c.z);
      if (gMetro.open(c.x, c.z)) continue;
      const float f = Player::floorAt(c, c.y + .6f);
      if (fabsf(f - c.y) > .5f || !Player::roomAt({c.x, f, c.z})) continue;
      q = {c.x, f, c.z};
      break;
    }
  player.toFoot(q, y);
}
void MetroEye::rise() {
  if (!seated) return;
  seated = false;
  const CarPose P = seat.ride >= 0 ? MetroNow::poseOf(seat.ride, gTrains.clock) : CarPose();
  if (hero.mode == PM_FOOT && !hero.dead && !hero.busted && gTrains.ride == seat.ride && len(hero.p - P.at(seat.on)) < 1) hero.p = P.at(seat.by);
}
vec3 MetroEye::uphill(vec3 w) const {
  vec3 to;
  return shore(hero.p, to) ? norm(to) : w;
}
template <class L> bool MetroEye::climb(bool key, L &l) {
  vec3 to;
  if ((!key && home <= 0) || !shore(hero.p, to)) return false;
  home = home > 0 ? home : 2;
  return player.findLedge(norm(to), .9f, 2.35f, l);
}
// ---- sitting ----
bool MetroEye::due(int line, int train, int car, int place) {
  const MetroLine &l = gMetro.line[line];
  for (auto &v : gRiders.visit)
    if (v.line == line && v.train == train)
      if (const double w = gTrains.clock + l.round * train / l.trains - l.stop[v.stop].came; w - l.round * floor(w / l.round + .5) > -14 && w - l.round * floor(w / l.round + .5) < 30)
        for (auto &p : v.who)
          if (p.boards && p.car == car && p.place == place) return true;
  return false;
}
bool MetroEye::chair(Chair &o) const {
  float best = 1e9f;
  std::vector<vec3> sit;  // who sits near him. They are where the last picture showed them; since then the train has taken them along
  const CarPose P = gTrains.ride >= 0 ? MetroNow::poseOf(gTrains.ride, gTrains.clock) : CarPose(), P0 = gTrains.ride >= 0 ? MetroNow::poseOf(gTrains.ride, metro) : CarPose();
  for (auto &b : gRiders.body)
    if (b.n.pose == PK_SIT) sit.push_back(gTrains.ride >= 0 ? P.at(P0.in(b.n.p)) : b.n.p);
  auto offer = [&](vec3 hip, float floor, const Chair &c) {
    const vec3 to = flat(hip - hero.p);
    const float L = len(to), ahead = dot(to, norm(flat(gaze)));
    float q = .04f * L - dot(norm(vec3{to.x, floor + .5f - hero.p.y - H, to.z}), gaze);  // the one he looks at
    if (L > 1.3f || ahead < .35f * L || q >= best || fabsf(floor - hero.p.y) > .3f) return;
    for (vec3 q : sit)  // on that seat, or on the way there
      if (const vec3 d = flat(q - hero.p); fabsf(q.y - hip.y) < .6f && len(d - to * sat(dot(d, to) / std::max(L * L, .01f))) < .33f) return;
    for (vec3 e : sit)
      if (len(flat(e - hip)) < .62f && fabsf(e.y - hip.y) < .3f) {  // rather one with nobody close beside it, if he may mean either
        if ((q += .04f) >= best) return;
        break;
      }
    best = q, o = c;
  };
  for (auto &c : gTrains.car) {
    if (gTrains.ride < 0 || MetroNow::key(c.line, c.train, c.car) != gTrains.ride) continue;
    const MetroLine &l = gMetro.line[c.line];
    const auto &all = Riders::places(l.of(c.train), c.head || c.tail);
    const float f = c.tail ? -1.f : 1.f;
    for (int i = 0; i < (int)all.size(); i++) {
      const vec3 h{all[i].hip.x * f, all[i].hip.y, all[i].hip.z * f};
      const float yaw = all[i].yaw + (c.tail ? PI : 0.f), y = h.y - .43f;
      if (len(flat(c.P.at(h) - hero.p)) < 1.3f && !due(c.line, c.train, c.car, i)) offer(c.P.at(h), c.P.at({h.x, y, h.z}).y, {c.line, c.train, c.car, i, gTrains.ride, vec3{h.x, y + SIT, h.z} + yawDir(yaw) * .08f, yaw, {h.x, y, h.z}, {}});
    }
  }
  if (const RoomGraph::Here h = roomGraph().find(hero.p); gTrains.ride < 0 && h.kind == RoomNode::PLATFORM) {
    W.near(hero.p.x, hero.p.z, 1.3f, [&](int, const Solid &q) {  // the benches are known by their boxes: four seats on a wall, or four on each side of a bar
      const bool wide = q.hx > q.hz, wall = fabsf(q.yb - q.y0 - .46f) < .01f;
      const float a = wide ? q.hx : q.hz, b = wide ? q.hz : q.hx;
      if (q.t != SOL_BOX || q.surf != SF_METAL || !(wall ? fabsf(a - 1.15f) < .01f && fabsf(b - .25f) < .01f : fabsf(q.yb - q.y0 - .42f) < .01f && fabsf(a - 1.2f) < .01f && fabsf(b - .04f) < .01f)) return false;
      const vec3 m{q.cx, q.y0, q.cz}, x{q.cs, 0, q.sn}, z{-q.sn, 0, q.cs}, along = wide ? x : z;
      vec3 out = wide ? z : x;
      const MetroStation &s = gMetro.stn[h.i];
      auto off = [&](vec3 p) { return fabsf(MetroMap::local(s, p.x, p.z).y); };
      if (wall ? off(m + out) > off(m) : dot(hero.p - m, out) < 0) out = out * -1.f;
      for (int j = 0; j < 4; j++) {
        const vec3 p = m + along * (-.9f + .6f * j) + out * (wall ? .10f : .30f);
        offer(p + vec3{0, .43f, 0}, q.y0, {-1, -1, -1, -1, -1, p + vec3{0, SIT, 0}, atan2f(out.z, out.x), p, {}});
      }
      return false;
    });
    const MetroStation &s = gMetro.stn[h.i];
    if (const char *l = gMetro.line[s.line].name; !strcmp(l, "4") || !strcmp(l, "11"))  // these seats come in many shapes: one takes the places of those who wait. Lines 1, 3 and 6 have the same, and keep to the boxes so far
      for (auto &q : hallSet(h.i).seat) {
        const vec2 a = MetroMap::place(s, q.u, q.v + q.to * .09f), b = MetroMap::place(s, q.u, q.v + q.to);
        const vec3 p{a.x, s.y, a.y};
        if (len(flat(p - hero.p)) < 1.3f) offer(p + vec3{0, q.y, 0}, s.y, {-1, -1, -1, -1, -1, p + vec3{0, SIT + q.y - .45f, 0}, atan2f(b.y - a.y, b.x - a.x), p, {}});
      }
  }
  return best < 1e8f;
}
bool MetroEye::sitting(bool key, float want) {
  static const std::string ask = "[F] Sit down";
  if (sits) {
    if (key || want >= .1f) sits = false, rise();
    return sits;
  }
  if (!in || hero.mode != PM_FOOT || player.act != Player::A_MOVE || home > 0 || down > 0) return false;
  if (!key && (want > .1f || len(player.hv) > .5f || (askT -= DT) > 0 || (gDash.tipT > 0 && gDash.tip != ask))) return false;
  askT = .15f;
  Chair c;
  if (!chair(c)) return false;
  if (!key) {
    gDash.hint(ask, .4f);
    return false;
  }
  if (gDash.tip == ask) gDash.tipT = 0;
  seat = c, turnT = GLIDE;
  seat.by = (c.ride >= 0 ? MetroNow::poseOf(c.ride, gTrains.clock) : CarPose()).in(hero.p);
  if (c.ride >= 0 && !mine(c.line, c.train, c.car, c.place)) kept.push_back(c);
  if (c.ride >= 0) {  // a head right beside his own fills half the picture: a seat there that is free now stays so
    const MetroLine &l = gMetro.line[c.line];
    const bool tail = c.car == l.car.cars - 1;
    const auto &all = Riders::places(l.of(c.train), !c.car || tail);
    const CarPose P0 = MetroNow::poseOf(c.ride, metro);  // see chair()
    for (int i = 0; i < (int)all.size(); i++) {
      const vec3 h = all[i].hip;
      bool free_ = i != c.place && len(h - all[c.place].hip) < .62f && fabsf(wrapPi(all[i].yaw - all[c.place].yaw)) < .2f && !mine(c.line, c.train, c.car, i) && !due(c.line, c.train, c.car, i);
      for (auto &b : gRiders.body)
        if (free_ && b.n.pose == PK_SIT) free_ = len(P0.in(b.n.p) - vec3{tail ? -h.x : h.x, h.y, tail ? -h.z : h.z}) > .3f;
      if (free_) kept.push_back(c), kept.back().place = i;
    }
  }
  return sits = true;
}
bool MetroEye::turn(float &yaw, float &pitch, float mx, float my) {
  mouse = true;
  if (mx != 0 || my != 0) hand = 0;
  if (!in) return false;
  yaw = wrapPi(yaw + mx * .0032f);
  pitch = clampf(pitch + my * .0028f, -1.35f, 1.35f);
  return true;
}
// ---- the police ----
// Somebody who wants to get to him below walks along his trail, from the place on it that is nearest; close by and in sight straight at him.
vec3 MetroEye::lead(vec3 p, vec3 to) {
  if (trail.size() < 2 || !in || len(to - hero.p) > 4 || (len(p - hero.p) < 9 && fabsf(p.y - hero.p.y) < 1.2f && W.clear(p + vec3{0, 1.2f, 0}, hero.p + vec3{0, 1.2f, 0}))) return to;
  int k = 0;
  float best = 1e9f;
  for (int i = 0; i < (int)trail.size(); i++)
    if (const float d = len(trail[i] - p) + 2 * fabsf(trail[i].y - p.y); d < best + (d < 2.5f ? 1.5f : 0.f)) best = std::min(d, best), k = i;
  k = std::min((int)trail.size() - 1, best < 2.5f ? k + 2 : k);
  return trail[k];
}
// ---- the picture ----
float MetroEye::slope(vec3 p, vec3 way) {
  const RoomGraph &g = roomGraph();
  const RoomGraph::Here h = g.find(p);
  if (h.kind == RoomNode::WAY && h.cell >= 0) {
    const RoomGraph::Cell &c = g.cell[h.i][h.cell];
    return (c.y1 - c.y0) / c.L * (c.u.x * way.x + c.u.y * way.z);
  }
  return h.kind == RoomNode::MOUTH ? (ROOM_MOUTH[h.i].y - ROOM_MOUTH[h.i].floor) / ROOM_MOUTH[h.i].run * dot(yawDir(ROOM_MOUTH[h.i].yaw), way) : 0;
}
bool MetroEye::see(View &v, const Snap &s, float dt, float &yaw, float &pitch) {
  const bool eyes = in && s.mode == PM_FOOT && !hero.dead && !hero.busted;
  if (!eyes && w <= 0) {
    at = s.pos, ride = s.ride, metro = s.metro;
    return false;
  }
  vec3 from = at;  // the train takes him along
  if (s.ride >= 0 && ride >= 0 && fabs(s.metro - metro) < .5) from = MetroNow::poseOf(ride, s.metro).at(MetroNow::poseOf(ride, metro).in(at));
  const vec3 own = s.pos - from;
  const bool jump = len(own) > 2.5f;  // waked up elsewhere, put somewhere: at once
  at = s.pos, ride = s.ride, metro = s.metro;
  if (jump) in = hero.veh < 0 && below(hero.p, false), w = eyes && in, lag = rate = pace = 0;
  if (w <= 0) {
    if (!eyes || !in) return false;
    lag = rate = pace = 0;
  }
  w = sat(w + (eyes ? dt : -dt) / GLIDE);
  // Stairs are a slope for his head: it follows his feet without the single steps, and without staying behind.
  lag -= jump ? 0 : own.y;
  for (float t = dt; t > 0; t -= .01f) {
    const float q = std::min(t, .01f);
    rate -= lag * 144 * q;
    lag += (rate - 24 * lag) * q;
  }
  if (fabsf(lag) > .4f) lag = clampf(lag, -.4f, .4f), rate = clampf(rate, -3, 3);
  // A little life in the step, at the beat his feet are heard in.
  const float sp = len(flat(s.vel)) * (player.act == Player::A_MOVE);
  pace = damp(pace, std::min(sp, 8.f), 8, dt);
  if (sp > .3f) phase += sp * dt * TAU / strideOf(sp);
  phase = wrapPi(phase + wrapPi(player.phase - phase) * (1 - expf(-4 * dt)));
  const float a = .011f * sat(pace / 4) + .011f * sat((pace - 4) / 3);
  dip = damp(dip, std::max(player.dip, player.act == Player::A_LAND ? .9f : 0.f), 12, dt);
  // Down the stairs he looks where he goes: with a level view there would be nothing but the vault before him. Only while he walks that way and the mouse rests; the
  // mouse itself always does what it does elsewhere, for this comes on top of it.
  hand += dt;
  if (jump || w <= 0) tilt = tiltV = dive = 0;
  else if (hand > .3f) {
    const vec3 go = norm(flat(s.vel) + vec3{1e-4f, 0, 0});
    const bool stairs = eyes && !sits && s.ride < 0 && sp > .8f && dot(go, yawDir(yaw)) > .7f && slope(s.pos, go) < -.25f;
    if (stairs && dive <= 0) dive = .24f * sat((.34f - pitch) / .24f) + 1e-4f;  // less for whoever looks down already
    if (!stairs && (sp > .8f || !eyes || slope(s.pos, yawDir(yaw)) > -.25f)) dive = 0;  // whoever stops on the stairs keeps his view
    for (float t = dt; t > 0; t -= .01f) {
      const float q = std::min(t, .01f);
      tiltV += (16 * (dive - tilt) - 8 * tiltV) * q, tilt += tiltV * q;
    }
  } else
    tiltV = 0;
  const float down_ = clampf(pitch + tilt, -1.35f, 1.35f);  // not over the plumb line, or the picture would turn over
  vec3 dir{cosf(yaw) * cosf(down_), -sinf(down_), sinf(yaw) * cosf(down_)}, r{-sinf(yaw), 0, cosf(yaw)}, e = s.pos;
  if (sits) e = (seat.ride >= 0 ? MetroNow::poseOf(seat.ride, s.metro) : CarPose()).at(seat.by);  // his eyes come from there, and from there they go back
  e.y += H + lag - a * cosf(2 * phase - .6f) - .22f * dip;
  e += r * (a * .55f * sinf(phase));
  roof = std::min(roof + 2 * dt, ceiling(s.pos) - s.pos.y);
  e.y = std::min(e.y, s.pos.y + roof - .2f) - stoop(s);
  down = jump ? 0 : sat(down + (sits ? dt : -dt) / GLIDE);
  if (down > 0) {
    const CarPose P = seat.ride >= 0 ? MetroNow::poseOf(seat.ride, s.metro) : CarPose();
    e = lerp(e, seat.ride >= 0 ? P.at(seat.eye) : seat.eye, smooth(0, 1, down));
    if (sits && turnT > 0) {  // he turns round while he sits down
      const float a_ = smooth(GLIDE, 0, turnT), b_ = smooth(GLIDE, 0, turnT -= dt), f = a_ < 1 ? (b_ - a_) / (1 - a_) : 1;
      yaw = wrapPi(yaw + wrapPi(seat.yaw + (seat.ride >= 0 ? P.yaw : 0.f) - yaw) * f), pitch += (.06f - pitch) * f;
    }
  }
  const float k = smooth(0, 1, w), far = std::max(1.f, len(v.at - v.eye));
  if (player.turn != 0 && eyes) yaw = wrapPi(yaw + player.turn * 1.9f * dt);
  dir = norm(lerp(norm(v.at - v.eye), dir, k));
  v.eye = lerp(v.eye, e, k);
  v.at = v.eye + dir * far, gaze = dir;
  v.fov = lerp(v.fov, R.W > 0 ? std::min(FOV, 2 * atanf(tanf(WIDE * .5f) * R.H / R.W)) : FOV, k);
  v.near_ = lerp(v.near_, NEAR_, k);
  v.roll *= 1 - k, v.dof *= 1 - k;
  if (k > .5f) v.live = false, v.keep = v.eye;
  if (!eyes && in) stay(v, s.pos, s.metro, dt);
  else swing = side = 0;
  if (!eyes && !in) pitch = damp(pitch, clampf(pitch, -.25f, .5f), 6, dt);  // the camera behind him does not go so far up and down
  return true;
}
void MetroEye::shadow(const Snap &s, const View &) {
  if (down > .5f) return;
  fx.feet(s.sk, .1f);
  if (R.deep) return;  // no sun
  static Mesh m;
  m.clear();
  MB b(&m);
  drawPerson(b, s.sk, player.look, 0);
  R.unseen.upload(m, true);
}
// Hit, dead or arrested he is seen from outside, but the camera stays in the room with him.
void MetroEye::stay(View &v, vec3 p, double now, float dt) {
  const vec3 o = p + vec3{0, .9f, 0}, d = v.eye - o;
  if (gTrains.ride >= 0) {  // between the walls of the car
    const MetroLine &l = gMetro.line[gTrains.ride / 10000];
    const Rolling &q = l.of(gTrains.ride / 100 % 100);
    const CarPose P = MetroNow::poseOf(gTrains.ride, now);
    vec3 e = P.in(v.eye);
    const float x = q.L * .5f - (q.through ? -1.5f : .5f);
    e = {clampf(e.x, -x, x), clampf(e.y, q.floor + .35f, q.floor + 1.95f), clampf(e.z, .15f - q.in, q.in - .15f)};
    v.eye = P.at(e);
    return;
  }
  float y;
  if (!room(p, y)) return;
  const float L = std::max(len(d), .5f);
  auto far_ = [&](float a) {  // so far one gets from him on that side
    const vec3 e = turned(d, a) / L;
    float to = 0;
    for (float t = .2f;; t = std::min(L, t + .2f)) {
      const vec3 q = o + e * t;
      if (!room(q - vec3{0, std::min(1.f, q.y - p.y), 0}, y)) break;
      to = t;
      if (t >= L) break;
    }
    return to;
  };
  if (float best = far_(side); best < std::min(L, 1.6f))
    for (float a : {.5f, -.5f, 1.f, -1.f, 1.6f, -1.6f, 2.3f, -2.3f, PI})
      if (const float to = far_(a); to > best + .3f) {
        best = to, side = a;
        if (to >= std::min(L, 2.4f)) break;
      }
  swing = w > .9f ? side : damp(swing, side, 3, dt);
  const float to = far_(swing);
  v.eye = o + turned(d, swing) * (std::max(.5f, to < L ? to - .3f : L) / L);
  v.eye.y = std::min(v.eye.y, ceiling({v.eye.x, p.y, v.eye.z}) - .25f);
}
#endif
