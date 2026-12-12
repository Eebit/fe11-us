#ifndef OPTIONS_HPP
#define OPTIONS_HPP

#include "global.h"

#include "save.hpp"

struct UnkStruct_Func_02025588
{
    /* 00 */ u8 unk_00;
    /* 01 */ STRUCT_PAD(0x01, 0x04);
    /* 04 */ s32 unk_04;
    /* 08 */ u8 unk_08;
    /* 09 */ u8 unk_09;
    /* 0A */ u16 unk_0a;
    /* 0C */ u8 unk_0c;
    /* 0D */ u8 unk_0d;
    /* 0E */ u8 unk_0e;
};

EC void func_02024c74(void);
EC void func_02024c80(void);
EC void func_02024d28(void);
EC void func_02024d8c(void);
EC void func_02024e70(void);
EC void func_02024ed4(void);
EC void func_02024f34(void);
EC void func_02024f98(void);
EC s32 func_02025060(void);
EC void func_0202511c(void);
EC void func_0202518c(void);
EC void func_020251cc(BOOL);
EC void func_02025254(BOOL);
EC void func_02025268(s32);
EC void func_02025290(void);
EC BOOL func_020252fc(void);
EC void func_02025344(void);
EC void func_02025588(struct UnkStruct_Func_02025588 *, BOOL);
EC void func_0202563c(struct SaveBuffer *);
EC void func_020257c8(struct SaveBuffer *, s32);
EC void func_02025968(struct SaveBuffer *);
EC void func_02025ce8(struct SaveBuffer *, s32);
EC void func_02026074(struct SaveBuffer *);
EC void func_0202609c(struct SaveBuffer *);
EC void func_020260bc(struct SaveBuffer *);
EC void func_020261d0(struct SaveBuffer *, s32);
EC void func_0202631c(struct SaveBuffer *);
EC void func_02026500(struct SaveBuffer *, s32);

#endif // OPTIONS_HPP
