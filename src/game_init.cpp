#include "global.h"

#include "unknown_data.h"
#include "unknown_funcs.h"

#include "unknown_types.hpp"

#include "database.hpp"
#include "game_init.hpp"
#include "hardware.hpp"
#include "map.hpp"
#include "save.hpp"
#include "sound_manager.hpp"
#include "state_manager.hpp"

UnkStruct_02196f20 * data_02196f20;
UnkStruct_02196f1c * data_02196f1c;
UnkStruct_02196f18 * data_02196f18;
UnkStruct_02196f24 * data_02196f24;

EC void InitOptions(void)
{
    ResetOptions();
    return;
}

EC void ResetOptions(void)
{
    data_02196f24->gameSpeed = GAME_SPEED_MANUAL;
    data_02196f24->messageSpeed = MESSAGE_SPEED_NORMAL;
    data_02196f24->autoCursorEnabled = TRUE;
    data_02196f24->autoEndTurnsEnabled = TRUE;
    data_02196f24->controlSettings = CONTROL_SETTINGS_AUTO;
    data_02196f24->skipEnemyActions = SKIP_ENEMY_ACTIONS_NONE;
    data_02196f24->animations = ANIMATIONS_ON;
    data_02196f24->enableBgm = TRUE;
    data_02196f24->enableSoundEffects = TRUE;
    data_02196f24->gridThickness = 0;
    data_02196f24->mapBrightness = 0;
    data_02196f24->soundChannels = SOUND_OUTPUT_STEREO;
    ApplySoundOutput();
    data_02196f24->enableTutorials = TRUE;
    data_02196f24->enableHelpCaptions = TRUE;
    data_02196f24->enableHpGauges = TRUE;
    data_02196f24->unk_0f = 0;
    return;
}

EC void InitPlayData(void)
{
    data_02196f20->flagMgr = new FlagManager(64);
    ResetPlayData();
    return;
}

EC void ResetPlayData(void)
{
    s32 i;

    data_02196f20->flagMgr->func_020492a0();
    data_02196f20->playTime = 0;
    data_02196f20->unk_188 = 0;
    data_02196f20->elapsedFrames = gElapsedFrames;
    data_02196f20->gold = 0;
    data_02196f20->difficulty = DIFFICULTY_NORMAL;
    data_02196f20->unk_19a = 0;
    data_02196f20->unk_19b = 1;
    data_02196f20->unk_19c = -1;
    data_02196f20->unk_19d = 0;
    data_02196f20->unk_19e = 0;
    data_02196f20->unk_19f = -1;
    data_02196f20->randomSt = Random_GetState();
    data_02196f20->chapterLogCount = 0;

    for (i = 0; i < CHAPTER_LOG_COUNT; i++)
    {
        data_02196f20->GetChapterLogEntry(i)->mapIndex = 0;
        data_02196f20->GetChapterLogEntry(i)->unk_06 = 0;
        data_02196f20->GetChapterLogEntry(i)->unk_00 = 0;
    }

    return;
}

EC void InitGlobalData(void)
{
    data_02196f1c->flagMgr = new FlagManager(256);
    ResetGlobalData();
    return;
}

EC void ResetGlobalData(void)
{
    data_02196f1c->flagMgr->func_020492a0();
    data_02196f1c->unk_08 = 1;
    data_02196f1c->unk_04 = 0;
    data_02196f1c->unk_09 = 0;
    data_02196f1c->unk_0a = 0;
    data_02196f1c->unk_0b = 1;
    data_02196f1c->roundCount = 0;
    data_02196f1c->unk_0d = 0;
    return;
}

EC void InitWirelessRecords(void)
{
    data_02196f18->unk_000 = new FlagManager(32);
    ResetWirelessRecords();
    return;
}

EC void ResetWirelessRecords(void)
{
    s32 i;

    data_02196f18->unk_000->func_020492a0();
    data_02196f18->unk_5f4 = 0;
    data_02196f18->unk_5f8 = 0;
    data_02196f18->recordCount = 0;

    for (i = 0; i < WIRELESS_RECORD_COUNT; i++)
    {
        func_020a5824(data_02196f18->GetRecord(i)->unk_00, 0, sizeof(data_02196f18->GetRecord(i)->unk_00));
        func_020a5824(data_02196f18->GetRecord(i)->unk_24, 0, sizeof(data_02196f18->GetRecord(i)->unk_24));
        data_02196f18->GetRecord(i)->unk_48 = 0;
        data_02196f18->GetRecord(i)->unk_49 = 0;
        data_02196f18->GetRecord(i)->unk_4a = 0;
        data_02196f18->GetRecord(i)->unk_4b = 0;
    }

    return;
}

