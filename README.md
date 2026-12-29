# Paris-02

An open-world game set in Paris in the autumn of 2002: walk, skate, ride and drive through the real street plan at true scale, about 10 by 9 km. Fork of [GRIDLOCK '02](https://github.com/OminousIndustries/gridlock-02), a New York game in one C++17 file. This fork replaces New York with Paris. It is unfinished: [the roadmap](#roadmap) shows what is done and what comes next.

![The Eiffel Tower across the Seine, with a bridge, traffic and people on the quay](docs/eiffel-tower.jpg)

| Boulevard Saint-Germain | Place des Vosges |
| --- | --- |
| ![A boulevard with shops, benches and plane trees](docs/boulevard.jpg) | ![Brick houses over arcades beside a garden](docs/place-des-vosges.jpg) |
| **The Seine at dusk** | **A rainy night at the foot of Montmartre** |
| ![Two sightseeing boats between the Louvre and the Orsay museum](docs/seine-dusk.jpg) | ![A red windmill with lights, reflected in a wet street](docs/windmill-rain.jpg) |
| **Line 6 over the Seine** | **Tuileries station, Line 1** |
| ![A metro train on the bridge of Bir-Hakeim, the Eiffel Tower behind it](docs/metro-bridge.jpg) | ![A platform with glass doors, a blue train and flowers on the wall](docs/metro-tuileries.jpg) |
| **Arts et Métiers, Line 11** | **Bibliothèque François Mitterrand, Line 14** |
| ![A platform under riveted copper with round windows, a train at the edge](docs/metro-arts-et-metiers.jpg) | ![A high vault on dark columns, a platform with glass doors and long benches](docs/metro-bibliotheque.jpg) |

The pictures come from the game, at the Ultra graphics level.

## What is in it now

- **Streets**: the real streets with their names, real hills, squares, roundabouts, bridges and traffic lights. The riverside road along the Seine is open to cars, as it was in 2002.
- **Houses**: twelve styles, chosen by quarter and street, with shop fronts of 22 trades, cafe terraces and lit windows. Shop names are made up.
- **39 landmarks**: among them the Eiffel Tower, the Louvre, Notre-Dame, the Arc de Triomphe, Sacre-Coeur, the Opera, the Luxembourg garden and the big stations.
- **Metro**: go down the stairs, through the gates and ride. Lines 1, 3, 3bis, 4, 6, 8, 9, 10, 11 and 14 run, 151 stations with their real look: lines 1, 4 and 14 with platform doors and driverless trains, line 6 in the open on its viaducts and over the Seine past the Eiffel Tower, line 11 with the copper hall of Arts et Métiers. The street entrances look as they do at each station, from the iron arches of 1900 to the glass of line 14. The trains are those of today, not of 2002. Below ground you see through the player's eyes, change lines on foot and can take a seat. Lines that go on beyond the map end at the last station on it. Rides are free until there are tickets.
- **Montmartre funicular**: walk into a cabin while its doors are open and ride up or down.
- **Catacombs**: the stairs are at Place Denfert-Rochereau, in the eastern of the two toll houses.
- **The Seine**: sightseeing boats, barges, houseboats and a police launch. You can stand on a moving boat and go along with it.
- **Street life**: people on the pavements and in the gardens, traffic, trees, benches and kiosks where the city has them.
- **French traffic of 2002**: more than twenty models of the time, such as the Clio, 206, Twingo, Mégane, 406 and Xsara, with French number plates. City buses stop at their shelters, taxis pick people up, and police, fire engines and ambulances drive with their sirens on.
- **Cars out of time**: a DeLorean, a Countach, a DB5 and a 2CV, and some electric cars of today that do not belong in 2002 at all.
- **Things to drive**: all of these, and motorcycles, scooters, BMX bikes and a skateboard. Parked cars can be taken too. Crashes bend the bodywork, the police give chase, and tricks and crashes can be replayed.
- **Time and weather**: day turns into night, and hour, rain and fog can be set in the options.
- **City map**: street names, landmarks, metro stations, hospitals and police stations. You can zoom and set a pin.

![The city map of the game with the Seine, parks and street names](docs/city-map.jpg)

## Roadmap

**Done**

- [x] The real streets of Paris at true scale, with hills, the Seine, traffic and a city map
- [x] Houses in twelve styles, shop fronts, trees, street furniture and boats
- [x] 39 landmarks
- [x] Metro lines 1, 3, 3bis, 4, 6, 8, 9, 10, 11 and 14, with every station and today's trains
- [x] French traffic of 2002, and the cars out of time in full detail

**In the works**

- [ ] Metro lines 12 and 13, down to the deep station of Abbesses

**Planned, in this order**

- [ ] Livelier parks: more kinds of trees, bushes, flowers, fountains and people
- [ ] Metro lines 7 and 7bis
- [ ] The Montmartre funicular, made new after the real one
- [ ] Metro lines 2 and 5, which completes all 16 lines
- [ ] The first shops to walk into, and street markets
- [ ] RER A
- [ ] Gare de Lyon, inside and out
- [ ] The Viaduc des Arts, with the garden walk on top
- [ ] Metro tickets, inspectors and musicians
- [ ] The shopping centre below Les Halles
- [ ] Tram T3a and the first underground car parks
- [ ] La Défense
- [ ] A southern suburb with tram T9, the cable car C1 and an airport
- [ ] Jobs, races, a river boat to ride, a flat, a garage and a car dealer
- [ ] RER B, C and D
- [ ] More great stations and more shops
- [ ] Seasons
- [ ] Going up the Eiffel Tower and the Tour Montparnasse

The order can change. There are no jobs or races yet: for now Paris is for driving, riding, walking and taking the metro.

## Build and run on Linux

Paris has been tested on Linux only. You need a graphics driver with OpenGL 4.1, Clang, and the development headers of X11, OpenGL and ALSA. On Debian or Ubuntu:

```sh
sudo apt install git clang libx11-dev libgl-dev libasound2-dev libcairo2 libxrandr2
```

Then:

```sh
git clone -b paris https://github.com/Baptiste-Sys32/paris-02.git
cd paris-02
clang++ -std=c++17 -O2 gridlock.cpp -o paris-02 \
  -lX11 -lGL -lasound -lpthread -ldl -lm
./paris-02
```

Compiling takes a few minutes and needs the `paris/` folder beside `gridlock.cpp`. `libcairo2` draws the lettering and must be there when the game runs. `libxrandr2` is optional: with it the game follows the refresh rate of the monitor, without it the game assumes 60 Hz.

The macOS code is still in the file, but it is untested with Paris. The command for it is at the top of [`gridlock.cpp`](gridlock.cpp).

## Controls

| Key | Action |
| --- | --- |
| W A S D or arrow keys | Move or steer |
| Mouse | Look around |
| F | Get in or out of a vehicle. In the metro: sit down or stand up |
| G | Get on or off the skateboard |
| Space | Jump, ollie, hop or handbrake |
| Shift | Sprint, manual or wheelie |
| J K L U I O N M | Tricks on the skateboard, BMX and motorcycle |
| J, K | On foot: punch, kick |
| X | On foot: crouch. At the wheel: hazard lights |
| Q, E | At the wheel: blinkers left and right |
| E | On the skateboard: hold on to the bumper of a car |
| H | Horn |
| R | Put the car back on its wheels |
| B | Radio or music |
| C, V | Change the camera, look back |
| Z | Replay the last trick, stunt or crash |
| M | City map. In the metro: map of the lines |
| T | With the map open: switch between the city map and the map of the metro and RER. All lines are drawn, trains run on 1, 3, 3bis, 4, 6, 8, 9, 10, 11 and 14 |
| Tab | Show all controls |
| P or Esc | Pause |
| F11 | Full screen |

In the metro you can walk, run, look around and sit. Space climbs back up from the track there; fighting, jumping and crouching wait until you are back on the street.

Keys are taken by their place on the keyboard, so nothing has to be set on a French one: W A S D are Z Q S D there, Q is A, Z is W and M is the comma key. The game shows the letters that are printed on your keys.

## Graphics

The Graphics page is in the title and pause menus. **Auto** chooses a level for the computer. Low, Medium, High and Ultra set everything at once: picture size, shadows, edge smoothing, reflections and how far away houses are drawn in full. Changing a single row turns the level to Custom.

With Auto, Low and Medium the picture gets smaller when the computer cannot keep up. High and Ultra give way much less, so they run slowly on a weak graphics chip. **Traffic** takes cars off the streets. **Benchmark** measures every level, and Auto then uses the result. It can only be started from the title menu.

## Saved game

`~/.local/share/PARIS-02/save.txt`, or `$XDG_DATA_HOME/PARIS-02/save.txt` if that variable is set to an absolute path. The graphics settings and the benchmark result are in the same folder. Saved games of the New York version are in another folder and are not touched.

## How it is made

The game is one C++ file, [`gridlock.cpp`](gridlock.cpp), plus the tables and parts for Paris in [`paris/`](paris/). The game has no picture, model or sound files: streets, houses, vehicles, people, sound effects and music are made by the program when it runs. The street plan is packed into a table of about 1 MB by the Python scripts in the same folder.

The original game and this fork were both written with Claude.

## Map data

Streets, water, parks and names come from [OpenStreetMap](https://www.openstreetmap.org/copyright), © OpenStreetMap contributors. The heights come from IGN, the French mapping agency (RGE ALTI, Licence Ouverte 2.0). The packed table made from them, [`paris/data.inc`](paris/data.inc), is available under the [Open Database License](https://opendatacommons.org/licenses/odbl/1-0/).

Where the street trees, benches, bins, kiosks and other street furniture stand comes from the [open data of the City of Paris](https://opendata.paris.fr), © Ville de Paris. The trees of the state gardens and the drinking fountains come from OpenStreetMap. The packed table, [`paris/things.inc`](paris/things.inc), is under the same licence.

The routes, stations and entrances of the metro come from OpenStreetMap too, © OpenStreetMap contributors. The two tables calculated from them, [`paris/metro.inc`](paris/metro.inc) and [`paris/rooms.inc`](paris/rooms.inc), are under the same licence.

The scripts that made these tables are in [`paris/`](paris/).

## Credits

[GRIDLOCK '02](https://github.com/OminousIndustries/gridlock-02) was made by Claude Opus 5.6 for a test by Bijan Bowen. Driving, skating, crashes, police and sound come from that game.

## License

The code is released into the public domain (The Unlicense). See the [LICENSE](LICENSE) file. The data tables named under Map data are under the Open Database License.
