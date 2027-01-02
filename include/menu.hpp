#ifndef MENU_HPP
#define MENU_HPP

#include "global.h"

#include "heap.hpp"
#include "proc_ex.hpp"

EC char * GetText(char *);

enum
{
    MENU_COLOR_WHITE = 1,
    MENU_COLOR_GRAY = 2,
    MENU_COLOR_BLUE = 3,
    MENU_COLOR_GOLD = 4,
    MENU_COLOR_GREEN = 5,
};

enum
{
    // Menu availability identifiers

    MENU_ENABLED = 0,
    MENU_DISABLED = 1,
    MENU_NOTSHOWN = 2,

    MENU_ACTIVE = 8,
};

enum
{
    MENU_ACTION_x1 = (1 << 0),
    MENU_ACTION_x2 = (1 << 1),
    MENU_ACTION_x4 = (1 << 2),
    MENU_ACTION_x8 = (1 << 3), // end this menu?
    MENU_ACTION_x10 = (1 << 4), // end parent menu?
    MENU_ACTION_x20 = (1 << 5), // end all menus?
    MENU_ACTION_x40 = (1 << 6), // process success?
    MENU_ACTION_x80 = (1 << 7), // process cancel?
    MENU_ACTION_x100 = (1 << 8), // process failure?

    MENU_ACTION_x1000 = (1 << 12), // block?
};

class Menu;
class ProcMenu;
class MenuItem;
class MenuItemState;
class VramAllocaterFast;
class Unit;

class MenuResult
{
};

class MenuState
{
};

class MenuItem : public MenuResult, public MenuState
{
public:
    /* 00 */ virtual char * vfunc_00(void)
    {
        return NULL;
    }

    /* 04 */ virtual char * vfunc_04(MenuItemState * menuItemState)
    {
        return this->vfunc_00();
    }

    /* 08 */ virtual char * vfunc_08(void)
    {
        return NULL;
    }

    /* 0C */ virtual char * vfunc_0c(MenuItemState * menuItemState)
    {
        return this->vfunc_08();
    }

    /* 10 */ virtual s32 vfunc_10(MenuItemState *); // GetLabelColor
    // (1 = White, 2 = Grey, 3 = Cyan, 4 = Gold, 5 = Green)

    /* 14 */ virtual s32 vfunc_14(void)
    {
        return 0;
    }

    /* 18 */ virtual s32 vfunc_18(s32 unused)
    {
        return this->vfunc_14();
    }

    /* 1C */ virtual s32 vfunc_1c(void)
    {
        return 0;
    }

    /* 20 */ virtual s32 vfunc_20(MenuItemState * menuItemState)
    {
        return this->vfunc_1c();
    }

    /* 24 */ virtual s32 vfunc_24(Menu * menu, MenuItemState * menuItemState)
    {
        return this->vfunc_20(menuItemState);
    }

    /* 28 */ virtual s32 vfunc_28(void)
    {
        return 0x81;
    }

    /* 2C */ virtual s32 vfunc_2c(MenuItemState * menuItemState)
    {
        return this->vfunc_28();
    }

    /* 30 */ virtual s32 vfunc_30(Menu * menu, MenuItemState * menuItemState)
    {
        return this->vfunc_2c(menuItemState);
    }

    /* 34 */ virtual s32 vfunc_34(void)
    {
        return 0;
    }

    /* 38 */ virtual s32 vfunc_38(MenuItemState * menuItemState)
    {
        return this->vfunc_34();
    }

    /* 3C */ virtual s32 vfunc_3c(Menu * menu, MenuItemState * menuItemState)
    {
        return this->vfunc_38(menuItemState);
    }

    /* 40 */ virtual s32 vfunc_40(void)
    {
        return 0;
    }

    /* 44 */ virtual s32 vfunc_44(MenuItemState * menuItemState)
    {
        return this->vfunc_40();
    }

    /* 48 */ virtual s32 vfunc_48(Menu * menu, MenuItemState * menuItemState)
    {
        return this->vfunc_44(menuItemState);
    }

    /* 4C */ virtual s32 vfunc_4c(void)
    {
        return 0;
    }

    /* 50 */ virtual s32 vfunc_50(MenuItemState * menuItemState)
    {
        return this->vfunc_4c();
    }

    /* 54 */ virtual s32 vfunc_54(Menu * menu, MenuItemState * menuItemState)
    {
        return this->vfunc_50(menuItemState);
    }

    /* 58 */ virtual s32 vfunc_58(void)
    {
        return 0x400;
    }

    /* 5C */ virtual s32 vfunc_5c(MenuItemState * menuItemState)
    {
        return this->vfunc_58();
    }

    /* 60 */ virtual s32 vfunc_60(Menu * menu, MenuItemState * menuItemState)
    {
        return this->vfunc_5c(menuItemState);
    }

    /* 64 */ virtual s32 vfunc_64(void)
    {
        return 0;
    }

    /* 68 */ virtual s32 vfunc_68(MenuItemState * menuItemState)
    {
        return this->vfunc_64();
    }

