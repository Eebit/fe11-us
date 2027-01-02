#ifndef GFX_CTRL_HPP
#define GFX_CTRL_HPP

#include "global.h"

#include "hardware.hpp"

struct UnkStruct_027e12f4
{
    /* 000 */ STRUCT_PAD(0x000, 0x200);
    /* 200 */ u16 unk_200[0x100];
};

class AbstCtrl
{
public:
    /* 00 */ // vtable
    /* 04 */ ScreenState * pScreenSt;
    /* 08 */ u8 unk_08;
    /* 09 */ STRUCT_PAD(0x09, 0x0C);

    /* 00 */ virtual u8 * GetVramAddr(void);
    /* 04 */ virtual u32 vfunc_04(void);
    /* 08 */ virtual u16 * GetTilemapAddr(void);
    /* 0C */ virtual void vfunc_0c(u32, u32, u32, u32);
    /* 10 */ virtual void vfunc_10(s32, s32, s32, s32, u8);

    void _0206ee78(void * src, s32 offset, s32 size);
    void _0206eeb0(u32 src, u32 offset);
    void _0206eee0(u32 value, u32 offset, u32 size);
    void _0206ef14(u32 src, u32 srcOffset, u32 dstOffset, u32 size);
    u32 _0206ef60(s32 block);
    void SetObjVramMode(s32 mode);
};

class BGCtrl : public AbstCtrl
{
public:
    /* 0C */ struct BgCnt * unk_0c;
    /* 10 */ s16 unk_10;
    /* 12 */ u8 hFlip;
    /* 14 */ s16 maxTileX;
    /* 16 */ s16 unk_16;

    inline void SetScroll(s32 x, s32 y)
    {
        s32 value = x;

        if (this->hFlip != 0)
        {
            value = this->unk_16 - x;
        }
        this->pScreenSt->dispIo->unk_38[this->unk_10] = value;
        this->pScreenSt->dispIo->unk_40[this->unk_10] = y;
    }

    /* 00 */ inline virtual u8 * GetVramAddr(void)
    {
        return this->pScreenSt->bgTiles[this->unk_10];
    }

    /* 04 */ inline virtual u32 vfunc_04(void)
    {
        return (u32)this->pScreenSt->unk_30;
    }

    /* 08 */ inline virtual u16 * GetTilemapAddr(void)
    {
        return this->pScreenSt->tilemap[this->unk_10];
    }

    /* 0C */ virtual void vfunc_0c(u32, u32, u32, u32);
    /* 10 */ virtual void vfunc_10(s32, s32, s32, s32, u8);

    void _0206ef9c(s32 screenSize, s32 colorMode, s32 screenBase, s32 charBase, s32 overflowMode);
    void _0206f0fc(s32 screenSize, s32 colorMode, s32 screenBase, s32 charBase);
    void _0206f218(s32 screenSize, s32 unused, s32 screenBase, s32 charBase);
    void _0206f33c(s32 screenSize, s32 overflowMode, s32 screenBase, s32 charBase);
    void _0206f470(s32 colorMode);
    void _0206f4a0(s32 block);
    void SetBgEnable(u8 enable);
    void _0206f580(s32 value);
    void _0206f5d0(u16 * src, s32 x, s32 y, s32 width, s32 height, s32 tileOffset);
    void _0206f718(u16 * src, s32 x, s32 y, s32 width, s32 height, s32 tileOffset);
    void _0206f7cc(s32 x, s32 y, s32 width, s32 height, u16 tile);
    void _0206f8a0(s32 x, s32 y, s32 width, s32 height, u16 tile);
    s32 _0206f97c(void);
    void _0206fafc(s32 centerX, s32 centerY, s32 x, s32 y, s32 scaleX, s32 scaleY, s32 angle);
};

class ObjCtrl : public AbstCtrl
{
public:
    /* 0C */ s32 unk_0c;

    /* 00 */ inline virtual u8 * GetVramAddr(void)
    {
        return (u8 *)this->pScreenSt->objVram;
    }

    /* 04 */ inline virtual u32 vfunc_04(void)
    {
        UnkStruct_027e12f4 * buffer = static_cast<UnkStruct_027e12f4 *>(this->pScreenSt->unk_30);

        return (u32)buffer->unk_200;
    }

    /* 08 */ inline virtual u16 * GetTilemapAddr(void)
    {
        return NULL;
    }

    /* 0C */ virtual void vfunc_0c(u32, u32, u32, u32);
    /* 10 */ virtual void vfunc_10(s32, s32, s32, s32, u8);

    void _0206fe18(s32 value);
    void _0206fe20(void * src, s32 size);
    void _0206fe48(s32 size);
};

class GfxEngine
{
public:
    /* 00 */ ScreenState * pScreenSt;
    /* 04 */ DispIo * pDispIo;
    /* 08 */ BGCtrl bgCtrl[BG_COUNT];
    /* 68 */ ObjCtrl objCtrl;

