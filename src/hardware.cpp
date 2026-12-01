#include "global.h"

#include "hardware.hpp"
#include "heap.hpp"
#include "proc.h"
#include "unknown_data.h"
#include "unknown_funcs.h"

extern vu8 gMainLoopBlocked;
extern vu8 data_027e125c;
extern vu32 gAnimClock;
extern vu32 gElapsedFrames;

// TODO: "nds/io_reg.h"
#define REG_BG0OFS *(vu32 *)(0x04000010)
#define REG_BG1OFS *(vu32 *)(0x04000014)
#define REG_BG2OFS *(vu32 *)(0x04000018)
#define REG_BG3OFS *(vu32 *)(0x0400001C)
#define REG_EXMEM_CNT *(vu16 *)(0x04000204)
#define REG_IME *(vu16 *)(0x04000208)
#define REG_DIVCNT *((vu16 *)0x04000280)
#define REG_POWER_CNT *(vu16 *)(0x04000304)
#define REG_DISPCNT_SUB *(vu32 *)(0x04001000)
#define REG_BG0OFS_SUB *(vu32 *)(0x04001010)
#define REG_BG1OFS_SUB *(vu32 *)(0x04001014)
#define REG_BG2OFS_SUB *(vu32 *)(0x04001018)
#define REG_BG3OFS_SUB *(vu32 *)(0x0400101C)

EC u8 __DTCM_LO[];

#define DTCM_IRQ_CHECK_BITS (*(vu32 *)((u32)__DTCM_LO + 0x3FF8))

EC void func_0200f0f0(void);

extern s32 data_020dd67c;

EC void func_0200edf0(void)
{
    func_020a3e04();
    func_020a4430();
    func_020a465c();
    func_0209f654();

    data_020dd67c = -1;

    func_0209f658();
    func_0209f80c();

    REG_DISPCNT_SUB &= ~0x10000;

    func_020ab6c0();

    func_020a0480(0x1ff);
    func_020a5734(0, (void *)0x6800000, 0xa4000);

    func_020a094c();

    func_020a5734(0xc0, (void *)0x7000000, 0x400);
    func_020a5734(0, (void *)0x5000000, 0x400);

    func_020a5734(0xc0, (void *)0x7000400, 0x400);
    func_020a5734(0, (void *)0x5000400, 0x400);

    REG_EXMEM_CNT |= 0x8000;
    REG_POWER_CNT &= ~0x8000;

    func_020a4198();
    func_020a41a8();

    return;
}

EC void func_0200eecc(void)
{
    u16 ime;

    func_020a25dc(1, func_0200f0f0);
    func_020a27ac(1);

    ime = REG_IME;
    REG_IME = 1;

    func_0209f7d8(1, ime);

    return;
}

void System_Init(void)
{
    ScreenState * tmp;
    s32 i;

    gAnimClock = 0;
    gElapsedFrames = 0;
    gMainLoopBlocked = 0;
    data_027e125c = 0;

    func_0200edf0();
    func_020120f4();
    func_02012124();
    KeyState_Init();
    func_0201032c();
    InitScreenStates();
    func_0200fcdc();
    Overlay_Init();
    func_0200f350(1);

    tmp = gpActiveScreenSt;

    for (i = 0; i < 2; i++)
    {
        gpActiveScreenSt = i == 0 ? gpMainScreenSt : gpSubScreenSt;

        func_01ffa764();
        func_02010c84(NULL);
    }

    gpActiveScreenSt = tmp;

    func_02019bd4();
    Heap::Init();
    func_020115d4();
    Sound_Init();
    Proc_Init();
    func_0201bc28();
    func_0200eecc();
    func_0201f3dc();
    rtc_init();
    Random_Init();
    func_020217b4();

    tmp = gpActiveScreenSt;

    for (i = 0; i < 2; i++)
    {
        gpActiveScreenSt = (i == 0) ? gpMainScreenSt : gpSubScreenSt;

        func_0201c204();
        func_01ffa720();
    }

    gpActiveScreenSt = tmp;
}

EC void func_0200f028(void)
{
    OS_WaitVBlankIntr();
    GX_DispOn();

    REG_DISPCNT_SUB |= 0x10000;
}

EC void func_0200f04c(void)
{
    if (!gMainLoopBlocked)
        return;

    func_02070468();
    gAnimClock++;

    KeyState_Poll();
    func_02010398();
    func_02015fb4();
    func_0201079c();

    Proc_Run(5);
    Proc_Run(6);
    Proc_Run(7);
    Proc_Run(8);
    Proc_Run(9);
    Proc_Run(10);
    Proc_Run(11);
    Proc_Run(12);

    func_02019c30();
    gMainLoopBlocked = FALSE;

    func_02070480();
    OS_WaitIrq(1, 1);
}

