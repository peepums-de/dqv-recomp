# main: The main program: src/main/status

[Back to the modules](../README.md)

### `src/main/status/Action.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::Action::Action` | `0x020374b4` | Builds a character's remembered-action record, cleared to nothing. |
| `status::Action::~Action` | `0x020374c0` | Empty destructor for the remembered-action record. |
| `status::Action::clear` | `0x020374c4` | Clears the remembered action: the battle action, the field action, its level and its flags. |
| `status::Action::isEnable` | `0x020374d0` | Tells whether an action is stored, either for battle or for use outside battle. |
| `status::Action::add` | `0x020374e4` | Stores a battle action and a field action for the character and marks it as set. |
| `status::Action::getAction` | `0x020374f4` | Returns the stored battle action. |
| `status::Action::getUsuallyAction` | `0x020374f8` | Returns the stored field (non-battle) action. |
| `status::Action::isRemember` | `0x020374fc` | Tells whether an action is stored and flagged as set by the player's choice. |
| `status::Action::remember` | `0x02037518` | If an action is stored, flags it as remembered (seems to be for repeating the last command). |
| `status::Action::isRemembering` | `0x02037530` | Tells whether an action is stored and currently flagged as remembered. |
| `status::Action::clearRemembering` | `0x0203754c` | Removes the remembered flag from the action, leaving the action itself. |

### `src/main/status/ActionDefence.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::ActionDefence::ActionDefence` | `0x02010c48` | Builds a character's resistance record (empty constructor). |
| `status::ActionDefence::~ActionDefence` | `0x02010c4c` | Empty destructor for the resistance record. |
| `status::ActionDefence::setup` | `0x02010c50` | Sets up a resistance record for a party member or for a monster, by its index, depending on the character type. |
| `status::ActionDefence::setupPlayer` | `0x02010c68` | Fills the resistance record for a party member: no resistance to any element or status, except a built-in value of 3 against two of the effects (the Mahotora and Megante ones). |
| `status::ActionDefence::setupMonster` | `0x02010cc8` | Fills the resistance record for a monster by reading the packed resistance bits from that monster's data row, one small field per spell, element or status type. |
| `status::ActionDefence::getEffect` | `0x02010dc4` | Works out how likely an attack of one resistance family lands, as a number out of 1000, from a character's resistance level (0 to 7, where higher means more resistant). Some families roll a random number against the chance, others return the chance itself; heroes with a special flag set shift the level down first, and monsters with that flag use a fixed family. |
| `status::ActionDefence::exec` | `0x02010ffc` | Looks up how well this character resists a given kind of attack (fire, ice, sleep, curses and so on, each stored as its own resistance level) and returns the chance, out of 1000, that it works. Heroes with the special flag always return 1000; the last few kinds are fixed chances such as one in two or one in four. |
| `status::ActionDefence::getEffectAI` | `0x02011230` | Same idea as the resistance chance function, but meant for the enemy AI when it is judging a move: it returns the plain chance without rolling a random number, so the AI sees a steady value. |
| `status::ActionDefence::execAI` | `0x02011334` | Looks up the character's resistance level for the kind of attack asked about and returns the chance, out of 1000, that it works, for the enemy AI to weigh up. The fixed-chance kinds return their fixed value without a random roll. |
| `status::ActionDefence::execAction` | `0x020114ac` | Gets the chance that an action's attack lands on this character, reading the action's resistance kind and strength from the action table. For a hero it uses a fixed family and the action's low bits; for a monster it goes through the full per-kind lookup. |
| `status::ActionDefence::execActionAI` | `0x0201155c` | The AI version of the same question: how likely an action is to affect this character, read from the action table, with no random roll. Heroes use a fixed family; monsters use the per-kind AI lookup. |

### `src/main/status/ActionExec.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::unkfunc_dqv_020212e0` | `0x020212e0` | Answers yes if the actor wears one of four particular pieces of equipment and the action passes a check made by another function; otherwise no. Seems to be an equipment effect that changes how an action works; the items are not named here. |
| `status::unkfunc_dqv_02021348` | `0x02021348` | Answers yes if the actor wears any of about ten particular pieces of equipment, no otherwise. It is a fixed list check on the worn gear; what the list stands for is not clear from the code. |
| `status::unkfunc_dqv_0202142c` | `0x0202142c` | Answers yes if the actor wears any of five particular pieces of equipment (a subset of the longer list checked next door), no otherwise. |
| `status::unkfunc_dqv_02021498` | `0x02021498` | Answers yes if the actor wears any of five particular pieces of equipment (the other part of the longer list checked next door), no otherwise. |
| `status::getUsuallyAttackEffectValue` | `0x02021504` | Works out the damage of an ordinary attack. It takes the attacker's attack power against half the target's defence, adds a random spread, and handles tiny damage with a small random roll instead. If the attacker lands a critical hit or one of the two special smashing hits, that result replaces the normal one. |
| `status::unkfunc_dqv_0202163c` | `0x0202163c` | A variant of the ordinary attack damage calculation that uses the same formula but with no random spread when the target is a hero and the damage is small or large. Critical and smashing hits still replace the result. Callers not identified; seems to be for showing or judging an expected damage. |
| `status::getKaishinAttackEffectValue` | `0x02021718` | Damage of a critical hit (the Japanese kaishin): the attacker's attack power times a random factor of 100 to about 116 percent. The target's defence is read but not used. |
| `status::getTsukon1AttackEffectValue` | `0x02021748` | Damage of the first kind of smashing hit (tsukon): the attacker's attack power with a random bonus of 0 to 5 percent. |
| `status::getTsukon2AttackEffectValue` | `0x0202175c` | Damage of the second kind of smashing hit (tsukon): five times the attacker's attack power. |
| `dss::getRandomVariation` | `0x0202176c` | Returns a value changed by a random percentage: it lowers it by up to the first amount and raises it by up to the second amount, in percent. |
| `status::execRula` | `0x02021788` | Tells whether the Rula spell (the town-warp field spell) can be used here: yes if the current stage allows it and has not disabled it. |
| `status::execRiremito` | `0x020217b0` | Tells whether the Riremito spell (the escape-from-dungeon field spell) can be used: the stage must allow it and not disable it, a related game value must be set, and the game must be in part 4 of the story. |
| `status::execImpas` | `0x020217fc` | Tells whether the Impas spell can be used: only in part 4, and only when the hero is facing a treasure chest of one of two particular types in the town. |
| `status::execLanaruta` | `0x02021848` | Tells whether the Lanaruta field spell can be used: the stage must allow it and not disable it, a stage flag must be clear, and in part 4 two extra game values must be in an allowed state. |
| `status::unkfunc_dqv_020218ac` | `0x020218ac` | Returns no in parts 5 and 6 of the game and yes otherwise. Seems to be a check that a feature is only for the other parts; the exact use is not identified. |
| `status::unkfunc_dqv_020218e0` | `0x020218e0` | Returns whether the current stage has random encounters, as yes or no. |
| `status::initCallMonster` | `0x020218f8` | Clears the record of monsters called to the battle: resets the index and count and empties the list of twelve called-monster slots. |
| `status::addCallMonster` | `0x02021918` | Adds a freshly called monster to the list of called monsters, marks it as a called friend, and sets its starting HP to a random 76 to 100 percent of its maximum (at least 1). |
| `status::getCallMonsterCount` | `0x0202196c` | Returns how many monsters have been called into the battle so far. |
| `status::getCallMonsterStatus` | `0x02021978` | Returns the called monster stored at the given position in the called-monsters list. |
| `status::setCallMonster` | `0x02021984` | Sets the flag that says a monster has been called in this battle. |
| `status::isCallMonster` | `0x02021990` | Returns the flag that says a monster has been called in this battle. |
| `status::callDifferentMonster` | `0x0202199c` | Brings a monster of a chosen kind into the battle as a called friend. It needs room (fewer than 12 monsters in all and fewer than 8 in the group), and puts it in the given group, in the group that already has that kind, or in the first empty one of the first four groups. Returns whether it was added. |
| `status::unkfunc_dqv_02021b14` | `0x02021b14` | If the actor has a certain flag set and a particular status effect (number 0x23) active, clears the flag and removes that status effect. Seems to end that effect early. |

### `src/main/status/ActionExecRandom.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::getRandomVariation` | `0x020129cc` | Returns a value changed by a random percentage: from the first amount below 100 percent up to the second amount above it. |

### `src/main/status/BaseActionMessage.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::BaseActionMessage::setExecMessage` | `0x0203b854` | Fills in the four lines announced when an action is used (the message the battle shows first) by looking each one up for the action. |
| `status::BaseActionMessage::setResultMessage` | `0x0203b884` | Chooses the message shown after an action, depending on whether it worked and whether the target is a hero or a monster. It also handles a special message swap, notes a monster's death for the part 5 monster arena (a bet check or a record of which one fell), and in one mode replaces the text with a death message. |
| `status::BaseActionMessage::getExecMessage` | `0x0203b96c` | Loads the action's message data and returns the main announcement line for the action; the other three lines are always empty. |
| `status::BaseActionMessage::getResultMessage` | `0x0203b998` | Returns the after-action message for an action, using the success message if it worked and the failure message if not. |
| `status::BaseActionMessage::getResultSuccessMessage` | `0x0203b9ac` | Returns the message shown when an action succeeds: one text for a hero target and another for a monster. |
| `status::BaseActionMessage::getResultFailedMessage` | `0x0203b9cc` | Returns the message shown when an action fails: one text for a hero target and another for a monster. |
| `status::BaseActionMessage::unkfunc_dqv_0203b9ec` | `0x0203b9ec` | Loads the action's message data and returns one of its stored values (the field at offset 0x14); its use is not identified. |
| `status::BaseActionMessage::setExecMessage` | `0x0203ba00` | Fills in the four announcement lines for an action. This is a second, shorter copy of the same routine (probably a duplicate of the earlier one). |
| `status::BaseActionMessage::setResultMessage` | `0x0203ba1c` | A duplicate copy of the routine that chooses the message shown after an action; the body shown is the same as the larger copy. |
| `status::BaseActionMessage::setAddMessage` | `0x0203ba24` | Stores an extra message line for an action, and a second extra one only if it is not empty. |
| `status::BaseActionMessage::setMessageNotEnoughMp` | `0x0203ba30` | Sets up the messages for trying a spell without enough MP: the usual announcement for the action, followed by the not-enough-MP result. |
| `status::BaseActionMessage::setExecMessageAdd` | `0x0203ba6c` | Adds a second announcement line for one specific action (number 0x229); no other action is touched. |
| `status::BaseActionMessage::unkfunc_dqv_0203ba80` | `0x0203ba80` | In one particular situation (a game flag is on, the actor is not the first party member, and is using item 0x9A from the Item command) swaps the first announcement for a special line. Seems to be a scripted exception. |
| `status::BaseActionMessage::unkfunc_dqv_0203bacc` | `0x0203bacc` | Picks out the row of the wording-variant table for the given index and keeps it ready for the lookups that follow. |
| `status::BaseActionMessage::setSplitMessage` | `0x0203bb00` | Replaces the announce, result and extra lines of an action with their best wording variants for the situation (who is hit, how many, and so on), with a special case for one particular message. Returns whether any line was changed. |
| `status::BaseActionMessage::setSplitMessage` | `0x0203bb60` | Picks the wording variant for a single message line. It finds the message's row in the wording table, then tries a long list of conditions in order (how many heroes are alive, how many monsters, poison, alive or dead target, actor's sex and weapon, spells blocked, and so on) and returns the first line that fits, or the original message if none does. |
| `status::BaseActionMessage::getMessagePlayerOne` | `0x0203be20` | Wording check: returns the variant for when the target is a hero and only one party member is still standing, and marks that a variant was used. |
| `status::BaseActionMessage::getMessagePlayerMany` | `0x0203be74` | Wording check: returns the variant for when the target is a hero and two or more party members are still standing, and marks that a variant was used. |
| `status::BaseActionMessage::unkfunc_dqv_0203bec4` | `0x0203bec4` | Wording check: returns the variant that applies when the party count test (one member) holds, and marks that a variant was used. The exact meaning of the count is not identified. |
| `status::BaseActionMessage::unkfunc_dqv_0203bf04` | `0x0203bf04` | Wording check: returns the variant that applies when the party count test (two or more) holds, and marks that a variant was used. The exact meaning of the count is not identified. |
| `status::BaseActionMessage::unkfunc_dqv_0203bf40` | `0x0203bf40` | Wording check: returns the variant for when the action has exactly one target, and marks that a variant was used. |
| `status::BaseActionMessage::unkfunc_dqv_0203bf70` | `0x0203bf70` | Wording check: returns the variant for when the action has two or more targets, and marks that a variant was used. |
| `status::BaseActionMessage::getMessageMonster1G` | `0x0203bfa0` | Wording check: returns the variant for a single monster, when the monster group is of the first call type, and marks that a variant was used. |
| `status::BaseActionMessage::getMessageMonster2G` | `0x0203bfd8` | Wording check: returns the variant for a pair of monsters, when the monster group is of the second call type, and marks that a variant was used. |
| `status::BaseActionMessage::getMessageMonsterD` | `0x0203c010` | Wording check: returns the variant for a larger group of monsters, when the group is of the third call type, and marks that a variant was used. |
| `status::BaseActionMessage::unkfunc_dqv_0203c048` | `0x0203c048` | Wording check: returns the variant that applies when the target does not have the second poison status, and marks that a variant was used. |
| `status::BaseActionMessage::unkfunc_dqv_0203c090` | `0x0203c090` | Wording check: returns the variant that applies when the target has the second poison status, and marks that a variant was used. |
| `status::BaseActionMessage::unkfunc_dqv_0203c0d4` | `0x0203c0d4` | Wording check: returns a variant that applies when a certain status test on the target is false, and marks that a variant was used. The status is not identified. |
| `status::BaseActionMessage::unkfunc_dqv_0203c114` | `0x0203c114` | Wording check: returns a second variant that applies when the target has the second poison status, and marks that a variant was used. |
| `status::BaseActionMessage::unkfunc_dqv_0203c158` | `0x0203c158` | Part of choosing which wording of a battle message to show. Picks the record of variants for the action, and if the target is a monster that has changed form, returns that variant's message and marks the variant as used. Returns 0 when it does not apply. |
| `status::BaseActionMessage::unkfunc_dqv_0203c188` | `0x0203c188` | Message variant picker for the opposite case of the previous one: returns the variant used when the target has not changed into another monster, and marks it used. Returns 0 otherwise. |
| `status::BaseActionMessage::getMessageTargetAlive` | `0x0203c1b8` | Message variant picker: returns the 'target is still alive' wording of the battle message when the target is not dead, and marks the variant as used. Returns 0 otherwise. |
| `status::BaseActionMessage::getMessageTargetDead` | `0x0203c1ec` | Message variant picker: returns the 'target is dead' wording of the battle message when the target has died, and marks the variant as used. Returns 0 otherwise. |
| `status::BaseActionMessage::getMessageTargetAstoron` | `0x0203c220` | Message variant picker: returns the wording for a target that is under the Astoron status effect, and marks the variant as used. Returns 0 otherwise. |
| `status::BaseActionMessage::getMessageTargetNoMosyasu` | `0x0203c258` | Message variant picker: returns the wording for a target that is not under the Mosyasu status effect, and marks the variant as used. Returns 0 otherwise. |
| `status::BaseActionMessage::getMessageTargetNoSplitNoJouk` | `0x0203c290` | Message variant picker: returns the wording used when the target neither splits nor dodges (the two special cases checked by the next two pickers), and marks it used. Returns 0 if the variant does not exist or the target is one of those cases. |
| `status::BaseActionMessage::getMessageTargetSplit` | `0x0203c2dc` | Message variant picker: returns the wording for a target that splits (a monster that divides), if the action has such a variant, and marks it used. Returns 0 otherwise. |
| `status::BaseActionMessage::getMessageTargetJouk` | `0x0203c31c` | Message variant picker: returns the wording for a target that dodges (the 'Jouk' case), if the action has such a variant, and marks it used. Returns 0 otherwise. |
| `status::BaseActionMessage::getMessageWeaponEquipment` | `0x0203c35c` | Message variant picker: returns the wording used when the acting character has a weapon equipped, and marks it used. Returns 0 if there is no such variant or nothing is equipped. |
| `status::BaseActionMessage::getMessageNoWeaponEquipment` | `0x0203c3a0` | Message variant picker: returns the wording used when the acting character has no weapon equipped, and marks it used. Returns 0 otherwise. |
| `status::BaseActionMessage::getMessageActorMale` | `0x0203c3e4` | Message variant picker: returns the male wording of the battle message when the acting character is male, and marks it used. Returns 0 otherwise. |
| `status::BaseActionMessage::getMessageActorFemale` | `0x0203c418` | Message variant picker: returns the female wording of the battle message when the acting character is female, and marks it used. Returns 0 otherwise. |
| `status::BaseActionMessage::unkfunc_dqv_0203c44c` | `0x0203c44c` | Message variant picker for a party member as actor: returns a variant when the character is not one of the two special kinds (types 5 and 6), and marks it used. Exact meaning of the variant not identified. |
| `status::BaseActionMessage::unkfunc_dqv_0203c490` | `0x0203c490` | Message variant picker: for a party member of the two special kinds (types 5 and 6), or for any monster, returns one shared variant and marks it used. Exact meaning of the variant not identified. |
| `status::BaseActionMessage::unkfunc_dqv_0203c4e4` | `0x0203c4e4` | Message variant picker: returns a variant used when the target is male (by the same gender check as the actor versions), and marks it used. Returns 0 otherwise. |
| `status::BaseActionMessage::unkfunc_dqv_0203c51c` | `0x0203c51c` | Message variant picker: returns a variant used when the target is female, and marks it used. Returns 0 otherwise. |
| `status::BaseActionMessage::unkfunc_dqv_0203c554` | `0x0203c554` | Message variant picker for a party member as target: returns a variant when the character is not one of the two special kinds (types 5 and 6), and marks it used. Exact meaning not identified. |
| `status::BaseActionMessage::unkfunc_dqv_0203c598` | `0x0203c598` | Message variant picker for the target: for a party member of the two special kinds (types 5 and 6), or any monster, returns one shared variant and marks it used. Exact meaning not identified. |
| `status::BaseActionMessage::unkfunc_dqv_0203c5ec` | `0x0203c5ec` | Message variant picker for a few special actions (0x81, 0x137, 0x13B, seems to be travel or warp style spells): returns a variant when a story or map flag says the action cannot work, and marks it used. |
| `status::BaseActionMessage::unkfunc_dqv_0203c64c` | `0x0203c64c` | Message variant picker for actions 0x120 and 0x126: returns a variant only in the chapter where the carriage is used, on the plain field type, when the party cannot get off the carriage. |
| `status::BaseActionMessage::getMessageNoUse` | `0x0203c6ac` | Message variant picker for 'cannot use it here' style messages. For several travel and warp actions it checks the current place, chapter and story flags, and returns the 'no effect here' wording when the place does not allow it. |
| `status::BaseActionMessage::getMessageRulaOff` | `0x0203c800` | Message variant picker: returns the wording for when the Rula (warp to a town) type actions are disabled on the current map or by a flag, and marks it used. |
| `status::BaseActionMessage::getMessageRiremitoOff` | `0x0203c880` | Message variant picker: for action 0x82 (seems to be the escape-from-dungeon spell, Riremito), returns the wording used when that spell is disabled in the current place, and marks it used. |
| `status::BaseActionMessage::unkfunc_dqv_0203c8c0` | `0x0203c8c0` | Message variant picker: for action 0x14B only, returns one fixed variant if the record has it, and marks it used. |
| `status::BaseActionMessage::unkfunc_dqv_0203c8f4` | `0x0203c8f4` | Message variant picker for action 0x84 in the chapter that has furniture chests in towns. Returns the first chest variant when the chest the player is facing is of one kind (0x44) in a particular state (3), and marks it used. |
| `status::BaseActionMessage::unkfunc_dqv_0203c960` | `0x0203c960` | Message variant picker for action 0x84 in the town chest chapter: returns the second chest variant when the chest in front of the player is of kind 0x44 in state 5. |
| `status::BaseActionMessage::unkfunc_dqv_0203c9cc` | `0x0203c9cc` | Message variant picker for action 0x84 in the town chest chapter: returns the third chest variant when the chest in front of the player is of kind 0x44 in state 4. |
| `status::BaseActionMessage::unkfunc_dqv_0203ca38` | `0x0203ca38` | Message variant picker for action 0x84 in the town chest chapter: returns the fourth chest variant when the chest in front of the player is of kind 0x44 in state 1 or 2. |
| `status::BaseActionMessage::unkfunc_dqv_0203cab0` | `0x0203cab0` | Message variant picker for action 0x84 in the town chest chapter: returns the fifth chest variant when the chest in front of the player is of the other kind (0x33) in state 3. |
| `status::BaseActionMessage::unkfunc_dqv_0203cb1c` | `0x0203cb1c` | Message variant picker for action 0x84 in the town chest chapter: returns the sixth chest variant when the chest in front of the player is of kind 0x33 in state 5. |
| `status::BaseActionMessage::unkfunc_dqv_0203cb88` | `0x0203cb88` | Message variant picker for action 0x84 in the town chest chapter: returns the seventh chest variant when the chest in front of the player is of kind 0x33 in state 4. |
| `status::BaseActionMessage::unkfunc_dqv_0203cbf4` | `0x0203cbf4` | Message variant picker for action 0x84 in the town chest chapter: returns the eighth chest variant when the chest in front of the player is of kind 0x33 in state 1 or 2. |
| `status::BaseActionMessage::unkfunc_dqv_0203cc6c` | `0x0203cc6c` | Message variant picker: for action 0x84 only, returns one fixed variant if the record has it, and marks it used (the fallback after the chest-specific ones). |
| `status::BaseActionMessage::unkfunc_dqv_0203cc9c` | `0x0203cc9c` | Message variant picker for actions 0x154, 0x15D and 0x17D: gathers the non-empty entries of up to 11 alternative messages and returns one of them at random, so the same action can show different lines. |
| `status::BaseActionMessage::getMessageZero` | `0x0203cdc8` | Selects the message variant record and always returns 0 (no variant). Seems to be the placeholder for a variant slot that is unused. |
| `status::BaseActionMessage::unkfunc_dqv_0203cdd4` | `0x0203cdd4` | Message variant picker: returns one fixed variant if the record has it, and, unlike the others, sets the used-flag to 1 instead of 0. |

