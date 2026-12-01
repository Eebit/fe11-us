#include "global.h"

#include "hardware.hpp"
#include "unknown_data.h"
#include "unknown_funcs.h"

struct UnkStruct_02010dfc
{
    /* 00 */ u8 unk_00;
    /* 01 */ u8 unk_01;
    /* 02 */ u16 unk_02[1];
};

struct BgConfigEntry
{
    u16 charBaseBlock : 4;
    u16 screenBaseBlock : 5;
    u16 screenSize : 2;
    u16 priority : 2;
    u16 colorMode : 1;
    u16 areaOverflowMode : 1;
};

struct BgConfig
{
    /* 00 */ u8 mode;
    /* 01 */ u8 unk_01;
    /* 02 */ u8 unk_02_0 : 4;
    /* 02 */ u8 unk_02_4 : 4;
    /* 03 */ u8 unk_03;
    /* 04 */ struct BgConfigEntry bg[4];
};

static inline BOOL IsMainScreenActive(void)
{
    return gpActiveScreenSt == gpMainScreenSt ? TRUE : FALSE;
}

#define VRAM_MAIN ((u8 *)0x06000000)
#define VRAM_SUB ((u8 *)0x06200000)

EC void func_0200f700(void);
EC void func_0200f864(void);
EC void func_01ff9948(u8);

// clang-format off

struct BgConfig data_020ca67c =
{
    .mode = 0,
    .unk_01 = 0,
    .unk_02_0 = 1,
    .unk_02_4 = 0,
    .unk_03 = 0,
    .bg =
    {
        { .charBaseBlock = 0, .screenBaseBlock = 24, .screenSize = 0, .priority = 0 },
        { .charBaseBlock = 4, .screenBaseBlock = 26, .screenSize = 0, .priority = 1 },
        { .charBaseBlock = 2, .screenBaseBlock = 28, .screenSize = 0, .priority = 2 },
        { .charBaseBlock = 6, .screenBaseBlock = 30, .screenSize = 0, .priority = 3 },
    },
};

struct BgConfig data_020ca688 =
{
    .mode = 0,
    .unk_01 = 0,
    .unk_02_0 = 1,
    .unk_02_4 = 0,
    .unk_03 = 0,
    .bg =
    {
        { .charBaseBlock = 0, .screenBaseBlock = 24, .screenSize = 0, .priority = 0 },
        { .charBaseBlock = 0, .screenBaseBlock = 26, .screenSize = 0, .priority = 1 },
        { .charBaseBlock = 2, .screenBaseBlock = 28, .screenSize = 0, .priority = 2 },
        { .charBaseBlock = 4, .screenBaseBlock = 30, .screenSize = 0, .priority = 3 },
    },
};

// clang-format on

EC void SetBackgroundTileDataOffset(u8 idx, u8 val)
{
    u8 * base = IsMainScreenActive() == TRUE ? VRAM_MAIN : VRAM_SUB;

    gpActiveScreenSt->bgTiles[idx] = base + val * 0x4000;
    gpActiveScreenSt->dispIo->bgcnt[idx].charBaseBlock = val;

    return;
}

EC void SetBackgroundMapDataOffset(u8 idx, u8 val)
{
    gpActiveScreenSt->dispIo->bgcnt[idx].screenBaseBlock = val;

    return;
}

EC void SetBackgroundScreenSize(u8 idx, u8 val)
{
    gpActiveScreenSt->dispIo->bgcnt[idx].screenSize = val;

    return;
}

EC void SetupBackgrounds(const struct BgConfig * config, BOOL clear)
{
    const struct BgConfigEntry * bg;
    u8 * base;
    s32 i;

    base = IsMainScreenActive() == TRUE ? VRAM_MAIN : VRAM_SUB;

    if (clear)
    {
        func_0200f700();
    }

    func_0200f864();

    gpActiveScreenSt->dispIo->bldcnt.effect = 0;
    gpActiveScreenSt->dispIo->dispcnt.mode = config->mode;
    gpActiveScreenSt->dispIo->dispcnt.bit_12 = config->unk_02_0;
    gpActiveScreenSt->dispIo->dispcnt.bit_13_14 = config->unk_02_4;

    if (IsMainScreenActive() == TRUE)
    {
        gpMainDispIo->dispcnt.unk_3 = config->unk_01;
        gpMainDispIo->dispcnt.unk_02_bit_0 = config->unk_03;
        gpMainDispIo->dispcnt.unk_02_bit_4 = 0;
    }

    for (i = 0, bg = config->bg; i < 4; i++, bg++)
    {
        void * src;
        s32 size;

        SetBackgroundTileDataOffset(i, bg->charBaseBlock);
        SetBackgroundMapDataOffset(i, bg->screenBaseBlock);
        SetBackgroundScreenSize(i, bg->screenSize);

        gpActiveScreenSt->dispIo->bgcnt[i].priority = bg->priority;
        gpActiveScreenSt->dispIo->bgcnt[i].colorMode = bg->colorMode;
        gpActiveScreenSt->dispIo->bgcnt[i].areaOverflowMode = bg->areaOverflowMode;

        if (!clear)
        {
            continue;
        }

        func_020a5734(0, gpActiveScreenSt->bgTiles[i], 0x40);
        func_01ff9948(i);
        size = func_01ff9894(gpActiveScreenSt->dispIo->dispcnt.mode, i);
        src = base + gpActiveScreenSt->dispIo->bgcnt[i].screenBaseBlock * 0x800;
        func_020a5780(gpActiveScreenSt->tilemap[i], src, size);
    }

    gpActiveScreenSt->dispIo->dispcnt.bg0_on = 1;
    gpActiveScreenSt->dispIo->dispcnt.bg1_on = 1;
    gpActiveScreenSt->dispIo->dispcnt.bg2_on = 1;
    gpActiveScreenSt->dispIo->dispcnt.bg3_on = 1;
    gpActiveScreenSt->dispIo->dispcnt.obj_on = 1;

    return;
}

