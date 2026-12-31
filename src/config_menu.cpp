#include "global.h"

#include <new>

#include "button.hpp"
#include "config_menu.hpp"
#include "font.hpp"
#include "game_init.hpp"
#include "gfx_ctrl.hpp"
#include "hardware.hpp"
#include "heap.hpp"
#include "menu.hpp"
#include "oam.h"
#include "proc_ex.hpp"
#include "sound_manager.hpp"

#include "unknown_data.h"
#include "unknown_funcs.h"
#include "unknown_types.hpp"

#include "constants/sounds.h"

EC s32 func_02028e7c(Font * self, char * str, s32 tabbed);
EC void func_0202b31c(s32, s32, u16, s32, u8, u8);

#define CONFIG_ITEM_COUNT 15
#define CONFIG_LABEL_COUNT 4
#define CONFIG_SLIDER_COUNT 15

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
    /* 04 */ s32 labelX[CONFIG_LABEL_COUNT];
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
        if (this->IsSlider())
        {
            return 0;
        }

        return this->labelX[index];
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
        // "On", "Off"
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
        u8 count;
        s32 i;
        s32 value;
        u16 * dst;

        count = this->GetCount();
        x += 10;
        tilemap += TILEMAP_INDEX(0, y);
        value = this->value;

        tilemap[x] = TILEREF(0x3BD, 1);
        dst = tilemap + x;
        dst[TILEMAP_INDEX(0, 1)] = TILEREF(0x3BD, 1) | TILE_VFLIP;
        dst[count] = TILEREF(0x3BD, 1) | TILE_HFLIP;
        dst[TILEMAP_INDEX(count, 1)] = TILEREF(0x3BD, 1) | TILE_HFLIP | TILE_VFLIP;

        for (i = 0; i < count - 1; i++)
        {
            if (value <= i)
            {
                dst[i + 1] = TILEREF(0x3BF, 1);
                dst[TILEMAP_INDEX(i + 1, 1)] = TILEREF(0x3BF, 1) | TILE_VFLIP;
            }
            else
            {
                dst[i + 1] = TILEREF(0x3BE, 1);
                dst[TILEMAP_INDEX(i + 1, 1)] = TILEREF(0x3BE, 1) | TILE_VFLIP;
            }
        }
    }
};

class CI_BattleAnim : public CnfItem
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        // "Animations"
        return "MC_BTAN";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        // "Turn top-screen combat animations on or off."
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
        // "On", "Off", "By Unit"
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
        func_01ffc404(OAM1_X(x), OAM0_Y(56), OAM2_PAL(6) + OAM2_CHR(0x104) + frame, Sprite_16x16, 0);
        gpActiveScreenSt = saved;
    }
};

class CI_GameSpeed : public CnfItem
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        // "Game Speed"
        return "MC_GS";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        // "Adjust how quickly the game progresses."
        return "MCH_GS";
    }

    /* 08 */ virtual s32 GetCount(void)
    {
        return 3;
    }

    /* 0C */ virtual char * GetLabel(s32 index)
    {
        // "Norm", "Fast", "Manual"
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
        // "Message Speed"
        return "MC_MS";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        // "Adjust how quickly text messages display."
        return "MCH_MS";
    }

    /* 08 */ virtual s32 GetCount(void)
    {
        return 4;
    }

    /* 0C */ virtual char * GetLabel(s32 index)
    {
        // "Slow", "Norm", "Fast", "Max"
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
        // "Skip Enemy Act."
        return "MC_CPU";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        // "Select the enemy actions you'd like to skip."
        return "MCH_CPU";
    }

    /* 08 */ virtual s32 GetCount(void)
    {
        return 3;
    }

    /* 0C */ virtual char * GetLabel(s32 index)
    {
        // "None", "Movement", "All"
        static char * sLabels[] = { "MCしない", "MC移動のみ", "MCすべて" };

        return GetText(sLabels[index]);
    }

    /* 20 */ virtual void Load(void)
    {
        switch (data_02196f24->skipEnemyActions)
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

        data_02196f24->skipEnemyActions = setting;
    }
};

