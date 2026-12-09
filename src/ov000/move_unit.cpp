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

enum
{
    MOVE_SOUND_NONE = 0,
    MOVE_SOUND_HUMAN1 = 1,
    MOVE_SOUND_HUMAN2 = 2,
    MOVE_SOUND_ARMOR = 3,
    MOVE_SOUND_HORSE1 = 4,
    MOVE_SOUND_HORSE2 = 5,
    MOVE_SOUND_PEGASUS = 6,
    MOVE_SOUND_DRAGON = 7,
    MOVE_SOUND_BALLISTA = 8,
};

enum
{
    TERRAIN_SOUND_FLAT = 0,
    TERRAIN_SOUND_WATER = 1,
    TERRAIN_SOUND_SAND = 2,
    TERRAIN_SOUND_WOOD = 3,
    TERRAIN_SOUND_STONE = 4,
};

static inline u8 TestFlag(u8 * arr, u32 i)
{
    return (arr[i / 8] & (1 << (i & 7)));
}

static inline s32 min(s32 a, s32 b)
{
    if (a < b)
    {
        return a;
    }

    return b;
}

static inline s32 GetJid(Unit * unit)
{
    return GetJobDBIndex(unit->pJobData);
}

static inline s32 GetForceId(Unit * unit)
{
    return unit->force->id;
}

static inline u8 IsPhaseForce(Unit * unit)
{
    return (unit->force->id == data_ov000_021e3324->unk_01) ? TRUE : FALSE;
}

static inline s32 TileToPixel(s32 tile)
{
    return tile * GetTileSize();
}

static inline s32 GetCameraX(void)
{
    return gMapStateManager->camera->x;
}

static inline void FollowMoveUnit(Camera * camera, MoveUnit * mu, s32 x, s32 y)
{
    camera->SetGoalPx(x * GetTileSize() + mu->xPos, y * GetTileSize() + mu->yPos, FALSE);
}

static inline u8 IsPathEnd(u8 dir)
{
    return dir & MOVE_DIR_END;
}

static inline s32 GetDirX(s32 dir)
{
    switch (dir)
    {
        case MOVE_DIR_LEFT:
            return -1;

        case MOVE_DIR_RIGHT:
            return 1;

        default:
            return 0;
    }
}

static inline s32 GetDirY(s32 dir)
{
    switch (dir)
    {
        case MOVE_DIR_DOWN:
            return 1;

        case MOVE_DIR_UP:
            return -1;

        default:
            return 0;
    }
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

    this->moveUnits = new MoveUnit[MOVE_UNIT_COUNT];

    for (i = 0; i < MOVE_UNIT_COUNT; i++)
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

    gMapStateManager->unk_14->pMapSpriteMgr->pIdleMapSpriteMgr->UnloadSprite(GetJid(unit), GetForceId(unit));

    return TRUE;
}

void MapSpriteMgr::InitIdleSprites(void)
{
    gMapStateManager->unk_14->pMapSpriteMgr->pIdleMapSpriteMgr->Init();
}