EC void func_02010c84(const struct BgConfig * config)
{
    u8 * base = IsMainScreenActive() == TRUE ? data_020eaa00 : data_020e6a00;
    s32 i = 0;
    s32 off = i;

    if (config == NULL)
    {
        config = &data_020ca67c;
    }

    for (; i < 4; i++)
    {
        gpActiveScreenSt->tilemap[i] = (u16 *)(base + off);
        off += 0x1000;
    }

    SetupBackgrounds(config, 1);

    return;
}

EC void func_02010d04(void)
{
    func_02010c84(&data_020ca688);

    return;
}

EC void func_02010d18(const struct BgConfig * config)
{
    u8 * base = IsMainScreenActive() == TRUE ? data_020eaa00 : data_020e6a00;
    s32 i = 0;
    s32 off = i;

    if (config == NULL)
    {
        config = &data_020ca67c;
    }

    for (; i < 4; i++)
    {
        gpActiveScreenSt->tilemap[i] = (u16 *)(base + off);
        off += 0x1000;
    }

    SetupBackgrounds(config, 0);

    return;
}

EC void func_02010d98(u16 * dst, s32 count, u32 tile, u32 pal)
{
    s32 i;

    for (i = 0, count >>= 1; i < count; i++, dst++)
    {
        *dst += tile | (pal << 12);
    }

    return;
}

EC void func_02010dcc(u16 * dst, s32 count, u32 val)
{
    s32 i;

    for (i = 0, count >>= 1; i < count; i++, dst++)
    {
        *dst += val << 12;
    }

    return;
}

EC void func_02010dfc(struct UnkStruct_02010dfc * data, u16 * dst, u32 tile, u32 pal)
{
    s32 x;
    s32 w;
    u16 * src;
    s32 h;
    s32 y;

    h = data->unk_01;
    src = data->unk_02;
    y = 0;
    w = data->unk_00;

    for (; y < h; y++)
    {
        for (x = 0; x < w; x++, src++)
        {
            dst[y * 0x20 + x] = *src + ((tile & 0x3ff) | ((pal & 0xf) << 12));
        }
    }

    return;
}

EC void func_02010e74(u16 * dst, s32 w, s32 h, u32 pal)
{
    s32 x;
    s32 y;

    for (y = 0; y < h; y++)
    {
        for (x = 0; x < w; x++)
        {
            dst[y * 0x20 + x] &= 0xfff;
            dst[y * 0x20 + x] |= pal << 12;
        }
    }

    return;
}

EC void func_02010ee0(u16 * dst, s32 w, s32 h, u32 tile, u16 pal)
{
    s32 x;
    s32 y;

    for (y = 0; y < h; y++)
    {
        for (x = 0; x < w; x++)
        {
            dst[y * 0x20 + x] += tile | (pal << 12);
        }
    }

    return;
}

EC void func_02010f40(u16 * dst, s32 w, s32 h, u32 pal)
{
    s32 x;
    s32 y;

    for (y = 0; y < h; y++)
    {
        for (x = 0; x < w; x++)
        {
            dst[y * 0x20 + x] += pal << 12;
        }
    }

    return;
}

EC void func_02010f98(u16 * dst, u16 w, u16 h)
{
    s32 y;

    for (y = 0; y < h; y++)
    {
        func_020a5824(dst, 0, w * 2);
        dst += 0x20;
    }

    return;
}

EC void func_02010fdc(u16 * src, u16 * dst, s32 w, s32 h, s32 flipX, s32 flipY)
{
    s32 x;
    s32 y;
    u32 flags = 0;

    if (flipX != 0)
    {
        flags |= 0x400;
    }

    if (flipY != 0)
    {
        flags |= 0x800;
    }

    for (y = 0; y < h; y++)
    {
        s32 sy = (flipY != 0) ? (h - y - 1) : y;

        for (x = 0; x < w; x++)
        {
            s32 sx = (flipX != 0) ? (w - x - 1) : x;

            dst[y * 0x20 + x] = flags ^ src[sy * 0x20 + sx];
        }
    }

    return;
}

