#include "global.h"

#include <new>

#include "button.hpp"
#include "config_menu.hpp"
#include "menu.hpp"
#include "proc_ex.hpp"

#include "unknown_data.h"
#include "unknown_funcs.h"
#include "unknown_types.hpp"

#define CONFIG_ITEM_COUNT 15

namespace config
{
class CnfItem
{
public:
    /* 00 */ // vtable
    STRUCT_PAD(0x04, 0x14);
    /* 14 */ s32 value;

    /* 00 */ virtual char * GetNameKey(void) = 0;
    /* 04 */ virtual char * GetHelpKey(void) = 0;
    /* 08 */ virtual s32 GetCount(void) = 0;
    /* 0C */ virtual char * GetLabel(s32 index) = 0;
    /* 10 */ virtual BOOL IsSlider(void);
    /* 14 */ virtual void vfunc_14(/* ? */);
    /* 18 */ virtual void vfunc_18(/* ? */);
    /* 1C */ virtual void vfunc_1c(/* ? */);
    /* 20 */ virtual void Load(void) = 0;
    /* 24 */ virtual void Save(void) = 0;
    /* 28 */ virtual void vfunc_28(/* ? */);
    /* 2C */ virtual void vfunc_2c(/* ? */);
    /* 30 */ virtual void vfunc_30(/* ? */);
    /* 34 */ virtual void vfunc_34(/* ? */);
    /* 38 */ virtual void Apply(void);
    /* 3C */ virtual void vfunc_3c(/* ? */);
};

class CnfItemOnOff : public CnfItem
{
public:
    /* 08 */ virtual s32 GetCount(void)
    {
        return 2;
    }

    /* 0C */ virtual char * GetLabel(s32 index)
    {
        static char * sLabels[] = { "MCオン", "MCオフ" };

        return GetText(sLabels[index]);
    }
};

class CnfSliderItem : public CnfItem
{
public:
    /* 0C */ virtual char * GetLabel(s32 index);
    /* 34 */ virtual void vfunc_34(/* ? */);
};

class CI_BattleAnim : public CnfItem
{
public:
    /* 00 */ virtual char * GetNameKey(void);
    /* 04 */ virtual char * GetHelpKey(void);
    /* 08 */ virtual s32 GetCount(void);
    /* 0C */ virtual char * GetLabel(s32 index);
    /* 20 */ virtual void Load(void);
    /* 24 */ virtual void Save(void);
    /* 28 */ virtual void vfunc_28(/* ? */);
    /* 3C */ virtual void vfunc_3c(/* ? */);
};

class CI_GameSpeed : public CnfItem
{
public:
    /* 00 */ virtual char * GetNameKey(void);
    /* 04 */ virtual char * GetHelpKey(void);
    /* 08 */ virtual s32 GetCount(void);
    /* 0C */ virtual char * GetLabel(s32 index);
    /* 20 */ virtual void Load(void);
    /* 24 */ virtual void Save(void);
};

class CI_MessSpeed : public CnfItem
{
public:
    /* 00 */ virtual char * GetNameKey(void);
    /* 04 */ virtual char * GetHelpKey(void);
    /* 08 */ virtual s32 GetCount(void);
    /* 0C */ virtual char * GetLabel(s32 index);
    /* 20 */ virtual void Load(void);
    /* 24 */ virtual void Save(void);
};

class CI_CPTurn : public CnfItem
{
public:
    /* 00 */ virtual char * GetNameKey(void);
    /* 04 */ virtual char * GetHelpKey(void);
    /* 08 */ virtual s32 GetCount(void);
    /* 0C */ virtual char * GetLabel(s32 index);
    /* 20 */ virtual void Load(void);
    /* 24 */ virtual void Save(void);
};

class CI_Control : public CnfItem
{
public:
    /* 00 */ virtual char * GetNameKey(void);
    /* 04 */ virtual char * GetHelpKey(void);
    /* 08 */ virtual s32 GetCount(void);
    /* 0C */ virtual char * GetLabel(s32 index);
    /* 20 */ virtual void Load(void);
    /* 24 */ virtual void Save(void);
};

class CI_AutoCursor : public CnfItemOnOff
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        return "MC_ACUR";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        return "MCH_ACUR";
    }

    /* 20 */ virtual void Load(void)
    {
        this->value = !data_02196f24->autoCursorEnabled;
    }

    /* 24 */ virtual void Save(void)
    {
        data_02196f24->autoCursorEnabled = !this->value;
    }
};

