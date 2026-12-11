#include "global.h"

#include "gfx_ctrl.hpp"
#include "hardware.hpp"
#include "unknown_funcs.h"

BGCtrl * gBg0Ctrl_EngineA;
ObjCtrl * gObjCtrl_EngineB;
BGCtrl * gBg2Ctrl_EngineA;
BGCtrl * gBg3Ctrl_EngineA;
BGCtrl * gBg1Ctrl_EngineA;
BGCtrl * gBg0Ctrl_EngineB;
ObjCtrl * gObjCtrl_EngineA;
BGCtrl * gBg1Ctrl_EngineB;
BGCtrl * gBg2Ctrl_EngineB;
BGCtrl * gBg3Ctrl_EngineB;

struct UnkStruct_Func_0209dba4_Ret
{
    /* 00 */ s32 unk_00;
    /* 04 */ s32 unk_04;
    /* 08 */ s32 unk_08;
    /* 0C */ s32 unk_0c;
};

GfxEngine gGfxEngineA;
GfxEngine gGfxEngineB;

extern const s16 data_020c53b0[];

static inline s16 sin(u16 angle)
{
    return data_020c53b0[(angle >> 4) * 2];
}

static inline s16 cos(u16 angle)
{
    return data_020c53b0[(angle >> 4) * 2 + 1];
}

inline void GfxEngine::Init(ScreenState * screenSt)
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

EC GfxEngine * GetGfxEngineA(void)
{
    return &gGfxEngineA;
}

EC GfxEngine * GetGfxEngineB(void)
{
    return &gGfxEngineB;
}

EC void InitGfxEngines(void)
{
    if (gBg0Ctrl_EngineA != NULL)
    {
        return;
    }

    GetGfxEngineA()->Init(gpMainScreenSt);
    GetGfxEngineB()->Init(gpSubScreenSt);

    gBg0Ctrl_EngineA = &GetGfxEngineA()->bgCtrl[0];
    gBg1Ctrl_EngineA = &GetGfxEngineA()->bgCtrl[1];
    gBg2Ctrl_EngineA = &GetGfxEngineA()->bgCtrl[2];
    gBg3Ctrl_EngineA = &GetGfxEngineA()->bgCtrl[3];
    gObjCtrl_EngineA = &GetGfxEngineA()->objCtrl;
    gBg0Ctrl_EngineB = &GetGfxEngineB()->bgCtrl[0];
    gBg1Ctrl_EngineB = &GetGfxEngineB()->bgCtrl[1];
    gBg2Ctrl_EngineB = &GetGfxEngineB()->bgCtrl[2];
    gBg3Ctrl_EngineB = &GetGfxEngineB()->bgCtrl[3];
    gObjCtrl_EngineB = &GetGfxEngineB()->objCtrl;

    return;
}

void AbstCtrl::_0206ee78(void * src, s32 offset, s32 size)
{
    u32 dst;

    if (src != NULL)
    {
        dst = this->GetVramAddr();
        dst += offset;
        func_020a5780(src, (void *)dst, size);
    }

    return;
}

void AbstCtrl::_0206eeb0(u32 src, u32 offset)
{
    u8 * vram;

    if (src != 0)
    {
        vram = (u8 *)this->GetVramAddr();
        Decompress((void const *)src, vram + offset);
    }

    return;
}

void AbstCtrl::_0206eee0(u32 value, u32 offset, u32 size)
{
    u32 dst;

    dst = this->GetVramAddr();
    dst += offset;
    func_020a5734(value, (void *)dst, size);

    return;
}

void AbstCtrl::_0206ef14(u32 src, u32 srcOffset, u32 dstOffset, u32 size)
{
    if (src != 0)
    {
        func_020a5780((void *)(src + srcOffset), (void *)(dstOffset + this->vfunc_04()), size);
        this->pScreenSt->unk_3e |= 0x10;
    }

    return;
}

u32 AbstCtrl::_0206ef60(s32 block)
{
    u32 offset;

    offset = (block << 14) + (this->pScreenSt->dispIo->dispcnt.unk_02_bit_4 << 16);

    return offset + (u32)(IsAddressInVramRange(this->pScreenSt->objVram) ? VRAM_MAIN : VRAM_SUB);
}

