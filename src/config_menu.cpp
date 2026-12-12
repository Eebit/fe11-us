#include "global.h"

#include <new>

#include "button.hpp"
#include "config_menu.hpp"
#include "font.hpp"
#include "gfx_ctrl.hpp"
#include "hardware.hpp"
#include "heap.hpp"
#include "menu.hpp"
#include "proc_ex.hpp"
#include "sound_manager.hpp"

#include "unknown_data.h"
#include "unknown_funcs.h"
#include "unknown_types.hpp"

#include "constants/sounds.h"

EC s32 func_02028e7c(struct Font * self, char * str, s32 tabbed);

#define CONFIG_ITEM_COUNT 15

enum
{
    L_UICONFIG_0 = 0,
    L_UICONFIG_UNIT_LIST = 1,
    L_UICONFIG_END = 99,
};

namespace config
{
class CnfItem
{
public:
    /* 00 */ // vtable
    /* 04 */ s32 labelX[4];
    /* 14 */ s32 value;

    /* 00 */ virtual char * GetNameKey(void) = 0;
    /* 04 */ virtual char * GetHelpKey(void) = 0;
    /* 08 */ virtual s32 GetCount(void) = 0;
    /* 0C */ virtual char * GetLabel(s32 index) = 0;
    /* 10 */ virtual BOOL IsSlider(void);
    /* 14 */ virtual void LayoutLabels(void);
    /* 18 */ virtual s32 GetSliderValueAt(s32 x);
    /* 1C */ virtual s32 GetValueAt(s32 x);
    /* 20 */ virtual void Load(void) = 0;
    /* 24 */ virtual void Save(void) = 0;
    /* 28 */ virtual s32 vfunc_28(menu::ScrollMenu * menu);
    /* 2C */ virtual s32 HandleKeys(menu::ScrollMenu * menu);
    /* 30 */ virtual void HandleTouch(menu::ScrollMenu * menu);
    /* 34 */ virtual void DrawLabels(s32 bg, u16 * tilemap, s32 x, s32 y, s32 tile, s32 pal);
    /* 38 */ virtual void Apply(void);
    /* 3C */ virtual void vfunc_3c(menu::ScrollMenu * menu);

    inline BOOL IsSelected(s32 index)
    {
        return index == this->value;
    }

    inline s32 GetLabelX(s32 index)
    {
        return this->IsSlider() ? 0 : this->labelX[index];
    }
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

