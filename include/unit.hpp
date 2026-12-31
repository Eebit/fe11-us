#ifndef UNIT_HPP
#define UNIT_HPP

#include "database.hpp"
#include "global.h"

#include "database.hpp"
#include "disposition.hpp"
#include "item.hpp"
#include "save.hpp"
#include "util.h"

EXTERN_C

#define UNIT_ITEM_COUNT 5
#define UNIT_WEAPON_LEVEL_COUNT 6
#define UNIT_SUPPORT_COUNT 5
#define CONVOY_ITEM_COUNT 200
#define MAX_MOV 32

enum
{
    UNIT_STAT_HP = 0,
    UNIT_STAT_STR = 1,
    UNIT_STAT_MAG = 2,
    UNIT_STAT_SKL = 3,
    UNIT_STAT_SPD = 4,
    UNIT_STAT_LUK = 5,
    UNIT_STAT_DEF = 6,
    UNIT_STAT_RES = 7,

    UNIT_STAT_COUNT = 8,
};

enum
{
    CA_FEMALE = (1 << 0),
    CA_UNK_1 = (1 << 1), // Supply unit
    CA_LORD = (1 << 2),
    CA_PRINCESS = (1 << 3), // Caeda, Maria, Minerva, Elise
    CA_UNK_4 = (1 << 4), // Medius?
    CA_UNK_5 = (1 << 5), // Caeda?
    CA_UNK_6 = (1 << 6), // Lena?
    CA_UNK_7 = (1 << 7), // Merric; used for Excalibur Weapon Level check
    CA_UNK_8 = (1 << 8), // Linde; used for Aura Weapon Level check
    CA_UNK_9 = (1 << 9), // Tiki, Nagi
    CA_UNK_10 = (1 << 10), // Thief attribute? Something for unlocking
    CA_PROMOTED = (1 << 11),
    CA_BOSS = (1 << 12),

    CA_FREELANCER = (1 << 15),
    CA_HIT_BOOST_5 = (1 << 16), // Sniper hit rate boost
    CA_HIT_BOOST_10 = (1 << 17), // Swordmaster hit rate boost
    CA_CRIT_BOOST_5 = (1 << 18), // Sniper crit boost
    CA_CRIT_BOOST_10 = (1 << 19), // Berserker crit boost
    CA_UNK_20 = (1 << 20), // Thief ?
    CA_CANNOT_ATTACK = (1 << 21), // Curate/Sister
    CA_UNK_22 = (1 << 22), // Ballistician, dragon classes
    CA_UNK_23 = (1 << 23),
    CA_UNK_24 = (1 << 24), // Manakete, dragon classes
    CA_TRIATTACK = (1 << 25), // Whitewing sisters
    CA_UNK_26 = (1 << 26), // "UnitSetFaceChange"
    CA_UNK_27 = (1 << 27), // "UnitSetDontMove"
    CA_UNK_28 = (1 << 28), // ? Medius, all arena opponents
    CA_UNK_29 = (1 << 29),
};

enum
{
    US_NONE = 0,
    US_ACTED = (1 << 0),
    US_UNK_1 = (1 << 1),
    US_UNK_2 = (1 << 2),
    US_DEAD = (1 << 3),
    US_UNK_4 = (1 << 4),
    US_UNK_5 = (1 << 5),
    US_UNK_6 = (1 << 6), // Escaped?
    US_ITEMS_TO_CONVOY = (1 << 7),
    US_UNK_8 = (1 << 8),
    US_UNK_9 = (1 << 9),
    US_UNK_10 = (1 << 10),
    US_UNK_11 = (1 << 11),
    US_NOT_PRESENT = (1 << 12),
    US_DANGER_ZONE_ACTIVE = (1 << 13),
    US_UNK_14 = (1 << 14),
    US_UNK_15 = (1 << 15), // disguised?
    US_UNK_16 = (1 << 16),
    US_HOVERED = (1 << 17), // this might be "active"
    US_UNK_18 = (1 << 18), // disguised, but different?
    US_REPLACEMENT = (1 << 19), // Clear (move to faction 4) after death?

    US_EVENT_DEAD = (1 << 29), // Died as a "decoy" for Marth
    US_UNK_30 = (1 << 30),
    US_UNK_31 = (1 << 31),
};

class Unit;
struct PersonData;