EC void func_0200f0f0(void)
{
    ScreenState * tmp;
    u8 auStack_28[0x1C];

    func_020aa610(&auStack_28);

    data_027e125c = 1;

    tmp = gpActiveScreenSt;
    gpActiveScreenSt = gpMainScreenSt;

    if (!gMainLoopBlocked)
    {
        Proc_Run(1);
        Proc_Run(2);
    }

    Proc_Run(3);

    if (!gMainLoopBlocked)
    {
        Proc_Run(4);
        func_01ffa720();
        func_01ff9af8();
        func_01ffa794();

        gMainLoopBlocked = TRUE;
    }

    gElapsedFrames++;

    gpActiveScreenSt = tmp;
    data_027e125c = 0;

    func_020aa650(&auStack_28);

    while (REG_DIVCNT & 0x8000)
    {
    };

    DTCM_IRQ_CHECK_BITS |= 1;

    return;
}

// active overlays
u8 gActiveOverlayLut[12] = {};

// clang-format off

u8 data_020ca5cc[] =
{
    1, 1,
    2, 2,
    12, 4,
    8, 8,
    12, 12,
    12, 12,
};

// overlay table
u32 gOverlayList[] =
{
    OVERLAY_ID_0,
    OVERLAY_ID_1,
    OVERLAY_ID_2,
    OVERLAY_ID_3,
    OVERLAY_ID_4,
    OVERLAY_ID_5,
    OVERLAY_ID_6,
    OVERLAY_ID_7,
    OVERLAY_ID_8,
    OVERLAY_ID_9,
    OVERLAY_ID_A,
    OVERLAY_ID_B,
};

// clang-format on

EC void Overlay_Init(void)
{
    int i;

    for (i = 0; i < 12; i++)
    {
        gActiveOverlayLut[i] = 0;
    }

    return;
}

EC void LoadOverlay(u32 overlayId)
{
    if (gActiveOverlayLut[overlayId] != 1)
    {
        if (FS_LoadOverlay(0, gOverlayList[overlayId]) == TRUE)
        {
            gActiveOverlayLut[overlayId] = 1;
        }
    }

    return;
}

EC void UnloadOverlay(u32 overlayId)
{
    if (gActiveOverlayLut[overlayId] != 0)
    {
        if (FS_UnloadOverlay(0, gOverlayList[overlayId]) == TRUE)
        {
            gActiveOverlayLut[overlayId] = 0;
        }
    }

    return;
}

EC void func_0200f28c(u32 overlayId)
{
    s32 i;

    for (i = 0; i < 12; i++)
    {
        if ((data_020ca5cc[i] & data_020ca5cc[overlayId]) == 0)
        {
            continue;
        }

        if (!IsOverlayLoaded(i))
        {
            continue;
        }

        UnloadOverlay(i);
    }

    if (IsOverlayLoaded(overlayId))
    {
        return;
    }

    LoadOverlay(overlayId);

    return;
}

EC BOOL IsOverlayLoaded(u32 overlayId)
{
    return gActiveOverlayLut[overlayId];
}

EC void func_0200f308(void)
{
    func_0200f318();
    func_0200f338();

    return;
}

EC void func_0200f318(void)
{
    func_020a088c();
    func_020a08a0();
    func_020a08b4();
    func_020a08d8();
    func_020a08fc();
    func_020a0910();

    return;
}

void func_0200f338(void)
{
    func_020a0960();
    func_020a0974();
    func_020a0988();
    func_020a09b0();

    return;
}

EC void func_0200f350(s32 param_1)
{
    func_0200f308();
    func_0209ffe0(1);
    func_0209fa54(2);
    func_020a04a0(4);
    func_020a0548(8);
    func_0209fce4(0x10);
    func_020a01b8(0x20);

    if (param_1 != 0)
    {
        func_0209fe34(0x40);
    }
    else
    {
        func_0209ff34(0x40);
    }

    func_020a05b8(0x80);
    func_020a0638(0x100);

    return;
}

u8 data_020e4e00[0x400] = {};
u8 data_020e5200[0x400] = {};
u8 data_020e5600[0xa00] = {};
u8 data_020e6000[0xa00] = {};

extern void * data_027e12f4;
extern void * data_027e16f4;