    /* NONMATCHING */
    /* 34 */ virtual void DrawLabels(s32 bg, u16 * tilemap, s32 x, s32 y, s32 tile, s32 pal)
    {
        s32 count;
        s32 i;
        s32 value;
        u16 * dst;

        count = this->GetCount();
        x += 10;
        tilemap += y * 32;
        value = this->value;

        tilemap[x] = TILEREF(0x3BD, 1);
        dst = tilemap + x;
        dst[32] = TILEREF(0x3BD, 1) | TILE_VFLIP;
        dst[count] = TILEREF(0x3BD, 1) | TILE_HFLIP;
        dst[count + 32] = TILEREF(0x3BD, 1) | TILE_HFLIP | TILE_VFLIP;

        for (i = 0; i < count - 1; i++)
        {
            if (value <= i)
            {
                dst[i + 1] = TILEREF(0x3BF, 1);
                dst[i + 33] = TILEREF(0x3BF, 1) | TILE_VFLIP;
            }
            else
            {
                dst[i + 1] = TILEREF(0x3BE, 1);
                dst[i + 33] = TILEREF(0x3BE, 1) | TILE_VFLIP;
            }
        }
    }
};

class CI_BattleAnim : public CnfItem
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        return "MC_BTAN";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        return "MCH_BTAN";
    }

    /* 08 */ virtual s32 GetCount(void)
    {
        return 3;
    }

    /* 20 */ virtual void Load(void)
    {
        switch (data_02196f24->animations)
        {
            case ANIMATIONS_ON:
                this->value = 0;
                break;

            case ANIMATIONS_OFF:
                this->value = 1;
                break;

            case ANIMATIONS_BY_UNIT:
                this->value = 2;
                break;
        }
    }

    /* 24 */ virtual void Save(void)
    {
        u8 setting;

        switch (this->value)
        {
            case 0:
                setting = ANIMATIONS_ON;
                break;

            case 1:
                setting = ANIMATIONS_OFF;
                break;

            case 2:
                setting = ANIMATIONS_BY_UNIT;
                break;
        }

        data_02196f24->animations = setting;
    }

    /* 28 */ virtual s32 vfunc_28(menu::ScrollMenu * menu)
    {
        if (this->value == 2)
        {
            if (!gTouchSt->unk_15 ||
                (static_cast<s32>(gTouchSt->unk_00) >= 160 && static_cast<s32>(gTouchSt->unk_00) <= 192))
            {
                Proc_Goto(menu->unk_18->proc_parent, L_UICONFIG_UNIT_LIST, 0);
                func_02006398(GetGfxEngineA(), -16, 8, menu->unk_18);
                func_02006398(GetGfxEngineB(), -16, 8, menu->unk_18);
                return MENU_ACTION_x40 | MENU_ACTION_x1;
            }
        }

        return 0;
    }

    /* 0C */ virtual char * GetLabel(s32 index)
    {
        static char * sLabels[] = { "MCオン", "MCオフ", "MC個別" };

        return GetText(sLabels[index]);
    }

    /* 3C */ virtual void vfunc_3c(menu::ScrollMenu * menu)
    {
        s32 frame;
        s32 x;
        ScreenState * saved;

        if (menu->unk_1c[menu->unk_52 * menu->unk_5d + menu->unk_54] != 0 || this->value != 2)
        {
            return;
        }

        frame = ((gAnimClock >> 3) & 1) * 4;
        x = (this->GetLabelX(2) + 14) * 8 + func_02028e7c(data_021970c4, this->GetLabel(2), 0);

        saved = gpActiveScreenSt;
        gpActiveScreenSt = IsAddressInVramRange(gObjCtrl_EngineA->pScreenSt->objVram) ? gpMainScreenSt : gpSubScreenSt;
        func_01ffc404(x & 0x1FF, 56, 0x6104 + frame, Sprite_16x16, 0);
        gpActiveScreenSt = saved;
    }
};

class CI_GameSpeed : public CnfItem
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        return "MC_GS";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        return "MCH_GS";
    }

    /* 08 */ virtual s32 GetCount(void)
    {
        return 3;
    }

    /* 0C */ virtual char * GetLabel(s32 index)
    {
        static char * sLabels[] = { "MC普通", "MC速い", "MC手動" };

        return GetText(sLabels[index]);
    }

    /* 20 */ virtual void Load(void)
    {
        switch (data_02196f24->gameSpeed)
        {
            case GAME_SPEED_NORMAL:
                this->value = 0;
                break;

            case GAME_SPEED_FAST:
                this->value = 1;
                break;

            case GAME_SPEED_MANUAL:
                this->value = 2;
                break;
        }
    }

    /* 24 */ virtual void Save(void)
    {
        u8 setting;

        switch (this->value)
        {
            case 0:
                setting = GAME_SPEED_NORMAL;
                break;

            case 1:
                setting = GAME_SPEED_FAST;
                break;

            case 2:
                setting = GAME_SPEED_MANUAL;
                break;
        }

        data_02196f24->gameSpeed = setting;
    }
};

class CI_MessSpeed : public CnfItem
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        return "MC_MS";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        return "MCH_MS";
    }

    /* 08 */ virtual s32 GetCount(void)
    {
        return 4;
    }

    /* 0C */ virtual char * GetLabel(s32 index)
    {
        static char * sLabels[] = { "MC遅い", "MC普通", "MC速い", "MC最速" };

        return GetText(sLabels[index]);
    }

    /* 20 */ virtual void Load(void)
    {
        switch (data_02196f24->messageSpeed)
        {
            case MESSAGE_SPEED_SLOW:
                this->value = 0;
                break;

            case MESSAGE_SPEED_NORMAL:
                this->value = 1;
                break;

            case MESSAGE_SPEED_FAST:
                this->value = 2;
                break;

            case MESSAGE_SPEED_MAX:
                this->value = 3;
                break;
        }
    }

    /* 24 */ virtual void Save(void)
    {
        u8 setting;

        switch (this->value)
        {
            case 0:
                setting = MESSAGE_SPEED_SLOW;
                break;

            case 1:
                setting = MESSAGE_SPEED_NORMAL;
                break;

            case 2:
                setting = MESSAGE_SPEED_FAST;
                break;

            case 3:
                setting = MESSAGE_SPEED_MAX;
                break;
        }

        data_02196f24->messageSpeed = setting;
    }
};

