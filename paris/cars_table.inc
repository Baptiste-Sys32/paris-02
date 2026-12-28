// The cars made with the kit in cars.inc, each in a file of its own beside this one, car_NAME.inc. A file that is there is in the game; there is nothing to enter here.
//
// Such a file has two halves. With KIT_CAR defined it gives its one row:
//   KIT_CAR(kind, name, of whom it has what is not in its row, "A ..." in the titles of replays, doors, tailgate, street, ofOld, its shape, then the measures as in VEH)
// How it drives, sounds, hoots and opens its doors is that of the older car. tailgate: the rear window belongs to the lid.
// street: how many of a hundred private cars in Paris in 2002 are one; those places are taken from the older small cars and saloons, see newer() in gridlock.cpp.
//   Clio 11, 206 9, Twingo 8, Megane 8, Saxo 6, Xsara 6, Golf 5, 406 5, 307 4, Laguna 4, C3 2, C5 2: what the makers sold, and more of each for all the models we have not
// ofOld: the share of the older one's own places it takes, 0 to 1, for a car that is a sight and not one of many. At 1 the older one is gone from Paris, see heir() in gridlock.cpp.
// Measures of the real one: outside from the maker's list, the rest off photos with a known camera.
// Without KIT_CAR it gives the function that makes its shape.
//
// KIT_PLACE: SAVED GAMES KNOW A CAR BY THIS NUMBER. It never changes, whichever of the others are there; a new model gets the next free one at the end.
#define KIT_PLACE 0
#if __has_include("car_clio2.inc")
#include "car_clio2.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 1
#if __has_include("car_delorean.inc")
#include "car_delorean.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 2
#if __has_include("car_timecar.inc")
#include "car_timecar.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 3
#if __has_include("car_model3.inc")
#include "car_model3.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 4
#if __has_include("car_modely.inc")
#include "car_modely.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 5
#if __has_include("car_modelx.inc")
#include "car_modelx.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 6
#if __has_include("car_peugeot206.inc")
#include "car_peugeot206.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 7
#if __has_include("car_twingo1.inc")
#include "car_twingo1.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 8
#if __has_include("car_megane1.inc")
#include "car_megane1.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 9
#if __has_include("car_peugeot307.inc")
#include "car_peugeot307.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 10
#if __has_include("car_xsara.inc")
#include "car_xsara.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 11
#if __has_include("car_saxo.inc")
#include "car_saxo.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 12
#if __has_include("car_golf4.inc")
#include "car_golf4.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 13
#if __has_include("car_laguna2.inc")
#include "car_laguna2.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 14
#if __has_include("car_peugeot406.inc")
#include "car_peugeot406.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 15
#if __has_include("car_c3.inc")
#include "car_c3.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 16
#if __has_include("car_c5.inc")
#include "car_c5.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 17
#if __has_include("car_rivianvan.inc")
#include "car_rivianvan.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 18
#if __has_include("car_r1t.inc")
#include "car_r1t.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 19
#if __has_include("car_countach.inc")
#include "car_countach.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 20
#if __has_include("car_db5.inc")
#include "car_db5.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 21
#if __has_include("car_civic.inc")
#include "car_civic.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 22
#if __has_include("car_prius.inc")
#include "car_prius.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 23
#if __has_include("car_2cv.inc")
#include "car_2cv.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 24
#if __has_include("car_seal.inc")
#include "car_seal.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 25
#if __has_include("car_dolphin.inc")
#include "car_dolphin.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 26
#if __has_include("car_corsac.inc")
#include "car_corsac.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 27
#if __has_include("car_scenic1.inc")
#include "car_scenic1.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 28
#if __has_include("car_smart.inc")
#include "car_smart.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 29
#if __has_include("car_kangoo1.inc")
#include "car_kangoo1.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 30
#if __has_include("car_master2.inc")
#include "car_master2.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 31
#if __has_include("car_boxer1.inc")
#include "car_boxer1.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 32
#if __has_include("car_taxi607.inc")
#include "car_taxi607.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 33
#if __has_include("car_police_xsara.inc")
#include "car_police_xsara.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 34
#if __has_include("car_police_master.inc")
#include "car_police_master.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 35
#if __has_include("car_ambulance.inc")
#include "car_ambulance.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 36
#if __has_include("car_post_kangoo.inc")
#include "car_post_kangoo.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 37
#if __has_include("car_agora_s.inc")
#include "car_agora_s.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 38
#if __has_include("car_agora_l.inc")
#include "car_agora_l.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 39
#if __has_include("car_fire_engine.inc")
#include "car_fire_engine.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 40
#if __has_include("car_bin_lorry.inc")
#include "car_bin_lorry.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 41
#if __has_include("car_street_cleaner.inc")
#include "car_street_cleaner.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 42
#if __has_include("car_delivery_lorry.inc")
#include "car_delivery_lorry.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 43
#if __has_include("car_scooter_booster.inc")
#include "car_scooter_booster.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 44
#if __has_include("car_scooter_speedfight.inc")
#include "car_scooter_speedfight.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 45
#if __has_include("car_scooter_x9.inc")
#include "car_scooter_x9.inc"
#endif
#undef KIT_PLACE
#define KIT_PLACE 46
#if __has_include("car_taxi406.inc")
#include "car_taxi406.inc"
#endif
#undef KIT_PLACE