### `src/main/status/BaseActionStatus.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::BaseActionStatus::clearWork` | `0x0201eb88` | Clears the action's scratch work value to 0. |
| `status::BaseActionStatus::setEffectValue` | `0x0201eb94` | Stores the effect amount of the current action (damage, healing and so on), with separate values for party members and for monsters. |
| `status::BaseActionStatus::getEffectValue` | `0x0201eba4` | Returns the effect amount of the current action for the given target: the party member value if it is a party member, the monster value if it is a monster, otherwise 0. |
| `status::BaseActionStatus::actionTypeDamage` | `0x0201ebc4` | Applies a damaging action to the target and returns whether it did anything. Handles the special attacks (taking about 80 percent of HP, leaving 1 HP, halving HP, wiping a monster's EXP and gold, a Dragoram-style hit that can change the monster, the self-sacrifice Megante move that can kill the target) and otherwise subtracts the action's effect amount, with metal monsters taking only 1 from one action. |
| `status::BaseActionStatus::actionTypeRecovery` | `0x0201ef00` | Applies a healing action: if the target is hurt, adds the effect amount to its HP and returns 1; if it is already at full HP, zeroes the party value and returns 0. |
| `status::BaseActionStatus::actionTypeInstantDeath` | `0x0201ef4c` | Applies an instant-death action to the target. Some actions remove a monster from the battle outright or wipe its rewards, otherwise the target's HP is dropped to nothing and the death animation starts unless the target resists. |
| `status::BaseActionStatus::actionTypeRebirth` | `0x0201f01c` | Applies a revival action (still parked as assembly in the source file). For a party member it brings back a dead character with set HP (some spells have only a 50 percent chance, some restore half or full HP); for a monster it checks for a free group slot, brings it back and restarts its animation and rewards. Returns whether anyone was revived. |
| `status::BaseActionStatus::actionTypeAddMP` | `0x0201f2e8` | Applies a magic points restoring action: adds the effect amount to the target's MP without going over the maximum, and returns 1 if it did something (always 1 for one special action). |
| `status::BaseActionStatus::actionTypeSubMP` | `0x0201f35c` | Applies an action that drains magic points: removes MP from the target (no more than it has), and for the Mahosute-style action gives the drained MP to the user. Returns whether it worked, and forces 1 for two special actions. |
| `status::BaseActionStatus::actionTypeStatusClear` | `0x0201f3f8` | Applies a cure action that removes status effects from the target (such as sleep and paralysis style ones, a curse, poison style ones, or a buff). Different action IDs clear different status effects, and it returns 0 if there was nothing to cure. |
| `status::BaseActionStatus::actionTypeCallFriend` | `0x0201f664` | Applies an action that makes monsters call allies into the battle. Depending on the action ID it calls a same-kind monster, calls several, or summons one specific monster, marking it as met in the monster book; returns whether anyone arrived, and respects the 12 monster limit. |
| `status::BaseActionStatus::unkfunc_dqv_0201fa1c` | `0x0201fa1c` | For two specific actions, moves the target character to the front of the party order, keeping the others in order and leaving out members who are in the carriage. Always returns 1. |
| `status::BaseActionStatus::unkfunc_dqv_0201fab0` | `0x0201fab0` | Takes the tactics setting stored in the call-monster data and applies it as the battle command to every party member except player number 1 (seems to be the hero, who is controlled manually). |
| `status::BaseActionStatus::unkfunc_dqv_0201fb04` | `0x0201fb04` | Removes the target from the battle (as monster clear out, with no item drop) and returns 1. |
| `status::BaseActionStatus::actionTypeAddStrength` | `0x0201fb10` | Applies a strength-raising item or action: if the target can grow, adds to its strength up to the cap of 255 and records the amount; returns 0 if it cannot grow or is already at the cap (and notes the cap case). |
| `status::BaseActionStatus::actionTypeAddAgility` | `0x0201fb88` | Applies an agility-raising item or action: if the target can grow, adds to its agility up to the cap of 255 and records the amount; returns 0 if it cannot grow or is already at the cap (and notes the cap case). |
| `status::BaseActionStatus::actionTypeAddProtection` | `0x0201fc14` | Applies a defence-raising item or action: if the target can grow, adds to its protection up to the cap of 255 and records the amount; returns 0 if it cannot grow or is already at the cap (and notes the cap case). |
| `status::BaseActionStatus::actionTypeAddWisdom` | `0x0201fc8c` | Applies a Wisdom stat boost from an item or spell to a character who can still grow. The gain is trimmed so the stat stops at 255, and it fails (with a flag noting the stat was already maxed) if there is no room left. |
| `status::BaseActionStatus::actionTypeAddHpMax` | `0x0201fd18` | Applies a max HP boost (such as from a stat seed) to a character who can grow. The gain is trimmed so max HP stops at 999, and it fails and flags it if already at 999. |
| `status::BaseActionStatus::actionTypeAddMpMax` | `0x0201fdb0` | Applies a max MP boost to a character who can grow. The gain is trimmed to stop at 999, and it fails and flags it if the character is already at 999 or has no MP at all. |
| `status::BaseActionStatus::actionTypeAstoron` | `0x0201fe50` | Puts the Astoron condition on the target in battle. It lasts 3 turns for a party member and 4 for a monster, and a monster's picture switches to an altered colour animation. |
| `status::BaseActionStatus::actionTypeSpazz` | `0x0201fec8` | Puts the Spazz condition on the target in battle after dropping any guard stance. If the target already has it, only the 'already affected' message is queued. |
| `status::BaseActionStatus::actionTypeSleep` | `0x0201ff98` | Puts the target to sleep in battle after dropping any guard stance. Queues the 'already asleep' message if it was already asleep, and fails if the condition cannot be applied. |
| `status::BaseActionStatus::actionTypeManusa` | `0x0202006c` | Applies the Manusa condition to the target in battle. If it is already active, it clears a related flag and, when the same action caused it, queues the 'already affected' message. |
| `status::BaseActionStatus::actionTypeBaikiruto` | `0x020200dc` | Applies the Baikiruto attack boost to the target in battle. If one is already active, it fails and picks a message explaining why (already boosted, or a stronger one in place); otherwise it recalculates the attack value and records the condition. |
| `status::BaseActionStatus::actionTypeDefenceChange` | `0x02020174` | Applies a defence change (raising or lowering defence) to the target in battle. It clears an old change first if that one has worn off, and succeeds only when the defence value actually moved. |
| `status::BaseActionStatus::unkfunc_dqv_020201e8` | `0x020201e8` | Marks the target as having a guard-type defence set and records the condition for the current action. |
| `status::BaseActionStatus::actionTypeMahosute` | `0x02020204` | Applies the Mahosute condition to the target in battle: records it and reports no numeric effect. |
| `status::BaseActionStatus::actionTypeMahokanta` | `0x02020234` | Applies the Mahokanta condition (seems to be the spell reflecting barrier) to the target in battle, queueing the 'already affected' message if it was already on. |
| `status::BaseActionStatus::actionTypeMosyas` | `0x02020288` | Makes the acting monster take on another character's form (Mosyas): it fails if the target cannot be copied, otherwise it records which party member was copied and the condition on the actor. |
| `status::BaseActionStatus::unkfunc_dqv_020202ec` | `0x020202ec` | Records a status condition on the target for the current action, with no numeric effect shown. Used by an action type not yet identified. |
| `status::BaseActionStatus::actionTypeMahoton` | `0x02020310` | Applies the Mahoton condition to the target in battle, queueing the 'already affected' message if it was already on. |
| `status::BaseActionStatus::actionTypeDragoram` | `0x02020364` | Applies the Dragoram condition, which turns the target into its dragon form in battle. If it is already on, only the message flag is set. |
| `status::BaseActionStatus::actionTypeConfusion` | `0x020203b8` | Confuses the target in battle after clearing a related earlier state. Queues the 'already affected' message if the target was already confused. |
| `status::BaseActionStatus::unkfunc_dqv_02020444` | `0x02020444` | Drops the target's guard stance, then records a status condition on it for the current action. The specific condition is not identified. |
| `status::BaseActionStatus::actionTypePoison` | `0x020204e8` | Poisons the target in battle. If the stronger poison is already on, it queues a message about that. |
| `status::BaseActionStatus::unkfunc_dqv_0202053c` | `0x0202053c` | Sets a flag on the target, then records a status condition for the current action. The specific condition is not identified. |
| `status::BaseActionStatus::actionTypeCurse1` | `0x02020574` | Applies the first curse condition to the target in battle, failing if the target already has it. |
| `status::BaseActionStatus::actionTypeCurse2` | `0x020205b8` | Applies the second curse condition to the target in battle, failing if the target already has it. |
| `status::BaseActionStatus::actionTypeCurse3` | `0x020205fc` | Applies the third curse condition to the target in battle, failing if the target already has it. |
| `status::BaseActionStatus::unkfunc_dqv_02020640` | `0x02020640` | Applies status condition number 45 to the target in battle, failing if the target already has it. The condition is not named. |
| `status::BaseActionStatus::unkfunc_dqv_02020684` | `0x02020684` | Applies status condition number 46 to the target in battle, failing if the target already has it. The condition is not named. |
| `status::BaseActionStatus::unkfunc_dqv_020206c8` | `0x020206c8` | Records a status condition on the target for the current action with no numeric effect. The specific condition is not identified. |
| `status::BaseActionStatus::unkfunc_dqv_020206f8` | `0x020206f8` | Records a status condition on the target for the current action and marks it as a battle result. The specific condition is not identified. |
| `status::BaseActionStatus::actionTypeFizzleZone` | `0x0202071c` | Puts the Fizzle Zone condition on the target (a field that blocks spells) and records it as a battle result. |
| `status::BaseActionStatus::unkfunc_dqv_02020748` | `0x02020748` | Records a status condition on the target and sets a global flag to 1 for a party member or 0 for a monster. Purpose seems to be telling the two sides apart later. |
| `status::BaseActionStatus::unkfunc_dqv_02020784` | `0x02020784` | Stores a flag in a global variable. Set by the function just before it; the readers are not identified. |
| `status::BaseActionStatus::unkfunc_dqv_02020790` | `0x02020790` | If a certain check passes, swaps one status condition (number 47) for the current action's and succeeds; otherwise fails. The check seems to be about whether the area allows it. |
| `status::BaseActionStatus::unkfunc_dqv_020207c4` | `0x020207c4` | If a random battle can currently happen here, swaps status condition 47 for the current action's and succeeds; otherwise fails. |
| `status::BaseActionStatus::unkfunc_dqv_02020800` | `0x02020800` | If a random battle can happen here, applies status condition 44 unless 43 is already on, and succeeds; otherwise fails. Seems to be a pair of encounter modifying effects such as lowering or raising the encounter rate. |
| `status::BaseActionStatus::unkfunc_dqv_02020850` | `0x02020850` | For one specific action (number 415), moves the target to the front of the party order in battle and reorders the party. Fails for any other action. |
| `status::BaseActionStatus::unkfunc_dqv_020208dc` | `0x020208dc` | Always returns 1 (true). A stub that tells the caller that something is allowed. |
| `status::BaseActionStatus::unkfunc_dqv_020208e0` | `0x020208e0` | Always returns 0 (false). A stub that tells the caller that something is not allowed. |
| `status::BaseActionStatus::unkfunc_dqv_020208e4` | `0x020208e4` | Strips a character's battle boosts and transformations: ends Mosyas, the dragon form and Astoron (restoring the monster's normal colours), and clears barriers, reflection, defence changes, attack boosts and similar conditions. |
| `status::BaseActionStatus::actionTypeNone` | `0x02020a10` | The catch-all for special actions that have no standard type. It checks the action's ID and does that one thing: monsters vanishing, revival spells (including the all-out revive), the field spells such as return, teleport, light and monster repelling, forcing a fight, party reshuffles, and self damage. Returns whether the action worked. |
| `status::BaseActionStatus::characterClearOut` | `0x020211e8` | Removes a monster from the fight by dealing it huge damage and, depending on the mode, zeroing its experience and gold reward, then starts its disappearing animation. |
| `status::BaseActionStatus::setMonsterChange` | `0x0202126c` | Turns the 'monster change' flag of this action on or off. |
| `status::BaseActionStatus::isMonsterChange` | `0x0202128c` | Returns whether the 'monster change' flag of this action is on. |
| `status::BaseActionStatus::unkfunc_dqv_020212a4` | `0x020212a4` | Returns true only for one specific action number (71). |
| `status::BaseActionStatus::unkfunc_dqv_020212b0` | `0x020212b0` | Returns true for four specific action numbers (71, 401, 402 and 499), otherwise false. Seems to pick out a small special group of actions. |
| `__sinit_0208b500` | `0x0208b500` | Compiler generated start-up code that seems to build the global objects of this file before the game runs; no game logic of its own. |

### `src/main/status/BaseHaveItem.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::BaseHaveItem::BaseHaveItem` | `0x02010638` | Constructor for a list of held items. It does nothing by itself. |
| `status::BaseHaveItem::~BaseHaveItem` | `0x02010644` | Destructor for a list of held items. It does nothing. |
| `status::BaseHaveItem` | `0x02010648` | Copies another item list into this one, entry by entry (item, count and whether it is equipped). |
| `status::BaseHaveItem::clear` | `0x02010680` | Empties the whole item list, clearing every slot. |
| `status::BaseHaveItem::add` | `0x020106a4` | Adds one item to the list; a short wrapper around the single add function. |
| `status::BaseHaveItem::del` | `0x020106ac` | Removes the item in a slot; a short wrapper around the single delete function. |
| `status::BaseHaveItem::addOne` | `0x020106b4` | Puts a new item into the first empty slot with a count of 1 and returns that slot's position. Returns -1 for the 'no item' ID. |
| `status::BaseHaveItem::addNum` | `0x020106f4` | Adds copies of an item: if the item is already in the list, raises its count; otherwise puts it into the first empty slot. Returns the slot used. |
| `status::BaseHaveItem::delOne` | `0x02010750` | Clears one slot and tidies the list so the empty slot closes up. |
| `status::BaseHaveItem::delNum` | `0x02010768` | Uses up one of the item in a slot. When the count reaches zero the slot is cleared and the list is tidied. Returns false if the slot was already empty. |
| `status::BaseHaveItem::sort` | `0x02010794` | Tidies the item list by packing all used slots to the front, in their existing order, with empty slots at the end. |
| `status::BaseHaveItem::getCount` | `0x02010844` | Counts how many slots hold an item. |
| `status::BaseHaveItem::getMaxCount` | `0x0201086c` | Returns how many item slots this list has. |
| `status::BaseHaveItem::getItem` | `0x02010870` | Returns the item ID stored in a given slot. |
| `status::BaseHaveItem::getItemSortIndex` | `0x02010878` | Looks through the list for an item ID and returns its slot, or -1 if it is not held. |
| `status::BaseHaveItem::getItemData` | `0x020108a4` | Returns a pointer to the record (item, count, equipped) held in a given slot. |
| `status::BaseHaveItem::getItemCount` | `0x020108ac` | Returns how many of an item the character carries in the given bag slot. |
| `status::BaseHaveItem::isItem` | `0x020108b8` | Checks whether the bag holds an item with the given ID anywhere; returns 1 if so, otherwise 0. |
| `status::BaseHaveItem::getItemMax` | `0x020108e0` | Returns how many slots this bag has. |
| `status::BaseHaveItem::sort` | `0x020108e4` | Tidies the bag: moves all filled slots to the front in their old order and leaves the empty ones at the end. |
| `status::BaseHaveItem::sortEquipment` | `0x02010914` | Empty stub for sorting equipment; it does nothing in this build. |
| `status::BaseHaveItem::sortEquipmentForTest` | `0x02010918` | Takes the item in the given slot off (clears its equipped mark), then calls the equipment sort, which does nothing here. |
| `status::BaseHaveItem::resetEquipmentWithItemIndex` | `0x02010934` | Finds the equipped copy of the given item in the bag and unequips it. Stops after the first match. |
| `status::BaseHaveItem::isEquipment` | `0x02010974` | Returns whether the item in the given bag slot is currently equipped. |
| `status::BaseHaveItem::setCurse` | `0x02010984` | Sets or clears the cursed mark on a bag slot, but only if that item is one that can be cursed. |

### `src/main/status/BaseItem.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::BaseItem::initialize` | `0x02022924` | Empty set-up routine for a base item; it does nothing. |