struct SupportData
{
    /* 00 */ struct PersonData * supporter;
    /* 04 */ u8 startingPoints;
    /* 05 */ u8 pointsC;
    /* 06 */ u8 pointsB;
    /* 07 */ u8 pointsA;
};

struct PersonData
{
    /* 00 */ char * pid; // Identifier in database
    /* 04 */ char * fid; // Identifier in face.bin
    /* 08 */ char * mpid; // "Message PID" - string for character; used for generics
    /* 0C */ s8 bases[UNIT_STAT_COUNT];
    /* 14 */ s8 growths[UNIT_STAT_COUNT];
    /* 1C */ u8 weaponLevels[8];
    /* 24 */ u32 attributes;
    /* 28 */ struct SupportData supports[UNIT_SUPPORT_COUNT];
};

struct JobData
{
    /* 00 */ char * jid; // Identifier in database
    /* 04 */ char * mjid; // "Message JID" - string for class name
    /* 08 */ s8 bases[UNIT_STAT_COUNT];
    /* 10 */ s8 growths[UNIT_STAT_COUNT];
    /* 18 */ s8 unk_18[UNIT_STAT_COUNT]; // enemy growths
    /* 20 */ s8 caps[UNIT_STAT_COUNT];
    /* 28 */ u8 unk_28;
    /* 29 */ u8 mov;
    /* 2A */ u8 unk_2a;
    /* 2B */ u8 unk_2b;
    /* 2C */ u8 weaponLevels[8];
    /* 34 */ u8 unk_34; // reclass set
    /* 35 */ s8 unk_35; // reclass line
    /* 36 */ u16 unitType;
    /* 38 */ u32 attributes;
    /* 3C */ struct JobData * pPromoteFromJob;
    /* 40 */ struct JobData * pPromoteToJob;
    /* 44 */ char * msji; // "Message String Job Intro" - string for description on class reel
    /* 48 */ char * unk_48; // "FID_P" -> generic portrait?
    /* 4C */ u8 unk_4c; // moving map sprite speed?
    /* 4D */ u8 moveFramesPerTile;
    /* 4E */ STRUCT_PAD(0x4E, 0x4F);
    /* 4F */ u8 moveSoundType;
    /* 50 */ STRUCT_PAD(0x50, 0x54);
    /* 54 */ s8 unk_54; // moving map sprite base Y position?
    STRUCT_PAD(0x55, 0x5C);
};

enum
{
    REFINE_PARAM_MIGHT = 0,
    REFINE_PARAM_HIT = 1,
    REFINE_PARAM_CRITICAL = 2,
    REFINE_PARAM_WEIGHT = 3,
    REFINE_PARAM_COUNT = 4,
};

class ItemData
{
public:
    /* 00 */ char * iid; // Identifier in database
    /* 04 */ char * miid; // "Message IID" - string for item name
    /* 08 */ char * mih; // "Message Info Help" - string for description
    /* 0C */ u16 weaponIcon;
    /* 0E */ u16 price;
    /* 10 */ u8 type;
    /* 11 */ u8 effect;
    /* 12 */ u8 wpnLevel;
    /* 13 */ u8 wpnExp;
    /* 14 */ u8 uses;
    /* 15 */ u8 might;
    /* 16 */ u8 hit;
    /* 17 */ u8 critical;
    /* 18 */ u8 weight;
    /* 19 */ u8 minRange;
    /* 1A */ u8 maxRange;
    /* 1B */ u8 movBoost;
    /* 1C */ s8 statBoost[UNIT_STAT_COUNT];
    /* 24 */ u64 attributes;
    STRUCT_PAD(0x2C, 0x30);
    /* 30 */ char * mapAnimFile;
    /* 34 */ char * battleAnimFile;
    /* 38 */ u8 unk_38;
    STRUCT_PAD(0x39, 0x3A);
    /* 3A */ u8 unk_3a; // item difficulty adjustment
    /* 3B */ u8 unk_3b;

    BOOL IsMagical(void);
    BOOL IsUsableBy(Unit * unit);
    void ApplyEffect(Unit * unit);
    BOOL IsUsableOn(u32 x, u32 y);
    void ApplyEffect(Unit * self, Unit * target);
    s32 GetMaxRange(Unit * unit);
    s32 GetHealAmount(void);
    s32 GetStaffHealAmount(Unit * unit);
    BOOL UnlocksDoor(Unit * unit);
    BOOL UnlocksBridge(Unit * unit);
    BOOL UnlocksChest(Unit * unit);
    struct JobData * GetEffectiveJob(Unit * unit);