class CI_Control : public CnfItem
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        // "Controls"
        return "MC_CTRL";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        // "Set your preferred control method."
        return "MCH_CTRL";
    }

    /* 08 */ virtual s32 GetCount(void)
    {
        return 3;
    }

    /* 0C */ virtual char * GetLabel(s32 index)
    {
        // "Stylus", "Auto", "Buttons"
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
        // "Autocursor"
        return "MC_ACUR";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        // "Set the cursor to start on Marth each turn."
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
        // "Autoend Turns"
        return "MC_AEND";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        // "Set turns to end once all units have moved."
        return "MCH_AEND";
    }

    /* 20 */ virtual void Load(void)
    {
        this->value = !data_02196f24->autoEndTurnsEnabled;
    }

    /* 24 */ virtual void Save(void)
    {
        data_02196f24->autoEndTurnsEnabled = !this->value;
    }
};

class CI_Sound : public CnfItem
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        // "Sound Output"
        return "MC_SOUND";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        // "Adjust sound-output settings."
        return "MCH_SOUND";
    }

    /* 08 */ virtual s32 GetCount(void)
    {
        return 2;
    }

    /* 0C */ virtual char * GetLabel(s32 index)
    {
        // "Stereo", "Mono"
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
                SetSoundOutput(SOUND_OUTPUT_STEREO);
                break;

            case 1:
                SetSoundOutput(SOUND_OUTPUT_MONO);
                break;
        }
    }
};

class CI_BGM : public CnfItemOnOff
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        // "Music"
        return "MC_BGM";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        // "Turn music on or off."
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
        SetBgmEnabled(!this->value);
    }
};

class CI_SE : public CnfItemOnOff
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        // "Sound Effects"
        return "MC_SE";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        // "Turn sound effects on or off."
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
        SetSoundEffectsEnabled(!this->value);
    }
};

class CI_Bright : public CnfSliderItem
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        // "Map Brightness"
        return "MC_BRI";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        // "Adjust brightness of maps."
        return "MCH_BRI";
    }

    /* 08 */ virtual s32 GetCount(void)
    {
        return CONFIG_SLIDER_COUNT;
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
        // "Grid"
        return "MC_GRID";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        // "Adjust opacity of map grid."
        return "MCH_GRID";
    }

    /* 08 */ virtual s32 GetCount(void)
    {
        return CONFIG_SLIDER_COUNT;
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
        // "Tutorials"
        return "MC_TUT";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        // "Turn in-game tutorials on or off."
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
        // "Help Captions"
        return "MC_LINE";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        // "Turn help captions on or off."
        return "MCH_LINE";
    }

    /* 20 */ virtual void Load(void)
    {
        this->value = !data_02196f24->enableHelpCaptions;
    }

    /* 24 */ virtual void Save(void)
    {
        data_02196f24->enableHelpCaptions = !this->value;
    }
};

class CI_HP : public CnfItemOnOff
{
public:
    /* 00 */ virtual char * GetNameKey(void)
    {
        // "HP Gauges"
        return "MC_HP";
    }

    /* 04 */ virtual char * GetHelpKey(void)
    {
        // "Turn mini HP gauges on or off."
        return "MCH_HP";
    }

    /* 20 */ virtual void Load(void)
    {
        this->value = !data_02196f24->enableHpGauges;
    }

    /* 24 */ virtual void Save(void)
    {
        data_02196f24->enableHpGauges = !this->value;
    }
};

class ConfigMenu : public menu::ScrollMenu
{
public:
    STRUCT_PAD(0x80, 0x82);
    /* 82 */ s16 cursorTargetX;
    /* 84 */ s16 cursorX;
    STRUCT_PAD(0x86, 0x88);
    /* 88 */ Button * pButton;

    ConfigMenu()
    {
        this->pButton = StartButton(NULL, BUTTON_KIND_B_END, 128, 4, 2);
        this->pButton->SetPosition(112, 0);
        this->pButton->func_020354a0();
        func_02034c44(BUTTON_KIND_A_MENU, 4, TRUE);
    }

    /* 010 */ virtual void vfunc_10(void);
    /* 044 */ virtual void vfunc_44(void);
    /* 07C */ virtual s32 vfunc_7c(s32 action);
    /* 0A0 */ virtual s32 vfunc_a0(s32 action);
    /* 0BC */ virtual s32 vfunc_bc(void);
    /* 0EC */ virtual ~ConfigMenu();
};

class ConfigMenuItem : public menu::ScrollMenuItem
{
public:
    /* 04 */ CnfItem * items[CONFIG_ITEM_COUNT];

