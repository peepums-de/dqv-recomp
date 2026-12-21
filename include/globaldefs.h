#pragma once
#ifdef __MWERKS__
#define AT_ADDRESS(xyz) : (xyz)
#define INIT __declspec(init)
#define EXPORT __declspec(export)
#define WEAK __declspec(weak)
#define ASM asm
#define ARM _Pragma("thumb off")
#define THUMB _Pragma("thumb on")
#else
#define AT_ADDRESS(xyz)
#define INIT
#define EXPORT
#define WEAK
#define ASM
#define ARM 
#define THUMB
#endif

#ifndef PC_HOOKABLE  // (the PC build: a function its host hooks stays a call, pc/include/pc_prefix.h)
#define PC_HOOKABLE
#endif

#define NULL 0 // appeases vs code

#ifdef __cplusplus
inline void operator delete(void*) {}
inline void operator delete[](void*) {}
#endif