    // NOTE: Only checks the lower 32 bits of the item attributes
    inline BOOL CheckItemAttr(u32 mask)
    {
        return this->attributes & mask;
    }

    inline BOOL IsRefinable(void)
    {
        if (this->type == ITYPE_ITEM)
        {
            return FALSE;
        }

        if (this->type == ITYPE_STAFF)
        {
            return FALSE;
        }

        if (this->attributes & IA_UNK_62)
        {
            return FALSE;
        }

        if (this->attributes & IA_UNK_63)
        {
            return FALSE;
        }

        return TRUE;
    }

    inline s32 GetMight(void)
    {
        return this->might;
    }

    inline s32 GetHit(void)
    {
        return this->hit;
    }

    inline s32 GetCritical(void)
    {
        return this->critical;
    }

    inline s32 GetWeight(void)
    {
        return this->weight;
    }

    inline s32 GetRefineBaseParam(s32 param)
    {
        switch (param)
        {
            case REFINE_PARAM_MIGHT:
                return this->might;
            case REFINE_PARAM_HIT:
                return this->hit;
            case REFINE_PARAM_CRITICAL:
                return this->critical;
            case REFINE_PARAM_WEIGHT:
                return this->weight;
        }

        return 0;
    }
};

struct Unit_unk_30
{
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
};

enum
{
    ITEM_FLAG_EQUIPPED = (1 << 4),
    ITEM_FLAG_DROPPABLE = (1 << 5),
};

extern char ** gWeaponUpgradeLut[];

class Item
{
public:
    /* 00 */ u16 id;
    /* 02 */ u8 uses;
    /* 03 */ u8 flags;

    BOOL IsRepairable(void);

    struct ItemData * GetData(void);

    void InitFromItemData(ItemData *);
    void InitFromIidStr(char *);
    void InitFromIid(s32);
    void Clear(void);
    inline ItemData * Upgrade(s32 type, s32 level)
    {
        ItemData * item;

        item = GetItemByIidStr(gWeaponUpgradeLut[type][level > 3 ? 3 : level]);
        this->InitFromItemData(item);

        return item;
    }

    inline u8 IsEmpty(void)
    {
        return this->id == 0 ? TRUE : FALSE;
    }

    Item * operator=(Item *);
    BOOL operator==(Item *);

    inline u8 IsValid(void)
    {
        return this->id != 0 ? TRUE : FALSE;
    }

    BOOL CanReduceUses(Unit *);

    // Returns TRUE if the item broke; FALSE otherwise
    BOOL ReduceUses(Unit *);

    void Save(SaveBuffer *);
    void Load(SaveBuffer *, s32);
};

class Force
{
public:
    /* 00 */ struct Unit * head;
    /* 04 */ struct Unit * tail;
    /* 08 */ s32 id;

    Force() {};

    void Init(s32 factionId);
    void InsertHead(Unit * unit);
    void InsertTail(Unit * unit);
    void Remove(Unit * unit);
    s32 Count(void);

    static Force * Get(s32);

    void MoveAllUnitsTo(s32 dstFactionId, BOOL append);
    Unit * FindByPerson(struct PersonData *);
    Unit * FindByPid(s32 pid);
    Unit * func_02040d68(struct PersonData *);
    Unit * FindByPidStr(char * pidStr);
    Unit * FindByAttribute(u32 attr);
};

struct Unit_unk_a4
{
    char * unk_00;
    u16 unk_04;
    char * unk_08[0];
};

