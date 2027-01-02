#ifndef UNKNOWN_TYPES_HPP
#define UNKNOWN_TYPES_HPP

#include "global.h"

#include "database.hpp"
#include "map.hpp"
#include "state_manager.hpp"
#include "unit.hpp"

#include "constants/difficulties.h"

class AbstCtrl;

enum
{
    GAME_STATE_UNK_0 = (1 << 0),
    GAME_STATE_UNK_1 = (1 << 1),
    GAME_STATE_UNK_2 = (1 << 2),
    GAME_STATE_UNK_3 = (1 << 3),
    GAME_STATE_UNK_4 = (1 << 4),
    GAME_STATE_WIRELESS_BATTLE = (1 << 5),
    GAME_STATE_BATTLE_PREP = (1 << 6),
    GAME_STATE_UNK_7 = (1 << 7),
    GAME_STATE_UNK_8 = (1 << 8), // skip prep maybe?
    GAME_STATE_UNK_9 = (1 << 9),
    GAME_STATE_UNK_10 = (1 << 10),
    GAME_STATE_UNK_11 = (1 << 11),
    GAME_STATE_UNK_12 = (1 << 12),
    GAME_STATE_UNK_13 = (1 << 13),
    GAME_STATE_SUPPLY_OFF = (1 << 14), // Set by event function "TransporterOff"
    GAME_STATE_UNK_15 = (1 << 15),
    GAME_STATE_LINK_ARENA = (1 << 16),
    GAME_STATE_UNK_17 = (1 << 17),
    GAME_STATE_UNK_18 = (1 << 18),
    GAME_STATE_UNK_19 = (1 << 19),
    GAME_STATE_UNK_20 = (1 << 20), // possibly "has fought medius"
    GAME_STATE_UNK_21 = (1 << 21),
    GAME_STATE_UNK_22 = (1 << 22),
    GAME_STATE_UNK_23 = (1 << 23),
    GAME_STATE_UNK_24 = (1 << 24),
    GAME_STATE_UNK_25 = (1 << 25),
};

struct CpuSeqData
{
    /* 00 */ STRUCT_PAD(0x00, 0x04);
    /* 04 */ u8 unk_04;
};

class UnkStruct_02006604
{
public:
    STRUCT_PAD(0x00, 0x08);

    UnkStruct_02006604(const char * name, AbstCtrl * ctrl);
    ~UnkStruct_02006604();

    void _02006638(AbstCtrl *);
    void _02006670(void);
    void _02006694(s32);
    void _020066ec(s32);
    void _02006714(s32, s32, s32);
    void _02006808(s32, s32, s32);
    void _02006a08(s32, s32, s32);
    s32 _02006b0c(void);
    u8 * _02006b18(void);
    void * _02006b24(void);
};

struct UnkStruct_02196f0c
{
    /* 00 */ struct MapData * pCurrentMap;
    /* 04 */ FlagManager * flagMgr;
    /* 08 */ ValueManager * valueMgr;
    /* 0C */ u32 state;
    /* 10 */ u32 unk_10;
    /* 14 */ u32 unk_14;

    inline u8 IsBattlePrep(void)
    {
        return this->state & GAME_STATE_BATTLE_PREP ? TRUE : FALSE;
    }
};

struct UnkStruct_021974fc
{
    struct Unit * unk_00; // active unit
    u32 unk_04; // ??
    u32 unk_08; // terrain
    u32 unk_0c;
    u8 unk_10; // top screen hud mode (1 = stat screen; 2 = minimap)
    u8 unk_11;
    u8 unk_12;
    STRUCT_PAD(0x13, 0x1C);
};

#define WIRELESS_RECORD_COUNT 20

struct WirelessRecord
{
    /* 00 */ char unk_00[0x24];
    /* 24 */ char unk_24[0x24];
    /* 48 */ u8 unk_48;
    /* 49 */ u8 unk_49;
    /* 4A */ u8 unk_4a;
    /* 4B */ u8 unk_4b;
};

