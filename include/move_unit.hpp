#ifndef MOVE_UNIT_HPP
#define MOVE_UNIT_HPP

#include "global.h"

class Unit;
class IdleMapSpriteMgr;
class MovingMapSprite;
struct MapStateManager_08;

enum
{
    MOVE_UNIT_COUNT = 4,
};

enum
{
    MOVE_DIR_LEFT = (1 << 0),
    MOVE_DIR_RIGHT = (1 << 1),
    MOVE_DIR_DOWN = (1 << 2),
    MOVE_DIR_UP = (1 << 3),
    MOVE_DIR_END = (1 << 7),
};

enum
{
    MOVE_UNIT_FLAG_MOVING = (1 << 0),
    MOVE_UNIT_FLAG_UNK_1 = (1 << 1),
    MOVE_UNIT_FLAG_UNK_2 = (1 << 2),
    MOVE_UNIT_FLAG_END_ON_FINISH = (1 << 3),
    MOVE_UNIT_FLAG_CAMERA_FOLLOW = (1 << 4),
    MOVE_UNIT_FLAG_UNK_5 = (1 << 5),
    MOVE_UNIT_FLAG_UNK_6 = (1 << 6),
    MOVE_UNIT_FLAG_HIDE_ON_END = (1 << 8),
    MOVE_UNIT_FLAG_RESTORE_FACING = (1 << 9),
    MOVE_UNIT_FLAG_KEEP_FACING = (1 << 10),
    MOVE_UNIT_FLAG_UNK_11 = (1 << 11),
    MOVE_UNIT_FLAG_UNK_12 = (1 << 12),
    MOVE_UNIT_FLAG_UNK_13 = (1 << 13),
};

class MoveUnit
{
public:
    /* 00 */ Unit * pUnit;
    /* 04 */ MovingMapSprite * pMovingMapSprite;
    /* 08 */ u8 path[0x40];
    /* 48 */ s32 imgAddr;
    /* 4C */ s32 palAddr;
    /* 50 */ s16 xPos;
    /* 52 */ s16 yPos;
    /* 54 */ u16 flags;
    /* 56 */ u8 direction;
    /* 57 */ u8 alpha;
    /* 58 */ s8 xFrom;
    /* 59 */ s8 yFrom;
    /* 5A */ s8 xCur;
    /* 5B */ s8 yCur;
    /* 5C */ u8 pathIndex;
    /* 5D */ u8 unk_5d;
    /* 5E */ u8 unk_5e;
    /* 5F */ u8 facing;
    /* 60 */ s8 unk_60;
    /* 61 */ u8 unk_61;
    /* 62 */ u8 prevFacing;
    /* 63 */ u8 unk_63;
    /* 64 */ u8 unk_64;
    /* 65 */ STRUCT_PAD(0x65, 0x66);
    /* 66 */ s16 unk_66;
    /* 68 */ u32 unk_68;

    MoveUnit();
    ~MoveUnit();

    void Init(Unit * unit, BOOL useFog);
    void Finish(BOOL end);
    void End(void);
    void ApplyPath(void);
    BOOL IsHiddenAt(s32 x, s32 y);
    BOOL UpdateMove(void);
    void Update(void);
    s32 GetPixelX(void);
    s32 GetPixelY(void);
    s32 GetAlpha(void);
    void Draw(s32 depth, s32 arg2, s32 polygonId);
    void StartMove(MapStateManager_08 * path, s32 flags);
    void StartMoveInstant(MapStateManager_08 * path, s32 flags);
    void ResetPos(void);
    void ResetFacing(void);
    s32 PlayStepSound(s32 x, s32 y, BOOL first);

    inline void SetFacingDirection(s32 dir)
    {
        this->facing = dir;

        if (this->unk_61 != 0)
        {
            this->unk_61 = 0;
            this->unk_60 = -1;
        }

        return;
    }

    inline u8 CheckFlag1(void)
    {
        return (!(this->flags & MOVE_UNIT_FLAG_MOVING)) & 0xFF;
    }

    inline u8 CheckFlag(s32 flag)
    {
        return ((this->flags & flag) != 0) & 0xFF;
    }

    inline u8 HasUnit(void)
    {
        return (this->pUnit != NULL) ? TRUE : FALSE;
    }

    inline void SetPos(s32 x, s32 y)
    {
        this->xPos = x;
        this->yPos = y;

        return;
    }
};

class MapSpriteMgr
{
public:
    /* 00 */ IdleMapSpriteMgr * pIdleMapSpriteMgr;
    /* 04 */ MoveUnit * moveUnits;
    /* 08 */ u16 unk_08;
    /* 0A */ u16 unk_0a;

    MapSpriteMgr(s32 imgAddr, s32 palAddr);
    ~MapSpriteMgr();

    BOOL LoadUnitSprite(Unit * unit, BOOL arg2);
    BOOL UnloadUnitSprite(Unit * unit);
    void InitIdleSprites(void);
    void LoadAllUnitSprites(void);
    void UpdateIdleSprites(void);
    void DrawIdleSprites(s32 depth, s32 polygonId);
    void DrawIdleSprite(Unit * unit, s32 depth, s32 polygonId, s32 alpha);
    void UpdateIdleFrame(void);
    MoveUnit * GetMoveUnit(Unit * unit);
    BOOL IsAnyMoving(void);
    void FinishAll(void);
    void _021bb318(void);
    s32 GetDepthOffset(MoveUnit * mu);
    MoveUnit * GetFreeMoveUnit(void);
    s32 CountFree(void);
    s32 _021bb560(void);
    BOOL IsMoveUnitAt(s32 x, s32 y);
    void UpdateMoveUnits(void);
    void DrawMoveUnits(s32 depth, s32 arg2, s32 polygonId);
};

EC void func_ov000_021bad78(Unit * unit, s32 x, s32 y, s32 depth, s32 alpha);

#endif // MOVE_UNIT_HPP