    /* 6C */ virtual s32 vfunc_6c(Menu * menu, MenuItemState * menuItemState)
    {
        return this->vfunc_68(menuItemState);
    }

    /* 70 */ virtual void vfunc_70(void)
    {
        return;
    }

    /* 74 */ virtual void vfunc_74(MenuItemState * menuItemState)
    {
        this->vfunc_70();
        return;
    }

    /* 78 */ virtual void vfunc_78(Menu * menu, MenuItemState * menuItemState)
    {
        this->vfunc_74(menuItemState);
        return;
    }

    /* 7C */ virtual void vfunc_7c(void)
    {
        return;
    }

    /* 80 */ virtual void vfunc_80(MenuItemState * menuItemState)
    {
        this->vfunc_7c();
        return;
    }

    /* 84 */ virtual void vfunc_84(Menu * menu, MenuItemState * menuItemState)
    {
        this->vfunc_80(menuItemState);
        return;
    }

    /* 88 */ virtual void vfunc_88(void)
    {
        return;
    }

    /* 8C */ virtual void vfunc_8c(MenuItemState * menuItemState)
    {
        this->vfunc_88();
        return;
    }

    /* 90 */ virtual void vfunc_90(Menu * menu, MenuItemState * menuItemState)
    {
        this->vfunc_8c(menuItemState);
        return;
    }

    /* 94 */ virtual void vfunc_94(void)
    {
        return;
    }

    /* 98 */ virtual void vfunc_98(MenuItemState * menuItemState)
    {
        this->vfunc_94();
        return;
    }

    /* 9C */ virtual void vfunc_9c(Menu * menu, MenuItemState * menuItemState)
    {
        this->vfunc_98(menuItemState);
        return;
    }

    /* A0 */ virtual void vfunc_a0(void)
    {
        return;
    }

    /* A4 */ virtual void vfunc_a4(MenuItemState * menuItemState)
    {
        this->vfunc_a0();
        return;
    }

    /* A8 */ virtual void vfunc_a8(Menu *, MenuItemState *); //
    /* AC */ virtual s32 vfunc_ac(MenuItemState *, s32, s32, u32, s32);

    /* B0 */ virtual void vfunc_b0(Menu * menu, MenuItemState * menuItemState)
    {
        return;
    }

    /* B4 */ virtual void vfunc_b4(Menu *, MenuItemState *);
    /* B8 */ virtual void vfunc_b8(Menu *, MenuItemState *);
    /* BC */ virtual void vfunc_bc(Menu *, MenuItemState *);
    /* C0 */ virtual void vfunc_c0(Menu *, MenuItemState *);
    /* C4 */ virtual u32 vfunc_c4(void)
    {
        return -1;
    }

    /* C8 */ virtual u32 vfunc_c8(MenuItemState *);

    /* CC */ virtual u32 vfunc_cc(void)
    {
        return 2;
    }

    /* D0 */ virtual u32 vfunc_d0(void)
    {
        return 0;
    }

    /* D4 */ virtual u32 vfunc_d4(void)
    {
        return 1;
    }
};

class Menu : public MenuResult
{
public:
    // vtable
    /* 04 */ Menu * unk_04; // parent?
    /* 08 */ MenuItem ** unk_08; // menu items?
    /* 0C */ MenuItemState * unk_0c;
    /* 10 */ ProcMenu * unk_10;
    /* 14 */ u32 unk_14;
    /* 18 */ u32 unk_18;
    /* 1C */ u32 unk_1c;
    /* 20 */ u32 unk_20;
    /* 24 */ u32 unk_24;
    /* 28 */ u32 unk_28;
    /* 2C */ u32 unk_2c;
    /* 30 */ u32 unk_30;
    /* 34 */ s8 unk_34;
    /* 35 */ s8 unk_35;
    /* 36 */ s8 unk_36;
    /* 37 */ s8 unk_37;
    /* 38 */ s8 cursor;
    /* 39 */ s8 prevCursor;
    /* 3A */ u8 unk_3a;
    /* 3B */ u8 unk_3b;
    /* 3C */ u8 unk_3c;
    /* 3D */ s8 unk_3d;
    /* 3E */ u8 unk_3e;
    /* 3F */ u8 unk_3f;
    /* 40 */ u8 unk_40;
    /* 41 */ u8 unk_41;
    /* 42 */ u8 unk_42;
    /* 43 */ u8 unk_43;
    /* 44 */ u8 unk_44;
    /* 45 */ u8 needsRefresh;
    /* 46 */ u8 unk_46;
    /* 47 */ u8 unk_47;
    /* 48 */ u8 unk_48;
    /* 49 */ u8 unk_49;
    /* 4A */ s8 unk_4a[4];
    STRUCT_PAD(0x4E, 0x50);

    Menu();

    /* 000 */ virtual void vfunc_00(void); // func_0202806c

    /* 004 */ virtual void vfunc_04(void)
    {
        return;
    }

