#include "global.h"

#include <new>

#include "action.hpp"
#include "anime.hpp"
#include "constants/sounds.h"
#include "event.hpp"
#include "font.hpp"
#include "hardware.hpp"
#include "hashtable.hpp"
#include "item.hpp"
#include "map.hpp"
#include "map_item_menu.hpp"
#include "map_menu_base.hpp"
#include "map_sequence.hpp"
#include "menu.hpp"
#include "oam.h"
#include "proc_ex.hpp"
#include "sound_manager.hpp"
#include "unit.hpp"

#include "unknown_data.h"
#include "unknown_funcs.h"
#include "unknown_types.hpp"

extern DialogItemNo data_021970d4;
extern u8 data_ov000_021e3320[];

EC void StartChildMenu(Menu *, void *, ProcPtr, u32, u32);
EC void func_020303bc(Dialog *, char *, void *, ProcPtr, s32, s32);
EC void func_ov000_021d67d0(ProcPtr, char *);
EC void func_ov000_021d67e4(ProcPtr, ItemData *, char *, s32);
EC void func_0203565c(void *, u32, s32);
EC void func_02035694(void *, u8, s32);
EC void func_020113d0(u16 *, u16, s32);
EC void func_02039854(ItemData *, s32, s32, s32, s32, s32);
EC void func_0202a208(Font *, char *, u16 *, s32, s32, u32, u32);
EC void func_0202a30c(Font *, s32, u16 *, s32, s32, u32, u32, s32);
EC void func_01ff9420(MapStateManager_08 *, Unit *, s32, s32);
EC void func_01ff95a4(MapStateManager_08 *, Unit *, s32, s32);
EC void func_ov000_021b9660(MapStateManager_14 *, u32);
EC BOOL func_0202ff50(Menu *);
EC void func_0202ab44(u16 *, s32, s32, s32, s32, u32, u32);
EC void func_0202b260(void *, s32, s32, s32, s32);
EC void func_0202a718(u16 *, s32, s32, s32, s32, s32, s32, s32);
EC void func_01ffc5d4(s32, s32, u16, u16 *, s32);
EC BOOL func_02002038(void *, void *);
EC void func_ov000_021a72a8(void *);
EC UnkStruct_Func_021d33f4_Ret * func_ov000_021d33f4(char *, s32, s32, s32, u16, s32, s32, u8, u8, u8);
EC void func_ov000_021d2c58(UnkStruct_Func_021d33f4_Ret *, s32);
EC s32 func_02039400(s32, s32);

static Unit * sUnit;
static u32 sMode;
static s32 sSlot;
static Item sItem;

static inline BOOL IsActionNone(s32 action)
{
    return (action & 0x3F) == 0;
}

static inline s32 GetX(Unit * unit)
{
    return unit->xPos;
}

static inline s32 GetY(Unit * unit)
{
    return unit->yPos;
}

static inline s32 GetXMin(void)
{
    return gMapStateManager->unk_24;
}

static inline s32 GetYMin(void)
{
    return gMapStateManager->unk_25;
}

static inline s32 GetXMax(void)
{
    return gMapStateManager->unk_26;
}

static inline s32 GetYMax(void)
{
    return gMapStateManager->unk_27;
}

static inline Unit * GetCurUnit(void)
{
    return sUnit;
}

static inline MapStateManager_04 * GetMapState04(MapStateManager * manager)
{
    return manager->unk_04;
}

static inline Item * GetItem(s32 slot)
{
    if (slot == UNIT_ITEM_COUNT)
    {
        return &sItem;
    }

    return &sUnit->items[slot];
}

namespace map
{

class DI_ReserveYes : public DialogItemYes
{
public:
    /* 1C */ virtual s32 vfunc_1c(void)
    {
        func_ov000_021bc9e4(gMapStateManager->unk_14->unk_04);
        func_ov000_021b0e34(
            gMapStateManager->unk_04->pUnit->xPos, gMapStateManager->unk_04->pUnit->yPos, ACTION_STAFF,
            gMapStateManager->unk_04->pUnit->id, gActionSt->unk_37);
        PlayerPhase_GotoLabel(L_PLAYERPHASE_40, 0, 0);
        return MENU_ACTION_x40 | MENU_ACTION_x20;
    }
};

class ItemMenu : public BMapMenu
{
public:
    /* 50 */ UnkStruct_Func_021d33f4_Ret * pDeadLockIcon;

    ItemMenu(u32 mode)
    {
        sMode = mode;

        if (sUnit->force->id != data_ov000_021e3324->unk_01)
        {
            func_ov000_021b9660(gMapStateManager->unk_14, sUnit->force->id);
        }
    }

    /* 000 */ virtual void vfunc_00(void)
    {
        u16 * tilemap;
        VmMap_Common * vm;
        u32 dst;

        this->BMapMenu::vfunc_00();

        this->unk_34 = 1;
        this->unk_35 = 4;

        tilemap = gpActiveScreenSt->tilemap[2];

        func_020a8f40("/window");
        func_0201177c("itemmenu.sc", TILEMAP_LOCATED(tilemap, 0, 32));
        func_02010d98(TILEMAP_LOCATED(tilemap, 0, 32), 0x600, this->unk_1c, this->unk_20);

        vm = static_cast<VmMap_Common *>(HashTable::Get2("VmMap_OBJFree2"));
        dst = gpActiveScreenSt->objVram;
        dst += vm->unk_04 * 0x20;
        func_0201177c("nameplate.cg", (void *)dst);
        func_02011a70("nameplate.cl", (vm->unk_06 + 0x11) * 0x20, 0, 0);

        if (sMode == ITEM_MENU_MODE_0)
        {
            this->pDeadLockIcon = func_ov000_021d33f4("DeadLockIcon", 0, 0, 0, 0, 0, 11, 0, 0, 1);
            this->pDeadLockIcon->SetPosition(172, 78);
            func_ov000_021d2c58(this->pDeadLockIcon, 1);

            this->pDeadLockIcon->anime->SetLoopingEnabled(TRUE);
        }
        else
        {
            this->pDeadLockIcon = NULL;
        }

        return;
    }

    /* 11C */ virtual void vfunc_11c(void)
    {
        if (sMode != ITEM_MENU_MODE_4)
        {
            return;
        }

        TryShowTutCardForMenu(this->unk_10, 2);
        return;
    }

