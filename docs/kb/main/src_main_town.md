# main: The main program: src/main/town

[Back to the modules](../README.md)

### `src/main/town/DqvTownUnk020f3db8.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownUnk020f3db8::DqvTownUnk020f3db8` | `0x020465b0` | Constructor of an unidentified town helper object; it does nothing. |
| `__sinit_0208c45c` | `0x0208c45c` | Start-up routine the compiler generates to build that town helper's global object before the game runs; callers not examined. |

### `src/main/town/TownActionMoveToTarget.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownActionMoveToTarget::setup` | `0x02029bcc` | Prepares the "move to target" town action: zero speed, a target at the origin, and the state set to moving. Returns -1, meaning no next action yet. |
| `TownActionMoveToTarget::execute` | `0x02029be8` | Each frame, moves the town character (and party) one step toward the target. When close enough it ends the move, or sends the followers on to the first position. Near the end it starts the fade of the party, and it applies the fade for the chosen draw style. |
| `TownActionMoveToTarget::setAction` | `0x02029cfc` | Starts a move in town from a start position to a target at a given speed. It works out the step direction and size, the facing, the draw style and the action to run afterwards, and whether the whole party takes part. |
| `TownActionMoveToTarget::update` | `0x02029db4` | Checks if the move has finished (or the followers have caught up) and, if so, makes the party visible or hidden as the draw style requires and returns the next action. Returns -1 while still moving. |
| `TownActionMoveToTarget::drawAllExec` | `0x02029e24` | Draw style 0: fades in each party member who is not yet fully shown, a step at a time. |
| `TownActionMoveToTarget::drawEraseExec` | `0x02029e6c` | Draw styles 1 and 2: once the fade-out has started, fades the party members out one after another, each starting 8 frames after the one before. The first argument says whether to start with the leader or the second member. |
| `cmn::ActionBase::unkVirtual_0c` | `0x02029ea8` | Empty virtual function in the shared action base. |
| `cmn::MoveBase::unkfunc_dqv_02029eac` | `0x02029eac` | Calls the move object's setup function. |
| `__sinit_0208b96c` | `0x0208b96c` | Start-up routine the compiler generates for the globals of the move-to-target town action; callers not examined. |