class Unit
{
public:
    u16 unk_00;
    s8 unk_02;
    s8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08;
    u16 unk_0a;
    u8 unk_0c[4];
    s16 unk_10[0x10];
    /* 30 */ struct Unit_unk_30 unk_30;
    STRUCT_PAD(0x36, 0x38);
    /* 38 */ struct Unit * prev;
    /* 3C */ struct Unit * next;
    /* 40 */ struct PersonData * pPersonData;
    /* 44 */ struct JobData * pJobData;
    /* 48 */ struct JobData * unk_48;
    /* 4C */ Force * force;
    s8 unk_50[8];
    s16 unk_58[8];
    /* 68 */ u8 id;
    u8 unk_69;
    /* 6A */ u8 level;
    /* 6B */ u8 exp;
    /* 6C */ s8 hp;
    /* 6D */ s8 mov;
    /* 6E */ s8 xPos;
    /* 6F */ s8 yPos;
    /* 70 */ struct Item items[UNIT_ITEM_COUNT];
    /* 84 */ u8 unk_84[UNIT_WEAPON_LEVEL_COUNT];
    /* 8A */ u8 unk_8a[UNIT_SUPPORT_COUNT]; // Support points?
    /* 8F */ u8 alpha;
    u8 unk_90;
    u8 unk_91; // pure water duration
    u8 unk_92; // torch duration
    u8 unk_93; // imitate duration
    u8 belong;
    u8 unk_95;
    u8 replacementId;
    u8 unk_97;
    /* 98 */ s32 attributes;
    /* 9C */ s32 state2;
    /* A0 */ struct Unit * unk_a0;
    struct Unit_unk_a4 * unk_a4;

    Unit() {};

    void Init(s32 id);
    void InitFromSpawn(Spawn * spawn);
    void InitFromPersonJob(struct PersonData * person, JobData * job, s32 level);
    void InitFromPersonJob(struct PersonData * person, JobData * job);
    void Init(void);
    Unit * Copy(Unit *);
    void Save(struct SaveBuffer *);
    void Load(struct SaveBuffer *, s32);
    void _0203b720(struct SaveBuffer *);
    BOOL _0203ba20(struct SaveBuffer *);
    void _0203bcf4(void);
    void MoveToForce(s32 forceId, BOOL append);
    Unit * _0203bdd0(u8);
    void _0203be30(Unit *);
    void _0203bf68(void);
    void _0203c068(Unit *);
    void _0203c19c(void);
    char * GetName(void);
    // func_0203c378
    s32 GetMaxHp(void);
    s32 GetStr(ItemData * item, BOOL);
    s32 GetMag(ItemData * item, BOOL);
    s32 GetSkl(ItemData * item, BOOL);
    s32 GetSpd(ItemData * item, BOOL);
    s32 GetLuk(ItemData * item, BOOL);
    s32 GetDef(ItemData * item, BOOL);
    s32 GetRes(ItemData * item, BOOL);
    s32 GetStat(u32 statIdx, ItemData * item, BOOL);
    BOOL _0203c73c(s32);
    u32 _0203c75c(void);
    s32 GetMov(void);
    s32 _0203c790(void);
    s32 GetWeaponLevel(u32);
    s32 GetBaseWeaponLevel(u32);
    s32 CheckAttribute(u32 attr);
    BOOL CanEquip(ItemData * item, s32);
    BOOL CanEquip(s32 slot, s32);
    s32 GetEquippedWeaponSlot(void);
    u64 GetItemAttributes(u64 mask);
    u64 GetEquippableItemAttributes(u64 mask);
    void MoveItem(s32 from, s32 to);
    BOOL EquipItem(s32 slot);
    void UnequipItem(s32 slot);
    void ClearItemAtSlot(s32 slot, BOOL shiftDown);
    void ClearItems(void);
    BOOL AddItem(s32 iid, u32 flags);
    BOOL AddItem(ItemData * item, u32 flags);
    BOOL AddItem(Item * item);
    void CompactItems(void);
    s32 GetItemCount(void);
    s32 _0203d01c(void);
    s32 _0203d094(void);
    s32 _0203d10c(void);
    BOOL _0203d184(void);
    BOOL _0203d1bc(void);
    BOOL _0203d1f4(void);
    s32 ComputeMight(ItemData * item, BOOL);
    s32 ComputeMight(s32 slot, BOOL);
    s32 _0203d2e4(ItemData * item);
    s32 ComputeHitRate(ItemData * item, BOOL);
    s32 ComputeHitRate(s32 slot, BOOL);
    s32 _0203d45c(ItemData * item);
    s32 ComputeCritRate(ItemData * item);
    s32 ComputeCritRate(s32 slot);
    s32 ComputeAttackSpeed(ItemData * item);
    s32 ComputeAvoid(ItemData * item);
    s32 ComputeAvoid(s32 slot);
    s32 _0203d660(ItemData * item);
    s32 GainExp(s32 exp);
    void LevelUp(void);
    void ChangeJob(struct JobData * job, BOOL);
    void _0203d874(void);
    BOOL _0203dad4(Unit * other);
    s32 GetSpawnX(void);
    s32 GetSpawnY(void);
    void _0203db78(void);
    void _0203db94(s32);
    s32 _0203dbc0(void);
    s32 _0203dbd4(BOOL useMag, BOOL useRes);
    void _0203dd48(void);
    void _0203de10(void);
    void _0203df18(void);

