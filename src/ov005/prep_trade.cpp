#include "global.h"

#include <new>

#include "button.hpp"
#include "font.hpp"
#include "hardware.hpp"
#include "item.hpp"
#include "menu.hpp"
#include "oam.h"
#include "proc_ex.hpp"
#include "unit.hpp"

#include "unknown_data.h"
#include "unknown_funcs.h"
#include "unknown_types.hpp"

class UnkStruct_02217560
{
public:
    STRUCT_PAD(0x00, 0x0C);
    /* 0C */ s32 unk_0c;
    /* 10 */ u8 unk_10;
    STRUCT_PAD(0x11, 0x14);
    /* 14 */ Unit * unk_14;
    /* 18 */ Unit * unk_18;
    /* 1C */ s32 unk_1c;
};

extern UnkStruct_02217560 * data_ov005_02217560;

EC void StartChildMenu(Menu * menu, MenuItem ** menuItems, ProcPtr parent, u32, u8);
EC void func_020113d0(u16 *, u16, s32);
EC void func_0202b31c(s32, s32, u16, s32, s32, s32);

enum
{
    L_PREP_ILIST = 14,
};

namespace sally
{

class TradeMenu;

class TradeConst
{
};

class Trade : public ProcEx, public TradeConst
{
public:
    /* 38 */ Unit * pLeftUnit;
    /* 3C */ Unit * pRightUnit;
    /* 40 */ TradeMenu * pMenu;
    /* 44 */ Button * pButton;
    /* 48 */ s32 selectedSlot;
    /* 4C */ u8 itemsChanged;

    Trade(Unit * rightUnit, Unit * leftUnit)
    {
        this->pLeftUnit = leftUnit;
        this->pRightUnit = rightUnit;

        if (data_ov005_02217560->unk_0c == L_PREP_ILIST)
        {
            this->selectedSlot = data_ov005_02217560->unk_1c + UNIT_ITEM_COUNT;
        }
        else
        {
            this->selectedSlot = -1;
        }

        this->itemsChanged = 0;

        func_ov005_02204c20(this, 1);

        func_0202a4dc(0, 0);
        func_0202a5e0(gpActiveScreenSt->bgTiles[2], 0, 1);
        func_0202b294((void *)gpActiveScreenSt->objVram, 0, 0);

        func_020356dc(3);
        func_020356c8(gpActiveScreenSt->objVram + 0x100);
        func_020356dc(17);

        func_020a8f40("/shop");

        func_0201177c("title.cg", gpActiveScreenSt->bgTiles[2] + 0x1000);
        func_02011a70("title.cl", 0xE0, 0, 0);
        func_02011a30("title.rect", gpActiveScreenSt->tilemap[2], 0x80, 7);

        gpActiveScreenSt->unk_3e |= 4;

        func_020a8f40("/window");

        func_0201177c("nameplate.cg", (void *)(gpActiveScreenSt->objVram + 0x300));
        func_02011a70("nameplate.cl", 0x280, 0, 0);

        if (this->selectedSlot == -1)
        {
            this->pButton = StartButton(this, BUTTON_KIND_B_END, 12, 2, 2);
        }
        else
        {
            this->pButton = StartButton(this, BUTTON_KIND_B_CANCEL, 12, 2, 2);
        }

        this->pButton->SetPosition(112, 0);
        this->pButton->func_020354bc(0);

        func_020512cc(this, 9, 0x38, 5);
        StartShopProcItemHelpBrightOBJ(this, 0x50, 6, 8);
    }

    /* 00 */ virtual ~Trade()
    {
        if (this->itemsChanged != 0)
        {
            this->pLeftUnit->CompactItems();
            this->pRightUnit->CompactItems();
            this->pLeftUnit->EquipItem(-1);
            this->pRightUnit->EquipItem(-1);
            func_0204e2d0(1);
        }
    }

    static Trade * Get(void);

    inline void SetSelectedSlot(s32 slot)
    {
        this->selectedSlot = slot;
    }

    inline void SetItemsChanged(u8 changed)
    {
        this->itemsChanged = changed;
    }

    static inline Item * GetItem(s32 slot)
    {
        if (slot < UNIT_ITEM_COUNT)
        {
            return &Trade::Get()->pLeftUnit->items[slot];
        }
        else
        {
            return &Trade::Get()->pRightUnit->items[slot - UNIT_ITEM_COUNT];
        }
    }

    static inline ItemData * GetItemData(s32 slot)
    {
        if (slot < UNIT_ITEM_COUNT)
        {
            return Trade::Get()->pLeftUnit->items[slot].GetData();
        }
        else
        {
            return Trade::Get()->pRightUnit->items[slot - UNIT_ITEM_COUNT].GetData();
        }
    }

