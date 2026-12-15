#ifndef MAP_SPRITE_HPP
#define MAP_SPRITE_HPP

#include "global.h"

enum
{
    MAP_SPRITE_ANIM_IDLE = 0,
    MAP_SPRITE_ANIM_ACTIVE = 1,
    MAP_SPRITE_ANIM_LEFT = 2,
    MAP_SPRITE_ANIM_RIGHT = 3,
    MAP_SPRITE_ANIM_DOWN = 4,
    MAP_SPRITE_ANIM_UP = 5,
    MAP_SPRITE_ANIM_STAFF = 6,
    MAP_SPRITE_ANIM_CHANGE = 7,
};

class IdleMapSprite
{
public:
    /* 00 */ u32 imgAddr;
    /* 04 */ u16 palAddr;
    /* 06 */ u16 size;

    IdleMapSprite();

    BOOL IsLoaded(void);
    void Set(u32 imgAddr, u32 palAddr, s32 size);
};

class IdleMapSpriteMgr
{
public:
    /* 00 */ IdleMapSprite * sprites;
    /* 04 */ s32 imgAddrBase;
    /* 08 */ s32 palAddrBase;
    /* 0C */ s32 unk_0c;
    /* 10 */ s32 count;
    /* 14 */ u64 imgSlotFlags;
    /* 1C */ u64 palSlotFlags;

    IdleMapSpriteMgr(s32, s32, s32);
    ~IdleMapSpriteMgr();

    IdleMapSprite * GetSpriteFor(s32 index);
    s32 ReserveImgBlocks(s32 size);
    s32 ReservePalBlocks(s32 size);
    void ClearImgBlocks(u32 addr, s32 size);
    void ClearPalBlocks(u32 addr, s32 size);
    BOOL LoadSprite(s32 jid, s32 arg2, s32 arg3, u8 arg4);
    void UnloadSprite(s32 jid, s32 forceId);

    void Init(void);
    void DrawSprite(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

    inline void UpdateFrame(void);
};

class MovingMapSprite
{
public:
    /* 00 */ void * frames[6];
    /* 18 */ u32 imgAddr;
    /* 1C */ u32 palAddr;
    /* 20 */ u16 jid;
    /* 22 */ u8 unk_22;
    /* 23 */ u8 unk_23;
    /* 24 */ s8 animId;
    /* 25 */ s8 frame;
    /* 26 */ s8 prevAnimId;
    /* 27 */ s8 prevFrame;
    /* 28 */ u32 timer;

    MovingMapSprite(s32, s32, s32, s32);
    ~MovingMapSprite();

    s32 DrawSpriteExt(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
    void DrawSprite(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
    void StartFlash(s32 arg1, s32 arg2);
    s32 func_0203f6a0(void);
    void UpdateJid(s32 arg1);
    void func_0203f8a0(s32 arg1);
    void Free(void);
};

EC s32 GetTileSize(void);

#endif // MAP_SPRITE_HPP