    /* 008 */ virtual void vfunc_08(void);
    /* 00C */ virtual void vfunc_0c(void);
    /* 010 */ virtual void vfunc_10(void);
    /* 014 */ virtual void vfunc_14(void);
    /* 018 */ virtual void vfunc_18(void);
    /* 01C */ virtual void vfunc_1c(void);
    /* 020 */ virtual s32 vfunc_20(s32 arg0)
    {
        return arg0;
    }

    /* 024 */ virtual s32 vfunc_24(MenuItemState * menuItemState, s32 arg1)
    {
        return this->vfunc_20(arg1);
    }

    /* 028 */ virtual s32 vfunc_28(s32 arg0)
    {
        return arg0;
    }

    /* 02C */ virtual s32 vfunc_2c(MenuItemState * menuItemState, s32 arg1)
    {
        return this->vfunc_28(arg1);
    }

    /* 030 */ virtual s32 vfunc_30(s32 arg0)
    {
        return arg0;
    }

    /* 034 */ virtual s32 vfunc_34(MenuItemState * menuItemState, s32 arg1)
    {
        return this->vfunc_30(arg1);
    }

    /* 038 */ virtual s32 vfunc_38(s32 arg0)
    {
        return arg0;
    }

    /* 03C */ virtual s32 vfunc_3c(MenuItemState * menuItemState, s32 arg1)
    {
        return this->vfunc_38(arg1);
    }

    /* 040 */ virtual s32 vfunc_40(s32 arg0)
    {
        return arg0;
    }

    /* 044 */ virtual s32 vfunc_44(MenuItemState * menuItemState, s32 arg1)
    {
        return this->vfunc_40(arg1);
    }

    /* 048 */ virtual s32 vfunc_48(s32 arg0)
    {
        return arg0;
    }

    /* 04C */ virtual s32 vfunc_4c(MenuItemState * menuItemState, s32 arg1)
    {
        return this->vfunc_48(arg1);
    }

    /* 050 */ virtual s32 vfunc_50(s32 arg0)
    {
        return arg0;
    }

    /* 054 */ virtual s32 vfunc_54(MenuItemState * menuItemState, s32 arg1)
    {
        return this->vfunc_50(arg1);
    }

    /* 058 */ virtual s32 vfunc_58(s32 arg0)
    {
        return arg0;
    }

    /* 05C */ virtual s32 vfunc_5c(MenuItemState * menuItemState, s32 arg1)
    {
        return this->vfunc_58(arg1);
    }

    /* 060 */ virtual s32 vfunc_60(void)
    {
        return this->vfunc_7c() | 0x2000;
    }

    /* 064 */ virtual void vfunc_64(void);
    /* 068 */ virtual void vfunc_68(s32);
    /* 06C */ virtual void vfunc_6c(s32);
    /* 070 */ virtual void vfunc_70(s32);
    /* 074 */ virtual void vfunc_74(s32);
    /* 078 */ virtual s32 vfunc_78(void);
    /* 07C */ virtual s32 vfunc_7c(void);
    /* 080 */ virtual s32 vfunc_80(void);
    /* 084 */ virtual s32 vfunc_84(void);
    /* 088 */ virtual s32 vfunc_88(void);
    /* 08C */ virtual s32 vfunc_8c(void);
    /* 090 */ virtual s32 vfunc_90(void);

    /* 094 */ virtual s32 vfunc_94(s32 arg0, s32 arg1)
    {
        return 0;
    }

    /* 098 */ virtual s32 vfunc_98(s32 arg0, s32 arg1)
    {
        return 0;
    }

    /* 09C */ virtual s32 vfunc_9c(void)
    {
        return 0;
    }

    /* 0A0 */ virtual BOOL vfunc_a0(void)
    {
        return FALSE;
    }

    /* 0A4 */ virtual BOOL vfunc_a4(void)
    {
        return FALSE;
    }

    /* 0A8 */ virtual BOOL vfunc_a8(void)
    {
        return FALSE;
    }

    /* 0AC */ virtual s32 vfunc_ac(void)
    {
        return 0;
    }

    /* 0B0 */ virtual BOOL vfunc_b0(MenuItemState *, s32, s32);
    /* 0B4 */ virtual BOOL vfunc_b4(void);

    /* 0B8 */ virtual void vfunc_b8(s32 arg0)
    {
        return;
    }

    /* 0BC */ virtual void vfunc_bc(void);
    /* 0C0 */ virtual void vfunc_c0(void);
    /* 0C4 */ virtual void vfunc_c4(void);
    /* 0C8 */ virtual void vfunc_c8(void);
    /* 0CC */ virtual s32 vfunc_cc(void);
    /* 0D0 */ virtual void vfunc_d0(s32);
    /* 0D4 */ virtual s32 vfunc_d4(s32);
    /* 0D8 */ virtual void vfunc_d8(void);
    /* 0DC */ virtual void vfunc_dc(void);

    /* 0E0 */ virtual void vfunc_e0(void)
    {
        return;
    }

    /* 0E4 */ virtual void vfunc_e4(void)
    {
        return;
    }

