# main: The main program: src/main/CountDown

[Back to the modules](../README.md)

### `src/main/CountDown/CountDown.cpp`

| Function | Address | What it does |
|---|---|---|
| `CountDown::CountDown` | `0x020370d0` | Constructor of the random-encounter step counter: starts with no terrain rate set. |
| `CountDown::~CountDown` | `0x020370d8` | Destructor of the random-encounter step counter; it does nothing. |
| `CountDown::setup` | `0x020370dc` | Starts the counter that decides when the next random battle happens: begins at a base value plus a small random adjustment and with nothing being subtracted yet. |
| `CountDown::exec` | `0x02037104` | Each step, takes the current terrain's amount off the encounter counter, so a battle comes closer. |
| `CountDown::setTileIdRate` | `0x02037110` | Sets the rate for the kind of ground tile the player stands on and recalculates how fast the encounter counter drops. |
| `CountDown::setLandType` | `0x0203711c` | Sets the kind of land the player is on (floor, sea, desert, mountain, pond, bush, field, forest, or one special type that speeds the counter up) and recalculates how fast the encounter counter drops. |
| `CountDown::setLandSubtranctValue` | `0x02037180` | Works out how much the encounter counter drops per step from the land type and the ground tile rate; the special land type makes it drop one and a half times as fast. |
