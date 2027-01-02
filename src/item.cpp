#include "global.h"

#include "unknown_data.h"
#include "unknown_funcs.h"
#include "unknown_types.hpp"

#include "database.hpp"
#include "font.hpp"
#include "hardware.hpp"
#include "item.hpp"
#include "map.hpp"
#include "menu.hpp"
#include "unit.hpp"

extern struct UnkStruct_02196f0c * data_02196f0c;

char * gItemKindMsgKeys[] = {
    "MIK_SW", // "Sword"
    "MIK_LA", // "Lance"
    "MIK_AX", // "Axe"
    "MIK_BW", // "Bow"
    "MIK_MG", // "Tome"
    "MIK_RD", // "Staff"
    "MIK_ST", // "Stone"
    "MIK_SH", // "Bllst"
    "MIK_ITM", // "Item"
};

BOOL ItemData::IsMagical(void)
{
    if (this->type == ITYPE_MAGIC || this->type == ITYPE_STAFF)
    {
        return TRUE;
    }

    if (this->attributes & IA_MAGIC)
    {
        return TRUE;
    }

    return FALSE;
}

BOOL ItemData::IsUsableBy(Unit * unit)
{
    s32 wlvl;
    struct JobData * job;
    u8 * pWeaponLevel;
    s32 type;
    s32 level;
    s32 slot;
    s32 i;

    if (!this->CheckItemAttr(IA_USABLE))
    {
        return FALSE;
    }

    if (this->type < ITYPE_DRAGONSTONE)
    {
        if (!unit->CanEquip(this, FALSE))
        {
            return FALSE;
        }
    }

    switch (this->effect)
    {
        case ITEM_EFFECT_HEAL:
            if (unit->GetHp() >= unit->GetMaxHp())
            {
                return FALSE;
            }

            return TRUE;

        case ITEM_EFFECT_STAT_BOOST:
            if (unit->state2 & (US_UNK_15 | US_UNK_18))
            {
                return FALSE;
            }

            if (this->movBoost != 0)
            {
                if (unit->GetMov() >= MAX_MOV)
                {
                    return FALSE;
                }

                return TRUE;
            }

            for (i = 0; i < UNIT_STAT_COUNT; i++)
            {
                if (this->statBoost[i] == 0)
                {
                    continue;
                }

                if (unit->GetStat(i, NULL, TRUE) >= unit->GetStatCap(i))
                {
                    continue;
                }

                return TRUE;
            }

            return FALSE;

        case ITEM_EFFECT_WLVL_BOOST:
            if (unit->state2 & (US_UNK_15 | US_UNK_18))
            {
                return FALSE;
            }

            slot = unit->GetEquippedWeaponSlot();

            if (slot == -1)
            {
                return FALSE;
            }

            type = unit->items[slot].GetData()->type;

            if (type >= ITYPE_DRAGONSTONE)
            {
                return FALSE;
            }

            if (!unit->GetWeaponLevel(type))
            {
                return FALSE;
            }

            wlvl = unit->GetWeaponLevel(type);

            for (i = 0, pWeaponLevel = gFE11Database->pWeaponLevel; i < 5; i++)
            {
                if (wlvl >= pWeaponLevel[i])
                {
                    break;
                }
            }

            if (i == 0)
            {
                return FALSE;
            }

            return TRUE;

        case ITEM_EFFECT_TEMP_RES_BOOST:
            if (gMapStateManager == NULL)
            {
                return FALSE;
            }

            if (data_02196f0c->state & GAME_STATE_BATTLE_PREP)
            {
                return FALSE;
            }

            for (i = 0; i < UNIT_STAT_COUNT; i++)
            {
                if (this->statBoost[i] == 0)
                {
                    continue;
                }

                if (unit->GetStat(i, NULL, TRUE) >= unit->GetStatCap(i))
                {
                    continue;
                }

                return TRUE;
            }

            return FALSE;

        case ITEM_EFFECT_TORCH:
            if (gMapStateManager == NULL)
            {
                return FALSE;
            }

            if (data_02196f0c->state & GAME_STATE_BATTLE_PREP)
            {
                return FALSE;
            }

            if (data_ov000_021e3324->fogActive == 0)
            {
                return FALSE;
            }

            return TRUE;

        case ITEM_EFFECT_PROMOTE:
            if (IsLinkArena() && !(data_02196f0c->state & GAME_STATE_BATTLE_PREP))
            {
                return FALSE;
            }

            if (unit->state2 & (US_UNK_15 | US_UNK_18))
            {
                return FALSE;
            }

            job = unit->pJobData;

            if (job->pPromoteToJob == NULL)
            {
                return FALSE;
            }

            level = unit->level;

            if (level < 10)
            {
                return FALSE;
            }

            if (this->attributes & IA_ELYSIAN_WHIP)
            {
                if (job != GetJobByJidStr("JID_PEGASUSKNIGHT_F"))
                {
                    return FALSE;
                }
            }

            return TRUE;

        case ITEM_EFFECT_IOTES_SHIELD:
        case ITEM_EFFECT_WARP:
        case ITEM_EFFECT_REPAIR:
        case ITEM_EFFECT_REVIVE:
            break;

        case ITEM_EFFECT_A:
            if (gMapStateManager == NULL)
            {
                return FALSE;
            }

            if (IsLinkArena())
            {
                return FALSE;
            }

            if (data_02196f0c->state & GAME_STATE_BATTLE_PREP)
            {
                return FALSE;
            }

            return TRUE;
    }

    return FALSE;
}