void BGCtrl::_0206ef9c(s32 screenSize, s32 colorMode, s32 screenBase, s32 charBase, s32 overflowMode)
{
    if (this->unk_10 == 2 || this->unk_10 == 3)
    {
        this->_0206f0fc(screenSize, colorMode, screenBase, charBase);
        return;
    }

    this->unk_0c->screenSize = screenSize;
    this->unk_0c->colorMode = colorMode;
    this->unk_0c->screenBaseBlock = screenBase;
    this->unk_0c->charBaseBlock = charBase;
    this->unk_0c->areaOverflowMode = overflowMode;
    this->unk_0c->mosaic = 0;

    this->pScreenSt->bgTiles[this->unk_10] = (void *)this->_0206ef60(charBase);

    switch (screenSize)
    {
        case BG_TEXT_SIZE_256x256:
        case BG_TEXT_SIZE_256x512:
            this->unk_16 = 0x100;
            break;

        case BG_TEXT_SIZE_512x256:
        case BG_TEXT_SIZE_512x512:
            this->unk_16 = 0x200;
            break;
    }

    this->maxTileX = this->unk_16 / 8 - 1;
    this->unk_16 -= 0x100;

    return;
}

void BGCtrl::_0206f0fc(s32 screenSize, s32 colorMode, s32 screenBase, s32 charBase)
{
    this->unk_0c->screenSize = screenSize;
    this->unk_0c->colorMode = colorMode;
    this->unk_0c->screenBaseBlock = screenBase;
    this->unk_0c->charBaseBlock = charBase;
    this->unk_0c->areaOverflowMode = 0;
    this->unk_0c->mosaic = 0;

    this->pScreenSt->bgTiles[this->unk_10] = (void *)this->_0206ef60(charBase);

    switch (screenSize)
    {
        case BG_TEXT_SIZE_256x256:
        case BG_TEXT_SIZE_256x512:
            this->unk_16 = 0x100;
            break;

        case BG_TEXT_SIZE_512x256:
        case BG_TEXT_SIZE_512x512:
            this->unk_16 = 0x100;
            break;
    }

    this->maxTileX = this->unk_16 / 8 - 1;
    this->unk_16 -= 0x100;

    return;
}

void BGCtrl::_0206f218(s32 screenSize, s32 unused, s32 screenBase, s32 charBase)
{
    this->unk_0c->screenSize = screenSize;
    this->unk_0c->colorMode = 0;
    this->unk_0c->screenBaseBlock = screenBase;
    this->unk_0c->charBaseBlock = charBase;
    this->unk_0c->areaOverflowMode = 0;
    this->unk_0c->mosaic = 0;

    this->pScreenSt->bgTiles[this->unk_10] = (void *)this->_0206ef60(charBase);

    switch (screenSize)
    {
        case BG_AFFINE_SIZE_128x128:
            this->unk_16 = 0x80;
            break;

        case BG_AFFINE_SIZE_256x256:
            this->unk_16 = 0x100;
            break;

        case BG_AFFINE_SIZE_512x512:
            this->unk_16 = 0x200;
            break;

        case BG_AFFINE_SIZE_1024x1024:
            this->unk_16 = 0x400;
            break;
    }

    this->maxTileX = this->unk_16 / 8 - 1;
    this->unk_16 -= 0x100;

    return;
}

void BGCtrl::_0206f33c(s32 screenSize, s32 overflowMode, s32 screenBase, s32 charBase)
{
    this->unk_0c->screenSize = screenSize;
    this->unk_0c->colorMode = 0;
    this->unk_0c->screenBaseBlock = screenBase;
    this->unk_0c->charBaseBlock = charBase;
    this->unk_0c->areaOverflowMode = overflowMode;
    this->unk_0c->mosaic = 0;

    this->pScreenSt->bgTiles[this->unk_10] = (void *)this->_0206ef60(charBase);

    switch (screenSize)
    {
        case BG_AFFINE_SIZE_128x128:
            this->unk_16 = 0x80;
            break;

        case BG_AFFINE_SIZE_256x256:
            this->unk_16 = 0x100;
            break;

        case BG_AFFINE_SIZE_512x512:
            this->unk_16 = 0x200;
            break;

        case BG_AFFINE_SIZE_1024x1024:
            this->unk_16 = 0x400;
            break;
    }

    this->maxTileX = this->unk_16 / 8 - 1;
    this->unk_16 -= 0x100;

    return;
}

void BGCtrl::_0206f470(s32 colorMode)
{
    this->unk_0c->colorMode = colorMode ? BG_COLOR_MODE_256x1 : BG_COLOR_MODE_16x16;

    return;
}

