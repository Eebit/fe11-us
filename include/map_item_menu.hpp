#ifndef MAP_ITEM_MENU_HPP
#define MAP_ITEM_MENU_HPP

#include "global.h"

#include "map.hpp"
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

struct UnkStruct_Func_021d33f4_Ret
{
    STRUCT_PAD(0x00, 0x38);
    /* 38 */ class Anime * anime;
    /* 3C */ s32 x;
    /* 40 */ s32 y;

    inline void SetPosition(s32 x, s32 y)
    {
        this->x = x;
        this->y = y;
    }
};

EC void func_ov000_021c1e18(ProcPtr parent);
EC void func_ov000_021c2174(struct ItemData * item);
EC void func_ov000_021c21e0(struct ItemData * item);
EC void func_ov000_021c25e0(struct ItemData * item);
EC void func_ov000_021c25f8(void);
EC void func_ov000_021c266c(ProcPtr parent, s32 mode, struct Unit * unit);
EC void func_ov000_021c27a8(ProcPtr parent, s32 x, s32 y, s32 slot);
EC void func_ov000_021c28d0(ProcPtr parent);
EC void func_ov000_021c2960(ProcPtr parent);
EC void func_ov000_021c2ab0(struct Unit * unit, Item * item, ProcPtr parent);
EC void func_ov000_021c2c38(struct Unit * unit, s32 iid, ProcPtr parent);
EC void func_ov000_021c2c60(struct Unit * unit, Item * item);
EC void func_ov000_021c2ca0(struct Unit * unit, s32 iid);
EC void func_ov000_021c2cc8(s32 amount, ProcPtr parent);
EC void StartWeaponBrokePopupMaybe(struct Unit * unit, struct ItemData * item, ProcPtr parent);
EC void func_ov000_021c2e6c(struct Unit * unit, s32 slot, ProcPtr parent, BOOL clear);

#endif // MAP_ITEM_MENU_HPP