void ItemData::ApplyEffect(Unit * unit)
{
    switch (this->effect)
    {
        case ITEM_EFFECT_HEAL:
        {
            unit->SetHp(unit->GetHp() + this->GetHealAmount());

            break;
        }
        case ITEM_EFFECT_STAT_BOOST:
        {
            s32 mov;
            s32 movBoost;
            s16 * r7;
            s8 * r8;
            s8 * pStatBoosts;
            s32 cap;
            s32 cap2;
            s32 i;

            movBoost = this->movBoost;

            if (this->movBoost != 0)
            {
                mov = unit->GetMov();
                mov += movBoost;

                if (mov < MAX_MOV)
                {
                    unit->mov = unit->mov + this->movBoost;
                }
                else
                {
                    unit->mov = MAX_MOV - unit->pJobData->mov;
                }
            }

            pStatBoosts = this->statBoost;

            for (i = 0; i < UNIT_STAT_COUNT; i++)
            {
                s32 boost;

                if (pStatBoosts[i] == 0)
                {
                    continue;
                }

                r8 = unit->unk_50;
                r7 = unit->unk_58;

                cap = unit->pJobData->caps[i];

                if (unit->GetStat(i, NULL, TRUE) < cap)
                {
                    cap2 = unit->pJobData->caps[i];
                    boost = cap2 - unit->GetStat(i, NULL, TRUE);

                    if (boost > this->statBoost[i])
                    {
                        boost = this->statBoost[i];
                    }

                    r8[i] = (s8)(boost) + r8[i];
                    r7[i] = (s16)(boost * 100) + r7[i];
                }
            }

            break;
        }
        case ITEM_EFFECT_WLVL_BOOST:
        {
            int i; // Type required for match
            u8 * pWeaponLevel;
            s32 wlvl;
            s32 type;
            s32 req;
            struct ItemData * pEquippedItem = unit->items[unit->GetEquippedWeaponSlot()].GetData();
            type = pEquippedItem->type;

            wlvl = unit->GetWeaponLevel(type);

            for (i = 0, pWeaponLevel = gFE11Database->pWeaponLevel; i < 5; i++)
            {
                if (wlvl >= pWeaponLevel[i])
                {
                    break;
                }
            }

            req = pWeaponLevel[i - 1];
            unit->unk_84[type] = req - unit->GetBaseWeaponLevel(type);

            break;
        }
        case ITEM_EFFECT_TEMP_RES_BOOST:
        {
            s8 * pStatBoosts;
            s32 i;

            for (pStatBoosts = this->statBoost, i = 0; i < UNIT_STAT_COUNT; i++)
            {
                if (pStatBoosts[i] == 0)
                {
                    continue;
                }

                if (i != UNIT_STAT_RES)
                {
                    continue;
                }

                unit->unk_91 = this->statBoost[i];
            }

            break;
        }
        case ITEM_EFFECT_TORCH:
        {
            unit->unk_92 = this->statBoost[0] << 1;
            break;
        }
    }

    return;
}