class CI_AutoTurnend : public CnfItemOnOff
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        return "MC_AEND";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        return "MCH_AEND";
    }

    /* 20 */ virtual void Load(void)
    {
        // autoend turns
        this->value = !data_02196f24->unk_03;
    }

    /* 24 */ virtual void Save(void)
    {
        data_02196f24->unk_03 = !this->value;
    }
};

class CI_Sound : public CnfItem
{
public:
    /* 00 */ virtual char * GetNameKey(void);
    /* 04 */ virtual char * GetHelpKey(void);
    /* 08 */ virtual s32 GetCount(void);
    /* 0C */ virtual char * GetLabel(s32 index);
    /* 20 */ virtual void Load(void);
    /* 24 */ virtual void Save(void);
    /* 38 */ virtual void Apply(void);
};

class CI_BGM : public CnfItemOnOff
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        return "MC_BGM";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        return "MCH_BGM";
    }

    /* 20 */ virtual void Load(void)
    {
        this->value = !data_02196f24->enableBgm;
    }

    /* 24 */ virtual void Save(void)
    {
        data_02196f24->enableBgm = !this->value;
    }

    /* 38 */ virtual void Apply(void)
    {
        func_020251cc(!this->value);
    }
};

class CI_SE : public CnfItemOnOff
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        return "MC_SE";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        return "MCH_SE";
    }

    /* 20 */ virtual void Load(void)
    {
        this->value = !data_02196f24->enableSoundEffects;
    }

    /* 24 */ virtual void Save(void)
    {
        data_02196f24->enableSoundEffects = !this->value;
    }

    /* 38 */ virtual void Apply(void)
    {
        func_02025254(!this->value);
    }
};

class CI_Bright : public CnfSliderItem
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        return "MC_BRI";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        return "MCH_BRI";
    }

    /* 08 */ virtual s32 GetCount(void)
    {
        return 15;
    }

    /* 10 */ virtual BOOL IsSlider(void)
    {
        return TRUE;
    }

    /* 20 */ virtual void Load(void)
    {
        this->value = data_02196f24->mapBrightness;
    }

    /* 24 */ virtual void Save(void)
    {
        data_02196f24->mapBrightness = this->value;
    }
};

class CI_Grid : public CnfSliderItem
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        return "MC_GRID";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        return "MCH_GRID";
    }

    /* 08 */ virtual s32 GetCount(void)
    {
        return 15;
    }

    /* 10 */ virtual BOOL IsSlider(void)
    {
        return TRUE;
    }

    /* 20 */ virtual void Load(void)
    {
        this->value = data_02196f24->gridThickness;
    }

    /* 24 */ virtual void Save(void)
    {
        data_02196f24->gridThickness = this->value;
    }
};

class CI_Tut : public CnfItemOnOff
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        return "MC_TUT";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        return "MCH_TUT";
    }

    /* 20 */ virtual void Load(void)
    {
        this->value = !data_02196f24->enableTutorials;
    }

    /* 24 */ virtual void Save(void)
    {
        data_02196f24->enableTutorials = !this->value;
    }
};

class CI_Linehelp : public CnfItemOnOff
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        return "MC_LINE";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        return "MCH_LINE";
    }

    /* 20 */ virtual void Load(void)
    {
        // help captions
        this->value = !data_02196f24->unk_0d;
    }

    /* 24 */ virtual void Save(void)
    {
        data_02196f24->unk_0d = !this->value;
    }
};

class CI_HP : public CnfItemOnOff
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        return "MC_HP";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        return "MCH_HP";
    }

    /* 20 */ virtual void Load(void)
    {
        // HP gauges
        this->value = !data_02196f24->unk_0e;
    }

    /* 24 */ virtual void Save(void)
    {
        data_02196f24->unk_0e = !this->value;
    }
};