EC void InitScreenStates(void)
{
    gpActiveScreenSt = gpMainScreenSt;

    gpMainScreenSt->dispIo = gpMainDispIo;
    gpMainScreenSt->objVram = 0x06400000; // 2D GFX Engine A OBJ VRAM
    gpMainScreenSt->unk_30 = &data_027e12f4;
    gpMainScreenSt->unk_34 = &data_020e4e00;
    gpMainScreenSt->unk_04 = &data_020e6000;
    func_020a5734(0, gpMainScreenSt->unk_30, 0x400);
    gpMainScreenSt->unk_38 = 0;
    gpMainScreenSt->unk_3a = 0;
    gpMainScreenSt->unk_42 = 0;
    gpMainScreenSt->unk_3c = 0;

    gpSubScreenSt->dispIo = gpSubDispIo;
    gpSubScreenSt->objVram = 0x06600000; // 2D GFX Engine B OBJ VRAM
    gpSubScreenSt->unk_30 = &data_027e16f4;
    gpSubScreenSt->unk_34 = &data_020e5200;
    gpSubScreenSt->unk_04 = &data_020e5600;
    func_020a5734(0, gpSubScreenSt->unk_30, 0x400);
    gpSubScreenSt->unk_38 = 0;
    gpSubScreenSt->unk_3a = 0;
    gpSubScreenSt->unk_42 = 0;
    gpSubScreenSt->unk_3c = 0;

    return;
}

EC void func_0200f4f0(s32 param_1, s32 param_2, s32 param_3, s32 param_4)
{
    func_020a3d8c(param_1, param_4);

    if (gpActiveScreenSt == gpMainScreenSt ? TRUE : FALSE)
    {
        func_020a1ca4();
        func_020a1d44(param_1, param_3 + param_2 * 0x2000, param_4);
        func_020a1db4();
    }
    else
    {
        func_020a1ef4();
        func_020a1f0c(param_1, param_3 + param_2 * 0x2000, param_4);
        func_020a1f70();
    }

    return;
}

EC void func_0200f570(s32 param_1, s32 param_2, s32 param_3, s32 param_4)
{
    func_020a3d8c(param_1, param_4);

    if (gpActiveScreenSt == gpMainScreenSt ? TRUE : FALSE)
    {
        func_020a1dfc();
        func_020a1e44(param_1, param_3 + param_2 * 0x2000, param_4);
        func_020a1eb0();
    }
    else
    {
        func_020a1fb0();
        func_020a1fc8(param_1, param_3 + param_2 * 0x2000, param_4);
        func_020a202c();
    }

    return;
}

EC BOOL IsAddressInVramRange(u32 param_1)
{
    if ((param_1 >= 0x6000000) && (param_1 < 0x6080000))
    {
        return TRUE;
    }

    if ((param_1 >= 0x6400000) && (param_1 < 0x6440000))
    {
        return TRUE;
    }

    return FALSE;
}

EC void BgAffineRotScaling(struct BgAffineSrcData *, struct BgAffineDstData *);

// clang-format off

struct BgAffineSrcData data_020ca608 =
{
    .texX = 0x80,
    .texY = 0x60,
    .scrX = 0x80,
    .scrY = 0x60,
    .sx = 0x100,
    .sy = 0x100,
    .alpha = 0,
};

// clang-format on

EC void func_0200f630(void)
{
    *(u16 *)&gpActiveScreenSt->dispIo->dispcnt = 0;
    *(u16 *)&gpActiveScreenSt->dispIo->bgcnt[0] = 0;
    *(u16 *)&gpActiveScreenSt->dispIo->bgcnt[1] = 0;
    *(u16 *)&gpActiveScreenSt->dispIo->bgcnt[2] = 0;
    *(u16 *)&gpActiveScreenSt->dispIo->bgcnt[3] = 0;

    gpActiveScreenSt->dispIo->dispcnt.unk_02_bit_0 = 0;
    gpActiveScreenSt->dispIo->dispcnt.unk_02_bit_4 = 0;

    BgAffineRotScaling(&data_020ca608, &gpActiveScreenSt->dispIo->bg2affin);
    BgAffineRotScaling(&data_020ca608, &gpActiveScreenSt->dispIo->bg3affin);

    return;
}