    void StartMenu(void);
    void _0220d2ac(void);
    void _0220d2d4(void);
};

class TradeMenu : public Menu
{
public:
    /* 120 */ virtual void vfunc_120(void)
    {
        this->vfunc_d0(4);
        this->Menu::vfunc_120();

        return;
    }

    /* 000 */ virtual void vfunc_00(void)
    {
        this->unk_2c = 1;
        this->unk_14 = 1;
        this->unk_18 = 0;
        this->unk_30 = 2;
        this->unk_1c = 0;
        this->unk_20 = 1;
        this->unk_24 = 0;
        this->unk_28 = 0;
        this->unk_34 = 2;
        this->unk_35 = 6;
        this->unk_48 = 5;

        return;
    }

    /* 0D8 */ virtual void vfunc_d8(void)
    {
        s32 bg;
        Unit * unit;

        this->Menu::vfunc_d8();

        bg = this->unk_2c;

        unit = Trade::Get()->pLeftUnit;
        func_0202972c(
            data_021970c4, unit->GetName(), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], 1, 5, 0xDD, 0,
            40, 0, 0);

        unit = Trade::Get()->pRightUnit;
        func_0202972c(
            data_021970c4, unit->GetName(), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], 26, 5, 0xE7,
            0, 40, 0, 0);

        return;
    }

    /* 110 */ virtual void vfunc_110(void)
    {
        MenuItemState * selectedState;
        s32 selected = Trade::Get()->selectedSlot;

        if (selected != -1)
        {
            selectedState = &this->unk_0c[selected];

            func_0202b31c(
                selectedState->unk_04 * 8 - 16, selectedState->unk_05 * 8,
                OAM2_PAL(this->unk_28) | (this->unk_41 & 3) << 10 |
                    OAM2_CHR(static_cast<s32>(this->unk_24) >> gpActiveScreenSt->dispIo->dispcnt.bit_13_14),
                this->unk_42 + 1, 1, 1);
        }

        this->Menu::vfunc_110();

        return;
    }

    /* 114 */ virtual void vfunc_114(void)
    {
        func_01ffc404(
            0, 32, OAM2_PAL(4) | OAM2_LAYER(2) | OAM2_CHR(24 >> gpActiveScreenSt->dispIo->dispcnt.bit_13_14),
            Sprite_64x32, 0);
        func_01ffc5d4(
            256, 32, OAM2_PAL(4) | OAM2_LAYER(2) | OAM2_CHR(24 >> gpActiveScreenSt->dispIo->dispcnt.bit_13_14),
            Sprite_64x32, 0);

        return;
    }

    /* 0A0 */ virtual BOOL vfunc_a0(void)
    {
        return Trade::Get()->pButton->func_02035450();
    }

    /* 028 */ virtual s32 vfunc_28(s32 arg0)
    {
        if ((arg0 & 0x3F) == 0 ? TRUE : FALSE)
        {
            return arg0;
        }

        if (Trade::Get()->selectedSlot == -1)
        {
            Proc_Release((Proc *)Trade::Get());

            if (data_ov005_02217560->unk_0c == L_PREP_ILIST)
            {
                func_ov005_022054b0(L_PREP_ILIST);
            }
        }
        else
        {
            func_0202fd1c(this, Trade::Get()->selectedSlot, 0);
            Trade::Get()->SetSelectedSlot(-1);
            func_02034930(5, 12, -1);
        }

        return MENU_ACTION_x80;
    }
};

class TradeMenuItem : public MenuItem
{
public:
    /* D4 */ virtual u32 vfunc_d4(void)
    {
        return UNIT_ITEM_COUNT * 2;
    }

    /* 18 */ virtual s32 vfunc_18(s32 slot)
    {
        s32 availability = MENU_ENABLED;

        if (data_ov005_02217560->unk_0c == L_PREP_ILIST && slot < UNIT_ITEM_COUNT)
        {
            if (slot == Trade::Get()->pLeftUnit->GetItemCount())
            {
                availability |= MENU_ACTIVE;
            }
        }

        return availability;
    }

    /* C4 */ virtual u32 vfunc_c4(void)
    {
        return 12;
    }