    /* 0B8 */ virtual void vfunc_b8(s32 arg0)
    {
        gMapStateManager->unk_14->unk_26 = Interpolate(0, 0, -16, arg0, 4);
        return;
    }

    /* 024 */ virtual s32 vfunc_24(MenuItemState * menuItemState, s32 arg1)
    {
        return arg1;
    }

    /* 028 */ virtual s32 vfunc_28(s32 arg0)
    {
        Unit * unit;
        ItemData * item;
        s32 minRange;
        s32 y;
        s32 x;
        MapStateManager_08 * map;
        s32 maxRange;

        if (IsActionNone(arg0))
        {
            return arg0;
        }

        if (sMode == ITEM_MENU_MODE_6)
        {
            gMapStateManager->unk_04->pUnit = NULL;
            PlayerPhase_GotoLabel(L_PLAYERPHASE_36, 0, 0);
            return arg0;
        }

        if (sMode == ITEM_MENU_MODE_11)
        {
            PlayerPhase_GotoLabel(L_PLAYERPHASE_18, 0, 0);

            if (data_ov000_021e3340->unk_07 == 1)
            {
                unit = gMapStateManager->unk_04->pUnit;
                item = gMapStateManager->unk_04->pUnit->items[gActionSt->unk_37].GetData();
                minRange = gMapStateManager->unk_04->pUnit->items[gActionSt->unk_37].GetData()->minRange;
                y = gActionSt->yDecision;
                x = gActionSt->xDecision;
                map = gMapStateManager->unk_08;
                maxRange = item->GetMaxRange(unit);

                func_01ff9300(map, x, y, minRange, maxRange);

                func_ov000_021bc994(
                    gMapStateManager->unk_14->unk_04, 0, gMapStateManager->unk_14->unk_04->unk_10 != 0 ? 2 : 1, 2);
            }

            return arg0;
        }

        func_ov000_021bc9e4(gMapStateManager->unk_14->unk_04);
        PlayerPhase_GotoLabel(L_PLAYERPHASE_11, -1, 0);

        return arg0;
    }

    /* 0E8 */ virtual void vfunc_e8(void)
    {
        s32 width;
        u16 * src;
        s32 x;

        this->Menu::vfunc_e8();

        src = gpActiveScreenSt->tilemap[2];

        func_0201122c(
            TILEMAP_LOCATED(src, 16, 44), TILEMAP_LOCATED(gpActiveScreenSt->tilemap[this->unk_30], 16, 12), 16, 6,
            Interpolate(0, 0, 0x100, this->vfunc_cc(), 4), 0x100, 0, 0);

        if (sMode != ITEM_MENU_MODE_5)
        {
            return;
        }

        width = this->vfunc_d4(16);

        x = 16;

        if (width < 2)
        {
            return;
        }

        x += 8 - (width >> 1);
        func_0202a718(gpActiveScreenSt->tilemap[this->unk_30], x, 3, width, 6, this->unk_1c, this->unk_20, 6);

        return;
    }

    /* 0EC */ virtual void vfunc_ec(void)
    {
        s32 width;
        s32 x;

        this->Menu::vfunc_ec();

        func_02010f98(TILEMAP_LOCATED(gpActiveScreenSt->tilemap[this->unk_30], 16, 12), 16, 6);

        if (sMode != ITEM_MENU_MODE_5)
        {
            return;
        }

        width = this->vfunc_d4(16);
        x = 16;
        x += 8 - (width >> 1);
        func_0202b260(gpActiveScreenSt->tilemap[this->unk_30], x, 3, width, 6);

        return;
    }

    /* 114 */ virtual void vfunc_114(void)
    {
        VmMap_Common * vm = static_cast<VmMap_Common *>(HashTable::Get2("VmMap_OBJFree2"));

        func_01ffc5d4(
            256, 72,
            OAM2_PAL(vm->unk_06 + 1) | OAM2_LAYER(2) |
                OAM2_CHR(vm->unk_04 >> gpActiveScreenSt->dispIo->dispcnt.bit_13_14),
            Sprite_64x32, 0);

        return;
    }

    /* NONMATCHING */
    /* 0D8 */ virtual void vfunc_d8(void)
    {
        VmMap_Common * vm;
        s32 tile;
        s32 pal;
        s32 bg;
        char * text;

        this->Menu::vfunc_d8();

        vm = static_cast<VmMap_Common *>(HashTable::Get2("VmMap_NamePlate"));
        bg = vm->unk_07;

        func_0202972c(
            data_021970c4, sUnit->_0203c284(), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], 26, 10,
            vm->unk_04, vm->unk_06, 40, 0, 0);

        if (sMode == ITEM_MENU_MODE_5)
        {
            vm = static_cast<VmMap_Common *>(HashTable::Get2("VmMap_FontMenuSub"));
            tile = vm->unk_04;
            pal = vm->unk_06;

            if (!(data_02196f0c->state & GAME_STATE_SUPPLY_OFF))
            {
                // "Too many items. Send\none to the convoy."
                text = "MIH_溢輸送隊";
            }
            else
            {
                // "Too many items.\nChoose one to discard."
                text = "MIH_溢捨てる";
            }

            func_020295ec(
                data_021970c4, GetText(text), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], 17, 4, tile,
                pal, 0, 0);
        }

        if (this->pDeadLockIcon != NULL)
        {
            this->pDeadLockIcon->anime->SetVisible(FALSE);
        }

        return;
    }

    /* 0DC */ virtual void vfunc_dc(void)
    {
        s32 bg;

        this->Menu::vfunc_dc();

        bg = static_cast<VmMap_Common *>(HashTable::Get2("VmMap_NamePlate"))->unk_07;

        func_02010f98(TILEMAP_LOCATED(gpActiveScreenSt->tilemap[bg], 26, 10), 5, 2);

        if (sMode == ITEM_MENU_MODE_5)
        {
            func_02010f98(TILEMAP_LOCATED(gpActiveScreenSt->tilemap[bg], 17, 4), 15, 4);
        }

        return;
    }

    /* 130 */ virtual ~ItemMenu()
    {
        if (sUnit->force->id != data_ov000_021e3324->unk_01)
        {
            func_ov000_021b9660(gMapStateManager->unk_14, data_ov000_021e3324->phase);
        }

        gMapStateManager->unk_14->unk_26 = 0;

        if (this->pDeadLockIcon != NULL)
        {
            Proc_End(this->pDeadLockIcon);
        }
    }
};

