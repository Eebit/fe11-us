#ifndef HARDWARE_HPP
#define HARDWARE_HPP

#include "global.h"

#define VRAM_MAIN ((u8 *)0x06000000)
#define VRAM_SUB ((u8 *)0x06200000)

#define BG_COUNT 4

// Some functions only match with one of the macros.
#define TILEMAP_INDEX(x, y) (0x20 * (y) + (x))
#define TILEMAP_INDEX2(x, y) (((y) << 5) + (x))

#define TILEMAP_LOCATED(map, x, y) (TILEMAP_INDEX((x), (y)) + (map))

enum
{
    OVERLAY_ID_0, // Battle Map
    OVERLAY_ID_1,
    OVERLAY_ID_2,
    OVERLAY_ID_3,
    OVERLAY_ID_4, // World Map
    OVERLAY_ID_5, // Battle Preparations
    OVERLAY_ID_6, // Main Menu
    OVERLAY_ID_7,
    OVERLAY_ID_8, // Title Screen
    OVERLAY_ID_9,
    OVERLAY_ID_A, // Local Wireless
    OVERLAY_ID_B, // Nintendo WFC
};

enum
{
    KEY_BUTTON_A      = (1 << 0),
    KEY_BUTTON_B      = (1 << 1),
    KEY_BUTTON_SELECT = (1 << 2),
    KEY_BUTTON_START  = (1 << 3),
    KEY_DPAD_RIGHT    = (1 << 4),
    KEY_DPAD_LEFT     = (1 << 5),
    KEY_DPAD_UP       = (1 << 6),
    KEY_DPAD_DOWN     = (1 << 7),
    KEY_BUTTON_R      = (1 << 8),
    KEY_BUTTON_L      = (1 << 9),
    KEY_BUTTON_X      = (1 << 10),
    KEY_BUTTON_Y      = (1 << 11),

    KEY_ANY           = (1 << 12) - 1,
};

#define KEY_DPAD_ANY (KEY_DPAD_RIGHT | KEY_DPAD_LEFT | KEY_DPAD_UP | KEY_DPAD_DOWN)
#define KEY_BUTTON_ANY (KEY_ANY &~ KEY_DPAD_ANY)
#define KEY_FACE_BUTTON_ANY (KEY_BUTTON_ANY &~ (KEY_BUTTON_L | KEY_BUTTON_R))
#define KEY_SOFT_RESET (KEY_BUTTON_L | KEY_BUTTON_R | KEY_BUTTON_START | KEY_BUTTON_SELECT)
#define KEY_ALL_BUTTONS 0x2FFF

enum
{
    OBJ_VRAM_MODE_2D = 0,
    OBJ_VRAM_MODE_1D_32K = 0x10,
    OBJ_VRAM_MODE_1D_64K = 0x100010,
    OBJ_VRAM_MODE_1D_128K = 0x200010,
    OBJ_VRAM_MODE_1D_256K = 0x300010,
};

struct DispCnt
{
    /* bit  0 */ u16 mode : 3;
    /* bit  3 */ u16 unk_3 : 1; // reserved, do not use
    /* bit  4 */ u16 bg0_on : 1;
    /* bit  5 */ u16 bg1_on : 1;
    /* bit  6 */ u16 bg2_on : 1;
    /* bit  7 */ u16 bg3_on : 1;
    /* bit  8 */ u16 obj_on : 1;
    /* bit  9 */ u16 win0_on : 1;
    /* bit 10 */ u16 win1_on : 1;
    /* bit 11 */ u16 objWin_on : 1;
    /* bit 12 */ u16 bit_12 : 1;
    /* bit 13 */ u16 bit_13_14 : 2;
    /* bit 15 */ u16 bit_15 : 1;
    u16 unk_02_bit_0 : 3;
    u16 unk_02_bit_4 : 3;
};

struct DispStat
{
    /* bit  0 */ u16 vblankFlag : 1;
    /* bit  1 */ u16 hblankFlag : 1;
    /* bit  2 */ u16 vcountFlag : 1;
    /* bit  3 */ u16 vblankIrqEnable : 1;
    /* bit  4 */ u16 hblankIrqEnable : 1;
    /* bit  5 */ u16 vcountIrqEnable : 1;
    /* bit  6 */ u16 dummy : 2;
    /* bit  8 */ u16 vcountCompare : 8;
};