EC s32 func_02025060(void)
{
    s32 i;
    u32 mask;

    mask = 0;

    while (func_0201f690())
    {
        OS_WaitIrq(1, 1);
    }

    if (!func_0201f680())
    {
        return 0;
    }

    for (i = 0; i < 25; i++)
    {
        if (func_0201f760(i) && func_0201f794(i))
        {
            mask |= 1 << func_0201f6dc(i)->unk_10;
        }
    }

    for (i = 0; i < 32; i++)
    {
        if (!(mask & (1 << i)) && !(data_02196f1c->unk_04 & (1 << i)))
        {
            return i;
        }
    }

    return i;
}

EC void AddChapterLogEntry(void)
{
    s32 count;

    count = data_02196f20->chapterLogCount;

    if (count >= CHAPTER_LOG_COUNT)
    {
        return;
    }

    data_02196f20->chapterLog[count].unk_00 = data_02196f20->playTime - data_02196f20->unk_188;
    data_02196f20->chapterLog[count].mapIndex = GetMapDBIndex(data_02196f0c->pCurrentMap);
    data_02196f20->chapterLog[count].unk_06 = data_02196f20->unk_1a1;
    data_02196f20->chapterLogCount = count + 1;
    return;
}

EC void IncRoundCount(void)
{
    s32 count;

    if (data_02196f1c->unk_04 & data_02196f20->unk_198)
    {
        return;
    }

    data_02196f1c->unk_04 |= data_02196f20->unk_198;

    count = data_02196f1c->roundCount;

    if (count < 99)
    {
        data_02196f1c->roundCount = count + 1;
    }

    return;
}

EC void SetBgmEnabled(BOOL on)
{
    s32 bgmId;

    data_02196f24->enableBgm = on;

    if (on)
    {
        bgmId = GetMapBgmId(data_ov000_021e3324->phase);

        if (bgmId != -1)
        {
            gSoundManager->unk_a4->vfunc_30(bgmId, 0, 0);
        }
    }
    else
    {
        gSoundManager->unk_a4->vfunc_38(0x20);
    }

    return;
}

EC void SetSoundEffectsEnabled(BOOL on)
{
    data_02196f24->enableSoundEffects = on;
    return;
}

EC void SetSoundOutput(s32 output)
{
    data_02196f24->soundChannels = output;
    data_02196f1c->unk_0d = output;
    ApplySoundOutput();
    return;
}

EC void ApplySoundOutput(void)
{
    switch (data_02196f24->soundChannels)
    {
        case SOUND_OUTPUT_STEREO:
            func_0201631c(0);
            func_020980b0(0);
            break;

        case SOUND_OUTPUT_MONO:
            func_0201631c(0);
            func_020980b0(1);
            break;

        case SOUND_OUTPUT_SURROUND:
            func_0201631c(1);
            func_020980b0(0);
            break;
    }

    return;
}

EC BOOL IsAccelerated(void)
{
    if (data_02196f24->gameSpeed == GAME_SPEED_FAST)
    {
        return TRUE;
    }

    if ((gKeySt->held & KEY_BUTTON_A) && data_02196f24->gameSpeed == GAME_SPEED_MANUAL)
    {
        return TRUE;
    }

    return FALSE;
}

