# main: The main program: src/main/sound

[Back to the modules](../README.md)

### `src/main/sound/Sound.cpp`

| Function | Address | What it does |
|---|---|---|
| `Sound::unkfunc_0205590c` | `0x02068868` | Starts a background music track on the main music player: sets the volume from the per-track volume table, loads the track's data into sound memory, then plays it. |
| `Sound::unkfunc_0205594c` | `0x0206889c` | Stops the main background music, fading it out over the given time. |
| `Sound::stopAll` | `0x020688b0` | Stops everything playing on the main music player, fading out over the given time. |
| `Sound::unkfunc_02055968` | `0x020688c4` | Tells whether the main background music is currently playing. |
| `Sound::isStopped` | `0x020688d4` | Tells whether the main background music has fully stopped. |
| `Sound::setPause` | `0x020688e4` | Pauses or resumes the main background music. |
| `Sound::unkfunc_02055980` | `0x020688f8` | Starts a streamed sound (played straight from the game's files rather than from the sound bank). |
| `Sound::unkfunc_02055998` | `0x02068908` | Stops a streamed sound. |
| `Sound::isStreamPlaying` | `0x02068918` | Tells whether a streamed sound is currently playing. |
| `Sound::sePlay` | `0x02068928` | Plays a sound effect by its ID and returns the handle result. |
| `Sound::playSub` | `0x0206893c` | Starts a track on the second music player at a fixed volume (used for music layered under or beside the main track, such as in the sub BGM slot) and returns 0. |
| `Sound::stopSub` | `0x02068968` | Stops the second (sub) music player, fading out over the given time. |
| `Sound::stopSe0` | `0x0206897c` | Stops the first sound effect slot, fading out over the given time. |
| `Sound::unkfunc_020559cc` | `0x02068990` | Stops one particular sound effect, given its ID and which slot it is playing in. |
| `Sound::unkfunc_020559ec` | `0x020689a4` | Stops all sound effects that are playing. |
| `Sound::sePlayDirect` | `0x020689b4` | Plays a sound effect and then immediately nudges the sound system so the sound starts without waiting for the next regular update; returns the play result. |
| `Sound::setBgmVolume` | `0x020689d4` | Sets the background music volume (the game's own volume level, e.g. for fades). |
| `Sound::getBgmVolume` | `0x020689e4` | Returns the current background music volume. |
| `Sound::setBgmVolumeSys` | `0x020689f4` | Sets the system level music volume, the master level that is combined with the game's own music volume. |
| `Sound::setSeVolumeSys` | `0x02068a04` | Sets the system level sound effect volume, the master level for all effects. |

### `src/main/sound/SoundManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `SoundManager::initialize` | `0x0206f884` | Sets up the sound manager at start-up: prepares the sound system with the sound data file and its memory, enables the player, configures two sound settings with the given values, optionally installs a per-track volume table, and clears the current and sub music tracks. |
| `SoundManager::update` | `0x0206f918` | Runs the music each frame: when a new track is waiting and the old one has stopped, starts it (resuming a paused one if a restart was asked for, and queuing the track that was playing before), then updates fades and the player, and forgets the current track if nothing is playing any more. |
| `SoundManager::updateFade` | `0x0206f9c0` | Advances a music fade by one frame and lowers the volume in proportion; when the fade ends it either pauses the music (if it will be resumed later) or stops it, and wakes the sound system. |
| `SoundManager::startFade` | `0x0206fa48` | Begins a music fade lasting the given number of frames. |
| `SoundManager::play` | `0x0206fa60` | Asks for a new background track to be played after fading the current one out; does nothing if that track is already playing. |
| `SoundManager::stop` | `0x0206fa88` | Stops the background music with the given fade time. |
| `SoundManager::playRestart` | `0x0206fa94` | Plays a track while remembering the current one so it can come back afterwards (used for things like battle music over the field music); if nothing is playing it simply starts the new track at once. |
| `SoundManager::townPlay` | `0x0206fadc` | Plays a town's music (unless town music is switched off for this entry or the ID is 0), then runs about 15 short sound updates and waits so the track has time to start before the game goes on. |
| `SoundManager::setTownPlayDisable` | `0x0206fb38` | Turns off the next town or field music change, so the music that is already playing carries on. |
| `SoundManager::fieldPlay` | `0x0206fb4c` | Plays the field (map) music unless that change has been switched off for this entry, then runs about 15 short sound updates and waits so the track has time to start. |
| `SoundManager::battlePlay` | `0x0206fba4` | Starts the battle music with a short fade, marking that the previous music should be resumed afterwards; does nothing if that track is already playing. |
| `SoundManager::battleStop` | `0x0206fbd0` | Stops the battle music with a 15 frame fade. |
| `SoundManager::playBgm` | `0x0206fbe0` | Plays a background track with the given fade time (a plain wrapper around the play request). |
| `SoundManager::stopBgm` | `0x0206fbec` | Stops the background music with the given fade time (a plain wrapper). |
| `SoundManager::stopAll` | `0x0206fbf8` | Stops all music with the given fade time (a plain wrapper). |
| `SoundManager::playSe` | `0x0206fc04` | Plays a sound effect by ID and returns the result; the second argument is ignored. |
| `SoundManager::stopSe0` | `0x0206fc10` | Stops the first sound effect slot with the given fade; the second argument is ignored. |
| `SoundManager::stopSeWithIndex` | `0x0206fc1c` | Stops one particular sound effect, given its ID and the slot it is playing in. |
| `SoundManager::playSub` | `0x0206fc28` | Plays a track on the second (sub) music player and remembers which one it is; the second argument is ignored. |
| `SoundManager::stopSub` | `0x0206fc44` | Stops the sub music player with the given fade and forgets the sub track. |
| `SoundManager::setBgmVolumeSys` | `0x0206fc60` | Sets the system level music volume (a plain wrapper). |
| `SoundManager::setBgmVolume` | `0x0206fc6c` | Sets the music volume (a plain wrapper). |
| `SoundManager::setSeVolumeSys` | `0x0206fc78` | Sets the system level sound effect volume (a plain wrapper). |

### `src/main/sound/SoundPlayer.cpp`

| Function | Address | What it does |
|---|---|---|
| `DsSoundPlayer::DsSoundPlayer` | `0x02054f30` | Constructor of the sound player: starts switched off, with the music and sound effect volumes both at full (127). |
| `DsSoundPlayer::~DsSoundPlayer` | `0x02054f94` | Destructor of the sound player; it has nothing to clean up. |
| `DsSoundPlayer::setup` | `0x02054fd0` | Switches the sound player on and prepares its voices: the streaming slot, three music slots and eight sound effect slots, all empty. |
| `DsSoundPlayer::loadBgm` | `0x02055010` | Loads a music track's data into sound memory (only if the player is on). |
| `DsSoundPlayer::unkfunc_0205c78c` | `0x02055024` | Passes two sound settings on to the sound system (only if the player is on); the exact meaning is not identified. |
| `DsSoundPlayer::playBgm` | `0x02055038` | Starts a music track on one of the three music slots; if that track is already playing it is first stopped with a 30 frame fade, and the track number is remembered. |
| `DsSoundPlayer::stopBgm` | `0x02055070` | Stops the music on one slot with the given fade time (only if the player is on). |
| `DsSoundPlayer::stopAll` | `0x02055088` | Stops everything on one music slot with the given fade time (only if the player is on). |
| `DsSoundPlayer::isBgmPlaying` | `0x020550a0` | Tells whether the given music slot is playing. |
| `DsSoundPlayer::isStopped` | `0x020550b0` | Tells whether the given music slot has stopped. |
| `DsSoundPlayer::setPause` | `0x020550c0` | Pauses or resumes the given music slot. |
| `DsSoundPlayer::setBgmVolumeSys` | `0x020550d4` | Stores the system level music volume and re-applies the music volume. |
| `DsSoundPlayer::setBgmVolume` | `0x020550e4` | Stores the game's music volume and re-applies it. |
| `DsSoundPlayer::getBgmVolume` | `0x020550f4` | Returns the stored music volume. |
| `DsSoundPlayer::setSeVolumeSys` | `0x020550fc` | Stores the system level sound effect volume and re-applies the effect volume. |
| `DsSoundPlayer::applyBgmVolume` | `0x0205510c` | Works out the real music volume (system level times game level, scaled to 127) and sets it on all three music slots. |
| `DsSoundPlayer::applySeVolume` | `0x0205513c` | Recomputes the volume of all 8 sound effect channels from the system volume and the effect volume setting, so a volume change takes effect on effects already playing. |
| `DsSoundPlayer::applySeVolumeIndex` | `0x0205516c` | Same as the all-channels volume update, but for a single sound effect channel. |
| `DsSoundPlayer::playSe` | `0x02055194` | Plays a sound effect on the first free one of the 8 effect channels and sets that channel's volume. Returns the channel used, or -1 when sound is disabled. |
| `DsSoundPlayer::stopSeIndex` | `0x020551f0` | Stops the sound effect on one chosen channel, with a fade-out time, if sound is enabled. |
| `DsSoundPlayer::stopSe` | `0x02055208` | Stops every channel that is currently playing the given sound effect, with a fade-out time. |
| `DsSoundPlayer::stopAllSe` | `0x0205523c` | Stops all 8 sound effect channels at once, with a fade-out time. |
| `DsSoundPlayer::playStream` | `0x02055260` | Starts a streamed sound (a long sample read from the cartridge as it plays) when sound is enabled. |
| `DsSoundPlayer::stopStream` | `0x02055270` | Stops the streamed sound when sound is enabled. |
| `DsSoundPlayer::isStreamPlaying` | `0x02055280` | Tells whether the streamed sound is still playing. |
| `DsSoundPlayer::update` | `0x0205528c` | Run every frame to tidy the effect channels: a channel that just started is marked as running, and one whose sound has ended is released so it can be reused. |
| `__sinit_0208c960` | `0x0208c960` | Compiler-generated start-up function that seems to run the constructors of this file's global sound player object when the program boots. |

### `src/main/sound/SoundSystem.cpp`

| Function | Address | What it does |
|---|---|---|
| `SoundSeqHandle::SoundSeqHandle` | `0x0204fdc4` | Builds a sound channel handle with full volume and no sound effect or music assigned. |
| `SoundSeqHandle::~SoundSeqHandle` | `0x0204fddc` | Empty destructor for the sound channel handle (nothing to clean up). |
| `SoundSeqHandle::setup` | `0x0204fde0` | Prepares a sound channel handle for use: resets its pause state and initialises its two underlying sound players. |
| `SoundSeqHandle::play` | `0x0204fdfc` | Starts a music track on this channel. It uses a second player when the music is a temporary interruption, and resumes or restarts the track as needed before applying the volume. |
| `SoundSeqHandle::stop` | `0x0204feac` | Stops the music on the current player with a fade-out time and marks it as not playing. |
| `SoundSeqHandle::isPlaying` | `0x0204fed0` | Tells whether music is still playing on either of the two players (only the second one while paused). |
| `SoundSeqHandle::isStopped` | `0x0204ff08` | Tells whether the music has completely stopped on both players. |
| `SoundSeqHandle::setPause` | `0x0204ff40` | Pauses or resumes the music on the current player. |
| `SoundSeqHandle::isPause` | `0x0204ff50` | Returns whether the music is currently paused. |
| `SoundSeqHandle::stopAll` | `0x0204ff54` | Stops both music players immediately and resets the handle to its idle state. |
| `SoundSeqHandle::playSe` | `0x0204ff74` | Plays a sound effect on this handle. A few specific effects get special settings (their own player slot, priority and left or right balance); every other effect plays with the default settings. Remembers which effect it is playing. |
| `SoundSeqHandle::isSe` | `0x020500c4` | Tells whether this handle is playing the given sound effect. |
| `SoundSeqHandle::stopSe` | `0x020500dc` | Stops this handle's sound effect with a fade-out and forgets which effect it was. |
| `SoundSeqHandle::isSeActive` | `0x020500f8` | Tells whether this handle's sound effect is still sounding, counting one that has only just been started. |
| `SoundSeqHandle::setVolume` | `0x0205011c` | Stores this handle's own volume and applies it to the current player. |
| `SoundSeqHandle::applyVolume` | `0x0205012c` | Applies the system volume scaled by this handle's own volume to the current player. |
| `DsSoundSystem::DsSoundSystem` | `0x0205014c` | Builds the sound system object with its extra field cleared. |
| `DsSoundSystem::~DsSoundSystem` | `0x02050158` | Empty destructor for the sound system object. |
| `DsSoundSystem::setup` | `0x0205015c` | Sets up the sound system: remembers the sound archive file and the memory block given, splits that memory into three heaps (music data, a small one for temporary music, and one for wave samples), and then loads the sound data. |
| `DsSoundSystem::load` | `0x020501c0` | Loads the sound archive into the first heap and initialises the sound engine: clears the three heaps, optionally starts the streaming support, and sets how many tracks each player type may use, with a few players given fixed channel masks. |
| `DsSoundSystem::unkfunc_020866d8` | `0x0205027c` | Thin wrapper that calls one sound engine routine (seems to be a stop or reset call); callers not identified. |
| `DsSoundSystem::loadBgm` | `0x02050284` | Loads the data for a music track (its sequence, instrument bank and wave samples) into the right heap. Saves heap positions on first use so earlier music can be unloaded, keeps a special range of tracks in a separate heap, and with the flag set loads an interrupting track whose predecessor can be restored afterwards. |
| `DsSoundSystem::unkfunc_02086720` | `0x020503f4` | Loads two pieces of sound data, by the two numbers given, into the first heap; callers not identified. |
| `DsSoundSystem::loadSeq` | `0x0205040c` | Loads the sequence (the notes) of a music track into the given heap. |
| `DsSoundSystem::loadBank` | `0x02050418` | Loads the instrument bank of a music track into the given heap. |
| `DsSoundSystem::loadWave` | `0x02050424` | Loads the wave samples (the recorded instrument sounds) of a music track into the given heap. |
| `SoundStreamHandle::SoundStreamHandle` | `0x02050430` | Builds a streamed sound handle (nothing to set up yet). |
| `SoundStreamHandle::~SoundStreamHandle` | `0x02050434` | Empty destructor for the streamed sound handle. |
| `SoundStreamHandle::setup` | `0x02050438` | Prepares the streamed sound handle for use by initialising the underlying stream player. |
| `SoundStreamHandle::play` | `0x02050440` | Starts a streamed sound and sets its starting volume. |
| `SoundStreamHandle::stop` | `0x0205045c` | Stops the streamed sound. |
| `SoundStreamHandle::isPlaying` | `0x02050464` | Tells whether the streamed sound is playing, as 1 or 0. |
| `__sinit_0208c6fc` | `0x0208c6fc` | Compiler-generated start-up function that seems to run the constructors of this file's global sound objects when the program boots. |