    /* 0E8 */ virtual void vfunc_e8(void);
    /* 0EC */ virtual void vfunc_ec(void);
    /* 0F0 */ virtual void vfunc_f0(s32, s32, s32, s32);
    /* 0F4 */ virtual void vfunc_f4(s32, s32, s32, s32);
    /* 0F8 */ virtual void vfunc_f8(void *, s32, s32, s32, s32);
    /* 0FC */ virtual void vfunc_fc(s32, s32, s32, s32);
    /* 100 */ virtual void vfunc_100(s32, s32, s32, s32);
    /* 104 */ virtual void vfunc_104(void *, s32, s32, s32, s32);
    /* 108 */ virtual void vfunc_108(s32, s32, s32, s32);
    /* 10C */ virtual s32 vfunc_10c(void);
    /* 110 */ virtual void vfunc_110(void);
    /* 114 */ virtual void vfunc_114(void); // func_02028068
    /* 118 */ virtual void vfunc_118(void);
    /* 11C */ virtual void vfunc_11c(void);
    /* 120 */ virtual void vfunc_120(void);
    /* 124 */ virtual void vfunc_124(void);
    /* 128 */ virtual void vfunc_128(void);
    /* 12C */ virtual void vfunc_12c(void);
    /* 130 */ virtual ~Menu();

    void _0202d6fc(s32);
    void _0202f020(s32, s32);
    void _0202f030(s32, s32);
    void _0202f040(s32, s32, s32);
    void _0202f674(void);
    void _0202f6d0(void);
    void _0202f72c(void);
    void _0202f7d0(void);
    s32 _0202f860(void);
    void _0202f8c4(void);
};

class MenuItemState
{
public:
    /* 00 */ MenuItem * unk_00;
    /* 04 */ s8 unk_04;
    /* 05 */ s8 unk_05;
    /* 06 */ s8 unk_06;
    /* 07 */ s8 unk_07;
    /* 08 */ u8 unk_08;
    /* 09 */ u8 unk_09;
    STRUCT_PAD(0x0A, 0x0C);
};

class SplitMenu : public Menu
{
public:
    /* 008 */ virtual void vfunc_08(void);
    /* 00C */ virtual void vfunc_0c(void);
    /* 0B0 */ virtual BOOL vfunc_b0(MenuItemState *, s32, s32);

    /* 0E8 */ virtual void vfunc_e8(void)
    {
    }

    /* 0EC */ virtual void vfunc_ec(void)
    {
    }

    /* 0FC */ virtual void vfunc_fc(s32, s32, s32, s32)
    {
    }

    /* 100 */ virtual void vfunc_100(s32, s32, s32, s32)
    {
    }

    /* 108 */ virtual void vfunc_108(s32, s32, s32, s32)
    {
    }
};

class SaveMenu : public SplitMenu
{
public:
    /* 138 */ virtual s32 vfunc_138(void);
};

class ProcMenu : public ProcEx
{
public:
    /* 38 */ Menu * unk_38;
    /* 3C */ u8 unk_3c;

    ProcMenu(Menu * menu)
    {
        this->unk_38 = menu;
        this->unk_3c = 0;
    }

    virtual ~ProcMenu()
    {
        if (this->unk_3c == 0)
        {
            this->unk_38->_0202f7d0();
        }

        this->unk_38->vfunc_dc();
        this->unk_38->vfunc_ec();

        delete this->unk_38;
    }

    inline void ProcMenu_0202d688()
    {
        this->unk_38->vfunc_e0();
        this->unk_38->vfunc_d8();

        this->unk_38->_0202f674();

        return;
    }
};