class ConfigMenu : public menu::ScrollMenu
{
public:
    STRUCT_PAD(0x80, 0x82);
    /* 82 */ s16 unk_82;
    /* 84 */ s16 unk_84;
    STRUCT_PAD(0x86, 0x88);
    /* 88 */ Button * pButton;

    /* 010 */ virtual void vfunc_10(void);
    /* 044 */ virtual void vfunc_44(/* ? */);
    /* 07C */ virtual s32 vfunc_7c(s32);
    /* 0A0 */ virtual void vfunc_a0(/* ? */);
    /* 0BC */ virtual s32 vfunc_bc(void);
    /* 0EC */ virtual ~ConfigMenu();
};

class ConfigMenuItem : public menu::ScrollMenuItem
{
public:
    /* 04 */ CnfItem * items[CONFIG_ITEM_COUNT];

    /* 08 */ virtual s32 vfunc_08(void);
    /* 10 */ virtual void vfunc_10(s32, s32, s32, s32, s32, s32, s32);
    /* 1C */ virtual s32 vfunc_1c(menu::ScrollMenu *, s32);
    /* 20 */ virtual s32 vfunc_20(s32);
    /* 30 */ virtual void vfunc_30(/* ? */);
    /* 34 */ virtual void vfunc_34(s32);
    /* 44 */ virtual void vfunc_44(/* ? */);
};

class ProcConfig : public ProcEx
{
};

class UIConfig : public ProcEx
{
public:
    STRUCT_PAD(0x38, 0x40);
    /* 40 */ ConfigMenu * pMenu;

    /* 00 */ virtual ~UIConfig();
};
} // namespace config

enum
{
    L_UICONFIG_0 = 0,
    L_UICONFIG_UNIT_LIST = 1,
    L_UICONFIG_END = 99,
};

static config::ConfigMenuItem sConfigMenuItem;

EC void UIConfig_02065ed0(config::UIConfig * proc);
EC void UIConfig_02065f7c(config::UIConfig * proc);
EC void ProcConfig_02066e10(config::ProcConfig * proc);

// clang-format off

struct ProcCmd ProcScr_ProcConfig[] =
{
    PROC_NAME,
    PROC_SLEEP(0),
    PROC_CALL(ProcConfig_02066e10),
    PROC_END
};

struct ProcCmd ProcScr_UIConfig[] =
{
PROC_LABEL(L_UICONFIG_0),
    PROC_SLEEP(0),

    PROC_GOTO(L_UICONFIG_END),

PROC_LABEL(L_UICONFIG_UNIT_LIST),
    PROC_CALL(UIConfig_02065ed0),
    PROC_CALL(UIConfig_02065f7c),

    PROC_GOTO(L_UICONFIG_0),

PROC_LABEL(L_UICONFIG_END),
    PROC_END
};

// clang-format on

/* NONMATCHING */
EC void UIConfig_02065f7c(config::UIConfig * proc)
{
    proc->pMenu = new config::ConfigMenu();

    sConfigMenuItem.items[0] = new config::CI_BattleAnim();
    sConfigMenuItem.items[1] = new config::CI_GameSpeed();
    sConfigMenuItem.items[2] = new config::CI_MessSpeed();
    sConfigMenuItem.items[3] = new config::CI_CPTurn();
    sConfigMenuItem.items[4] = new config::CI_Control();
    sConfigMenuItem.items[5] = new config::CI_AutoCursor();
    sConfigMenuItem.items[6] = new config::CI_AutoTurnend();
    sConfigMenuItem.items[7] = new config::CI_Tut();
    sConfigMenuItem.items[8] = new config::CI_Linehelp();
    sConfigMenuItem.items[9] = new config::CI_HP();
    sConfigMenuItem.items[10] = new config::CI_Sound();
    sConfigMenuItem.items[11] = new config::CI_BGM();
    sConfigMenuItem.items[12] = new config::CI_SE();
    sConfigMenuItem.items[13] = new config::CI_Bright();
    sConfigMenuItem.items[14] = new config::CI_Grid();

    return;
}

char * config::CnfSliderItem::GetLabel(s32 unused)
{
    return "";
}
