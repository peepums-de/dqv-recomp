# main: The main program: src/main/script

[Back to the modules](../README.md)

### `src/main/script/ScriptSystem.cpp`

| Function | Address | What it does |
|---|---|---|
| `ScriptSystem::ScriptSystem` | `0x02026988` | Builds the script system object and switches it on. |
| `ScriptSystem::~ScriptSystem` | `0x020269a8` | Destructor of the script system object; seems to have nothing of its own to clean up. |
| `ScriptSystem::getSingleton` | `0x020269c0` | Returns the one shared script system, creating it on first use. |
| `ScriptSystem::setup` | `0x020269fc` | Loads a script file by name into the script system's data holder, then runs the script system's own no argument setup. |
| `ScriptSystem::setup` | `0x02026a14` | Seems to be the no argument setup that follows loading a script file; it prepares the script engine from the loaded data. |
| `ScriptSystem::cleanup` | `0x02026a74` | Shuts down the script engine and releases the loaded script data. |
| `ScriptSystem::initialize` | `0x02026a88` | Starts the event scripts for the current map (or a map name given): if scripting is off it marks itself inactive; otherwise it builds the script file name, and if the file exists loads it and starts the engine. |
| `ScriptSystem::terminate` | `0x02026b04` | Stops the event scripts and cleans up, but only if a script file was loaded. |
| `ScriptSystem::execute` | `0x02026b20` | Runs one step of the map's event scripts each frame, if a script is loaded and running is allowed. |

### `src/main/script/sys/PlacementParameter.cpp`

| Function | Address | What it does |
|---|---|---|
| `PlacementParameter::PlacementParameter` | `0x0206e890` | Builds an empty placement parameter object, which holds a block of map placement data and a function to start it. |
| `PlacementParameter::~PlacementParameter` | `0x0206e8a4` | Destructor of the placement parameter object; does nothing of its own. |
| `PlacementParameter::setup` | `0x0206e8b8` | Points the placement parameter object at its block of data. |
| `PlacementParameter::cleanup` | `0x0206e8cc` | Releases the placement parameter object's data. |
| `PlacementParameter::execute` | `0x0206e8d8` | Runs the stored start function on the placement data and returns its result. |
| `PlacementParameter::setStartFunction` | `0x0206e8f4` | Sets which function is used to start a placement. |

### `src/main/script/sys/ScriptEngine.cpp`

| Function | Address | What it does |
|---|---|---|
| `ScriptEngine::ScriptEngine` | `0x0206e904` | Builds the script engine object with chapter 0 and switched off. |
| `ScriptEngine::~ScriptEngine` | `0x0206e930` | Destructor of the script engine object; does nothing of its own. |
| `ScriptEngine::setup` | `0x0206e950` | Gives the script engine its data and the current chapter, then runs its own no argument setup. |
| `ScriptEngine::setup` | `0x0206e97c` | Seems to be the no argument setup run after the data is given; it prepares the script engine's groups and switches it on. |
| `ScriptEngine::cleanup` | `0x0206e9b0` | Shuts down the script engine: cleans up its script group and releases the data. |
| `ScriptEngine::initialize` | `0x0206e9cc` | Starts the script engine's group of scripts, unless the engine is switched off. |
| `ScriptEngine::terminate` | `0x0206e9ec` | Stops the script engine's group of scripts, unless the engine is switched off. |
| `ScriptEngine::execute` | `0x0206ea0c` | Runs one step of the script engine's scripts, unless the engine is switched off. |

### `src/main/script/sys/ScriptGroup.cpp`

| Function | Address | What it does |
|---|---|---|
| `ScriptGroup::ScriptGroup` | `0x0206ea2c` | Builds the script group object, which holds one main script and a set of per object scripts. |
| `ScriptGroup::~ScriptGroup` | `0x0206ea7c` | Destructor of the script group object; does nothing of its own. |
| `ScriptGroup::setup` | `0x0206eabc` | Gives the script group its block of data, then runs its own no argument setup. |
| `ScriptGroup::setup` | `0x0206eadc` | Seems to be the no argument setup run after the data is given; it sets up the main script and the per object scripts from the loaded data. |
| `ScriptGroup::cleanup` | `0x0206eb80` | Cleans up the main script and each per object script, forgets them, and releases the data. |
| `ScriptGroup::initialize` | `0x0206ebe4` | Starts the main script, asks for each possible object whether its script is wanted, then for each wanted object places it, tells the game's control function about it, and starts its script. |
| `ScriptGroup::terminate` | `0x0206eca4` | Stops the main script and every per object script that was switched on. |
| `ScriptGroup::execute` | `0x0206ed08` | Runs one step of the main script and of every per object script that was switched on. |
| `ScriptGroup::setScriptObjectEnableFunction` | `0x0206ed6c` | Sets the function used to decide whether a given object should have its script active. |
| `ScriptGroup::setScriptObjectCtrlFunction` | `0x0206ed7c` | Stores the function the script system calls to run a script object's control step; a one-line setter. |