    /* NONMATCHING */
    /* AC */ virtual s32 vfunc_ac(MenuItemState * menuItemState, s32 bg, s32 tile, u32 pal, s32 unused)
    {
        s32 color;
        s32 slot = menuItemState->unk_08;
        s32 x = menuItemState->unk_04;
        s32 y = menuItemState->unk_05;
        u16 icon;

        icon = Trade::GetItemData(slot)->weaponIcon;

        if (icon != 0)
        {
            func_0203565c(gpActiveScreenSt->bgTiles[bg] + tile * 0x20, icon, 1);
            func_020113d0(gpActiveScreenSt->tilemap[bg] + x + y * 0x20, tile, 3);
        }

        if (slot < UNIT_ITEM_COUNT)
        {
            if (Trade::Get()->pLeftUnit->CanEquip(slot, 1) || Trade::Get()->pLeftUnit->CanUseItem(slot))
            {
                color = MENU_COLOR_WHITE;
            }
            else
            {
                color = MENU_COLOR_GRAY;
            }
        }
        else
        {
            if (Trade::Get()->pRightUnit->CanEquip(slot - UNIT_ITEM_COUNT, 1) ||
                Trade::Get()->pRightUnit->CanUseItem(slot - UNIT_ITEM_COUNT))
            {
                color = MENU_COLOR_WHITE;
            }
            else
            {
                color = MENU_COLOR_GRAY;
            }
        }

        if (GetItemDBIndex(Trade::GetItemData(slot)) != 0)
        {
            if (Trade::GetItemData(slot)->attributes & IA_UNK_63)
            {
                data_021970c4->SetColor(MENU_COLOR_BLUE);
            }
            else
            {
                data_021970c4->SetColor(color);
            }

            func_020295ec(
                data_021970c4, func_0203802c(Trade::GetItemData(slot)), gpActiveScreenSt->bgTiles[bg],
                gpActiveScreenSt->tilemap[bg], x + 2, y, tile + 4, pal, 0, 0);
        }

        data_021970c4->SetColor(color);

        if (Trade::GetItemData(slot)->uses != 0)
        {
            func_02029850(
                data_021970c4, Trade::GetItem(slot)->uses, gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg],
                x + 11, y, tile + 18, pal, 0);
        }

        return 22;
    }

    /* 74 */ virtual void vfunc_74(MenuItemState * menuItemState)
    {
        static s32 sToggle;

        ItemData * item = Trade::GetItemData(menuItemState->unk_08);
        s32 tile = 0xF1;

        if (sToggle & 1)
        {
            tile += 0x80;
        }

        sToggle++;
        sToggle &= 1;

        func_02039854(item, 1, 0, 20, tile, 0);

        return;
    }

    /* 80 */ virtual void vfunc_80(MenuItemState * menuItemState)
    {
        func_02010f98(TILEMAP_LOCATED(gpActiveScreenSt->tilemap[1], 0, 20), 32, 4);
        gpActiveScreenSt->unk_3e |= 2;

        return;
    }

    /* A4 */ virtual void vfunc_a4(MenuItemState * menuItemState)
    {
        if (!(Trade::GetItem(menuItemState->unk_08)->flags & ITEM_FLAG_EQUIPPED))
        {
            return;
        }

        func_01ffc404(
            OAM1_X(menuItemState->unk_04 * 8 + 4), OAM0_Y(menuItemState->unk_05 * 8 + 4),
            OAM2_PAL(1) | OAM2_CHR(8 >> gpActiveScreenSt->dispIo->dispcnt.bit_13_14), Sprite_16x16, 0);

        return;
    }

    /* B0 */ virtual void vfunc_b0(Menu * menu, MenuItemState * menuItemState)
    {
        MenuItemState * selectedState;
        s32 selected = Trade::Get()->selectedSlot;

        if (selected == -1)
        {
            return;
        }

        selectedState = &menu->unk_0c[selected];
        menu->vfunc_fc(selectedState->unk_04, selectedState->unk_05, menu->unk_36 - 2, selectedState->unk_07);

        return;
    }

    /* B4 */ virtual void vfunc_b4(Menu * menu, MenuItemState * menuItemState)
    {
        MenuItemState * selectedState;
        s32 selected = Trade::Get()->selectedSlot;

        this->MenuItem::vfunc_b4(menu, menuItemState);

        if (selected == -1)
        {
            return;
        }

        selectedState = &menu->unk_0c[selected];
        menu->vfunc_fc(selectedState->unk_04, selectedState->unk_05, menu->unk_36 - 2, selectedState->unk_07);

        return;
    }

    /* 24 */ virtual s32 vfunc_24(Menu * menu, MenuItemState * menuItemState)
    {
        Item swap;
        s32 slot = menuItemState->unk_08;
        s32 selected = Trade::Get()->selectedSlot;
        s32 target;

        if (Trade::GetItemData(slot)->attributes & IA_FIRE_EMBLEM)
        {
            return MENU_ACTION_x100;
        }

        if (selected == -1)
        {
            Trade::Get()->SetSelectedSlot(slot);

            if (!Trade::GetItem(slot)->IsEmpty())
            {
                if (slot < UNIT_ITEM_COUNT)
                {
                    if (Trade::Get()->pRightUnit->items[UNIT_ITEM_COUNT - 1].IsValid())
                    {
                        target = slot + UNIT_ITEM_COUNT;
                    }
                    else
                    {
                        target = Trade::Get()->pRightUnit->GetItemCount() + UNIT_ITEM_COUNT;
                    }
                }
                else
                {
                    if (Trade::Get()->pLeftUnit->items[UNIT_ITEM_COUNT - 1].IsValid())
                    {
                        target = slot - UNIT_ITEM_COUNT;
                    }
                    else
                    {
                        target = Trade::Get()->pLeftUnit->GetItemCount();
                    }
                }
            }
            else if (slot < UNIT_ITEM_COUNT)
            {
                target = slot + UNIT_ITEM_COUNT;
            }
            else
            {
                target = slot - UNIT_ITEM_COUNT;
            }

            func_0202fd1c(menu, target, 1);
            func_02034930(1, 12, -1);
        }
        else if (slot == selected)
        {
            if (gTouchSt->unk_15 == 0)
            {
                return MENU_ACTION_x100;
            }

            func_0202fd1c(menu, Trade::Get()->selectedSlot, 0);
            Trade::Get()->SetSelectedSlot(-1);
            func_02034930(5, 12, -1);

            return MENU_ACTION_x80;
        }
        else
        {
            if (GetItemDBIndex(Trade::GetItemData(slot)) == 0 && GetItemDBIndex(Trade::GetItemData(selected)) == 0)
            {
                return MENU_ACTION_x100;
            }

            Trade::GetItem(slot)->flags &= ~ITEM_FLAG_EQUIPPED;
            swap = Trade::GetItem(slot);
            Trade::GetItem(selected)->flags &= ~ITEM_FLAG_EQUIPPED;
            *Trade::GetItem(slot) = Trade::GetItem(selected);
            *Trade::GetItem(selected) = &swap;

            Trade::Get()->pLeftUnit->CompactItems();
            Trade::Get()->pRightUnit->CompactItems();

            Trade::Get()->SetItemsChanged(1);
            Trade::Get()->SetSelectedSlot(-1);

            func_0202fc30(menu, 0, 1);
            func_0202fd1c(menu, selected, 0);
            func_02034930(5, 12, -1);
        }

        return MENU_ACTION_x40;
    }
};

} // namespace sally

