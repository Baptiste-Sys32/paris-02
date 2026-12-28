// The cars made with the kit in cars.inc, one row for each. gridlock.cpp reads this list three times: for the kinds, for the measures, and for what a kind has
// from an older one. New rows go at the end: saved games count the kinds in the order they came in.
//
// KIT_CAR(kind, name, of whom it has what is not in its row, "A ..." in the titles of replays, doors, tailgate, how many of the older one's places in the traffic
//   of Paris it takes, 0 to 1, its shape in car_shapes.inc, then the measures as in VEH)
// How it drives, sounds and hoots is that of the older car. Measures of the real one: outside from the maker's list, the rest off photos with a known camera.
KIT_CAR(VK_CLIO, "Clio", VK_COMPACT, "A CLIO", 5, true, .6f, clioShape,
        {1.8865f, .625f, .82f}, .80f, .291f, .175f, 1.1725f, -1.2995f, .70f, 980, 72, 44, .98f, .92f, .66f, .50f, 1, 5, {.02f, .56f, -.34f}, {.30f, 0, -1.4f}, 6500)
