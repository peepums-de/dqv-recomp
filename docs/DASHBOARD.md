# Progress dashboard

`tools/dashboard/` is a live progress page served from your own machine. It
needs only Python (no packages). It reads the repository on disk; nothing is
uploaded anywhere.

Start it with `tools/dashboard/start.cmd` (Windows: starts the server and
opens the page) or:

    python tools/dashboard/server.py [--port 8765] [--host 0.0.0.0]

then open the local address it prints. With `--host 0.0.0.0`, other devices
on the same network can open it at this machine's address.

What it shows, refreshed every 5 seconds:

- **Overall:** the share of the game's ARM9 code decompiled, counted as
  `tools/progress.py` counts it: the `.text` and `.init` of the `src/` files
  in the delinks less the functions still parked as asm, plus the libraries
  built from source, against all code less Nintendo's encrypted parts
  (`EXCLUDED` in `server.py`: the secure area's filler and DS Protect; the
  README's Progress section says why). Also the functions matched, parked and left.
- **Sessions:** every git worktree of the repository (but the main checkout)
  on a branch other than `master` is a work session. Each gets a card:
  - a bar for its lane (the modules its branch works on), filled with what
    master already has plus what the branch added (in gold);
  - a block a function, in address order, that turns gold when the function
    matches on the branch (a ring marks the ones since the last look);
  - whether it is editing files, and its commits.

  Branches already merged into master are listed as archived. The lanes
  (branch name to modules and a label) are set in `LANES` at the top of
  `server.py`; a branch named like an overlay (`ov005`) works on that one.
- **Modules:** main, ITCM and every overlay with code, each with its bar.
  A module opens to its source files (size, functions, parked asm) and a
  searchable table of its functions: name, address, size, status (matched,
  still asm in a C file, library, not decompiled) and file.

How it decides a function's status: the function list is the module's
`symbols.txt` (each function's address and size); a function inside a
`src/` file's code range in `delinks.txt` is matched, unless that file still
defines it as an `asm` function (parked); inside a `libs/` file it is a
library function; anywhere else it is not decompiled yet. Results are
cached until those files change.

## A still picture

`python tools/dashboard/badge.py` writes the dashboard's overall bar as a
still picture, `docs/progress.svg` (not kept in git: make it when you want
one). It counts the checkout it runs in, writes the date it was made, and
follows the viewer's light or dark colours.