EC void AddWirelessRecord(void)
{
    s32 i;
    s32 count;
    s32 next;
    char * name;

    if (!gWirelessSettings->CheckUnk00())
    {
        return;
    }

    count = data_02196f18->recordCount;

    if (data_02196f18->unk_5f4 < 9999)
    {
        data_02196f18->unk_5f4++;
    }

    if (gWirelessSettings->_02022b50())
    {
        if (data_02196f18->unk_5f8 < 9999)
        {
            data_02196f18->unk_5f8++;
        }
    }

    if (count >= WIRELESS_RECORD_COUNT)
    {
        for (i = 0; i < WIRELESS_RECORD_COUNT - 1; i++)
        {
            next = i + 1;
            func_020b6d18(
                data_02196f18->GetRecord(i)->unk_00, data_02196f18->GetRecord(next)->unk_00,
                sizeof(data_02196f18->GetRecord(i)->unk_00));
            func_020b6d18(
                data_02196f18->GetRecord(i)->unk_24, data_02196f18->GetRecord(next)->unk_24,
                sizeof(data_02196f18->GetRecord(i)->unk_24));
            data_02196f18->GetRecord(i)->unk_48 = data_02196f18->GetRecord(next)->unk_48;
            data_02196f18->GetRecord(i)->unk_49 = data_02196f18->GetRecord(next)->unk_49;
            data_02196f18->GetRecord(i)->unk_4a = data_02196f18->GetRecord(next)->unk_4a;
            data_02196f18->GetRecord(i)->unk_4b = data_02196f18->GetRecord(next)->unk_4b;
        }

        count--;
    }

    name = func_02021410(gWirelessSettings->unk_06)->unk_730;
    func_020b6d18(data_02196f18->GetRecord(count)->unk_00, name, sizeof(data_02196f18->GetRecord(count)->unk_00));
    name = func_02021410((gWirelessSettings->unk_06 + 1) & 1)->unk_730;
    func_020b6d18(data_02196f18->GetRecord(count)->unk_24, name, sizeof(data_02196f18->GetRecord(count)->unk_24));
    data_02196f18->GetRecord(count)->unk_48 = gWirelessSettings->unk_13;
    data_02196f18->GetRecord(count)->unk_49 = gWirelessSettings->unk_14;
    data_02196f18->GetRecord(count)->unk_4a = gWirelessSettings->unk_15;
    data_02196f18->GetRecord(count)->unk_4b = gWirelessSettings->_02022b50() ? 1 : 2;
    data_02196f18->recordCount = count + 1;
    return;
}

EC void GetSaveSlotHeader(struct SaveSlotHeader * header, BOOL withTurn)
{
    header->unk_00 = 0;
    header->unk_04 = data_02196f20->playTime;
    header->unk_08 = data_02196f20->unk_198;
    header->mapIndex = GetMapDBIndex(data_02196f0c->pCurrentMap);

    if (withTurn)
    {
        header->turn = data_ov000_021e3324->turn;
    }

    header->difficulty = data_02196f20->difficulty;
    header->unk_0d = (data_02196f0c->state & GAME_STATE_UNK_4) != 0;
    header->unk_0e = (data_02196f0c->state & GAME_STATE_UNK_21) != 0;
    return;
}

/* NONMATCHING */
EC void SaveOptions(SaveBuffer * buf)
{
    buf->WriteByte(data_02196f24->gameSpeed);
    buf->WriteByte(data_02196f24->messageSpeed);
    buf->WriteByte(data_02196f24->autoCursorEnabled);
    buf->WriteByte(data_02196f24->autoEndTurnsEnabled);
    buf->WriteByte(data_02196f24->controlSettings);
    buf->WriteByte(data_02196f24->skipEnemyActions);
    buf->WriteByte(data_02196f24->animations);
    buf->WriteByte(data_02196f24->enableBgm);
    buf->WriteByte(data_02196f24->enableSoundEffects);
    buf->WriteByte(data_02196f24->gridThickness);
    buf->WriteByte(data_02196f24->mapBrightness);
    buf->WriteByte(data_02196f24->soundChannels);
    buf->WriteByte(data_02196f24->enableTutorials);
    buf->WriteByte(data_02196f24->enableHelpCaptions);
    buf->WriteByte(data_02196f24->enableHpGauges);
    buf->WriteByte(0);
    return;
}