namespace menu
{
class ScrollMenu;

class ScrollMenuItem : public MenuResult, public MenuState
{
public:
    /* 00 */ virtual char * vfunc_00(s32); // func_020340d8
    /* 04 */ virtual s32 vfunc_04(void); // func_02032e68
    /* 08 */ virtual s32 vfunc_08(void); // overridden everywhere
    /* 0C */ virtual s32 vfunc_0c(void); // func_0203169c
    /* 10 */ virtual void vfunc_10(s32, s32, u16 *, s32, s32, s32, s32); // func_02034054
    /* 14 */ virtual void vfunc_14(ScrollMenu *, s32, s32, u16 *, s32, u32, s32, s32); // func_02032e20
    /* 18 */ virtual void vfunc_18(/* ? */); // func_02031cc4
    /* 1C */ virtual s32 vfunc_1c(ScrollMenu *, s32); // func_02031cac
    /* 20 */ virtual s32 vfunc_20(s32); // func_02031d24
    /* 24 */ virtual s32 vfunc_24(s32, s32); // func_02031d0c
    /* 28 */ virtual s32 vfunc_28(s32); // func_02031dcc
    /* 2C */ virtual s32 vfunc_2c(s32, s32); // func_02031db4
    /* 30 */ virtual s32 vfunc_30(ScrollMenu *, s32); // func_02031d6c
    /* 34 */ virtual void vfunc_34(s32); // func_02031294
    /* 38 */ virtual void vfunc_38(/* ? */); // func_0203127c
    /* 3C */ virtual void vfunc_3c(/* ? */); // func_02031204
    /* 40 */ virtual void vfunc_40(/* ? */); // func_020311ec
    /* 44 */ virtual void vfunc_44(ScrollMenu *, s32); // func_020327fc
    /* 48 */ virtual s32 vfunc_48(s32); // func_0203158c
    /* 4C */ virtual s32 vfunc_4c(s32, s32); // func_020340e0
};

class ScrollMenu_unk_0c
{
public:
    STRUCT_PAD(0x00, 0x0C);
    /* 0C */ s8 unk_0c;
};

class ScrollMenu : public MenuResult, public MenuState
{
public:
    /* 00 */ // vtable
    /* 04 */ void * unk_04;
    /* 08 */ void * unk_08;
    /* 0C */ ScrollMenu_unk_0c * unk_0c;
    /* 10 */ void * unk_10;
    /* 14 */ void * unk_14;
    /* 18 */ ProcEx * unk_18;
    /* 1C */ u16 * unk_1c;
    /* 20 */ u8 * unk_20;
    /* 24 */ u32 unk_24;
    /* 28 */ u32 unk_28;
    /* 2C */ u32 unk_2c;
    /* 30 */ u32 unk_30;
    /* 34 */ s32 cursorTile;
    /* 38 */ u32 cursorPal;
    /* 3C */ u32 unk_3c;
    /* 40 */ u32 unk_40;
    /* 44 */ u32 unk_44;
    /* 48 */ u32 unk_48;
    /* 4C */ s8 unk_4c;
    /* 4D */ s8 unk_4d;
    /* 4E */ s8 unk_4e;
    /* 4F */ s8 unk_4f;
    /* 50 */ u16 unk_50;
    /* 52 */ s16 unk_52;
    /* 54 */ s16 unk_54;
    /* 56 */ u8 unk_56;
    /* 57 */ u8 unk_57;
    /* 58 */ s8 unk_58;
    STRUCT_PAD(0x59, 0x5C);
    /* 5C */ s8 unk_5c;
    /* 5D */ u8 unk_5d;
    /* 5E */ u8 unk_5e;
    /* 5F */ s8 unk_5f;
    /* 60 */ u8 unk_60;
    /* 61 */ u8 unk_61;
    /* 62 */ u8 unk_62;
    /* 63 */ s8 unk_63;
    /* 64 */ s16 unk_64;
    /* 66 */ s16 unk_66;
    /* 68 */ s16 unk_68;
    /* 6A */ s16 unk_6a;
    STRUCT_PAD(0x6C, 0x70);
    /* 70 */ s16 yCursor;
    STRUCT_PAD(0x72, 0x7B);
    /* 7B */ s8 unk_7b;
    /* 7C */ s8 unk_7c;
    /* 7D */ s8 unk_7d;
    /* 7E */ u8 unk_7e;
    /* 7F */ u8 unk_7f;