void MapSpriteMgr::LoadAllUnitSprites(void)
{
    s32 i;
    Unit * unit;

    gMapStateManager->unk_14->pMapSpriteMgr->InitIdleSprites();

    for (i = 0; i < 2; i++)
    {
        for (unit = Force::Get(i)->head; unit != NULL; unit = unit->next)
        {
            gMapStateManager->unk_14->pMapSpriteMgr->LoadUnitSprite(unit, TRUE);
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

    for (i = 0; i < MOVE_UNIT_COUNT; i++)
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

    for (i = 0; i < MOVE_UNIT_COUNT; i++)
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

    for (i = 0; i < MOVE_UNIT_COUNT; i++)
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

    for (i = 0; i < MOVE_UNIT_COUNT; i++)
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

    for (i = 0; i < MOVE_UNIT_COUNT; i++)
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

    for (i = 0; i < MOVE_UNIT_COUNT; i++)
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

    for (i = 0; i < MOVE_UNIT_COUNT; i++)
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

    for (i = 0; i < MOVE_UNIT_COUNT; i++)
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

    for (i = 0; i < MOVE_UNIT_COUNT; i++)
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

    for (i = 0; i < MOVE_UNIT_COUNT; i++)
    {
        if (this->moveUnits[i].HasUnit())
        {
            this->moveUnits[i].Draw(depth, arg2, polygonId + i);
        }
    }
}

void MoveUnit::Init(Unit * unit, BOOL useFog)
{
    this->pUnit = unit;
    this->pMovingMapSprite = new MovingMapSprite(GetJid(unit), GetForceId(unit), this->imgAddr, this->palAddr);

    this->xFrom = unit->xPos;
    this->yFrom = unit->yPos;
    this->xCur = this->xFrom;
    this->yCur = this->yFrom;

    this->xPos = this->yPos = 0;
    this->flags = 0;
    this->alpha = 0x1f;
    this->unk_5e = 0;

    if ((unit->force->id & 1) == 0)
    {
        this->direction = MOVE_DIR_LEFT;
    }
    else
    {
        this->direction = MOVE_DIR_RIGHT;
    }

    this->facing = func_0203f030(this->direction);
    this->unk_60 = -1;
    this->unk_61 = 0;

    this->unk_63 = 0;
    this->unk_64 = 0;
    this->unk_66 = 0;

    if (useFog && !IsPhaseForce(unit))
    {
        this->unk_5e = 1;

        if (!TestFlag(gMapStateManager->unk_d30, unit->xPos | unit->yPos << 5))
        {
            this->alpha = 0;
        }
    }

    if (gMapStateManager->tst(unit->xPos, unit->yPos))
    {
        this->alpha = 0;
    }
}

void MoveUnit::Finish(BOOL end)
{
    if (this->flags & MOVE_UNIT_FLAG_MOVING)
    {
        this->ApplyPath();
        gMapStateManager->camera->speed = gMapStateManager->camera->tileSize / 4;
        this->flags &= ~MOVE_UNIT_FLAG_MOVING;
        this->flags &= ~MOVE_UNIT_FLAG_UNK_12;
    }

    if (this->flags & MOVE_UNIT_FLAG_RESTORE_FACING)
    {
        this->facing = this->prevFacing;
        this->flags &= ~MOVE_UNIT_FLAG_RESTORE_FACING;
    }

    if (end && (this->flags & MOVE_UNIT_FLAG_END_ON_FINISH))
    {
        this->End();
    }
}

void MoveUnit::End(void)
{
    BOOL refresh;
    BOOL refreshFog;

    refresh = FALSE;
    refreshFog = FALSE;

    delete this->pMovingMapSprite;

    if (this->flags & MOVE_UNIT_FLAG_MOVING)
    {
        this->Finish(FALSE);
    }

    if (this->flags & MOVE_UNIT_FLAG_HIDE_ON_END)
    {
        this->pUnit->alpha = 0;
    }

    if (this->unk_68 & this->pUnit->state2 & (US_UNK_5 | US_NOT_PRESENT | US_HOVERED))
    {
        refresh = TRUE;

        if (this->flags & MOVE_UNIT_FLAG_UNK_6)
        {
            if (data_ov000_021e3324->unk_03 != 0 || (this->pUnit->state2 & US_DANGER_ZONE_ACTIVE))
            {
                refreshFog = TRUE;
            }
        }
    }

    // TODO: the original computes ~x as x ^ 0xFFFFFFFF here; revisit
    this->pUnit->state2 &= this->unk_68 ^ 0xFFFFFFFF;

    this->pUnit = NULL;
    this->pMovingMapSprite = NULL;
    this->flags = 0;

    if (refresh)
    {
        func_ov000_021a340c();

        if (refreshFog)
        {
            func_ov000_021a35a0();
        }
    }
}

void MoveUnit::ApplyPath(void)
{
    u8 * it;
    u8 dir;
    s32 x;
    s32 y;

    dir = this->path[0];
    it = this->path;
    x = this->pUnit->xPos;
    y = this->pUnit->yPos;

    while (!IsPathEnd(dir))
    {
        x += GetDirX(dir);
        y += GetDirY(dir);
        this->direction = dir;
        dir = *++it;
    }

    dir &= 0xf;

    if (dir != 0)
    {
        this->direction = dir;
    }

    if (!(this->flags & MOVE_UNIT_FLAG_KEEP_FACING))
    {
        this->facing = func_0203f030(this->direction);
    }

    this->flags &= ~MOVE_UNIT_FLAG_KEEP_FACING;

    this->pUnit->SetPos(x, y);
    this->SetPos(0, 0);

    if (this->flags & MOVE_UNIT_FLAG_HIDE_ON_END || this->IsHiddenAt(x, y))
    {
        this->alpha = 0;
    }
    else
    {
        this->alpha = 0x1f;
    }
}

BOOL MoveUnit::IsHiddenAt(s32 x, s32 y)
{
    u32 pos = x | y << 5;

    if (gMapStateManager->tst(x, y))
    {
        return TRUE;
    }

    if (this->unk_5e != 0 && !TestFlag(gMapStateManager->unk_d30, pos))
    {
        return TRUE;
    }

    return FALSE;
}

BOOL MoveUnit::UpdateMove(void)
{
    s32 steps;
    BOOL first;
    s32 from;
    s32 to;
    s32 delta;
    s32 y;
    s32 x;
    u8 * it;
    s32 moved;
    s32 speed;
    s32 i;

    speed = this->unk_64;
    steps = 0;

    if (this->flags & MOVE_UNIT_FLAG_CAMERA_FOLLOW)
    {
        if (gMapStateManager->camera->IsMoving())
        {
            return FALSE;
        }
    }

    if (speed == 0)
    {
        speed = this->pUnit->pJobData->moveFramesPerTile;
    }

    if (!(this->flags & MOVE_UNIT_FLAG_UNK_12))
    {
        if (func_020252fc())
        {
            steps = 1;
        }
    }

    first = FALSE;

    if (this->pathIndex == 0 && this->unk_5d == 0)
    {
        first = TRUE;
    }

    moved = 0;

    for (i = 0; i < steps + 1; i++)
    {
        it = &this->path[this->pathIndex];

        if (this->unk_5d == 0)
        {
            if (IsPathEnd(*it))
            {
                this->unk_63 = 1;
                break;
            }

            this->direction = *it;

            if (!(this->flags & MOVE_UNIT_FLAG_KEEP_FACING))
            {
                this->facing = func_0203f030(this->direction);
            }
        }

        this->unk_5d++;

        delta = Interpolate(0, 0, GetTileSize(), this->unk_5d, speed) -
            Interpolate(0, 0, GetTileSize(), this->unk_5d - 1, speed);

        this->xPos += delta * GetDirX(*it);
        this->yPos += delta * GetDirY(*it);
        moved += delta;

        from = this->IsHiddenAt(this->xCur, this->yCur) ? 0 : 0x1f;

        if ((this->flags & MOVE_UNIT_FLAG_HIDE_ON_END) && IsPathEnd(it[1]))
        {
            to = 0;
        }
        else
        {
            to = this->IsHiddenAt(this->xCur + GetDirX(this->direction), this->yCur + GetDirY(this->direction)) ? 0
                                                                                                                : 0x1f;
        }

        this->alpha = Interpolate(0, from, to, this->unk_5d, speed);

        if (this->unk_5d == speed)
        {
            this->xCur += GetDirX(this->direction);
            this->yCur += GetDirY(this->direction);
            this->pathIndex++;
            this->unk_5d = 0;
        }
    }

    if (i != 0 && (this->flags & MOVE_UNIT_FLAG_CAMERA_FOLLOW))
    {
        gMapStateManager->camera->speed = moved;
        y = this->pUnit->yPos;
        x = this->pUnit->xPos;
        FollowMoveUnit(gMapStateManager->camera, this, x, y);
    }

    if (this->unk_63 == 0)
    {
        x = this->xCur;
        y = this->yCur;

        if (this->unk_5d >= speed >> 1)
        {
            x += GetDirX(this->direction);
            y += GetDirY(this->direction);
        }

        this->unk_63 = this->PlayStepSound(x, y, first);
    }

    if (this->unk_63 != 0)
    {
        this->unk_63--;
    }

    if (IsPathEnd(this->path[this->pathIndex]))
    {
        this->ApplyPath();
        this->flags &= ~MOVE_UNIT_FLAG_MOVING;
        this->flags &= ~MOVE_UNIT_FLAG_UNK_12;
        gMapStateManager->camera->speed = gMapStateManager->camera->tileSize / 4;

        if (this->flags & MOVE_UNIT_FLAG_END_ON_FINISH)
        {
            this->End();
            return TRUE;
        }
    }

    return FALSE;
}

void MoveUnit::Update(void)
{
    if ((this->flags & MOVE_UNIT_FLAG_MOVING) && this->UpdateMove())
    {
        return;
    }

    if (this->flags & MOVE_UNIT_FLAG_UNK_1)
    {
        return;
    }

    this->pMovingMapSprite->timer++;

    if (this->unk_61 != 0)
    {
        if (--this->unk_61 == 0)
        {
            this->facing = 0;
            this->unk_60 = -1;
        }
    }

    if (!(this->flags & MOVE_UNIT_FLAG_RESTORE_FACING))
    {
        return;
    }

    if (this->pMovingMapSprite->func_0203f6a0())
    {
        this->facing = this->prevFacing;
        this->flags &= ~MOVE_UNIT_FLAG_RESTORE_FACING;
    }
}

s32 MoveUnit::GetPixelX(void)
{
    return TileToPixel(this->pUnit->xPos) + this->xPos;
}

s32 MoveUnit::GetPixelY(void)
{
    return TileToPixel(this->pUnit->yPos) + this->yPos;
}

s32 MoveUnit::GetAlpha(void)
{
    return min(this->alpha, this->pUnit->alpha);
}

void MoveUnit::StartMove(MapStateManager_08 * path, s32 flags)
{
    if (IsPathEnd(path->unk_0000) && (flags & MOVE_UNIT_FLAG_END_ON_FINISH))
    {
        this->End();
        return;
    }

    func_020a58b8(path, this->path, sizeof(this->path));

    this->pathIndex = 0;
    this->unk_5d = 0;
    this->unk_63 = 0;

    if (flags & MOVE_UNIT_FLAG_HIDE_ON_END)
    {
        this->flags |= MOVE_UNIT_FLAG_HIDE_ON_END;
    }

    if (flags & MOVE_UNIT_FLAG_UNK_11)
    {
        this->flags |= MOVE_UNIT_FLAG_UNK_11;
    }

    if (this->unk_5e != 0 && !(flags & MOVE_UNIT_FLAG_UNK_6) &&
        func_02001de4(this->pUnit->xPos, this->pUnit->yPos, path))
    {
        if (!(flags & MOVE_UNIT_FLAG_UNK_5))
        {
            return;
        }

        this->ApplyPath();

        if (!(flags & MOVE_UNIT_FLAG_END_ON_FINISH))
        {
            return;
        }

        this->End();
        return;
    }

    this->flags |= MOVE_UNIT_FLAG_MOVING;

    if (flags & MOVE_UNIT_FLAG_CAMERA_FOLLOW)
    {
        this->flags |= MOVE_UNIT_FLAG_CAMERA_FOLLOW;
        gMapStateManager->camera->Scroll(this->pUnit->xPos, this->pUnit->yPos, 0, 0x20, 1);
    }

    if (flags & MOVE_UNIT_FLAG_UNK_6)
    {
        this->flags |= MOVE_UNIT_FLAG_UNK_6;
    }

    if (flags & MOVE_UNIT_FLAG_UNK_12)
    {
        this->flags |= MOVE_UNIT_FLAG_UNK_12;
    }

    if (flags & MOVE_UNIT_FLAG_KEEP_FACING)
    {
        this->flags |= MOVE_UNIT_FLAG_KEEP_FACING;
    }

    if (flags & MOVE_UNIT_FLAG_END_ON_FINISH)
    {
        this->flags |= MOVE_UNIT_FLAG_END_ON_FINISH;
    }
}

void MoveUnit::StartMoveInstant(MapStateManager_08 * path, s32 flags)
{
    func_020a58b8(path, this->path, sizeof(this->path));

    this->pathIndex = 0;
    this->unk_5d = 0;
    this->unk_63 = 0;

    if (flags & MOVE_UNIT_FLAG_HIDE_ON_END)
    {
        this->flags |= MOVE_UNIT_FLAG_HIDE_ON_END;
    }

    if (this->unk_5e != 0 && !(flags & MOVE_UNIT_FLAG_UNK_6) &&
        func_02001de4(this->pUnit->xPos, this->pUnit->yPos, path))
    {
        if (!(flags & MOVE_UNIT_FLAG_UNK_5))
        {
            return;
        }

        this->ApplyPath();

        if (!(flags & MOVE_UNIT_FLAG_END_ON_FINISH))
        {
            return;
        }

        this->End();
        return;
    }

    if ((flags & MOVE_UNIT_FLAG_UNK_6) && (flags & MOVE_UNIT_FLAG_CAMERA_FOLLOW))
    {
        gMapStateManager->camera->ScrollInstant(this->pUnit->xPos, this->pUnit->yPos, 0);
    }

    this->ApplyPath();

    if ((flags & MOVE_UNIT_FLAG_UNK_6) && (flags & MOVE_UNIT_FLAG_CAMERA_FOLLOW))
    {
        gMapStateManager->camera->ScrollInstant(this->pUnit->xPos, this->pUnit->yPos, 0);
    }

    if (flags & MOVE_UNIT_FLAG_END_ON_FINISH)
    {
        this->End();
    }
}

void MoveUnit::ResetPos(void)
{
    this->pUnit->SetPos(this->xFrom, this->yFrom);

    this->xCur = this->xFrom;
    this->yCur = this->yFrom;

    if ((this->pUnit->force->id & 1) == 0)
    {
        this->direction = MOVE_DIR_LEFT;
    }
    else
    {
        this->direction = MOVE_DIR_RIGHT;
    }

    this->facing = func_0203f030(this->direction);
    this->unk_60 = -1;
    this->unk_61 = 0;
}

void MoveUnit::ResetFacing(void)
{
    if (this->unk_61 != 0)
    {
        this->unk_61 = 0;
    }

    this->facing = func_0203f030(this->direction);
}

s32 MoveUnit::PlayStepSound(s32 x, s32 y, BOOL first)
{
    s32 se;
    s32 se2;
    s32 frames;
    s32 terrain;
    s32 kind;
    s32 pan;

    kind = this->pUnit->pJobData->moveSoundType;
    terrain = gFE11Database->pTerrain[gMapStateManager->unk_828[x | y << 5]].unk_0d;

    se = -1;
    se2 = -1;
    frames = 0;

    switch (kind)
    {
        case MOVE_SOUND_HUMAN1:
            switch (terrain)
            {
                case TERRAIN_SOUND_FLAT:
                    se = SE_MAP_HUMAN1_FLAT1;
                    frames = 18;
                    break;

                case TERRAIN_SOUND_WATER:
                    se = SE_MAP_HUMAN1_WATER1;
                    frames = 15;
                    break;

                case TERRAIN_SOUND_SAND:
                    se = SE_MAP_HUMAN1_SAND1;
                    frames = 15;
                    break;

                case TERRAIN_SOUND_WOOD:
                    se = SE_MAP_HUMAN1_WOOD1;
                    frames = 15;
                    break;

                case TERRAIN_SOUND_STONE:
                    se = SE_MAP_HUMAN1_STON1;
                    frames = 18;
                    break;
            }

            break;

        case MOVE_SOUND_HUMAN2:
        case MOVE_SOUND_ARMOR:
            switch (terrain)
            {
                case TERRAIN_SOUND_FLAT:
                    se = SE_MAP_HUMAN2_FLAT1;
                    frames = 24;
                    break;

                case TERRAIN_SOUND_WATER:
                    se = SE_MAP_HUMAN2_WATER1;
                    frames = 21;
                    break;

                case TERRAIN_SOUND_SAND:
                    se = SE_MAP_HUMAN2_SAND1;
                    frames = 24;
                    break;

                case TERRAIN_SOUND_WOOD:
                    se = SE_MAP_HUMAN2_WOOD1;
                    frames = 18;
                    break;

                case TERRAIN_SOUND_STONE:
                    se = SE_MAP_HUMAN2_STON1;
                    frames = 24;
                    break;
            }

            if (kind == MOVE_SOUND_ARMOR)
            {
                se2 = SE_MAP_ARMOR1;
                frames = 24;
            }

            break;

        case MOVE_SOUND_HORSE1:
            switch (terrain)
            {
                case TERRAIN_SOUND_FLAT:
                    se = SE_MAP_HORSE1_FLAT1;
                    break;

                case TERRAIN_SOUND_WATER:
                    se = SE_MAP_HORSE1_WATER1;
                    break;

                case TERRAIN_SOUND_SAND:
                    se = SE_MAP_HORSE1_SAND1;
                    break;

                case TERRAIN_SOUND_WOOD:
                    se = SE_MAP_HORSE1_WOOD1;
                    break;

                case TERRAIN_SOUND_STONE:
                    se = SE_MAP_HORSE1_STON1;
                    break;
            }

            frames = 27;
            break;

        case MOVE_SOUND_HORSE2:
            switch (terrain)
            {
                case TERRAIN_SOUND_FLAT:
                    se = SE_MAP_HORSE2_FLAT1;
                    break;

                case TERRAIN_SOUND_WATER:
                    se = SE_MAP_HORSE2_WATER1;
                    break;

                case TERRAIN_SOUND_SAND:
                    se = SE_MAP_HORSE2_SAND1;
                    break;

                case TERRAIN_SOUND_WOOD:
                    se = SE_MAP_HORSE2_WOOD1;
                    break;

                case TERRAIN_SOUND_STONE:
                    se = SE_MAP_HORSE2_STON1;
                    break;
            }

            frames = 30;
            break;

        case MOVE_SOUND_PEGASUS:
            se = SE_MAP_PEGASUS1;

            if (first)
            {
                se2 = SE_MAP_PEGASUS_GLIDING1;
            }

            frames = 36;
            break;

        case MOVE_SOUND_DRAGON:
            se = SE_MAP_DORAGON1;

            if (first)
            {
                se2 = SE_MAP_DRAGON_GLIDING1;
            }

            frames = 36;
            break;

        case MOVE_SOUND_BALLISTA:
            switch (terrain)
            {
                case TERRAIN_SOUND_FLAT:
                    se = SE_MAP_SHOOTER1_FLAT1;
                    break;

                case TERRAIN_SOUND_SAND:
                    se = SE_MAP_SHOOTER1_SAND1;
                    break;

                case TERRAIN_SOUND_WOOD:
                    se = SE_MAP_SHOOTER1_WOOD1;
                    break;

                case TERRAIN_SOUND_STONE:
                    se = SE_MAP_SHOOTER1_STON1;
                    break;
            }

            frames = 60;
            break;
    }

    if (this->pMovingMapSprite->unk_23 != 0)
    {
        frames = IntSys_Div(
            frames * this->pMovingMapSprite->unk_23, gFE11Database->pJob[this->pMovingMapSprite->jid].unk_4c);
    }

    if (this->unk_66 > 0)
    {
        frames = IntSys_Div(frames * 100, this->unk_66);
    }

    if (this->IsHiddenAt(x, y))
    {
        return frames;
    }

    if (se != -1)
    {
        pan = func_ov000_021d6f7c(x * GetTileSize() - GetCameraX() + (GetTileSize() >> 1));

        gSoundManager->unk_b0->vfunc_28(se, 0, pan);

        if (se2 != -1)
        {
            gSoundManager->unk_b0->vfunc_28(se2, 0, pan);
        }
    }

    return frames;
}