/* NONMATCHING */
EC void LoadOptions(SaveBuffer * buf, s32 version)
{
    data_02196f24->gameSpeed = buf->ReadByte();
    data_02196f24->messageSpeed = buf->ReadByte();
    data_02196f24->autoCursorEnabled = buf->ReadByte();
    data_02196f24->autoEndTurnsEnabled = buf->ReadByte();
    data_02196f24->controlSettings = buf->ReadByte();
    data_02196f24->skipEnemyActions = buf->ReadByte();
    data_02196f24->animations = buf->ReadByte();
    data_02196f24->enableBgm = buf->ReadByte();
    data_02196f24->enableSoundEffects = buf->ReadByte();
    data_02196f24->gridThickness = buf->ReadByte();
    data_02196f24->mapBrightness = buf->ReadByte();
    data_02196f24->soundChannels = buf->ReadByte();
    SetSoundOutput(data_02196f24->soundChannels);
    data_02196f24->enableTutorials = buf->ReadByte();

    if (version >= 3)
    {
        data_02196f24->enableHelpCaptions = buf->ReadByte();
        data_02196f24->enableHpGauges = buf->ReadByte();
    }

    if (version >= 6)
    {
        data_02196f24->unk_0f = buf->ReadByte();
    }

    return;
}

/* NONMATCHING */
EC void SavePlayData(SaveBuffer * buf)
{
    s32 i;

    data_02196f20->flagMgr->SaveFlags(buf);
    buf->WriteWord(data_02196f20->playTime);
    buf->WriteWord(data_02196f20->unk_188);
    buf->WriteWord(data_02196f20->gold);
    buf->WriteByte(data_02196f20->unk_198);
    buf->WriteByte(data_02196f20->difficulty);
    buf->WriteByte(data_02196f20->unk_19a);
    buf->WriteByte(data_02196f20->unk_19b);
    buf->WriteByte(data_02196f20->unk_19c);
    buf->WriteByte(data_02196f20->unk_19d);
    buf->WriteByte(data_02196f20->unk_19e);
    buf->WriteByte(data_02196f20->unk_19f);
    buf->WriteWord(data_02196f20->randomSt);
    buf->WriteByte(data_02196f20->chapterLogCount);

    for (i = 0; i < data_02196f20->chapterLogCount; i++)
    {
        buf->WriteWord(data_02196f20->GetChapterLogEntry(i)->unk_00);
        buf->WriteByte(data_02196f20->GetChapterLogEntry(i)->mapIndex);
        buf->WriteShort(data_02196f20->GetChapterLogEntry(i)->unk_06);
    }

    return;
}

/* NONMATCHING */
EC void LoadPlayData(SaveBuffer * buf, s32 version)
{
    s32 i;

    if (version >= 5)
    {
        data_02196f20->flagMgr->LoadFlags(buf);
    }
    else if (version >= 4)
    {
        data_02196f20->flagMgr->LoadFlags(buf, 64);
    }
    else
    {
        buf->unk_04 += 24;
    }

    data_02196f20->playTime = buf->ReadWord();
    data_02196f20->unk_188 = buf->ReadWord();
    data_02196f20->elapsedFrames = gElapsedFrames;
    data_02196f20->gold = buf->ReadWord();
    data_02196f20->unk_198 = buf->ReadByte();

    if (version >= 7)
    {
        data_02196f20->difficulty = buf->ReadByte();
    }

    data_02196f20->unk_19a = buf->ReadByte();
    data_02196f20->unk_19b = buf->ReadByte();

    if (version >= 1)
    {
        data_02196f20->unk_19c = buf->ReadByte();
    }

    data_02196f20->unk_19d = buf->ReadByte();
    data_02196f20->unk_19e = buf->ReadByte();

    if (version >= 2)
    {
        data_02196f20->unk_19f = buf->ReadByte();
        data_02196f20->randomSt = buf->ReadWord();
    }

    data_02196f20->chapterLogCount = buf->ReadByte();

    for (i = 0; i < data_02196f20->chapterLogCount; i++)
    {
        data_02196f20->GetChapterLogEntry(i)->unk_00 = buf->ReadWord();
        data_02196f20->GetChapterLogEntry(i)->mapIndex = buf->ReadByte();
        data_02196f20->GetChapterLogEntry(i)->unk_06 = buf->ReadShort();
    }

    return;
}

EC void func_02026074(SaveBuffer * buf)
{
    buf->WriteByte(data_02196f1c->unk_09);
    return;
}

EC void func_0202609c(SaveBuffer * buf)
{
    data_02196f1c->unk_09 = buf->ReadByte();
    return;
}

EC void SaveGlobalData(SaveBuffer * buf)
{
    data_02196f1c->flagMgr->SaveFlags(buf);
    buf->WriteWord(data_02196f1c->unk_04);
    buf->WriteByte(data_02196f1c->unk_09);
    buf->WriteByte(data_02196f1c->unk_0a);
    buf->WriteByte(data_02196f1c->unk_0b);
    buf->WriteByte(data_02196f1c->roundCount);
    buf->WriteByte(data_02196f1c->unk_0d);
    data_02196f1c->unk_08 = 0;
    return;
}

