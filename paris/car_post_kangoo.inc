// The Kangoo as a closed van: yellow for the post with a sign of its own, white for tradesmen, with or without the name of a firm. Body: car_kangoo1.inc.
#ifdef KIT_CAR
KIT_CAR(VK_POST, "Kangoo Van", VK_VAN, "A KANGOO VAN", 2, false, 0, .38f, postKangooShape,
        {1.9975f, .765f, .825f}, 1.015f, .290f, .170f, 1.289f, -1.319f, .7025f, 1080, 48, 39, .90f, .86f, .62f, .64f, 1, 2, {-.02f, .66f, -.37f}, {.22f, 0, -1.42f}, 8000)
#else
static CarShape postKangooShape() {
  CarShape c = kangooBody(true);
  c.paints = {0xebc61a, 0xedeeec, 0xedeeec};
  return c;
}
#endif