EC void func_02011078(u16 * dst, u16 w, u16 h, s32 scaleX, s32 scaleY)
{
    s32 newW = (w * scaleX) >> 8;
    s32 newH = (h * scaleY) >> 8;

    func_02010f98(dst + ((w - newW) >> 1) + ((h - newH) >> 1) * 0x20, w, h);

    return;
}

EC void func_020110a8(u16 * src, u16 * dst, s32 w, s32 h, s32 scaleX, s32 scaleY, u8 flipX, u8 flipY)
{
    s32 x;
    s32 y;
    s32 cw;
    s32 ch;
    s32 x0;
    s32 y0;
    u32 flags = 0;

    if (scaleX == 0 || scaleY == 0)
    {
        return;
    }

    cw = w * scaleX;
    ch = (h * scaleY) >> 8;
    x0 = (w - (cw >> 8)) >> 1;
    y0 = (h - ch) >> 1;
    cw >>= 8;

    if (flipX)
    {
        flags |= 0x400;
    }

    if (flipY)
    {
        flags |= 0x800;
    }

    for (y = 0; y < ch; y++)
    {
        s32 dy = y0 + y;
        s32 sy = dy;

        if (flipY)
        {
            sy = h - dy - 1;
        }

        for (x = 0; x < cw; x++)
        {
            s32 sx = x0 + x;

            if (flipX)
            {
                sx = w - sx - 1;
            }

            dst[x0 + dy * 0x20 + x] = flags ^ src[sy * 0x20 + sx];
        }
    }

    return;
}

EC void func_020111a4(u16 * dst, s32 w, s32 h, s32 scaleX, s32 scaleY)
{
    s32 newW = (w * scaleX) >> 8;
    s32 newH = (h * scaleY) >> 8;

    if (w > newW)
    {
        if ((newW & (w != 1)) & 1)
        {
            newW++;
        }
    }

    if (newH < h)
    {
        if ((newH & (h != 1)) & 1)
        {
            newH++;
        }
    }

    func_02010f98(dst + ((w - newW) >> 1) + ((h - newH) >> 1) * 0x20, newW, newH);

    return;
}

EC void func_0201122c(u16 * src, u16 * dst, s32 w, s32 h, s32 sx, s32 sy, u8 flipX, u8 flipY)
{
    s32 j;
    s32 outW;
    s32 flags = 0;
    s32 offY;
    s32 i;
    s32 outH;
    s32 x0;
    s32 srcRow;
    s32 col;
    u32 row;

    if (sx == 0 || sy == 0)
    {
        return;
    }

    outW = (w * sx) >> 8;
    outH = (h * sy) >> 8;

    if (w > outW)
    {
        if (outW & (w != 1) & 1)
        {
            outW++;
        }
    }

    if (outH < h)
    {
        if (outH & (h != 1) & 1)
        {
            outH++;
        }
    }

    x0 = w - outW;
    offY = h - outH;

    if (flipX)
    {
        flags |= 0x400;
    }

    if (flipY)
    {
        flags |= 0x800;
    }

    x0 >>= 1;

    for (i = 0; i < outH; i++)
    {
        row = (u32)i + (offY >> 1);

        if (row < ((u32)((h + 1) & ~1) >> 1))
        {
            srcRow = i;
        }
        else
        {
            srcRow = h - (outH - i);
        }

        if (flipY)
        {
            srcRow = h - srcRow - 1;
        }

        for (j = 0; j < outW; j++)
        {
            if ((u32)(x0 + j) < ((u32)((w + 1) & ~1) >> 1))
            {
                col = j;
            }
            else
            {
                col = w - (outW - j);
            }

            if (flipX)
            {
                col = w - col - 1;
            }

            dst[row * 0x20 + x0 + j] = flags ^ src[srcRow * 0x20 + col];
        }
    }

    return;
}

EC void func_020113d0(u16 * dst, u32 tile, u32 pal)
{
    u32 attr = (pal & 0xf) << 12;

    dst[0x00] = tile | attr;
    dst[0x01] = (tile + 1) | attr;
    dst[0x20] = (tile + 2) | attr;
    dst[0x21] = (tile + 3) | attr;

    return;
}

EC void func_02011408(u16 * dst, u32 tile, u32 pal)
{
    u32 attr = (pal & 0xf) << 12;

    dst[0x00] = tile | attr;
    dst[0x01] = (tile + 1) | attr;
    dst[0x02] = (tile + 4) | attr;
    dst[0x20] = (tile + 2) | attr;
    dst[0x21] = (tile + 3) | attr;
    dst[0x22] = (tile + 5) | attr;

    return;
}