    inline s32 GetHp(void)
    {
        return this->hp;
    }

    inline void SetHp(s32 hp)
    {
        if (hp > this->GetMaxHp())
        {
            hp = this->GetMaxHp();
        }

        this->hp = hp;

        return;
    }

    inline void RaiseWeaponLevelTo(u32 type, ItemData * item)
    {
        s32 diff;
        s32 level;

        if (this->GetWeaponLevel(type) != 0)
        {
            level = item->wpnLevel;

            if (level > this->GetWeaponLevel(type))
            {
                diff = item->wpnLevel;
                diff -= this->GetWeaponLevel(type);

                if (diff + this->unk_84[type] <= 0xff)
                {
                    this->unk_84[type] += diff;
                }
                else
                {
                    this->unk_84[type] = 0xff;
                }
            }
        }
    }

    inline void AddGrowthPoints(u32 stat, s16 points)
    {
        s8 gain;

        this->unk_58[stat] += points;
        gain = IntSys_Div(this->unk_58[stat], 100);
        this->unk_50[stat] += gain;
    }

    inline void InitItemFromSpawn(Item * it, Spawn * spawn, s32 idx)
    {
        ItemData * item;
        s32 type;

        it->InitFromIid(spawn->unk_10[idx]);

        if (spawn->unk_10[idx + 1] & 1)
        {
            it->flags |= ITEM_FLAG_DROPPABLE;
        }
        else if (spawn->flags & SPAWN_FLAG_UNK_4)
        {
            item = it->GetData();
            type = item->type;

            if (type < ITYPE_DRAGONSTONE)
            {
                this->RaiseWeaponLevelTo(item->type, item);
            }
        }
    }

    inline void RaiseWeaponLevel(s32 type, s32 level)
    {
        if (this->GetWeaponLevel(type) != 0 && level > this->GetWeaponLevel(type))
        {
            s32 diff = level - this->GetWeaponLevel(type);

            if (diff + this->unk_84[type] <= 0xff)
            {
                this->unk_84[type] += diff;
            }
            else
            {
                this->unk_84[type] = 0xff;
            }
        }
    }

    inline void SetPos(s32 x, s32 y)
    {
        this->xPos = x;
        this->yPos = y;
    }

    inline s32 GetX(void)
    {
        return this->xPos;
    }

    inline s32 GetY(void)
    {
        return this->yPos;
    }

    inline struct PersonData * GetPersonData(void)
    {
        return this->pPersonData;
    }

    inline u32 GetPersonAttr(void)
    {
        return this->pPersonData->attributes;
    }

    inline s32 GetStatCap(s32 stat)
    {
        return this->pJobData->caps[stat];
    }

    inline u32 GetJobAttr(void)
    {
        return this->pJobData->attributes;
    }

    inline void SetJob(struct JobData * job)
    {
        this->pJobData = job;
        this->state2 &= ~US_UNK_30;
    }

    inline s32 GetJid(void)
    {
        return GetJobDBIndex(this->pJobData);
    }

    inline s32 GetForceId(void)
    {
        return this->force->id;
    }

    inline u8 IsSameForce(Unit * other)
    {
        return this->GetForceId() == other->GetForceId() ? TRUE : FALSE;
    }

    inline BOOL CanUseItem(s32 slot)
    {
        return this->items[slot].GetData()->IsUsableBy(this);
    }
};

inline BOOL func_0203b714(struct Unit * unit, s32 state)
{
    return unit->state2 & state;
}

inline struct Unit * func_0203c378(struct Unit * unit)
{
    BOOL m = (unit->unk_a0 && func_0203b714(unit, (US_UNK_15 | US_UNK_18)));

    return m ? func_0203c378(unit->unk_a0) : unit;
}

#define UNIT_LIST_COUNT 140

extern Unit * gUnitList;

inline Unit * GetUnit(s32 unitId)
{
    if (unitId != 0)
    {
        return gUnitList + unitId - 1;
    }
    else
    {
        return NULL;
    }
}

EXTERN_C_END

#endif // UNIT_HPP