BOOL ItemData::IsUsableOn(u32 x, u32 y)
{
    s32 i;
    Unit * pUnit;
    Item * it;

    if (gMapStateManager == NULL)
    {
        return FALSE;
    }

    if (this->type != ITYPE_STAFF)
    {
        return FALSE;
    }

    switch (this->effect)
    {
        case ITEM_EFFECT_HEAL:
            if (this->attributes & IA_FORTIFY)
            {
                if (x != -1)
                {
                    return FALSE;
                }

                for (pUnit = Force::Get(data_ov000_021e3324->phase)->head; pUnit != NULL; pUnit = pUnit->next)
                {
                    if (pUnit->state2 & (US_UNK_5 | US_NOT_PRESENT | US_HOVERED))
                    {
                        continue;
                    }

                    if (pUnit->GetHp() >= pUnit->GetMaxHp())
                    {
                        continue;
                    }

                    return TRUE;
                }

                return FALSE;
            }

            if (x == -1)
            {
                return FALSE;
            }

            pUnit = GetUnit(gMapStateManager->unk_028[(x | y << 5)]);

            if (pUnit == NULL)
            {
                return FALSE;
            }

            if (!((pUnit->force->id == data_ov000_021e3324->phase ? TRUE : FALSE) & 0xff))
            {
                return FALSE;
            }

            if (pUnit->GetHp() >= pUnit->GetMaxHp())
            {
                return FALSE;
            }

            return TRUE;

        case ITEM_EFFECT_STAT_BOOST:
            break;

        case ITEM_EFFECT_WLVL_BOOST:
            break;

        case ITEM_EFFECT_TEMP_RES_BOOST:
            if (x == -1)
            {
                return FALSE;
            }

            pUnit = GetUnit(gMapStateManager->unk_028[(x | y << 5)]);

            if (pUnit == NULL)
            {
                return FALSE;
            }

            if (!((pUnit->force->id == data_ov000_021e3324->phase ? TRUE : FALSE) & 0xff))
            {
                return FALSE;
            }

            for (i = 0; i < UNIT_STAT_COUNT; i++)
            {
                if (this->statBoost[i] == 0)
                {
                    continue;
                }

                if (pUnit->GetStat(i, NULL, TRUE) >= pUnit->GetStatCap(i))
                {
                    continue;
                }

                return TRUE;
            }

            return FALSE;

        case ITEM_EFFECT_TORCH:
            break;

        case ITEM_EFFECT_PROMOTE:
            break;

        case ITEM_EFFECT_IOTES_SHIELD:
            break;

        case ITEM_EFFECT_WARP:
            if (x == -1)
            {
                return FALSE;
            }

            pUnit = GetUnit(gMapStateManager->unk_028[(x | (y << 5))]);

            if (pUnit == NULL)
            {
                return FALSE;
            }

            if (!((pUnit->force->id == data_ov000_021e3324->phase ? TRUE : FALSE) & 0xff))
            {
                return FALSE;
            }

            return TRUE;

        case ITEM_EFFECT_REPAIR:
            if (x == -1)
            {
                return FALSE;
            }

            pUnit = GetUnit(gMapStateManager->unk_028[(x | (y << 5))]);

            if (pUnit == NULL)
            {
                return FALSE;
            }

            if (!((pUnit->force->id == data_ov000_021e3324->phase ? TRUE : FALSE) & 0xff))
            {
                return FALSE;
            }

            it = pUnit->items;

            for (i = 0; i < UNIT_ITEM_COUNT; it++, i++)
            {
                if (!it->IsRepairable())
                {
                    continue;
                }

                return TRUE;
            }

            return FALSE;

        case ITEM_EFFECT_REVIVE:
            if (IsLinkArena())
            {
                return FALSE;
            }

            if (x != -1)
            {
                return FALSE;
            }

            for (pUnit = Force::Get(3)->head; pUnit != NULL; pUnit = pUnit->next)
            {
                if (pUnit->state2 & US_EVENT_DEAD)
                {
                    continue;
                }

                return TRUE;
            }

            return FALSE;
    }

    return FALSE;
}