    /* 00 */ virtual void vfunc_00(/* ? */); // func_020336d4
    /* 04 */ virtual void vfunc_04(/* ? */); // func_020337c8
    /* 08 */ virtual void vfunc_08(/* ? */); // func_020338fc
    /* 0C */ virtual void vfunc_0c(/* ? */); // func_02033990
    /* 10 */ virtual void vfunc_10(void); // func_02003f84
    /* 14 */ virtual void vfunc_14(/* ? */); // func_020316a4
    /* 18 */ virtual void vfunc_18(/* ? */); // func_02032f14
    /* 1C */ virtual s32 vfunc_1c(void); // func_02033b84
    /* 20 */ virtual void vfunc_20(/* ? */); // func_02033b8c
    /* 24 */ virtual void vfunc_24(/* ? */); // func_02033bd8
    /* 28 */ virtual void vfunc_28(/* ? */); // func_02033d0c
    /* 2C */ virtual void vfunc_2c(void *, s32, s32, s32, s32); // func_02033df0
    /* 30 */ virtual void vfunc_30(s32, s32, s32, s32); // func_02033dac
    /* 34 */ virtual void vfunc_34(/* ? */); // func_02033e38
    /* 38 */ virtual void vfunc_38(void *, s32, s32, s32, s32); // func_02033ec0
    /* 3C */ virtual void vfunc_3c(s32, s32, s32, s32); // func_02033e7c
    /* 40 */ virtual s32 vfunc_40(void); // func_02032ff8
    /* 44 */ virtual void vfunc_44(/* ? */); // func_02033004
    /* 48 */ virtual void vfunc_48(void); // func_02032ff4
    /* 4C */ virtual void vfunc_4c(s32); // func_02003f80
    /* 50 */ virtual s32 vfunc_50(void); // func_02032fc4
    /* 54 */ virtual void vfunc_54(void); // func_02033c20
    /* 58 */ virtual void vfunc_58(void); // func_02033d38
    /* 5C */ virtual void vfunc_5c(/* ? */); // func_02031c6c
    /* 60 */ virtual void vfunc_60(/* ? */); // func_02031ccc
    /* 64 */ virtual void vfunc_64(/* ? */); // func_02031d74
    /* 68 */ virtual void vfunc_68(/* ? */); // func_02031d2c
    /* 6C */ virtual void vfunc_6c(s32); // func_02031dd4
    /* 70 */ virtual void vfunc_70(/* ? */); // func_02031dec
    /* 74 */ virtual void vfunc_74(/* ? */); // func_02003f60
    /* 78 */ virtual void vfunc_78(/* ? */); // func_02003f68
    /* 7C */ virtual s32 vfunc_7c(s32); // func_02003f40
    /* 80 */ virtual void vfunc_80(/* ? */); // func_02003f48
    /* 84 */ virtual s32 vfunc_84(void); // func_02003f20
    /* 88 */ virtual void vfunc_88(/* ? */); // func_02003f28
    /* 8C */ virtual void vfunc_8c(/* ? */); // func_02003f18
    /* 90 */ virtual s32 vfunc_90(void); // func_02003ef8
    /* 94 */ virtual void vfunc_94(s32, s32); // func_02003f00
    /* 98 */ virtual void vfunc_98(/* ? */); // func_02003ed8
    /* 9C */ virtual void vfunc_9c(/* ? */); // func_02003ee0
    /* A0 */ virtual s32 vfunc_a0(s32); // func_02003ed0
    /* A4 */ virtual void vfunc_a4(/* ? */); // func_02003ea0
    /* A8 */ virtual void vfunc_a8(/* ? */); // func_02003e98
    /* AC */ virtual BOOL vfunc_ac(void); // func_02003e90
    /* B0 */ virtual BOOL vfunc_b0(void); // func_02003e88
    /* B4 */ virtual BOOL vfunc_b4(void); // func_02003e80
    /* B8 */ virtual void vfunc_b8(/* ? */); // func_02003e78
    /* BC */ virtual s32 vfunc_bc(void); // func_02003e70
    /* C0 */ virtual void vfunc_c0(s32); // func_02032800
    /* C4 */ virtual void vfunc_c4(/* ? */); // func_0203288c
    /* C8 */ virtual void vfunc_c8(s32); // func_02032918
    /* CC */ virtual void vfunc_cc(/* ? */); // func_020329a4
    /* D0 */ virtual void vfunc_d0(void); // func_02033aa4
    /* D4 */ virtual void vfunc_d4(void); // func_02033b14
    /* D8 */ virtual void vfunc_d8(/* ? */); // func_02032c00
    /* DC */ virtual void vfunc_dc(/* ? */); // func_02003e6c
    /* E0 */ virtual void vfunc_e0(/* ? */); // func_02032e98
    /* E4 */ virtual void vfunc_e4(/* ? */); // func_02031040
    /* E8 */ virtual void vfunc_e8(void); // func_02033efc
    /* EC */ virtual ~ScrollMenu(); // D1 func_02030fb4, D0 func_02031044

    ScrollMenu();
    void func_02031944();
    void _020316a8(s32, s32, s32, s32);
    void _02031a70(void);
    void _02032b64(void);
    s32 _02032f6c(s32 index);
    s32 _02032f94(s32 index);
    void _020333d8(s32 row, s32 cursor);
    void _0203344c(s32 index);
    void _02033f88(void);
    void _02033fd8(void);
    void _02033fe8(void);
    BOOL _02033ff8(void);

    inline s32 GetSelectedIndex(void)
    {
        return this->unk_1c[this->unk_52 * this->unk_5d + this->unk_54];
    }
};
} // namespace menu

class UnitScrollMenu : public menu::ScrollMenu
{
public:
    STRUCT_PAD(0x80, 0x84);
    /* 84 */ VramAllocaterFast * unk_84;
    /* 88 */ VramAllocaterFast * unk_88;
    /* 8C */ VramAllocaterFast * unk_8c;
    /* 90 */ u8 * unk_90;
    /* 94 */ BOOL unk_94;

    /* 014 */ virtual void vfunc_14(/* ? */); // func_02002fe4
    /* 048 */ virtual void vfunc_48(void); // func_02003884
    /* 0E4 */ virtual void vfunc_e4(/* ? */); // func_02003c3c
    /* 0EC */ virtual ~UnitScrollMenu(); // D1 func_020029ac, D0 func_02002af4
    /* 0F4 */ virtual Unit * vfunc_f4(s32); // func_020035b0
    /* 0F8 */ virtual void vfunc_f8(/* ? */); // func_0200359c
    /* 0FC */ virtual void vfunc_fc(/* ? */); // func_02003574
    /* 100 */ virtual void vfunc_100(/* ? */); // func_02003be0
    /* 104 */ virtual void vfunc_104(/* ? */); // func_02003be8
    /* 108 */ virtual BOOL vfunc_108(s32); // func_02003bf0
    /* 10C */ virtual void vfunc_10c(/* ? */); // func_02003c1c
    /* 110 */ virtual void vfunc_110(/* ? */); // func_0200357c
    /* 114 */ virtual void vfunc_114(/* ? */); // func_02003584
    /* 118 */ virtual void vfunc_118(/* ? */); // func_0200358c
    /* 11C */ virtual void vfunc_11c(/* ? */); // func_02003594
    /* 120 */ virtual void vfunc_120(/* ? */); // func_02002aec
    /* 124 */ virtual void vfunc_124(/* ? */); // func_02002d7c
    /* 128 */ virtual void vfunc_128(/* ? */); // func_020035b8
    /* 12C */ virtual void vfunc_12c(/* ? */); // func_020036ac
    /* 130 */ virtual void vfunc_130(/* ? */); // func_0200378c
    /* 134 */ virtual void vfunc_134(/* ? */); // func_02003798
    /* 138 */ virtual void vfunc_138(/* ? */); // func_020037a4
    /* 13C */ virtual void vfunc_13c(/* ? */); // func_02003bdc
    /* 140 */ virtual void vfunc_140(/* ? */); // func_02003c4c
};