EC void func_0200f700(void)
{
    gpActiveScreenSt->dispIo->dispcnt.bg0_on = 0;
    gpActiveScreenSt->dispIo->dispcnt.bg1_on = 0;
    gpActiveScreenSt->dispIo->dispcnt.bg2_on = 0;
    gpActiveScreenSt->dispIo->dispcnt.bg3_on = 0;
    gpActiveScreenSt->dispIo->dispcnt.obj_on = 0;

    *(u16 *)&gpActiveScreenSt->dispIo->bgcnt[0] = 0;
    *(u16 *)&gpActiveScreenSt->dispIo->bgcnt[1] = 0;
    *(u16 *)&gpActiveScreenSt->dispIo->bgcnt[2] = 0;
    *(u16 *)&gpActiveScreenSt->dispIo->bgcnt[3] = 0;

    gpActiveScreenSt->dispIo->dispcnt.unk_02_bit_0 = 0;
    gpActiveScreenSt->dispIo->dispcnt.unk_02_bit_4 = 0;

    BgAffineRotScaling(&data_020ca608, &gpActiveScreenSt->dispIo->bg2affin);
    BgAffineRotScaling(&data_020ca608, &gpActiveScreenSt->dispIo->bg3affin);

    return;
}

EC void func_0200f864(void)
{
    gpActiveScreenSt->dispIo->unk_38[0] = 0;
    gpActiveScreenSt->dispIo->unk_40[0] = 0;

    gpActiveScreenSt->dispIo->unk_38[1] = 0;
    gpActiveScreenSt->dispIo->unk_40[1] = 0;

    gpActiveScreenSt->dispIo->unk_38[2] = 0;
    gpActiveScreenSt->dispIo->unk_40[2] = 0;

    gpActiveScreenSt->dispIo->unk_38[3] = 0;
    gpActiveScreenSt->dispIo->unk_40[3] = 0;

    return;
}

EC void InitBlendConfig(void)
{
    *(u16 *)&gpActiveScreenSt->dispIo->bldcnt = 0;

    gpActiveScreenSt->dispIo->bldcnt.effect = 0;
    gpActiveScreenSt->dispIo->blend_coeff_a = 0;
    gpActiveScreenSt->dispIo->blend_coeff_b = 0;
    gpActiveScreenSt->dispIo->blend_y = 0;

    gpActiveScreenSt->dispIo->bldcnt.target1_bg0_on = 0;
    gpActiveScreenSt->dispIo->bldcnt.target1_bg1_on = 0;
    gpActiveScreenSt->dispIo->bldcnt.target1_bg2_on = 0;
    gpActiveScreenSt->dispIo->bldcnt.target1_bg3_on = 0;
    gpActiveScreenSt->dispIo->bldcnt.target1_obj_on = 0;
    gpActiveScreenSt->dispIo->bldcnt.target1_bd_on = 0;

    gpActiveScreenSt->dispIo->bldcnt.target2_bg0_on = 0;
    gpActiveScreenSt->dispIo->bldcnt.target2_bg1_on = 0;
    gpActiveScreenSt->dispIo->bldcnt.target2_bg2_on = 0;
    gpActiveScreenSt->dispIo->bldcnt.target2_bg3_on = 0;
    gpActiveScreenSt->dispIo->bldcnt.target2_obj_on = 0;
    gpActiveScreenSt->dispIo->bldcnt.target2_bd_on = 0;

    return;
}

EC void InitWindowConfig(void)
{
    *(u16 *)&gpActiveScreenSt->dispIo->winincnt = 0;
    *(u16 *)&gpActiveScreenSt->dispIo->winoutcnt = 0;

    gpActiveScreenSt->dispIo->dispcnt.win0_on = 0;
    gpActiveScreenSt->dispIo->dispcnt.win1_on = 0;
    gpActiveScreenSt->dispIo->dispcnt.objWin_on = 0;

    gpActiveScreenSt->dispIo->unk_48 = 0;
    gpActiveScreenSt->dispIo->unk_4a = 0;

    gpActiveScreenSt->dispIo->unk_49 = 0;
    gpActiveScreenSt->dispIo->unk_4b = 0;

    gpActiveScreenSt->dispIo->unk_4c = 0;
    gpActiveScreenSt->dispIo->unk_4e = 0;

    gpActiveScreenSt->dispIo->unk_4d = 0;
    gpActiveScreenSt->dispIo->unk_4f = 0;

    return;
}

extern const s16 data_020c53b0[]; // gSinLut?

static inline s16 sin(u16 angle)
{
    return data_020c53b0[(angle >> 4) * 2];
}

static inline s16 cos(u16 angle)
{
    return data_020c53b0[(angle >> 4) * 2 + 1];
}