class UnkStruct_02196f18
{
public:
    /* 000 */ FlagManager * unk_000;
    /* 004 */ struct WirelessRecord records[WIRELESS_RECORD_COUNT];
    /* 5F4 */ s32 unk_5f4;
    /* 5F8 */ s32 unk_5f8;
    /* 5FC */ u8 recordCount;
    /* 5FD */ STRUCT_PAD(0x5FD, 0x600);

    inline struct WirelessRecord * GetRecord(s32 i)
    {
        return &this->records[i];
    }
};

struct UnkStruct_020e3ca0
{
    STRUCT_PAD(0x00, 0x14);
};

enum
{
    WIRELESS_MODE_LOCAL = 0,
    WIRELESS_MODE_WFC_PLAY_ANYONE = 1,
    WIRELESS_MODE_WFC_PLAY_FRIEND = 2,
    WIRELESS_MODE_PRACTICE = 3,
};

struct WirelessSettings_00_348
{
    /* 00 */ STRUCT_PAD(0x00, 0x20);
    /* 20 */ u16 unk_20;
    /* 22 */ STRUCT_PAD(0x22, 0x24);
    /* 24 */ s8 unk_24;
    /* 25 */ s8 unk_25;
    /* 26 */ s8 unk_26;
    /* 27 */ s8 unk_27;
};

struct WirelessSettings_00
{
    /* 000 */ Unit unk_000[5];
    /* 348 */ struct WirelessSettings_00_348 unk_348[0x19];
    /* 730 */ u8 unk_730[0x24];
    /* 754 */ u8 unk_754;
    /* 755 */ u8 unk_755;
    /* 756 */ u8 unk_756;
    /* 757 */ u8 unk_757;
};

class WirelessSettings
{
public:
    /* 00 */ WirelessSettings_00 * unk_00;
    /* 04 */ s8 mode;
    /* 05 */ u8 unk_05;
    /* 06 */ u8 unk_06; // faction?
    /* 07 */ s8 unk_07;
    /* 08 */ u8 unk_08;
    /* 09 */ u8 fogActive;
    /* 0A */ u8 turnLimit;
    /* 0B */ u8 unk_0b;
    /* 0C */ u32 timeLimit; // in seconds
    /* 10 */ u8 cardsAllowed;
    /* 11 */ u8 unk_11;
    /* 12 */ u8 unk_12;
    /* 13 */ u8 unk_13;
    /* 14 */ u8 unk_14;
    /* 15 */ u8 unk_15;
    /* 16 */ STRUCT_PAD(0x16, 0x17);
    /* 17 */ u8 unk_17;

    WirelessSettings()
    {
        this->unk_00 = NULL;
        this->unk_06 = 0;
    }

    inline u8 CheckUnk00(void)
    {
        return (this->unk_00 != NULL) & 0xFF;
    }

    inline BOOL IsWifiPlayAnyoneMode(void)
    {
        return this->mode == WIRELESS_MODE_WFC_PLAY_ANYONE;
    }

    inline BOOL IsPracticeMode(void)
    {
        return this->mode == WIRELESS_MODE_PRACTICE;
    }

    inline BOOL _02022b50(void)
    {
        return this->unk_07 == 0;
    }

    inline BOOL _02022b10(void)
    {
        return this->unk_07 == 2;
    }
};

enum
{
    MESSAGE_SPEED_SLOW = 0,
    MESSAGE_SPEED_NORMAL = 1,
    MESSAGE_SPEED_FAST = 2,
    MESSAGE_SPEED_MAX = 3,
};

enum
{
    CONTROL_SETTINGS_BUTTONS = 0,
    CONTROL_SETTINGS_AUTO = 1,
    CONTROL_SETTINGS_STYLUS = 2,
};

enum
{
    GAME_SPEED_NORMAL = 0,
    GAME_SPEED_MANUAL = 1,
    GAME_SPEED_FAST = 2,
};

enum
{
    ANIMATIONS_OFF = 0,
    ANIMATIONS_ON = 1,
    ANIMATIONS_BY_UNIT = 2,
};

enum
{
    SKIP_ENEMY_ACTIONS_NONE = 0,
    SKIP_ENEMY_ACTIONS_MOVEMENT = 1,
    SKIP_ENEMY_ACTIONS_ALL = 2,
};