class DialogBase : public Menu
{
public:
    /* 50 */ void * unk_50;

    DialogBase()
    {
        this->unk_50 = NULL;
    }

    /* 0D8 */ virtual void vfunc_d8(void);
    /* 0DC */ virtual void vfunc_dc(void);
    /* 12C */ virtual void vfunc_12c(void);

    /* 130 */ virtual ~DialogBase()
    {
        if (this->unk_50 != NULL)
        {
            gHeap.Free(this->unk_50);
        }
    }
};

class DialogItem : public MenuItem
{
public:
    /* A8 */ virtual void vfunc_a8(Menu *, MenuItemState *);
    /* AC */ virtual s32 vfunc_ac(MenuItemState *, s32, s32, u32, s32);
    /* C8 */ virtual u32 vfunc_c8(MenuItemState *);
};

class Dialog : public DialogBase
{
public:
    /* 54 */ char * unk_54;

    Dialog();

    /* 130 */ virtual ~Dialog()
    {
    }

    /* 008 */ virtual void vfunc_08(void);
    /* 010 */ virtual void vfunc_10(void);
    /* 014 */ virtual void vfunc_14(void);
    /* 018 */ virtual void vfunc_18(void);
    /* 0D8 */ virtual void vfunc_d8(void);
    /* 0E8 */ virtual void vfunc_e8(void);
    /* 0EC */ virtual void vfunc_ec(void);
    /* 0F0 */ virtual void vfunc_f0(s32, s32, s32, s32);
    /* 0F4 */ virtual void vfunc_f4(s32, s32, s32, s32);
    /* 0FC */ virtual void vfunc_fc(s32, s32, s32, s32);
    /* 100 */ virtual void vfunc_100(s32, s32, s32, s32);
    /* 108 */ virtual void vfunc_108(s32, s32, s32, s32);
    /* 128 */ virtual void vfunc_128(void);
};

class DialogYesNo : public Dialog
{
public:
    /* 58 */ u32 unk_58;

    DialogYesNo() {};
    /* 130 */ virtual ~DialogYesNo()
    {
    }
};

class DialogItemYes : public DialogItem
{
public:
    /* 000 */ virtual char * vfunc_00(void)
    {
        return GetText("M_はい");
    }

    /* 028 */ virtual s32 vfunc_28(void)
    {
        return 0;
    }
};

class DialogItemNo : public DialogItem
{
public:
    /* 000 */ virtual char * vfunc_00(void)
    {
        return GetText("M_いいえ");
    }

    /* 014 */ virtual s32 vfunc_14(void)
    {
        return 8;
    }

    /* 01C */ virtual s32 vfunc_1c(void)
    {
        return 0x81;
    }

    /* 028 */ virtual s32 vfunc_28(void)
    {
        return 0;
    }
};