void ItemData::ApplyEffect(Unit * self, Unit * target)
{
    s32 i;
    s8 * pStatBoosts;

    switch (this->effect)
    {
        case ITEM_EFFECT_HEAL:
            if (this->attributes & IA_FORTIFY)
            {
                int hp; // Type required for matching
                Unit * pUnit;

                for (pUnit = Force::Get(data_ov000_021e3324->phase)->head; pUnit != NULL; pUnit = pUnit->next)
                {
                    if (pUnit->state2 & (US_UNK_5 | US_NOT_PRESENT | US_HOVERED))
                    {
                        continue;
                    }

                    if (pUnit == self)
                    {
                        continue;
                    }

                    // Seems odd that this couldn't be inlined like the other cases
                    hp = pUnit->GetHp();
                    pUnit->SetHp(hp + this->GetStaffHealAmount(self));
                }
            }
            else
            {
                target->SetHp(target->GetHp() + this->GetStaffHealAmount(self));
            }

            break;

        case ITEM_EFFECT_TEMP_RES_BOOST:
            for (pStatBoosts = this->statBoost, i = 0; i < UNIT_STAT_COUNT; i++)
            {
                if (pStatBoosts[i] == 0)
                {
                    continue;
                }

                if (i != UNIT_STAT_RES)
                {
                    continue;
                }

                target->unk_91 = this->statBoost[i];
            }

            break;
    }

    return;
}

s32 ItemData::GetMaxRange(Unit * unit)
{
    if (this->maxRange != ITEM_RANGE_HALF_MAG)
    {
        return this->maxRange;
    }

    return unit->GetMag(NULL, TRUE) >> 1;
}

s32 ItemData::GetHealAmount(void)
{
    return this->statBoost[0];
}

s32 ItemData::GetStaffHealAmount(Unit * unit)
{
    s32 amount = this->statBoost[0];

    if (this->attributes & IA_HEAL_STAFF)
    {
        amount += (unit->GetMag(NULL, TRUE) >> 1);
    }

    return amount;
}

BOOL ItemData::UnlocksDoor(Unit * unit)
{
    if (this->attributes & IA_UNLOCK_DOOR)
    {
        return TRUE;
    }

    if (this->attributes & IA_UNK_22)
    {
        if (unit != NULL && unit->CheckAttribute(CA_UNK_10))
        {
            return TRUE;
        }
    }

    return FALSE;
}

BOOL ItemData::UnlocksBridge(Unit * unit)
{
    if (this->attributes & IA_UNLOCK_BRIDGE)
    {
        return TRUE;
    }

    if (this->attributes & IA_UNK_22)
    {
        if (unit != NULL && unit->CheckAttribute(CA_UNK_10))
        {
            return TRUE;
        }
    }

    return FALSE;
}

BOOL ItemData::UnlocksChest(Unit * unit)
{
    if (this->attributes & IA_UNLOCK_CHEST)
    {
        return TRUE;
    }

    if (this->attributes & IA_UNK_22)
    {
        if (unit != NULL && unit->CheckAttribute(CA_UNK_10))
        {
            return TRUE;
        }
    }

    return FALSE;
}

BOOL Item::IsRepairable(void)
{
    s32 uses;
    struct ItemData * itemData = this->GetData();

    if (itemData->type == ITYPE_ITEM)
    {
        return FALSE;
    }

    if (itemData->effect == ITEM_EFFECT_REPAIR)
    {
        return FALSE;
    }

    uses = itemData->uses;

    if (uses != 0 && this->uses < uses)
    {
        return TRUE;
    }

    return FALSE;
}

struct JobData * ItemData::GetEffectiveJob(Unit * unit)
{
    if (this->type != ITYPE_DRAGONSTONE)
    {
        return unit->pJobData;
    }

    if (!unit->CanEquip(this, TRUE))
    {
        return unit->pJobData;
    }

    switch (this->effect)
    {
        case ITEM_EFFECT_FIRESTONE:
            return GetJobByJidStr("JID_FIREDRAGON");

        case ITEM_EFFECT_EARTHSTONE:
            return GetJobByJidStr("JID_EARTHDRAGON");

        case ITEM_EFFECT_MAGESTONE:
            return GetJobByJidStr("JID_MAGICDRAGON");

        case ITEM_EFFECT_DIVINESTONE:
            return GetJobByJidStr("JID_GODDESSDRAGON_F");

        default:
            return unit->pJobData;
    }
}