    inline void Init(ScreenState * screenSt)
    {
        s32 i;

        this->pScreenSt = screenSt;
        this->pDispIo = this->pScreenSt->dispIo;

        for (i = 0; i < BG_COUNT; i++)
        {
            this->bgCtrl[i].pScreenSt = this->pScreenSt;
            this->bgCtrl[i].unk_08 = IsAddressInVramRange(this->bgCtrl[i].pScreenSt->objVram);
            this->bgCtrl[i].unk_10 = i;
            this->bgCtrl[i].unk_0c = &this->bgCtrl[i].pScreenSt->dispIo->bgcnt[i];
        }

        this->objCtrl.pScreenSt = this->pScreenSt;
        this->objCtrl.unk_08 = IsAddressInVramRange(this->objCtrl.pScreenSt->objVram);

        return;
    }

    inline void SetWinEnable(s32 win0, s32 win1, s32 objWin)
    {
        this->pDispIo->dispcnt.win0_on = win0;
        this->pDispIo->dispcnt.win1_on = win1;
        this->pDispIo->dispcnt.objWin_on = objWin;
    }

    inline void SetBlendEffect(s32 effect)
    {
        DispIo * disp = this->pScreenSt->dispIo;
        disp->bldcnt.effect = effect;
    }

    inline void SetBlendCoeffs(s32 a, s32 b)
    {
        this->pScreenSt->dispIo->blend_coeff_a = a;
        this->pScreenSt->dispIo->blend_coeff_b = b;
    }

    void _02006398(s32, s32, ProcPtr);
    void SetDispEnable(s32 bg0, s32 bg1, s32 bg2, s32 bg3, s32 obj);
    void SetBgPriority(s32 bg0, s32 bg1, s32 bg2, s32 bg3);
    void SetBldTargetA(s32 bg0, s32 bg1, s32 bg2, s32 bg3, s32 obj, s32 bd);
    void SetBldTargetB(s32 bg0, s32 bg1, s32 bg2, s32 bg3, s32 obj, s32 bd);
    void SetBrightness(s32 brightness);
};

// extern ??? _ZTS7ObjCtrl
// extern ??? _ZTI7ObjCtrl
// extern ??? _ZTV6BGCtrl
// extern ??? _ZTV7ObjCtrl
extern BGCtrl * gBg2Ctrl_EngineB;
extern ObjCtrl * gObjCtrl_EngineA;
extern BGCtrl * gBg0Ctrl_EngineB;
extern BGCtrl * gBg1Ctrl_EngineB;
extern BGCtrl * gBg3Ctrl_EngineA;
extern BGCtrl * gBg1Ctrl_EngineA;
extern BGCtrl * gBg0Ctrl_EngineA;
extern BGCtrl * gBg2Ctrl_EngineA;
extern ObjCtrl * gObjCtrl_EngineB;
extern BGCtrl * gBg3Ctrl_EngineB;
// extern ??? gGfxEngineA
// extern ??? gGfxEngineB

EC GfxEngine * GetGfxEngineA(void);
EC GfxEngine * GetGfxEngineB(void);
EC void InitGfxEngines(void);
// EC ??? _ZN8AbstCtrl9_0206ee78EPvll
// EC ??? _ZN8AbstCtrl9_0206eeb0Emm
// EC ??? _ZN8AbstCtrl9_0206eee0Emmm
// EC ??? _ZN8AbstCtrl9_0206ef14Emmmm
// EC ??? _ZN8AbstCtrl9_0206ef60El
// EC ??? _ZN6BGCtrl9_0206ef9cElllll
// EC ??? _ZN6BGCtrl9_0206f0fcEllll
// EC ??? _ZN6BGCtrl9_0206f218Ellll
// EC ??? _ZN6BGCtrl9_0206f33cEllll
// EC ??? _ZN6BGCtrl9_0206f470El
// EC ??? _ZN6BGCtrl9_0206f4a0El
// EC ??? _ZN6BGCtrl11SetBgEnableEh
// EC ??? _ZN6BGCtrl9_0206f580El
// EC ??? _ZN6BGCtrl9_0206f5d0EPtlllll
// EC ??? _ZN6BGCtrl9_0206f718EPtlllll
// EC ??? _ZN6BGCtrl9_0206f7ccEllllt
// EC ??? _ZN6BGCtrl9_0206f8a0Ellllt
// EC ??? _ZN6BGCtrl9_0206f97cEv
// EC ??? _ZN6BGCtrl8vfunc_0cEmmmm
// EC ??? _ZN6BGCtrl8vfunc_10Ellllh
// EC ??? _ZN6BGCtrl9_0206fafcElllllll
// EC ??? _ZN8AbstCtrl14SetObjVramModeEl
// EC ??? _ZN7ObjCtrl8vfunc_0cEmmmm
// EC ??? _ZN7ObjCtrl8vfunc_10Ellllh
// EC ??? _ZN7ObjCtrl9_0206fe18El
// EC ??? _ZN7ObjCtrl9_0206fe20EPvl
// EC ??? _ZN7ObjCtrl9_0206fe48El
// EC ??? _ZN9GfxEngine13SetDispEnableElllll
// EC ??? _ZN9GfxEngine13SetBgPriorityEllll
// EC ??? _ZN9GfxEngine13SetBldTargetAEllllll
// EC ??? _ZN9GfxEngine13SetBldTargetBEllllll
// EC ??? _ZN9GfxEngine13SetBrightnessEl
// EC ??? _ZN7ObjCtrl8vfunc_04Ev
// EC ??? __sinit_gfx_ctrl.cpp

#endif // GFX_CTRL_HPP
