#ifndef GFX_CTRL_HPP
#define GFX_CTRL_HPP

#include "global.h"

#include "hardware.hpp"

class AbstCtrl
{
public:
    // vtable
    /* 04 */ ScreenState * unk_04;
    u8 unk_08;
    STRUCT_PAD(0x09, 0x0C);

    virtual s32 vfunc_00(void);
    virtual s32 vfunc_04(void);
    virtual u16 * vfunc_08(void);
    virtual void vfunc_0c(u32, u32, u32, u32);
    virtual void vfunc_10(s32, s32, s32, s32, u8);

    void _0206ee78(void * src, s32 offset, s32 size);
    void _0206eeb0(u32 src, u32 offset);
    void _0206eee0(u32 value, u32 offset, u32 size);
    void _0206ef14(u32 src, u32 srcOffset, u32 dstOffset, u32 size);
    u32 _0206ef60(s32 block);
    void _0206fc44(s32 mode);
};

class BGCtrl : public AbstCtrl
{
public:
    struct BgCnt * unk_0c;
    s16 unk_10;
    u8 unk_12;
    s16 unk_14;
    s16 unk_16;

    inline void SetScroll(s32 x, s32 y)
    {
        s32 value = x;

        if (this->unk_12 != 0)
        {
            value = this->unk_16 - x;
        }
        this->unk_04->dispIo->unk_38[this->unk_10] = value;
        this->unk_04->dispIo->unk_40[this->unk_10] = y;
    }

    virtual s32 vfunc_00(void); // func_02008a28
    virtual s32 vfunc_04(void); // func_02008a3c
    virtual u16 * vfunc_08(void); // func_020069f4
    virtual void vfunc_0c(u32, u32, u32, u32);
    virtual void vfunc_10(s32, s32, s32, s32, u8);
};

class ObjCtrl : public AbstCtrl
{
public:
    s32 unk_0c;

    virtual s32 vfunc_00(void); // func_02004830
    virtual s32 vfunc_04(void); // func_0207020c
    virtual u16 * vfunc_08(void); // func_020069ec
    virtual void vfunc_0c(u32, u32, u32, u32);
    virtual void vfunc_10(s32, s32, s32, s32, u8);
};

class GfxEngine
{
public:
    /* 00 */ ScreenState * pScreenSt;
    /* 04 */ DispIo * pDispIo;
    /* 08 */ BGCtrl bgCtrl[4];
    /* 68 */ ObjCtrl objCtrl;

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

    inline void SetBlendCoeffs(s32 a)
    {
        this->pScreenSt->dispIo->blend_coeff_a = a;
        this->pScreenSt->dispIo->blend_coeff_b = 16 - a;
    }

    inline void SetBlendCoeffs(s32 a, s32 b)
    {
        this->pScreenSt->dispIo->blend_coeff_a = a;
        this->pScreenSt->dispIo->blend_coeff_b = b;
    }
};

// extern ??? _ZTS7ObjCtrl
// extern ??? _ZTI7ObjCtrl
// extern ??? _ZTV6BGCtrl
// extern ??? _ZTV7ObjCtrl
// extern ??? gGfxEngineA
// extern ??? gGfxEngineB

EC GfxEngine * GetGfxEngineA(void);
EC GfxEngine * GetGfxEngineB(void);
EC void func_0206ecbc(void);
// EC ??? _ZN8AbstCtrl9_0206ee78EPvll
// EC ??? _ZN8AbstCtrl9_0206eeb0Emm
// EC ??? _ZN8AbstCtrl9_0206eee0Emmm
// EC ??? _ZN8AbstCtrl9_0206ef14Emmmm
// EC ??? _ZN8AbstCtrl9_0206ef60El
EC void func_0206ef9c(struct AbstCtrl *, s32, s32, s32, s32, s32);
EC void func_0206f0fc(struct AbstCtrl *, s32, s32, s32, s32);
EC void func_0206f218(struct AbstCtrl *, s32, s32, s32, s32);
EC void func_0206f33c(struct AbstCtrl *, s32, s32, s32, s32);
EC void func_0206f470(struct BGCtrl *, BOOL);
EC void func_0206f4a0(struct BGCtrl *, s32);
EC void func_0206f4e0(struct BGCtrl *, u8);
EC void func_0206f580(struct AbstCtrl *, s32);
EC void func_0206f5d0(struct AbstCtrl *, u16 *, s32, s32, s32, s32, s32);
EC void func_0206f718(struct AbstCtrl *, u16 *, s32, s32, s32, s32, s32);
EC void func_0206f7cc(struct BGCtrl *, s32, s32, s32, s32, u16);
EC void func_0206f8a0(struct AbstCtrl *, s32, s32, s32, s32, u16);
EC s32 func_0206f97c(struct BGCtrl *);
// EC ??? _ZN6BGCtrl8vfunc_0cEmmmm
// EC ??? _ZN6BGCtrl8vfunc_10Ellllh
EC void func_0206fafc(struct AbstCtrl *, s32, s32, s32, s32, s32, s32, s32);
// EC ??? _ZN8AbstCtrl9_0206fc44El
// EC ??? _ZN7ObjCtrl8vfunc_0cEmmmm
// EC ??? _ZN7ObjCtrl8vfunc_10Ellllh
EC void func_0206fe18(struct AbstCtrl *, s32);
EC void func_0206fe20(struct AbstCtrl *, s32, s32);
EC void func_0206fe48(struct AbstCtrl *, s32);
EC void SetDispEnable_Maybe(GfxEngine *, s32, s32, s32, s32, s32); // SetDispEnable
EC void SetBgPriority_Maybe(GfxEngine *, s32, s32, s32, s32); // SetBgPriority
EC void SetBldTargetA_Maybe(GfxEngine *, s32, s32, s32, s32, s32, s32); // SetBldTargetA
EC void SetBldTargetB_Maybe(GfxEngine *, s32, s32, s32, s32, s32, s32); // SetBldTargetB
EC void func_02070148(GfxEngine *, s32);
// EC ??? _ZN7ObjCtrl8vfunc_04Ev
// EC ??? __sinit_gfx_ctrl.cpp

#endif // GFX_CTRL_HPP
