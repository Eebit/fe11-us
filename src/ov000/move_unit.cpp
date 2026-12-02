#include "global.h"

#include <new>

#include "database.hpp"
#include "map.hpp"
#include "map_sprite.hpp"
#include "move_unit.hpp"
#include "sound_manager.hpp"
#include "unit.hpp"
#include "unknown_data.h"
#include "unknown_funcs.h"
#include "unknown_types.hpp"

#include "constants/sounds.h"

#define GFX_FIFO_COLOR *(vu32 *)(0x04000480)
#define GFX_FIFO_VERTEX_16 *(vu32 *)(0x0400048c)
#define GFX_FIFO_VERTEX_XY *(vu32 *)(0x04000494)
#define GFX_FIFO_POLYGONS_BEGIN *(vu32 *)(0x04000500)
#define GFX_FIFO_POLYGONS_END *(vu32 *)(0x04000504)

EC void func_0206ce8c(u8, u8);

static inline s32 GetJid(Unit * unit)
{
    return GetJobDBIndex(unit->pJobData);
}

static inline s32 GetForceId(Unit * unit)
{
    return unit->force->id;
}

static inline void Vertex16(s16 x, s16 y, s16 z)
{
    GFX_FIFO_VERTEX_16 = (u16)x | ((u16)y << 16);
    GFX_FIFO_VERTEX_16 = (u16)z;
}

static inline void VertexXY(s16 x, s16 y)
{
    GFX_FIFO_VERTEX_XY = (u16)x | ((u16)y << 16);
}

MoveUnit::MoveUnit()
{
    this->pUnit = NULL;
    this->pMovingMapSprite = NULL;
    this->imgAddr = 0;
    this->flags = 0;
    this->unk_68 = 0;
    this->pathIndex = 0;
    this->unk_5d = 0;
}

MoveUnit::~MoveUnit()
{
    if (this->pMovingMapSprite != NULL)
    {
        this->End();
    }
}

MapSpriteMgr::MapSpriteMgr(s32 imgAddr, s32 palAddr)
{
    s32 i;

    this->unk_08 = RGB(8, 8, 8);
    this->unk_0a = RGB(12, 2, 2);

    this->moveUnits = new MoveUnit[4];

    for (i = 0; i < 4; i++)
    {
        this->moveUnits[i].imgAddr = imgAddr;
        this->moveUnits[i].palAddr = palAddr;
        imgAddr += 0x400;
        palAddr += 0x40;
    }

    this->pIdleMapSpriteMgr = new IdleMapSpriteMgr(gFE11Database->pDBFE11Footer->jidTableLength, imgAddr, palAddr);
}

MapSpriteMgr::~MapSpriteMgr()
{
    delete this->pIdleMapSpriteMgr;
    delete[] this->moveUnits;
}

BOOL MapSpriteMgr::LoadUnitSprite(Unit * unit, BOOL arg2)
{
    return this->pIdleMapSpriteMgr->LoadSprite(GetJid(unit), GetForceId(unit), arg2, 0);
}

BOOL MapSpriteMgr::UnloadUnitSprite(Unit * unit)
{
    Unit * it;
    s32 i;

    for (i = 0; i < 2; i++)
    {
        for (it = Force::Get(i)->head; it != NULL; it = it->next)
        {
            if (it != unit && it->pJobData == unit->pJobData)
            {
                return FALSE;
            }
        }
    }

    gMapStateManager->unk_14->unk_00->pIdleMapSpriteMgr->UnloadSprite(GetJid(unit), GetForceId(unit));

    return TRUE;
}

void MapSpriteMgr::InitIdleSprites(void)
{
    gMapStateManager->unk_14->unk_00->pIdleMapSpriteMgr->Init();
}

void MapSpriteMgr::LoadAllUnitSprites(void)
{
    s32 i;
    Unit * unit;

    gMapStateManager->unk_14->unk_00->InitIdleSprites();

    for (i = 0; i < 2; i++)
    {
        for (unit = Force::Get(i)->head; unit != NULL; unit = unit->next)
        {
            gMapStateManager->unk_14->unk_00->LoadUnitSprite(unit, TRUE);
        }
    }
}

void MapSpriteMgr::UpdateIdleSprites(void)
{
    this->UpdateIdleFrame();
}

void MapSpriteMgr::DrawIdleSprites(s32 depth, s32 polygonId)
{
    Unit * unit;
    s16 x;
    s16 y;

    for (y = 0; y < gMapStateManager->height; y++)
    {
        for (x = 0; x < gMapStateManager->width; x++)
        {
            unit = GetUnit(gMapStateManager->unk_028[x | y << 5]);

            if (unit == NULL)
            {
                continue;
            }

            if (unit->state2 & (US_UNK_5 | US_NOT_PRESENT | US_HOVERED))
            {
                continue;
            }

            if (unit->alpha == 0)
            {
                continue;
            }

            this->DrawIdleSprite(unit, depth, polygonId, unit->alpha);
        }
    }
}