class CI_CPTurn : public CnfItem
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        return "MC_CPU";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        return "MCH_CPU";
    }

    /* 08 */ virtual s32 GetCount(void)
    {
        return 3;
    }

    /* 0C */ virtual char * GetLabel(s32 index)
    {
        static char * sLabels[] = { "MCしない", "MC移動のみ", "MCすべて" };

        return GetText(sLabels[index]);
    }

    /* 20 */ virtual void Load(void)
    {
        // skip enemy actions
        switch (data_02196f24->unk_05)
        {
            case SKIP_ENEMY_ACTIONS_NONE:
                this->value = 0;
                break;

            case SKIP_ENEMY_ACTIONS_MOVEMENT:
                this->value = 1;
                break;

            case SKIP_ENEMY_ACTIONS_ALL:
                this->value = 2;
                break;
        }
    }

    /* 24 */ virtual void Save(void)
    {
        u8 setting;

        switch (this->value)
        {
            case 0:
                setting = SKIP_ENEMY_ACTIONS_NONE;
                break;

            case 1:
                setting = SKIP_ENEMY_ACTIONS_MOVEMENT;
                break;

            case 2:
                setting = SKIP_ENEMY_ACTIONS_ALL;
                break;
        }

        data_02196f24->unk_05 = setting;
    }
};

class CI_Control : public CnfItem
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        return "MC_CTRL";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        return "MCH_CTRL";
    }

    /* 08 */ virtual s32 GetCount(void)
    {
        return 3;
    }

    /* 0C */ virtual char * GetLabel(s32 index)
    {
        static char * sLabels[] = { "MCタッチ", "MC切り替え", "MCキーのみ" };

        return GetText(sLabels[index]);
    }

    /* 20 */ virtual void Load(void)
    {
        switch (data_02196f24->controlSettings)
        {
            case CONTROL_SETTINGS_STYLUS:
                this->value = 0;
                break;

            case CONTROL_SETTINGS_AUTO:
                this->value = 1;
                break;

            case CONTROL_SETTINGS_BUTTONS:
                this->value = 2;
                break;
        }
    }

    /* 24 */ virtual void Save(void)
    {
        u8 setting;

        switch (this->value)
        {
            case 0:
                setting = CONTROL_SETTINGS_STYLUS;
                break;

            case 1:
                setting = CONTROL_SETTINGS_AUTO;
                break;

            case 2:
                setting = CONTROL_SETTINGS_BUTTONS;
                break;
        }

        data_02196f24->controlSettings = setting;
    }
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
    /* 00 */ virtual char * GetNameKey(void)
    {
        return "MC_SOUND";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        return "MCH_SOUND";
    }

    /* 08 */ virtual s32 GetCount(void)
    {
        return 2;
    }

    /* 0C */ virtual char * GetLabel(s32 index)
    {
        static char * sLabels[] = { "MCステレオ", "MCモノラル" };

        return GetText(sLabels[index]);
    }

    /* 20 */ virtual void Load(void)
    {
        switch (data_02196f24->soundChannels)
        {
            case SOUND_OUTPUT_STEREO:
                this->value = 0;
                break;

            case SOUND_OUTPUT_MONO:
                this->value = 1;
                break;
        }
    }

    /* 24 */ virtual void Save(void)
    {
        u8 setting;

        switch (this->value)
        {
            case 0:
                setting = SOUND_OUTPUT_STEREO;
                break;

            case 1:
                setting = SOUND_OUTPUT_MONO;
                break;
        }

        data_02196f24->soundChannels = setting;
    }

    /* 38 */ virtual void Apply(void)
    {
        switch (this->value)
        {
            case 0:
                func_02025268(SOUND_OUTPUT_STEREO);
                break;

            case 1:
                func_02025268(SOUND_OUTPUT_MONO);
                break;
        }
    }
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