EC void LoadGlobalData(SaveBuffer * buf, s32 version)
{
    if (version >= 2)
    {
        data_02196f1c->flagMgr->LoadFlags(buf);
    }
    else if (version >= 1)
    {
        data_02196f1c->flagMgr->LoadFlags(buf, 192);
    }
    else
    {
        buf->unk_04 += 4;
    }

    data_02196f1c->unk_04 = buf->ReadWord();
    data_02196f1c->unk_09 = buf->ReadByte();

    if (version >= 3)
    {
        data_02196f1c->unk_0a = buf->ReadByte();
        data_02196f1c->unk_0b = buf->ReadByte();
    }

    data_02196f1c->roundCount = buf->ReadByte();
    data_02196f1c->unk_0d = buf->ReadByte();
    SetSoundOutput(data_02196f1c->unk_0d);
    data_02196f1c->unk_08 = 0;
    return;
}

EC void SaveWirelessRecords(SaveBuffer * buf)
{
    s32 i;

    data_02196f18->unk_000->SaveFlags(buf);
    buf->WriteWord(data_02196f18->unk_5f4);
    buf->WriteWord(data_02196f18->unk_5f8);
    buf->WriteByte(data_02196f18->recordCount);

    for (i = 0; i < WIRELESS_RECORD_COUNT; i++)
    {
        func_020a58b8(data_02196f18->GetRecord(i)->unk_00, buf->unk_04, sizeof(data_02196f18->GetRecord(i)->unk_00));
        buf->unk_04 += sizeof(data_02196f18->GetRecord(i)->unk_00);
        func_020a58b8(data_02196f18->GetRecord(i)->unk_24, buf->unk_04, sizeof(data_02196f18->GetRecord(i)->unk_24));
        buf->unk_04 += sizeof(data_02196f18->GetRecord(i)->unk_24);
        buf->WriteByte(data_02196f18->GetRecord(i)->unk_48);
        buf->WriteByte(data_02196f18->GetRecord(i)->unk_49);
        buf->WriteByte(data_02196f18->GetRecord(i)->unk_4a);
        buf->WriteByte(data_02196f18->GetRecord(i)->unk_4b);
    }

    return;
}

EC void LoadWirelessRecords(SaveBuffer * buf, s32 version)
{
    s32 i;

    if (version >= 1)
    {
        data_02196f18->unk_000->LoadFlags(buf);
    }
    else
    {
        data_02196f18->unk_000->LoadFlags(buf, 32);
    }

    data_02196f18->unk_5f4 = buf->ReadWord();
    data_02196f18->unk_5f8 = buf->ReadWord();
    data_02196f18->recordCount = buf->ReadByte();

    for (i = 0; i < WIRELESS_RECORD_COUNT; i++)
    {
        if (version >= 2)
        {
            func_020a58b8(
                buf->unk_04, data_02196f18->GetRecord(i)->unk_00, sizeof(data_02196f18->GetRecord(i)->unk_00));
            buf->unk_04 += sizeof(data_02196f18->GetRecord(i)->unk_00);
        }
        else
        {
            func_020a58b8(buf->unk_04, data_02196f18->GetRecord(i)->unk_00, 20);
            buf->unk_04 += 20;
        }

        if (version >= 2)
        {
            func_020a58b8(
                buf->unk_04, data_02196f18->GetRecord(i)->unk_24, sizeof(data_02196f18->GetRecord(i)->unk_24));
            buf->unk_04 += sizeof(data_02196f18->GetRecord(i)->unk_24);
        }
        else
        {
            func_020a58b8(buf->unk_04, data_02196f18->GetRecord(i)->unk_24, 20);
            buf->unk_04 += 20;
        }

        data_02196f18->GetRecord(i)->unk_48 = buf->ReadByte();
        data_02196f18->GetRecord(i)->unk_49 = buf->ReadByte();
        data_02196f18->GetRecord(i)->unk_4a = buf->ReadByte();
        data_02196f18->GetRecord(i)->unk_4b = buf->ReadByte();
    }

    return;
}
