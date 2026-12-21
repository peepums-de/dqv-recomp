# ov001: Towns and dungeons: src/ov001/data

[Back to the modules](../README.md)

### `src/ov001/data/BackColorData.cpp`

| Function | Address | What it does |
|---|---|---|
| `BackColorData::load` | `0x0214e254` | Loads the table of background colours for towns: picks which copy of the data file to use, reads its header, and reads the first page into a fixed buffer. |
| `BackColorData::unload` | `0x0214e2b8` | Nothing to release when the background colour table is unloaded. |

### `src/ov001/data/BoobyTrapData.cpp`

| Function | Address | What it does |
|---|---|---|
| `BoobyTrapData::load` | `0x0214ea44` | Loads the table of booby traps (hidden floor traps): picks the copy of the data file to use, reads its header, and reads the first page into a fixed buffer. |
| `BoobyTrapData::unload` | `0x0214eaa4` | Nothing to release when the booby trap table is unloaded. |

### `src/ov001/data/ColorCorrectData.cpp`

| Function | Address | What it does |
|---|---|---|
| `ColorCorrectData::load` | `0x0214e320` | Loads the colour correction table (tints applied to the town view): picks the data file copy and reads its header; pages are read later on demand. |
| `ColorCorrectData::unload` | `0x0214e370` | Nothing to release when the colour correction table is unloaded. |

### `src/ov001/data/FogData.cpp`

| Function | Address | What it does |
|---|---|---|
| `FogData::load` | `0x0214e2bc` | Loads the fog table for towns: picks the data file copy to use, reads its header, and reads the first page into a fixed buffer. |
| `FogData::unload` | `0x0214e31c` | Nothing to release when the fog table is unloaded. |

### `src/ov001/data/FurnitureData.cpp`

| Function | Address | What it does |
|---|---|---|
| `FurnitureData::load` | `0x0214e3e4` | Loads the furniture table (the objects placed in rooms): picks the data file copy and reads its header; pages are read later on demand. |
| `FurnitureData::unload` | `0x0214e430` | Nothing to release when the furniture table is unloaded. |

### `src/ov001/data/FurnitureParamData.cpp`

| Function | Address | What it does |
|---|---|---|
| `FurnitureParamData::load` | `0x0214e434` | Loads the furniture settings table: picks the data file copy, reads its header, and reads the first page into a fixed buffer. |
| `FurnitureParamData::unload` | `0x0214e498` | Nothing to release when the furniture settings table is unloaded. |

### `src/ov001/data/MapCameraData.cpp`

| Function | Address | What it does |
|---|---|---|
| `MapCameraData::load` | `0x0214e1ec` | Loads the map camera table (how the camera is placed in each map): picks the data file copy, reads its header, and reads the first page into a fixed buffer. |
| `MapCameraData::unload` | `0x0214e250` | Nothing to release when the map camera table is unloaded. |

### `src/ov001/data/MirrorMessageData.cpp`

| Function | Address | What it does |
|---|---|---|
| `MirrorMessageData::load` | `0x0214e49c` | Loads the mirror message table (what a mirror shows or says, seems to be): picks the data file copy and reads its header; pages are read later on demand. |
| `MirrorMessageData::unload` | `0x0214e4e8` | Nothing to release when the mirror message table is unloaded. |

### `src/ov001/data/TruckRailData.cpp`

| Function | Address | What it does |
|---|---|---|
| `TruckRailData::load` | `0x0214e374` | Loads the rail data table (seems to be for the truck rails): picks the data file copy, reads the header, allocates a buffer and reads the first page into it. |
| `TruckRailData::unload` | `0x0214e3cc` | Frees the buffer that the rail data table was loaded into. |