EC void BgAffineRotScaling(struct BgAffineSrcData * src, struct BgAffineDstData * dst)
{
    u16 angle = src->alpha << 8;
    s32 texX = src->texX;
    s32 texY = src->texY;
    s32 x = texX - src->scrX;
    s32 y = texY - src->scrY;

    dst->pa = IntSys_Div(cos(angle) << 8, src->sx) >> 4;
    dst->pb = IntSys_Div(sin(angle) << 8, src->sx) >> 4;
    dst->pc = -IntSys_Div(sin(angle) << 8, src->sy) >> 4;
    dst->pd = IntSys_Div(cos(angle) << 8, src->sy) >> 4;

    dst->dx = dst->pa * (x - texX) + dst->pb * (y - texY) + (texX << 8);
    dst->dy = dst->pc * (x - texX) + dst->pd * (y - texY) + (texY << 8);

    return;
}

EC void func_0200fcdc(void)
{
    ScreenState * puVar1;
    s32 i;

    gpMainDispIo->unk_34 = 1;

    gpMainDispIo->dispstat.vblankFlag = 1;
    gpMainDispIo->dispstat.hblankFlag = 0;
    gpMainDispIo->dispstat.vcountFlag = 0;

    gpActiveScreenSt->dispIo->dispcnt.bit_12 = 0;
    gpActiveScreenSt->dispIo->dispcnt.bit_13_14 = 0;

    puVar1 = gpActiveScreenSt;

    for (i = 0; i < 2; i++)
    {
        gpActiveScreenSt = i == 0 ? gpMainScreenSt : gpSubScreenSt;

        func_0200f630();
        func_0200f864();
        InitBlendConfig();
        InitWindowConfig();

        gpActiveScreenSt->dispIo->unk_50 = 0;
    }

    gpActiveScreenSt = puVar1;

    return;
}

EC void func_0200fdd8(s32 bg)
{
    s32 x;
    s32 y;

    switch (bg)
    {
        case 3:
            y = gpMainDispIo->unk_40[3] - gpMainScreenSt->unk_3a;
            x = gpMainDispIo->unk_38[3] - gpMainScreenSt->unk_38;
            REG_BG3OFS = (x & 0x1FF) | ((y << 16) & (0x1FF << 16));
            break;
        case 2:
            y = gpMainDispIo->unk_40[2] - gpMainScreenSt->unk_3a;
            x = gpMainDispIo->unk_38[2] - gpMainScreenSt->unk_38;
            REG_BG2OFS = (x & 0x1FF) | ((y << 16) & (0x1FF << 16));
            break;
        case 1:
            y = gpMainDispIo->unk_40[1] - gpMainScreenSt->unk_3a;
            x = gpMainDispIo->unk_38[1] - gpMainScreenSt->unk_38;
            REG_BG1OFS = (x & 0x1FF) | ((y << 16) & (0x1FF << 16));
            break;
        case 0:
            if (gpMainDispIo->dispcnt.unk_3)
            {
                func_020a1478(gpMainDispIo->unk_38[0]);
                return;
            }

            y = gpMainDispIo->unk_40[0] - gpMainScreenSt->unk_3a;
            x = gpMainDispIo->unk_38[0] - gpMainScreenSt->unk_38;
            REG_BG0OFS = (x & 0x1FF) | ((y << 16) & (0x1FF << 16));
            return;
    }

    return;
}

EC void func_0200ff50(s32 bg)
{
    s32 x;
    s32 y;

    switch (bg)
    {
        case 3:
            y = gpSubDispIo->unk_40[3] - gpSubScreenSt->unk_3a;
            x = gpSubDispIo->unk_38[3] - gpSubScreenSt->unk_38;
            REG_BG3OFS_SUB = (x & 0x1FF) | ((y << 16) & (0x1FF << 16));
            break;
        case 2:
            y = gpSubDispIo->unk_40[2] - gpSubScreenSt->unk_3a;
            x = gpSubDispIo->unk_38[2] - gpSubScreenSt->unk_38;
            REG_BG2OFS_SUB = (x & 0x1FF) | ((y << 16) & (0x1FF << 16));
            break;
        case 1:
            y = gpSubDispIo->unk_40[1] - gpSubScreenSt->unk_3a;
            x = gpSubDispIo->unk_38[1] - gpSubScreenSt->unk_38;
            REG_BG1OFS_SUB = (x & 0x1FF) | ((y << 16) & (0x1FF << 16));
            break;
        case 0:
            y = gpSubDispIo->unk_40[0] - gpSubScreenSt->unk_3a;
            x = gpSubDispIo->unk_38[0] - gpSubScreenSt->unk_38;
            REG_BG0OFS_SUB = (x & 0x1FF) | ((y << 16) & (0x1FF << 16));
            break;
    }

    return;
}