### `src/main/status/BasePartyStatus.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::BasePartyStatus::BasePartyStatus` | `0x02032fec` | Creates the base party record with its starting values: two small unknown fields (1 and 0) and the wagon flag off. |
| `status::PartyStatus::unkfunc_dqv_02033008` | `0x02033008` | Seems to answer whether the party's wagon is in use right now: the wagon flag is on and the current stage allows a wagon and has the party in it. |
| `status::PartyStatus::unkfunc_dqv_02033030` | `0x02033030` | Seems to answer whether the wagon is usable on this stage: the wagon flag is on, the stage allows it, and the wagon check above also passes. |
| `status::BasePartyStatus::setGold` | `0x0203305c` | Sets the party's gold and keeps it between 0 and 999999. |
| `status::BasePartyStatus::getClampValue` | `0x02033074` | Keeps a number inside a lower and upper limit (the two helpers below do the work); used for gold, coins and similar counters. |
| `status::BasePartyStatus::getMin` | `0x02033084` | Helper that returns the larger of two numbers (despite its name); used as the lower limit step of the clamp. |
| `status::BasePartyStatus::getMax` | `0x0203308c` | Helper that returns the smaller of two numbers (despite its name); used as the upper limit step of the clamp. |
| `status::BasePartyStatus::addGold` | `0x02033094` | Adds gold to the party's purse (a negative amount takes it away) and keeps the total between 0 and 999999. |
| `status::BasePartyStatus::unkfunc_dqv_020330b0` | `0x020330b0` | Sets one of the party's running totals (seems to be a counter other than gold) and caps it at 99,999,000. What it counts is not identified. |
| `status::BasePartyStatus::setCasinoCoin` | `0x020330c8` | Sets the party's casino coins and keeps them between 0 and 9,999,999. |
| `status::BasePartyStatus::unkfunc_dqv_020330e0` | `0x020330e0` | Sets a small party counter that seems to be the small medals, capped at 999. |
| `status::BasePartyStatus::addPlayerMedalCoin` | `0x020330f8` | Adds small medals to the party's medal count and caps it at 999. |
| `status::PartyStatus::getBattleExp` | `0x02033114` | Returns the experience the party has earned in the current battle. |
| `status::PartyStatus::getBattleGold` | `0x02033118` | Returns the gold the party has earned in the current battle. |
| `status::PartyStatus::reflectBattleGold` | `0x0203311c` | At the end of a battle, doubles the battle's gold if a double-reward effect is active, then adds it to the party's gold. |
| `status::PartyStatus::setNoDamageEnable` | `0x02033138` | Turns the party's take-no-damage switch on or off. |
| `status::PartyStatus::setNoDamageEnableForMonster` | `0x02033144` | Turns the take-no-damage switch for the monsters' side on or off. |
| `status::PartyStatus::isExecMinadein` | `0x02033150` | Decides whether the team-up spell Minadein can be used: all four fighters outside the carriage must be able to join in. |
| `status::PartyStatus::isMinadeinEnable` | `0x020331a0` | Checks one character can join the Minadein team-up: alive, at least 10 MP, and not paralysed, asleep, sealed, confused or resting. |
| `status::PartyStatus::getMaxLevel` | `0x0203321c` | Returns the highest level among the party's members. |
| `status::PartyStatus::unkfunc_dqv_02033258` | `0x02033258` | Returns the level of the hero (player number 1) among all party members, or 0 if he is not there. |
| `status::PartyStatus::isPartyActionEnable` | `0x0203329c` | Returns 1 if at least one party member outside the carriage can still attack, otherwise 0. |
| `status::PartyStatus::isPoisonForMantan` | `0x020332ec` | Returns 1 if any living party member is poisoned (either poison kind). The Mantan name seems to be an automatic heal-up feature that uses spells. |
| `status::PartyStatus::destroyPoisonForMantan` | `0x0203335c` | Part of the automatic heal-up: finds a living member who knows the poison-curing spell and has the MP for it, picks the first poisoned member as the target, and casts it. Returns 0 if nobody can. |
| `status::PartyStatus::isRecoveryForMantan` | `0x02033458` | Returns 1 if any living party member is below full HP, so the automatic heal-up has something to do. |
| `status::PartyStatus::recoveryForMantan` | `0x020334bc` | Part of the automatic heal-up: for each of four healing spells it finds a member who can cast it, scores how useful it would be, picks the best spell, caster and target (the group heal covers every hurt member), and casts it. Returns 0 if nothing can be cast. |
| `status::PartyStatus::calcRecoveryValue` | `0x0203383c` | Scores one healing spell for the whole party and finds its best target, filling in the best value and its tie-break score for the caller. |
| `status::PartyStatus::calcRecoveryLocal` | `0x02033898` | For each living, hurt member, works out how much HP is missing and how well the given heal would fill it (as a percentage, then per MP spent). The group heal sums these over the party. |
| `status::PartyStatus::calcRecoveryLocalMax` | `0x020339e0` | Picks the party member with the best heal score (a tie goes to the better tie-break score) and records both numbers at that member's position. Returns that member's index, or -1. |
| `status::PartyStatus::getBehomalaTargetIndex` | `0x02033a3c` | Marks which party members are hurt and alive, so the group heal spell can be aimed at them. |
| `status::PartyStatus::isDemolition` | `0x02033aa0` | Seems to decide whether the party is wiped out (every one who could fight is down), with special cases for the hero being dead and for members of type 2 who keep the fight going. Returns 1 if it is a wipe. |
| `status::PartyStatus::unkfunc_dqv_02033c24` | `0x02033c24` | Returns 1 if the party is just one living member of type 2 (player number 2), otherwise 0. |
| `status::PartyStatus::unkfunc_dqv_02033c78` | `0x02033c78` | Returns 1 if any living member in the party (carriage members included) is player number 2. |
| `status::PartyStatus::unkfunc_dqv_02033cc4` | `0x02033cc4` | Returns 1 if at least one party member is alive, 0 if everyone is down. |
| `status::PartyStatus::unkfunc_dqv_02033d08` | `0x02033d08` | Brings fallen members back, each by their own setting: some stay down (the hero comes back with 1 HP only in one story mode), some return with 1 HP, some with full HP and MP. |
| `status::PartyStatus::unkfunc_dqv_02033e08` | `0x02033e08` | Returns the hero's status from the party list, or the first member if the hero is not in it. |
| `status::PartyStatus::getLevelupPlayer` | `0x02033e50` | Returns the index of the first party member who has just gained a level, or -1 if nobody has. |
| `status::PartyStatus::allRecovery` | `0x02033e90` | Fully restores every party member (calls each member's recovery). |
| `unkfunc_dqv_02033ec4` | `0x02033ec4` | Fully restores each party member who is still alive; fallen members are left as they are. |
| `status::PartyStatus::startBattle` | `0x02033f14` | Starts a battle for every party member, setting up each one's battle state. |
| `status::PartyStatus::execOfRoundInCarriage` | `0x02033f4c` | Runs the end-of-round updates for each party member that is outside the carriage. |
| `status::PartyStatus::giveItem` | `0x02033f88` | Gives an item to the first living member with free bag space and returns that member's index; if everyone is full it goes into the party's shared sack and returns -1. |
| `status::PartyStatus::getLeaderIndex` | `0x02033ffc` | Returns the index of the first living member who is outside the carriage (the one who leads the party), or -1. |
| `status::PartyStatus::reflectBattleExp` | `0x02034048` | At the end of a battle, doubles the earned experience if a double-reward effect is active, then gives it to every living member except those of type 3. |
| `unkfunc_dqv_020340c0` | `0x020340c0` | Counts the living members outside the carriage who are of a kind that gains levels (growth type). |
| `status::PartyStatus::getAliveCountOutsideCarriagePlayerOnly` | `0x02034130` | Returns how many living members are outside the carriage; if the party is a single type 2 member it returns 1 straight away. |
| `status::PartyStatus::unkfunc_dqv_02034184` | `0x02034184` | Counts the members able to take part: living, outside the carriage and not paralysed. It returns 1 right away in the two special lone-member cases. |
| `status::PartyStatus::forceReorder` | `0x020341fc` | When the carriage is entered, puts up to four living, non-paralysed members at the front of the party order. |
| `unkfunc_dqv_02034284` | `0x02034284` | Seems to set the marching order after a map change: loads the carriage table, finds the entry for the current map, and rebuilds the order (hero first, living before fallen, extra members last, a fixed order on one map in one story mode), then redraws the party in the field. |
| `unkfunc_dqv_02034660` | `0x02034660` | Clears the four saved party order slots back to empty. |
| `unkfunc_dqv_02034674` | `0x02034674` | Used when the world map screen starts: if a party order was saved earlier, puts the party members back in that order and refreshes the party on the field, then clears the saved order. |
| `status::PartyStatus::unkfunc_dqv_0203470c` | `0x0203470c` | Used when a battle starts: unless the battle is in a special mode, switches the party to battle mode and fills every member's HP to its maximum. |
| `unkfunc_dqv_0203475c` | `0x0203475c` | Saves the current party before a special party arrangement: remembers who is in the party and the display order, picks the first member who is still alive as the leader, then rebuilds the party with only that leader. Optionally refreshes the party on the field. |
| `unkfunc_dqv_02034818` | `0x02034818` | Undoes the temporary party arrangement: adds the saved members back, restores the saved display order, optionally refreshes the party on the field, and clears the saved lists. |
| `unkfunc_dqv_02034924` | `0x02034924` | Used when the world map or a town closes: puts the party back in battle mode and clears the walking damage (poison swamp style damage) of every member. |

### `src/main/status/BaseStatus.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::BaseStatus::BaseStatus` | `0x0200b4b0` | Builds a blank set of basic stats (experience, strength, defence, HP, MP, agility, wisdom, luck), all zero. |
| `status::BaseStatus::~BaseStatus` | `0x0200b4c8` | Empty clean-up for the basic stats record; does nothing. |
| `status::BaseStatus::clear` | `0x0200b4cc` | Resets all the basic stats (experience, strength, agility, defence, wisdom, HP, MP, luck) to zero. |
| `status::BaseStatus::setStrength` | `0x0200b4e4` | Sets the strength stat, keeping it between 0 and 255. |
| `status::BaseStatus::getClampValue` | `0x0200b4f8` | Helper that forces a number into a range by applying the lower limit and then the upper limit. |
| `status::BaseStatus::getMin` | `0x0200b508` | Helper that returns the larger of two numbers (used for the lower limit). |
| `status::BaseStatus::getMax` | `0x0200b510` | Helper that returns the smaller of two numbers (used for the upper limit). |
| `status::BaseStatus::addStrength` | `0x0200b518` | Adds a (possibly negative) amount to strength, keeping the result between 0 and 255. |
| `status::BaseStatus::setAgility` | `0x0200b530` | Sets the agility stat, keeping it between 0 and 255. |
| `status::BaseStatus::addAgility` | `0x0200b544` | Adds a (possibly negative) amount to agility, keeping the result between 0 and 255. |
| `status::BaseStatus::setProtection` | `0x0200b558` | Sets the defence stat, keeping it between 0 and 255. |
| `status::BaseStatus::addProtection` | `0x0200b56c` | Adds a (possibly negative) amount to defence, keeping the result between 0 and 255. |
| `status::BaseStatus::setWisdom` | `0x0200b584` | Sets the wisdom stat, keeping it between 0 and 255. |
| `status::BaseStatus::addWisdom` | `0x0200b598` | Adds a (possibly negative) amount to wisdom, keeping the result between 0 and 255. |
| `status::BaseStatus::setLuck` | `0x0200b5ac` | Sets the luck stat, keeping it between 0 and 255. |
| `status::BaseStatus::setHp` | `0x0200b5c0` | Sets the current HP, keeping it between 0 and 9999. |
| `status::BaseStatus::getClampValue2` | `0x0200b5d8` | Helper that forces a 16 bit number into a range by applying the lower limit and then the upper limit. |
| `status::BaseStatus::getMin2` | `0x0200b5e8` | Helper that returns the larger of two 16 bit numbers (used for the lower limit). |
| `status::BaseStatus::getMax2` | `0x0200b5f0` | Helper that returns the smaller of two 16 bit numbers (used for the upper limit). |
| `status::BaseStatus::setHpMax` | `0x0200b5f8` | Sets the maximum HP, keeping it between 0 and 9999. |
| `status::BaseStatus::addHpMax` | `0x0200b610` | Adds a (possibly negative) amount to maximum HP, keeping the result between 0 and 9999. Seems to be used for stat-up items and level gains. |
| `status::BaseStatus::setMp` | `0x0200b630` | Sets the current MP, keeping it between 0 and 999. |
| `status::BaseStatus::setMpMax` | `0x0200b648` | Sets the maximum MP, keeping it between 0 and 999. |
| `status::BaseStatus::addMpMax` | `0x0200b660` | Adds a (possibly negative) amount to maximum MP, keeping the result between 0 and 999. |

### `src/main/status/BattleResult.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::BattleResult::BattleResult` | `0x02030e6c` | Creates the battle result record; the work is done later by initialize. |
| `status::BattleResult::~BattleResult` | `0x02030e84` | Empty clean-up for the battle result record; does nothing. |
| `status::BattleResult::initialize` | `0x02030e88` | Resets the battle results: for every monster kind clears the defeat count, item drop count, level and the encountered mark, and resets the flags for victory, party wipe and who attacked first. |
| `status::BattleResult::addMonsterCount` | `0x02030ee4` | Counts one more defeated monster of the given kind, capped at 999. |
| `status::BattleResult::addItemCount` | `0x02030f08` | Counts one more item dropped by the given kind of monster, capped at 999. |
| `status::BattleResult::getMaxExp` | `0x02030f2c` | Looks up how much experience the given kind of monster is worth. |
| `status::BattleResult::getMaxGold` | `0x02030f5c` | Looks up how much gold the given kind of monster is worth. |
| `status::BattleResult::regenesisLevel` | `0x02030f8c` | Records the level a monster kind was met at, only if none was recorded yet, kept between 1 and 99. |
| `status::BattleResult::setEncount` | `0x02030fac` | Marks or unmarks a monster kind as met in battle (one bit in a list of flags). |
| `status::BattleResult::isEncount` | `0x02030ff0` | Tells whether the given monster kind has been met in battle. |
| `status::BattleResult::getEncountCount` | `0x02031014` | Counts how many monster kinds have been met in battle, checking 210 entries (seems to be a leftover count from an earlier game). |
| `status::BattleResult::getExpTotal` | `0x02031054` | Works out the total experience from one monster kind: its experience value times how many were defeated. |
| `status::BattleResult::getGoldTotal` | `0x02031068` | Works out the total gold from one monster kind: its gold value times how many were defeated. |
| `status::BattleResult::getItemIndex` | `0x0203107c` | Decides which item a monster kind drops for the results: nothing (-1) if none, the monster's item if one already dropped, or after more than 10 defeats of that kind even without one. Returns 0 for an unknown monster. |
| `status::BattleResult::getMonsterNo` | `0x020310f8` | Turns a monster list index into the monster number from the monster book table. |
| `status::BattleResult::getBookUnk02` | `0x02031124` | Reads an unidentified field from the monster book table entry for a monster list index. |
| `status::BattleResult::findMonster` | `0x02031150` | Searches the monster book table for a monster number and returns its position (one less than the table index), or -1 if not found. |
| `status::BattleResult::setDisablePlayerDemolition` | `0x0203119c` | Sets whether a party wipe (the fight ending in defeat) is disabled for this battle. |
| `status::BattleResult::isDisablePlayerDemolition` | `0x020311a8` | Tells whether a party wipe is disabled for this battle. |
| `__sinit_0208bc04` | `0x0208bc04` | Start-up code that builds the global battle result record before the game runs. |

### `src/main/status/CharacterStatus.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::CharacterStatus::CharacterStatus` | `0x02013354` | Builds a battle character's record with no character, no menu status and no damage animation. |
| `status::CharacterStatus::~CharacterStatus` | `0x020133a4` | Clean-up for a battle character's record; resets the same fields to their blank values. |
| `status::CharacterStatus::isActionEnable` | `0x020133c0` | Tells whether this character can act, by asking its stat record. |
| `status::CharacterStatus::isAttackEnable` | `0x020133cc` | Tells whether this character can attack, by asking its stat record. |
| `status::CharacterStatus::setup` | `0x020133d8` | Sets up a monster's character record: links its stat record and its battle stat record to each other, and clears the menu status flag. Does nothing for other character types. |
| `status::CharacterStatus::setMenuStatusFlag` | `0x02013418` | Marks which status change (for example which stat changed) the menu should show for this character, clearing any earlier mark. |
| `status::CharacterStatus::setNoneAnimation` | `0x02013434` | Clears the damage animation flags and sets the animations to none. |
| `status::CharacterStatus::setDamageAnimation` | `0x02013448` | Flags that the damage animation should play for this character. |
| `status::CharacterStatus::clearDamageAnimation` | `0x02013458` | Clears the flag for the damage animation. |
| `status::CharacterStatus::isDamageAnimation` | `0x02013468` | Tells whether the damage animation flag is set. |
| `status::CharacterStatus::setAddDamageAnimation` | `0x02013478` | Sets the extra damage animation flag (used for multi-target hits, seems to be). |
| `status::CharacterStatus::clearAddDamageAnimation` | `0x02013488` | Clears the "adding extra damage" bit in a battle character's animation flags. |
| `status::CharacterStatus::setDeathAnimation` | `0x0201349c` | Marks a battle character as playing its death animation. |
| `status::CharacterStatus::clearDeathAnimation` | `0x020134ac` | Clears the death animation mark on a battle character. |
| `status::CharacterStatus::isDeathAnimation` | `0x020134bc` | Tells whether a battle character is marked as playing its death animation. |
| `status::CharacterStatus::setDisappearAnimation` | `0x020134d0` | Marks a battle character as playing its disappear animation (fading out of the fight). |
| `status::CharacterStatus::clearDisappearAnimation` | `0x020134e0` | Clears the disappear animation mark on a battle character. |
| `status::CharacterStatus::isDisappearAnimation` | `0x020134f0` | Tells whether a battle character is marked as playing its disappear animation. |
| `status::CharacterStatus::setEscapeAnimation` | `0x02013504` | Marks a battle character as playing its escape animation (running away). |
| `status::CharacterStatus::clearEscapeAnimation` | `0x02013514` | Clears the escape animation mark on a battle character. |
| `status::CharacterStatus::isEscapeAnimation` | `0x02013524` | Tells whether a battle character is marked as playing its escape animation. |
| `status::CharacterStatus::setRebirthAnimation` | `0x02013538` | Marks a battle character as playing its rebirth animation (coming back to life). |
| `status::CharacterStatus::clearRebirthAnimation` | `0x02013548` | Clears the rebirth animation mark on a battle character. |
| `status::CharacterStatus::isRebirthAnimation` | `0x0201355c` | Tells whether a battle character is marked as playing its rebirth animation. |
| `status::CharacterStatus::printAction` | `0x02013574` | Empty function that does nothing; probably a debug print left out of the retail game. |
| `status::CharacterStatus::print` | `0x02013578` | Empty function that does nothing; probably a debug print left out of the retail game. |

### `src/main/status/DqvActionCheck.cpp`

| Function | Address | What it does |
|---|---|---|
| `unkfunc_dqv_02039b8c` | `0x02039b8c` | Prepares an action before it runs: unless it is a fight stadium battle, it clears the HP, MP and status change records of the special target and, for certain actions, turns the action into a double hit on the same target (two targets, the first one repeated). |
| `unkfunc_dqv_02039bf8` | `0x02039bf8` | Decides whether an action needs a special target: monsters using a cross fire style action get that target set, and another kind of action gets a special target and its effect value assigned to the player side or the monster side. Returns that target, or none. |
| `checkMahokantaReflect` | `0x02039ccc` | Checks whether a spell gets bounced back by Magic Reflect (Mahokanta). If the target reflects it, the actor becomes the target instead and is flagged as hit by the reflection. A few actions and missing targets are passed through untouched. |
| `checkTargetBeforeHit` | `0x02039d38` | Runs the checks on the target before an action lands: carriage area, revive spells on living characters, dead targets, Astoron, the dodge check, and poison already in effect. Returns 0 if any check stops the action, 1 if it can go ahead; it also applies the Bikill and Woosh style damage changes on the way. |
| `checkTargetZaoraruZaoriku` | `0x02039de8` | Checks revive spells. In towns it records a ring effect when the revive is used on a living character; in battle, using a revive spell on someone who is not dead fails with a message. Returns 0 when it fails, otherwise 1. |
| `checkNotOnDead` | `0x02039e48` | Returns 0 when the action cannot be used on a dead target but the target is dead, otherwise 1. |
| `checkTargetBaikiruto` | `0x02039eb4` | When the Bikill (attack boost) spell is cast on someone who already has it, sets the "it will not work again" messages. |
| `checkTargetAstoron` | `0x02039f00` | Checks whether the target is under Astoron (the steel body state) and the action is one it blocks; if so, sets the messages and returns 0 to stop the action, otherwise 1. |
| `checkTargetFubaha` | `0x02039f74` | For the Woosh style (breath protection) actions, marks the target and, if the protection is active, halves the two damage numbers of the action. |
| `checkTargetDefence` | `0x02039fd4` | Reduces the damage a target takes when it is defending: depending on which defend state it is in (and whether it wears a certain defensive item), the two damage numbers are halved or quartered. Skipped for sleeping, resting, paralysed or confused targets. |
| `checkTargetJouk` | `0x0203a128` | Checks whether the target dodges a physical action (a miss because of its evasion state, or by chance 1 in 6 when it wears a certain item). On a dodge it sets the messages, zeroes the result and returns 0. Not yet converted from assembly in the source. |
| `unkfunc_dqv_0203a278` | `0x0203a278` | Placeholder check that always lets the action go ahead. |
| `checkPoisonAgain` | `0x0203a27c` | When a poison action is used on a target already poisoned by that kind of poison, sets the "already poisoned" message and fails the action. Returns 0 on failure, otherwise 1. |
| `setMonsterChangeByMp` | `0x0203a318` | Records in the battle whether the target is out of MP (the monster change flag is set when its MP is zero, cleared otherwise). |
| `execFieldAction` | `0x0203a344` | Gives the final yes or no for actions used out in the field (jumping to a town, leaving a dungeon, treasure finding, changing the time of day, and the like). Each action asks its own routine or the saved result, and the function returns 1 on success. |
| `unkfunc_dqv_0203a448` | `0x0203a448` | Empty function that does nothing. |
| `checkTargetAfterHit` | `0x0203a44c` | Runs the follow up checks after an action hits a target: waking from confusion or sleep, an extra message for a few actions, and MP absorbing by the target. |
| `checkTargetReleaseConfusionSleep` | `0x0203a464` | After a damaging action, gives a target that is confused or asleep a chance to snap out of it (1 in 2 for party members, 1 in 4 for monsters), marks the status as released and adds the matching message. |
| `unkfunc_dqv_0203a5b4` | `0x0203a5b4` | For two specific actions, sets an extra message on the current target after the action. |
| `applyMahokite` | `0x0203a5f0` | Handles the MP absorb state (Mahokite): when an action that can be absorbed hits a living target with that state, the target gains MP equal to the action's cost and a message is added. Not used in towns. |
| `checkTargetMahokanta` | `0x0203a6b8` | Checks whether the target reflects a spell. It does so with the Magic Reflect state, or by chance 1 in 3 when wearing one of two items, and then stores the matching message. Returns 1 if reflected, otherwise 0. |
| `checkCarriageArea` | `0x0203a7c0` | Checks, in battle only, whether an action aimed at a party member is blocked because the character is riding in the carriage (the party wagon). Returns 1 if blocked, otherwise 0. |
| `checkActorStatusChangeRelease` | `0x0203a81c` | At the start of the actor's turn, runs its status effect countdown and returns 1 if it just woke from sleep, otherwise 0. |
| `checkConfusion` | `0x0203a858` | If the actor is confused, or just recovered from it, sets the message shown before its action. |
| `checkActorKaishin` | `0x0203a898` | Decides whether the actor lands a critical hit or a miss style result with its action. Party members get a 1 in 32 chance (1 in 2 with a certain item), a few actions have their own chances, and it sets the messages and sound for the critical hit (party or monster version). |
| `unkfunc_dqv_0203aa48` | `0x0203aa48` | Clears a flag on the actor and then, outside event battles and for certain actions, sets it again with a 1 in 6 chance for each of two special items the actor wears. |
| `execBefore` | `0x0203aac8` | Runs every check that can stop an actor from acting at the start of its action: in the carriage, Astoron, paralysis, sleep, rest, time stop, other blocking states, no MP, spell seal, curses, and the Minadein rule. Returns 1 if the action may go on, 0 if it was stopped. |
| `checkActorAstoron` | `0x0203abc0` | If the actor is under Astoron (steel body) it cannot act: sets the result to failed, adds the messages and returns 1, otherwise 0. |
| `checkSpazz` | `0x0203ac28` | If the actor is paralysed (or has just recovered), blocks the action and sets the matching message, the recovery case also marking the status as released. Returns 1 when it blocked, otherwise 0. |
| `checkSleep` | `0x0203acd4` | If the actor is asleep, blocks its action and sets the sleep message (one action is let through while setting a sleep attack flag). If it just woke up, sets the release message. Returns 1 when the action is blocked. |
| `checkActorRest` | `0x0203ad9c` | If the actor is resting (a state where it skips turns), blocks the action and sets the message. Returns 1 when blocked, otherwise 0. |
| `checkTimeStop` | `0x0203adec` | If time is stopped for the actor's side, blocks its action and sets the message. Returns 1 when blocked, otherwise 0. |
| `unkfunc_dqv_0203ae40` | `0x0203ae40` | Blocks the actor's action with a message when one specific blocking state is active (name not identified, it uses an unnamed status slot). Returns 1 when blocked, otherwise 0. |
| `checkMahoton` | `0x0203ae90` | For spells that a spell seal (Mahoton) affects: when the actor is sealed, the action fails, the messages are set, the MP is still spent and a failure flag is recorded. Returns 1 when sealed, otherwise 0. |
| `checkFizzleZone` | `0x0203af20` | Same idea as the spell seal check, for the fizzle zone state: spells fail with a message and the MP is still spent. Returns 1 when the spell fizzles, otherwise 0. |
| `checkActorCurses` | `0x0203af90` | Checks the three curse states on the actor. Each can make the action fail: a 1 in 4 chance to lose the action, a 1 in 4 chance for spells to fail (MP still spent), or a 1 in 2 chance for one particular action to be replaced when there are party members out of the carriage. Returns 1 when stopped. |
| `checkMinadein` | `0x0203b0cc` | Checks the Minadein rule: that action only works when the party meets the requirement, otherwise it fails with a message. Returns 1 when allowed, 0 when stopped. |
| `checkActorInCarriage` | `0x0203b110` | Returns 1 (and flags the actor as unable to act) when, in battle, the actor is a party member riding in the carriage; otherwise 0. |
| `checkUseMp` | `0x0203b150` | Checks the actor has enough MP for the action. If not, marks the action failed, flags the MP failure and sets the "not enough MP" message. Returns 1 if the action can go on, otherwise 0. |
| `isUseMp` | `0x0203b198` | Tells whether the actor has enough MP to use the action (a cost of 255 means all its MP, so it needs any left). |
| `applyActorEffectModifiers` | `0x0203b1d0` | Applies the actor side damage changes of an action in order: Psych Up (Tame), Manusa and Bikill. Does nothing when there is no actor. |
| `applyTargetEffectModifiers` | `0x0203b1ec` | Applies the target side damage changes of an action in order: miss attack, double, slayer weapons and one more adjustment. Does nothing when there is no actor. |
| `applyTame` | `0x0203b210` | If the actor has stored up power with Psych Up (Tame) and uses an attacking action, releases it and multiplies the damage by a random factor from 2.0 to 2.5. Skipped when the action is a critical hit. |
| `checkActorBaikiruto` | `0x0203b2cc` | When the actor has the Bikill attack boost and uses a boosted action on its first target, multiplies the damage numbers by 1.8 unless it is a critical hit. |
| `checkActorManusa` | `0x0203b34c` | When the actor is under the Manusa (illusion) state and uses a physical action, each of four possible source actions has a chance (5 or 3 in 8) of making the hit do nothing, zeroing the effect values. |
| `applyMissAttack` | `0x0203b458` | After a battle action, cancels the effect of two kinds of 'next attack misses' flags on the acting character (a status flag and the confusion one), zeroing the action's damage and effect values so the attack does nothing. |
| `checkActorDouble` | `0x0203b4c4` | For attacks that hit several targets in turn (a double-hit style weapon), scales the damage down for each later target: full for the first, then 80, 70, 50, 30 and 20 percent, keeping at least 1 or a random 0 to 1 at the low end. |
| `applySlayerWeapons` | `0x0203b59c` | Boosts a weapon attack by half again when the attacker holds a slayer-type weapon and the target is the matching kind (undead or dragon), unless a critical-hit flag is already set. |
| `unkfunc_dqv_0203b664` | `0x0203b664` | Empty hook that does nothing; apparently a placeholder in the list of per-attack checks. |
| `unkfunc_dqv_0203b668` | `0x0203b668` | Small wrapper that just runs the drain-weapon check for this action. |
| `applyDrainWeapon` | `0x0203b670` | For a weapon that drains life, heals the attacker by a quarter of the damage just dealt, marks the target as having an extra recovery effect, and queues the extra battle message. |
| `useMp` | `0x0203b6d8` | Takes the MP cost of the chosen action from the caster. Handles a cheaper fixed cost with a certain equipped item, the all-MP case (cost 0xFF), and one action (0x12) that charges every party member who is not in the carriage. |
| `checkSelfTargetAlive` | `0x0203b7d0` | Checks that an action aimed at the user themselves is still allowed: returns 0 only when the actor targets itself, is dead, and the action is not the one special case that works on the dead; otherwise 1. |
| `status::loadActionMessageData` | `0x0203b820` | Looks up the table entry for the given action and keeps it as the current action data used when building battle messages. |

### `src/main/status/DqvActionEffect.cpp`

| Function | Address | What it does |
|---|---|---|
| `setActionEffectValueException` | `0x0203da08` | Applies special-case damage and effect value rules for individual actions, such as a sixth of max HP for one, a bonus against non-metal enemies for another, 150 or 125 percent boosts for groups of actions, a random roll based on attack power, and setting a time reverse flag for two others. |
| `unkfunc_dqv_0203dcac` | `0x0203dcac` | Counts how many of three particular equipment items the actor wears and, if any, cuts the action's effect value to 75 percent. |
| `unkfunc_dqv_0203dd18` | `0x0203dd18` | Runs special set-up before an action takes effect: picks which monster is called by summon actions, flags self-destruct style actions as ending the actor, hides a fleeing monster, sets targets for a two-hit action and for an all-party action, and edits the extra message for one action. Always returns 1. |
| `unkfunc_dqv_0203de70` | `0x0203de70` | Runs per-target special set-up for a few actions: for the all-party action it swaps in each living party member in turn as the actor, and for two follow-up actions it marks the actor when the first action was a self-sacrifice type. Always returns 1. |
| `execActionAfterOne` | `0x0203df4c` | Runs after the action hits one target: ends a two-target action early if the first target died, applies self-destruct flags, queues result messages for reflected, confused, sleeping and boosted states, and handles chance effects of a few actions such as a random throw or prayer ring break. Always returns 1. |
| `execActionAfter` | `0x0203e204` | Runs after the whole action is done: clears some temporary flags on the actor, and for a few actions rewrites the messages shown depending on whether any target was actually affected. Always returns 1. |

### `src/main/status/DqvActionEffectExec.cpp`

| Function | Address | What it does |
|---|---|---|
| `unkfunc_dqv_02043b38` | `0x02043b38` | The central switch that carries out an action's effect on the current target. It reads the action's type from its data and calls the matching routine (plain damage, healing, instant death, revive, MP changes, stat boosts, sleep, confusion, poison, curses and so on), and for summon-style actions sets the called monsters as targets. Returns whether the effect worked. |
| `execActionAddDamage` | `0x02043ebc` | Applies the extra status effect of three particular actions (sleep, poison, paralysis style) to a target that took damage, when the target does not resist, and adds the matching battle message. |
| `execActionAddDamageItemForceE` | `0x02044108` | After an attack, gives equipped weapons their chance to add a status on the target: sleep, confusion, paralysis or poison, each with its own odds and skipped if the target is immune or dead. |

### `src/main/status/DqvActionExecute.cpp`

| Function | Address | What it does |
|---|---|---|
| `execAction` | `0x0201dc54` | Runs a whole battle action from start to finish. It clears state, checks the action can go ahead, then for each target it works out the effect, builds the messages (including critical hit and reflect handling), and finally charges the MP cost. A separate shortcut path handles actions done with an item bag. |
| `execActionMainRoot` | `0x0201e044` | Handles the effect of an action on a single target: clears the target's per-battle record, runs the before step, the main step and the after step, and returns whether it worked. |
| `unkfunc_dqv_0201e0a0` | `0x0201e0a0` | Sets up an action in step mode (one piece at a time): records the action and parameters, clears work state, and if the action can go ahead, applies set-up and the MP cost. Otherwise marks the actor's action as failed. |
| `unkfunc_dqv_0201e138` | `0x0201e138` | Step mode: builds the 'what is about to happen' messages for the current target, and for one summon action picks the message depending on whether only one party member is out of the carriage. |
| `unkfunc_dqv_0201e1f0` | `0x0201e1f0` | Step mode: after one target is done, stores the result and builds the split messages, then runs the after-one-target step. |
| `unkfunc_dqv_0201e238` | `0x0201e238` | Step mode check: stops the action when a self-targeted action finds the actor dead, or when the target reflects the spell back. |
| `unkfunc_dqv_0201e274` | `0x0201e274` | Step mode set-up before the main effect: runs the first checks, looks for a critical hit from the actor, and clears a working value. |
| `execActionMain` | `0x0201e2ac` | Runs the main part of one target's action: checks the target is valid, applies the target and actor modifiers, checks whether the hit lands, applies equipment effects, then does the effect itself and builds the result messages. Returns 0 only when the action is cut short. |
| `unkfunc_dqv_0201e358` | `0x0201e358` | For a two-target action, checks for a critical hit again once the second target comes up. |
| `unkfunc_dqv_0201e388` | `0x0201e388` | Builds the result messages after an action has hit a target, including those for reflected spells, sleep, confusion, paralysis, poison, dragon transformation and similar effects, and handles special cases for a few actions such as a self-destruct. The code shown stops partway in this listing. |
| `unkfunc_dqv_0201eb00` | `0x0201eb00` | After the main effect lands, runs the extra effects in order: added status from the action, from equipment and from drain weapons, then the checks on the target and a finish step, and marks the target as done. |
| `execActionAfterStep` | `0x0201eb44` | At the end of an action, runs the final clean-up and marks the action as having succeeded if any target was affected. |

### `src/main/status/DqvEquipEffect.cpp`

| Function | Address | What it does |
|---|---|---|
| `unkfunc_dqv_0203f3f4` | `0x0203f3f4` | Equipment check before damage: a character holding one particular weapon may kill an enemy outright (otherwise the damage becomes 1), and another weapon can also kill instantly on a lucky roll. Returns 0 when the target was killed this way, so the normal damage is skipped. |
| `unkfunc_dqv_0203f558` | `0x0203f558` | Applies the side effects of certain equipped items after a battle action lands. A target wearing one item sometimes gains MP back from a spell (1 in 6), one reflects a quarter of the damage back at the attacker (1 in 2), and an attacker wearing a third hurts itself for a quarter of its own damage; each adds its own battle message. Still asm in the C file. |
| `unkfunc_dqv_0203f7d4` | `0x0203f7d4` | Checks whether the target carries a particular item that gets thrown away when it is the target of someone else's action (never for self-targeting or one specific action). If so, it throws the first such item out of the bag and returns 1, otherwise 0. |

### `src/main/status/DqvFloorTour.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvFloorTour::DqvFloorTour` | `0x02036460` | Sets up the debug floor tour: starting values (wait of 64 frames, first and last floor, time and kind choices), clears its counters and moves to phase 1 (resting). |
| `DqvFloorTour::onUpdate` | `0x02036500` | Each frame of the tour: updates the statistics counter, and once the wait time is over stops it, moves on to the next hour or kind, finds the next map that can be visited and goes there. |
| `DqvFloorTour::onUnk10` | `0x0203653c` | Runs while the tour has finished: opens a message window with a short FINISH note and closes it again once the player confirms. |
| `DqvFloorTour::start` | `0x02036574` | Starts the debug floor tour: begins at the first floor, builds the masks for which times of day and kinds to visit, finds the first visitable map, goes there and switches to running. |
| `DqvFloorTour::onUnk08` | `0x020365a4` | Called when the tour runs out of maps: prints the collected statistics and switches to the finishing phase. |
| `DqvFloorTour::visit` | `0x020365b8` | Takes the party to the tour's current map, if its map file exists: sets the hour and kind of day, puts a party in place, locks the player, starts the town at that map and starts the statistics (and the map sweep if enabled). If the floor has no name or file, the tour ends. |
| `DqvFloorTour::next` | `0x020366a4` | Steps the tour on to the next case: kind first, then each of 6 hours, then the next floor. |
| `DqvFloorTour::find` | `0x020366c8` | Looks forward from the current position for the next map the tour may visit, skipping the ones that do not qualify; ends the tour when it runs past the last floor. |
| `DqvFloorTour::isVisitable` | `0x020366f4` | Decides whether the current floor, hour and kind are worth visiting: the floor must exist, not be on the skip list, match the chosen hours and kinds, and its map file must exist. Returns 1 if so. |
| `DqvFloorTour::getTimeBit` | `0x020367b8` | Turns a time choice (one of six hours, 6 for the first four hours, 7 for all) into a bit mask. |
| `DqvFloorTour::getKindBit` | `0x020367fc` | Turns a kind choice (0, 1 or 2 for both) into a bit mask. |
| `DqvFloorTour::isSkipped` | `0x02036818` | Says whether a map number is on the tour's skip list (special or unsuitable maps such as event and test areas). Returns 1 to skip. |
| `__sinit_0208bf0c` | `0x0208bf0c` | Start-up code that builds the global floor tour object before the game runs; the body was not found in the source. |

### `src/main/status/DqvMapSweep.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvMapSweep::DqvMapSweep` | `0x020380ac` | Sets up the debug map sweep: wait of 60 frames per map, covers maps 0 to 0x15a, and moves to phase 1 (resting). |
| `DqvMapSweep::onUpdate` | `0x020380d0` | Each frame of the sweep: warps to the next map when 10 frames into the phase, and after the wait moves on to the next map, unless the player is still falling, in which case it waits 10 more frames. |
| `DqvMapSweep::start` | `0x02038108` | Starts the map sweep at the first map and switches to running. |
| `DqvMapSweep::next` | `0x02038118` | Moves the sweep on to the next map number, and stops (rests) when the last map has been done. |
| `DqvMapSweep::warp` | `0x02038148` | Warps the party into the sweep's current map: finds the map's name in the event list, builds the map file path in lower case, and if the file exists resets the status, locks the player and starts that town. |
| `__sinit_0208bf9c` | `0x0208bf9c` | Start-up code that builds the global map sweep object before the game runs; the body was not found in the source. |

### `src/main/status/DqvMemberStore.cpp`

| Function | Address | What it does |
|---|---|---|
| `unkfunc_dqv_0203e4b4` | `0x0203e4b4` | Resets the stored party member records: clears the per kind counters, then (optionally reloading the text) sets up the 15 people and three copy records for each of the 72 monster kinds, and clears all the in use flags. |
| `getMemberStoreBase` | `0x0203e580` | Returns the first of the three stored record slots for a monster kind. |
| `getMemberStoreNextCopy` | `0x0203e58c` | Returns which copy number of this monster kind will be handed out next (the high half of its counter). |
| `getMemberStoreUsedCopies` | `0x0203e59c` | Returns the bits showing which copies of this monster kind are already in use (the low half of its counter). |
| `setMemberStoreCounter` | `0x0203e5ac` | Stores the counter for a monster kind: the next copy to hand out and the copies in use. |
| `peekMemberStoreRecord` | `0x0203e5bc` | Finds which stored record a new monster of this kind would get, without taking it: picks a free copy number, then the first free of the kind's three slots, sets its name and copy, and returns its index (or -1 if full). The counter is not changed. |
| `wrapInRange` | `0x0203e6a0` | Wraps a number into a range: above the maximum gives the minimum, below the minimum gives the maximum. |
| `takeMemberStoreRecord` | `0x0203e6b4` | Takes a stored record for a joining monster of this kind: picks a free copy number, marks it used, updates the counter, fills the first free of the three slots and marks it in use. Returns its index, or -1 if all three are taken. |
| `freeMemberStoreRecord` | `0x0203e7c0` | Frees a stored member record: clears its in use flag, gives its copy number back to the kind's counter, and wipes the record (except for the two story kinds, 0x10 and 0x11). |
| `countMemberStoreInUse` | `0x0203e824` | Counts how many stored member records are in use. |
| `countMemberStoreInUseExceptStory` | `0x0203e840` | Counts the stored records in use, leaving out the ones belonging to five particular kinds (0x10, 0x11, 0x52, 0x3a, 0x3b), which seem to be the story members. |
| `getMemberStoreInUse` | `0x0203e8d0` | Returns the index of the n-th record that is in use, or -1 if there are fewer. |
| `countMemberStoreKindInUse` | `0x0203e8f8` | Counts how many of a monster kind's three records are in use. |
| `resetMemberStoreRecord` | `0x0203e928` | Wipes one stored member record back to its fresh starting state, keeping its kind and index. |
| `countMemberStoreAtJisan` | `0x0203e954` | Counts the records flagged as waiting with the monster keeper (Jisan). |
| `getMemberStoreAtJisan` | `0x0203e970` | Returns the index of the n-th record waiting with the monster keeper, or -1. |
| `countMemberStoreAtLuida` | `0x0203e998` | Counts the records flagged as waiting at Luida's bar. |
| `getMemberStoreAtLuida` | `0x0203e9b4` | Returns the index of the n-th record waiting at Luida's bar, or -1. |
| `setMemberStoreInUse` | `0x0203e9dc` | Sets or clears the in use flag of a stored member record. |
| `isMemberStoreInUse` | `0x0203e9fc` | Returns whether a stored member record is in use. |
| `setMemberStoreAtLuida` | `0x0203ea10` | Sets or clears the flag marking a record as waiting at Luida's bar. |
| `isMemberStoreAtLuida` | `0x0203ea30` | Returns 1 if a record is flagged as waiting at Luida's bar. |
| `setMemberStoreAtJisan` | `0x0203ea48` | Sets or clears the flag marking a record as waiting with the monster keeper (Jisan). |
| `isMemberStoreAtJisan` | `0x0203ea68` | Returns 1 if a record is flagged as waiting with the monster keeper (Jisan). |
| `__arraydtor$1047` | `0x0203ea80` | Compiler generated code that takes down an array of member records (seems to be the global stored records); the body was not found in the source. |
| `dss::BitFlag` | `0x0203ea9c` | Compiler generated constructor for a one byte flag holder (a set of on/off bits) used for the record flags; the body was not found in the source. |
| `__sinit_0208c018` | `0x0208c018` | Start-up code that builds the global stored member records and their flag bytes before the game runs; the body was not found in the source. |

### `src/main/status/DqvNode.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvSugorokuSquare::set` | `0x020399a8` | Fills in one square of the sugoroku (board game) board: its id, panel picture, kind, and the map and square it leads out to. |
| `DqvSugorokuSquare::setNext` | `0x020399c0` | Links a sugoroku square to the one ahead on a given way, and tells that square that this one leads to it. |
| `DqvSugorokuSquare::addPrev` | `0x020399d8` | Records a square that leads into this one, in the first free of its backwards links (the first is left alone). |
| `DqvSugorokuSquare::clear` | `0x020399fc` | Clears a sugoroku square: all forward and backward links, its id, panel, kind and exit. |

### `src/main/status/DqvPartySlots.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvPartySlots::DqvPartySlots` | `0x02037658` | Constructor of the party slot list; the body is empty, the member and player entries it holds are built by their own constructors. |
| `DqvPartySlots::~DqvPartySlots` | `0x02037694` | Destructor of the party slot list; the body is empty, the entries it holds are taken down automatically. |
| `DqvPartySlots::clear` | `0x020376b0` | Empties the party slot list: clears the 10 member entries and sets the order tables (4 front, 7 back, 2 of a special type) to empty. |
| `DqvPartySlots::add` | `0x0203770c` | Adds a character to the party in the first free slot: slots 0 to 7 for the front, 8 and 9 otherwise. Returns 1 if added, 0 if full. |
| `DqvPartySlots::remove` | `0x02037760` | Removes a party member: saves the player's record, clears the slot and closes the gap in the order. |
| `DqvPartySlots::store` | `0x02037794` | Saves a party member's current record back to storage. |
| `DqvPartySlots::unkfunc_dqv_020377ac` | `0x020377ac` | Fills a slot with a new character: sets up the player, marks the slot in use and puts it in the party order. |
| `DqvPartySlots::place` | `0x020377e0` | Puts a slot into the party order: into the special list first if it is of that type, otherwise the first free place in the front list, or else the back list. |
| `DqvPartySlots::compact` | `0x0203785c` | Removes one member from the party places by position: it counts through the walking party, the wagon and the extra places in order, blanks the matching entry, then slides the remaining entries up to close the gap. |
| `dss::swap` | `0x02037958` | Seems to swap two whole numbers in place; it is the small helper the party place lists use to shuffle entries. |
| `DqvPartySlots::getSlot` | `0x02037964` | Looks up which member sits at a given position when the walking party, the wagon and the extra places are read as one long list, and returns that member's slot (or -1 for none). |
| `DqvPartySlots::unkfunc_dqv_02037a14` | `0x02037a14` | Returns the member in one position of the walking party list. |
| `DqvPartySlots::unkfunc_dqv_02037a20` | `0x02037a20` | Returns the member in one position of the wagon list. |
| `DqvPartySlots::unkfunc_dqv_02037a30` | `0x02037a30` | Returns the member in one position of the extra places list. |
| `DqvPartySlots::setOrder` | `0x02037a40` | Sets the walking party order: up to four chosen members go to the front, and everyone else already in the party moves to the wagon list in their old order. |
| `DqvPartySlots::getCount` | `0x02037b24` | Counts every member placed anywhere: the walking party, the wagon and the extra places. |
| `DqvPartySlots::getPartyCount` | `0x02037b40` | Counts the members in the walking party and the wagon, leaving out the extra places. |
| `DqvPartySlots::getCount3340` | `0x02037b54` | Counts how many of the four walking party places are filled. |
| `DqvPartySlots::getCount3350` | `0x02037b78` | Counts how many of the seven wagon places are filled. |
| `DqvPartySlots::getCount336c` | `0x02037b9c` | Counts how many of the two extra places are filled. |
| `DqvPartySlots::isIn3340` | `0x02037bc0` | Tells whether a given member is in the walking party (1 yes, 0 no). |
| `DqvPartySlots::isIn3350` | `0x02037be8` | Tells whether a given member is in the wagon (1 yes, 0 no). |
| `DqvPartySlots::isIn336c` | `0x02037c14` | Tells whether a given member is in the extra places (1 yes, 0 no). |
| `DqvPartySlots::isGrowType` | `0x02037c40` | Tells whether a member is of the kind that grows (levels up) in the normal way, as opposed to the special member types. |
| `DqvPartySlots::isType3` | `0x02037c70` | Tells whether a member is of type 3, one of the special kinds of party member. |
| `DqvPartySlots::isType4` | `0x02037c88` | Tells whether a member is of type 4, one of the special kinds of party member. |
| `DqvPartySlots::getPlayer` | `0x02037ca0` | Returns the stored status record of one of the ten party members. |
| `DqvPartySlots::unkfunc_dqv_02037cac` | `0x02037cac` | Writes a member into one position of the walking party list. |
| `DqvPartySlots::unkfunc_dqv_02037cb8` | `0x02037cb8` | Writes a member into one position of the wagon list. |
| `DqvPartySlots::unkfunc_dqv_02037cc8` | `0x02037cc8` | Writes a member into one position of the extra places list. |

### `src/main/status/DqvPhaseTask.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvPhaseTask::run` | `0x02038248` | Runs one frame of a small step-by-step task: when a new step was requested it switches to it and restarts the frame count, then runs the update (step 2) or a finish hook (step 3) and counts the frame. |
| `DqvPhaseTask::onUnk08` | `0x02038284` | Empty hook that tasks built on the step-by-step base can fill in; does nothing here. |
| `DqvPhaseTask::onUnk10` | `0x02038288` | Empty hook for the finishing step of a step-by-step task; does nothing here. |

### `src/main/status/DqvPlayerSweep.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvPlayerSweep::DqvPlayerSweep` | `0x02044c04` | Sets up the player sweep debug task as switched off. |
| `DqvPlayerSweep::onUpdate` | `0x02044c14` | Each frame, once any screen fade is over, moves the player to the next spot on a 5 by 5 grid of positions in town, waits 10 frames there, and moves on until all 25 are visited. Seems to be a debugging aid for walking the player across a map. |
| `DqvPlayerSweep::start` | `0x02044ca4` | Starts the player sweep: switches it on, begins at the first grid spot and enters the working step. |
| `__sinit_0208c1b4` | `0x0208c1b4` | Start-up code that runs once when the game loads, setting up the player sweep debug task object (seems to be its automatically generated constructor call). |

### `src/main/status/DqvStatusChangeRecords.cpp`

| Function | Address | What it does |
|---|---|---|
| `unkfunc_dqv_020164f8` | `0x020164f8` | Remembers which action type goes with a status effect, so the message code that follows knows what kind of action it is describing. |
| `unkfunc_dqv_0201652c` | `0x0201652c` | Finds the battle message for a status effect and an action: it prefers a record matching both, then one for that status with no specific action, then any record for that status, else the first record. Keeps the choice for later use and returns its position. |

### `src/main/status/DqvUnk0203cec0.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvUnk0203cec0::DqvUnk0203cec0` | `0x0203cec0` | Empty constructor of a small unnamed object; does nothing. |
| `DqvUnk0203cec0::~DqvUnk0203cec0` | `0x0203cec4` | Empty destructor of the same small unnamed object; does nothing. |

### `src/main/status/DqvUnk020efb2c.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvUnk020efb2c::initialize` | `0x0203f28c` | Resets the shared battle arena (fight stadium) state: the in-arena flag, the bet (which monster and which side were picked) and the result are all cleared. |
| `__sinit_0208c0a0` | `0x0208c0a0` | Start-up code that runs once when the game loads, setting up the fight stadium state object (seems to be its automatically generated constructor call). |

### `src/main/status/GameFlag.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::GameFlag::GameFlag` | `0x020312dc` | Creates the game's story flags with every flag cleared (a list of 32 words of on/off bits). |
| `status::GameFlag::~GameFlag` | `0x020312f8` | Empty destructor of the story flags; does nothing. |
| `status::GameFlag::initialize` | `0x020312fc` | Resets all story flags to off, for a new game. |
| `status::GameFlag::set` | `0x02031304` | Turns one numbered story flag on. |
| `status::GameFlag::remove` | `0x02031320` | Turns one numbered story flag off. |
| `status::GameFlag::check` | `0x0203133c` | Asks whether one numbered story flag is on. |
| `status::GameFlag::clear` | `0x02031358` | Turns all 1024 story flags off. |
| `__sinit_0208bc24` | `0x0208bc24` | Start-up code that runs once when the game loads, setting up the story flag objects (seems to be their automatically generated constructor calls). |

### `src/main/status/GameStatus.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::GameStatus::GameStatus` | `0x02031368` | Creates the game status record with the play time at zero. |
| `status::GameStatus::~GameStatus` | `0x02031370` | Empty destructor of the game status record; does nothing. |
| `status::GameStatus::initialize` | `0x02031374` | Resets the play time to zero for a new game. |
| `status::GameStatus::setPlayTime` | `0x0203137c` | Sets the total play time, capped at a maximum (about 999 hours if it counts 60 ticks per second). |
| `status::GameStatus::addPlayTime` | `0x0203138c` | Adds time to the total play time, keeping it under the same cap. |
| `status::GameStatus::getPlayTime` | `0x020313a0` | Returns the total play time. |
| `status::GameStatus::resetUniqueID` | `0x020313a4` | Makes a new unique ID for this save from part of the console's hardware address plus a random byte. |
| `status::GameStatus::getUniqueID` | `0x020313d4` | Returns the save's unique ID, making one first if none exists yet. |
| `status::GameStatus::setUniqueID` | `0x020313e8` | Stores the save's unique ID, for example when loading a save. |
| `status::GameStatus::setLanguage` | `0x020313ec` | Sets the game's language: picks the text drawing mode (one for language 0, another for the rest) and tells the text system which language to read messages in. |
| `__sinit_0208bc74` | `0x0208bc74` | Start-up code that runs once when the game loads, setting up the game status object (seems to be its automatically generated constructor call). |

### `src/main/status/HaveAction.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::HaveAction::HaveAction` | `0x0200d7ec` | Creates the action holder and clears it. |
| `status::HaveAction::~HaveAction` | `0x0200d814` | Destructor of the action holder; the source shows it clearing the holder like the constructor. |
| `status::HaveAction::setBattleMode` | `0x0200d82c` | Marks the action holder as being in battle mode. |
| `status::HaveAction::isBattleMode` | `0x0200d838` | Asks whether the action holder is in battle mode. |
| `status::HaveAction::setTownMode` | `0x0200d84c` | Marks the action holder as being in town mode. |
| `status::HaveAction::isTownMode` | `0x0200d858` | Asks whether the action holder is in town mode. |
| `status::HaveAction::getActionMode` | `0x0200d86c` | Returns the action mode of a party member's action list: whether it is showing the town (everyday) actions or the battle actions. |
| `status::HaveAction::setActionMode` | `0x0200d878` | Sets the action mode of a party member's action list to town (everyday) or battle. |
| `status::HaveAction::setup` | `0x0200d884` | Loads a party member's list of learned actions (battle and everyday abilities) from the stored member record, and remembers which member and which character it belongs to. |
| `status::HaveAction::store` | `0x0200d8f0` | Saves this working list of learned actions (up to 18, with their levels and flags), plus the member number, character and level, back into the stored record for that party member. |
| `status::HaveAction::clear` | `0x0200d948` | Empties the list of 18 learned actions and sets the recorded level back to 0. |
| `status::HaveAction::levelup` | `0x0200d968` | Gives a party member every action they learn between their current recorded level and the new level, by looking up each level in the character's level up table and adding up to four actions per level. For the hero (member 1) it also adds two special actions at the levels where they were first learned. |
| `status::HaveAction::levelup` | `0x0200da40` | A second 12 byte entry at the start of the level up action function; it appears to be the same code as the function above (same level up action learning), probably a leftover or alias, so the callers are not identified. |
| `status::HaveAction::unkfunc_dqv_0200da4c` | `0x0200da4c` | Rebuilds a member's action list from scratch for a given level: clears it, records the two special learned levels, grants all actions up to that level as already known, then clears the 'newly learned' marks. |
| `status::HaveAction::unkfunc_dqv_0200da78` | `0x0200da78` | Thin wrapper that raises the member's action list to a new level, adding the actions learned on the way as new ones (so they can be announced). |
| `status::HaveAction::add` | `0x0200da84` | Adds one learned action (a battle action and an everyday action) to the first free slot of the list. For the hero it also notes the level at which two special actions were learned, and when asked it marks the new action as newly learned. |
| `status::HaveAction::getAction` | `0x0200db04` | Returns the Nth action the member can use: in town mode it counts the everyday actions, otherwise the battle actions, skipping empty slots. Returns 0 if there is none. |
| `status::HaveAction::getCount` | `0x0200db74` | Counts the actions the member has already remembered (learned and seen) that are usable in the current mode, everyday actions in town mode or battle actions in battle mode. |
| `status::HaveAction::getAllCount` | `0x0200dbbc` | Counts how many of the 18 action slots are in use. |
| `status::HaveAction::getHaveAction` | `0x0200dbdc` | Returns the Nth entry across all 18 slots, taking the everyday action if the slot has one and the battle action otherwise. |
| `status::HaveAction::isAction` | `0x0200dc2c` | Tells whether the member can use a given action, by checking it against each action in the current mode. |
| `status::HaveAction::getRememberingAction` | `0x0200dc58` | Finds the first action that was just learned and not yet announced, clears that mark and returns the action (used to show 'learned a new action' messages). Returns 0 when none is pending. |
| `status::HaveAction::unkfunc_dqv_0200dca8` | `0x0200dca8` | Clears the 'just learned' mark from every action slot so nothing is announced. |

### `src/main/status/HaveBattleStatus.cpp`

| Function | Address | What it does |
|---|---|---|
| `loadMonsterData` | `0x0201160c` | Loads the data record for one monster (its stats, actions and traits) and keeps a pointer to it for the battle status code to read. |
| `loadCharInitData` | `0x02011658` | Loads the starting data record for one character (the hero, party members) and keeps a pointer to it for the battle status code to read. |
| `status::HaveBattleStatus::HaveBattleStatus` | `0x020116a4` | Sets up a new battle participant record as empty: no status attached, no actions failed or disabled, and no command chosen. |
| `status::PlayerFlag::PlayerFlag` | `0x020116b8` | Sets a small group of flags (used per battle participant) to all clear. |
| `status::HaveBattleStatus::~HaveBattleStatus` | `0x020116c0` | Does nothing visible; in the build it shares its place with the constructor above, so it is the same set up code (a 2 byte entry). |
| `status::HaveBattleStatus::initialize` | `0x020116c4` | Empty set up step for battle participants; this game needs nothing here (an earlier game in the series built tables at this point). |
| `status::HaveBattleStatus::setup` | `0x020116c8` | Starts a battle participant for a battle: stores which group and slot it has, clears its action choices and failure flags, fills its recent action list with the default attack, and sets it up as a player or a monster. A party character that is really a monster (such as a monster companion) is treated as a monster. |
| `status::HaveBattleStatus::newBaseChangeMonster` | `0x02011744` | Turns a participant into a different monster in place (for example after a transformation): resets its counters, reloads the status for the new monster and then loads that monster's battle traits. |
| `status::HaveBattleStatus::newBaseChangeMonsterFromPlayer` | `0x02011788` | Turns a party character into a monster for a while, remembering the original character so it can be changed back, and loads the monster's traits. |
| `status::HaveBattleStatus::newBaseChangeMonsterReverse2` | `0x020117c4` | Changes a participant that was turned into a monster back to the original character or monster it started as. |
| `status::HaveBattleStatus::newBaseChangeMonsterWithHpMp` | `0x020117f4` | Changes a participant into another monster but keeps the current HP and MP, restoring them after the change. |
| `status::HaveBattleStatus::changeMonsterReverse` | `0x02011828` | Changes a transformed participant back to its original form, if it has been transformed. |
| `status::HaveBattleStatus::setupPlayer` | `0x02011838` | Sets the battle traits of a party character to the plain defaults: no special monster type resistances, and a low chance of the special 'jouk' event. |
| `status::HaveBattleStatus::setupMonster` | `0x0201186c` | Reads a monster's data record and sets its battle traits from it: how smart its choices are (brains), how many times it acts, which groups it belongs to, whether it joins crossfire attacks, its resistance types (dragon, metal, zombie) and its 'jouk' chance. |
| `status::HaveBattleStatus::isJouk` | `0x02011978` | Rolls the dice for the special 'jouk' event on this participant, using a 1 in 64, 1 in 16 or 1 in 4 chance depending on its trait value; never happens for the other values. |
| `status::HaveBattleStatus::setActionIndex` | `0x020119dc` | Sets which action (by its pattern slot) the participant will use. |
| `status::HaveBattleStatus::setActionSelect` | `0x020119e0` | Decides what this participant will do this turn: a party character uses the player's choice, a monster uses its own thinking (unless a status makes it do nothing). At the start of a round it also remembers the chosen action and stops there for two special defence type actions. |
| `status::HaveBattleStatus::setActionSelectForPlayer` | `0x02011a34` | Turns the player's menu choice for a party character into an action: attack, defend, a spell or skill, or an item (looking up the item and the action it triggers), or no action. |
| `status::HaveBattleStatus::setActionSelectForMonster` | `0x02011a88` | Works out a monster's action for the turn according to how clever it is (its brains value 0 to 3): it picks an action pattern, checks which actions it cannot afford or are blocked, and avoids repeating the same ones where the monster's kind says so. Finally marks the choice as made by the computer. |
| `status::HaveBattleStatus::setActionPatternForMonster` | `0x02011bb4` | Chooses which of a monster's six action slots it will use, following the monster's pattern type: random with weights, fixed order, alternating, or taking turns in a group. It then keeps re-choosing while the slot is unusable (disabled, out of MP, or blocked by the group), and falls back to the 'do nothing' slot 7 when nothing is left. |
| `status::HaveBattleStatus::getClampValue` | `0x02011e84` | Keeps a number in a range by wrapping: if it is above the maximum it gives the minimum, if below the minimum it gives the maximum. |
| `status::HaveBattleStatus::setActionIndexForMonster` | `0x02011e98` | Sets the participant's action from the monster's action list, according to the chosen action slot; slot 7 means a default 'do nothing' action. |
| `status::HaveBattleStatus::unkfunc_dqv_02011f10` | `0x02011f10` | Looks up which action sits in the currently chosen slot of this monster's list, without changing anything. Returns 0 for the 'do nothing' slot. |
| `status::HaveBattleStatus::getActionIndex` | `0x02011f70` | Returns the action in a given slot (0 to 5) of this monster's action list, or 0 for other slots. |
| `status::HaveBattleStatus::getActionAnimation` | `0x02011fd0` | Returns the animation to play for the monster's currently chosen action slot, or the monster's default animation if no normal slot is chosen. |
| `status::HaveBattleStatus::setActionFailed` | `0x02012044` | Marks all six of a monster's action slots as having failed, then restores the chosen slot. |
| `status::HaveBattleStatus::isActionFailed` | `0x02012074` | Tells whether any of the monster's action slots has been marked as failed. |
| `status::HaveBattleStatus::setActionDisable` | `0x02012084` | Marks the current action slot as disabled (cannot be used), or clears the mark, depending on the argument. |
| `status::HaveBattleStatus::isActionDisable` | `0x020120a8` | Tells whether the current action slot is marked as disabled. |
| `status::HaveBattleStatus::isActionAllDisable` | `0x020120c0` | Tells whether all six action slots are disabled. |
| `status::HaveBattleStatus::setActionDisable2nd` | `0x020120d4` | Marks the current action slot as disabled in the second set of marks (the one used for temporary reasons such as the group's choices). |
| `status::HaveBattleStatus::isActionDisable2nd` | `0x020120e4` | Tells whether the current action slot is marked in the second set of disabled marks. |
| `status::HaveBattleStatus::unkfunc_dqv_020120fc` | `0x020120fc` | Tells whether one given action slot is marked in the second set of disabled marks. |
| `status::HaveBattleStatus::isActionAllDisable2nd` | `0x02012110` | Tells whether all six action slots are marked in the second set of disabled marks. |
| `status::HaveBattleStatus::clearActionDisable2nd` | `0x02012124` | Clears the second set of disabled marks for all action slots. |
| `status::HaveBattleStatus::isRestOneAction2nd` | `0x0201212c` | Checks whether exactly one action slot is left in the second set of marks (five blocked), and if so chooses that slot. Returns whether it did. |
| `status::HaveBattleStatus::setRestOne` | `0x02012160` | Works out which action slots are still allowed after removing the disabled ones (both sets of marks) and those blocked by the group; if exactly one slot is left, it chooses it. |
| `status::HaveBattleStatus::getRestNum` | `0x020121dc` | Counts how many of the monster's six action slots are still allowed after removing the disabled ones (both sets) and those blocked by its group. |
| `status::HaveBattleStatus::isUseMp` | `0x0201224c` | Tells whether the participant has enough MP to use the chosen action; with no status attached it says yes. |
| `status::HaveBattleStatus::isMahoton` | `0x02012288` | Tells whether the chosen action is a magic action that the participant cannot use because it is under the Mahoton status (spells sealed). |
| `status::HaveBattleStatus::isFizzleZone` | `0x020122b4` | Tells whether the chosen action is a magic action that is blocked by a fizzle zone effect on the participant. |
| `status::HaveBattleStatus::checkRestMP_Mahoton` | `0x020122e0` | Checks whether the chosen action is still possible: not enough MP, sealed magic or a fizzle zone make it disabled. Marks the slot as disabled or enabled and returns whether it can be used. |
| `status::HaveBattleStatus::unkfunc_dqv_02012318` | `0x02012318` | Advances the monster's action counter (used by monsters that follow a fixed order of actions) depending on its pattern type and the flag; patterns that do not use the counter are left alone. |
| `status::HaveBattleStatus::clearGroupControl` | `0x02012368` | Clears the four group control flags used during battle, so every enemy group starts fresh. |
| `status::HaveBattleStatus::checkGroupControl` | `0x0201237c` | Marks in the combatant's group that its current action pattern slot has been used, but only for slots 0 to 6 that are actually set for the group; seems to stop group members repeating the same pattern. |
| `status::HaveBattleStatus::getGroupControl` | `0x020123a8` | Says whether the current action pattern slot is still allowed: returns 0 if the group has already used that slot, otherwise 1. |
| `status::HaveBattleStatus::setSelectCommand` | `0x020123d0` | Stores the chosen kind of battle command and the index of the choice (which spell, item or action). |
| `status::HaveBattleStatus::getSelectCommand` | `0x020123d8` | Returns the kind of battle command currently chosen. |
| `status::HaveBattleStatus::clearSelectCommand` | `0x020123dc` | Forgets the chosen battle command, its target and its target group. |
| `status::HaveBattleStatus::startBattle` | `0x020123e8` | Resets this combatant's turn bookkeeping at the start of a battle: no command chosen, multi-action counters zeroed, and the four group loop counters cleared. |
| `status::HaveBattleStatus::execStartOfRound` | `0x02012414` | Resets the per-round counters (turns taken and actions run) at the start of each round and clears the extra action restrictions. |
| `status::HaveBattleStatus::setMultiAction` | `0x0201242c` | Adds one to the count of extra actions taken, used by the multi-action patterns. |
| `status::HaveBattleStatus::isMultiAction` | `0x02012438` | Decides whether this combatant gets an extra action in the current turn, depending on its multi-action type: never, a 50 percent chance on the first turn, every other time, twice in a row, or one of two repeating three-turn patterns. Then counts the turn. |
| `status::HaveBattleStatus::unkfunc_dqv_020124f8` | `0x020124f8` | Picks a random action number from a table, a short list of 10 when the flag is set and a longer list of 25 otherwise; used when a Parupunte (random chaos move) picks what happens. |
| `status::HaveBattleStatus::unkfunc_dqv_02012548` | `0x02012548` | Picks a random action number from a table, a short list of 8 when the flag is set and a longer list of 18 otherwise; the monster version of the random chaos move choice. |
| `status::HaveBattleStatus::setupParupunteAction` | `0x0201259c` | If the combatant's chosen action is the random chaos move (Parupunte), replaces it with a randomly picked real action, re-rolling choices that cannot work here (depending on the terrain, whether the wagon is in the party), uses the monster tables for monsters, then sets it as the command to use. A debug override can force a specific action. |
| `status::HaveBattleStatus::unkfunc_dqv_020126a0` | `0x020126a0` | Picks a random action number out of 18 for a confused player character. |
| `status::HaveBattleStatus::unkfunc_dqv_020126c8` | `0x020126c8` | Picks a random action number out of 8 for a confused monster. |
| `status::HaveBattleStatus::unkfunc_dqv_020126f4` | `0x020126f4` | Picks a random action number out of 5, a smaller list used for a confused monster when the event flag is set. |
| `status::HaveBattleStatus::unkfunc_dqv_0201271c` | `0x0201271c` | In the fight stadium (arena), picks a random action out of 5 for a confused monster; outside the stadium returns 0, meaning no change. |
| `status::HaveBattleStatus::setupConfuseAction` | `0x02012758` | Chooses what a confused combatant does this turn. Players and ally monsters get a random action, swapped for a plain attack when the pick is not possible (wagon, party size, equipment checks); monsters usually attack one of their own side, otherwise pick from their confusion tables. A debug override can force an action. The result is set as the command to use. |
| `status::HaveBattleStatus::setupSpecialAction` | `0x020128f0` | Forces a specific action for this combatant: stores the action number and sets it as the command to use, with no target chosen yet. |
| `status::HaveBattleStatus::setupTurnBeforeAction` | `0x02012900` | Runs the checks that happen just before a combatant acts; at the moment it only looks at the special sleeping behaviour. |
| `status::HaveBattleStatus::updateSpecialSleepBehaviors` | `0x02012908` | If a player character is asleep while carrying a particular equipped item (number 0x61), makes the character act anyway with a set action (0x6B), so the item overrides sleep. |
| `status::HaveBattleStatus::unkfunc_dqv_02012940` | `0x02012940` | Small wrapper that runs the pre-action checks; callers not identified. |
| `__sinit_0208b274` | `0x0208b274` | Compiler generated start-up code for this file's global objects (seems to be a static initialiser); it has no game logic of its own. |

### `src/main/status/HaveEquipment.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::HaveEquipment::HaveEquipment` | `0x0200dcc8` | Creates an equipment bonus record with all seven bonuses (strength, agility, protection, wisdom, luck, attack, defence) at zero. |
| `status::HaveEquipment::~HaveEquipment` | `0x0200dcdc` | Destructor for the equipment bonus record; does nothing. |
| `status::HaveEquipment::setup` | `0x0200dce0` | Links the record to a character's item list and clears the two override item slots. |
| `status::HaveEquipment::clear` | `0x0200dcec` | Sets all seven equipment bonuses back to zero. |
| `status::HaveEquipment::removeItem` | `0x0200dd00` | Does nothing; an empty function kept for an equipment removal call. |
| `status::HaveEquipment::getEquipItem` | `0x0200dd04` | Asks the item list for the equipped item of a given kind (weapon, armor and so on) at a given position, and returns its item number. |
| `status::HaveEquipment::isEquipItem` | `0x0200dd10` | Asks the item list whether a particular item is currently equipped. |
| `status::HaveEquipment::recalculateStats` | `0x0200dd1c` | Recalculates the character's total equipment bonuses from scratch by adding up the effects of the weapon, armor, shield, helmet and up to seven accessories. |
| `status::HaveEquipment::calcEffect` | `0x0200de0c` | Adds one equipped item's bonus to the right total (strength, agility, wisdom, luck, attack or defence), after applying any temporary item swap; agility bonuses of 10000 in size are ignored. |
| `status::HaveEquipment::getAbsoluteValue` | `0x0200dec8` | Returns the positive size of a number (removes a minus sign). |

### `src/main/status/HaveItem.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::HaveItem::HaveItem` | `0x0200c9d4` | Creates a character's item list: points it at its 12 slots, sets the limit to 12 and empties it. |
| `status::HaveItem::~HaveItem` | `0x0200ca18` | Destructor for a character's item list. |
| `status::HaveItem::setup` | `0x0200ca38` | Empties the item list and then fills it with a copy of the saved items of the given party member. |
| `status::HaveItem::store` | `0x0200ca7c` | Saves this item list back into the given party member's stored data. |
| `status::HaveItem::clear` | `0x0200cab8` | Empties the item list by running the shared clear, which also resets each entry's flags. |
| `status::HaveItem::add` | `0x0200cac0` | Adds an item to the list through the shared add routine. |
| `status::HaveItem::del` | `0x0200cac8` | Removes an item from the list and then re-sorts the equipment. |
| `status::HaveItem::sortEquipment` | `0x0200cae0` | Tidies the item list when sorting is on: equipped gear is grouped by kind in a fixed order (types 0 to 4), then everything else, with gaps closed up. |
| `status::HaveItem::getEquipItem` | `0x0200cd0c` | Finds the nth equipped item of a given kind in the list and returns its item number, or 0 if there is none. |
| `status::HaveItem::isEquipItem` | `0x0200cd60` | Checks whether a particular item is in the list and equipped. |
| `status::HaveItem::isSpace` | `0x0200cd98` | Says whether there is room for another item: 1 if fewer than 12 are held, else 0. |
| `status::HaveItem::isCurseItem` | `0x0200cdac` | Checks whether any item in the list is cursed. |

### `src/main/status/HaveItemSack.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::HaveItemSack::HaveItemSack` | `0x020109a4` | Creates the item sack (the big shared bag): points it at its 263 slots, empties it and gives it a default name. |
| `status::HaveItemSack::~HaveItemSack` | `0x020109fc` | Destructor for the item sack. |
| `status::HaveItemSack::setName` | `0x02010a20` | Copies a name into the sack's name field. |
| `status::HaveItemSack::adds` | `0x02010a30` | Adds a number of an item to the sack, capped so that no item goes over 99. |
| `status::HaveItemSack::add` | `0x02010a70` | Adds one of an item to the sack. |
| `status::HaveItemSack::del` | `0x02010a7c` | Removes one of an item from the sack. |
| `status::HaveItemSack::execThrow` | `0x02010a84` | Throws away one of an item from the sack by removing it. |
| `status::HaveItemSack::sortOutSack` | `0x02010a90` | Re-sorts the whole sack, either by item kind or by name order (or the same way as last time), packing the sorted items to the front of the 263 slots. |
| `status::HaveItemSack::sortOutItem` | `0x02010bc4` | Goes through a character's item list and moves ordered items into the sack, repeating once per slot. |
| `status::HaveItemSack::sortOutItemOne` | `0x02010bec` | Finds the first unequipped item in a character's list that counts as an ordered item, moves it into the sack and removes it from the list. |

### `src/main/status/HaveStatus.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::HaveStatus::HaveStatus` | `0x0200cdd8` | Constructor for a character's battle status record; does nothing. |
| `status::HaveStatus::~HaveStatus` | `0x0200cde8` | Destructor for a character's battle status record; does nothing. |
| `status::HaveStatus::setup` | `0x0200cdf8` | Sets up the status record for either a party member or a monster, depending on the flag. |
| `status::HaveStatus::setupPlayer` | `0x0200ce0c` | Fills the battle status for a party member from the saved member data: stats, HP and MP, level, experience, icon and battle command, plus the experience needed for the next level and the member's kind. One kind (4) is given a fixed 10 HP. |
| `status::HaveStatus::setupMonster` | `0x0200cf30` | Fills the battle status for a monster from the monster data table: stats, HP and MP (a value of 255 MP means 1000, effectively unlimited), and when asked also its experience and gold rewards. |
| `status::HaveStatus::store` | `0x0200cfc4` | Saves this character's stats back to the party's saved records, unless the character is of type 6, which is skipped. |
| `status::HaveStatus::storeRecord` | `0x0200cfd4` | Copies the character's working stats (strength, agility, defence, wisdom, luck, HP, MP, experience, level and the last battle command) into the saved party record for that slot. |
| `status::HaveStatus::setupMonsterReward` | `0x0200d078` | For a monster, looks up its data record and sets the experience and gold it will give the party when defeated. |
| `status::HaveStatus::isLevelup` | `0x0200d0b0` | Tells whether the character has earned enough experience for the next level: only for characters that grow, and not once the top level is reached. |
| `status::HaveStatus::debugLevelup` | `0x0200d0fc` | Debug helper that jumps a character straight to a chosen level (capped at the maximum): sets the stats, HP, MP and experience to that level's table values, and the experience needed for the next level. |
| `status::HaveStatus::levelup` | `0x0200d198` | Raises the character one level. It reads the stat gains between the old and new level from the level table, adds some randomness through the helper functions below, keeps each stat within its limit, and records how much each stat rose (shown on the level up screen). With the flag set it also sets experience to the level's threshold and fully refills HP and MP. |
| `status::HaveStatus::levelupAdd` | `0x0200d460` | Level up helper: takes a stat gain from the table and randomly scales it to between 75 and 124 percent, never giving less than the table's value. |
| `status::HaveStatus::levelupAjust` | `0x0200d48c` | Level up helper for the smaller stats: keeps the new value between 75 and 150 percent of the table's normal value, and if the character is already above that range gives only a random 0 or 1 point. |
| `status::HaveStatus::levelupAjust2` | `0x0200d4e0` | Level up helper for HP and strength: like the one above but with a tighter range (roughly 86 percent or normal minus 30 up to 130 percent plus 15, never more than normal plus 60), and only a random 0 or 1 point when above it. |
| `status::HaveStatus::setIconIndex` | `0x0200d574` | Sets which icon picture the character uses. |
| `status::HaveStatus::getIconIndex` | `0x0200d578` | Returns the character's icon number; for character 1 with a special flag set it gives a fixed alternate icon instead. |
| `status::HaveStatus::getUnk12` | `0x0200d594` | Returns one of the character's stored attribute bytes (named unk_12 in the source, purpose not identified); character 1 with the special flag set gives 2 instead. |
| `status::HaveStatus::addExp` | `0x0200d5b0` | Adds experience points to the character, kept between 0 and about 16.7 million. Does nothing if the character has no experience (marked by -1). |
| `status::HaveStatus::setExp` | `0x0200d5d0` | Sets the character's experience to a given amount, kept between 0 and about 16.7 million. Does nothing if the character has no experience (marked by -1). |
| `status::HaveStatus::getLevelupExp` | `0x0200d5f0` | Returns how much more experience is needed for the next level. |
| `status::HaveStatus::unkfunc_dqv_0200d5f8` | `0x0200d5f8` | Looks at a stored value of the character: returns 0 if it is 0x114, 1 if it is 0x115, and 2 otherwise. Purpose not identified. |
| `status::HaveStatus::addStrength` | `0x0200d614` | Changes the strength stat by the given amount. |
| `status::HaveStatus::getAgility` | `0x0200d620` | Returns the agility stat, kept within 0 to 255. |
| `status::HaveStatus::AddAgility` | `0x0200d634` | Changes the agility stat by the given amount. |
| `status::HaveStatus::addProtection` | `0x0200d640` | Changes the defence stat by the given amount. |
| `status::HaveStatus::getWisdom` | `0x0200d64c` | Returns the wisdom stat, kept within 0 to 255. |
| `status::HaveStatus::addWisdom` | `0x0200d660` | Changes the wisdom stat by the given amount. |
| `status::HaveStatus::addLuck` | `0x0200d66c` | Changes the luck stat by the given amount, kept within 0 to 255. |
| `dss::clamp` | `0x0200d688` | Small shared helper that limits a value to a lowest and highest allowed number. |
| `dss::max` | `0x0200d698` | Small shared helper that returns the larger of two numbers. |
| `dss::min` | `0x0200d6a0` | Small shared helper that returns the smaller of two numbers. |
| `status::HaveStatus::getLuck` | `0x0200d6a8` | Returns the luck stat, kept within 0 to 255. |
| `status::HaveStatus::setHp` | `0x0200d6bc` | Sets the character's current HP, kept between 0 and the maximum HP. |
| `status::HaveStatus::getHp` | `0x0200d6d0` | Returns the character's current HP, kept within 0 to 9999. |
| `status::HaveStatus::setHpMax` | `0x0200d6e4` | Sets the maximum HP, then pulls the current HP back inside 1 to the new maximum. |
| `status::HaveStatus::getHpMax` | `0x0200d6fc` | Returns the maximum HP, kept within 0 to 9999. |
| `status::HaveStatus::addHpMax` | `0x0200d710` | Changes the maximum HP by the given amount, unless the character's MP holds the special value 1000. |
| `status::HaveStatus::setMp` | `0x0200d724` | Sets the character's current MP, kept between 0 and the maximum MP. |
| `status::HaveStatus::getMp` | `0x0200d738` | Returns the character's current MP, kept within 0 to 999. |
| `status::HaveStatus::setMpMax` | `0x0200d74c` | Sets the maximum MP, then pulls the current MP back inside 0 to the new maximum. |
| `status::HaveStatus::getMpMax` | `0x0200d764` | Returns the maximum MP, kept within 0 to 999. |
| `status::HaveStatus::addMpMax` | `0x0200d778` | Changes the maximum MP by the given amount. |
| `status::HaveStatus::getProtection` | `0x0200d784` | Returns the defence stat, kept within 0 to 9999. |
| `status::HaveStatus::addHp` | `0x0200d798` | Heals or damages the character by changing current HP by the given amount, kept between 0 and the maximum. |
| `status::HaveStatus::addMp` | `0x0200d7ac` | Changes current MP by the given amount, kept between 0 and the maximum, unless MP holds the special value 1000 (which is left alone). |
| `status::HaveStatus::getLevelupInfo` | `0x0200d7c8` | Finds the level table row (the stats a character should have) for a character at a given level. Character 7 uses the table of character 6, and characters 8 and 15 have no table. |
| `__sinit_0208b248` | `0x0208b248` | Start-up code the compiler generates for this file's global objects; the exact object is not identified. |

### `src/main/status/HaveStatusInfo.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::HaveStatusInfo::HaveStatusInfo` | `0x0200ded0` | Constructor for the bundle that holds everything about one battle or party participant (stats, items, actions, equipment, status effects); starts a few of its fields at zero. |
| `status::HaveStatusInfo::~HaveStatusInfo` | `0x0200df58` | Destructor for the same participant bundle; nothing game specific. |
| `status::HaveStatusInfo::setup` | `0x0200df98` | Sets up a participant from a party or monster index. For a party member it loads the stats, items, actions, equipment, defences and status effects; for a monster it loads the monster's stats, empties its items and sets its defences. |
| `status::HaveStatusInfo::setupMonster` | `0x0200e060` | Sets up a participant as a monster: loads the monster's stats and defences, and gives it an empty item bag and equipment. |
| `status::HaveStatusInfo::store` | `0x0200e0b0` | Saves a party member's stats, items, actions and status effects back into the party records. Monsters are skipped. |
| `status::HaveStatusInfo::setupStatus` | `0x0200e0e8` | Loads only the stats and defences for a participant, as a party member or as a monster depending on the flag. |
| `status::HaveStatusInfo::setupActionDefencePlayer` | `0x0200e144` | Loads a party member's resistances. Some special members (types 3 and 5) use a monster's resistances instead, with an extra setting for type 5. |
| `status::HaveStatusInfo::setupActionDefence` | `0x0200e1a8` | Loads resistances for an index as either a party member or a monster, depending on the flag. |
| `status::HaveStatusInfo::getIconIndex` | `0x0200e1d0` | Picks the icon number for the participant. The hero and a couple of other characters get a special icon depending on story state or equipment; other characters use their stored icon. |
| `status::HaveStatusInfo::getUnk12` | `0x0200e228` | Returns an attribute byte for the participant (named unk_12 in the source); a few special characters get a value depending on equipment or story flags, the rest use their stored one. |
| `status::HaveStatusInfo::unkfunc_dqv_0200e26c` | `0x0200e26c` | Returns one of three values (13, 14, 15) depending on which of three story flags is set, with 13 as the default. Seems to pick a variant for a special character. |
| `status::HaveStatusInfo::unkfunc_dqv_0200e2ac` | `0x0200e2ac` | Returns one of three values (16, 17, 18) depending on which of three story flags is set, with 16 as the default. Seems to pick a variant for a special character. |
| `status::HaveStatusInfo::unkfunc_dqv_0200e2ec` | `0x0200e2ec` | Returns one of three icon numbers depending on which of three story flags is set, with the first as the default. Seems to pick the look of a special character. |
| `status::HaveStatusInfo::unkfunc_dqv_0200e32c` | `0x0200e32c` | Returns one of three icon numbers depending on which of three story flags is set, with the first as the default. Seems to pick the look of a second special character. |
| `status::HaveStatusInfo::levelup` | `0x0200e36c` | Levels a participant up. With 0 it gains one normal level and updates its learned actions; with a level number it jumps there (capped at the maximum) and sets the actions to match, a debug style jump. |
| `status::HaveStatusInfo::getStrength` | `0x0200e3b4` | Returns the participant's strength: the plain base value when asked, otherwise base plus the strength from equipment (kept within 255 for party members). |
| `status::HaveStatusInfo::getAgility` | `0x0200e3f4` | Returns the participant's agility including equipment and any temporary change, with special cases for particular equipped items (one doubles the base, one sets it to zero, one fixes it at 43), kept within 0 to 255. |
| `status::HaveStatusInfo::getAgilityChange` | `0x0200e4ac` | Returns the temporary agility change from a spell or effect if that effect is active, otherwise 0. |
| `status::HaveStatusInfo::clearAgilityChange` | `0x0200e4cc` | Resets this character's agility change (a temporary speed boost or drop) to zero. |
| `status::HaveStatusInfo::getProtection` | `0x0200e4d4` | Returns the character's base defence stat (protection). For party members it is kept within 0 to 255; the effect flag lets callers ask for the raw value. |
| `status::HaveStatusInfo::getWisdom` | `0x0200e500` | Returns the character's wisdom: base wisdom plus what the equipment adds, with a bonus of 15 when a particular item (0x94) is worn, kept within 0 to 255. The effect flag asks for the raw base value instead. |
| `status::HaveStatusInfo::getLuck` | `0x0200e580` | Returns the character's luck: base luck plus the equipment's luck, kept within 0 to 255. The effect flag asks for the raw base value instead. |
| `status::HaveStatusInfo::getExp` | `0x0200e5c0` | Returns the character's experience points. |
| `status::HaveStatusInfo::addExp` | `0x0200e5c8` | Adds experience points to the character. |
| `status::HaveStatusInfo::getLevelupExp` | `0x0200e5d4` | Returns the experience still needed for the next level. |
| `status::HaveStatusInfo::getGold` | `0x0200e5e0` | Returns the gold held by this status record. |
| `status::HaveStatusInfo::setHp` | `0x0200e5e8` | Sets the character's current HP, unless damage is switched off for them, then checks whether that means they have died. |
| `status::HaveStatusInfo::getHp` | `0x0200e604` | Returns the character's current HP. |
| `status::HaveStatusInfo::addBaseHp` | `0x0200e614` | Adds (or subtracts) HP. If that brings the character to 0, it checks a few special equipment and item effects that seem to be survival tricks and may leave them at 1 HP, then handles death. |
| `status::HaveStatusInfo::execDeath` | `0x0200e68c` | Handles what happens when a character reaches 0 HP: sleep, confusion and the spell-reflect condition are removed, and a transformed monster seems to be turned back to its normal form. |
| `status::HaveStatusInfo::setHpMax` | `0x0200e6c8` | Sets the character's maximum HP. |
| `status::HaveStatusInfo::getHpMax` | `0x0200e6d4` | Returns the character's maximum HP. For party members it is capped at 999. |
| `status::HaveStatusInfo::addHpMax` | `0x0200e6f8` | Raises (or lowers) the maximum HP, and caps a party member's maximum at 999. |
| `status::HaveStatusInfo::setMp` | `0x0200e728` | Sets the character's current MP, unless damage is switched off for them. |
| `status::HaveStatusInfo::getMp` | `0x0200e73c` | Returns the character's current MP. |
| `status::HaveStatusInfo::addMp` | `0x0200e748` | Adds (or subtracts) MP, unless damage is switched off for them. |
| `status::HaveStatusInfo::setMpMax` | `0x0200e75c` | Sets the character's maximum MP. |
| `status::HaveStatusInfo::getMpMax` | `0x0200e768` | Returns the character's maximum MP. For party members it is capped at 999. |
| `status::HaveStatusInfo::clearHpInBattle` | `0x0200e78c` | Starts a battle by storing the character's current HP in all four per-phase battle copies (before action, during, result, special). |
| `status::HaveStatusInfo::addHpInBattle` | `0x0200e7b0` | Applies an HP change during a battle; the phase argument is ignored and it simply calls the normal add-HP routine. |
| `status::HaveStatusInfo::clearMpInBattle` | `0x0200e7bc` | Starts a battle by zeroing the four per-phase MP copies and then recording the current MP for each phase. |
| `status::HaveStatusInfo::addMpInBattle` | `0x0200e7f0` | Applies an MP change during a battle; the phase argument is ignored and it simply calls the normal add-MP routine. |
| `status::HaveStatusInfo::clearStatusChangeInBattle` | `0x0200e7fc` | Starts a battle by clearing the four per-phase status condition records, then filling each with the character's current conditions. |
| `status::HaveStatusInfo::setStatusChangeInBattle` | `0x0200e828` | Copies six of the character's status conditions (such as sleep, confusion and poison) into the flag bits kept for one phase of a battle turn. |
| `status::HaveStatusInfo::getAttack` | `0x0200e8f4` | Returns the character's attack power: strength plus equipment plus any temporary change, kept within 0 to 9999. A special item (0x42) fixes it at 69. The effect flag asks for the raw strength instead. |
| `status::HaveStatusInfo::getBaseAttack` | `0x0200e950` | Returns the attack power from strength plus equipment only, without temporary changes, kept within 0 to 9999. A special item (0x42) fixes it at 69. |
| `status::HaveStatusInfo::setAttackChange` | `0x0200e998` | Works out how much a temporary attack boost can add without pushing attack past 9999, and records it on the first call. Seems to be used when an attack-raising effect is applied. |
| `status::HaveStatusInfo::getAttackChange` | `0x0200e9ec` | Returns the temporary attack change, which here is always 0 (a stub). |
| `status::HaveStatusInfo::getBaseDefence` | `0x0200e9f0` | Returns the defence from base protection plus equipment only, ignoring temporary changes. Some special items (0x17, 0x75) make it 0 and another (0x42) fixes it at 54; the result is kept within 0 to 9999. |
| `status::HaveStatusInfo::getDefence` | `0x0200ea5c` | Returns the character's current defence: protection plus equipment plus any temporary defence change, kept within 0 to 9999. The same special items as the base version override it. The effect flag asks for the raw protection instead. |
| `status::HaveStatusInfo::setDefenceChange` | `0x0200eae4` | Applies a defence raising or lowering spell or effect (chosen by action number). It works out the amount from the base defence, limits it so defence stays between 0 and double the base (and at most 511), and adds it to the stored defence change. |
| `status::HaveStatusInfo::getDefenceChange` | `0x0200ec08` | Returns the temporary defence change, but only while the defence change condition is active; otherwise 0. |
| `status::HaveStatusInfo::clearDefenceChange` | `0x0200ec28` | Resets this character's defence change to zero. |
| `status::HaveStatusInfo::getChangeStrength` | `0x0200ec30` | Returns what the character's strength would be if the given item were equipped, kept within 0 to 255. Seems to be used for the equipment screen's comparison. |
| `status::HaveStatusInfo::getChangeAgility` | `0x0200eccc` | Returns what the character's agility would be if the given item were equipped, kept within 0 to 255. A couple of special items double it, zero it or fix it at 43. Seems to be for the equipment screen's comparison. |
| `status::HaveStatusInfo::getChangeWisdom` | `0x0200ed74` | Returns what the character's wisdom would be with the given item equipped (adding 15 when the special item 0x94 is worn), kept within 0 to 255. Seems to be for the equipment screen's comparison. |
| `status::HaveStatusInfo::getChangeLuck` | `0x0200ee38` | Returns what the character's luck would be with the given item equipped, kept within 0 to 255. Seems to be for the equipment screen's comparison. |
| `status::HaveStatusInfo::getChangeAttack` | `0x0200eed8` | Returns what the character's attack power would be with the given item equipped, kept within 0 to 9999. Seems to be for the equipment screen's comparison. |
| `status::HaveStatusInfo::getChangeDefence` | `0x0200ef7c` | Returns what the character's defence would be with the given item equipped, kept within 0 to 9999, with the same special item overrides as the real defence. Seems to be for the equipment screen's comparison. |
| `status::HaveStatusInfo::setNearDeath` | `0x0200f02c` | Tells whether the character is alive but down to under a quarter of their maximum HP (the near-death state). |
| `status::HaveStatusInfo::isDeath` | `0x0200f05c` | Tells whether the character is dead (HP is 0). |
| `status::HaveStatusInfo::setDeath` | `0x0200f070` | Kills the character by setting their HP to 0. |
| `status::HaveStatusInfo::rebirth` | `0x0200f07c` | Brings the character back with full HP (sets HP to the maximum). |
| `status::HaveStatusInfo::isPoison` | `0x0200f090` | Tells whether the character is currently poisoned. |
| `status::HaveStatusInfo::setPoison` | `0x0200f0ac` | Poisons the character. |
| `status::HaveStatusInfo::detoxPoison` | `0x0200f0c0` | Cures poison if the character is poisoned. |
| `status::HaveStatusInfo::isSpell` | `0x0200f0dc` | Tells whether the character is under any of the five curse-type conditions. |
| `status::HaveStatusInfo::unkfunc_dqv_0200f148` | `0x0200f148` | Runs a follow-up step on each of the five curse-type conditions that are active on the character; purpose not clear, it seems to be part of removing or updating curses. |
| `status::HaveStatusInfo::setEquipment` | `0x0200f1dc` | Equips the item at the given bag position. Unless it is already equipped, it first puts back whatever is worn in that slot (weapon, armour, shield or helmet), then re-sorts the bag. |
| `status::HaveStatusInfo::resetEquipment1` | `0x0200f288` | Takes off the item at the given bag position and re-sorts the bag. |
| `status::HaveStatusInfo::resetEquipment2` | `0x0200f2ac` | Takes off whatever the character wears in the given kind of slot (weapon, armour and so on) and puts it back in the bag list. |
| `status::HaveStatusInfo::clearAllItem` | `0x0200f2d8` | Empties both the character's bag and their equipment. |
| `status::HaveStatusInfo::setItemEquipment` | `0x0200f2f0` | Adds an item to the character's bag and equips it, returning its bag position (or -1 if no item was given). |
| `status::HaveStatusInfo::isEquipEnable` | `0x0200f314` | Tells whether this character is allowed to equip the given item. |
| `status::HaveStatusInfo::execThrow` | `0x0200f32c` | Throws away the item at the given bag position, and if it was equipped, removes it from the equipment too. |
| `status::HaveStatusInfo::recovery` | `0x0200f364` | Fully heals the character: HP and MP back to maximum, and the status conditions are cleared (seems to be, via a helper on the status changes). |
| `status::HaveStatusInfo::revival` | `0x0200f398` | Revives the character with HP and MP at maximum, leaving status conditions alone. |
| `status::HaveStatusInfo::setUseActionEffectValue` | `0x0200f3c0` | Stores the number produced by the latest action (damage or healing amount). When it is a damage amount, it also tracks the biggest and smallest values seen and how many hits there were. |
| `status::HaveStatusInfo::setSpecialTargetDamage` | `0x0200f3f8` | Stores a special damage amount on this battler's status record; callers not identified, it seems to be read back later by the matching getter. |
| `status::HaveStatusInfo::getSpecialTargetDamage` | `0x0200f400` | Returns the special damage amount stored on this battler's status record. |
| `status::HaveStatusInfo::addSpTargetCount` | `0x0200f408` | Adds one to a counter of special targets on this battler's status record. |
| `status::HaveStatusInfo::getSpTargetCount` | `0x0200f418` | Returns the special target counter from this battler's status record. |
| `status::HaveStatusInfo::setFubahaFlag` | `0x0200f420` | Turns on the Fubaha marker (the spell that softens breath attacks) in the battler's status flags. Passing false does nothing, so it is only ever switched on here. |
| `status::HaveStatusInfo::isFubahaFlag` | `0x0200f434` | Tells whether the Fubaha marker (breath attack protection) is set in the battler's status flags. |
| `status::HaveStatusInfo::setDisappearFlag` | `0x0200f448` | Sets or clears the 'disappeared' marker in the battler's status flags, which seems to mark a fighter that has vanished from the battle. |
| `status::HaveStatusInfo::isDisappearFlag` | `0x0200f46c` | Tells whether the 'disappeared' marker is set in the battler's status flags. |
| `status::HaveStatusInfo::setMosyasExec` | `0x0200f480` | Sets or clears the marker that a Mosyas (transform into another monster) was carried out on this battler. |
| `status::HaveStatusInfo::isMosyasExec` | `0x0200f4a4` | Tells whether the marker that a Mosyas transformation was carried out is set. |
| `status::HaveStatusInfo::setMosyasRelease` | `0x0200f4b8` | Sets or clears the marker that a Mosyas transformation is being undone. |
| `status::HaveStatusInfo::isMosyasRelease` | `0x0200f4e4` | Tells whether the marker that a Mosyas transformation is being undone is set. |
| `status::HaveStatusInfo::unkfunc_dqv_0200f4f8` | `0x0200f4f8` | Sets or clears one unidentified marker in the battler's status flags; its purpose is not known yet. |
| `status::HaveStatusInfo::unkfunc_dqv_0200f524` | `0x0200f524` | Tells whether that same unidentified marker is set in the battler's status flags. |
| `status::HaveStatusInfo::setSleepAttack` | `0x0200f538` | Sets or clears the marker that this battler's attack can put its target to sleep. |
| `status::HaveStatusInfo::isSleepAttack` | `0x0200f564` | Tells whether the marker for a sleep-causing attack is set. |
| `status::HaveStatusInfo::setMultiAttack` | `0x0200f578` | Sets or clears the marker that this battler's attack hits several times or several targets. |
| `status::HaveStatusInfo::isMultiAttack` | `0x0200f5a4` | Tells whether the multi-hit attack marker is set. |
| `status::HaveStatusInfo::setCallFriend` | `0x0200f5b8` | Sets or clears the marker that this battler calls a friend (a monster summoning help) this turn. |
| `status::HaveStatusInfo::isCallFriend` | `0x0200f5e4` | Tells whether the call-a-friend marker is set. |
| `status::HaveStatusInfo::setWeaponAddDamage` | `0x0200f5f8` | Sets or clears the marker that the weapon adds extra damage to this battler's attack. |
| `status::HaveStatusInfo::isWeaponAddDamage` | `0x0200f624` | Tells whether the weapon extra damage marker is set. |
| `status::HaveStatusInfo::setConfuseMissAttack` | `0x0200f638` | Sets or clears the marker that a confused battler's attack misses. |
| `status::HaveStatusInfo::isConfuseMissAttack` | `0x0200f664` | Tells whether the confused attack miss marker is set. |
| `status::HaveStatusInfo::setAddEffectSleep` | `0x0200f678` | Sets or clears the marker that the attack adds a sleep effect on top of its damage. |
| `status::HaveStatusInfo::setAddEffectSpazz` | `0x0200f6a4` | Sets or clears the marker that the attack adds a paralysis effect on top of its damage. |
| `status::HaveStatusInfo::setAddEffectPoison` | `0x0200f6d0` | Sets or clears the marker that the attack adds poison on top of its damage. |
| `status::HaveStatusInfo::setAddEffectRecovery` | `0x0200f6fc` | Sets or clears the marker that the attack adds a healing effect for the attacker. |
| `status::HaveStatusInfo::isAddEffectRecovery` | `0x0200f728` | Tells whether the added healing effect marker is set. |
| `status::HaveStatusInfo::setAddEffectMahotora` | `0x0200f73c` | Sets or clears the marker that the attack also drains magic points (Mahotora style) from the target. |
| `status::HaveStatusInfo::isAddEffectMahotora` | `0x0200f768` | Tells whether the added magic drain marker is set. |
| `status::HaveStatusInfo::setAddEffectDamage` | `0x0200f77c` | Sets or clears the marker that the attack adds a second damage effect. |
| `status::HaveStatusInfo::isAddEffectDamage` | `0x0200f7a8` | Tells whether the added damage effect marker is set. |
| `status::HaveStatusInfo::setTargetJouk` | `0x0200f7bc` | Sets or clears one marker in the battler's status flags that seems to be about the target being a particular kind of fighter; the name is hard to read, so this is only a guess. |
| `status::HaveStatusInfo::isTargetJouk` | `0x0200f7e8` | Tells whether that same target marker is set. |
| `status::HaveStatusInfo::unkfunc_dqv_0200f7fc` | `0x0200f7fc` | Sets or clears one unidentified marker in the battler's third status flag word; its purpose is not known yet. |
| `status::HaveStatusInfo::setKillMyself` | `0x0200f820` | Sets or clears the marker that this battler defeats itself with its own action. |
| `status::HaveStatusInfo::isKillMyself` | `0x0200f84c` | Tells whether the marker that this battler defeats itself is set. |
| `status::HaveStatusInfo::setMonsterChange` | `0x0200f860` | Sets or clears the marker that this battler has changed into another monster. |
| `status::HaveStatusInfo::isMonsterChange` | `0x0200f88c` | Tells whether the monster change marker is set. |
| `status::HaveStatusInfo::setBaikirutoDisable` | `0x0200f8a0` | Sets or clears the marker that Baikiruto (the spell that doubles attack power) cannot be applied to this battler. |
| `status::HaveStatusInfo::setFirstMosyas` | `0x0200f8cc` | Sets or clears the marker for the first Mosyas transformation of this battler. |
| `status::HaveStatusInfo::isFirstMosyas` | `0x0200f8f8` | Tells whether the first Mosyas transformation marker is set. |
| `status::HaveStatusInfo::setMahokantaCounter` | `0x0200f90c` | Sets or clears the marker that Mahokanta (the spell that reflects magic) is active and counters magic. |
| `status::HaveStatusInfo::isMahokantaCounter` | `0x0200f938` | Tells whether the Mahokanta reflect marker is set. |
| `status::HaveStatusInfo::setCounterDamage` | `0x0200f94c` | Sets or clears the marker that this battler hits back with a counter attack. |
| `status::HaveStatusInfo::setDamage` | `0x0200f978` | Sets or clears the marker that this battler has taken damage. |
| `status::HaveStatusInfo::isDamage` | `0x0200f9a4` | Tells whether the marker that this battler has taken damage is set. |
| `status::HaveStatusInfo::setLastActor` | `0x0200f9b8` | Sets or clears the marker that this battler was the last one to act. |
| `status::HaveStatusInfo::setAddMahotoraExecute` | `0x0200f9e4` | Sets or clears the marker that an added Mahotora (magic drain) effect has been carried out. |
| `status::HaveStatusInfo::isAddMahotoraExecute` | `0x0200fa10` | Tells whether the added magic drain has been carried out. |
| `status::HaveStatusInfo::setDamageMyself` | `0x0200fa24` | Sets or clears the marker that this battler hurt itself. |
| `status::HaveStatusInfo::isDamageMyself` | `0x0200fa48` | Tells whether the marker that this battler hurt itself is set. |
| `status::HaveStatusInfo::setSelfImmolation` | `0x0200fa5c` | Sets or clears the marker that this battler sacrifices itself (a self destruct style action), in the second status flag word. |
| `status::HaveStatusInfo::isSelfImmolation` | `0x0200fa80` | Tells whether the self sacrifice marker is set. |
| `status::HaveStatusInfo::setFirstKaishin` | `0x0200fa90` | Sets or clears the marker for the first critical hit (Kaishin) of this battler's action, in the second status flag word. |
| `status::HaveStatusInfo::setSecondKaishin` | `0x0200fab4` | Sets or clears the marker for the second critical hit (Kaishin) of this battler's action. |
| `status::HaveStatusInfo::isSecondKaishin` | `0x0200fad8` | Tells whether the second critical hit marker is set. |
| `status::HaveStatusInfo::setStatusChangeRelease` | `0x0200faec` | Sets or clears the marker that this battler's status changes (like sleep or poison) are being cleared. |
| `status::HaveStatusInfo::isStatusChangeRelease` | `0x0200fb10` | Tells whether the status change clearing marker is set. |
| `status::HaveStatusInfo::setAstoron` | `0x0200fb24` | Turns on or off the character's Astoron flag in a battle, the state where the Astoron spell has turned them to steel. |
| `status::HaveStatusInfo::isAstoron` | `0x0200fb48` | Tells whether the character currently has the Astoron (turned to steel) flag set; the battle animation code checks it. |
| `status::HaveStatusInfo::setMpFailure` | `0x0200fb5c` | Turns the character's "not enough MP" failure flag on or off, used when a spell fails for lack of magic points. |
| `status::HaveStatusInfo::isMpFailure` | `0x0200fb80` | Tells whether the "not enough MP" failure flag is set on the character. |
| `status::HaveStatusInfo::setMahotoneFailure` | `0x0200fb94` | Turns on or off a flag recording that the Mahotone spell (which seals spells) failed on this character. |
| `status::HaveStatusInfo::setMegazaruRebirth` | `0x0200fbb8` | Turns on or off a flag marking that this character is being brought back by the Megazaru spell (revive after a sacrifice). |
| `status::HaveStatusInfo::isMegazaruRebirth` | `0x0200fbdc` | Tells whether the character is flagged as coming back through the Megazaru spell. |
| `status::HaveStatusInfo::setMegazaruRecovery` | `0x0200fbf0` | Turns on or off a flag for the recovery step of the Megazaru spell on this character. |
| `status::HaveStatusInfo::setZaorikuRebirth` | `0x0200fc1c` | Turns on or off a flag marking that this character is being revived by a Zaoriku (revive) effect. |
| `status::HaveStatusInfo::setImmidiateDeath` | `0x0200fc48` | Turns on or off a flag meaning the character is hit by an instant death effect this turn. |
| `status::HaveStatusInfo::isImmidiateDeath` | `0x0200fc74` | Tells whether the instant death flag is set on the character. |
| `status::HaveStatusInfo::setExecuteMeganteRing` | `0x0200fc88` | Turns on or off a flag saying the Megante ring effect (self destruct style) is being carried out for this character. |
| `status::HaveStatusInfo::isExecuteMeganteRing` | `0x0200fcb4` | Tells whether the Megante ring effect is currently being carried out for this character. |
| `status::HaveStatusInfo::setMeganteRing` | `0x0200fcc8` | Turns on or off a flag saying this character has the Megante ring effect. |
| `status::HaveStatusInfo::setDisableTextureCache` | `0x0200fcf4` | Turns on or off a flag that makes the game skip its texture cache for this character; the purpose is only a reading from the name. |
| `status::HaveStatusInfo::isDisableTextureCache` | `0x0200fd20` | Tells whether the flag that disables the texture cache is set for this character. |
| `status::HaveStatusInfo::unkfunc_dqv_0200fd34` | `0x0200fd34` | Reads one battle status flag (bit 0x10000, meaning not identified); the battle message code checks it when choosing the message for a character that splits. |
| `status::HaveStatusInfo::unkfunc_dqv_0200fd48` | `0x0200fd48` | Reads one battle status flag (bit 0x20000, meaning not identified); the battle message code checks it together with the previous flag when choosing a split avoiding message. |
| `status::HaveStatusInfo::unkfunc_dqv_0200fd5c` | `0x0200fd5c` | Turns on or off one battle status flag (bit 0x40000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200fd88` | `0x0200fd88` | Reads one battle status flag (bit 0x40000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200fd9c` | `0x0200fd9c` | Turns on or off one battle status flag (bit 0x80000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200fdc8` | `0x0200fdc8` | Reads one battle status flag (bit 0x80000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200fddc` | `0x0200fddc` | Turns on or off one battle status flag (bit 0x100000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200fe08` | `0x0200fe08` | Reads one battle status flag (bit 0x100000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200fe1c` | `0x0200fe1c` | Turns on or off one battle status flag (bit 0x200000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200fe48` | `0x0200fe48` | Reads one battle status flag (bit 0x200000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200fe5c` | `0x0200fe5c` | Turns on or off one battle status flag (bit 0x400000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200fe88` | `0x0200fe88` | Reads one battle status flag (bit 0x400000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200fe9c` | `0x0200fe9c` | Turns on or off one battle status flag (bit 0x800000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200fec8` | `0x0200fec8` | Reads one battle status flag (bit 0x800000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200fedc` | `0x0200fedc` | Turns on or off one battle status flag (bit 0x1000000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200ff08` | `0x0200ff08` | Reads one battle status flag (bit 0x1000000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200ff1c` | `0x0200ff1c` | Turns on or off one battle status flag (bit 0x4000000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200ff48` | `0x0200ff48` | Reads one battle status flag (bit 0x4000000, meaning not identified); the battle message code checks it before using a split related message. |
| `status::HaveStatusInfo::unkfunc_dqv_0200ff5c` | `0x0200ff5c` | Turns on or off one battle status flag (bit 0x8000000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200ff88` | `0x0200ff88` | Reads one battle status flag (bit 0x8000000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200ff9c` | `0x0200ff9c` | Turns on or off one battle status flag (bit 0x10000000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200ffc8` | `0x0200ffc8` | Reads one battle status flag (bit 0x10000000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0200ffdc` | `0x0200ffdc` | Turns on or off one battle status flag (bit 0x20000000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_02010008` | `0x02010008` | Reads one battle status flag (bit 0x20000000); its meaning is not identified. |
| `status::HaveStatusInfo::setMosyasTarget` | `0x0201001c` | Turns on or off the flag marking a character as a target of the "Mosyas" effect (the name is not translated); the battle AI checks it. |
| `status::HaveStatusInfo::isMosyasTarget` | `0x02010040` | Tells whether the character is marked as a Mosyas target; the automatic battle action code and the actor code check it. |
| `status::HaveStatusInfo::unkfunc_dqv_02010050` | `0x02010050` | Turns on or off one status flag (bit 0x2000000, meaning not identified); the action code sets it when a roll succeeds for a few specific actions. |
| `status::HaveStatusInfo::unkfunc_dqv_0201007c` | `0x0201007c` | Turns on or off one battle status flag (bit 0x40000000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_020100a8` | `0x020100a8` | Reads one battle status flag (bit 0x40000000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_020100bc` | `0x020100bc` | Turns on or off one battle status flag (bit 0x80000000); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_020100e8` | `0x020100e8` | Reads one battle status flag (bit 0x80000000); its meaning is not identified. |
| `status::HaveStatusInfo::setAllKaishin` | `0x020100fc` | Turns on or off the "all Kaishin" battle flag; Kaishin is a critical hit, so this seems to make the character's attacks critical. |
| `status::HaveStatusInfo::isAllKaishin` | `0x02010120` | Tells whether the "all Kaishin" (critical hit) battle flag is set; the action checking code reads it. |
| `status::HaveStatusInfo::unkfunc_dqv_02010130` | `0x02010130` | Turns on or off one battle flag (bit 0x2); the status code sets it when a certain status effect (number 0x23) starts and clears it when that effect ends. |
| `status::HaveStatusInfo::unkfunc_dqv_02010154` | `0x02010154` | Reads the battle flag that goes with status effect 0x23; it is checked when that effect is about to end. |
| `status::HaveStatusInfo::unkfunc_dqv_02010168` | `0x02010168` | Turns on or off one battle flag (bit 0x4); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_0201018c` | `0x0201018c` | Reads one battle flag (bit 0x4); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_020101a0` | `0x020101a0` | Turns on or off one battle flag (bit 0x10); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_020101c4` | `0x020101c4` | Reads one battle flag (bit 0x10); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_020101d8` | `0x020101d8` | Turns on or off one battle flag (bit 0x8); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_020101fc` | `0x020101fc` | Reads one battle flag (bit 0x8); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_02010210` | `0x02010210` | Turns on or off one battle flag (bit 0x20); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_02010234` | `0x02010234` | Turns on or off one battle flag (bit 0x400); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_02010260` | `0x02010260` | Reads one battle flag (bit 0x400); its meaning is not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_02010274` | `0x02010274` | Turns one battle-only flag bit (0x40) on or off for a party member or monster; purpose not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_02010298` | `0x02010298` | Tells whether that battle flag bit (0x40) is on. |
| `status::HaveStatusInfo::unkfunc_dqv_020102ac` | `0x020102ac` | Turns another battle-only flag bit (0x100) on or off for a fighter; purpose not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_020102d8` | `0x020102d8` | Tells whether that battle flag bit (0x100) is on. |
| `status::HaveStatusInfo::unkfunc_dqv_020102ec` | `0x020102ec` | Turns a third battle-only flag bit (0x200) on or off for a fighter; purpose not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_02010318` | `0x02010318` | Tells whether that battle flag bit (0x200) is on. |
| `status::HaveStatusInfo::setGlbMeganteRing` | `0x0201032c` | Turns the party-wide Megante ring flag on or off. It is shared by all fighters rather than kept per fighter. |
| `status::HaveStatusInfo::isGlbMeganteRing` | `0x0201034c` | Tells whether the party-wide Megante ring flag is on. |
| `status::HaveStatusInfo::unkfunc_dqv_02010360` | `0x02010360` | Turns another party-wide flag bit (0x4) on or off; purpose not identified. |
| `status::HaveStatusInfo::unkfunc_dqv_02010380` | `0x02010380` | Tells whether that party-wide flag bit (0x4) is on. |
| `status::HaveStatusInfo::setDrawCtrlId` | `0x02010398` | Stores which drawing slot is used to show this fighter on screen. Passing -1 (no slot) also reads the HP first, which seems to have no effect. |
| `status::HaveStatusInfo::releaseMosyas` | `0x020103b4` | Resets a fighter's stats from the base character table while keeping the current HP and MP, as when a temporary stat change is lifted. |
| `status::HaveStatusInfo::execStartOfBattle` | `0x020103ec` | Prepares a fighter for a new battle: clears all battle flags, the battle HP and MP changes and status ailments, and the counters for targets and effect values. |
| `status::HaveStatusInfo::isActionEnable` | `0x02010438` | Tells whether a fighter can act this turn: not dead, and not asleep, paralyzed, stunned, resting or in the Dragoram state. |
| `status::HaveStatusInfo::isAttackEnable` | `0x020104b0` | Tells whether a fighter can attack: not dead, and not asleep, paralyzed, stunned or resting. |
| `status::HaveStatusInfo::unkfunc_dqv_02010514` | `0x02010514` | Same check as the attack test but without looking at death: false if the fighter is asleep, paralyzed, stunned or resting. |
| `status::HaveStatusInfo::unkfunc_dqv_0201056c` | `0x0201056c` | Another version of the attack check: false if the fighter is dead, asleep, paralyzed, stunned or resting. Seems to duplicate the attack test for a different caller. |
| `__sinit_0208b268` | `0x0208b268` | Compiler-generated start-up code for this file's global objects, run once when the program starts; seems to build the objects defined in this file. |

### `src/main/status/ItemData.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::ItemData::ItemData` | `0x020105d0` | Builds an empty item slot: no item, a count of zero and not equipped. |
| `status::ItemData::~ItemData` | `0x020105dc` | Does nothing; the cleanup routine for an item slot has nothing to release. |
| `status::ItemData::clear` | `0x020105e0` | Empties an item slot: no item, a count of zero and not equipped. |
| `status::ItemData::setEquip` | `0x020105ec` | Marks the item as equipped or not equipped. |
| `status::ItemData::isEquip` | `0x02010604` | Tells whether the item is currently equipped. |
| `status::ItemData::setCurse` | `0x02010610` | Marks the item as cursed or not cursed (a flag kept next to the equipped flag). |
| `status::ItemData::isCurse` | `0x02010628` | Tells whether the item is cursed. |

### `src/main/status/MemberStore.cpp`

| Function | Address | What it does |
|---|---|---|
| `MemberStore::MemberStore` | `0x02032718` | Builds an empty party member record, with the curse, poison and copy flags cleared. |
| `MemberStore::~MemberStore` | `0x02032748` | Cleanup routine for a party member record; seems to release the parts it holds (status, items, actions, equipment). |
| `MemberStore::setup` | `0x02032770` | Sets up a party member from the character data table: name, starting level, stats, HP and MP, experience, up to four starting items, the actions and spells they know, and their equipment. Does nothing if no character kind is given. |
| `MemberStore::setCopyName` | `0x02032a18` | Gives a numbered copy of a character its own name, looked up by the copy number. Skips three special characters. |
| `MemberStore::setName` | `0x02032a84` | Copies the given text into the member's name. |
| `MemberStore::getAttack` | `0x02032a90` | Works out the member's attack strength: base strength plus equipment, or a fixed value while a particular item is worn. |
| `MemberStore::getDefence` | `0x02032abc` | Works out the member's defence: base protection plus equipment, set to zero by two particular items and to a fixed value by another. |
| `MemberStore::getStrength` | `0x02032b04` | Works out the member's strength including equipment bonuses, kept between 0 and 255. |
| `MemberStore::getAgility` | `0x02032b20` | Works out the member's agility including equipment, with special cases for particular items (set to zero, a fixed value, or doubled base), kept between 0 and 255. |
| `MemberStore::getProtection` | `0x02032b88` | Returns the member's base protection, kept between 0 and 255, without equipment. |
| `MemberStore::getWisdom` | `0x02032b98` | Works out the member's wisdom including equipment, with a bonus of 15 for one particular item, kept between 0 and 255. |
| `MemberStore::getLuck` | `0x02032be0` | Works out the member's luck including equipment bonuses, kept between 0 and 255. |
| `MemberStore::getIconIndex` | `0x02032c04` | Picks the icon number used to show the member in menus. Most come from the character table, with special cases for the hero, one character wearing a certain item, and two characters whose icon is decided elsewhere. |
| `MemberStore::unkfunc_02032c7c` | `0x02032c7c` | Returns another per-character number from the character table (used with the icon); two characters get theirs from a separate lookup. Exact meaning not identified. |
| `MemberStore::unkfunc_02032ccc` | `0x02032ccc` | Returns one value from the character table for this member; meaning not identified. |
| `MemberStore::getType` | `0x02032cfc` | Returns the member's type, read from the character table. |
| `MemberStore::getLevelMax` | `0x02032d34` | Returns the highest level this member can reach, from the character table. |
| `MemberStore::getMonsterID` | `0x02032d64` | Returns the monster ID that this member corresponds to, from the character table. |
| `MemberStore::unkfunc_02032d94` | `0x02032d94` | Returns one 16 bit value from the member's character table entry; meaning not identified. |
| `MemberStore::unkfunc_02032dc4` | `0x02032dc4` | Returns one value from the member's character table entry; meaning not identified. |
| `MemberStore::unkfunc_02032df4` | `0x02032df4` | Returns another 16 bit value from the member's character table entry; meaning not identified. |
| `MemberStore::setCurse1` | `0x02032e24` | Turns the first curse flag on the member on or off. |
| `MemberStore::isCurse1` | `0x02032e48` | Tells whether the first curse flag is on. |
| `MemberStore::setCurse2` | `0x02032e58` | Turns the second curse flag on the member on or off. |
| `MemberStore::isCurse2` | `0x02032e7c` | Tells whether the second curse flag is on. |
| `MemberStore::setPoison` | `0x02032e90` | Turns the member's poison flag on or off. |
| `MemberStore::isPoison` | `0x02032eb4` | Tells whether the poison flag is on. |
| `MemberStore::setPoison2` | `0x02032ec8` | Turns a second poison flag on the member on or off. |
| `MemberStore::isPoison2` | `0x02032eec` | Tells whether the second poison flag is on. |
| `MemberStore::setCopy` | `0x02032f00` | Marks which numbered copy (0 to 3) of a character this member is, or clears the mark for the copy it currently is. |
| `MemberStore::getCopy` | `0x02032fbc` | Returns which numbered copy (0 to 3) of a character this member is; 0 if none is marked. |

### `src/main/status/OptionStatus.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::OptionStatus::OptionStatus` | `0x02031454` | Builds the options with their defaults: bag sort off, music and sound effect volume 2, mono sound, the first speaker setting, battle speed 2 and button setting 2. |
| `status::OptionStatus::~OptionStatus` | `0x02031468` | Does nothing; the cleanup routine for the options has nothing to release. |
| `status::OptionStatus::initialize` | `0x0203146c` | Puts music volume, sound effect volume and battle speed back to their default of 2. |
| `status::OptionStatus::setSackSort` | `0x02031488` | Stores the chosen way of sorting the bag. |
| `status::OptionStatus::getSackSort` | `0x0203148c` | Returns the Options setting for how the item bag is sorted. |
| `status::OptionStatus::setBgmVolume` | `0x02031494` | Stores the music volume chosen in the Options menu and passes it to the sound manager, scaled from the 5 menu steps to the sound system's 0 to 127 range. |
| `status::OptionStatus::getBgmVolume` | `0x020314b0` | Returns the music volume step chosen in the Options menu. |
| `status::OptionStatus::setSeVolume` | `0x020314b8` | Stores the sound effect volume chosen in the Options menu and passes it to the sound manager, scaled from the 5 menu steps to the sound system's 0 to 127 range. |
| `status::OptionStatus::getSeVolume` | `0x020314d4` | Returns the sound effect volume step chosen in the Options menu. |
| `status::OptionStatus::setBattleSpeed` | `0x020314dc` | Stores the battle message speed chosen in the Options menu. |
| `status::OptionStatus::getBattleSpeed` | `0x020314e0` | Returns the battle message speed chosen in the Options menu. |
| `__sinit_0208bc94` | `0x0208bc94` | Start-up code the compiler generates to build the global Options settings object (g_Option) before the game runs; seems to be the usual constructor call for it. |

### `src/main/status/PartyStatus.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::PartyStatus::PartyStatus` | `0x0200bb34` | Builds the party object by clearing it to an empty state. |
| `status::PartyStatus::~PartyStatus` | `0x0200bb58` | Destructor of the party object; it has nothing to clean up. The shown body is the constructor's text, which seems to be a mix-up in the source. |
| `status::PartyStatus::clear` | `0x0200bb74` | Empties the party: clears all member slots, resets the access mode to none and clears the special 'first member alive' flag. |
| `status::PartyStatus::add` | `0x0200bb94` | Adds a character to the party by their player index, at the front if asked and otherwise at the back. Index 0 is ignored, and characters with index 16 or more are first marked as in use in the member store (where monster recruits seem to be kept). |
| `status::PartyStatus::unkfunc_dqv_0200bbf0` | `0x0200bbf0` | Makes sure character 8 is in the party, then finds that member among the back-row slots (while it still has the placeholder icon) and gives it the icon passed in; the purpose in the story is not identified. |
| `status::PartyStatus::del` | `0x0200bc58` | Removes one member from the party by position. |
| `status::PartyStatus::unkfunc_dqv_0200bc68` | `0x0200bc68` | Removes every member from the party one by one, then resets the access mode and the 'first member alive' flag. |
| `status::PartyStatus::unkfunc_dqv_0200bc98` | `0x0200bc98` | Goes through every party member and calls the slot list's store step for each; seems to save their data back to the member store. |
| `status::PartyStatus::reorder` | `0x0200bcc4` | Changes the order of the first four party members to the four positions given. |
| `status::PartyStatus::getPlayerIndex` | `0x0200bcdc` | Returns the character ID (player index) of the party member at the given position. |
| `status::PartyStatus::unkfunc_dqv_0200bce8` | `0x0200bce8` | Looks for a party member of type 4 and, from that member's icon, returns which character it is (for example 4, 5, 6, 9, 10, 15 or 16), or 8 when there is none or the icon is not listed. Seems to map a recruited monster to a character ID. |
| `status::PartyStatus::getPlayerStatus` | `0x0200bd90` | Returns the status record (level, HP, spells and so on) of the party member at the given position in the current party view. |
| `status::PartyStatus::getPlayerStatusForPlayerIndex` | `0x0200bdac` | Finds the status record of the party member with the given character ID in the current party view, or falls back to the first slot if they are not there. |
| `status::PartyStatus::isInsideCarriage` | `0x0200be08` | Tells whether the party position is at or beyond the number of members walking outside, meaning that member is riding inside the wagon (carriage). |
| `status::PartyStatus::isOutsideCarriage` | `0x0200be24` | Tells whether the party position is among the members walking outside the wagon. |
| `status::PartyStatus::isInsideCarriageForPlayerIndex` | `0x0200be40` | Switches the party to battle view and tells whether the character with the given ID is in the party and out of the wagon, so able to fight. |
| `status::PartyStatus::getSortIndex` | `0x0200be88` | Returns the position of the character with the given ID in the current party view, or -1 if they are not there. |
| `status::PartyStatus::setNormalMode` | `0x0200bebc` | Selects the normal party view (the menu's usual list) by setting its flag bits, then rebuilds the party list. |
| `status::PartyStatus::isNormalModeEnabled` | `0x0200bed8` | Tells whether the normal party view is the one selected: it needs the first two normal flags set and the third clear. |
| `status::PartyStatus::setPlayerMode` | `0x0200bf08` | Selects the party view that lists only the player characters, then rebuilds the party list. |
| `status::PartyStatus::isPlayerModeEnabled` | `0x0200bf24` | Tells whether the player-characters-only party view is the one selected. |
| `status::PartyStatus::setBattleMode` | `0x0200bf54` | Selects the battle party view, then rebuilds the party list. |
| `status::PartyStatus::isBattleModeEnabled` | `0x0200bf70` | Tells whether the battle party view is selected without the wagon flag. |
| `status::PartyStatus::setBattleModeWithCarriage` | `0x0200bfa8` | Selects the battle party view that also includes the members waiting in the wagon, then rebuilds the party list. |
| `status::PartyStatus::isBattleModeWithCarriageEnabled` | `0x0200bfc8` | Tells whether the battle view including the wagon members is selected. |
| `status::PartyStatus::unkfunc_dqv_0200c004` | `0x0200c004` | Selects another battle style party view (flag 0x608, purpose not identified), then rebuilds the party list. |
| `status::PartyStatus::unkfunc_dqv_0200c024` | `0x0200c024` | Tells whether that other battle style party view (flag 0x8) is selected. |
| `status::PartyStatus::setDisplayMode` | `0x0200c060` | Selects the display party view (used to show everyone, living first then fallen), then rebuilds the party list. |
| `status::PartyStatus::isDisplayMode` | `0x0200c07c` | Tells whether the display party view is selected. |
| `status::PartyStatus::setMemberShiftMode` | `0x0200c090` | Selects the party view used when swapping the order of members, then rebuilds the party list. |
| `status::PartyStatus::isMemberShiftMode` | `0x0200c0ac` | Tells whether the member shift (reordering) party view is selected. |
| `status::PartyStatus::setAllPlayerMode` | `0x0200c0c4` | Selects the view that lists every member in the party, then rebuilds the party list. |
| `status::PartyStatus::unkfunc_dqv_0200c0e0` | `0x0200c0e0` | Tells whether the list-every-member party view is selected. |
| `status::PartyStatus::unkfunc_dqv_0200c0f8` | `0x0200c0f8` | Returns the special flag that makes the party view show only the first member who is alive. |
| `status::PartyStatus::setAccessMode` | `0x0200c104` | Sets the party view to the given flag value, replacing the old one, and rebuilds the party list. |
| `status::PartyStatus::getAccessMode` | `0x0200c11c` | Returns the flag value of the current party view. |
| `status::PartyStatus::setParty` | `0x0200c128` | Rebuilds the list of up to 10 party members that the game sees. It clears the list, lets each view mode that is switched on fill it in, then counts the entries. |
| `status::PartyStatus::setPartyPlayerMode` | `0x0200c1a0` | Fills the party list for the player-characters-only view: the characters walking outside the wagon who are real players, then those in the wagon if it is out and usable. |
| `status::PartyStatus::setPartyBattleMode` | `0x0200c258` | Fills the party list for the battle view: members outside the wagon who are players or the second member type, then wagon members if it is out and usable. |
| `status::PartyStatus::setPartyBattleModeWithCarriage` | `0x0200c334` | Fills the party list for the battle view with wagon: the same as the battle view, but the wagon members only count when the wagon is out and the party is in it. |
| `status::PartyStatus::unkfunc_dqv_0200c41c` | `0x0200c41c` | Fills the party list for the other battle style view (flag 0x8): outside members first, then wagon members if the wagon exists. |
| `status::PartyStatus::setPartyMemberShiftMode` | `0x0200c4ec` | Fills the party list for the member reordering view: outside members, then the wagon members when the wagon is out and the party is in it. |
| `status::PartyStatus::setPartyNormalMode` | `0x0200c5d4` | Fills the party list for the normal menu view: members outside the wagon first, then the wagon members if it is out and usable. |
| `status::PartyStatus::setPartyDisplayMode` | `0x0200c6b0` | Fills the party list for the display view: living members outside the wagon first, then fallen ones, then the back-row members of the fourth type. |
| `status::PartyStatus::unkfunc_dqv_0200c7e4` | `0x0200c7e4` | Fills the party list for the list-every-member view with all slots in their stored order. |
| `status::PartyStatus::unkfunc_dqv_0200c830` | `0x0200c830` | Fills the party list for the 'first member alive' view with just the first living player character, or leaves it empty if none. |
| `status::PartyStatus::getCount` | `0x0200c8c0` | Returns how many members are in the current party list. |
| `status::PartyStatus::getCarriageCount` | `0x0200c8cc` | Returns how many members are kept in the wagon (carriage). |
| `status::PartyStatus::getCarriageOutCount` | `0x0200c8dc` | Counts the members of the current party list who are not in the wagon. |
| `status::PartyStatus::getCarriageOutAliveCount` | `0x0200c924` | Counts the members of the current party list outside the wagon who are still alive; the alive check seems to look at the wrong slot, which may be a source slip. |
| `status::PartyStatus::unkfunc_dqv_0200c984` | `0x0200c984` | Counts the living members of the current party list who are in the wagon. |
| `__sinit_0208b228` | `0x0208b228` | Start-up code the compiler generates to build the global party object (g_Party) before the game runs; seems to be the usual constructor call for it. |

### `src/main/status/PlayerStatus.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::PlayerStatus::PlayerStatus` | `0x0200b680` | Constructor of a party member's field and battle status: clears all the walking damage counters. |
| `status::PlayerStatus::~PlayerStatus` | `0x0200b69c` | Destructor of a party member's status; it only repeats the counter reset and frees nothing. |
| `status::PlayerStatus::setup` | `0x0200b6a8` | Sets a party member up for a slot number: works out which character it is (slots 0x10 and up are grouped three to a character), and links the member's status info to its battle status in both directions. |
| `status::PlayerStatus::store` | `0x0200b710` | Saves the member's status info back to its stored form. |
| `status::PlayerStatus::levelup` | `0x0200b71c` | Raises the member to the given level, but only if the character is one that grows by levels. |
| `status::PlayerStatus::setBestCondition` | `0x0200b74c` | Debug style helper that heals the member fully by adding 1000 to both HP and MP. |
| `status::PlayerStatus::walkDamage` | `0x0200b768` | Applies damage from walking over a hazardous floor (barrier tiles, poison swamp and similar) to a living member, unless the Toramana style protection is active. Returns whether damage was dealt. |
| `status::PlayerStatus::walkNormal` | `0x0200b7d4` | Called for each step of the party. Every 16 steps, if the member is alive and the area has random encounters, it runs the walking effects (poison, zombie mail, lucky shoes, lucky hat, goddess ring, life ring). Returns whether any of them hurt the member. |
| `status::PlayerStatus::unkfunc_dqv_0200b850` | `0x0200b850` | When the step counter has just rolled over and the area has encounters, asks the status effects to do one more step of upkeep; purpose not fully identified. |
| `status::PlayerStatus::setWalkEffectPoison` | `0x0200b87c` | While the member is poisoned, takes 1 HP on every fourth check as the party walks, never killing. Returns whether damage was taken. |
| `status::PlayerStatus::setWalkEffectZombiMail` | `0x0200b8c0` | While the member wears the cursed zombie mail (a second poison type), takes about a sixth of their maximum HP (at least 1) on every fourth check as the party walks. Returns whether damage was taken. |
| `status::PlayerStatus::setWalkEffectLuckShoes` | `0x0200b918` | While the lucky shoes (item 0x93) are worn, gives back 1 MP on every fourth check as the party walks; the counter resets when they are taken off. |
| `status::PlayerStatus::setWalkEffectLuckHat` | `0x0200b960` | While the lucky hat (item 0xa0) is worn, raises the member's base HP by 1 on each check as the party walks; the counter resets when it is taken off. |
| `status::PlayerStatus::setWalkEffectGoddessRing` | `0x0200b994` | While the goddess ring curse is active, takes 1 point of base HP on every fourth check as the party walks (never down to 0). Returns whether HP was lost. |
| `status::PlayerStatus::setWalkEffectLifeRing` | `0x0200b9ec` | While the life ring curse is active, takes 1 MP on every fourth check as the party walks. Returns whether MP was lost. |
| `status::PlayerStatus::clearWalkDamage` | `0x0200ba38` | Resets the walking counters; with the flag set it also clears the counters for poison, zombie mail, shoes, hat and the two rings. |
| `status::PlayerStatus::setNearDeath` | `0x0200ba70` | Takes the given amount of HP off the member but always leaves at least 1 HP, so walking damage can never kill. |
| `status::PlayerStatus::execStartOfRound` | `0x0200baa0` | At the start of a battle round, hands the member's command choice to the computer (automatic choice) unless the player ordered it by a special command. |
| `status::PlayerStatus::execOfRound` | `0x0200bac0` | Runs the member's status effects for one battle round: start of turn, end of turn, the Dragoram transformation back into a monster, the messages for effects that wear off, and the end of round upkeep. |
| `status::PlayerStatus::print` | `0x0200bb18` | Empty; a debug print left over from the original game. |
| `status::PlayerStatus::printAction` | `0x0200bb1c` | Empty; a debug print of an action left over from the original game. |
| `status::CharacterStatus::isDeathDisable` | `0x0200bb20` | Always answers no: a party member has no special protection against instant death at this level. |
| `status::CharacterStatus::setMosyasRelease` | `0x0200bb28` | Empty placeholder for a monster change effect that party members do not use. |
| `status::CharacterStatus::setMosyasChange` | `0x0200bb2c` | Empty placeholder for turning into a monster, which this kind of character does not do. |
| `status::CharacterStatus::unkfunc_dqv_0200bb30` | `0x0200bb30` | Empty placeholder taking another character; seems to be for a monster copying itself into a party member, unused here. |

### `src/main/status/ShopList.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::ShopList::ShopList` | `0x020314e8` | Constructor of the shop list helper; does nothing. |
| `status::ShopList::~ShopList` | `0x020314ec` | Destructor of the shop list helper; does nothing. |
| `status::ShopList::initialize` | `0x020314f0` | Sets the shop list to use the first of its four shop data tables. |
| `getMapIndex` | `0x020314fc` | Gives the start of a map's block in the shop data: each map has 64 entries. |
| `status::ShopList::getDataIndex` | `0x02031500` | Finds where a given kind of shop (inn, church, item shops and so on, numbered 1 to 13) starts in the shop data for the current map. |
| `status::ShopList::unkfunc_dqv_02031570` | `0x02031570` | Counts how many of a shop's six item slots are filled in the shop data table in use, so the shop menu knows how long its list is. |
| `status::ShopList::unkfunc_dqv_020316cc` | `0x020316cc` | Returns the item for a given slot of a shop in the shop data table in use. |
| `status::ShopList::getHotelPrice` | `0x020317a0` | Returns the price of a night at the inn for the current map, from the first or second inn entry. |
| `status::ShopList::getChurchType` | `0x0203186c` | Looks up the church for the current map (first or second entry) and says whether it exists, whether it is absent, or whether praying is not offered there. |
| `__sinit_0208bcb4` | `0x0208bcb4` | Compiler made start-up routine for this file's global objects; runs once when the program starts. |

### `src/main/status/StageRecords.cpp`

| Function | Address | What it does |
|---|---|---|
| `unkfunc_dqv_020398e0` | `0x020398e0` | Looks up a map's record (its settings such as which spells and icons are allowed) by the map's number in the floor list; returns nothing if the map is unknown. |
| `unkfunc_dqv_02039948` | `0x02039948` | Looks up a battle background record by its number in the battle map table; returns nothing if it is not found. |

### `src/main/status/StageStatus.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::StageStatus::StageStatus` | `0x02038ea0` | Constructor of the current map's settings; does nothing. |
| `status::StageStatus::~StageStatus` | `0x02038ea8` | Destructor of the current map's settings; does nothing. |
| `status::StageStatus::initialize` | `0x02038eac` | Resets the current map's settings to defaults: no flags, a default map name and default battle backdrops, and no colour or shop records chosen yet. |
| `status::StageStatus::setup` | `0x02038ef8` | Sets up the settings for a map the player enters: reads its record and sets which things are allowed there (time of day, map and shop icons, travel and escape spells, carriage, saving, random fights), picks the battle backdrops, and looks up the map's colour, shop and furniture records. A few maps (0x6c to 0x6e) get a fixed set of permissions when a certain mode is off. |
| `status::StageStatus::setupField` | `0x020391bc` | Sets up the map settings for the world field (outside any town or dungeon): allows travel spell and carriage and random fights, and turns the map icon and time of day on or off depending on the type of field. |
| `status::StageStatus::cleanup` | `0x0203927c` | Does nothing; a cleanup hook for the map settings. |
| `status::StageStatus::setTimeZoneEnable` | `0x02039280` | Turns on or off the flag saying time of day (day and night) applies on this map. |
| `status::StageStatus::isTimeZoneEnable` | `0x02039298` | Says whether time of day applies on this map. |
| `status::StageStatus::setMapIcon` | `0x020392a4` | Turns on or off the flag saying the map icon may be shown on this map. |
| `status::StageStatus::isMapIcon` | `0x020392bc` | Says whether the map icon is allowed on this map. |
| `status::StageStatus::setShopIcon` | `0x020392cc` | Turns on or off the flag for the shop icon on this map. |
| `status::StageStatus::isShopIcon` | `0x020392e4` | Says whether the shop icon is shown on this map. |
| `status::StageStatus::setCameraIcon` | `0x020392f4` | Turns on or off the flag for the camera icon on this map. |
| `status::StageStatus::isCameraIcon` | `0x0203930c` | Says whether the camera icon is shown on this map. |
| `status::StageStatus::setRula` | `0x0203931c` | Turns on or off the flag allowing the Rula travel spell on this map. |
| `status::StageStatus::isRula` | `0x02039334` | Says whether the Rula travel spell is allowed on this map. |
| `status::StageStatus::setRulaDisable` | `0x02039344` | Turns on or off the flag that forbids the Rula travel spell on this map. |
| `status::StageStatus::isRulaDisable` | `0x02039360` | Says whether the Rula travel spell is forbidden on this map. |
| `status::StageStatus::setRiremito` | `0x02039374` | Turns on or off the flag allowing the Riremito escape spell on this map. |
| `status::StageStatus::isRiremito` | `0x0203938c` | Says whether the Riremito escape spell is allowed on this map. |
| `status::StageStatus::setRiremitoDisable` | `0x0203939c` | Turns on or off the flag that forbids the Riremito escape spell on this map. |
| `status::StageStatus::isRiremitoDisable` | `0x020393b8` | Says whether the Riremito escape spell is forbidden on this map. |
| `status::StageStatus::setLanaruta` | `0x020393cc` | Turns on or off the flag allowing the Lanaruta ability on this map. |
| `status::StageStatus::isLanaruta` | `0x020393e4` | Asks whether the current map allows the Lanaruta spell (the one that switches day and night); reads one on/off bit of the map's flags. |
| `status::StageStatus::setLanarutaDisable` | `0x020393f4` | Turns a bit on or off that blocks the Lanaruta spell (day/night switch) for now; scripted events use it to forbid the spell during a scene. |
| `status::StageStatus::isLanarutaDisable` | `0x02039410` | Asks whether the Lanaruta spell is currently blocked by a script; the spell checks this before it is allowed. |
| `status::StageStatus::unkfunc_dqv_02039424` | `0x02039424` | Sets or clears a map flag that the map loader sets together with the Lanaruta permission; the battle code checks it when deciding whether the day/night spell takes effect. |
| `status::StageStatus::unkfunc_dqv_02039440` | `0x02039440` | Reads the map flag set by the function above; Lanaruta's checks and its message use it to decide whether the spell works here. |
| `status::StageStatus::unkfunc_dqv_02039454` | `0x02039454` | Sets or clears a map flag that scripts toggle and the town code resets; its exact purpose is not identified. |
| `status::StageStatus::unkfunc_dqv_02039470` | `0x02039470` | Reads the flag set by the function above; a town event trigger checks it. |
| `status::StageStatus::unkfunc_dqv_02039484` | `0x02039484` | Reads a map flag that the town code checks before it does a one-time setup and then clears. |
| `status::StageStatus::unkfunc_dqv_02039498` | `0x02039498` | Sets or clears the map flag read by the function above; a script command sets it and the town code clears it again. |
| `status::StageStatus::setToramana` | `0x020394b4` | Stores the Toramana state (the spell that protects against damaging floors) in a value shared by all maps. |
| `status::StageStatus::isToramana` | `0x020394c0` | Returns the stored Toramana state. |
| `status::StageStatus::setBashaEnter` | `0x020394cc` | Sets or clears the flag that says the party wagon may be entered or boarded on this map. |
| `status::StageStatus::isBashaEnter` | `0x020394e4` | Returns whether the wagon entering flag is set. |
| `status::StageStatus::setBashaEnable` | `0x020394f4` | Sets or clears the flag that allows the party wagon to be used on this map. |
| `status::StageStatus::isBashaEnable` | `0x02039510` | Returns whether the wagon is allowed on this map. |
| `status::StageStatus::setEncount` | `0x02039524` | Sets or clears the flag that allows random monster encounters on this map. |
| `status::StageStatus::isEncount` | `0x02039540` | Returns whether random monster encounters are allowed on this map. |
| `status::StageStatus::setEventEncount` | `0x02039554` | Sets or clears the flag that allows scripted (event) encounters on this map. |
| `status::StageStatus::setAbortSave` | `0x02039570` | Sets or clears the flag that tells the game the player may not save here (aborted save). |
| `status::StageStatus::unkfunc_dqv_0203958c` | `0x0203958c` | Sets or clears a map flag that the map setup always turns on after loading a map; its exact purpose is not identified. |
| `status::StageStatus::unkfunc_dqv_020395a8` | `0x020395a8` | Reads the flag set by the function above; the town code checks it each time it starts a frame of town handling. |
| `status::StageStatus::setBtlMapName` | `0x020395bc` | Copies a battle backdrop name into the map's own buffer and points the current battle map at it. |
| `status::StageStatus::setBtlMapNameOnField` | `0x020395d4` | Picks the battle backdrop for a fight on the world map: a cave set for dungeon fields, one set for the sea or sky type of field, or a set matching the ground the party stands on (plains, desert, mountains, swamp, forest, island and so on). It then works out the day or night version and the backdrop colour. |
| `status::StageStatus::getBtlMapName` | `0x0203974c` | Returns the name of the battle backdrop to load, changing it to the day, evening or night version according to the time of day, unless the backdrop has no time variants. It also updates the backdrop colour. |
| `status::StageStatus::setEvBtlMapName` | `0x020397ec` | Copies a name into the event battle backdrop buffer (the backdrop used for scripted fights) and points the event battle map at it. |
| `status::StageStatus::getEvBtlMapName` | `0x02039804` | Returns the name of the scripted-fight backdrop, switching it to the day, evening or night version by the time of day, and sets the backdrop colour. |
| `status::StageStatus::updateBattleMap` | `0x020398b0` | Makes the event battle backdrop the current one for the next battle. |
| `status::StageStatus::setMapName` | `0x020398bc` | Copies the map's name into the stage's own buffer and points the current map at it. |
| `status::StageStatus::getMapName` | `0x020398d0` | Returns the current map's name. |
| `status::StageStatus::getBattleBackDrop` | `0x020398d4` | Returns the colour used behind the battle scene. |
| `status::StageStatus::unkfunc_dqv_020398dc` | `0x020398dc` | Empty function that does nothing. |
| `__sinit_0208bfdc` | `0x0208bfdc` | Start-up code generated by the compiler that builds the global stage status object (g_Stage) before the game runs. |

### `src/main/status/Status.cpp`

| Function | Address | What it does |
|---|---|---|
| `initializeStatus` | `0x0200a5e4` | Resets the whole game state for a new game or load: empties the party, clears the actions, items, shop, stage, options, flags and battle result records, and resets the party talk system. |
| `status::Status::initialize_character` | `0x0200a6a8` | Builds the starting party for the first story point (event list entry 0x1c) and switches it to battle mode. |
| `status::Status::setEventParty` | `0x0200a6c8` | Builds the party for a chosen story point from the event list table: sets gold, members, their levels and starting equipment, and the items in the bag, then turns on the story flags up to that point. It also gives the hero extra abilities in later chapters and sets the starting position and whether the party rides something. |
| `status::Status::unkfunc_dqv_0200ab8c` | `0x0200ab8c` | Adds the starting weapon listed for a story point to the party's bag. |
| `status::Status::unkfunc_dqv_0200abe8` | `0x0200abe8` | Adds the starting armor pieces listed for a story point to the party's bag, stopping at the first empty slot. |
| `status::Status::unkfunc_dqv_0200acc0` | `0x0200acc0` | Adds the starting items listed for a story point (up to 17) to the party's bag, stopping at the first empty slot. |
| `status::Status::unkfunc_dqv_0200b11c` | `0x0200b11c` | Chooses which version of a character to use: for a few characters, in the later period of the story, it returns the next ID, which seems to be their grown-up form. |
| `status::Status::setEventFlag` | `0x0200b134` | Sets every story flag that should be on at a given story point, by walking the flag table from the start up to that point and then adding that point's own flags. |
| `status::Status::setFlagShopIndex` | `0x0200b430` | Stores a story point number to be started later by the function that follows it. |
| `status::Status::setFlagShopExec` | `0x0200b43c` | If a story point is waiting, resets the game state and builds the party for that story point, then clears the request. |

### `src/main/status/StatusChange.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::StatusChange::StatusChange` | `0x02012a14` | Constructor of the object that holds all status effects (poison, sleep, curses and so on) of one fighter. |
| `status::StatusChange::~StatusChange` | `0x02012a38` | Destructor of the object that holds a fighter's status effects. |
| `status::StatusChange::getStatusChangeOne` | `0x02012a50` | Finds the record for one status effect of a fighter, using separate records for a few special ones and the normal list for the rest. |
| `status::StatusChange::getTimeStop` | `0x02012aa4` | Returns the separate record used for the time stop effect, or nothing for any other effect. |
| `status::StatusChange::setup` | `0x02012ab4` | Prepares a fighter's status effects from the saved member data: clears all of them, then turns back on the curses and poison the member carries. |
| `status::StatusChange::store` | `0x02012b20` | Saves the lasting status effects (the two curses and the two kinds of poison) of a fighter back into the member's save record. |
| `status::StatusChange::setup` | `0x02012bac` | Prepares a fighter's status effects from the saved member data: clears all of them, then turns back on the curses and poison the member carries. A second copy of the one above. |
| `status::StatusChange::unkfunc_dqv_02012c60` | `0x02012c60` | Cleans up one status effect record. |
| `status::StatusChange::setup2` | `0x02012c6c` | Applies a status effect to the fighter if it is allowed in the fighter's current state, then cancels any effect that cannot go together with it. |
| `status::StatusChange::unkfunc_dqv_02012c98` | `0x02012c98` | Clears every status effect of the fighter, except a handful of special ones that are kept. |
| `status::StatusChange::canPerformAction` | `0x02012cc8` | Checks whether a new status effect may take hold: returns no if the fighter is under one of two effects that only allow certain others, yes otherwise. |
| `status::StatusChange::checkValidAfter` | `0x02012d04` | After a new effect is applied, removes sleep, rest, confusion or taming from the fighter if they cannot continue together with it. |
| `status::StatusChange::isEnable` | `0x02012d84` | Returns whether a given status effect is active on the fighter. |
| `status::StatusChange::setTurn` | `0x02012d90` | Sets how many turns a status effect lasts. |
| `status::StatusChange::unkfunc_dqv_02012d9c` | `0x02012d9c` | Sets the turn counter of a status effect. |
| `status::StatusChange::unkfunc_dqv_02012da8` | `0x02012da8` | Returns how many turns a status effect has left (its length minus the turns counted). |
| `status::StatusChange::execStartOfTurn` | `0x02012dc4` | Runs the start of turn step for every status effect of the fighter, and removes the ones that have ended. |
| `status::StatusChange::execEndOfTurn` | `0x02012e10` | Runs the end of turn step for every status effect of the fighter, and removes the ones that have ended. |
| `status::StatusChange::execEndOfRound` | `0x02012e5c` | At the end of a battle round, ticks every status effect that is not frozen by Time Stop: each one counts a round, and an effect that has run its course is switched off and flagged so its wear-off message can be shown. |
| `status::StatusChange::unkfunc_dqv_02012eb4` | `0x02012eb4` | The end of round step for Time Stop alone: only the effects frozen by Time Stop count a round and are switched off when they run out (callers seem to be the battle's actor manager). |
| `status::StatusChange::execEndOfBattle` | `0x02012efc` | Clears the status effects when a battle ends, except poison, deadly poison, two of the curses and three of the effects that last beyond a fight (ids 0x2b, 0x2c, 0x2f); also clears the Fizzle Zone and one more effect (id 0x23). |
| `status::StatusChange::unkfunc_dqv_02012f48` | `0x02012f48` | Called on a step on the field (by the player status): every effect counts one step, and any that has run out is switched off and flagged for its wear-off message. |
| `status::StatusChange::isRelease` | `0x02012f94` | Returns the number of the first status effect that has just worn off and not yet been announced, or 0 if there is none. |
| `status::StatusChange::getExecMessage1` | `0x02012fb8` | Tells whether the given status effect has just worn off (1) or not (0). |
| `status::StatusChange::release` | `0x02012fd0` | Removes one status effect completely. |
| `status::StatusChange::getActionIndex` | `0x02012fdc` | Returns the action (spell or ability) that caused the given status effect. |
| `status::StatusChange::getExecMessage` | `0x02012fe8` | Returns the battle message shown when the given status effect takes hold. |
| `status::StatusChange::getResultMessage1` | `0x02012ff4` | Returns the battle message shown as the result of the given status effect. |
| `status::StatusChange::getResultMessage2` | `0x02013000` | Returns the result message of a status effect for a hero or for a monster, but only while the effect is active; 0 otherwise. |
| `status::StatusChange::getResultMessage3` | `0x0201303c` | Returns the result message of a status effect for a hero or for a monster, whether or not the effect is active. |
| `status::StatusChange::getAgainEnableMessage` | `0x02013060` | Returns the message shown when a status effect is cast again on someone who already has it and it takes. |
| `status::StatusChange::getAgainDisableMessage` | `0x0201306c` | Returns the message shown when a status effect is cast again on someone who already has it and it fails. |
| `status::StatusChange::getReleaseMessage` | `0x02013078` | Finds the first status effect that has worn off, clears its worn-off flag so it is announced only once, and returns its wear-off message (0 if none). |
| `status::StatusChange::unkfunc_dqv_020130b4` | `0x020130b4` | Returns the wear-off message of the given status effect. |
| `unkfunc_dqv_020130c0` | `0x020130c0` | Restores one of the long lasting effects (id 0x2b) from the save: the saved number packs the causing action in the upper bits and a counter in the lower 7 bits. |
| `unkfunc_dqv_020130e8` | `0x020130e8` | Packs the long lasting effect with id 0x2b into one saved number (action and counter), or 0 if it is not active. |
| `unkfunc_dqv_02013114` | `0x02013114` | Restores one of the long lasting effects (id 0x2c) from the save: the saved number packs the causing action in the upper bits and a counter in the lower 7 bits. |
| `unkfunc_dqv_0201313c` | `0x0201313c` | Packs the long lasting effect with id 0x2c into one saved number (action and counter), or 0 if it is not active. |
| `unkfunc_dqv_0201316c` | `0x0201316c` | Restores one of the long lasting effects (id 0x2f) from the save: the saved number packs the causing action in the upper bits and a counter in the lower 7 bits. |
| `unkfunc_dqv_02013194` | `0x02013194` | Packs the long lasting effect with id 0x2f into one saved number (action and counter), or 0 if it is not active. |
| `status::StatusChange::unkfunc_dqv_020131c0` | `0x020131c0` | Clears one of the single status effects (id 0x23), called when a battle starts. |
| `status::StatusChange::print` | `0x020131d0` | A debug listing that was meant to name each status effect (buff, spell seal, poison, sleep, curses and so on) with its Japanese name; the function it calls does nothing in the finished game. |
| `status::StatusChange::printStatus` | `0x02013350` | An empty stub left from a debug print of a status effect's name; it does nothing. |
| `__sinit_0208b290` | `0x0208b290` | Start-up code for this file: builds the static status effect objects (the Fizzle Zone and the few single effects) when the game loads. |

### `src/main/status/StatusChangeOne.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::StatusChangeOne::StatusChangeOne` | `0x020166a4` | Creates an empty status effect record: no flags, no counters, no turns. |
| `status::StatusChangeOne::~StatusChangeOne` | `0x020166b8` | The (empty) cleanup when a status effect record is destroyed. |
| `status::StatusChangeOne::setup` | `0x020166bc` | Starts a status effect: records which effect it is and which action caused it, looks up its data to get how many turns it lasts and its turn pattern, and optionally adds a random extra number of turns. |
| `status::StatusChangeOne::cleanup` | `0x02016704` | Clears the status effect record when it is finished with. |
| `status::StatusChangeOne::clear` | `0x0201670c` | Switches a status effect off and resets its counter, turns and pattern. |
| `status::StatusChangeOne::addTurn` | `0x02016718` | Rolls how many extra turns a new status effect lasts, according to its turn pattern: none, a random 1 or 2, one of several weighted ranges up to 4, a fixed 1, or a very long 128 for effects that last until cured. |
| `status::StatusChangeOne::isCancel` | `0x020167f4` | Tells whether a status effect has run its course: it must be active and its turn counter has reached the number of turns it lasts. |
| `status::StatusChangeOne::execStartOfTurn` | `0x02016810` | At the start of a turn, counts a turn for the effect if its data says it counts at the start of a turn. |
| `status::StatusChangeOne::execEndOfTurn` | `0x02016840` | At the end of a turn, counts a turn for the effect if its data says it counts then (unless it lasts for ever); an effect under Astoron also counts a turn. |
| `status::StatusChangeOne::execEndOfRound` | `0x02016884` | At the end of a round, counts a turn for the effect if its data says it counts then (unless it lasts for ever). |
| `status::StatusChangeOne::unkfunc_dqv_020168bc` | `0x020168bc` | Counts one step or turn for an active effect that does not last for ever, with no data check. |
| `status::StatusChangeOne::setEnable` | `0x020168d4` | Switches the effect's active flag on or off. |
| `status::StatusChangeOne::isEnable` | `0x020168ec` | Tells whether the status effect is active. |
| `status::StatusChangeOne::setRelease` | `0x020168f8` | Sets or clears the flag that says the effect has just worn off and its message is still to be shown. |
| `status::StatusChangeOne::isRelease` | `0x02016910` | Tells whether the effect has just worn off and its message is still waiting. |
| `status::StatusChangeOne::isValidOnAstron` | `0x02016920` | Tells whether the given status effect is allowed to work while the Astoron effect is on (1), or is blocked by it (0), from the effect's data. |
| `status::StatusChangeOne::isValidOnSpazz` | `0x02016948` | Tells whether the given status effect is allowed to work while the character is paralysed (1), or is blocked by it (0), from the effect's data. |
| `status::StatusChangeOne::isAfterOnSleep` | `0x02016970` | Tells whether the given status effect is one that ends sleep (0) or leaves it alone (1), from the effect's data. |
| `status::StatusChangeOne::isAfterOnPath1` | `0x02016998` | Tells whether the given status effect is one that ends the resting state (0) or leaves it alone (1), from the effect's data. |
| `status::StatusChangeOne::isAfterOnConfuze` | `0x020169bc` | Tells whether the given status effect is one that ends confusion (0) or leaves it alone (1), from the effect's data. |
| `status::StatusChangeOne::unkfunc_dqv_020169e4` | `0x020169e4` | Tells whether the given status effect is one that ends the charging up state (0) or leaves it alone (1), from the effect's data. |
| `status::StatusChangeOne::getExecMessage` | `0x02016a0c` | Looks up the effect's message record and returns the message shown when the effect takes hold. |
| `status::StatusChangeOne::getResultMessage` | `0x02016a28` | Looks up the effect's message record and returns its result message. |
| `status::StatusChangeOne::getResultPlayerMessage` | `0x02016a44` | Looks up the effect's message record and returns the result message used when a hero is the target. |
| `status::StatusChangeOne::getResultMonsterMessage` | `0x02016a60` | Looks up the effect's message record and returns the result message used when a monster is the target. |
| `status::StatusChangeOne::getAgainEnableMessage` | `0x02016a7c` | Looks up the effect's message record and returns the message for casting it again when it takes. |
| `status::StatusChangeOne::getAgainDisableMessage` | `0x02016a98` | Looks up the effect's message record and returns the message for casting it again when it fails. |
| `status::StatusChangeOne::getReleaseMessage` | `0x02016ab4` | Looks up the effect's message record and returns the wear-off message. |

### `src/main/status/UseAction.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::UseAction::func_02021b4c` | `0x02021b4c` | Looks up an action's (spell or ability) data record by number and keeps it as the current one for the small getters that follow. |
| `status::UseAction::initialize` | `0x02021b98` | An empty set-up function for the action data helper; it does nothing. |
| `status::UseAction::func_02021b9c` | `0x02021b9c` | Returns one byte of an action's data (its kind, used when working out how much damage the targets resist). |
| `status::UseAction::func_02021bb0` | `0x02021bb0` | Returns the action's defence kind, which says which resistance of the target (for example an element) applies against it. |
| `status::UseAction::func_02021bc4` | `0x02021bc4` | Returns the action's defence type, three bits taken from its data. |
| `status::UseAction::func_02021be0` | `0x02021be0` | Tells whether the action is a skill (1) or not (0, so a spell), from one flag in its data; used when a party member picks an action. |
| `status::UseAction::func_02021c08` | `0x02021c08` | Says whether an action has the flag the battle spell menu looks for; the spell list keeps only the actions for which this is true. |
| `status::UseAction::getUseMp` | `0x02021c30` | Returns how much MP an action (spell or skill) costs, from the action's data record. |
| `status::UseAction::getMenuMessage` | `0x02021c44` | Returns the menu description text number of an action, used when the action is shown in a menu. |
| `status::UseAction::getWordDBIndex` | `0x02021c58` | Returns the word database number used to print an action's name in messages (here the action number itself). |
| `status::UseAction::getUseType` | `0x02021c64` | Tells who an action can be used on (nobody, the user only, an ally, an enemy, or both), read from the action's data record. |
| `status::UseAction::getUseArea` | `0x02021cb0` | Tells how wide an action reaches (none, one target, a group, everyone, or the horse-related cases), read from the action's data record. |
| `status::UseAction::getEffectValueToMonster` | `0x02021d08` | Returns the effect strength of an action when it hits a monster. If the action's random flag is off it rolls a value between its minimum and maximum; otherwise it returns the maximum. |
| `status::UseAction::getEffectValueToPlayer` | `0x02021d2c` | Returns the effect strength of an action when it hits a party member. If the action's random flag is off it rolls a value between its minimum and maximum; otherwise it returns the maximum. |
| `status::UseAction::getEffectValueForAvarage` | `0x02021d50` | Returns the average of an action's minimum and maximum strength against monsters, without any random roll. |
| `status::UseAction::getEffectValueToMonsterMin` | `0x02021d6c` | Returns the minimum effect strength of an action against monsters. |
| `status::UseAction::getEffectValueToPlayerMin` | `0x02021d80` | Returns the minimum effect strength of an action against party members. |
| `status::UseAction::getDamageType` | `0x02021d94` | Sorts an action into its kind of effect (damage, recovery, instant death, revive, adding or removing MP, curing status, sleep, confusion, poison, defence or agility changes, reflecting spells, and so on) from a number in its data record. Unknown numbers count as no effect. |
| `status::UseAction::func_02021e80` | `0x02021e80` | Checks one yes/no flag in an action's data (first bit of the first flag byte); an equipment effect uses it with damaging actions to hurt the attacker back. |
| `status::UseAction::func_02021ea0` | `0x02021ea0` | Checks one yes/no flag in an action's data (second bit of the first flag byte); the battle target picking uses it in an action check. |
| `status::UseAction::func_02021ec4` | `0x02021ec4` | Checks one yes/no flag in an action's data (third bit of the first flag byte); the battle code checks it when the actor is under a status named after one spell and may release it. |
| `status::UseAction::func_02021ee8` | `0x02021ee8` | Checks one yes/no flag in an action's data (fifth bit of the first flag byte); the battle code uses it when a target is asleep. |
| `status::UseAction::func_02021f0c` | `0x02021f0c` | Checks one yes/no flag in an action's data (sixth bit of the first flag byte); the battle code uses it to decide whether a building-up state of the actor is released after the action. |
| `status::UseAction::func_02021f30` | `0x02021f30` | Checks one yes/no flag in an action's data (seventh bit of the first flag byte); when it is off, using the action switches off the actor's attack-boost state (seems to). |
| `status::UseAction::func_02021f54` | `0x02021f54` | Checks one yes/no flag in an action's data (eighth bit of the first flag byte); the battle code uses it for an equipment effect that has a random chance. |
| `status::UseAction::func_02021f78` | `0x02021f78` | Checks one yes/no flag in an action's data (first bit of the second flag byte); it marks actions a monster can aim as a cross fire. |
| `status::UseAction::func_02021f98` | `0x02021f98` | Checks one yes/no flag in an action's data (second bit of the second flag byte); the battle code uses it when the target is protected by a status that blocks the action. |
| `status::UseAction::func_02021fbc` | `0x02021fbc` | Checks one yes/no flag in an action's data (third bit of the second flag byte); it marks actions that a spell-reflecting target can bounce back. |
| `status::UseAction::func_02021fe0` | `0x02021fe0` | Checks one yes/no flag in an action's data (fourth bit of the second flag byte); the automatic battle code counts how many of a character's actions have it. |
| `status::UseAction::func_02022004` | `0x02022004` | Checks one yes/no flag in an action's data (fifth bit of the second flag byte); the battle code uses it before applying an extra effect on a living target. |
| `status::UseAction::func_02022028` | `0x02022028` | Checks one yes/no flag in an action's data (eighth bit of the second flag byte). Its only caller seems to ignore the answer. |
| `status::UseAction::func_0202204c` | `0x0202204c` | Checks one yes/no flag in an action's data (first bit of the third flag byte); the battle code uses it to widen the reach of some actions. |
| `status::UseAction::func_0202206c` | `0x0202206c` | Checks one yes/no flag in an action's data (second bit of the third flag byte); some equipment effects only trigger for actions that have it. |
| `status::UseAction::func_02022090` | `0x02022090` | Checks one yes/no flag in an action's data (fourth bit of the third flag byte); some equipment effects only trigger for actions that have it. |
| `status::UseAction::func_020220b4` | `0x020220b4` | Checks one yes/no flag in an action's data (fifth bit of the third flag byte); with the right equipped item, the action check treats it specially. |
| `status::UseAction::func_020220d8` | `0x020220d8` | Checks one yes/no flag in an action's data (seventh bit of the third flag byte); callers not identified. |
| `status::UseAction::isMahoton` | `0x020220fc` | Checks the action flag that marks the kind of action named after a spell of the same name in the code; callers not identified. |
| `status::UseAction::func_02022120` | `0x02022120` | Says whether an action only works on living targets (not a fallen one), from one flag in the action's data; the battle target picking uses it to decide who can be chosen. |
| `status::UseAction::func_02022144` | `0x02022144` | Checks one yes/no flag in an action's data (seventh bit of the second flag byte); the action check uses it to give some actions a special target selection. |
| `status::UseAction::isUse` | `0x02022168` | Says whether a character has enough MP to use an action. A special cost value means the action uses all the MP the character has, as long as there is some. |
| `status::UseAction::getAIType` | `0x020221a0` | Tells what the computer-controlled fighters treat an action as (attack, defence, helping an ally, healing, or not usable), from the action's data record. |
| `status::UseAction::getActionType` | `0x020221ec` | Tells whether an action is a spell or a skill, from the action's data record. |
| `status::UseAction::execUse` | `0x02022224` | Starts carrying out an action stored in the given use-action record, in battle mode when a battle is running and in field mode otherwise. |
| `status::UseActionMacro::setBeforeMacro` | `0x0202224c` | Puts the name of the action about to be used into the text engine's first variable, so the message before the action can print it. |
| `status::UseActionMacro::setExecMacro` | `0x02022264` | Fills the text engine's variables for the message shown as an action runs: the action's name, plus special extras for particular actions such as the item being used, a summoned monster, or a randomly picked party member. |
| `status::UseActionMacro::setResultMacro` | `0x020223a4` | Fills the text engine's variables for the message shown after an action: the target, the damage or recovery number, and many special cases for particular actions (a weapon's name, a summoned monster, a sell price, a map name, a furniture item). |
| `status::UseActionMacro::setAddMacro` | `0x02022718` | Fills the text engine's variables for the extra messages after an action, such as the extra MP an equipped item or a target's spell returns, and the party member picked at random by one special action. |
| `status::UseActionMacro::setStatusChangeMacro` | `0x0202279c` | Fills the text engine's variables for the message shown when a status effect ends, choosing the right wording number for a few special cases. |

### `src/main/status/UseActionMessage.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::UseActionMessage::clear` | `0x02022818` | Empties all the message slots of one action message (before, during, special, result and extra messages). |

### `src/main/status/UseActionParam.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::UseActionParam::clear` | `0x02022860` | Resets a use-action record for the next action: clears the actor, all 18 possible targets and their results, the damage numbers, the messages and the item chosen. |
| `status::UseActionParam::clearMessage` | `0x020228d4` | Empties the message slots of all 18 possible targets of an action. |
| `status::UseActionParam::unkfunc_dqv_020228ec` | `0x020228ec` | Stores a damage amount in the record for monsters' side and never lets it go below zero. |
| `status::UseActionParam::unkfunc_dqv_02022904` | `0x02022904` | Stores a damage amount in the record for the party's side and never lets it go below zero. |
| `status::UseActionParam::setActionIndex` | `0x0202291c` | Stores which action this record is about. |

### `src/main/status/UseItem.cpp`

| Function | Address | What it does |
|---|---|---|
| `status::UseItem::func_02022928` | `0x02022928` | Looks up an item's data record and keeps it as the current item for the other item getters. |
| `status::UseItem::initialize` | `0x0202295c` | Empty set-up function for the item use code; does nothing. |
| `status::UseItem::unkfunc_dqv_02022960` | `0x02022960` | Returns the item's second type (a broader kind), used to spot special items such as debug items or items of a certain group in menus and text. |
| `status::UseItem::getItemType` | `0x020229cc` | Returns the kind of an item (weapon, armour, tool and so on) from its data record. |
| `status::UseItem::getThrowType` | `0x02022a38` | Tells whether an item can be thrown (not at all, fine, or only with difficulty), from the item's flags. |
| `status::UseItem::getSellType` | `0x02022a70` | Tells whether an item can be sold (not at all, fine, or only with difficulty), from the item's flags. |
| `status::UseItem::isCurse` | `0x02022aa8` | Tells whether an item is cursed, from the item's flags. |
| `status::UseItem::isLost` | `0x02022acc` | Tells whether an item is used up when it is used, from the item's flags. |
| `status::UseItem::isOrder` | `0x02022afc` | Tells whether an item has a nonzero value in one of its flag groups (named 'order'); callers not identified. |
| `status::UseItem::getSellPrice` | `0x02022b20` | Returns the price an item sells for. |
| `status::UseItem::getBuyPrice` | `0x02022b34` | Returns the price an item is bought for. |
| `status::UseItem::unkfunc_dqv_02022b48` | `0x02022b48` | Returns one number from an item's data record, used as the price shown in the shop screen and in an item menu. |
| `status::UseItem::isEquipEnable` | `0x02022b5c` | Tells whether a character of a given job (class) and sex can equip an item. Items with the "anyone" flag always pass; otherwise it looks up the item and checks the bit for that job in the item's data, with job 25 using a separate flag. |
| `status::UseItem::getEquipType` | `0x02022de0` | Returns which stat an equippable item mainly affects (attack, defence, strength, agility, wisdom or luck), read from the item's data. Anything unrecognised counts as attack. |
| `status::UseItem::getEquipValue` | `0x02022e34` | Returns how big the item's equipment effect is (the number it adds to its stat). |
| `status::UseItem::getUseType` | `0x02022e48` | Returns who an item can be used on: the user, a friend, an enemy, either side, or nobody. It takes the item's action and asks the action table. |
| `status::UseItem::getUseArea` | `0x02022e84` | Returns how wide an item's effect reaches (nobody, one target, a group, everyone, or the horse cases for the wagon party), by asking the item's action. |
| `status::UseItem::getAction` | `0x02022ecc` | Returns the action ID that an item performs when used from the menu. |
| `status::UseItem::getBattleUseAction` | `0x02022ee0` | Returns the action ID that an item performs when used in battle. |
| `status::UseItem::getMenuMessage` | `0x02022ef4` | Returns the message number the menu shows for an item. |
| `status::UseItem::isUsuallyUse` | `0x02022f08` | Tells whether an item is a normal usable item, by checking that its battle action is not one of two special values (0xdb and 0xdc). |
| `status::UseItem::getTypeSortIndex` | `0x02022f2c` | Returns the item's category number used to sort the item list by type. |
| `status::UseItem::getNameSortIndex` | `0x02022f40` | Returns the item's position in the name sort order for the game's current language, picking the matching language table. |
| `status::UseItem::unkfunc_dqv_02022f90` | `0x02022f90` | Returns one unnamed byte field (the one at offset 22) of an item's data record; its purpose is not identified. |
| `status::UseItem::unkfunc_dqv_02022fa4` | `0x02022fa4` | Returns one unnamed field (the one at offset 21) of an item's data record; its purpose is not identified. |
| `status::UseItem::unkfunc_dqv_02022fb8` | `0x02022fb8` | Returns one unnamed field (the one at offset 0x0c) of an item's data record; it is the same field the equip check uses to let anyone equip an item. |
| `status::UseItem::unkfunc_dqv_02022fcc` | `0x02022fcc` | Returns the first field (offset 0) of an item's data record; its purpose is not identified. |
| `status::UseItem::unkfunc_dqv_02022fe0` | `0x02022fe0` | Returns one unnamed field (the one at offset 8) of an item's data record; its purpose is not identified. |
| `status::UseItem::execUse` | `0x02022ff4` | Uses an item: finds the item in the user's bag or in the party member's own item list, runs the item's action, and if it worked removes the item when it is a use-up kind. It also removes the item if the action broke a prayer ring. |
| `status::UseItem::give` | `0x020230c0` | Moves an item from one item list to another (for example bag to a member). If the target list is full and is not the 99 slot bag, it swaps: the target's last item goes back to the source. |
| `status::UseItem::give` | `0x02023150` | A second compiled copy of the item move: puts an item from one list into another, swapping with the target's last item when it is full (unless the target is the 99 slot bag). |
| `status::UseItem::give2` | `0x020231d8` | Swaps an item from a bag-like list with an item slot on a character. With no slot chosen it just moves the item over; otherwise the old item goes back to the bag and the new one takes the slot unequipped. |
| `status::UseItem::give2` | `0x02023250` | A second compiled copy of the swap between a bag and a character's item slot: the old item goes back to the bag, the new one takes the slot unequipped, and the old one is removed from the equipment list. |
| `status::UseItem::getJudgeMessage` | `0x02023328` | Returns one of the messages that an item appraisal (identify) shows for an item; the index picks which message, 0 to 8. |

### `src/main/status/base_action.cpp`

| Function | Address | What it does |
|---|---|---|
| `unkfunc_dqv_0203cec8` | `0x0203cec8` | Resets the battle action work flags to zero and clears the per action counters; called at the end of a battle. |
| `status::BaseAction::setBreakPrayRing` | `0x0203cedc` | Sets or clears the flag that says a prayer ring broke during the current action. |
| `status::BaseAction::isBreakPrayRing` | `0x0203cefc` | Tells whether a prayer ring broke during the current action. |
| `status::HaveStatusInfo::setGlbMegazaruRing` | `0x0203cf10` | Sets or clears a work flag (bit 2) for the Megazaru ring effect, used while an action is running. |
| `unkfunc_dqv_0203cf30` | `0x0203cf30` | Sets or clears one action work flag (bit 8); the action runner sets it for action 0x7f on a target that is still alive, and the action check reads it back. |
| `unkfunc_dqv_0203cf50` | `0x0203cf50` | Tells whether that work flag (bit 8) is set; the action check uses it for action 0x7f. |
| `status::BaseAction::setCallFriend` | `0x0203cf68` | Records whether a monster is being called as a friend in this action, and which monster group and monster it is. |
| `status::BaseAction::isCallFriend` | `0x0203cf94` | Tells whether the current action calls a monster as a friend. |
| `status::BaseAction::getCallFriendGroup` | `0x0203cfac` | Returns the group of the monster being called as a friend. |
| `status::BaseAction::getCallFriendMonster` | `0x0203cfb8` | Returns the monster being called as a friend. |
| `unkfunc_dqv_0203cfc4` | `0x0203cfc4` | Adds one to the count of how many times the given action has been used. |
| `unkfunc_dqv_0203cfd4` | `0x0203cfd4` | Clears the use counts for all 500 actions. |
| `unkfunc_dqv_0203cff0` | `0x0203cff0` | Works out the effect value of an action in three steps: scale it by the target's resistance, a step that does nothing now, then apply the target's equipment that can block or reduce the effect. |
| `unkfunc_dqv_0203d008` | `0x0203d008` | Scales an action's effect values by the target's resistance to that action (1000 means full effect), or sets full effect when there is no target. |
| `unkfunc_dqv_0203d078` | `0x0203d078` | Checks whether the action has a current target and then does nothing; it seems to be a leftover step. |
| `unkfunc_dqv_0203d088` | `0x0203d088` | Multiplies the stored effect ratio by a given ratio, where 1000 means unchanged. |
| `unkfunc_dqv_0203d0a0` | `0x0203d0a0` | Works out the damage or effect value for an action: resets after a multi attack's first hit, then, unless already done, fills in the normal attack value, the monster and player values, and special case adjustments. The flag marks that it was done. |
| `unkfunc_dqv_0203d0d4` | `0x0203d0d4` | Clears the done marker when the actor is doing a multi attack and the current target is the second one, so the values get recalculated for each hit. |
| `unkfunc_dqv_0203d10c` | `0x0203d10c` | Sets the effect value to the normal attack damage from the actor against the current target. |
| `unkfunc_dqv_0203d144` | `0x0203d144` | For actions that have fixed effect values against monsters and players, sets those values and picks the one that fits the target's side. If the actor and target exist, the normal attack damage takes over as the main value. |
| `unkfunc_dqv_0203d1b4` | `0x0203d1b4` | Scales the effect values by a ratio (1000 means unchanged) and adds a flat amount to each; used to raise or cut damage. |
| `unkfunc_dqv_0203d208` | `0x0203d208` | Applies the two equipment adjustments to an action's effect: the actor's bonuses first, then the target's protections. |
| `unkfunc_dqv_0203d218` | `0x0203d218` | Applies the actor's equipment bonuses to the damage: certain worn items raise the effect value against matching weaknesses in the target (two elements, and 1.5 times against undead or dragons). It seems to be skipped when the actor's equipment bonus is cancelled. |
| `unkfunc_dqv_0203d398` | `0x0203d398` | Applies the target's worn protective items: for each listed item the target wears, certain kinds of attack (identified by the action's type) have their effect lowered by a flat amount, and one item raises it. |
| `unkfunc_dqv_0203d864` | `0x0203d864` | Applies the target's worn items that can fully block certain kinds of attacks: depending on the item and the attack type, the effect is either left alone, set to nothing, or blocked by a random chance (1 in 2 or 1 in 4). |
| `__sinit_0208bffc` | `0x0208bffc` | Start-up code for the battle action source file: it builds the action work flags object (setting all flags to zero) before the game runs. |