class MII_UnitItem : public MenuItem
{
public:
    /* 04 */ virtual char * vfunc_04(MenuItemState * menuItemState);
    /* AC */ virtual s32 vfunc_ac(MenuItemState * menuItemState, s32 bg, s32 tile, u32 pal, s32 unused);

    /* D4 */ virtual u32 vfunc_d4(void)
    {
        return sMode == ITEM_MENU_MODE_5 ? UNIT_ITEM_COUNT + 1 : UNIT_ITEM_COUNT;
    }

    /* 0C */ virtual char * vfunc_0c(MenuItemState * menuItemState)
    {
        return func_02038060(GetItem(menuItemState->unk_08)->GetData());
    }

    /* C4 */ virtual u32 vfunc_c4(void)
    {
        return 13;
    }

    /* A4 */ virtual void vfunc_a4(MenuItemState * menuItemState)
    {
        VmMap_Common * vm;

        if (!(GetItem(menuItemState->unk_08)->flags & ITEM_FLAG_EQUIPPED))
        {
            return;
        }

        vm = static_cast<VmMap_Common *>(HashTable::Get2("VmMap_IconEquip"));

        func_01ffc404(
            OAM1_X(menuItemState->unk_04 * 8 + 4), OAM0_Y(menuItemState->unk_05 * 8 + 4),
            OAM2_PAL(vm->unk_06) | OAM2_CHR(vm->unk_04 >> gpActiveScreenSt->dispIo->dispcnt.bit_13_14), vm->sprite,
            vm->unk_07);

        return;
    }

    /* 18 */ virtual s32 vfunc_18(s32 slot)
    {
        s32 dist;
        ItemData * item;
        s16 xMin;
        s16 yMin;
        s16 xMax;
        s16 yMax;
        s16 ix;
        s16 iy;

        if (sMode != ITEM_MENU_MODE_12)
        {
            if (GetItem(slot)->id == 0)
            {
                return MENU_NOTSHOWN;
            }
        }

        item = GetItem(slot)->GetData();

        switch (sMode)
        {
            case ITEM_MENU_MODE_0:
                xMin = MAX(GetX(sUnit) - item->GetMaxRange(sUnit), GetXMin());
                yMin = MAX(GetY(sUnit) - item->GetMaxRange(sUnit), GetYMin());
                xMax = MIN(GetX(sUnit) + item->GetMaxRange(sUnit), GetXMax() - 1);
                yMax = MIN(GetY(sUnit) + item->GetMaxRange(sUnit), GetYMax() - 1);

                for (iy = yMin; iy <= yMax; iy++)
                {
                    for (ix = xMin; ix <= xMax; ix++)
                    {
                        dist = ABS(GetX(sUnit) - ix) + ABS(GetY(sUnit) - iy);

                        if (dist < item->minRange)
                        {
                            continue;
                        }

                        if (dist > item->GetMaxRange(sUnit))
                        {
                            continue;
                        }

                        if (GetUnit(gMapStateManager->unk_028[ix | iy << 5]) == NULL)
                        {
                            continue;
                        }

                        if (func_02039088(sUnit, ix, iy, dist, 1, 0, slot) < 0)
                        {
                            continue;
                        }

                        if (sSlot == -1)
                        {
                            sSlot = slot;
                            return MENU_ACTIVE;
                        }

                        return MENU_ENABLED;
                    }
                }

                return MENU_DISABLED;

            case ITEM_MENU_MODE_1:
                if (item->GetMaxRange(sUnit) != 0)
                {
                    s32 dist;

                    xMin = MAX(GetX(sUnit) - item->GetMaxRange(sUnit), GetXMin());
                    yMin = MAX(GetY(sUnit) - item->GetMaxRange(sUnit), GetYMin());
                    xMax = MIN(GetX(sUnit) + item->GetMaxRange(sUnit), GetXMax() - 1);
                    yMax = MIN(GetY(sUnit) + item->GetMaxRange(sUnit), GetYMax() - 1);

                    for (iy = yMin; iy <= yMax; iy++)
                    {
                        for (ix = xMin; ix <= xMax; ix++)
                        {
                            dist = ABS(GetX(sUnit) - ix) + ABS(GetY(sUnit) - iy);

                            if (dist < item->minRange)
                            {
                                continue;
                            }

                            if (dist > item->GetMaxRange(sUnit))
                            {
                                continue;
                            }

                            if (func_02039400(ix, iy) == 0)
                            {
                                continue;
                            }

                            if (func_02039088(sUnit, ix, iy, dist, 0, 1, slot) < 0)
                            {
                                continue;
                            }

                            if (sSlot == -1)
                            {
                                sSlot = slot;
                                return MENU_ACTIVE;
                            }

                            return MENU_ENABLED;
                        }
                    }
                }
                else
                {
                    if (sUnit->CanEquip(item, 1) && item->IsUsableOn(-1, -1))
                    {
                        if (sSlot == -1)
                        {
                            sSlot = slot;
                            return MENU_ACTIVE;
                        }

                        return MENU_ENABLED;
                    }
                }

                return MENU_DISABLED;

            case ITEM_MENU_MODE_4:
                if (sUnit->CanEquip(slot, 1))
                {
                    return MENU_ENABLED;
                }

                if (!sUnit->items[slot].GetData()->IsUsableBy(sUnit))
                {
                    return MENU_DISABLED;
                }

                return MENU_ENABLED;

            case ITEM_MENU_MODE_11:
                if (GetItem(slot)->IsRepairable())
                {
                    return MENU_ENABLED;
                }

                return MENU_DISABLED;

            case ITEM_MENU_MODE_5:
                if (slot == UNIT_ITEM_COUNT)
                {
                    if (GetCurUnit()->CanEquip(GetItem(slot)->GetData(), 1))
                    {
                        return MENU_ENABLED;
                    }

                    if (GetItem(slot)->GetData()->IsUsableBy(sUnit))
                    {
                        return MENU_ENABLED;
                    }
                }
                else
                {
                    if (sUnit->CanEquip(slot, 1))
                    {
                        return MENU_ENABLED;
                    }

                    if (sUnit->items[slot].GetData()->IsUsableBy(sUnit))
                    {
                        return MENU_ENABLED;
                    }
                }

                return MENU_DISABLED;

            case ITEM_MENU_MODE_6:
                if (sUnit->CanEquip(slot, 1))
                {
                    return MENU_ENABLED;
                }

                if (!sUnit->items[slot].GetData()->IsUsableBy(sUnit))
                {
                    return MENU_DISABLED;
                }

                return MENU_ENABLED;
        }

        return MENU_NOTSHOWN;
    }