void BGCtrl::_0206f4a0(s32 block)
{
    this->unk_0c->charBaseBlock = block;
    this->pScreenSt->bgTiles[this->unk_10] = (void *)this->_0206ef60(block);

    return;
}

void BGCtrl::SetBgEnable(u8 enable)
{
    struct DispIo * dispIo;

    switch (this->unk_10)
    {
        case 0:
        {
            dispIo = this->pScreenSt->dispIo;
            dispIo->dispcnt.bg0_on = enable;
            break;
        }

        case 1:
        {
            dispIo = this->pScreenSt->dispIo;
            dispIo->dispcnt.bg1_on = enable;
            break;
        }

        case 2:
        {
            dispIo = this->pScreenSt->dispIo;
            dispIo->dispcnt.bg2_on = enable;
            break;
        }

        case 3:
        {
            dispIo = this->pScreenSt->dispIo;
            dispIo->dispcnt.bg3_on = enable;
            break;
        }
    }

    return;
}

void BGCtrl::_0206f580(s32 value)
{
    s32 size;
    u16 * dst;

    size = (this->maxTileX + 1) << 6;
    dst = this->GetTilemapAddr();
    func_020a5734(value, dst, size);

    this->pScreenSt->unk_3e |= 1 << this->unk_10;

    return;
}

void BGCtrl::_0206f5d0(u16 * src, s32 x, s32 y, s32 width, s32 height, s32 tileOffset)
{
    u16 * map;
    s32 i;
    s32 j;
    s32 col;
    u8 flip;
    s32 tile;

    if (this->hFlip == 0 && tileOffset == 0 && width == 0x20 && x == 0)
    {
        func_020a5780(src + y * 0x20, this->GetTilemapAddr(), width * height * 2);
        this->pScreenSt->unk_3e |= 1 << this->unk_10;
        return;
    }

    map = this->GetTilemapAddr();
    flip = this->hFlip;

    for (i = y; i < y + height; i++)
    {
        for (j = x; j < x + width; j++)
        {
            col = this->hFlip ? this->maxTileX - j : j;
            tile = (*src++ + tileOffset) ^ (flip << 10);

            if (col & 0x20)
            {
                map[(i & 0x1F) * 0x20 + (col & 0x1F) + 0x400] = tile;
            }
            else
            {
                map[i * 0x20 + col] = tile;
            }
        }
    }

    this->pScreenSt->unk_3e |= 1 << this->unk_10;

    return;
}

void BGCtrl::_0206f718(u16 * src, s32 x, s32 y, s32 width, s32 height, s32 tileOffset)
{
    u16 * map;
    s32 i;
    s32 j;
    u8 flip;

    flip = this->hFlip;
    map = this->GetTilemapAddr();

    for (i = 0; i < height; i++)
    {
        for (j = 0; j < width; j++)
        {
            map[(i + y) * 0x20 + x + j] = (src[i * 0x20 + j] + tileOffset) ^ (flip << 10);
        }
    }

    this->pScreenSt->unk_3e |= 1 << this->unk_10;

    return;
}

void BGCtrl::_0206f7cc(s32 x, s32 y, s32 width, s32 height, u16 tile)
{
    s32 i;
    s32 j;
    s32 col;
    u16 * map;
    u8 flip;

    flip = this->hFlip;
    map = this->GetTilemapAddr();

    for (i = y; i < y + height; i++)
    {
        for (j = x; j < x + width; j++)
        {
            col = this->hFlip ? this->maxTileX - j : j;

            if (col & 0x20)
            {
                map[(i & 0x1F) * 0x20 + (col & 0x1F) + 0x400] = tile ^ (flip << 10);
            }
            else
            {
                map[i * 0x20 + col] = tile ^ (flip << 10);
            }
        }
    }

    this->pScreenSt->unk_3e |= 1 << this->unk_10;

    return;
}

void BGCtrl::_0206f8a0(s32 x, s32 y, s32 width, s32 height, u16 tile)
{
    s32 i;
    s32 j;
    s32 col;
    u16 * map;
    u8 flip;

    flip = this->hFlip;
    map = this->GetTilemapAddr();

    for (i = y; i < y + height; i++)
    {
        for (j = x; j < x + width; j++)
        {
            col = this->hFlip ? this->maxTileX - j : j;

            if (col & 0x20)
            {
                map[(i & 0x1F) * 0x20 + (col & 0x1F) + 0x400] = tile++ ^ (flip << 10);
            }
            else
            {
                map[i * 0x20 + col] = tile++ ^ (flip << 10);
            }
        }
    }

    this->pScreenSt->unk_3e |= 1 << this->unk_10;

    return;
}