EC s32 GetUsableItemSlotAt(Unit * unit, int x, int y, int dist, u8 useWeapons, u8 useStaves, int slot)
{
    Unit * target;
    ItemData * data;
    s32 minRange;
    s32 maxRange;
    s32 i;

    target = GetUnit(gMapStateManager->unk_028[x | y << 5]);

    if (target != NULL)
    {
        return GetUsableItemSlotOn(unit, target, dist, useWeapons, useStaves, slot);
    }

    for (i = slot == -1 ? 0 : slot; i < (slot == -1 ? UNIT_ITEM_COUNT : slot + 1); i++)
    {
        if (!unit->CanEquip(i, 1))
        {
            continue;
        }

        data = unit->items[i].GetData();
        minRange = data->minRange;
        maxRange = data->GetMaxRange(unit);

        if (dist != 0 && (dist < minRange || dist > maxRange))
        {
            continue;
        }

        if (data->type != ITYPE_STAFF)
        {
            continue;
        }

        if (!useStaves)
        {
            continue;
        }

        if (data->IsUsableOn(x, y))
        {
            return i;
        }
    }

    return -1;
}

EC s32 GetUsableItemSlotOn(Unit * unit, Unit * target, s32 dist, u8 useWeapons, u8 useStaves, s32 slot)
{
    ItemData * data;
    s32 minRange;
    s32 maxRange;
    s32 i;

    for (i = slot == -1 ? 0 : slot; i < (slot == -1 ? UNIT_ITEM_COUNT : slot + 1); i++)
    {
        if (!unit->CanEquip(i, 1))
        {
            continue;
        }

        data = unit->items[i].GetData();
        minRange = data->minRange;
        maxRange = data->GetMaxRange(unit);

        if (dist != 0 && (dist < minRange || dist > maxRange))
        {
            continue;
        }

        if (data->type != ITYPE_STAFF)
        {
            if (!useWeapons)
            {
                continue;
            }

            if (unit->IsSameForce(target))
            {
                continue;
            }

            if (unit->_0203dad4(target))
            {
                continue;
            }

            return i;
        }
        else
        {
            if (!useStaves)
            {
                continue;
            }

            if (!unit->IsSameForce(target) && unit->_0203dad4(target))
            {
                continue;
            }

            if (data->IsUsableOn(target->GetX(), target->GetY()))
            {
                return i;
            }
        }
    }

    return -1;
}

EC s32 GetUntargetedStaffSlot(Unit * unit, s32 slot)
{
    ItemData * data;
    s32 i;

    for (i = slot == -1 ? 0 : slot; i < (slot == -1 ? UNIT_ITEM_COUNT : slot + 1); i++)
    {
        if (!unit->CanEquip(i, 1))
        {
            continue;
        }

        data = unit->items[i].GetData();

        if (data->type != ITYPE_STAFF || data->maxRange != 0)
        {
            continue;
        }

        if (data->IsUsableOn(-1, -1))
        {
            return i;
        }
    }

    return -1;
}

EC s32 IsUnitAt(s32 x, s32 y)
{
    return GetUnit(gMapStateManager->unk_028[x | y << 5]) != NULL;
}

/* NONMATCHING */
EC s32 DrawItemRange(ItemData * item, s32 bg, s32 x, s32 y, s32 tileNum, u32 pal)
{
    data_021970c4->colorTable = data_021970cc[MENU_COLOR_GOLD];
    // "Rng"
    tileNum += func_020295ec(
        data_021970c4, GetText("MP_RNG"), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x, y, tileNum,
        pal, 0, 0);

    data_021970c4->colorTable = data_021970cc[MENU_COLOR_WHITE];
    x += 2;

    if (item->minRange == 0)
    {
        if (item->attributes & IA_FORTIFY)
        {
            tileNum += func_02029850(
                data_021970c4, 1, gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x, y, tileNum, pal, 0);
            tileNum += func_020295ec(
                data_021970c4, "－", gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x + 1, y, tileNum,
                pal, 0, 0);
            // "∞"
            tileNum += func_020295ec(
                data_021970c4, GetText("MP_RNG_INF"), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg],
                x + 2, y, tileNum, pal, 0, 0);
        }
        else
        {
            tileNum += func_020295ec(
                data_021970c4, "－", gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x + 1, y, tileNum,
                pal, 0, 0);
        }
    }
    else if (item->minRange == 3 && item->maxRange == 10)
    {
        // "3-10"
        tileNum += func_020295ec(
            data_021970c4, GetText("MP_RNG_3_10"), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x, y,
            tileNum, pal, 0, 0);
    }
    else
    {
        if (item->minRange == item->maxRange)
        {
            x++;
        }

        tileNum += func_02029850(
            data_021970c4, item->minRange, gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x, y, tileNum,
            pal, 0);

        if (item->minRange != item->maxRange)
        {
            tileNum += func_020295ec(
                data_021970c4, "－", gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x + 1, y, tileNum,
                pal, 0, 0);

            if (item->maxRange == ITEM_RANGE_INFINITE)
            {
                // "∞"
                tileNum += func_020295ec(
                    data_021970c4, GetText("MP_RNG_INF"), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg],
                    x + 2, y, tileNum, pal, 0, 0);
            }
            else if (item->maxRange == ITEM_RANGE_HALF_MAG)
            {
                // "Mg/2"
                tileNum += func_020295ec(
                    data_021970c4, GetText("MP_MPOW_HF"), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg],
                    x + 2, y, tileNum, pal, 0, 0);
            }
            else
            {
                tileNum += func_02029850(
                    data_021970c4, item->maxRange, gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x + 2,
                    y, tileNum, pal, 0);
            }
        }
    }

    return tileNum;
}