    /* 08 */ virtual s32 vfunc_08(void)
    {
        return 26;
    }

    /* 10 */ virtual void vfunc_10(s32 index, s32 bg, u16 * tilemap, s32 x, s32 y, s32 tile, s32 pal)
    {
        CnfItem * item;
        char * str;

        item = this->items[index];
        gBg0Ctrl_EngineA->_0206eee0(0, tile * 32, this->vfunc_08() * this->vfunc_0c() * 32);

        str = GetText(item->GetNameKey());
        func_020295ec(data_021970c4, str, gpActiveScreenSt->bgTiles[bg], tilemap, x, y, tile, pal, 0, 0);
        func_0202957c(tilemap, x, y, tile, pal, this->vfunc_08());
        gBg0Ctrl_EngineA->pScreenSt->unk_3e |= 1 << gBg0Ctrl_EngineA->unk_10;

        item->DrawLabels(bg, tilemap, x, y, tile, pal);
    }

    /* 30 */ virtual s32 vfunc_30(menu::ScrollMenu * menu, s32 index)
    {
        return this->items[index]->HandleKeys(menu);
    }

    /* 1C */ virtual s32 vfunc_1c(menu::ScrollMenu * menu, s32 index)
    {
        return this->items[index]->vfunc_28(menu);
    }

    /* 20 */ virtual s32 vfunc_20(s32 unused)
    {
        return 0;
    }

    /* 34 */ virtual void vfunc_34(s32 index)
    {
        CnfItem * item;
        char * str;

        item = this->items[index];
        gBg0Ctrl_EngineA->_0206f7cc(3, 4, 27, 2, 0);
        str = GetText(item->GetHelpKey());
        func_020295ec(
            data_021970c4, str, (void *)gBg0Ctrl_EngineA->GetVramAddr(), gBg0Ctrl_EngineA->GetTilemapAddr(), 3, 4, 960,
            0, 0, 0);
        gBg0Ctrl_EngineA->pScreenSt->unk_3e |= 1 << gBg0Ctrl_EngineA->unk_10;
    }

    /* 44 */ virtual void vfunc_44(menu::ScrollMenu * menu, s32 index)
    {
        this->items[index]->HandleTouch(menu);
    }
};

static ConfigMenuItem sConfigMenuItem;

class ProcConfig : public ProcEx
{
};

class UIConfig : public ProcEx
{
public:
    STRUCT_PAD(0x38, 0x40);
    /* 40 */ ConfigMenu * pMenu;

    UIConfig()
    {
        this->Setup();
    }