s32 BGCtrl::_0206f97c(void)
{
    switch (this->unk_10)
    {
        case 0:
            return this->unk_0c->areaOverflowMode ? 0x4000 : 0;

        case 1:
            return this->unk_0c->areaOverflowMode ? 0x6000 : 0x2000;

        case 2:
            return 0x4000;

        case 3:
            return 0x6000;
    }

    return -1;
}

void BGCtrl::vfunc_0c(u32 src, u32 srcOffset, u32 dstOffset, u32 size)
{
    func_020a3d8c(src, size);

    if (IsAddressInVramRange(this->pScreenSt->objVram))
    {
        func_020a1ca4();
        func_020a1d44(src + srcOffset, dstOffset + this->_0206f97c(), size);
        func_020a1db4();
    }
    else
    {
        func_020a1ef4();
        func_020a1f0c(src + srcOffset, dstOffset + this->_0206f97c(), size);
        func_020a1f70();
    }

    return;
}

void BGCtrl::vfunc_10(s32 src, s32 srcOffset, s32 dstOffset, s32 size, u8 freeSrc)
{
    ScreenState * activeSt;

    activeSt = gpActiveScreenSt;
    gpActiveScreenSt = IsAddressInVramRange(this->pScreenSt->objVram) ? gpMainScreenSt : gpSubScreenSt;

    func_020206ac(src + srcOffset, 0, dstOffset + this->_0206f97c(), size, freeSrc);

    gpActiveScreenSt = activeSt;

    return;
}

void BGCtrl::_0206fafc(s32 centerX, s32 centerY, s32 x, s32 y, s32 scaleX, s32 scaleY, s32 angle)
{
    UnkStruct_Func_0209dba4_Ret scale;
    UnkStruct_Func_0209dba4_Ret rotation;
    BgAffineDstData * dst;
    s32 dx;
    s32 dy;

    func_0209dba4(&scale, scaleX, scaleY);
    func_0209dbb0(&rotation, sin(angle), cos(angle));
    func_0209dbbc(&scale, &rotation, &scale);

    switch (this->unk_10 + this->unk_08 * 4)
    {
        case 2:
        case 6:
            dst = &this->pScreenSt->dispIo->bg2affin;
            break;

        case 3:
        case 7:
            dst = &this->pScreenSt->dispIo->bg3affin;
            break;

        default:
            return;
    }

    dx = scale.unk_00 * (x - centerX) + scale.unk_04 * (y - centerY) + (centerX << 12);
    dy = scale.unk_08 * (x - centerX) + scale.unk_0c * (y - centerY) + (centerY << 12);

    dst->pa = scale.unk_00 >> 4;
    dst->pb = scale.unk_04 >> 4;
    dst->pc = scale.unk_08 >> 4;
    dst->pd = scale.unk_0c >> 4;
    dst->dx = dx >> 4;
    dst->dy = dy >> 4;

    return;
}

void AbstCtrl::SetObjVramMode(s32 mode)
{
    struct DispIo * dispIo = this->pScreenSt->dispIo;

    switch (mode)
    {
        case OBJ_VRAM_MODE_2D:
            dispIo->dispcnt.bit_12 = 0;
            dispIo->dispcnt.bit_13_14 = 0;
            break;

        case OBJ_VRAM_MODE_1D_32K:
            dispIo->dispcnt.bit_12 = 1;
            dispIo->dispcnt.bit_13_14 = 0;
            break;

        case OBJ_VRAM_MODE_1D_64K:
            dispIo->dispcnt.bit_12 = 1;
            dispIo->dispcnt.bit_13_14 = 1;
            break;

        case OBJ_VRAM_MODE_1D_128K:
            dispIo->dispcnt.bit_12 = 1;
            dispIo->dispcnt.bit_13_14 = 2;
            break;

        case OBJ_VRAM_MODE_1D_256K:
            dispIo->dispcnt.bit_12 = 1;
            dispIo->dispcnt.bit_13_14 = 3;
            break;
    }

    return;
}

