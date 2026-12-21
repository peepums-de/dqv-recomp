# main: The main program: not-decompiled

[Back to the modules](../README.md)

### `(not decompiled yet)`

| Function | Address | What it does |
|---|---|---|
| `func_020082b8` | `0x020082b8` | Cache helper used by the code protection routines after a protected block of code is changed: with a non-zero argument it flushes the data cache and turns the instruction cache off, with zero it turns the instruction cache back on and flushes the data cache. |
| `func_020082dc` | `0x020082dc` | Part of the game's code protection: unlocks a block of program code in place. It builds a 16 byte key from the marker word stored just before the block, finds how long the block is (up to the next copy of that marker), decrypts it, then syncs the caches so the unlocked code can run. |
| `func_0200834c` | `0x0200834c` | Part of the game's code protection: locks a block of program code again after it has run. It finds the block between its marker words, encrypts it in place with the same key scheme, then syncs the caches. |
| `func_020083dc` | `0x020083dc` | Sets up a stream cipher (an RC4 style scrambler) from a key: fills a 256 byte table with 0 to 255, then shuffles it using the key bytes, repeating the key if it is short. Used by the code protection routines. |
| `func_02008450` | `0x02008450` | Gives the next byte of the cipher's scrambling stream: advances the two positions, swaps two entries of the 256 byte table, and returns the table value picked. Used by the code protection routines. |
| `func_0200849c` | `0x0200849c` | Fills a 256 byte table where each entry is its own index with the lowest bit flipped, and returns 0. It is the lookup table the code protection uses for the third byte of every four. |
| `func_020084c0` | `0x020084c0` | The core of the code protection cipher: processes a block four bytes at a time, scrambling the first two bytes with the cipher stream, swapping the third through a lookup table and leaving the fourth as is. Refuses (returns -1) if the length is not a multiple of 4, otherwise returns 0. |
| `func_0200855c` | `0x0200855c` | A tiny jump stub that goes straight to the block cipher routine at 0x020084c0. |
| `func_02008568` | `0x02008568` | Locks a block of code: sets up the cipher from a 16 byte key and then runs the block cipher over the data. Returns 0 on success and -1 on failure. |
| `func_020085c0` | `0x020085c0` | Unlocks a block of code: sets up the cipher from a 16 byte key and then runs the block cipher over the data (through the jump stub). Returns 0 on success and -1 on failure. |
| `func_02008618` | `0x02008618` | An empty function that does nothing; the start-up code calls it once just before the static initializers run. |
| `LZDataObject::~LZDataObject` | `0x020555c4` | Destructor of LZDataObject (a loaded game data file wrapper): it only runs the cleanup of the plain data object it is built on. |