enum
{
    BG_COLOR_MODE_16x16 = 0,
    BG_COLOR_MODE_256x1 = 1,
};

enum
{
    BG_TEXT_SIZE_256x256 = 0,
    BG_TEXT_SIZE_512x256 = 1,
    BG_TEXT_SIZE_256x512 = 2,
    BG_TEXT_SIZE_512x512 = 3,
};

enum
{
    BG_AFFINE_SIZE_128x128 = 0,
    BG_AFFINE_SIZE_256x256 = 1,
    BG_AFFINE_SIZE_512x512 = 2,
    BG_AFFINE_SIZE_1024x1024 = 3,
};

struct BgCnt
{
    /* bit  0 */ u16 priority : 2;
    /* bit  2 */ u16 charBaseBlock : 4;
    /* bit  6 */ u16 mosaic : 1;
    /* bit  7 */ u16 colorMode : 1;
    /* bit  8 */ u16 screenBaseBlock : 5;
    /* bit 13 */ u16 areaOverflowMode : 1;
    /* bit 14 */ u16 screenSize : 2;
};

struct WinInCnt
{
    u16 win0_enableBg0 : 1;
    u16 win0_enableBg1 : 1;
    u16 win0_enableBg2 : 1;
    u16 win0_enableBg3 : 1;
    u16 win0_enableObj : 1;
    u16 win0_enableBlend : 1;
    u16 : 2;

    u16 win1_enableBg0 : 1;
    u16 win1_enableBg1 : 1;
    u16 win1_enableBg2 : 1;
    u16 win1_enableBg3 : 1;
    u16 win1_enableObj : 1;
    u16 win1_enableBlend : 1;
    u16 : 2;
};

struct WinOutCnt
{
    u16 wout_enableBg0 : 1;
    u16 wout_enableBg1 : 1;
    u16 wout_enableBg2 : 1;
    u16 wout_enableBg3 : 1;
    u16 wout_enableObj : 1;
    u16 wout_enableBlend : 1;
    u16 : 2;

    u16 wobj_enableBg0 : 1;
    u16 wobj_enableBg1 : 1;
    u16 wobj_enableBg2 : 1;
    u16 wobj_enableBg3 : 1;
    u16 wobj_enableObj : 1;
    u16 wobj_enableBlend : 1;
    u16 : 2;
};

enum
{
    BLEND_EFFECT_NONE = 0,
    BLEND_EFFECT_ALPHA = 1,
    BLEND_EFFECT_BRIGHTEN = 2,
    BLEND_EFFECT_DARKEN = 3,
};

struct BlendCnt
{
    u16 target1_bg0_on : 1;
    u16 target1_bg1_on : 1;
    u16 target1_bg2_on : 1;
    u16 target1_bg3_on : 1;
    u16 target1_obj_on : 1;
    u16 target1_bd_on : 1;
    u16 effect : 2;
    u16 target2_bg0_on : 1;
    u16 target2_bg1_on : 1;
    u16 target2_bg2_on : 1;
    u16 target2_bg3_on : 1;
    u16 target2_obj_on : 1;
    u16 target2_bd_on : 1;
};

struct BgAffineSrcData
{
    s32 texX;
    s32 texY;
    s16 scrX;
    s16 scrY;
    s16 sx;
    s16 sy;
    u16 alpha;
};

struct BgAffineDstData
{
    s16 pa;
    s16 pb;
    s16 pc;
    s16 pd;
    s32 dx;
    s32 dy;
};