    /* 28 */ virtual s32 vfunc_28(void)
    {
        if (sMode == ITEM_MENU_MODE_5)
        {
            return MENU_ACTION_x100;
        }

        if (sMode == ITEM_MENU_MODE_6)
        {
            return MENU_ACTION_x80 | MENU_ACTION_x1;
        }

        return MENU_ACTION_x80 | MENU_ACTION_x8;
    }

    /* 3C */ virtual s32 vfunc_3c(Menu * menu, MenuItemState * menuItemState)
    {
        if (sMode > ITEM_MENU_MODE_1)
        {
            return 0;
        }

        return this->vfunc_24(menu, menuItemState);
    }

    /* 24 */ virtual s32 vfunc_24(Menu * menu, MenuItemState * menuItemState)
    {
        Unit * unit;
        s32 slot = menuItemState->unk_08;

        switch (sMode)
        {
            case ITEM_MENU_MODE_0:
                if ((menuItemState->unk_09 & 7) == 1)
                {
                    return MENU_ACTION_x100;
                }

                PlayerPhase_GotoLabel(L_PLAYERPHASE_TALK, sMode, slot);
                return MENU_ACTION_x40 | MENU_ACTION_x8;

            case ITEM_MENU_MODE_1:
                if ((menuItemState->unk_09 & 7) == 1)
                {
                    return MENU_ACTION_x100;
                }

                unit = sUnit;

                if (GetItem(slot)->GetData()->GetMaxRange(unit) != 0)
                {
                    PlayerPhase_GotoLabel(L_PLAYERPHASE_TALK, sMode, slot);
                }
                else
                {
                    gActionSt->unk_37 = slot;

                    if (GetItem(slot)->GetData()->effect == ITEM_EFFECT_HEAL)
                    {
                        func_ov000_021c1e18(menu->unk_10);
                        return MENU_ACTION_x40;
                    }

                    if (GetItem(slot)->GetData()->effect == ITEM_EFFECT_REVIVE)
                    {
                        PlayerPhase_GotoLabel(L_PLAYERPHASE_19, slot, 0);
                    }
                }

                return MENU_ACTION_x40 | MENU_ACTION_x8;

            case ITEM_MENU_MODE_4:
                func_ov000_021c27a8(menu->unk_10, menu->unk_34 + menu->unk_36, menu->unk_35, slot);
                return MENU_ACTION_x40;

            case ITEM_MENU_MODE_11:
                if ((menuItemState->unk_09 & 7) == 1)
                {
                    return MENU_ACTION_x100;
                }

                gActionSt->unk_35 = slot;

                if (data_ov000_021e3340->unk_07 == 2)
                {
                    gMapStateManager->unk_14->unk_04->unk_15 = 0;

                    if (func_02002038(gMapStateManager->unk_08, gMapStateManager->unk_04->pUnit))
                    {
                        func_ov000_021b0de8(
                            gMapStateManager->unk_08->unk_0042, gMapStateManager->unk_08->unk_0043, ACTION_ENCOUNTER,
                            0);
                    }

                    func_ov000_021a72a8(gMapStateManager->unk_04);
                }

                PlayerPhase_GotoLabel(L_PLAYERPHASE_40, 0, 0);
                return MENU_ACTION_x40 | MENU_ACTION_x8;

            case ITEM_MENU_MODE_5:
                if (GetItem(slot)->GetData()->attributes & IA_FIRE_EMBLEM)
                {
                    return MENU_ACTION_x100;
                }

                if (data_02196f0c->state & GAME_STATE_SUPPLY_OFF)
                {
                    if (GetItem(slot)->GetData()->attributes & IA_UNSELLABLE)
                    {
                        return MENU_ACTION_x100;
                    }
                }

                sSlot = slot;
                func_ov000_021c2960(menu->unk_10);
                return MENU_ACTION_x40;

            case ITEM_MENU_MODE_6:
                return 0;
        }

        return 0;
    }

    /* 48 */ virtual s32 vfunc_48(Menu * menu, MenuItemState * menuItemState)
    {
        if (sMode > ITEM_MENU_MODE_1)
        {
            return 0;
        }

        return this->vfunc_24(menu, menuItemState);
    }

    /* 74 */ virtual void vfunc_74(MenuItemState * menuItemState)
    {
        Unit * unit;
        ItemData * item;
        s32 range;
        s32 slot;
        s32 kind;

        slot = menuItemState->unk_08;

        func_ov000_021c25e0(GetItem(slot)->GetData());

        if (sMode != ITEM_MENU_MODE_0 && sMode != ITEM_MENU_MODE_1)
        {
            return;
        }

        if ((menuItemState->unk_09 & 7) == 1)
        {
            func_ov000_021bc9e4(gMapStateManager->unk_14->unk_04);
            return;
        }

        unit = sUnit;
        range = GetItem(slot)->GetData()->GetMaxRange(unit);

        if (range == 0)
        {
            func_ov000_021bc9e4(gMapStateManager->unk_14->unk_04);
            return;
        }

        item = GetItem(slot)->GetData();
        func_01ff9300(gMapStateManager->unk_08, sUnit->xPos, sUnit->yPos, item->minRange, range);

        kind = gMapStateManager->unk_14->unk_04->unk_10 != 0 ? 2 : 1;

        if (sMode == ITEM_MENU_MODE_0)
        {
            func_ov000_021bc994(gMapStateManager->unk_14->unk_04, 0, kind, 1);
        }
        else if (sMode == ITEM_MENU_MODE_1)
        {
            func_ov000_021bc994(gMapStateManager->unk_14->unk_04, 0, kind, 2);
        }
        else if (GetItem(slot)->GetData()->type == ITYPE_STAFF)
        {
            func_ov000_021bc994(gMapStateManager->unk_14->unk_04, 0, kind, 2);
        }
        else
        {
            func_ov000_021bc994(gMapStateManager->unk_14->unk_04, 0, kind, 1);
        }

        return;
    }

    /* 80 */ virtual void vfunc_80(MenuItemState * menuItemState)
    {
        func_ov000_021c25f8();
        return;
    }
};