void sally::Trade::StartMenu(void)
{
    static sally::TradeMenuItem sTradeMenuItem;

    // clang-format off
    static MenuItem * sTradeMenuItems[] =
    {
        &sTradeMenuItem,
        NULL,
    };
    // clang-format on

    this->pMenu = new sally::TradeMenu();
    StartChildMenu(this->pMenu, sTradeMenuItems, this, 0, 0);
    this->pMenu->unk_43 = 0;

    return;
}

void sally::Trade::_0220d2ac(void)
{
    this->pMenu->unk_43 = 2;
    this->pButton->func_020354a0();
    Proc_Lock((Proc *)this);

    return;
}

void sally::Trade::_0220d2d4(void)
{
    this->pMenu->unk_43 = 0;
    this->pButton->func_020354bc(0);

    return;
}

EC void SallyTrade_0220d2f0(sally::Trade * proc)
{
    proc->_0220d2d4();
    return;
}

EC void SallyTrade_0220d2fc(sally::Trade * proc)
{
    proc->_0220d2ac();
    return;
}

EC void SallyTrade_StartMenu(sally::Trade * proc)
{
    proc->StartMenu();
    return;
}

// clang-format off

struct ProcCmd ProcScr_Sally_Trade[] =
{
    PROC_NAME,
    PROC_SLEEP(0),
    PROC_CALL(SallyTrade_StartMenu),
    PROC_FADE_FROM_BLACK(8, 0, TRUE),
    PROC_CALL(SallyTrade_0220d2fc),
    PROC_CALL(SallyTrade_0220d2f0),
    PROC_FADE_TO_BLACK(8, 0, TRUE),
    PROC_END,
};

// clang-format on

sally::Trade * sally::Trade::Get(void)
{
    return static_cast<sally::Trade *>(Proc_Find(ProcScr_Sally_Trade));
}

EC void StartSally_Trade(ProcPtr parent)
{
    data_ov005_02217560->unk_10 = 0;
    new (Proc_StartBlocking(ProcScr_Sally_Trade, parent))
        sally::Trade(data_ov005_02217560->unk_18, data_ov005_02217560->unk_14);
    return;
}