struct DispIo
{
    /* 00 */ struct DispCnt dispcnt; // word?
    /* 04 */ struct DispStat dispstat; // short?
    /* 06 */ struct BgCnt bgcnt[4];
    // +06 bg0cnt
    // +08 bg1cnt
    // +0a bg2cnt
    // +0c bg3cnt
    /* 0E */ struct WinInCnt winincnt;
    /* 10 */ struct WinOutCnt winoutcnt;
    /* 12 */ struct BlendCnt bldcnt;
    /* 14 */ struct BgAffineDstData bg2affin;
    /* 24 */ struct BgAffineDstData bg3affin;
    u32 unk_34;
    u16 unk_38[4];
    u16 unk_40[4];
    // +48-50 win0/win1
    u8 unk_48;
    u8 unk_49;
    u8 unk_4a;
    u8 unk_4b;
    u8 unk_4c;
    u8 unk_4d;
    u8 unk_4e;
    u8 unk_4f;
    s8 unk_50;
    /* 51 */ u8 blend_coeff_a;
    /* 52 */ u8 blend_coeff_b;
    /* 53 */ u8 blend_y;
    // +54 blend stuff...?
};

class ScreenState;
extern ScreenState * gpActiveScreenSt;

class ScreenState
{
public:
    /* 00 */ struct DispIo * volatile dispIo;
    void * unk_04;
    STRUCT_PAD(0x08, 0x0C);
    /* 0C */ u8 * bgTiles[4];
    /* 1C */ s32 objVram;
    /* 20 */ u16 * tilemap[4];
    void * unk_30;
    void * unk_34;
    vs16 unk_38;
    vs16 unk_3a;
    s16 unk_3c;
    u8 unk_3e;
    STRUCT_PAD(0x3F, 0x40);
    u8 unk_40;
    STRUCT_PAD(0x41, 0x42);
    u8 unk_42;

    void ResetBlendEffect(void)
    {
        this->dispIo->bldcnt.effect = BLEND_EFFECT_NONE;
    }

    static inline void SetBlendAlpha(s32 coeffA, s32 coeffB)
    {
        gpActiveScreenSt->dispIo->bldcnt.effect = BLEND_EFFECT_ALPHA;
        gpActiveScreenSt->dispIo->blend_coeff_a = coeffA;
        gpActiveScreenSt->dispIo->blend_coeff_b = coeffB;
    }

    static inline void SetBlendTargetA(s32 bg0, s32 bg1, s32 bg2, s32 bg3, s32 obj, s32 bd)
    {
        gpActiveScreenSt->dispIo->bldcnt.target1_bg0_on = bg0;
        gpActiveScreenSt->dispIo->bldcnt.target1_bg1_on = bg1;
        gpActiveScreenSt->dispIo->bldcnt.target1_bg2_on = bg2;
        gpActiveScreenSt->dispIo->bldcnt.target1_bg3_on = bg3;
        gpActiveScreenSt->dispIo->bldcnt.target1_obj_on = obj;
        gpActiveScreenSt->dispIo->bldcnt.target1_bd_on = bd;
    }

    static inline void SetBlendTargetB(s32 bg0, s32 bg1, s32 bg2, s32 bg3, s32 obj, s32 bd)
    {
        gpActiveScreenSt->dispIo->bldcnt.target2_bg0_on = bg0;
        gpActiveScreenSt->dispIo->bldcnt.target2_bg1_on = bg1;
        gpActiveScreenSt->dispIo->bldcnt.target2_bg2_on = bg2;
        gpActiveScreenSt->dispIo->bldcnt.target2_bg3_on = bg3;
        gpActiveScreenSt->dispIo->bldcnt.target2_obj_on = obj;
        gpActiveScreenSt->dispIo->bldcnt.target2_bd_on = bd;
    }
};

struct KeyState
{
    /* 00 */ u16 pressed;
    /* 02 */ u16 repeated;
    /* 04 */ u16 held;
    /* 06 */ u16 previous;
    /* 08 */ u16 repeatClock;
    /* 0A */ u16 unk_0a;
};

struct TouchState
{
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
    u16 unk_08;
    u16 unk_0a;
    u16 unk_0c;
    u16 unk_0e;
    u8 unk_10;
    u8 unk_11;
    u8 unk_12;
    u8 unk_13;
    u8 unk_14;
    u8 unk_15;
};

extern ScreenState * gpMainScreenSt; // DTCM ptr to gMainScreenSt
extern ScreenState * gpSubScreenSt; // DTCM ptr to gSubScreenSt

extern DispIo * gpMainDispIo;
extern DispIo * gpSubDispIo;

EC BOOL IsAddressInVramRange(u32);

#endif // HARDWARE_HPP