EC char * GetItemKindName(s32 type)
{
    return GetText(gItemKindMsgKeys[type]);
}

/* NONMATCHING */
EC void func_02039854(ItemData * item, s32 bg, s32 x, s32 y, s32 tileNum, s32 pal)
{
    u8 * levels;
    s32 wlvl;
    s32 rank;

    if (item->type != ITYPE_ITEM)
    {
        data_021970c4->colorTable = data_021970cc[MENU_COLOR_GOLD];
        tileNum += func_0202972c(
            data_021970c4, GetItemKindName(item->type), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x,
            y, tileNum, pal, 24, 0, 0);

        data_021970c4->colorTable = data_021970cc[MENU_COLOR_WHITE];
        tileNum += 6;

        levels = gFE11Database->pWeaponLevel;
        wlvl = item->wpnLevel;

        for (rank = 0; rank < 5; rank++)
        {
            if (wlvl >= levels[rank])
            {
                break;
            }
        }

        tileNum += func_0202972c(
            data_021970c4, func_02038310(rank), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x + 3, y,
            tileNum, pal, 16, 0, 0);

        if (item->type != ITYPE_STAFF)
        {
            data_021970c4->colorTable = data_021970cc[MENU_COLOR_GOLD];
            // "Mt"
            tileNum += func_020295ec(
                data_021970c4, GetText("MP_POW"), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x + 5,
                y, tileNum, pal, 0, 0);

            data_021970c4->colorTable = data_021970cc[MENU_COLOR_WHITE];
            tileNum += func_02029850(
                data_021970c4, item->might, gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x + 8, y,
                tileNum, pal, 0);

            data_021970c4->colorTable = data_021970cc[MENU_COLOR_GOLD];
            // "Hit"
            tileNum += func_020295ec(
                data_021970c4, GetText("MP_HIT"), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x + 10,
                y, tileNum, pal, 0, 0);

            data_021970c4->colorTable = data_021970cc[MENU_COLOR_WHITE];
            tileNum += func_02029850(
                data_021970c4, item->hit, gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x + 14, y,
                tileNum, pal, 0);

            data_021970c4->colorTable = data_021970cc[MENU_COLOR_GOLD];
            // "Crit"
            tileNum += func_020295ec(
                data_021970c4, GetText("MP_CRIT"), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x + 16,
                y, tileNum, pal, 0, 0);

            data_021970c4->colorTable = data_021970cc[MENU_COLOR_WHITE];
            tileNum += func_02029850(
                data_021970c4, item->critical, gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x + 20, y,
                tileNum, pal, 0);

            tileNum = DrawItemRange(item, bg, x + 22, y, tileNum, pal);

            data_021970c4->colorTable = data_021970cc[MENU_COLOR_GOLD];
            // "Wt"
            tileNum += func_020295ec(
                data_021970c4, GetText("MP_WEI"), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x + 28,
                y, tileNum, pal, 0, 0);

            data_021970c4->colorTable = data_021970cc[MENU_COLOR_WHITE];
            tileNum += func_02029850(
                data_021970c4, item->weight, gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x + 31, y,
                tileNum, pal, 0);

            y += 2;
        }
        else
        {
            tileNum = DrawItemRange(item, bg, x + 5, y, tileNum, pal);
            y += 2;
        }
    }

    if (GetItemHelpText(item) != NULL)
    {
        func_020295ec(
            data_021970c4, GetItemHelpText(item), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], x + 1,
            y, tileNum, pal, 0, 0);
    }

    gpActiveScreenSt->unk_3e |= 1 << bg;

    return;
}
