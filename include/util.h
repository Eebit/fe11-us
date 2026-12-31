#ifndef UTIL_H
#define UTIL_H

#include "global.h"

EC s32 IntSys_Div(s32, s32);
EC s32 IntSys_Mod(s32, s32);
EC void func_020208b0(s32, s32, s32 *, s32 *);
EC u16 IntSys_Sqrt(u32);
EC s32 Interpolate(s32, s32, s32, s32, s32);
EC void Decompress(void const *, void *);

#endif // UTIL_H