EC s32 func_02065e84(char * str)
{
    s32 count;

    count = 0;

    while (*str != 0)
    {
        count++;
        str += func_0206e768(str) ? 2 : 1;
    }

    return count;
}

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

void config::CnfItem::LayoutLabels(void)
{
    s32 x;
    s32 count;
    s32 i;

    x = 0;
    this->value = 0;

    count = this->GetCount();
    if (count > 4)
    {
        count = 4;
    }

    for (i = 0; i < count; i++)
    {
        if (!this->IsSlider())
        {
            this->labelX[i] = x;
        }

        x += ALIGN_UP(func_02028e7c(data_021970c4, this->GetLabel(i), 0), 8) / 8 + 1;
    }
}

BOOL config::CnfItem::IsSlider(void)
{
    return FALSE;
}

char * config::CnfSliderItem::GetLabel(s32 unused)
{
    return "";
}

void config::CnfItem::vfunc_3c(menu::ScrollMenu * unused)
{
    return;
}

void config::CnfItem::Apply(void)
{
    return;
}

void config::CnfItem::DrawLabels(s32 bg, u16 * tilemap, s32 x, s32 y, s32 tile, s32 pal)
{
    s32 i;
    s32 labelX;
    Font * font;

    for (i = 0; i < this->GetCount(); i++)
    {
        font = data_021970c4;
        font->colorTable = data_021970cc[this->IsSelected(i) ? MENU_COLOR_WHITE : MENU_COLOR_GRAY];
        labelX = this->GetLabelX(i);
        func_02029480(
            data_021970c4, this->GetLabel(i),
            (u32 *)((u32)gpActiveScreenSt->bgTiles[bg] + ((labelX + 11) * 8 / 8 * 64 + tile * 32)),
            ((this->GetLabelX(i) + 11) * 8) & 7, 0);
    }
}

void config::CnfItem::HandleTouch(menu::ScrollMenu * menu)
{
    s32 old;
    s32 index;

    if (this->IsSlider())
    {
        if (!gTouchSt->unk_12)
        {
            return;
        }
    }
    else if (!gTouchSt->unk_14)
    {
        return;
    }

    old = this->value;
    index = this->GetValueAt(gTouchSt->unk_00);

    if (index < 0)
    {
        return;
    }

    if (old == index)
    {
        return;
    }

    this->value = index;
    this->Apply();
    menu->vfunc_d8();
}

s32 config::CnfItem::GetValueAt(s32 x)
{
    s32 i;

    if (x < 112 || x > 232)
    {
        return -1;
    }

    if (this->IsSlider())
    {
        return this->GetSliderValueAt(x);
    }

    for (i = 0; i < this->GetCount(); i++)
    {
        if (x - 112 > this->GetLabelX(i) * 8 && x - 112 < (this->GetLabelX(i) + func_02065e84(this->GetLabel(i))) * 8)
        {
            return i;
        }
    }

    return -1;
}

s32 config::CnfItem::GetSliderValueAt(s32 x)
{
    x = (x - 112) / 8;

    if (x > this->GetCount() - 1)
    {
        x = this->GetCount() - 1;
    }

    if (x < 0)
    {
        x = 0;
    }

    return x;
}

s32 config::CnfItem::HandleKeys(menu::ScrollMenu * menu)
{
    s32 value;
    s32 old;

    old = this->value;
    value = old;

    if (gKeySt->repeated & KEY_DPAD_LEFT)
    {
        value = old - 1;
    }

    if (gKeySt->repeated & KEY_DPAD_RIGHT)
    {
        value++;
    }

    if (value > this->GetCount() - 1)
    {
        value = this->GetCount() - 1;
    }

    if (value < 0)
    {
        value = 0;
    }

    if (old != value)
    {
        this->value = value;
        this->Apply();

        if (!this->IsSlider())
        {
            if (func_0206ec80(0x10f4))
            {
                gSoundManager->unk_b0->vfunc_28(SE_SYS_CURSOL2_WIN2, 0, 0);
            }
        }

        menu->vfunc_d8();
    }

    return 0;
}

s32 config::CnfItem::vfunc_28(menu::ScrollMenu * unused)
{
    return 0;
}