EC void func_ov000_021bad78(Unit * unit, s32 x, s32 y, s32 depth, s32 alpha)
{
    static const u16 sHpColors[] = {
        RGB(28, 0, 0), RGB(28, 14, 0), RGB(31, 28, 0), RGB(0, 28, 0), RGB(7, 20, 31), RGB(10, 24, 31),
    };

    s32 hp;
    s32 maxHp;
    s32 width;
    s32 color;

    if (data_02196f24->unk_0e == 0)
    {
        return;
    }

    hp = unit->hp;
    maxHp = unit->GetMaxHp();
    width = IntSys_Div(hp * 18 + maxHp - 1, maxHp);

    color = IntSys_Div(hp, 10);

    if (color > 5)
    {
        color = 5;
    }

    if (alpha > data_ov000_021e3324->unk_16)
    {
        alpha = data_ov000_021e3324->unk_16;
    }

    if (alpha == 0)
    {
        return;
    }

    func_0206ce8c(0x1f, alpha);
    func_0206cfb0();

    GFX_FIFO_POLYGONS_BEGIN = 1;

    if (width != 0)
    {
        if (width > 1)
        {
            GFX_FIFO_COLOR = RGB(28, 28, 0);
        }
        else
        {
            GFX_FIFO_COLOR = sHpColors[color];
        }

        Vertex16(x + 4, y + 17, depth - 3);
        VertexXY(x + 4, y + 19);
        GFX_FIFO_COLOR = sHpColors[color];
        VertexXY(x + 4 + width, y + 19);
        VertexXY(x + 4 + width, y + 17);
    }

    if (unit->force->id != 0)
    {
        GFX_FIFO_COLOR = RGB(31, 13, 27);
    }
    else
    {
        GFX_FIFO_COLOR = RGB(3, 26, 30);
    }

    Vertex16(x + 1, y + 16, depth - 2);
    VertexXY(x + 1, y + 20);
    VertexXY(x + 4, y + 20);
    VertexXY(x + 4, y + 16);

    GFX_FIFO_COLOR = 0;

    Vertex16(x, y + 15, depth - 2);
    VertexXY(x, y + 21);
    VertexXY(x + 5, y + 21);
    VertexXY(x + 5, y + 15);

    GFX_FIFO_COLOR = 0;

    Vertex16(x + 3, y + 16, depth - 1);
    VertexXY(x + 3, y + 20);
    VertexXY(x + 23, y + 20);
    VertexXY(x + 23, y + 16);

    GFX_FIFO_POLYGONS_END = 0;
    GFX_FIFO_COLOR = RGB(31, 31, 31);
}

void MapSpriteMgr::UpdateIdleFrame(void)
{
    IdleMapSpriteMgr * mgr = this->pIdleMapSpriteMgr;

    mgr->unk_0c = data_020c515c[IntSys_Mod(IntSys_Div(gElapsedFrames, 10), 6)];
}

MoveUnit * MapSpriteMgr::GetMoveUnit(Unit * unit)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (unit == this->moveUnits[i].pUnit)
        {
            return &this->moveUnits[i];
        }
    }

    return NULL;
}

BOOL MapSpriteMgr::IsAnyMoving(void)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (this->moveUnits[i].HasUnit() && !this->moveUnits[i].CheckFlag1())
        {
            return TRUE;
        }
    }

    return FALSE;
}

void MapSpriteMgr::FinishAll(void)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (this->moveUnits[i].HasUnit())
        {
            this->moveUnits[i].Finish(TRUE);
        }
    }
}

void MapSpriteMgr::_021bb318(void)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (this->moveUnits[i].HasUnit() && this->moveUnits[i].CheckFlag(MOVE_UNIT_FLAG_UNK_6))
        {
            this->moveUnits[i].Finish(TRUE);
        }
    }
}

MoveUnit * MapSpriteMgr::GetFreeMoveUnit(void)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (!this->moveUnits[i].HasUnit())
        {
            return &this->moveUnits[i];
        }
    }

    return NULL;
}

s32 MapSpriteMgr::CountFree(void)
{
    s32 i;
    s32 count;

    count = 0;

    for (i = 0; i < 4; i++)
    {
        if (!this->moveUnits[i].HasUnit())
        {
            count++;
        }
    }

    return count;
}

s32 MapSpriteMgr::_021bb560(void)
{
    s32 count;
    s32 i;

    count = 0;

    for (i = 0; i < 4; i++)
    {
        if (this->moveUnits[i].HasUnit() && this->moveUnits[i].CheckFlag(MOVE_UNIT_FLAG_UNK_11))
        {
            count++;
        }
    }

    return count;
}

BOOL MapSpriteMgr::IsMoveUnitAt(s32 x, s32 y)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (!this->moveUnits[i].HasUnit())
        {
            continue;
        }

        if (this->moveUnits[i].CheckFlag(MOVE_UNIT_FLAG_UNK_11))
        {
            continue;
        }

        if (!this->moveUnits[i].CheckFlag1())
        {
            continue;
        }

        if (x == this->moveUnits[i].pUnit->xPos && y == this->moveUnits[i].pUnit->yPos)
        {
            return TRUE;
        }
    }

    return FALSE;
}

void MapSpriteMgr::UpdateMoveUnits(void)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (this->moveUnits[i].HasUnit())
        {
            this->moveUnits[i].Update();
        }
    }
}

void MapSpriteMgr::DrawMoveUnits(s32 depth, s32 arg2, s32 polygonId)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (this->moveUnits[i].HasUnit())
        {
            this->moveUnits[i].Draw(depth, arg2, polygonId + i);
        }
    }
}
