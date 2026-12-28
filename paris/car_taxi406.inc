// The other taxi: a Peugeot 406 (car_peugeot406.inc) with the box, the lamps, the meter and the number of car_taxi607.inc.
#ifdef KIT_CAR
KIT_CAR(VK_TAXI406, "Taxi", VK_CAB, "A TAXI", 5, false, 0, .35f, taxi406Shape,
        {2.300f, .615f, .8825f}, .80f, .312f, .195f, 1.363f, -1.336f, .748f, 1380, 80, 53, 1.00f, .95f, .62f, .52f, 1, 5, {.13f, .53f, -.37f}, {.42f, 0, -1.48f}, 9000)
#else
static CarShape taxi406Shape() {
  CarShape c = peugeot406Shape();
  c.paints = {0x9ea4a9, 0x9ea4a9, 0x9ea4a9, 0x14171b, 0x1c2448, 0xecedec, 0x5b5f66};
  c.rims = {c.rims[0]};  // the plain wheel caps of a car that works
  c.more = [](CarKit &k, CarModel &o, int lod, Mesh *all) { taxiFittings(k, o, lod, all, .24f); };
  return c;
}
#endif