class ItemSubMenu : public BMapMenu
{
public:
    ItemSubMenu(s32 x, s32 y, s32 slot)
    {
        sSlot = slot;
        this->unk_34 = x;
        this->unk_35 = y;
    }

    /* 000 */ virtual void vfunc_00(void)
    {
        this->BMapMenu::vfunc_00();
        this->unk_14 = static_cast<VmMap_Common *>(HashTable::Get2("VmMap_FontMenuSub"))->unk_04;
        this->unk_40 = 1;
        this->unk_36 = 5;
        return;
    }

    /* 008 */ virtual void vfunc_08(void)
    {
        this->Menu::vfunc_08();
        return;
    }

    /* 0F0 */ virtual void vfunc_f0(s32 x, s32 y, s32 width, s32 height)
    {
        func_0202ab44(gpActiveScreenSt->tilemap[this->unk_30], x, y, width, height, this->unk_1c, this->unk_20);
        func_02010f98(gpActiveScreenSt->tilemap[this->unk_2c] + x + y * 0x20, width, height);
        gpActiveScreenSt->unk_3e |= 1 << this->unk_2c;
        return;
    }

    /* 0EC */ virtual void vfunc_ec(void)
    {
        this->Menu::vfunc_ec();

        if (func_0202ff50(this->unk_04))
        {
            this->unk_04->vfunc_d8();
            func_ov000_021c21e0(GetItem(sSlot)->GetData());
        }

        this->unk_04->vfunc_e8();

        return;
    }

    /* 0DC */ virtual void vfunc_dc(void)
    {
        this->Menu::vfunc_dc();

        if (!func_0202ff50(this->unk_04))
        {
            return;
        }

        this->unk_04->vfunc_d8();
        func_ov000_021c21e0(GetItem(sSlot)->GetData());

        return;
    }

    /* 024 */ virtual s32 vfunc_24(MenuItemState * menuItemState, s32 arg1)
    {
        return arg1;
    }

    /* 028 */ virtual s32 vfunc_28(s32 arg0)
    {
        return arg0;
    }
};

class MIIS_Equip : public MenuItem
{
public:
    /* 00 */ virtual char * vfunc_00(void)
    {
        // "Equip"
        return GetText("MIM_装備");
    }

    /* 14 */ virtual s32 vfunc_14(void)
    {
        if (!sUnit->CanEquip(sSlot, 0))
        {
            return MENU_NOTSHOWN;
        }

        if (GetItem(sSlot)->flags & ITEM_FLAG_EQUIPPED)
        {
            return MENU_NOTSHOWN;
        }

        return MENU_ENABLED;
    }

    /* 24 */ virtual s32 vfunc_24(Menu * menu, MenuItemState * menuItemState)
    {
        if (sUnit->EquipItem(sSlot))
        {
            sSlot = 0;
        }

        func_0204e1a4(sUnit, 0, 1);

        menu->unk_04->ResetCursorAndRefresh();
        return MENU_ACTION_x40 | MENU_ACTION_x1;
    }
};

class MIIS_TakeOff : public MenuItem
{
public:
    /* 00 */ virtual char * vfunc_00(void)
    {
        // "Rmv"
        return GetText("MIM_外す");
    }

    /* 14 */ virtual s32 vfunc_14(void)
    {
        if (!(GetItem(sSlot)->flags & ITEM_FLAG_EQUIPPED))
        {
            return MENU_NOTSHOWN;
        }

        return MENU_ENABLED;
    }

    /* 24 */ virtual s32 vfunc_24(Menu * menu, MenuItemState * menuItemState)
    {
        sUnit->UnequipItem(sSlot);
        func_0204e1a4(sUnit, 0, 1);
        menu->unk_04->unk_45 = 1;
        return MENU_ACTION_x40 | MENU_ACTION_x1;
    }
};

class MIIS_Use : public MenuItem
{
public:
    /* 00 */ virtual char * vfunc_00(void)
    {
        // "Use"
        return GetText("MIM_使う");
    }

    /* 14 */ virtual s32 vfunc_14(void)
    {
        if (!GetItem(sSlot)->GetData()->CheckItemAttr(IA_USABLE))
        {
            return MENU_NOTSHOWN;
        }

        if (!sUnit->items[sSlot].GetData()->IsUsableBy(sUnit))
        {
            return MENU_DISABLED;
        }

        return MENU_ENABLED;
    }

    /* 20 */ virtual s32 vfunc_20(MenuItemState * menuItemState)
    {
        if (menuItemState->unk_09 & 7)
        {
            return MENU_ACTION_x100;
        }

        func_ov000_021b0de8(
            gMapStateManager->unk_04->pUnit->xPos, gMapStateManager->unk_04->pUnit->yPos, ACTION_ITEM, sSlot);
        PlayerPhase_GotoLabel(L_PLAYERPHASE_40, 0, 0);

        return MENU_ACTION_x40 | MENU_ACTION_x4;
    }
};

class MIIS_Trade : public MenuItem
{
public:
    /* 00 */ virtual char * vfunc_00(void)
    {
        return GetText("MIM_交換");
    }

    /* NONMATCHING */
    /* 14 */ virtual s32 vfunc_14(void)
    {
        s16 xMin;
        s16 yMin;
        s16 xMax;
        s16 yMax;
        s16 ix;
        s16 iy;
        Unit * pUnit;
        s32 xDiff;
        s32 yDiff;
        Unit * unit;
        MapStateManager_04 * cur;

        if (data_ov000_021e3340->unk_06 & 1)
        {
            return MENU_NOTSHOWN;
        }

        pUnit = gMapStateManager->unk_04->pUnit;

        xMin = MAX(pUnit->xPos - 1, gMapStateManager->unk_24);
        yMin = MAX(pUnit->yPos - 1, gMapStateManager->unk_25);

        xMax = MIN(pUnit->xPos + 1, gMapStateManager->unk_26 - 1);
        yMax = MIN(pUnit->yPos + 1, gMapStateManager->unk_27 - 1);

        for (iy = yMin; iy <= yMax; iy++)
        {
            for (ix = xMin; ix <= xMax; ix++)
            {
                cur = GetMapState04(gMapStateManager);
                pUnit = cur->pUnit;

                yDiff = ABS(pUnit->yPos - iy);
                xDiff = ABS(pUnit->xPos - ix);

                if ((xDiff + yDiff >= 1) && (xDiff + yDiff <= 1))
                {
                    unit = GetUnit(gMapStateManager->unk_028[(ix | iy << 5)]);

                    if (unit == NULL)
                    {
                        continue;
                    }

                    if (cur->pUnit->force->id == unit->force->id)
                    {
                        return MENU_ENABLED;
                    }
                }
            }
        }

        return MENU_NOTSHOWN;
    }

