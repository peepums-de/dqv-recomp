# main: The main program: src/main/text

[Back to the modules](../README.md)

### `src/main/text/BadWordList.cpp`

| Function | Address | What it does |
|---|---|---|
| `BadWordList::load` | `0x0206b6b4` | Loads the list of banned words (a text file from the game's data) into memory and reads through it word by word. |
| `BadWordList::unload` | `0x0206b6fc` | Frees the banned word list from memory. |
| `BadWordList::containsBadWord` | `0x0206b704` | Checks a name the player typed against the banned word list. It converts the text to a standard form (kana variants and small letters made equal), then tests each word in it; returns 1 if a banned word is found, else 0. |
| `BadWordList::isBadWord` | `0x0206b7d0` | Looks through the banned word list for one word, normalising each list entry the same way as the typed name; returns 1 on a match, else 0. |

### `src/main/text/DqvNameCheck.cpp`

| Function | Address | What it does |
|---|---|---|
| `isDefaultName` | `0x02019da0` | Tells whether a name is one of the game's built in default names for the party members and other named characters (14 checks); used so players cannot reuse them. |
| `isNameOf` | `0x02019e88` | Compares a name with the stored text for one character index; returns 1 if equal, else 0. |
| `isRepeatedChar` | `0x02019ec4` | In the Japanese language only, tells whether a name is the same character repeated several times (five in a row). |
| `isNameUsed` | `0x02019f20` | Tells whether a name is already taken by a party member, a stored member of the first group (16 slots) or one of the second group (the remaining slots); returns 1 if used. |

### `src/main/text/DqvTextHook.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTextExtractorHook::extract` | `0x0203eb00` | Looks up names for the text system's name codes: character names from the member table, the item sack's name, and some codes that map to other message numbers. It also tells the text system the name's grammar kind. Returns 1 when it filled the name, else 0. |
| `unkfunc_dqv_0203f064` | `0x0203f064` | Works out the grammar kind (gender-like value) of a member from a stored value in the member table; returns 0 for an out of range index or an unknown value. |
| `__sinit_0208c064` | `0x0208c064` | Start-up code that seems to build the global text hook object once, before the game's main loop begins. |

### `src/main/text/MessageMacro.cpp`

| Function | Address | What it does |
|---|---|---|
| `MessageMacro::initialize` | `0x0206de10` | Prepares the message macro processor with the output buffer, its size and the source text, and starts its condition stack in the 'on' state. |
| `MessageMacro::processMessage` | `0x0206de34` | Copies a message to an output buffer while resolving its conditional codes. Codes starting with a letter A to S test a property of a character or item (such as gender or plural), and X, Y, Z mean if, else, end if, so only the wanted wording is kept. |
| `MessageMacro::judgeState` | `0x0206e070` | Tests one property of a character or item against a mask and stores the yes or no result for the next condition. |
| `MessageMacro::processIF` | `0x0206e094` | Handles the 'if' code of a message: opens a new condition level using the last test result, staying off if the outer level is already off. |
| `MessageMacro::processELSE` | `0x0206e0b4` | Handles the 'else' code of a message: flips the current condition level, unless the outer level is off or there is no open condition. |
| `MessageMacro::processENDIF` | `0x0206e0e8` | Handles the 'end if' code of a message by closing the current condition level. |

### `src/main/text/MsgData.cpp`

| Function | Address | What it does |
|---|---|---|
| `MsgFile::init` | `0x0206b848` | Sets up a message file reader with a 1 KB buffer from the game heap, marked as nothing loaded yet. |
| `MsgFile::cleanup` | `0x0206b874` | Frees the message buffer and resets its address and size. |
| `MsgFile::hasMessage` | `0x0206b88c` | Tells whether a message number exists: finds the text data block that holds it, loads that block for the language and looks the message up. |
| `MsgFile::readMessage` | `0x0206b8c4` | Copies one message into the reader's buffer if it exists and is in the expected format, ending it with terminator bytes. Returns 1 on success. |
| `MsgFile::loadMessage` | `0x0206b910` | Loads a message by number into the reader and reads its extra information. Returns whether the message was loaded. |
| `MsgFile::getField` | `0x0206b948` | Returns one field of a loaded message (names, article forms, the head/speaker line, the body or the voice id). If the message did not load it returns an error text naming the message id instead, or an empty text when the head line is asked for. |
| `MsgData::MsgData` | `0x0206b988` | Constructor for the message file reader: no buffer yet and no block or language loaded. |
| `MsgData::msg_setup` | `0x0206b994` | Sets up a message reader for a range of message ids: gets a buffer from the app heap and records the id range and the block size (how many messages one data file holds). |
| `MsgData::cleanup` | `0x0206b9d4` | Frees the message reader's buffer and resets its id range and loaded block, so it can be set up again. |
| `MsgData::containsId` | `0x0206b9f8` | Tells whether a message id falls inside this reader's id range (1 if yes, 0 if not). |
| `MsgData::loadBlock` | `0x0206ba0c` | Makes sure the data file holding a given message id is loaded for the chosen language. It works out which block the id is in, builds the file path from the language folder and block number, and reads it into the buffer unless that block is already there. Returns 0 if the file does not exist. |
| `MsgMeta::parse` | `0x0206bafc` | Splits one raw message record into its parts: ten numbered side fields (names, articles and so on), the head (speaker) line, the body text and the sound id. Each part is introduced by a tag letter or digit and closed by a separator. Returns 0 on an unknown tag, and blanks the head line for language 0. |
| `MsgMeta::getField` | `0x0206bc38` | Returns one part of a parsed message by number: 0 to 9 are the side fields, 10 the head line, 11 the body, 12 the sound id; anything else gives nothing. |

### `src/main/text/MsgVar.cpp`

| Function | Address | What it does |
|---|---|---|
| `MsgVar::set` | `0x0206bcc4` | Fills in a text variable record (which macro slot it fills, its kind, its number, whether it is a fake copy and an optional letter index) and clears its grammar flags. |
| `MsgVar::set` | `0x0206bcdc` | Same as the neighbouring setter: fills in a text variable record (macro slot, array index, kind, number, fake flag and letter option) and clears its grammar flags. This is probably a second compiled copy of the same function. |
| `MsgVar::matches` | `0x0206bcf4` | Tells whether this text variable is the one for a given macro slot and array index (1 if both match). |
| `MsgVar::extract_var` | `0x0206bd0c` | Turns one text variable into its final text: looks the name up through the text extractor, adds a copy-of prefix or suffix when it is a fake copy, and appends a letter (A, B, C and so on) when several of the same kind appear. Also handles a German grammar quirk for a few monsters, and remembers the word's grammar flags for later. |
| `MsgVar::isNumber` | `0x0206bec8` | Tells whether this text variable is a plain number rather than a name. |

### `src/main/text/NameSuffix.cpp`

| Function | Address | What it does |
|---|---|---|
| `func_0206c904` | `0x0206c904` | Checks a Japanese name of 2 to 4 characters and returns 1 if it ends with one of a small set of kana endings, otherwise 0. Seems to be a check for names that end in a given sound, used when picking the right wording for a name. |
| `func_0206ca24` | `0x0206ca24` | Fetches a message body and splits it at each line break into up to 8 caller-supplied line buffers, ending each with a terminator mark. Returns the number of lines found. |

### `src/main/text/TextAPI.cpp`

| Function | Address | What it does |
|---|---|---|
| `TextAPI::setLanguage` | `0x0206c4e4` | Sets the game's text language and records whether it is language 0 (Japanese) or not in a separate flag. |
| `TextAPI::setMACRO0` | `0x0206c504` | Sets a message macro slot (a blank in a message that gets filled with a name, number or item) using the long form with extra values. |
| `TextAPI::setMACRO0` | `0x0206c528` | Another compiled copy of the long form of the macro-slot setter: fills a message blank with a value and two extra values. |
| `TextAPI::setMACRO0` | `0x0206c548` | Another compiled copy of the long form of the macro-slot setter: fills a message blank with a value and two extra values. |
| `TextAPI::setMACRO1` | `0x0206c564` | Fills message macro slot type 1 (such as the first actor name in a battle line) with a value of the given kind. |
| `TextAPI::setMACRO2` | `0x0206c580` | Fills message macro slot type 2 with a value of the given kind. |
| `TextAPI::setMACRO3` | `0x0206c59c` | Fills message macro slot type 3 with a value of the given kind. |
| `TextAPI::setMACRO4` | `0x0206c5b8` | Fills message macro slot type 4 with a value of the given kind. |
| `TextAPI::setMACRO5` | `0x0206c5d4` | Fills message macro slot type 5 with a value of the given kind. |
| `TextAPI::resetMacro` | `0x0206c5f0` | Clears all message macro slots, so the next message starts with no names or numbers filled in. |
| `TextAPI::isExistMessage` | `0x0206c600` | Tells whether a message id exists in the current language. |
| `TextAPI::getMessageBody` | `0x0206c610` | Loads a message and writes its finished body text into the caller's buffer, with all macro blanks (names, numbers, items) filled in. |
| `TextAPI::getMessage` | `0x0206c64c` | Loads a message and writes both its finished body text and its finished speaker (head) line into the caller's buffers, and remembers the message's voice id for later. |
| `TextAPI::getMessageSound` | `0x0206c6b0` | Returns the voice/sound id of the last message fetched with the speaker form. |
| `TextAPI::setNames` | `0x0206c6bc` | Stores two folder names used to find message files (one for ordinary messages, one for the higher id range) and marks them as set. |
| `TextAPI::getName` | `0x0206c6e8` | Returns the stored folder name for a message id: the first name for ids below one million, the second for the rest, or nothing if no names were set. |
| `TextAPI::getMonsterNamePlateTextImitation` | `0x0206c714` | Builds a monster's name plate text: the monster's name in upper case, followed by a symbol and a number when the flag asks for the long form. Handles a German name exception. |
| `TextAPI::getPlayerNamePlateTextImitation` | `0x0206c7cc` | Builds a party member's name plate text in the same way: the name in upper case, plus a symbol and a number when the flag asks for the long form. |
| `TextAPI::extractText` | `0x0206c874` | Passes a request for a piece of text (by kind and number) on to the text extractor and returns its result. |
| `TextAPI::getMacroStat` | `0x0206c894` | Returns the grammar flags remembered from the last text the extractor produced. |
| `TextAPI::setMacroStat` | `0x0206c8a0` | Overwrites the grammar flags remembered by the text extractor. |
| `TextAPI::setUserString` | `0x0206c8ac` | Stores a player-typed string (for example a chosen name) in one of the extractor's user string slots. |
| `TextAPI::isGermanMonsterException` | `0x0206c8c0` | Tells whether a monster is on the short list of German names that need a different grammatical form (only when the language is German). |

### `src/main/text/TextEnv.cpp`

| Function | Address | What it does |
|---|---|---|
| `TextEnv::TextEnv` | `0x0206bedc` | Constructor for the text environment: starts with no text hook set. |
| `TextEnv::resetMacro` | `0x0206bee8` | Forgets all filled-in message variables. |
| `TextEnv::add_msg_var` | `0x0206bef4` | Adds a message variable (macro slot, array index, kind, number) with default options. |
| `TextEnv::add_msg_var` | `0x0206bf0c` | Another compiled copy of the short form of adding a message variable with default options. |
| `TextEnv::add_msg_var` | `0x0206bf24` | Adds a message variable to the list used when expanding messages (slot, array index, kind, number, fake flag and letter option). |
| `TextEnv::process_msg` | `0x0206bf80` | Turns a raw message into final text: first runs the message macros into a temporary buffer, then replaces the variable blanks with their names and numbers into the caller's buffer. |
| `TextEnv::expandVars` | `0x0206bfc8` | Walks through a message and replaces each variable marker with its text (a name, number or item), applying the requested capitalization. Unknown variables are asked of the text hook, or shown as a placeholder tag when nothing knows them. |
| `TextEnv::search_msg_var` | `0x0206c0e4` | Looks through the filled-in message variables for the one matching a slot and index, and returns it or nothing. |
| `TextEnv::check_text_hook` | `0x0206c120` | Asks the optional text hook for a default text for a slot and index. Returns the text, or nothing when there is no hook or it has nothing. |
| `TextEnv::getHookMacroStat` | `0x0206c158` | Asks the optional text hook for the grammar flags of a slot and index; returns none when there is no hook. |
| `TextEnv::getUndefinedMacroText` | `0x0206c174` | Makes a placeholder text for a message variable nobody filled in: the macro's name in angle brackets (with the index if it is not the first), or a not-defined note with its number. |
| `TextEnv::copyWithCase` | `0x0206c1f4` | Copies text to the output, first changing its capitalization if asked (first letter upper, all upper, or all lower). Returns the end of what was written. |
| `TextEnv::macro_getMacroStat` | `0x0206c270` | Works out the grammar flags for a message variable (plural or singular, starts with a vowel, ends in S, same actor and target), used to choose the right wording such as a or an. Numbers set flags from their value instead. |
| `TextEnv::macro_checkActorTarget` | `0x0206c314` | Checks whether the first actor and the second variable refer to the same character or monster, so a battle line can say itself instead of repeating a name. |
| `TextEnv::macro_checkVowel` | `0x0206c35c` | Checks whether a text begins with a vowel (including accented ones) and returns the vowel flags. |
| `TextEnv::macro_checkLastS` | `0x0206c464` | Checks whether a text ends with the letter S, X or Z (or the German sharp S) and returns the matching flags, used for plural and possessive forms. |

### `src/main/text/TextExtractor.cpp`

| Function | Address | What it does |
|---|---|---|
| `TextExtractor::TextExtractor` | `0x0206cee0` | Constructor for the text extractor: clears the hero name and the eight user string slots and sets no hook. |
| `TextExtractor::extractText` | `0x0206cf04` | Fetches a piece of text from a single combined id, whose top bits give the kind of text and the rest its number. |
| `TextExtractor::extractText` | `0x0206cf28` | Another compiled copy of the combined-id text fetch: splits the id into kind and number and extracts the text. |
| `TextExtractor::extract_text` | `0x0206cf40` | The main text lookup. Given a kind (monster, item, spell, party member and so on) and a number, it finds the right message range for that kind, fetches the text with grammar options, and handles numbers and user strings. It can ask an optional hook first, and writes an error text if nothing is found. |
| `TextExtractor::extract_text_msg` | `0x0206d214` | Fetches one name or word message and picks its forms: singular or plural, with or without an article, and the grammatical case (used for German). It also records the gender, plural and vowel flags, and seems to handle the hero's name specially. Only part of the body is shown in the source here. |
| `TextExtractor::extract_text_user_str` | `0x0206d748` | Returns one of the player-typed strings (such as the hero's chosen name) after converting it to the form used for text. |
| `TextExtractor::setUserString` | `0x0206d768` | Stores a name in one of the text engine's user string slots (up to 64 bytes), so a message can later insert that name where it asks for a custom string. |
| `TextExtractor::extract_text_number` | `0x0206d778` | Turns a number into text for a message. In Japanese it converts the digits to full-width characters; in the other languages it writes plain digits. |
| `TextExtractor::getTypeName` | `0x0206d7cc` | Returns a short label for the kind of value a message code asks for (party member, item, monster, spell, place, number and so on), taken from the top four bits. It looks like a debugging aid; unknown kinds give an "unknown" label. |
| `TextExtractor::applyGrammarSuffixes` | `0x0206d910` | Copies a message template to an output buffer, replacing each marker for a grammar ending (a letter after a percent sign) with the right word ending for the number, gender and case. Other text is copied unchanged. |
| `TextExtractor::getGrammarSuffix` | `0x0206d984` | Looks up the word ending for one grammar marker in a table of 59 entries, choosing the variant by the case value (four cases are known). Returns an empty string when nothing matches. |
| `TextExtractor::setHook` | `0x0206d9ec` | Sets the hook object the text engine asks first when a message needs a game value filled in. |

### `src/main/text/TextHook.cpp`

| Function | Address | What it does |
|---|---|---|
| `TextHook::extractDefaultText` | `0x02019fe0` | Fills in a message's game-specific placeholder (party member names, gold, turn count and so on). It switches the party to normal view, refreshes who is in the party, tries three groups of ids in turn, then restores the previous view. Returns whether it handled the id. |
| `TextHook::extractDefaultTextTest` | `0x0201a05c` | Handles two special placeholder ids: one that needs no text, and the name of the player's envoy character, shown as dashes if none has been set. |
| `TextHook::extractDefaultTextString` | `0x0201a0a8` | Fills in placeholders that are names or text: the leader, the top hero, a list of party members who can equip an item (joined with commas and an "and" word), a damage range such as low to high, and a random pick among three stock lines. Returns whether it handled the id. |
| `TextHook::extractDefaultTextNumber` | `0x0201a2ec` | Fills in the two placeholders that are plain numbers: the party's gold and the number of turns the last battle lasted. |
| `TextHook::resetEQUIPABLE_PC` | `0x0201a31c` | Clears the list of party members who can equip an item and picks the word used to join them (a comma style, plus "and" in the current language) before a new list is built. |
| `TextHook::setEQUIPABLE_PC` | `0x0201a3a4` | Adds one party member to the list of people who can equip the item being described. |
| `TextHook::checkPlayer` | `0x0201a3b4` | Scans the party and records who is alive and out of the carriage: the leader, the first human, the most heroic character (the hero), how many are male, female or monsters, and how many have fallen. Message text uses these to choose names and wording, with fallbacks so there is always a main character. |
| `TextHook::extractParty` | `0x0201a64c` | Asks the text engine for the name of a party member and writes it into the message buffer. |
| `TextHook::extractNumber` | `0x0201a660` | Asks the text engine to write a number into the message buffer as text. |
| `TextHook::getMacroStat` | `0x0201a674` | Works out grammar flags for a placeholder in a message: male or female leader, whether a count is one or none, whether the leader is a particular character, a lone speaker, a sister, or an all-female party. The message system uses the flags to pick the right wording. |
| `__sinit_0208b490` | `0x0208b490` | Start-up routine the compiler generates to build the text hook's global object before the game runs; callers not examined. |

### `src/main/text/TextSystem.cpp`

| Function | Address | What it does |
|---|---|---|
| `TextAPI::unkfunc_02054690` | `0x0206cb34` | Empty placeholder function in the text system. |
| `TextAPI::Init` | `0x0206cb38` | Sets up the text system at start-up: gives the default message data and eleven more message groups their id ranges and buffer sizes, then starts the message file loader. |
| `TextAPI::start` | `0x0206cc94` | Empty start function of the text system. |
| `TextAPI::terminate` | `0x0206cc98` | Shuts the text system down, freeing the default message data, all eleven message groups and the message file loader. |
| `TextAPI::update` | `0x0206cd20` | Per-frame update of the text system; it only resets the message macro state. |
| `TextAPI::execute` | `0x0206cd28` | Empty execute function of the text system. |
| `TextAPI::draw` | `0x0206cd2c` | Empty draw function of the text system. |
| `findMsgData` | `0x0206cd30` | Finds which message group holds a given message id, checking the default group and then the eleven others. Returns that group, or nothing if none has it. |
| `msgExists` | `0x0206ce14` | Asks the message file whether a message exists for a given id and language. |
| `loadMessage` | `0x0206ce28` | Loads a message by id and language through the message file loader. |
| `msg_get_head` | `0x0206ce3c` | Returns the heading text of the message that was last loaded. |
| `msg_get_body` | `0x0206ce4c` | Returns the main body text of the message that was last loaded. |
| `msg_get_sound` | `0x0206ce5c` | Returns the sound value attached to the message that was last loaded. |
| `CheckBadWord` | `0x0206ce70` | Checks whether a typed name contains a forbidden word. Only done for the Japanese version; the word list is loaded for the check and freed again. |
| `isNameTooWide` | `0x0206cea4` | Checks whether a name is too wide to fit its name box, by measuring it at a small font size. Returns 1 if wider than 48 pixels. |
| `BadWordList::~BadWordList` | `0x0206ced4` | Destructor of the bad-word list; it has nothing of its own to free. |
| `__sinit_0208d300` | `0x0208d300` | Start-up routine the compiler generates to build the text system's global objects (such as the message data groups) before the game runs; callers not examined. |