enum
{
    SOUND_OUTPUT_STEREO = 0,
    SOUND_OUTPUT_MONO = 1,
    SOUND_OUTPUT_SURROUND = 2, // en_system has an unused "MCサラウンド" (Surround) label; no menu sets it
};

struct UnkStruct_02196f24
{
    /* 00 */ u8 gameSpeed;
    /* 01 */ u8 messageSpeed;
    /* 02 */ u8 autoCursorEnabled;
    /* 03 */ u8 autoEndTurnsEnabled;
    /* 04 */ u8 controlSettings;
    /* 05 */ u8 skipEnemyActions;
    /* 06 */ u8 animations;
    /* 07 */ u8 enableBgm;
    /* 08 */ u8 enableSoundEffects;
    /* 09 */ u8 gridThickness;
    /* 0A */ s8 mapBrightness;
    /* 0B */ u8 soundChannels;
    /* 0C */ u8 enableTutorials;
    /* 0D */ u8 enableHelpCaptions;
    /* 0E */ u8 enableHpGauges;
    /* 0F */ u8 unk_0f; // loaded from save version 6 on, always saved as 0
};

#define CHAPTER_LOG_COUNT 48

struct ChapterLogEntry
{
    /* 00 */ s32 unk_00;
    /* 04 */ u8 mapIndex;
    /* 05 */ STRUCT_PAD(0x05, 0x06);
    /* 06 */ u16 unk_06;
};

class UnkStruct_02196f20
{
public:
    /* 000 */ struct ChapterLogEntry chapterLog[CHAPTER_LOG_COUNT];
    /* 180 */ FlagManager * flagMgr;
    /* 184 */ u32 playTime;
    /* 188 */ u32 unk_188;
    /* 18C */ u32 elapsedFrames;
    /* 190 */ s32 gold;
    /* 194 */ u32 randomSt;
    /* 198 */ u8 unk_198;
    /* 199 */ u8 difficulty;
    /* 19A */ u8 unk_19a;
    /* 19B */ u8 unk_19b;
    /* 19C */ s8 unk_19c;
    /* 19D */ u8 unk_19d;
    /* 19E */ u8 unk_19e;
    /* 19F */ s8 unk_19f;
    /* 1A0 */ u8 chapterLogCount;
    /* 1A1 */ u8 unk_1a1;
    STRUCT_PAD(0x1A2, 0x1A4);

    inline struct ChapterLogEntry * GetChapterLogEntry(s32 i)
    {
        return &this->chapterLog[i];
    }

    inline s32 GetDifficulty(void)
    {
        return this->difficulty;
    }

    inline s32 GetDifficultyWeaponLevel(void)
    {
        s32 difficulty;
        s32 wlvl;

        difficulty = this->difficulty;

        if (difficulty >= DIFFICULTY_MERCILESS)
        {
            wlvl = gFE11Database->pWeaponLevel[0];
        }
        else if (difficulty >= DIFFICULTY_SAVAGE)
        {
            wlvl = gFE11Database->pWeaponLevel[1];
        }
        else
        {
            wlvl = difficulty >= DIFFICULTY_HARD ? gFE11Database->pWeaponLevel[2] : 0;
        }

        return wlvl;
    }
};

struct UnkStruct_02196f1c
{
    /* 00 */ FlagManager * flagMgr;
    /* 04 */ u32 unk_04;
    /* 08 */ u8 unk_08; // 1 after a reset, 0 after a save or load
    /* 09 */ u8 unk_09;
    /* 0A */ u8 unk_0a;
    /* 0B */ u8 unk_0b;
    /* 0C */ u8 roundCount;
    /* 0D */ u8 unk_0d; // copy of UnkStruct_02196f24::soundChannels
    /* 0E */ STRUCT_PAD(0x0E, 0x10);
};

class UnkStruct_021e3340
{
public:
    u8 unk_00;
    s8 unk_01;
    u8 unk_02;
    u8 unk_03;
    s8 unk_04;
    s8 unk_05;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08;
    u8 unk_09;
    STRUCT_PAD(0x0A, 0x0C);

    inline BOOL Check_02()
    {
        return this->unk_02 != -1;
    }
};

#endif // UNKNOWN_TYPES_HPP