    /* 1C */ virtual s32 vfunc_1c(void)
    {
        PlayerPhase_GotoLabel(L_PLAYERPHASE_TALK, 8, 0);
        return MENU_ACTION_x40 | MENU_ACTION_x4;
    }
};

class MIIS_PutOff : public MenuItem
{
public:
    /* 00 */ virtual char * vfunc_00(void)
    {
        // "Drop"
        return GetText("MIM_捨てる");
    }

    /* 14 */ virtual s32 vfunc_14(void)
    {
        if (GetItem(sSlot)->GetData()->attributes & (IA_UNSELLABLE | IA_FIRE_EMBLEM))
        {
            return MENU_DISABLED;
        }

        return MENU_ENABLED;
    }

    /* 24 */ virtual s32 vfunc_24(Menu * menu, MenuItemState * menuItemState)
    {
        if ((menuItemState->unk_09 & 7) == 1)
        {
            return MENU_ACTION_x100;
        }

        func_ov000_021c28d0(menu->unk_10);
        return MENU_ACTION_x40;
    }
};

class ItemPutOffDialogYesNo : public BMapDialogYesNo
{
public:
    /* 11C */ virtual void vfunc_11c(void)
    {
        TryShowTutCardForMenu(this->unk_10, 3);
        return;
    }
};

class ItemOverflowPutOffDialogYesNo : public BMapDialogYesNo
{
public:
    ItemOverflowPutOffDialogYesNo()
    {
        gMapStateManager->inputHandler->SetButtonVisibility(0x81);
    }

    /* 020 */ virtual s32 vfunc_20(s32 arg0)
    {
        gMapStateManager->inputHandler->SetButtonVisibility(0);
        return arg0;
    }

    /* 028 */ virtual s32 vfunc_28(s32 arg0)
    {
        gMapStateManager->inputHandler->SetButtonVisibility(0);

        if (arg0 == 0)
        {
            arg0 = this->unk_0c[1].unk_00->vfunc_24(this, &this->unk_0c[1]);
        }

        return arg0;
    }

    /* 130 */ virtual ~ItemOverflowPutOffDialogYesNo()
    {
        gMapStateManager->inputHandler->SetButtonVisibility(0);
    }
};

class DI_ItemPutOffYes : public DialogItemYes
{
public:
    /* 24 */ virtual s32 vfunc_24(Menu * menu, MenuItemState * menuItemState)
    {
        sUnit->ClearItemAtSlot(sSlot, TRUE);
        func_0204e1a4(sUnit, 0, 1);

        if (!sUnit->items[0].IsValid())
        {
            PlayerPhase_GotoLabel(L_PLAYERPHASE_11, -1, 0);
            return MENU_ACTION_x40 | MENU_ACTION_x4;
        }

        menu->unk_04->unk_04->unk_45 = 1;
        return MENU_ACTION_x40 | MENU_ACTION_x2;
    }
};

class DI_ItemToTransporterYes : public DialogItemYes
{
public:
    /* 24 */ virtual s32 vfunc_24(Menu * menu, MenuItemState * menuItemState)
    {
        s32 slot = sSlot;
        BOOL wasEquipped = FALSE;

        if (slot == sUnit->GetEquippedWeaponSlot())
        {
            wasEquipped = TRUE;
        }

        if (!(data_02196f0c->state & GAME_STATE_SUPPLY_OFF))
        {
            AddItemToConvoy(GetItem(slot));
        }

        if (slot != UNIT_ITEM_COUNT)
        {
            sUnit->ClearItemAtSlot(slot, TRUE);
            sUnit->CompactItems();
            sUnit->AddItem(&sItem);

            if (wasEquipped)
            {
                sUnit->EquipItem(-1);
            }
        }

        return MENU_ACTION_x40 | MENU_ACTION_x2;
    }
};

} // namespace map

class ProcItemGet : public ProcEx
{
public:
    /* 38 */ Unit * pUnit;
    /* 3C */ Item item;
    /* 40 */ s32 amount;
    /* 44 */ s32 songId;
    /* 48 */ u8 unk_48;
    /* 49 */ u8 unk_49;

    ProcItemGet(Unit * unit, Item * item)
    {
        char * text;

        this->pUnit = unit;
        this->item = item;
        this->amount = 0;
        this->unk_48 = 0;
        this->unk_49 = 0;

        if (unit->force->id == 1)
        {
            this->item.flags |= ITEM_FLAG_DROPPABLE;
        }

        if (unit->force->id == 1)
        {
            this->songId = FF_ITEM_LOST1;
            // "Enemy swiped [0]."
            text = "MNT_GETI_E";
        }
        else
        {
            this->songId = (item->GetData()->attributes & IA_UNK_35) ? FF_ITEM_GET2 : FF_ITEM_GET1;
            // "Obtained [0]."
            text = "MNT_GETI_P";
        }

        func_ov000_021d67e4(this, item->GetData(), text, 0);

        gSoundManager->unk_b0->vfunc_28(this->songId, 0, 0);

        if (gSoundManager->unk_a4->vfunc_50())
        {
            gSoundManager->unk_a4->vfunc_64(0x20, 8);
        }

        if (gSoundManager->unk_a8->vfunc_50())
        {
            gSoundManager->unk_a8->vfunc_64(0x20, 8);
        }
    }

    ProcItemGet(s32 amount)
    {
        this->pUnit = NULL;
        this->amount = amount;
        this->unk_48 = 0;
        this->unk_49 = 0;
        this->songId = FF_ITEM_GET1;

        func_02039f40(0, amount);
        // "Obtained [0] gold."
        func_ov000_021d67d0(this, "MNT_GETM");

        gSoundManager->unk_b0->vfunc_28(this->songId, 0, 0);

        if (gSoundManager->unk_a4->vfunc_50())
        {
            gSoundManager->unk_a4->vfunc_64(0x20, 8);
        }

        if (gSoundManager->unk_a8->vfunc_50())
        {
            gSoundManager->unk_a8->vfunc_64(0x20, 8);
        }
    }

