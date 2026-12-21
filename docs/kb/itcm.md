# itcm: Fast memory (ITCM)

[Back to the modules](README.md)

A few library routines that the DS copies into its small, fast instruction memory at start-up: copy and fill loops and interrupt handling from Nintendo's SDK. No game code.

## Library files

Nintendo's NitroSDK and NitroSystem and the Metrowerks runtime, rebuilt from source; their functions are the libraries' own and are not described here.

- `libs/NitroSDK/src/mi/mi_dma_itcm.c` (4 functions)
- `libs/NitroSDK/src/os/os_irqhandler.c` (2 functions)