void ObjCtrl::vfunc_0c(u32 src, u32 srcOffset, u32 dstOffset, u32 size)
{
    func_020a3d8c(src, size);

    if (IsAddressInVramRange(this->pScreenSt->objVram))
    {
        func_020a1dfc();
        func_020a1e44(src + srcOffset, dstOffset, size);
        func_020a1eb0();
    }
    else
    {
        func_020a1fb0();
        func_020a1fc8(src + srcOffset, dstOffset, size);
        func_020a202c();
    }

    return;
}

void ObjCtrl::vfunc_10(s32 src, s32 srcOffset, s32 dstOffset, s32 size, u8 freeSrc)
{
    ScreenState * activeSt;

    activeSt = gpActiveScreenSt;
    gpActiveScreenSt = IsAddressInVramRange(this->pScreenSt->objVram) ? gpMainScreenSt : gpSubScreenSt;

    func_0202079c(src + srcOffset, 0, dstOffset, size, freeSrc);

    gpActiveScreenSt = activeSt;

    return;
}

void ObjCtrl::_0206fe18(s32 value)
{
    this->unk_0c = value;
    return;
}

void ObjCtrl::_0206fe20(u32 src, s32 size)
{
    this->_0206ee78((void *)src, this->unk_0c, size);
    this->unk_0c += size;
    return;
}

void ObjCtrl::_0206fe48(s32 size)
{
    this->_0206eee0(0, this->unk_0c, size);
    this->unk_0c += size;
    return;
}

void GfxEngine::SetDispEnable(s32 bg0, s32 bg1, s32 bg2, s32 bg3, s32 obj)
{
    this->pDispIo->dispcnt.bg0_on = bg0;
    this->pDispIo->dispcnt.bg1_on = bg1;
    this->pDispIo->dispcnt.bg2_on = bg2;
    this->pDispIo->dispcnt.bg3_on = bg3;
    this->pDispIo->dispcnt.obj_on = obj;

    return;
}

void GfxEngine::SetBgPriority(s32 bg0, s32 bg1, s32 bg2, s32 bg3)
{
    this->bgCtrl[0].unk_0c->priority = bg0;
    this->bgCtrl[1].unk_0c->priority = bg1;
    this->bgCtrl[2].unk_0c->priority = bg2;
    this->bgCtrl[3].unk_0c->priority = bg3;

    return;
}

void GfxEngine::SetBldTargetA(s32 bg0, s32 bg1, s32 bg2, s32 bg3, s32 obj, s32 bd)
{
    DispIo * dispIo;

    dispIo = this->pScreenSt->dispIo;

    dispIo->bldcnt.target1_bg0_on = bg0;
    dispIo->bldcnt.target1_bg1_on = bg1;
    dispIo->bldcnt.target1_bg2_on = bg2;
    dispIo->bldcnt.target1_bg3_on = bg3;
    dispIo->bldcnt.target1_obj_on = obj;

    if (bd >= 0)
    {
        dispIo->bldcnt.target1_bd_on = bd;
    }

    return;
}

void GfxEngine::SetBldTargetB(s32 bg0, s32 bg1, s32 bg2, s32 bg3, s32 obj, s32 bd)
{
    DispIo * dispIo;

    dispIo = this->pScreenSt->dispIo;

    dispIo->bldcnt.target2_bg0_on = bg0;
    dispIo->bldcnt.target2_bg1_on = bg1;
    dispIo->bldcnt.target2_bg2_on = bg2;
    dispIo->bldcnt.target2_bg3_on = bg3;
    dispIo->bldcnt.target2_obj_on = obj;

    if (bd >= 0)
    {
        dispIo->bldcnt.target2_bd_on = bd;
    }

    return;
}

void GfxEngine::SetBrightness(s32 brightness)
{
    ScreenState * activeSt;
    u8 enable;
    u8 isPositive;

    this->pScreenSt->dispIo->unk_50 = brightness;

    if (brightness == 0 || brightness == 16 || brightness == -16)
    {
        enable = brightness != 0 ? TRUE : FALSE;
        isPositive = brightness > 0 ? TRUE : FALSE;

        if (IsAddressInVramRange(this->pScreenSt->objVram))
        {
            activeSt = gpActiveScreenSt;
            gpActiveScreenSt = gpMainScreenSt;
            func_0201bc40(enable);
            func_0201bd04(isPositive);
            gpActiveScreenSt = activeSt;
        }
        else
        {
            activeSt = gpActiveScreenSt;
            gpActiveScreenSt = gpSubScreenSt;
            func_0201bc40(enable);
            func_0201bd04(isPositive);
            gpActiveScreenSt = activeSt;
        }
    }

    return;
}