    /* 00 */ virtual ~ProcItemGet()
    {
        gMapStateManager->inputHandler->SetButtonVisibility(0);

        if (func_02016250(this->songId))
        {
            StartVolumeDownPlayingSE(this->songId, 0x20);
        }
        else
        {
            if (gSoundManager->unk_a4->vfunc_50())
            {
                gSoundManager->unk_a4->vfunc_68(8);
            }

            if (gSoundManager->unk_a8->vfunc_50())
            {
                gSoundManager->unk_a8->vfunc_68(8);
            }
        }
    }
};

EC void func_ov000_021c1e18(ProcPtr parent)
{
    static map::DI_ReserveYes sReserveYes;

    static DialogItem * sItems[] = {
        &sReserveYes,
        &data_021970d4,
        NULL,
    };

    // "Use the Fortify staff?"
    func_020303bc(new map::BMapDialogYesNo(), GetText("MD_リザーブ"), sItems, parent, 1, 0);
    return;
}

/* NONMATCHING */
s32 map::MII_UnitItem::vfunc_ac(MenuItemState * menuItemState, s32 bg, s32 tile, u32 pal, s32 unused)
{
    s32 slot = menuItemState->unk_08;
    u32 x = menuItemState->unk_04;
    u32 y = menuItemState->unk_05;
    u16 icon;
    s32 color;

    icon = GetItem(slot)->GetData()->weaponIcon;

    if (icon != 0)
    {
        VmMap_Common * vm = static_cast<VmMap_Common *>(HashTable::Get2("VmMap_IconItem"));
        func_0203565c(gpActiveScreenSt->bgTiles[bg] + tile * 0x20, icon, 1);
        func_020113d0(gpActiveScreenSt->tilemap[bg] + x + y * 0x20, tile, vm->unk_06);
    }

    color = this->vfunc_10(menuItemState);

    if (GetItem(slot)->flags & ITEM_FLAG_DROPPABLE)
    {
        data_021970c4->colorTable = data_021970cc[5];
    }
    else if (GetItem(slot)->GetData()->attributes & IA_UNK_63)
    {
        data_021970c4->colorTable = data_021970cc[3];
    }
    else
    {
        data_021970c4->colorTable = data_021970cc[color];
    }

    func_020295ec(
        data_021970c4, this->vfunc_04(menuItemState), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg],
        x + 2, y, tile + 4, pal, 0, 0);

    data_021970c4->colorTable = data_021970cc[color];

    if (GetItem(slot)->GetData()->uses != 0)
    {
        func_02029850(
            data_021970c4, GetItem(slot)->uses, gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x + 11, y,
            tile + 18, pal, 0);
    }

    return 22;
}

char * map::MII_UnitItem::vfunc_04(MenuItemState * menuItemState)
{
    return func_0203802c(GetItem(menuItemState->unk_08)->GetData());
}

EC void func_ov000_021c2174(ItemData * item)
{
    static s32 sToggle;

    VmMap_Common * vm = static_cast<VmMap_Common *>(HashTable::Get2("VmMap_FontMenuHelp"));
    s32 tile = vm->unk_04;
    s32 pal = vm->unk_06;
    s32 bg = vm->unk_07;

    if (sToggle & 1)
    {
        tile += 0x80;
    }

    sToggle++;
    sToggle &= 1;

    func_02039854(item, bg, 0, 20, tile, pal);
    return;
}

/* NONMATCHING */
EC void func_ov000_021c21e0(ItemData * item)
{
    s32 tile;
    u8 bg;
    u32 pal;
    s32 fontTile;
    VmMap_Common * vm;
    VmMap_Common * attr;

    if (item->type == ITYPE_ITEM)
    {
        return;
    }

    bg = static_cast<VmMap_Common *>(HashTable::Get2("VmMap_FontMenuHelp"))->unk_07;

    vm = static_cast<VmMap_Common *>(HashTable::Get2("VmMap_NamePlate"));
    tile = vm->unk_04 + 10;
    pal = vm->unk_06 + 1;

    attr = static_cast<VmMap_Common *>(HashTable::Get2("VmMap_IconAttr"));

    func_02035694(gpActiveScreenSt->bgTiles[bg] + tile * 0x20, item->type, 1);
    func_020113d0(TILEMAP_LOCATED(gpActiveScreenSt->tilemap[bg], 17, 14), tile, attr->unk_06);

    tile += 4;

    // "Atk"
    tile += func_0202972c(
        data_021970c4, GetText("MP_ATK"), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], 19, 13, tile,
        pal, 24, 0, 0);
    // "Hit"
    tile += func_0202972c(
        data_021970c4, GetText("MP_HIT"), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], 19, 15, tile,
        pal, 24, 0, 0);
    // "Crit"
    tile += func_0202972c(
        data_021970c4, GetText("MP_CRIT"), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], 25, 13, tile,
        pal, 24, 0, 0);
    // "Avo"
    func_0202972c(
        data_021970c4, GetText("MP_AVO"), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], 25, 15, tile,
        pal, 24, 0, 0);

    fontTile = static_cast<VmMap_Common *>(HashTable::Get2("VmMap_FontSt"))->unk_04;

    if (item->type == ITYPE_STAFF)
    {
        func_0202a208(data_021970c4, "−−", gpActiveScreenSt->tilemap[bg], 23, 13, fontTile, pal);
    }
    else
    {
        func_0202a30c(
            data_021970c4, sUnit->ComputeMight(item, TRUE), gpActiveScreenSt->tilemap[bg], 24, 13, fontTile, pal, 0);
    }

    if (item->type == ITYPE_STAFF)
    {
        func_0202a208(data_021970c4, "−−", gpActiveScreenSt->tilemap[bg], 23, 15, fontTile, pal);
    }
    else
    {
        func_0202a30c(
            data_021970c4, sUnit->ComputeHitRate(item, TRUE), gpActiveScreenSt->tilemap[bg], 24, 15, fontTile, pal, 0);
    }

    if (item->type == ITYPE_STAFF)
    {
        func_0202a208(data_021970c4, "−−", gpActiveScreenSt->tilemap[bg], 29, 13, fontTile, pal);
    }
    else
    {
        func_0202a30c(
            data_021970c4, sUnit->ComputeCritRate(item), gpActiveScreenSt->tilemap[bg], 30, 13, fontTile, pal, 0);
    }

    func_0202a30c(data_021970c4, sUnit->ComputeAvoid(item), gpActiveScreenSt->tilemap[bg], 30, 15, fontTile, pal, 0);

    return;
}

