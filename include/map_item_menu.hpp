#ifndef MAP_ITEM_MENU_HPP
#define MAP_ITEM_MENU_HPP

#include "global.h"

#include "map_menu_base.hpp"
#include "menu.hpp"
#include "proc_ex.hpp"
#include "unit.hpp"

enum
{
    ITEM_MENU_MODE_0 = 0,
    ITEM_MENU_MODE_1 = 1,
    ITEM_MENU_MODE_4 = 4,
    ITEM_MENU_MODE_5 = 5,
    ITEM_MENU_MODE_6 = 6,
    ITEM_MENU_MODE_11 = 11,
    ITEM_MENU_MODE_12 = 12,
};

namespace map
{
class ItemMenu : public BMapMenu
{
public:
    /* 50 */ ProcEx * unk_50;

    /* 000 */ virtual void vfunc_00(void);
    /* 024 */ virtual s32 vfunc_24(MenuItemState * menuItemState, s32 arg1);
    /* 028 */ virtual s32 vfunc_28(s32 arg0);
    /* 0B8 */ virtual void vfunc_b8(s32 arg0);
    /* 0D8 */ virtual void vfunc_d8(void);
    /* 0DC */ virtual void vfunc_dc(void);
    /* 0E8 */ virtual void vfunc_e8(void);
    /* 0EC */ virtual void vfunc_ec(void);
    /* 114 */ virtual void vfunc_114(void);
    /* 11C */ virtual void vfunc_11c(void);
    /* 130 */ virtual ~ItemMenu();
};

class ItemSubMenu : public BMapMenu
{
public:
    /* 000 */ virtual void vfunc_00(void);
    /* 008 */ virtual void vfunc_08(void);
    /* 024 */ virtual s32 vfunc_24(MenuItemState * menuItemState, s32 arg1);
    /* 028 */ virtual s32 vfunc_28(s32 arg0);
    /* 0DC */ virtual void vfunc_dc(void);
    /* 0EC */ virtual void vfunc_ec(void);
    /* 0F0 */ virtual void vfunc_f0(s32 x, s32 y, s32 width, s32 height);
};

class MII_UnitItem : public MenuItem
{
public:
    /* 04 */ virtual char * vfunc_04(MenuItemState * menuItemState);
    /* 0C */ virtual char * vfunc_0c(MenuItemState * menuItemState);
    /* 18 */ virtual s32 vfunc_18(s32 slot);
    /* 24 */ virtual s32 vfunc_24(Menu * menu, MenuItemState * menuItemState);
    /* 28 */ virtual s32 vfunc_28(void);
    /* 3C */ virtual s32 vfunc_3c(Menu * menu, MenuItemState * menuItemState);
    /* 48 */ virtual s32 vfunc_48(Menu * menu, MenuItemState * menuItemState);
    /* 74 */ virtual void vfunc_74(MenuItemState * menuItemState);
    /* 80 */ virtual void vfunc_80(MenuItemState * menuItemState);
    /* A4 */ virtual void vfunc_a4(MenuItemState * menuItemState);
    /* AC */ virtual s32 vfunc_ac(MenuItemState * menuItemState, s32 bg, s32 y, s32 arg3, s32 arg4);
    /* C4 */ virtual u32 vfunc_c4(void);
    /* D4 */ virtual u32 vfunc_d4(void);
};

class MIIS_Equip : public MenuItem
{
public:
    /* 00 */ virtual char * vfunc_00(void);
    /* 14 */ virtual s32 vfunc_14(void);
    /* 24 */ virtual s32 vfunc_24(Menu * menu, MenuItemState * menuItemState);
};

class MIIS_Trade : public MenuItem
{
public:
    /* 00 */ virtual char * vfunc_00(void);
    /* 14 */ virtual s32 vfunc_14(void);
    /* 1C */ virtual s32 vfunc_1c(void);
};

class MIIS_Use : public MenuItem
{
public:
    /* 00 */ virtual char * vfunc_00(void);
    /* 14 */ virtual s32 vfunc_14(void);
    /* 20 */ virtual s32 vfunc_20(MenuItemState * menuItemState);
};

class MIIS_TakeOff : public MenuItem
{
public:
    /* 00 */ virtual char * vfunc_00(void);
    /* 14 */ virtual s32 vfunc_14(void);
    /* 24 */ virtual s32 vfunc_24(Menu * menu, MenuItemState * menuItemState);
};

class MIIS_PutOff : public MenuItem
{
public:
    /* 00 */ virtual char * vfunc_00(void);
    /* 14 */ virtual s32 vfunc_14(void);
    /* 24 */ virtual s32 vfunc_24(Menu * menu, MenuItemState * menuItemState);
};

class DI_ReserveYes : public DialogItemYes
{
public:
    /* 1C */ virtual s32 vfunc_1c(void);
};

class DI_ItemToTransporterYes : public DialogItemYes
{
public:
    /* 24 */ virtual s32 vfunc_24(Menu * menu, MenuItemState * menuItemState);
};

class DI_ItemPutOffYes : public DialogItemYes
{
public:
    /* 24 */ virtual s32 vfunc_24(Menu * menu, MenuItemState * menuItemState);
};

class ItemOverflowPutOffDialogYesNo : public BMapDialogYesNo
{
public:
    /* 020 */ virtual s32 vfunc_20(s32 arg0);
    /* 028 */ virtual s32 vfunc_28(s32 arg0);
    /* 130 */ virtual ~ItemOverflowPutOffDialogYesNo();
};

class ItemPutOffDialogYesNo : public BMapDialogYesNo
{
public:
    /* 11C */ virtual void vfunc_11c(void);
};
} // namespace map

class ProcItemGet : public ProcEx
{
public:
    /* 38 */ struct Unit * pUnit;
    /* 3C */ Item item;
    /* 40 */ s32 amount;
    /* 44 */ s32 songId;
    /* 48 */ u8 unk_48;
    /* 49 */ u8 unk_49;

    /* 00 */ virtual ~ProcItemGet();
};

EC void func_ov000_021c266c(ProcPtr parent, s32 mode, struct Unit * unit);
EC void func_ov000_021c2ab0(struct Unit * unit, Item * item, ProcPtr parent);
EC void func_ov000_021c2c38(struct Unit * unit, s32 iid, ProcPtr parent);
EC void func_ov000_021c2c60(struct Unit * unit, Item * item);
EC void func_ov000_021c2ca0(struct Unit * unit, s32 iid);
EC void func_ov000_021c2cc8(s32 amount, ProcPtr parent);
EC void StartWeaponBrokePopupMaybe(struct Unit * unit, struct ItemData * item, ProcPtr parent);
EC void func_ov000_021c2e6c(struct Unit * unit, s32 slot, ProcPtr parent, BOOL clear);

#endif // MAP_ITEM_MENU_HPP
