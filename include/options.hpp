#ifndef OPTIONS_HPP
#define OPTIONS_HPP

#include "global.h"

#include "save.hpp"

struct SaveSlotHeader
{
    /* 00 */ u8 unk_00;
    /* 01 */ STRUCT_PAD(0x01, 0x04);
    /* 04 */ s32 unk_04;
    /* 08 */ u8 unk_08;
    /* 09 */ u8 unk_09;
    /* 0A */ u16 unk_0a;
    /* 0C */ u8 unk_0c;
    /* 0D */ u8 unk_0d;
    /* 0E */ u8 unk_0e;
};

EC void InitOptions(void);
EC void ResetOptions(void);
EC void InitPlayData(void);
EC void ResetPlayData(void);
EC void InitGlobalData(void);
EC void ResetGlobalData(void);
EC void InitWirelessRecords(void);
EC void ResetWirelessRecords(void);
EC s32 func_02025060(void);
EC void AddChapterLogEntry(void);
EC void IncRoundCount(void);
EC void SetBgmEnabled(BOOL);
EC void SetSoundEffectsEnabled(BOOL);
EC void SetSoundOutput(s32);
EC void ApplySoundOutput(void);
EC BOOL func_020252fc(void);
EC void AddWirelessRecord(void);
EC void GetSaveSlotHeader(struct SaveSlotHeader *, BOOL);
EC void SaveOptions(struct SaveBuffer *);
EC void LoadOptions(struct SaveBuffer *, s32);
EC void SavePlayData(struct SaveBuffer *);
EC void LoadPlayData(struct SaveBuffer *, s32);
EC void func_02026074(struct SaveBuffer *);
EC void func_0202609c(struct SaveBuffer *);
EC void SaveGlobalData(struct SaveBuffer *);
EC void LoadGlobalData(struct SaveBuffer *, s32);
EC void SaveWirelessRecords(struct SaveBuffer *);
EC void LoadWirelessRecords(struct SaveBuffer *, s32);

#endif // OPTIONS_HPP