    /* NONMATCHING */
    inline void Setup(void)
    {
        s32 i;
        ScreenState * saved;
        s32 j;

        func_0204ac18();
        func_0200f318();

        func_0209ffe0(1);
        func_0209fa54(2);
        func_0209fce4(16);
        func_020a01b8(32);
        func_0209fe34(64);

        saved = gpActiveScreenSt;
        for (j = 0; j < 2; j++)
        {
            gpActiveScreenSt = (j == 0) ? gpMainScreenSt : gpSubScreenSt;
            func_02010d04();
        }
        gpActiveScreenSt = saved;

        gBg2Ctrl_EngineA->_0206f0fc(BG_TEXT_SIZE_256x256, BG_COLOR_MODE_16x16, 28, 6);
        func_01ffa720();

        saved = gpActiveScreenSt;
        for (j = 0; j < 2; j++)
        {
            gpActiveScreenSt = (j == 0) ? gpMainScreenSt : gpSubScreenSt;
            func_02050aa8(NULL, 3, 12);
        }

        gpActiveScreenSt = gpMainScreenSt;
        func_0202a4dc(0, 0);
        gpActiveScreenSt = gpSubScreenSt;
        func_0202a4dc(2, 0);

        if (IsWirelessBattle())
        {
            func_02013530(this, 10, 14, 0);
        }

        gpActiveScreenSt = saved;

        {
            UnkStruct_02006604 loader("/bw/env", gBg2Ctrl_EngineA);
            func_02006a08(&loader, 0, 0, TILEREF(0, 3));
            func_02006670(&loader);
        }

        gBg0Ctrl_EngineB->_0206eee0(0, 0, 32);
        gBg0Ctrl_EngineB->_0206f580(0);
        gBg1Ctrl_EngineB->_0206f580(0);
        gBg2Ctrl_EngineB->SetScroll(0, 0);

        {
            UnkStruct_02006604 loader("/bw/envu", gBg2Ctrl_EngineB);
            func_02006a08(&loader, 0, 0, 0);
            func_02006670(&loader);
        }

        UnkStruct_02006604 loader("/bw/slider", gBg0Ctrl_EngineA);
        func_02006694(&loader, 0x3BD * 0x20);
        func_020066ec(&loader, 32);
        func_02006638(&loader, gObjCtrl_EngineA);
        func_02006694(&loader, 0x2000);
        func_02006714(&loader, 32, 192, 0);
        func_02006670(&loader);

        func_0202b294((void *)gObjCtrl_EngineA->GetVramAddr(), 0, 0);

        this->pMenu = new ConfigMenu();
        func_02031594(this->pMenu, &sConfigMenuItem, CONFIG_ITEM_COUNT, 1, 7, this, 1);

        sConfigMenuItem.items[0] = new CI_BattleAnim();
        sConfigMenuItem.items[1] = new CI_GameSpeed();
        sConfigMenuItem.items[2] = new CI_MessSpeed();
        sConfigMenuItem.items[3] = new CI_CPTurn();
        sConfigMenuItem.items[4] = new CI_Control();
        sConfigMenuItem.items[5] = new CI_AutoCursor();
        sConfigMenuItem.items[6] = new CI_AutoTurnend();
        sConfigMenuItem.items[7] = new CI_Tut();
        sConfigMenuItem.items[8] = new CI_Linehelp();
        sConfigMenuItem.items[9] = new CI_HP();
        sConfigMenuItem.items[10] = new CI_Sound();
        sConfigMenuItem.items[11] = new CI_BGM();
        sConfigMenuItem.items[12] = new CI_SE();
        sConfigMenuItem.items[13] = new CI_Bright();
        sConfigMenuItem.items[14] = new CI_Grid();

        for (i = 0; i < CONFIG_ITEM_COUNT; i++)
        {
            sConfigMenuItem.items[i]->LayoutLabels();
            sConfigMenuItem.items[i]->Load();
        }

        saved = gpActiveScreenSt;
        gpActiveScreenSt = gpSubScreenSt;
        func_020512cc(this, 7, 272, 15);
        gpActiveScreenSt = saved;

        data_021970c4->SetColor(MENU_COLOR_WHITE);
        // "Please adjust your game settings below."
        func_020295ec(
            data_021970c4, GetText("MC_SC"), (void *)gBg0Ctrl_EngineB->GetVramAddr(),
            gBg0Ctrl_EngineB->GetTilemapAddr(), 3, 21, 1, 2, 0, 0);
        gBg0Ctrl_EngineB->pScreenSt->unk_3e |= 1 << gBg0Ctrl_EngineB->unk_10;

        GetGfxEngineA()->SetDispEnable(1, 0, 1, 1, 1);
        func_02006398(GetGfxEngineA(), 0, 8, this);
        func_02006398(GetGfxEngineB(), 0, 8, this);
    }

    inline void Teardown(void)
    {
        s32 i;
        ScreenState * saved;
        s32 j;

        func_02051250();
        func_020135b8();

        for (i = CONFIG_ITEM_COUNT - 1; i >= 0; i--)
        {
            sConfigMenuItem.items[i]->Save();
            delete sConfigMenuItem.items[i];
        }

        func_02033fb4(this->pMenu);

        saved = gpActiveScreenSt;
        for (j = 0; j < 2; j++)
        {
            gpActiveScreenSt = (j == 0) ? gpMainScreenSt : gpSubScreenSt;
            func_02050b6c(TRUE);
        }
        gpActiveScreenSt = saved;

        func_0204aca8();
    }

    /* 00 */ virtual ~UIConfig();
};
} // namespace config

EC void UIConfig_02065ed0(config::UIConfig * proc);
EC void UIConfig_02065f7c(config::UIConfig * proc);
EC void ProcConfig_StartUIConfig(config::ProcConfig * proc);

// clang-format off

struct ProcCmd ProcScr_ProcConfig[] =
{
    PROC_NAME,
    PROC_SLEEP(0),
    PROC_CALL(ProcConfig_StartUIConfig),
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