### `src/main/script/sys/ScriptObject.cpp`

| Function | Address | What it does |
|---|---|---|
| `ScriptObject::ScriptObject` | `0x0206ed8c` | Constructor for a script object (one scripted thing placed in a scene, such as a character or event). It does no setup of its own. |
| `ScriptObject::~ScriptObject` | `0x0206edc0` | Destructor for a script object; it does nothing special. |
| `ScriptObject::setup` | `0x0206edf8` | Starts a script object from a data block in memory: remembers the block, then runs the setup that reads its parts. |
| `ScriptObject::setup` | `0x0206ee18` | Reads the four script lists out of the script object's data block: what to do when placed, when started, every frame, and when ended. |
| `ScriptObject::cleanup` | `0x0206ee90` | Frees a script object: releases its four script lists (placing, starting, running, ending) and its data block. |
| `ScriptObject::place` | `0x0206eec4` | Runs the object's placement script and keeps the number it returns as the object's control ID. |
| `ScriptObject::initialize` | `0x0206eedc` | Runs the object's start-up script, after telling the script system which object is the current one. |
| `ScriptObject::terminate` | `0x0206ef04` | Runs the object's ending script, after telling the script system which object is the current one. |
| `ScriptObject::execute` | `0x0206ef2c` | Runs the object's per-frame script, after telling the script system which object is the current one. |
| `ScriptObject::setSetCtrlIdFunction` | `0x0206ef54` | Stores the function used to tell the script system which object is the current one; a one-line setter. |

### `src/main/script/sys/ScriptParam.cpp`

| Function | Address | What it does |
|---|---|---|
| `ScriptParam::ScriptParam` | `0x0206ef64` | Constructor for a script list (a set of script commands arranged as a tree). It does no setup of its own. |
| `ScriptParam::~ScriptParam` | `0x0206ef80` | Destructor for a script list; it does nothing special. |
| `ScriptParam::setup` | `0x0206efa0` | Starts a script list from a data block in memory: remembers the block, then runs the setup that reads it. |
| `ScriptParam::setup` | `0x0206efc0` | Reads a script list from its data: finds the command list, the lookup of where each command sits, and the command bytes, then builds the tree of commands from each command's nesting depth (a deeper command becomes a child, the same depth a sibling, a shallower one goes back up). |
| `ScriptParam::cleanup` | `0x0206f0b0` | Frees a script list: empties its command tree and releases its data block. |
| `ExecuteScriptCommand` | `0x0206f0cc` | Helper handed to the tree runner: runs one command of the script list currently being executed and returns whether it ran. |
| `CheckScriptCommandStatus` | `0x0206f0e8` | Helper handed to the tree runner: asks the script list currently being executed whether its last command is finished. |
| `ClearScriptCommandStatus` | `0x0206f100` | Helper handed to the tree runner: clears the progress marks of one command in the script list currently being executed. |
| `GetScriptCommandType` | `0x0206f11c` | Helper handed to the tree runner: asks the current script list for the kind of one command (none, instant or ongoing). |
| `GetScriptCommandClearFlag` | `0x0206f138` | Helper handed to the tree runner: asks the current script list whether one command wants the marks of its group reset when the group finishes. |
| `ScriptParam::execute` | `0x0206f154` | Runs a script list for one step: if it has any commands, makes it the current one and walks the command tree from the top. |
| `ScriptParam::setExecuteCommandFunction` | `0x0206f188` | Sets the function that actually carries out a command, and wires the tree runner to this script list's helpers for running, checking, clearing and classifying commands. |
| `ScriptParam::execScriptCommand` | `0x0206f1d8` | Runs one command by its number: finds the command's bytes and passes them to the command-running function. An index of -1 means nothing to do and counts as done. |
| `ScriptParam::checkScriptCommandStatus` | `0x0206f214` | Tells whether the last command run is finished: true for a command with no status or one whose finished bit is set. |
| `ScriptParam::clearScriptCommandStatus` | `0x0206f240` | Clears the in-progress and finished bits of one command so it can run again later. |
| `ScriptParam::getScriptCommandType` | `0x0206f260` | Returns the kind of a command from its status byte: 0 for none, 1 for a one-time command, 2 for one that keeps running over several frames. |
| `ScriptParam::getScriptCommandClearFlag` | `0x0206f290` | Returns whether a command is flagged to have its group's marks reset once the group is done. |
| `dss::Tree` | `0x0206f2b4` | Empties a script command tree: forgets the root and the current position and clears every node. |
| `dss::Tree` | `0x0206f2d0` | Starts a command tree by adding its first node (the root) and moving the position onto it. |
| `dss::Tree` | `0x0206f304` | Adds a new node as the first child of the current node in a command tree, and moves the position down onto it. |
| `dss::Tree` | `0x0206f340` | Adds a new node as the next sibling of the current node in a command tree, linking it back to the previous one and to the same parent, and moves onto it. |
| `dss::Tree` | `0x0206f394` | Moves the position in a command tree back to its root. |
| `dss::Tree` | `0x0206f3a8` | Moves the position in a command tree down to the current node's first child. |
| `dss::Tree` | `0x0206f3cc` | Moves the position in a command tree across to the current node's next sibling. |
| `dss::Tree` | `0x0206f3e4` | Moves the position in a command tree up to the parent, repeated the requested number of times. |
| `dss::NodeArray` | `0x0206f420` | Empties the node storage of a command tree: resets the used count and clears every node's links. |
| `dss::NodeArray` | `0x0206f44c` | Takes the next unused node slot, stores the given value in it, and returns the slot's number. |
| `dss::Node` | `0x0206f474` | Sets the value stored in a tree node; a one-line setter. |
| `dss::Node` | `0x0206f47c` | Clears a tree node's links to its parent, child, next and previous nodes. |

