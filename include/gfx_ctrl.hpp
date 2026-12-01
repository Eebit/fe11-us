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

struct UnkStruct_02197798
{
    ScreenState * unk_00;
    DispIo * unk_04;
    BGCtrl unk_08[4];
    ObjCtrl unk_68;

    inline void SetWinEnable(s32 win0, s32 win1, s32 objWin)
    {
        this->unk_04->dispcnt.win0_on = win0;
        this->unk_04->dispcnt.win1_on = win1;
        this->unk_04->dispcnt.objWin_on = objWin;
    }

    void SetBlendEffect(s32 effect)
    {
        DispIo * disp = this->unk_00->dispIo;
        disp->bldcnt.effect = effect;
    }

    void SetBlendCoeffs(s32 a)
    {
        this->unk_00->dispIo->blend_coeff_a = a;
        this->unk_00->dispIo->blend_coeff_b = 16 - a;
    }

    inline void SetBlendCoeffs(s32 a, s32 b)
    {
        this->unk_00->dispIo->blend_coeff_a = a;
        this->unk_00->dispIo->blend_coeff_b = b;
    }
};

// extern ??? _ZTS7ObjCtrl
// extern ??? _ZTI7ObjCtrl
// extern ??? _ZTV6BGCtrl
// extern ??? _ZTV7ObjCtrl
// extern ??? gfxEngineA
// extern ??? gfxEngineB

EC struct UnkStruct_02197798 * func_0206eca4(void);
EC struct UnkStruct_02197798 * func_0206ecb0(void);
EC void func_0206ecbc(void);
EC void func_0206ee78(struct AbstCtrl *, void *, s32, s32);
EC void func_0206eeb0(struct AbstCtrl *, u32, u32);
EC void func_0206eee0(struct AbstCtrl *, s32, s32, s32);
EC void func_0206ef14(struct AbstCtrl *, u32, u32, u32, u32);
EC u32 func_0206ef60(struct AbstCtrl *, s32);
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
EC void func_0206fc44(struct AbstCtrl *, s32);
// EC ??? _ZN7ObjCtrl8vfunc_0cEmmmm
// EC ??? _ZN7ObjCtrl8vfunc_10Ellllh
EC void func_0206fe18(struct AbstCtrl *, s32);
EC void func_0206fe20(struct AbstCtrl *, s32, s32);
EC void func_0206fe48(struct AbstCtrl *, s32);
EC void SetDispEnable_Maybe(struct UnkStruct_02197798 *, s32, s32, s32, s32, s32); // SetDispEnable
EC void SetBgPriority_Maybe(struct UnkStruct_02197798 *, s32, s32, s32, s32); // SetBgPriority
EC void SetBldTargetA_Maybe(struct UnkStruct_02197798 *, s32, s32, s32, s32, s32, s32); // SetBldTargetA
EC void SetBldTargetB_Maybe(struct UnkStruct_02197798 *, s32, s32, s32, s32, s32, s32); // SetBldTargetB
EC void func_02070148(struct UnkStruct_02197798 *, s32);
// EC ??? _ZN7ObjCtrl8vfunc_04Ev
// EC ??? __sinit_gfx_ctrl.cpp

#endif // GFX_CTRL_HPP