    while (*str != '\0')
    {
        count++;
        str += func_0206e768(str) ? 2 : 1;
    }

    return count;
}

EC void UIConfig_02065ed0(config::UIConfig * proc)
{
    proc->Teardown();
    func_020615a4(proc);
}

EC void UIConfig_02065f7c(config::UIConfig * proc)
{
    proc->Setup();
}

void config::CnfItem::LayoutLabels(void)
{
    s32 x;
    s32 count;
    s32 i;

    x = 0;
    this->value = 0;

    count = this->GetCount();
    if (count > CONFIG_LABEL_COUNT)
    {
        count = CONFIG_LABEL_COUNT;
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

EC void StartUIConfig(ProcPtr parent)
{
    new (Proc_StartBlocking(ProcScr_UIConfig, parent)) config::UIConfig();
}

EC void ProcConfig_StartUIConfig(config::ProcConfig * proc)
{
    new (Proc_StartBlocking(ProcScr_UIConfig, proc)) config::UIConfig();
}

EC void StartProcConfig(ProcPtr parent)
{
    new (Proc_StartBlocking(ProcScr_ProcConfig, parent)) config::ProcConfig();
}

config::UIConfig::~UIConfig()
{
    this->Teardown();
}

config::ConfigMenu::~ConfigMenu()
{
    Proc_End(this->pButton);
}

s32 config::ConfigMenu::vfunc_bc(void)
{
    return func_ov000_021a471c();
}

s32 config::ConfigMenu::vfunc_7c(s32 action)
{
    func_02006398(GetGfxEngineA(), -16, 8, this->unk_18);
    func_02006398(GetGfxEngineB(), -16, 8, this->unk_18);

    return action | MENU_ACTION_x40 | MENU_ACTION_x1;
}

s32 config::ConfigMenu::vfunc_a0(s32 action)
{
    if (this->pButton->func_02035450())
    {
        action |= MENU_ACTION_x40 | MENU_ACTION_x1;
        func_02006398(GetGfxEngineA(), -16, 8, this->unk_18);
        func_02006398(GetGfxEngineB(), -16, 8, this->unk_18);
    }

    return action;
}

void config::ConfigMenu::vfunc_44(void)
{
    s32 i;
    u8 locked;
    CnfItem * item;
    s32 layer;

    locked = this->unk_18->proc_lockCnt;
    item = sConfigMenuItem.items[this->unk_1c[this->unk_52 * this->unk_5d + this->unk_54]];

    if (item->IsSlider())
    {
        this->cursorTargetX = (item->value + 12) * 8;
    }
    else
    {
        this->cursorTargetX = (item->GetLabelX(item->value) + 12) * 8 + 2;
    }

    if (this->cursorX < 0)
    {
        this->cursorX = this->cursorTargetX;
    }
    else
    {
        this->cursorX = (this->cursorX + this->cursorTargetX) / 2;
    }

    if (locked)
    {
        layer = this->unk_57 + 1;
    }
    else
    {
        layer = this->unk_57;
    }

    func_0202b31c(
        this->cursorX, this->unk_70,
        (this->unk_56 & 3) << 10 | OAM2_PAL(this->unk_38) |
            OAM2_CHR(this->unk_34 >> gpActiveScreenSt->dispIo->dispcnt.bit_13_14),
        layer, locked, 0);

    for (i = 0; i < CONFIG_ITEM_COUNT; i++)
    {
        if (sConfigMenuItem.items[i] != NULL)
        {
            sConfigMenuItem.items[i]->vfunc_3c(this);
        }
    }
}

void config::CnfItem::vfunc_3c(menu::ScrollMenu * unused)
{
    return;
}

void config::ConfigMenu::vfunc_10(void)
{
    this->unk_4c = 2;
    this->unk_4d = 7;
    this->unk_44 = 0;
    this->unk_48 = 1;
    this->cursorX = -1;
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
        font->SetColor(this->IsSelected(i) ? MENU_COLOR_WHITE : MENU_COLOR_GRAY);
        labelX = this->GetLabelX(i);
        func_02029480(
            data_021970c4, this->GetLabel(i),
            (u32 *)(gpActiveScreenSt->bgTiles[bg] + ((labelX + 11) * 8 / 8 * 64 + tile * 32)),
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