### `src/main/script/sys/ScriptTree.cpp`

| Function | Address | What it does |
|---|---|---|
| `ScriptTree::ScriptTree` | `0x0206f494` | Constructor for the script tree runner; it does no setup of its own beyond its tree parts. |
| `ScriptTree::~ScriptTree` | `0x0206f4b4` | Destructor for the script tree runner; does nothing. |
| `ScriptTree::setExecuteFunction` | `0x0206f4b8` | Stores the function the tree runner calls to run a command; a one-line setter. |
| `ScriptTree::setCheckStatusFunction` | `0x0206f4c8` | Stores the function the tree runner calls to check whether a command is finished; a one-line setter. |
| `ScriptTree::setClearStatusFunction` | `0x0206f4d8` | Stores the function the tree runner calls to clear a command's marks; a one-line setter. |
| `ScriptTree::setGetScriptCommandTypeFunction` | `0x0206f4e8` | Stores the function the tree runner calls to learn a command's kind; a one-line setter. |
| `ScriptTree::setGetScriptCommandClearFlag` | `0x0206f4f8` | Stores the function the tree runner calls to learn whether a command resets its group's marks; a one-line setter. |
| `ScriptTree::recursiveTree` | `0x0206f508` | Walks a script command tree and runs it: each command runs in order, its child commands run under it, and the walk stops at the first command that is not yet finished (picked up again next frame). When a whole group is finished and flagged for it, the group's marks are cleared so it can run again. |
| `ScriptTree::display` | `0x0206f678` | Walks the whole script command tree from the top, calling the run function on every command (used to go over all commands rather than run them in order). |
| `ScriptTree::recursiveDisplay` | `0x0206f690` | The walk behind the tree display: calls the run function on each command, going down into children and across siblings. |
| `dss::Tree` | `0x0206f704` | Constructor for a command tree: marks the root and the current position as not set. |
| `dss::Tree` | `0x0206f734` | Moves the position in a command tree back to the previous sibling. |
| `dss::Tree` | `0x0206f74c` | Tells whether the current node in a command tree has a child. |
| `dss::Tree` | `0x0206f76c` | Tells whether the current node in a command tree has a next sibling. |
| `dss::Tree` | `0x0206f78c` | Tells whether the current node in a command tree has a previous sibling. |
| `dss::Tree` | `0x0206f7ac` | Returns the node the command tree is currently positioned on. |
| `dss::NodeArray` | `0x0206f7c0` | Constructor for the node storage of a command tree: starts with no slots used. |
| `dss::Node` | `0x0206f7f4` | Constructor for a tree node: starts with no parent, child, next or previous links. |
| `dss::Node` | `0x0206f80c` | Returns the value stored in a tree node; a one-line getter. |
| `dss::Tree` | `0x0206f814` | Walks a command tree from the top; the generic version of the display walk, which only visits every node. |
| `dss::Tree` | `0x0206f82c` | Constructor of the generic tree container (a fixed pool of 160 one byte nodes) that the event script system uses to hold a script's command tree; it seems to just clear the tree to an empty state. |