// EC ??? _ZN4MenuC1Ev
// EC ??? _ZN4MenuD1Ev
// EC ??? _ZN4MenuD0Ev
// EC ??? _ZN4MenuD2Ev
// EC ??? ProcMenu_0202d618
// EC ??? ProcMenu_0202d630
// EC ??? ProcMenu_0202d678
// EC ??? ProcMenu_0202d688
// EC ??? ProcMenu_0202d6bc
// EC ??? ProcMenu_0202d6cc
// EC ??? ProcMenu_0202d6e4
// EC ??? _ZN4Menu9_0202d6fcEl
// EC ??? _ZN8MenuItem8vfunc_acEP13MenuItemStatellml
// EC ??? _ZN8MenuItem8vfunc_c8EP13MenuItemState
// EC ??? _ZN8MenuItem8vfunc_10EP13MenuItemState
// EC ??? _ZN8MenuItem8vfunc_b4EP4MenuP13MenuItemState
// EC ??? _ZN8MenuItem8vfunc_b8EP4MenuP13MenuItemState
// EC ??? _ZN8MenuItem8vfunc_bcEP4MenuP13MenuItemState
// EC ??? _ZN8MenuItem8vfunc_c0EP4MenuP13MenuItemState
EC BOOL func_0202dad0(MenuItemState * menuItemState, Menu * menu);
// EC ??? _ZN4Menu8vfunc_78Ev
// EC ??? _ZN4Menu8vfunc_7cEv
// EC ??? _ZN4Menu8vfunc_80Ev
// EC ??? _ZN4Menu8vfunc_84Ev
// EC ??? _ZN4Menu8vfunc_88Ev
// EC ??? _ZN4Menu8vfunc_8cEv
// EC ??? _ZN4Menu8vfunc_90Ev
// EC ??? _ZN4Menu8vfunc_64Ev
// EC ??? _ZN4Menu8vfunc_bcEv
// EC ??? _ZN4Menu8vfunc_c0Ev
// EC ??? _ZN4Menu8vfunc_c4Ev
// EC ??? _ZN4Menu8vfunc_c8Ev
// EC ??? _ZN4Menu8vfunc_b0EP13MenuItemStatell
// EC ??? _ZN4Menu8vfunc_b4Ev
// EC ??? _ZN4Menu8vfunc_68El
// EC ??? _ZN4Menu8vfunc_6cEl
// EC ??? _ZN4Menu8vfunc_70El
// EC ??? _ZN4Menu8vfunc_74El
// EC ??? _ZN4Menu8vfunc_d8Ev
// EC ??? _ZN4Menu8vfunc_dcEv
// EC ??? _ZN4Menu8vfunc_ccEv
// EC ??? _ZN4Menu8vfunc_d0El
// EC ??? _ZN4Menu8vfunc_d4El
// EC ??? _ZN4Menu8vfunc_f0Ellll
// EC ??? _ZN4Menu8vfunc_e8Ev
// EC ??? _ZN4Menu8vfunc_f4Ellll
// EC ??? _ZN4Menu8vfunc_ecEv
// EC ??? _ZN4Menu8vfunc_fcEllll
// EC ??? _ZN4Menu8vfunc_f8EPvllll
// EC ??? _ZN4Menu9vfunc_100Ellll
// EC ??? _ZN4Menu9vfunc_108Ellll
// EC ??? _ZN4Menu9vfunc_104EPvllll
// EC ??? _ZN4Menu9vfunc_10cEv
// EC ??? _ZN4Menu9vfunc_110Ev
// EC ??? _ZN4Menu9_0202f020Ell
// EC ??? _ZN4Menu9_0202f030Ell
// EC ??? _ZN4Menu9_0202f040Elll
// EC ??? _ZN4Menu9vfunc_118Ev
// EC ??? _ZN4Menu8vfunc_08Ev
// EC ??? _ZN4Menu8vfunc_0cEv
// EC ??? _ZN4Menu8vfunc_10Ev
// EC ??? _ZN4Menu8vfunc_14Ev
// EC ??? _ZN4Menu8vfunc_18Ev
// EC ??? _ZN4Menu8vfunc_1cEv
// EC ??? _ZN4Menu9vfunc_11cEv
// EC ??? _ZN4Menu9vfunc_120Ev
// EC ??? _ZN4Menu9_0202f674Ev
// EC ??? _ZN4Menu9_0202f6d0Ev
// EC ??? _ZN4Menu9_0202f72cEv
// EC ??? _ZN4Menu9_0202f7d0Ev
// EC ??? _ZN4Menu9vfunc_124Ev
// EC ??? _ZN4Menu9_0202f860Ev
// EC ??? _ZN4Menu9vfunc_12cEv
// EC ??? _ZN4Menu9_0202f8c4Ev
// EC ??? _ZN4Menu9vfunc_128Ev
// EC ??? StartMenu
EC void StartChildMenu(Menu *, MenuItem **, ProcPtr, u32, u8);
EC void func_0202fc30(Menu *, s32, s32);
EC void func_0202fd1c(Menu *, s32, s32);
// EC ??? func_0202fe14
// EC ??? func_0202fe4c
// EC ??? func_0202fe88
EC void func_0202fe9c(Menu *, s32);
// EC ??? func_0202febc
EC void func_0202fef8(Menu * menu);
EC void func_0202ff08(void);
EC void LockMenu(Menu * menu);
EC void UnlockMenu(Menu * menu);
// EC ??? IsMenuLocked
EC BOOL func_0202ff50(Menu * menu);
// EC ??? IsMenuActive
EC Menu * func_0202ff8c(ProcMenu * proc);
EC Menu * func_0202ffb4(ProcPtr proc);
EC Menu * func_0202ffd8(ProcPtr proc);
// EC ??? _ZN9SplitMenu8vfunc_b0EP13MenuItemStatell
// EC ??? _ZN9SplitMenu8vfunc_08Ev
// EC ??? _ZN9SplitMenu8vfunc_0cEv
// EC ??? _ZN8ProcMenuD0Ev
// EC ??? _ZN8ProcMenuD1Ev
// EC ??? _ZN9SplitMenu9vfunc_108Ellll
// EC ??? _ZN9SplitMenu9vfunc_100Ellll
// EC ??? _ZN9SplitMenu8vfunc_fcEllll
// EC ??? _ZN9SplitMenu8vfunc_ecEv
// EC ??? _ZN9SplitMenu8vfunc_e8Ev
EC void func_02031594(menu::ScrollMenu *, menu::ScrollMenuItem *, s32, s32, s32, ProcPtr, s32);
EC void func_02033fb4(menu::ScrollMenu *);
EC menu::ScrollMenu * func_02034008(ProcPtr proc);

#endif // MENU_HPP