EC void func_ov000_021c25e0(ItemData * item)
{
    func_ov000_021c2174(item);
    func_ov000_021c21e0(item);
    return;
}

EC void func_ov000_021c25f8(void)
{
    s32 bg = static_cast<VmMap_Common *>(HashTable::Get2("VmMap_FontMenuHelp"))->unk_07;

    func_02010f98(TILEMAP_LOCATED(gpActiveScreenSt->tilemap[bg], 0, 20), 32, 4);
    func_02010f98(TILEMAP_LOCATED(gpActiveScreenSt->tilemap[bg], 16, 12), 16, 6);

    gpActiveScreenSt->unk_3e |= 1 << bg;

    return;
}

EC void func_ov000_021c266c(ProcPtr parent, s32 mode, Unit * unit)
{
    static map::MII_UnitItem sUnitItem;

    static MenuItem * sItems[] = {
        &sUnitItem,
        NULL,
    };

    if (unit != NULL)
    {
        sUnit = unit;
    }
    else
    {
        sUnit = gMapStateManager->unk_04->pUnit;
    }

    sSlot = -1;

    switch (mode)
    {
        case ITEM_MENU_MODE_0:
            func_01ff9420(gMapStateManager->unk_08, sUnit, -1, -1);
            break;

        case ITEM_MENU_MODE_1:
            func_01ff95a4(gMapStateManager->unk_08, sUnit, -1, -1);
            break;
    }

    StartChildMenu(new map::ItemMenu(mode), sItems, parent, 1, 0);
    return;
}

EC void func_ov000_021c27a8(ProcPtr parent, s32 x, s32 y, s32 slot)
{
    static map::MIIS_Equip sEquip;
    static map::MIIS_TakeOff sTakeOff;
    static map::MIIS_Use sUse;
    static map::MIIS_Trade sTrade;
    static map::MIIS_PutOff sPutOff;

    static MenuItem * sItems[] = {
        &sEquip, &sTakeOff, &sUse, &sTrade, &sPutOff, NULL,
    };

    StartChildMenu(new map::ItemSubMenu(x, y, slot), sItems, parent, 1, 0);
    return;
}

EC void func_ov000_021c28d0(ProcPtr parent)
{
    static map::DI_ItemPutOffYes sPutOffYes;

    static DialogItem * sItems[] = {
        &sPutOffYes,
        &data_021970d4,
        NULL,
    };

    // "Are you sure?"
    func_020303bc(new map::ItemPutOffDialogYesNo(), GetText("MD_捨てる"), sItems, parent, 1, 0);
    return;
}

EC void func_ov000_021c2960(ProcPtr parent)
{
    static map::DI_ItemToTransporterYes sToTransporterYes;

    static DialogItem * sItems[] = {
        &sToTransporterYes,
        &data_021970d4,
        NULL,
    };

    map::ItemOverflowPutOffDialogYesNo * dialog = new map::ItemOverflowPutOffDialogYesNo();
    char * text;

    if (data_02196f0c->state & GAME_STATE_SUPPLY_OFF)
    {
        // "Discard this item?"
        text = "MD_溢捨てる";
    }
    else
    {
        // "Send this item to the convoy?"
        text = "MD_溢輸送隊";
    }

    func_020303bc(dialog, GetText(text), sItems, parent, 1, 0);

    return;
}

EC void func_ov000_021c2a24(ProcItemGet * proc)
{
    if (proc->pUnit != NULL)
    {
        if (!proc->pUnit->AddItem(&proc->item))
        {
            sItem = &proc->item;
            func_ov000_021c266c(proc, ITEM_MENU_MODE_5, proc->pUnit);
            return;
        }

        Proc_End(proc);
        return;
    }

    if (data_02196f20->unk_190 + proc->amount > 999999)
    {
        data_02196f20->unk_190 = 999999;
    }
    else
    {
        data_02196f20->unk_190 = data_02196f20->unk_190 + proc->amount;
    }

    Proc_End(proc);
    return;
}

struct ProcCmd ProcScr_ItemGet[] = {
    PROC_NAME,
    PROC_SLEEP(0),

    PROC_CALL(func_ov000_021c2a24),

    PROC_END,
};

EC void func_ov000_021c2ab0(Unit * unit, Item * item, ProcPtr parent)
{
    new (Proc_StartBlocking(ProcScr_ItemGet, parent)) ProcItemGet(unit, item);
    return;
}

EC void func_ov000_021c2c38(Unit * unit, s32 iid, ProcPtr parent)
{
    Item item;

    item.InitFromIid(iid);
    func_ov000_021c2ab0(unit, &item, parent);
    return;
}

EC void func_ov000_021c2c60(Unit * unit, Item * item)
{
    Item tmp;

    tmp = item;

    if (unit->force->id == 1)
    {
        tmp.flags |= ITEM_FLAG_DROPPABLE;
    }

    unit->AddItem(&tmp);
    return;
}

EC void func_ov000_021c2ca0(Unit * unit, s32 iid)
{
    Item item;

    item.InitFromIid(iid);
    func_ov000_021c2c60(unit, &item);
    return;
}

EC void func_ov000_021c2cc8(s32 amount, ProcPtr parent)
{
    new (Proc_StartBlocking(ProcScr_ItemGet, parent)) ProcItemGet(amount);
    return;
}

EC void StartWeaponBrokePopupMaybe(Unit * unit, ItemData * item, ProcPtr parent)
{
    s32 uses;

    if (data_ov000_021e3320[unit->force->id] != 1)
    {
        return;
    }

    if (item->type == ITYPE_ITEM)
    {
        return;
    }

    uses = item->uses;

    if (uses <= 1)
    {
        return;
    }

    if (func_ov000_021a8248())
    {
        return;
    }

    gSoundManager->unk_b0->vfunc_28(FF_ITEM_LOST1, 0, 0);
    StartVolumeDownPlayingSE(FF_ITEM_LOST1, 0x20);
    // "[0] broke!"
    func_ov000_021d67e4(parent, item, "MNT_BROKEN", 1);

    return;
}

EC void func_ov000_021c2e6c(Unit * unit, s32 slot, ProcPtr parent, BOOL clear)
{
    StartWeaponBrokePopupMaybe(unit, unit->items[slot].GetData(), parent);

    if (clear)
    {
        unit->ClearItemAtSlot(slot, TRUE);
    }

    return;
}